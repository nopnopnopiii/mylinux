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

#include "dac_config.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <linux/capability.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "erofs/print.h"

#define DAC_LINE_LEN_MAX (PATH_MAX + 200)

typedef struct {
    unsigned int uid;
    unsigned int gid;
    unsigned int mode;
    uint64_t capabilities;
    char *path;
} DacConfig;

static DacConfig* g_dacConfig = NULL; // global pointer for daconfig in memory
static uint32_t g_cannedUsed = 0;

const unsigned int DIR_MODE = 00755;
const unsigned int FILE_MODE = 00644;
const int OCTAL_CODE = 8; // Octal 8
const int DEC_CODE = 10; // Decimal 10
const int PATH_RECOGNIZE_PADDING = 2; // add * and '\0'

static int PathCompare(const void* a, const void* b)
{
    return strcmp(((DacConfig*)a)->path, ((DacConfig*)b)->path);
}

static char* LeftTrimLine(char *line, size_t len)
{
    if (!line || !*line || len > DAC_LINE_LEN_MAX) {
        // handle NULL and empty string
        return line;
    }
    size_t index = 0;
    while (index++ < len && *line && isspace(*line)) {
        erofs_dbg("find space line");
        line++;
    }
    return line;
}

static char *PathSymbolRecognize(const char *src, int n)
{
    int subStrLen = n - 1;
    int len = strlen(src);
    if (subStrLen > len) {
        subStrLen = len;
    }
    char *dest;
    if (NULL == (dest = (char*) malloc((subStrLen + PATH_RECOGNIZE_PADDING) * sizeof(char)))) {
        erofs_err("Memory overflow for path copy");
        return NULL;
    }
    for (int i = 0; *src != '\0' && i < subStrLen; i++) {
        dest[i] = src[i];
    }
    // add * symbol
    dest[subStrLen] = '*';
    dest[subStrLen + 1] = '\0';
    return dest;
}

static uint64_t GetCap(const char *cap)
{
    if (isdigit(cap[0])) {
        return atoll(cap);
    }
    return 0;
}

static uint32_t GetEfficientLines(const FILE* file)
{
    if (file == NULL) {
        erofs_err("invalid file");
        return -1;
    }

    uint32_t n = 0;
    char buf[DAC_LINE_LEN_MAX];
    while (fgets(buf, sizeof(buf), file) != NULL && n <= UINT_MAX) {
        // trim with left space
        char *line = LeftTrimLine(buf, sizeof(buf));
        if (!line || !*line) {
            // handle NULL and empty string
            continue;
        }
        if (line[0] != '#') {
            n++;
        }
    }
    return n;
}

static bool ReadConfigDataDetail(const char *line, DacConfig* config)
{
    char *strtokResult = strtok(line, ",");
    if (strtokResult == NULL || strlen(strtokResult) == 0) {
        erofs_err("failed to split config item: %s", line);
        return false;
    }
    // path
    char *pathStr = strdup(strtokResult);
    if (pathStr == NULL || strlen(pathStr) == 0) {
        erofs_err("failed to duplicate split result for path: %s", line);
        if (pathStr != NULL) {
            free(pathStr);
            pathStr = NULL;
        }
        return false;
    }
    config->path = pathStr;

    // mode
    char *modeStr = strtok(NULL, ",");
    if (modeStr == NULL || strlen(modeStr) == 0) {
        erofs_err("failed to duplicate split result for mode: %s", line);
        return false;
    }
    config->mode = strtoul(LeftTrimLine(modeStr, strlen(modeStr)), NULL, OCTAL_CODE);   // mode is in octal

    // uid
    char *uidStr = strtok(NULL, ",");
    if (uidStr == NULL || strlen(uidStr) == 0) {
        erofs_err("failed to duplicate split result for uid: %s", line);
        return false;
    }
    config->uid = strtoul(LeftTrimLine(uidStr, strlen(uidStr)), NULL, DEC_CODE);

    // gid
    char *gidStr = strtok(NULL, ",");
    if (gidStr == NULL || strlen(gidStr) == 0) {
        erofs_err("failed to duplicate split result for gid: %s", line);
        return false;
    }
    config->gid = strtoul(LeftTrimLine(gidStr, strlen(gidStr)), NULL, DEC_CODE);

    // capabilities
    char* token = strtok(NULL, ",");
    if (token == NULL || strlen(token) == 0) {
        config->capabilities = 0;
    } else {
        config->capabilities = GetCap(LeftTrimLine(token, strlen(token)));
    }
    return true;
}

