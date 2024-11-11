#!/bin/sh
# Copyright (c) 2024 iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
# easyAda is licensed under Mulan PubL v2.
# You can use this software according to the terms and conditions of the Mulan PubL v2.
# You may obtain a copy of Mulan PubL v2 at:
#          http://license.coscl.org.cn/MulanPubL-2.0
# THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
# EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
# MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
# See the Mulan PubL v2 for more details.

set -e

if [ -z "${1}" ]; then
    exit 1;
fi

for name in ${1}/kernel/plat/*/defconfig; do
    if [ "$name" = "${1}/msys/plat/*/defconfig" ]; then
	exit 1;
    fi
    name=${name%/defconfig}
    name=${name##*/}
    echo $name
done
