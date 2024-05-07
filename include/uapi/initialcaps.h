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

#ifndef __UAPI_INITIALCAPS_H__
#define __UAPI_INITIALCAPS_H__

enum intialcaps_index {
    CAP_INDEX_AUDIT = 0,
    CAP_INDEX_FAULTHANDLER,

    CAP_INDEX_THREAD,
    CAP_INDEX_ADDRSPACE,

    CAP_INDEX_IRQ_CONTROL,
    CAP_INDEX_RAM_KERNEL,
    CAP_INDEX_RAM_ROOTSERVER,
    CAP_INDEX_COUNT,
};

#endif
