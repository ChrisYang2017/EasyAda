/*
 * Copyright (c) 2024 iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * easyAda is licensed under Mulan PubL v2.
 * You can use this software according to the terms and conditions of the Mulan PubL v2.
 * You may obtain a copy of Mulan PubL v2 at:
 *          http://license.coscl.org.cn/MulanPubL-2.0
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PubL v2 for more details.
 */


#include <arch/utils.h>
#include <arch/scr.h>
#include <stdlib/assert.h>
#include <tools/macros.h>
#include <core/addrspace.h>
#include <core/allocate.h>
#include <core/dprintf.h>
#include <core/pbuddy.h>
#include <uapi/errors.h>
#include <generated/autoconf.h>

static addrspace_t kspace;
static addrspace_t rsspace;

image_info_t     kernelinfo;
image_info_t     rootserverinfo;
extern pbuddy_t *p__pbuddy;

spinlock_t asid_lock = SPINLOCK_INIT_UNLOCKED;
#define ASID_FULL_FLAG         0xFFFFFFFFU
#define ASID_BITMAP_CELL_SHIFT 5
#define ASID_BITMAP_SIZE       (1 << (SCR_TTBRx_BIT_ASID_WIDTH - ASID_BITMAP_CELL_SHIFT))
static unsigned int asid_bitmap[ASID_BITMAP_SIZE];

addrspace_t *kernel_addrspace(void)
{
    return &kspace;
}

addrspace_t *user_addrspace(void)
{
    return &rsspace;
}

void addrspace_recycle(addrspace_t *as)
{
    (void)page_table_recycle(as->pg, 0);
    as->pg = NULL;
    release_asid(as->asid);
}

static int BOOTONLY region_map(addrspace_t *as, const region_t *r, unsigned int type,
        unsigned int ap, unsigned int extra)
{
    const region_t *cur = r;
    int             result;
    int             cachable = (type == MAP_TYPE_RAM) ? MAP_FLAG_CACHEABLE : 0;

    for (; cur->size > 0; cur++) {
        unsigned int attr = 0;

        if (cur->vbase == 0) {
            continue;
        }

        attr = map_mk_attr(MAP_PTL_PAGES, type, ap, extra | cachable | MAP_FLAG_SHAREABLE);

        dprintf("region_map->va:%x -> pa:%x ,size:%d\n", cur->vbase, cur->pbase, cur->size);
        result = addrspace_map(as, cur->pbase, cur->vbase, cur->size, attr);
        assert(result == 0);
    }

    return result;
}

static void initsect_add(uint64_t *initsect_v, uint64_t *initsect_f, const region_t *r, unsigned int type) {
    int i, j = 0, size;
    for (i = 0; i < MAX_RAM_INFO; i++) {
        if (initsect_v[i] != 0UL) {
            continue;
        }

        if (!r[j].size) {
            break;
        }

        initsect_v[i] = r[j].vbase;
        size        = r[j].size;
        initsect_f[i] |= type;
        initsect_f[i] <<= 8;
        initsect_f[i] |= biol1(size);
        initsect_f[i] <<= 32;
        initsect_f[i] |= size;
        j++;
    }
}

void BOOTONLY kernel_addrspace_init(uint64_t *initsect_v, uint64_t *initsect_f)
{
    extern const region_t paksram[];
    extern const region_t ksram[];
    extern const region_t ksdev[];
    extern unsigned char  k_ro_end, boot_start;
    // The kernel is loaded at the start address of ksram[0]
    const region_t ksro[] = {
        {
            .pbase = CONFIG_KERNEL_PBASE,
            .vbase = CONFIG_KERNEL_VBASE,
            .size = &k_ro_end - &boot_start
        },
        {.size = 0},
    };

    const region_t ksrw[] = {
        {
            .pbase = CONFIG_KERNEL_PBASE + ksro[0].size,
            .vbase = CONFIG_KERNEL_VBASE + ksro[0].size,
            .size = ksram[0].size - ksro[0].size
        },
        {.size = 0},
    };

    dprintf("start init kernel_addrspace!\n");
    addrspace_init(&kspace);
    dprintf("map page ram section!\n");
    (void)region_map(&kspace, ksro, MAP_TYPE_RAM, MAP_AP_KRO_UNA, MAP_FLAG_GLOBAL | MAP_FLAG_EXECUTABLE);
    (void)region_map(&kspace, ksrw, MAP_TYPE_RAM, MAP_AP_KRW_UNA, MAP_FLAG_GLOBAL);

    (void)region_map(&kspace, &ksram[1], MAP_TYPE_RAM, MAP_AP_KRW_UNA, MAP_FLAG_GLOBAL);

    (void)region_map(&kspace, ksdev, MAP_TYPE_DEVICE, MAP_AP_KRW_UNA, MAP_FLAG_GLOBAL);
    (void)region_map(&kspace, paksram, MAP_TYPE_RAM, MAP_AP_KRW_UNA, MAP_FLAG_GLOBAL);

    page_table_active(kspace.pg, 1);
    (void)addrspace_get(&kspace);

    initsect_add(initsect_v, initsect_f, &ksram[1], FLAG_RAM_KERNEL);

#ifdef DISABLE_BUDDY_PAGE_TABLE
    int           count = 0;
    unsigned long addr[CONFIG_MAX_SECS];
    unsigned long size[CONFIG_MAX_SECS];

    for (; count < CONFIG_MAX_SECS; count++) {
        if (!paksram[count].size) {
            break;
        }
        assert(!(paksram[count].size & lowbitsmask(CONFIG_PAGE_SHIFT)));
        addr[count] = paksram[count].vbase;
        size[count] = paksram[count].size >> CONFIG_PAGE_SHIFT;
    }
    p__pbuddy = pbuddy_init((void **)addr, (unsigned int *)size, count);
#endif
    dprintf("end init kernel_addrspace!\n");
}

