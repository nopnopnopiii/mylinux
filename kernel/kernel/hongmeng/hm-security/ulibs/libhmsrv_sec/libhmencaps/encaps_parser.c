/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Encaps parser implementation
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr 24 01:19:14 2024
 */
#include <ctype.h>
#include <string.h>
#include <hongmeng/errno.h>
#include <libhmlog/hmlog.h>
#include <libhmencaps/encaps_parser.h>
#include <libhmencaps/encaps_str2int_hash.h>

#define ENCAPS_HEAD_STR "\"encaps\""
#define ENCAPS_HEAD_LEN 8
#define ENCAPS_COUNT_HEAD_STR "\"ohos.encaps.count\""
#define ENCAPS_COUNT_HEAD_LEN 19
#define TRUE_STR_LEN 4
#define FALSE_STR_LEN 5

#define NUMBER_BASE 10
#define MAX_VALUE_LEN 32
#define MAX_KEY_LEN 63
#define MAX_ENCAPS_STR_LEN 1024

#define JSON_BEGIN 0
#define ENCAP_HEADER 1
#define ENCAP_BODY_BIGIN 2
#define ENCAP_COLON 3

#define ENCAP_COUNT 4
#define ENCAP_COUNT_HEADER 5
#define ENCAP_COUNT_VALUE 6

#define ENCAP_KEY_VALUE 7
#define ENCAP_INT 8
#define ENCAP_BOOL 9

#define ENCAP_NEXT_KV_OR_END 10
#define ENCAP_END 11
#define JSON_END 12

#define ENCAP_COUNT_CHECK_DONE 13
#define ENCAP_SORT_DONE 14
#define ENCAP_BOOL_PARSE_DONE 15
#define ENCAP_INT_PARSE_DONE 16
#define ENCAP_STR_PARSE_DONE 17
#define ENCAP_REDUND_CHECK_DONE 18
#define ENCAP_VALUE_FOUND 19

#define ENCAP_FMT_ERROR 20
#define ENCAP_KEY_ERROR 21
#define ENCAP_VALUE_ERROR 22
#define ENCAP_INTL_ERROR 23
#define ENCAP_COUNT_ERROR 24
#define ENCAP_REDUND_ERROR 25
#define ENCAP_PARAM_ERROR 26

#define VALUE_ERROR (-2)
#define MALLOC_ERROR (-1)
#define MERGE_SUCCESS 0

static inline void white_space_eater(const char *encap_str, uint32_t *encap_str_idx)
{
	while (isspace(*(encap_str + *encap_str_idx))) {
		(*encap_str_idx) = ((*encap_str_idx) + 1);
	}
}

static int encap_value_type(const char *encap_str, uint32_t vl_start_index)
{
	char first_char = *(encap_str + vl_start_index);
	if (first_char >= '0' && first_char <= '9') {
		return ENCAP_INT;
	}
	if (first_char == 't' || first_char == 'f') {
		return ENCAP_BOOL;
	}
	hm_warn("Error: Invalid char, expect digit char or 't' or 'f' at %u, \
	current char: '%c'\n", vl_start_index, first_char);
	return ENCAP_FMT_ERROR;
}

static int encap_vl_int(const char *encap_str, uint32_t vl_start_index, uint32_t vl_len, uint32_t *vl_int)
{
	const char *vl_start_ptr = encap_str + vl_start_index;
	const char *vl_end_ptr = vl_start_ptr + vl_len;
	char *end_ptr = NULL;
	if (vl_len > MAX_VALUE_LEN) {
		hm_warn("Error: string is too long, can not be safely parse as number, \
		at %u\n", vl_start_index);
		return ENCAP_VALUE_ERROR;
	}
	unsigned long result = strtoul(vl_start_ptr, &end_ptr, NUMBER_BASE);
	if (end_ptr == vl_start_ptr || end_ptr != vl_end_ptr) {
		hm_warn("Error: Invalid value, the value string can not be safely parse as number, \
		at %u\n", vl_start_index);
		return ENCAP_FMT_ERROR;
	}
	if (result >= UINT32_MAX) {
		hm_warn("Error: Invalid value, the value is too large, at %u\n", vl_start_index);
		return ENCAP_VALUE_ERROR;
	}
	*vl_int = (uint32_t)result;
	return ENCAP_INT_PARSE_DONE;
}