void FreeDacConfig()
{
    if (g_dacConfig == NULL) {
        return;
    }
    for (uint32_t i = 0; i < g_cannedUsed; i++) {
        DacConfig* config = g_dacConfig + i;
        if (config->path != NULL) {
            free(config->path);
            config->path = NULL;
        }
    }
    free(g_dacConfig);
    g_dacConfig = NULL;
}

int LoadDacConfig(const char* dacFilePath)
{
    char* realPath = realpath(dacFilePath, NULL);
    if (realPath == NULL) {
        erofs_err("failed to realpath for file path: %s", dacFilePath);
        return -1;
    }

    FILE* file = fopen(realPath, "r");
    free(realPath);
    if (file == NULL) {
        erofs_err("failed to open %s: %s", dacFilePath, strerror(errno));
        return -1;
    }

    int retCode = 0;

    // Get lines from dac_config file
    uint32_t lineNum = GetEfficientLines(file);
    if (lineNum == 0) {
        erofs_info("No dac_config entries loaded");
        goto exit;
    }

    // apply new memory
    g_dacConfig = (DacConfig*)malloc(lineNum * sizeof(DacConfig));
    if (g_dacConfig == NULL) {
        erofs_err("failed to malloc dac_config");
        retCode = -1;
        goto exit;
    }

    // move file poiter to origin
    rewind(file);
    char buf[DAC_LINE_LEN_MAX];
    while (fgets(buf, sizeof(buf), file) != NULL && g_cannedUsed < lineNum) {
        // move pointer
        DacConfig* config = g_dacConfig + g_cannedUsed;
        // trim left space
        char *line = LeftTrimLine(buf, sizeof(buf));
        if (!line || !*line) {
            // handle NULL and empty string
            continue;
        }
        if (line[0] != '#') {
            if (line[0] == '/') {
                line++;
            }
            if (ReadConfigDataDetail(line, config)) {
                g_cannedUsed++;
            }
        }
    }
    qsort(g_dacConfig, g_cannedUsed, sizeof(DacConfig), PathCompare);
    erofs_info("loaded %d dac_config entries", g_cannedUsed);

exit:
    if (fclose(file) != 0) {
        erofs_err("failed to close %s: %s", dacFilePath, strerror(errno));
        retCode = -1;
    }
    return retCode;
}

void GetDacConfig(const char* path, int dir, struct DacConfigPara* configPara)
{
    if (path == NULL || strlen(path) == 0) {
        configPara->uid = 0;
        configPara->gid = 0;
        configPara->mode = (dir == 0) ? FILE_MODE : DIR_MODE;
        configPara->capabilities = 0;
        return;
    }

    DacConfig key, *pConfig;
    // canned paths lack the leading '/'
    key.path = (path != NULL && *path == '/') ? path + 1 : path;
    pConfig = (DacConfig*) bsearch(&key, g_dacConfig, g_cannedUsed, sizeof(DacConfig), PathCompare);

    char *src = key.path;
    if (pConfig == NULL && (dir == 0 && (strlen(src) != 0))) {
        for (size_t i = strlen(src); i > 0; i--) {
            if (src[i - 1] == '/') {
                break;
            }
            const char* strWithSymbol = PathSymbolRecognize(src, i);
            if (strWithSymbol == NULL) {
                erofs_err("failed to recognize path with *: %s", src);
                break;
            }
            key.path = strWithSymbol;
            pConfig = (DacConfig*) bsearch(&key, g_dacConfig, g_cannedUsed, sizeof(DacConfig), PathCompare);
            if (strWithSymbol != NULL) {
                free(strWithSymbol);
                strWithSymbol = NULL;
            }
            if (pConfig != NULL) {
                break;
            }
        }
    }
    if (pConfig == NULL) {
        configPara->uid = 0;
        configPara->gid = 0;
        configPara->mode = (dir == 0) ? FILE_MODE : DIR_MODE;
        configPara->capabilities = 0;
    } else {
        configPara->uid = pConfig->uid;
        configPara->gid = pConfig->gid;
        configPara->mode = pConfig->mode;
        configPara->capabilities = pConfig->capabilities;
    }
}

void GetDefaultDacConfig(int dir, struct DacConfigPara* configPara)
{
    // default value
    configPara->uid = 0;
    configPara->gid = 0;
    configPara->mode = (dir == 0) ? FILE_MODE : DIR_MODE;
    configPara->capabilities = 0;
}
