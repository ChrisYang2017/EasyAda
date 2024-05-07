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

#ifndef __UAPI_FAULT_H__
#define __UAPI_FAULT_H__

enum fault_type { FAULT_INS, FAULT_DATA, FAULT_FPU, FAULT_CHILD_EXIT, FAULT_UNRECOVERY };

typedef struct fault_backup {
    unsigned long retcode;
    unsigned long cptr;
    unsigned long tag;
    unsigned long msgs[3];
} fault_backup_t;

#endif