static inline int encaps_colon_parser(const char *encap_str, uint32_t *encap_str_idx, int encap_state)
{
	white_space_eater(encap_str, encap_str_idx);
	if (*(encap_str + *encap_str_idx) != ':') {
		hm_warn("Error: Invalid char, expect ':' at %u, \
		current char: '%c'", (*encap_str_idx), *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	}
	++(*encap_str_idx);
	white_space_eater(encap_str, encap_str_idx);
	return encap_state;
}

static int encap_vl_bool(const char *encap_str, uint32_t vl_start_index, uint32_t vl_len, uint32_t *parsed_bool)
{
	char true_str[5] = "true";
	char false_str[6] = "false";
	if (vl_len == TRUE_STR_LEN && memcmp(encap_str + vl_start_index, true_str, TRUE_STR_LEN) == 0) {
		*parsed_bool = 1;
		return ENCAP_BOOL_PARSE_DONE;
	}
	if (vl_len == FALSE_STR_LEN && memcmp(encap_str + vl_start_index, false_str, FALSE_STR_LEN) == 0) {
		*parsed_bool = 0;
		return ENCAP_BOOL_PARSE_DONE;
	}
	hm_warn("Error: Invalid value string, expect \"true\" or \"false\" at %u\n", vl_start_index);
	return ENCAP_FMT_ERROR;
}

static int encap_str_parser(const char *encap_str, uint32_t *encap_str_idx, char *str)
{
	if (*(encap_str + *encap_str_idx) != '"') {
		hm_warn("Error: Invalid char, expect '\"' at %u, current char: '%c'\n",
			(*encap_str_idx), *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	}
	++(*encap_str_idx);
	int str_start_index = *encap_str_idx;
	while (*(encap_str + *encap_str_idx) != '\0') {
		if (*(encap_str + *encap_str_idx) == '"') {
			break;
		}
		++(*encap_str_idx);
	}
	if (*(encap_str + *encap_str_idx) != '"') {
		hm_warn("Error: Invalid char, expect '\"' at %u, current char: '%c'\n",
			(*encap_str_idx), *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	}
	uint32_t str_end_idx = *encap_str_idx;
	uint32_t str_len = str_end_idx - str_start_index;
	if (str_len > MAX_KEY_LEN) {
		hm_warn("Error: encap key length more than MAX_KEY_LEN, key length is %u\n", str_len);
		return ENCAP_KEY_ERROR;
	}
	errno_t ret = memcpy_s(str, MAX_KEY_LEN, encap_str + str_start_index, str_len);
	if (ret != 0) {
		hm_warn("Error: memory copy failed\n");
		return ENCAP_KEY_ERROR;
	}
	*(str + str_len) = '\0';
	++(*encap_str_idx);
	return ENCAP_STR_PARSE_DONE;
}

static inline void encap_vl_str_parser(
	const char *encap_str, uint32_t *encap_str_idx, uint32_t *vl_start_index, uint32_t *vl_len)
{
	*vl_start_index = *encap_str_idx;
	while (*(encap_str + *encap_str_idx) != '\0') {
		if (isspace(*(encap_str + *encap_str_idx)) || *(encap_str + *encap_str_idx) == ','
			|| *(encap_str + *encap_str_idx) == '}') {
			break;
		}
		++(*encap_str_idx);
	}
	*vl_len = *encap_str_idx - *vl_start_index;
}

static inline int json_begin_parser(const char *encap_str, uint32_t *encap_str_idx)
{
	white_space_eater(encap_str, encap_str_idx);
	if (*(encap_str + *encap_str_idx) != '{') {
		hm_warn("Error: Invalid char, expect '{' at %u, current char: '%c'\n",
			(*encap_str_idx), *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	}
	++(*encap_str_idx);
	return ENCAP_HEADER;
}

static int encap_body_begin_parser(const char *encap_str, uint32_t *encap_str_idx)
{
	int encap_state = ENCAP_BODY_BIGIN;
	encap_state = encaps_colon_parser(encap_str, encap_str_idx, encap_state);
	if (encap_state == ENCAP_FMT_ERROR) {
		return encap_state;
	}
	if (*(encap_str + *encap_str_idx) != '{') {
		hm_warn("Error: Invalid char, expect '{' at %u, current char: '%c'\n",
			(*encap_str_idx), *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	}
	++(*encap_str_idx);
	return ENCAP_COUNT;
}

static inline int encap_header_parser(const char *encap_str, uint32_t *encap_str_idx)
{
	white_space_eater(encap_str, encap_str_idx);
	char header[9] = ENCAPS_HEAD_STR;
	if (strncmp(encap_str + (*encap_str_idx), header, ENCAPS_HEAD_LEN) != 0) {
		hm_warn("Error: Invalid char, expect 'e' at %u ,current char: '%c'\n",
			*encap_str_idx, *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	} else {
		(*encap_str_idx) = (*encap_str_idx) + ENCAPS_HEAD_LEN;
		return ENCAP_BODY_BIGIN;
	}
}

static inline int encap_count_header_parser(const char *encap_str, uint32_t *encap_str_idx)
{
	white_space_eater(encap_str, encap_str_idx);
	char header[20] = ENCAPS_COUNT_HEAD_STR;
	if (strncmp(encap_str + (*encap_str_idx), header, ENCAPS_COUNT_HEAD_LEN) != 0) {
		hm_warn("Error: Invalid count header at %u, current char: '%c'\n",
			*encap_str_idx, *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	} else {
		(*encap_str_idx) = (*encap_str_idx) + ENCAPS_COUNT_HEAD_LEN;
		return ENCAP_COLON;
	}
}

static inline int encap_count_vl_parser(const char *encap_str, uint32_t *encap_str_idx, uint *count)
{
	uint32_t vl_start_idx = 0;
	uint32_t vl_len = 0;
	encap_vl_str_parser(encap_str, encap_str_idx, &vl_start_idx, &vl_len);
	return encap_vl_int(encap_str, vl_start_idx, vl_len, count);
}

static inline int encaps_count_format_parser(const char *encap_str, uint32_t *encap_str_idx, uint32_t *count)
{
	int encap_state = encap_count_header_parser(encap_str, encap_str_idx);
	if (encap_state != ENCAP_COLON) {
		return encap_state;
	}
	encap_state = encaps_colon_parser(encap_str, encap_str_idx, encap_state);
	if (encap_state == ENCAP_FMT_ERROR) {
		return encap_state;
	}
	return encap_count_vl_parser(encap_str, encap_str_idx, count);
}

static int encap_count_parser(const char *encap_str, uint32_t *encap_str_idx,
	struct user_lv_encaps *const encaps)
{
	uint32_t count;
	int encap_state = encaps_count_format_parser(encap_str, encap_str_idx, &count);
	if (encap_state != ENCAP_INT_PARSE_DONE) {
		return encap_state;
	}
	if (count == 0) {
		hm_warn("Error: count should not be zero");
		return ENCAP_INTL_ERROR;
	}
	if (count > MAX_ENCAPS_COUNT) {
		hm_warn("Error: count should not be more than MAX_ENCAPS_COUNT");
		return ENCAP_INTL_ERROR;
	}
	encaps->ulv_encaps = (struct user_lv_encap *)malloc(count * sizeof(struct user_lv_encap));
	if (encaps->ulv_encaps == NULL) {
		hm_warn("Error: malloc encap_list failed");
		return ENCAP_INTL_ERROR;
	}
	encaps->ulv_encaps_count = count;
	return ENCAP_NEXT_KV_OR_END;
}

static inline int encap_key_parser(const char *encap_str, uint32_t *encap_str_idx, char *key_str)
{
	int encap_state = encap_str_parser(encap_str, encap_str_idx, key_str);
	if (encap_state != ENCAP_STR_PARSE_DONE) {
		return encap_state;
	}
	return ENCAP_COLON;
}

static int encap_value_parser(const char *encap_str, uint32_t *encap_str_idx, uint32_t *type, uint32_t *value)
{
	uint32_t vl_start_index = 0;
	uint32_t vl_len = 0;
	encap_vl_str_parser(encap_str, encap_str_idx, &vl_start_index, &vl_len);
	int encap_state = encap_value_type(encap_str, vl_start_index);
	switch (encap_state) {
		case ENCAP_BOOL:
			*type = ENCAPS_BOOL_VALUE;
			encap_state = encap_vl_bool(encap_str, vl_start_index, vl_len, value);
			break;
		case ENCAP_INT:
			*type = ENCAPS_INT_VALUE;
			encap_state = encap_vl_int(encap_str, vl_start_index, vl_len, value);
			break;
		default:
			break;
	}
	return encap_state;
}

static inline int get_encap_key_value(const char *encap_str, uint32_t *encap_str_idx,
	char *key_str, uint32_t *type, uint32_t *value)
{
	white_space_eater(encap_str, encap_str_idx);
	int encap_state = encap_key_parser(encap_str, encap_str_idx, key_str);
	if (encap_state != ENCAP_COLON) {
		return encap_state;
	}
	encap_state = encaps_colon_parser(encap_str, encap_str_idx, encap_state);
	if (encap_state == ENCAP_FMT_ERROR) {
		return encap_state;
	}
	return encap_value_parser(encap_str, encap_str_idx, type, value);
}

static int encap_key_value_parser(const char *encap_str, uint32_t *encap_str_idx,
	struct user_lv_encaps *const encaps, uint32_t *encap_count_atc)
{
	if (*encap_count_atc >= encaps->ulv_encaps_count) {
		hm_warn("Error: Too many permission at %u, declare count is %d, \
		but actually at least %u\n", *encap_str_idx, encaps->ulv_encaps_count, *encap_count_atc + 1);
		return ENCAP_COUNT_ERROR;
	}

	struct user_lv_encap *new_encap = encaps->ulv_encaps + (*encap_count_atc);
	++(*encap_count_atc);

	uint32_t type = 0, value = 0;
	int encap_state = get_encap_key_value(encap_str, encap_str_idx, new_encap->key, &type, &value);
	if (encap_state != ENCAP_BOOL_PARSE_DONE && encap_state != ENCAP_INT_PARSE_DONE) {
		return encap_state;
	}
	new_encap->type = type;
	new_encap->value = value;
	new_encap->value_len = sizeof(new_encap->value);
	return ENCAP_NEXT_KV_OR_END;
}

static int encap_next_or_end_parser(const char *encap_str, uint32_t *encap_str_idx)
{
	white_space_eater(encap_str, encap_str_idx);
	switch (*(encap_str + *encap_str_idx)) {
		case ',':
			++(*encap_str_idx);
			return ENCAP_KEY_VALUE;
		case '}':
			++(*encap_str_idx);
			return ENCAP_END;
		default:
			hm_warn("Error: Invalid char, expect ',' or '}' at %u, \
			current char: '%c'\n",
				(*encap_str_idx),
				*(encap_str + *encap_str_idx));
			return ENCAP_FMT_ERROR;
	}
}

static inline int json_end_parser(const char *encap_str, uint32_t *encap_str_idx)
{
	white_space_eater(encap_str, encap_str_idx);
	if (*(encap_str + *encap_str_idx) != '}') {
		hm_warn("Error: Invalid char, expect '}' at %u, current char: '%c'\n",
			(*encap_str_idx), *(encap_str + *encap_str_idx));
		return ENCAP_FMT_ERROR;
	}
	return JSON_END;
}

static void encaps_warn(int encap_state)
{
	switch (encap_state) {
		case ENCAP_KEY_ERROR:
			hm_warn("Error: Parse encaps failed due to encap key error\n");
			break;
		case ENCAP_VALUE_ERROR:
			hm_warn("Error: Parse encaps failed due to encap value error\n");
			break;
		case ENCAP_COUNT_ERROR:
			hm_warn("Error: Parse encaps failed due to declared count of encaps can't match actual count\n");
			break;
		case ENCAP_REDUND_ERROR:
			hm_warn("Error: Parse encaps failed due to redunt encaps are declared in file\n");
			break;
		case ENCAP_FMT_ERROR:
			hm_warn("Error: Parse encaps failed, please check file format\n");
			break;
		case ENCAP_INTL_ERROR:
			hm_warn("Error: Parse encaps failed due to internal error\n");
			break;
		case ENCAP_PARAM_ERROR:
			hm_warn("Error: Parse encaps failed due to param error\n");
			break;
		default:
			hm_warn("Error: Unknown internal error occurs in Parsing encaps \n");
			break;
	}
}

static inline int process_parser_error_state(const char *encaps_str, int encap_state,
	struct user_lv_encaps *const encaps)
{
	hm_warn("Error: encaps state error state is %d, encaps str is %s\n", encap_state, encaps_str);
	encaps_warn(encap_state);
	if (encaps != NULL) {
		if (encaps->ulv_encaps != NULL) {
			free(encaps->ulv_encaps);
		}
		encaps->ulv_encaps = NULL;
		encaps->ulv_encaps_count = 0;
	}
	return E_HM_INVAL;
}

static int encaps_begin_format_parser(const char *encaps_str, uint32_t *encap_str_idx)
{
	int state = JSON_BEGIN;
	while (*(encaps_str + *encap_str_idx) != '\0') {
		switch (state) {
			case JSON_BEGIN:
				state = json_begin_parser(encaps_str, encap_str_idx);
				break;
			case ENCAP_HEADER:
				state = encap_header_parser(encaps_str, encap_str_idx);
				break;
			case ENCAP_BODY_BIGIN:
				state = encap_body_begin_parser(encaps_str, encap_str_idx);
				break;
			default:
				return state;
		}
	}
	return state;
}

static inline int encaps_begin_parser(const char *encap_str, uint32_t *encap_str_idx,
	struct user_lv_encaps *const encaps)
{
	int state = encaps_begin_format_parser(encap_str, encap_str_idx);
	if (state != ENCAP_COUNT) {
		return ENCAP_FMT_ERROR;
	}
	return encap_count_parser(encap_str, encap_str_idx, encaps);
}

static int encaps_kv_to_end_parser(const char *encap_str, uint32_t *encap_str_idx,
	struct user_lv_encaps *const encaps, uint32_t *encap_count_atc)
{
	int state = ENCAP_NEXT_KV_OR_END;
	while (*(encap_str + *encap_str_idx) != '\0') {
		switch (state) {
			case ENCAP_KEY_VALUE:
				state = encap_key_value_parser(encap_str, encap_str_idx, encaps, encap_count_atc);
				break;
			case ENCAP_NEXT_KV_OR_END:
				state = encap_next_or_end_parser(encap_str, encap_str_idx);
				break;
			case ENCAP_END:
				state = json_end_parser(encap_str, encap_str_idx);
				break;
			default:
				return state;
		}
	}
	return state;
}

static int encaps_check_after_end(struct user_lv_encaps *const encaps, uint32_t encap_count_atc)
{
	if (encaps->ulv_encaps_count != encap_count_atc) {
		hm_warn("Error: Encap count is illegal, declare count is %u, \
		but actually is %u\n", encaps->ulv_encaps_count, encap_count_atc);
		return ENCAP_COUNT_ERROR;
	}
	return ENCAP_REDUND_CHECK_DONE;
}

static inline int encaps_parser_params_check(const char *encap_str, struct user_lv_encaps *const encaps)
{
	if (encap_str == NULL || encaps == NULL || encaps->ulv_encaps != NULL || encaps->ulv_encaps_count != 0
		|| strlen(encap_str) > MAX_ENCAPS_STR_LEN) {
		return ENCAP_PARAM_ERROR;
	}
	return JSON_BEGIN;
}

int encaps_parser(const char *encaps_str, struct user_lv_encaps *const encaps)
{
	uint32_t encap_str_idx = 0, encap_count_atc = 0;
	int encap_state = encaps_parser_params_check(encaps_str, encaps);
	if (encap_state != JSON_BEGIN) {
		// If the parameter check fails, the encaps should not be released.
		return process_parser_error_state(encaps_str, encap_state, NULL);
	}
	encap_state = encaps_begin_parser(encaps_str, &encap_str_idx, encaps);
	if (encap_state != ENCAP_NEXT_KV_OR_END) {
		return process_parser_error_state(encaps_str, encap_state, encaps);
	}
	encap_state = encaps_kv_to_end_parser(encaps_str, &encap_str_idx, encaps, &encap_count_atc);
	if (encap_state != JSON_END) {
		return process_parser_error_state(encaps_str, encap_state, encaps);
	}
	encap_state = encaps_check_after_end(encaps, encap_count_atc);
	if (encap_state != ENCAP_REDUND_CHECK_DONE) {
		return process_parser_error_state(encaps_str, encap_state, encaps);
	}
	return E_HM_OK;
}
