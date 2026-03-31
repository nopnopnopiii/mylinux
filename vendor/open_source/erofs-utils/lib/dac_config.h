/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef DAC_CONFIG
#define DAC_CONFIG
#include <stdint.h>

struct DacConfigPara {
    unsigned int uid;
    unsigned int gid;
    unsigned int mode;
    uint64_t capabilities;
};

int LoadDacConfig(const char* dacFilePath);
void GetDacConfig(const char* path, int dir, struct DacConfigPara* configPara);
void GetDefaultDacConfig(int dir, struct DacConfigPara* configPara);
void FreeDacConfig();

#endif