void BOOTONLY rootserver_addrspace_init(uint64_t *initsect_v, uint64_t *initsect_f)
{
    extern const region_t usram[];
    extern const region_t usdev[];
    extern unsigned char rs_idlestack_start, rs_idlestack_end, rs_idle_start, rs_idle_end, boot_start;

    unsigned int si_size = sizeof(struct stack_ipcbuffer);

    dprintf("start init rootsetver_addrspace!\n");
    addrspace_init(&rsspace);

    //TODO The memory segments should be mapped according to the rootserver sections information
    const region_t usram_rs[] = {
        {
            .pbase = CONFIG_RS_PBASE,
            .vbase = CONFIG_RS_VBASE,
            .size = CONFIG_RS_SIZE - si_size
        },
        {.size = 0},
    };

    const region_t usram_rs_si[] = {
        {
            .pbase = CONFIG_RS_PBASE + CONFIG_RS_SIZE - si_size,
            .vbase = CONFIG_RS_VBASE + CONFIG_RS_SIZE- si_size,
            .size = si_size
        },
        {.size = 0},
    };

    const region_t usram_idle[] = {
        {
            .pbase = &rs_idle_start - &boot_start + CONFIG_KERNEL_PBASE,
            .vbase = CONFIG_IDLE_EXEC_ADDR,
            .size = &rs_idle_end - &rs_idle_start
        },
        {.size = 0},
    };

    const region_t usram_idlestack[] = {
        {
            .pbase = &rs_idlestack_start - &boot_start + CONFIG_KERNEL_PBASE,
            .vbase = CONFIG_IDLESTACK_ADDR,
            .size = &rs_idlestack_end - &rs_idlestack_start
        },
        {.size = 0},
    };

    (void)region_map(&rsspace, usram_idle, MAP_TYPE_RAM, MAP_AP_KRO_URO, MAP_FLAG_EXECUTABLE);
    (void)region_map(&rsspace, usram_idlestack, MAP_TYPE_RAM, MAP_AP_KRW_URW, 0);

    (void)region_map(&rsspace, usram_rs, MAP_TYPE_RAM, MAP_AP_KRW_URW, MAP_FLAG_EXECUTABLE);
    (void)region_map(&rsspace, usram_rs_si, MAP_TYPE_RAM, MAP_AP_KRW_URW, 0);

    (void)region_map(&rsspace, &usram[1], MAP_TYPE_RAM, MAP_AP_KRW_URW, 0);
    (void)region_map(&rsspace, usdev, MAP_TYPE_DEVICE, MAP_AP_KRW_URW, 0);

    page_table_active(rsspace.pg, 0);

    (void)addrspace_get(&rsspace);

    initsect_add(initsect_v, initsect_f, &usram[1], FLAG_RAM_USER);

    dprintf("end init rootsetver_addrspace!\n");
}

void BOOTONLY kernel_addrspace_active(void)
{
    page_table_active(kspace.pg, 1);
    (void)addrspace_get(&kspace);
}

void BOOTONLY user_addrspace_active(void)
{
    page_table_active(rsspace.pg, 0);
    (void)addrspace_get(&rsspace);
}

void prepare_thread_addrspace(addrspace_t *des, addrspace_t *src)
{
    extern const region_t usram[];
    extern const region_t usdev[];

    des->pg = NULL;
    addrspace_init(des);
    page_table_copy(des->pg, src->pg, 0);
}

unsigned short alloc_asid(void)
{
    for (int i = 0; i < ASID_BITMAP_SIZE; i++) {
        spin_lock(&asid_lock);
        if (asid_bitmap[i] != ASID_FULL_FLAG) {
            int            bitpos = get_bit0_pos(asid_bitmap[i]);
            unsigned short result = (i << ASID_BITMAP_CELL_SHIFT) + bitpos;
            set_pos_bit1(&asid_bitmap[i], bitpos);
            spin_unlock(&asid_lock);
            return result;
        }
        spin_unlock(&asid_lock);
    }
    dprintf("there are nothing available asid --> use the asid = 0\n");
    return 0;
}

void release_asid(unsigned short asid)
{
    unsigned int asid_bitmap_pos = asid >> ASID_BITMAP_CELL_SHIFT;
    unsigned int bipos           = asid % (1 << ASID_BITMAP_CELL_SHIFT);
    spin_lock(&asid_lock);
    set_pos_bit0(&asid_bitmap[asid_bitmap_pos], bipos);
    spin_unlock(&asid_lock);
}
