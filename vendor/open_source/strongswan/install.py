#!/usr/bin/env python
# -*- coding: utf-8 -*-
# Copyright (c) 2024 Huawei Device Co., Ltd.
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

import argparse
import os
import subprocess
import sys


def copy_file(src_file_path, dst_path):
    try:
        if os.path.exists(dst_path):
            rm_cmd = ['rm', '-rf', dst_path]
            subprocess.run(rm_cmd, check=True)

        os.makedirs(dst_path, exist_ok=True)
        print(f"[DEBUG] src_file_path: {src_file_path}")
        print(f"[DEBUG] dst_path: {dst_path}")

        dest_tar = os.path.join(dst_path, 'source_files.tar')
        print(f"[DEBUG] dest_tar: {dest_tar}")

        subprocess.run(
            ['tar', '-cf', dest_tar, '--exclude=testing', '--exclude=.git', '--exclude=.github', '--warning=no-file-changed', '.'],
            cwd=src_file_path,
            check=True
        )

        subprocess.run(
            ['tar', '-xf', 'source_files.tar'],
            cwd=dst_path,
            check=True
        )

        subprocess.run(
            ['rm', '-rf', dest_tar],
            check=True
        )

    except Exception as e:
        print("copy error!")
        return


def apply_patch(patch_file, target_dir):
    try:
        if not os.path.exists(target_dir):
            return

        patch_cmd = ['patch', '-p1', "--fuzz=0", "--no-backup-if-mismatch", '-i', patch_file, '-d', target_dir]
        subprocess.run(patch_cmd, check=True)

    except Exception as e:
        print("apply_patch error!")
        return


def do_patch(args, target_dir):
    patch_file = [
        "0001-modify-strongswan-for-system-vpn.patch",
        "0002-add-support-cert.patch",
        "0003-fix-iptables.patch",
        "0004-disable-logfile.patch",
        "0005-get-secrets-config-from-system-vpn.patch",
        "0006-modify-ipsec-route.patch",
        "0007-memory-leak-fix.patch",
        "0008-remove-log.patch",
        "0009-mutivpn-feature.patch",
        "0010-upgrade-from-5.9.10-to-5.9.14.patch",
        "0011-fix-global-dns-server-crash.patch"
    ]

    for patch in patch_file:
        file_path = os.path.join(args.source_file, patch)
        apply_patch(file_path, target_dir)


def main():
    strongswan_path = argparse.ArgumentParser()
    strongswan_path.add_argument('--gen-dir', help='generate path of strongswan')
    strongswan_path.add_argument('--source-file', help='strongswan source dir')
    args = strongswan_path.parse_args()
    copy_file(args.source_file, args.gen_dir)
    do_patch(args, args.gen_dir)
    return 0

if __name__ == '__main__':
    sys.exit(main())
