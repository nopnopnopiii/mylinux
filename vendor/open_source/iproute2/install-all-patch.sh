# Copyright (c) 2020-2023 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

set -e

if [ -d "${2}/iproute2-6.6.0" ];then
    rm -rf iproute2-6.6.0
fi

if [ ! -d $2 ];then
    mkdir -p $2
    echo "make \$2 dir, and \$2 is now $2"
fi

cp ${1}/*.patch $2
tar -xf ${1}/iproute2-6.6.0.tar.xz -C $2
cd $2
cd ./iproute2-6.6.0
patch -p1 < ../bugfix-iproute2-3.10.0-fix-maddr-show.patch
patch -p1 < ../bugfix-iproute2-change-proc-to-ipnetnsproc-which-is-private.patch

patch -p1 < ../backport-rdma-Update-uapi-headers.patch
patch -p1 < ../backport-rdma-Add-support-to-dump-SRQ-resource-in-raw-format.patch
patch -p1 < ../backport-rdma-Fix-the-error-of-accessing-string-variable-outs.patch
patch -p1 < ../backport-exit-exec-in-child-process-if-setup-fails.patch

patch -p1 < ../feature-iproute-add-support-for-ipvlan-l2e-mode.patch
patch -p1 < ../bugfix-iproute2-cancel-some-test-cases.patch


patch -p1 < ../backport-fix-musl-compatible.patch

patch -p1 < ../fix-upgrade-from-5.15.0-17.oe2203sp3-to-6.6.0-3.oe2403sp1.patch

echo "unzip iproute2-6.6.0 done."
exit 0