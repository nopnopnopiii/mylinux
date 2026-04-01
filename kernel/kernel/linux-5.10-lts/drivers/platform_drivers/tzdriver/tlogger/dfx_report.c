/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: TEE Logging Subsystem, read the tee os log from log memory
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include "dfx_report.h"
#include <dfx/hiview_hisysevent.h>
#include <asm/cacheflush.h>
#include <linux/mm.h>
#include <linux/wait.h>
#include <linux/sched.h>
#include <linux/kthread.h>
#include <linux/kernel.h>
#include <securec.h>
#include "mailbox_mempool.h"
#include "tlogger.h"
#ifdef CONFIG_TEE_REBOOT
#include "reboot.h"
#endif
#include "tc_ns_log.h"
#include "tc_ns_client.h"
#include "internal_functions.h"
#include "smc_smp.h"

#define HIVIEW_DOMAIN_MAX_LEN 1024
#define HIVIEW_EVENT_MAX_LEN 1024
#define HIVIEW_KEY_MAX_LEN 1024
#define HIVIEW_KEY_TPYE_MAX_LEN 32
#define HIVIEW_VALUE_MAX_LEN 1024
#define HIVIEW_TIMESTAMP_MAX_LEN 32

static char hiview_domain[HIVIEW_DOMAIN_MAX_LEN] = {0};
static char hiview_event[HIVIEW_EVENT_MAX_LEN] = {0};
static char hiview_key[HIVIEW_KEY_MAX_LEN] = {0};
static char hiview_key_type[HIVIEW_KEY_TPYE_MAX_LEN] = {0};
static char hiview_value[HIVIEW_VALUE_MAX_LEN] = {0};
static char hiview_timestamp[HIVIEW_TIMESTAMP_MAX_LEN] = {0};

static struct log_buffer *g_dfx_report_buffer = NULL;
static uint32_t g_dfx_buffer_size = 0;

static struct task_struct *g_dfx_report_thread = NULL;
static DECLARE_WAIT_QUEUE_HEAD(dfx_report_wait_queue);
static int dfx_report_ready_flag = 0;

struct dfx_report_reader {
	uint32_t r_off;
	uint32_t r_loops;
};

static struct dfx_report_reader dfx_reader;

enum parse_status {
    READY_TO_PARSE_KEY,
    PARSE_KEY_SUCCESS,
    READY_TO_PARSE_VALUE,
    PARSE_VALUE_SUCCESS
};

static int32_t parse_key_type_string(const char *log, uint32_t log_len, uint32_t index,
    char *buffer, uint32_t buffer_len)
{
    int32_t len = 0;
	uint32_t type_start = index;

	if (index >= log_len) {
		tloge("key type start index out of range\n");
		return -1;
	}

    if (log[index++] != '[') {
		tloge("key type should start with quote sign\n");
        return -1;
	}

	type_start = index;
	/* len refers to real length of key type, not including the brace sign */
    while (index < log_len) {
		if (log[index] == ']') {
			if (len > buffer_len || len == 0) {
				tloge("key type buffer len is wrong, len=%u, buffer_len=%u\n", len, buffer_len);
				return -1;
			}
			if (memcpy_s(buffer, buffer_len, log + type_start, len) != EOK) {
				tloge("memcpy failed\n");
				return -1;
			}
			buffer[len] = '\0';
            return len + BRACKET_PAIR_COUNT;
		}
		index++;
		len++;
    }
    return -1;
}

static int32_t parse_key_string(const char *log, uint32_t log_len, uint32_t index,
    char *buffer, uint32_t buffer_len)
{
    int32_t len = 0;
	uint32_t key_start = 0;
	uint32_t type_len = 0;

	if (memset_s(hiview_key_type, sizeof(hiview_key_type), 0, sizeof(hiview_key_type)) != EOK) {
		tloge("reset hiview_key_type failed\n");
        return -1;
	}

	if (index >= log_len) {
		tloge("key start index out of range\n");
		return -1;
	}

    if (log[index++] != '"') {
		tloge("key should start with quote sign\n");
        return -1;
	}

	key_start = index;
	/* len refers to real length of key, not including the quote sign */
    while (index < log_len) {
		if (log[index] == '[') {
			type_len = parse_key_type_string(log, log_len, index, hiview_key_type, HIVIEW_KEY_TPYE_MAX_LEN);
			if (type_len == -1) {
				tloge("parse key type failed\n");
                return -1;
            }
			index += type_len;
			continue;
		} else if (log[index] == '"' || type_len > 0) {
			if (len > buffer_len || len == 0) {
				tloge("key buffer len is wrong, len=%u, buffer_len=%u\n", len, buffer_len);
				return -1;
			}
			if (memcpy_s(buffer, buffer_len, log + key_start, len) != EOK) {
				tloge("memcpy failed\n");
				return -1;
			}
			buffer[len] = '\0';
            return len + type_len + QUOTE_PAIR_COUNT;
		}
		index++;
		len++;
    }
    return -1;
}

static int32_t parse_value_string(const char *log, uint32_t log_len, uint32_t index,
    char *buffer, uint32_t buffer_len)
{
    int32_t len = 0;
	uint32_t value_start = 0;

	if (index >= log_len) {
		tloge("value start index out of range\n");
		return -1;
	}

    if (log[index++] != '"') {
		tloge("value should start with quote sign\n");
        return -1;
	}

	value_start = index;
	/* len refers to real length of value, not including the quote sign */
    while (index < log_len) {
        if (log[index] == '"') {
			if (len > buffer_len) {
				tloge("value buffer len is wrong, len=%u, buffer_len=%u\n", len, buffer_len);
				return -1;
			}
			if (memcpy_s(buffer, buffer_len, log + value_start, len) != EOK) {
				tloge("memcpy failed\n");
				return -1;
			}
			buffer[len] = '\0';
            return len + QUOTE_PAIR_COUNT;
		}
		index++;
		len++;
    }
    return -1;
}

static int32_t parse_domain_event_string(const char *log, uint32_t log_len, uint32_t index)
{
	int32_t len = 0;
	int32_t total_len = 0;
	uint32_t domain_start = 0;
	uint32_t event_start = 0;

	if (index >= log_len) {
		tloge("domain event start index out of range\n");
		return -1;
	}

    if (log[index++] != '[') {
		tloge("domain event should start with bracket sign\n");
        return -1;
	}
	
	domain_start = index;
	/* len refers to real length of domain/event, not including the comma and brace sign */
	while (index < log_len) {
        if (log[index] == ',') {
			if (len >= HIVIEW_DOMAIN_MAX_LEN - 1 || len == 0) {
				tloge("domain buffer len is wrong, len=%u, buffer_len=%u\n", len, HIVIEW_DOMAIN_MAX_LEN);
				return -1;
			}
			if (memcpy_s(hiview_domain, HIVIEW_DOMAIN_MAX_LEN, log + domain_start, len) != EOK) {
				return -1;
			}
			total_len += len;
			hiview_domain[len] = '\0';
			len = -1;
			event_start = index + 1;
		} else if (log[index] == ']') {
			if (len >= HIVIEW_EVENT_MAX_LEN - 1 || len == 0) {
				tloge("event buffer len is wrong, len=%u, buffer_len=%u\n", len, HIVIEW_EVENT_MAX_LEN);
				return -1;
			}
			if (memcpy_s(hiview_event, HIVIEW_EVENT_MAX_LEN, log + event_start, len) != EOK) {
				tloge("memcpy failed\n");
				return -1;
			}
			total_len += len;
			hiview_event[len] = '\0';
            return total_len + BRACKET_PAIR_COUNT + COMMA_COUNT;
		}
		index++;
		len++;
    }

	return -1;
}

static int32_t parse_timestamp_string(const char *log, uint32_t log_len, uint32_t index)
{
	int32_t len = 0;
	uint32_t timestamp_start = 0;

	if (index >= log_len) {
		tloge("timestamp start index out of range\n");
		return -1;
	}

    if (log[index++] != '[') {
		tloge("timestamp should start with bracket sign\n");
        return -1;
	}
	
	timestamp_start = index;
	/* len refers to real length of timestamp, not including the brace sign */
	while (index < log_len) {
       if (log[index] == ']') {
			if (len >= HIVIEW_TIMESTAMP_MAX_LEN - 1) {
				tloge("timestamp buffer len is wrong, len=%u, buffer_len=%u\n", len, HIVIEW_TIMESTAMP_MAX_LEN);
				return -1;
			}
			if (memcpy_s(hiview_timestamp, HIVIEW_TIMESTAMP_MAX_LEN, log + timestamp_start, len) != EOK) {
				tloge("memcpy failed\n");
				return -1;
			}
			hiview_timestamp[len] = '\0';
            return len + BRACKET_PAIR_COUNT;
		}
		index++;
		len++;
    }

	return -1;
}

static int32_t put_hisysevent_param(struct hiview_hisysevent *event)
{
	int32_t ret = 0;
	uint32_t type_len = 0;
	long long integer_value = 0;

	type_len = strnlen(hiview_key_type, HIVIEW_KEY_TPYE_MAX_LEN);
	if (type_len == 0) {
		return hisysevent_put_string(event, hiview_key, hiview_value);
	}

	if (strncmp(hiview_key_type, DFX_KEY_TYPE_INTEGER, HIVIEW_KEY_TPYE_MAX_LEN) == 0) {
		ret = kstrtoll(hiview_value, 10, &integer_value);
		if (ret != 0) {
			tloge("kstrtoll failed, ret=%d\n", ret);
            return -1;
		}
        return hisysevent_put_integer(event, hiview_key, integer_value);
    } else if (strncmp(hiview_key_type, DFX_KEY_TYPE_STRING, HIVIEW_KEY_TPYE_MAX_LEN) == 0) {
		return hisysevent_put_string(event, hiview_key, hiview_value);
	} else {
		tloge("hiview_key_type is invalid, give up\n");
		return -1;
	}

	return -1;
}

static bool parse_report_log(struct hiview_hisysevent *event, const char *log, uint32_t log_len)
{
	int ret = 0;

    if (log[0] != '{' || log[log_len - 1] != '}') {
        tloge("miss brace pair\n");
        return false;
    }

    uint32_t index = 1;
    uint32_t key_value_len = 0;
    enum parse_status status = READY_TO_PARSE_KEY;
    while (index < log_len) {
        switch (status) {
		case READY_TO_PARSE_KEY: {
			key_value_len = parse_key_string(log, log_len, index, hiview_key, HIVIEW_KEY_MAX_LEN);
			if (key_value_len == -1) {
				tloge("parse key failed\n");
				return false;
			}
			index += key_value_len - 1;
			status = PARSE_KEY_SUCCESS;
			break;
		}
		case PARSE_KEY_SUCCESS: {
			if (log[index] != ':') {
				tloge("miss colon after parse key %c\n", log[index]);
				return false;
			}
			status = READY_TO_PARSE_VALUE;
			break;
		}
		case READY_TO_PARSE_VALUE: {
			key_value_len = parse_value_string(log, log_len, index, hiview_value, HIVIEW_VALUE_MAX_LEN);
			if (key_value_len == -1) {
				tloge("parse value failed\n");
				return false;
			}
			index += key_value_len - 1;
			status = PARSE_VALUE_SUCCESS;
			break;
		}
		case PARSE_VALUE_SUCCESS: {
			ret = put_hisysevent_param(event);
			if (ret != 0) {
				tloge("failed to put param to hisysevent, ret=%d", ret);
				return false;
			}
			if (log[index] == ',') {
				status = READY_TO_PARSE_KEY;
			} else if (log[index] == '}') {
				return true;
			} else {
				tloge("miss comma or close brace after parse key\n");
				return false;
			}
			break;
		}
		default:
			tloge("invalid parse status %d\n", status);
			return false;
        }
        index++;
    }

    return false;
}

static struct hiview_hisysevent *create_hiview_event(uint8_t event_type)
{
	struct hiview_hisysevent *event = NULL;
	if (event_type == FAULT_TEE) {
		event = hisysevent_create(hiview_domain, hiview_event, FAULT);
	} else if (event_type == STATISTIC_TEE) {
		event = hisysevent_create(hiview_domain, hiview_event, STATISTIC);
	} else if (event_type == SECURITY_TEE) {
		event = hisysevent_create(hiview_domain, hiview_event, SECURITY);
	} else if (event_type == BEHAVIOR_TEE) {
		event = hisysevent_create(hiview_domain, hiview_event, BEHAVIOR);
	} else {
		tloge("invalid event type: %u\n", event_type);
		return NULL;
	}

	return event;
}

static bool is_tee_domain()
{
	return (strncmp(hiview_domain, DOMAIN_TEE, HIVIEW_DOMAIN_MAX_LEN) == 0);
}

/* msg format: [DOMAIN,EVENT][TIMESTAMP]{"KEY1":"VALUE1","KEY2":"VALUE2"...} */
static int report_to_hiview(const char *msg, uint32_t msg_len, uint8_t event_type)
{
	int32_t domain_event_count = 0;
	int32_t timestamp_count = 0;
	int32_t log_start_index = 0;
	struct hiview_hisysevent *event = NULL;
    int ret = 0;

	domain_event_count = parse_domain_event_string(msg, msg_len, 0);
	if (domain_event_count == -1) {
		tloge("parse domain event failed\n");
        return -EINVAL;
	}
	log_start_index += domain_event_count;

	timestamp_count = parse_timestamp_string(msg, msg_len, domain_event_count);
	if (timestamp_count == -1) {
		tloge("parse timestamp failed\n");
        return -EINVAL;
	}
	log_start_index += timestamp_count;

	event = create_hiview_event(event_type);
    if (!event) {
        tloge("failed to create event\n");
        return -EINVAL;
    }

	/* timestamp_count == BRACKET_PAIR_COUN means timestamp is empty */
	if (timestamp_count > BRACKET_PAIR_COUNT && is_tee_domain()) {
		ret = hisysevent_put_string(event, TEE_TIMESTAMP_EVENT, hiview_timestamp);
		if (ret != 0) {
			tloge("failed to put timestamp string to event, ret=%d", ret);
			return -EINVAL;
		}
	}

	if (!parse_report_log(event, msg + log_start_index, msg_len - log_start_index)) {
		tloge("parse report log failed\n");
        hisysevent_destroy(&event);
        return -EINVAL;
	}

    ret = hisysevent_write(event);
	if (ret != 0)
        tloge("failed to write event, ret=%d\n", ret);

    hisysevent_destroy(&event);

	return ret;
}

static int register_dfx_report_mem_to_teeos(uint64_t mem_addr, uint32_t mem_len, bool is_cache_mem)
{
	struct tc_ns_smc_cmd smc_cmd = { {0}, 0 };
	struct mb_cmd_pack *mb_pack = NULL;
	int ret;

	mb_pack = mailbox_alloc_cmd_pack();
	if (!mb_pack) {
		tloge("mailbox alloc failed\n");
		return -ENOMEM;
	}

	smc_cmd.cmd_type = CMD_TYPE_GLOBAL;
	smc_cmd.cmd_id = GLOBAL_CMD_ID_REGISTER_DFX_REPORT_MEM;
	mb_pack->operation.paramtypes = teec_param_types(
		TEE_PARAM_TYPE_VALUE_INPUT,
		TEE_PARAM_TYPE_VALUE_INPUT,
		TEE_PARAM_TYPE_VALUE_INPUT,
		TEE_PARAM_TYPE_NONE);
	mb_pack->operation.params[0].value.a = (uint32_t)mem_addr;
	mb_pack->operation.params[0].value.b = (uint32_t)(mem_addr >> ADDR_TRANS_NUM);
	mb_pack->operation.params[1].value.a = mem_len;
	/*
	 * is_cache_mem: true, teeos map this memory for cache
	 * style; or else map to no cache style
	 */
	mb_pack->operation.params[2].value.a = is_cache_mem;

	smc_cmd.operation_phys = (uint32_t)mailbox_virt_to_phys((uintptr_t)&mb_pack->operation);
	smc_cmd.operation_h_phys =
		(uint32_t)((uint64_t)mailbox_virt_to_phys((uintptr_t)&mb_pack->operation) >> ADDR_TRANS_NUM);

	ret = tc_ns_smc(&smc_cmd);

	mailbox_free(mb_pack);
	if (ret != 0)
		tloge("Send log mem info failed, ret = %d\n", ret);

	return ret;
}

static void* retry_alloc_dfx_report_mem(void)
{
	void *addr = NULL;
	addr = (void *)__get_free_pages(GFP_KERNEL | __GFP_ZERO, get_order(DFX_REPORT_SHARED_MEM_RETRY_SIZE));
    if (addr == NULL) {
		tloge("alloc dfx report mem retry failed\n");
		return NULL;
    }

    return addr;
}

static void* alloc_dfx_report_mem(void)
{
	void *addr = NULL;
	addr = (void *)__get_free_pages(GFP_KERNEL | __GFP_ZERO, get_order(DFX_REPORT_SHARED_MEM_SIZE));
    if (addr == NULL) {
		tloge("alloc dfx report mem failed\n");
		addr = retry_alloc_dfx_report_mem();
		if (addr == NULL)
			return NULL;

		g_dfx_buffer_size = DFX_REPORT_SHARED_MEM_RETRY_SIZE;
    } else {
		g_dfx_buffer_size = DFX_REPORT_SHARED_MEM_SIZE;
	}

    return addr;
}

int register_dfx_report_mem(void)
{
	int ret;
    void *addr = NULL;

	addr = alloc_dfx_report_mem();
    if (addr == NULL) {
        return -ENOMEM;
	}

	uint64_t dfx_report_paddr = (uint64_t)virt_to_phys(addr);

	ret = register_dfx_report_mem_to_teeos(dfx_report_paddr, g_dfx_buffer_size, true);
    if (ret != 0) {
        tloge("register dfx report mem failed\n");
		free_pages(addr, get_order(g_dfx_buffer_size));
		g_dfx_buffer_size = 0;
		return ret;
    }

	g_dfx_report_buffer = (struct log_buffer *)addr;

	return 0;
}

static struct log_item *get_next_dfx_report_item(const unsigned char *buffer_start,
	uint32_t max_len, uint32_t read_pos, uint32_t scope_len, uint32_t *pos)
{
	uint32_t i = 0;
	struct log_item *item = NULL;
	uint32_t max_size;

	if ((read_pos + scope_len) > max_len)
		return NULL;

	while ((i + sizeof(*item) + LOG_ITEM_LEN_ALIGN) <= scope_len) {
		*pos = read_pos + i;
		item = (struct log_item *)(uintptr_t)(buffer_start + read_pos + i);
		if ((uintptr_t)item % FOUR_BYTE_ALIGN_COEFFICIENT != 0)
			return NULL;

		max_size = (((scope_len - i) > DFX_ITEM_MAX_LEN) ?
			DFX_ITEM_MAX_LEN : (scope_len - i));
		if (check_log_item_validite(item, max_size))
			break;

		i += LOG_ITEM_LEN_ALIGN;
		item = NULL;
	}

	return item;
}

static void parse_dfx_item(struct log_buffer *dfx_buffer, uint32_t start_pos, uint32_t end_pos)
{
	struct log_item *dfx_log_item = NULL;
	int ret = 0;

	while (start_pos < end_pos) {
		/*
		 * The dfx item to be processed exceeds the buffer size, the
		 * data that the reader was about to read has been overwritten.
		 */
		if (dfx_buffer->flag.write_loops > (dfx_reader.r_loops + 1) ||
			((dfx_buffer->flag.write_loops == (dfx_reader.r_loops + 1)) &&
			(start_pos < dfx_buffer->flag.last_pos)))
			break;

		dfx_log_item = get_next_dfx_report_item(dfx_buffer->buffer_start, dfx_buffer->flag.max_len,
		    start_pos, end_pos - start_pos, &start_pos);
		if (dfx_log_item == NULL) {
			tloge("get next log item failed\n");
			break;
		}

		start_pos += dfx_log_item->buffer_len + sizeof(*dfx_log_item);
		/* length of log_buffer has been checked in get_next_dfx_report_item */
		ret = report_to_hiview(dfx_log_item->log_buffer, dfx_log_item->real_len, dfx_log_item->reserved[0]);
		if (ret != 0)
			tloge("report %s to hiview failed\n", dfx_log_item->log_buffer);
	}
}

static void trigger_parse_dfx(struct log_buffer *dfx_buffer, uint32_t last_pos, uint32_t write_loops)
{
	uint32_t max_len = dfx_buffer->flag.max_len;

	/* same loops */
	if (write_loops == dfx_reader.r_loops) {
		parse_dfx_item(dfx_buffer, dfx_reader.r_off, last_pos);
		dfx_reader.r_off = last_pos;
		return;
	}

    /*
	 * The dfx item to be processed exceeds the buffer size,
	 * start from last_pos to make sure the dfx item order is correct.
	 */
	if (write_loops > (dfx_reader.r_loops + 1) ||
		((write_loops == (dfx_reader.r_loops + 1)) &&
		(dfx_reader.r_off < last_pos))) {
		dfx_reader.r_off = last_pos;
		dfx_reader.r_loops = write_loops - 1;
	}

	parse_dfx_item(dfx_buffer, dfx_reader.r_off, max_len);
	dfx_reader.r_loops = write_loops;
	dfx_reader.r_off = 0;
	parse_dfx_item(dfx_buffer, 0, last_pos);
	dfx_reader.r_off = last_pos;
}

int dfx_report_memory_poller(void *dfx_mem)
{
	uint32_t ret = 0;
	uint32_t last_pos = 0;
	uint32_t write_loops = 0;
	struct log_buffer *dfx_buffer = (struct log_buffer *)dfx_mem;
	struct log_item *dfx_log_item = NULL;

	if (dfx_buffer == NULL) {
		tloge("poller: dfx_buffer is null\n");
		return -1;
	}

	while (!kthread_should_stop()) {
		if (!dfx_report_ready_flag) {
			dfx_buffer->flag.reserved[DFX_THREAD_STATUS_LOG_FLAG_INDEX] = DFX_REPORT_THREAD_BLOCKED;
            wait_event_interruptible(dfx_report_wait_queue, dfx_report_ready_flag);
        }

		/* TEE will not call spi_notify_dfx_report while poller is working */
		dfx_buffer->flag.reserved[DFX_THREAD_STATUS_LOG_FLAG_INDEX] = DFX_REPORT_THREAD_WORKING;

		/* save snapshot of dfx_buffer as the target of dfx_reader */
		last_pos = dfx_buffer->flag.last_pos;
		write_loops = dfx_buffer->flag.write_loops;
		trigger_parse_dfx(dfx_buffer, last_pos, write_loops);

		dfx_buffer->flag.reserved[DFX_READER_POS_LOG_FLAG_INDEX] = dfx_reader.r_off;
		dfx_buffer->flag.reserved[DFX_READER_LOOPS_LOG_FLAG_INDEX] = dfx_reader.r_loops;

		/* compare current dfx_buffer flag with reader, last_pos may be changed by TEE during trigger_parse_dfx() */
		if (dfx_buffer->flag.last_pos != dfx_reader.r_off || dfx_buffer->flag.write_loops != dfx_reader.r_loops) {
			/* TEE wakeup may be missed, continue parse dfx */
			continue;
		}

		dfx_report_ready_flag = 0;
	}

    return 0;
}

void wakeup_dfx_report_poller(void)
{
	struct log_buffer *dfx_buffer = g_dfx_report_buffer;
	if (dfx_buffer == NULL || g_dfx_report_thread == NULL) {
		return;
	}

	uint32_t last_pos = dfx_buffer->flag.last_pos;
	uint32_t write_loops = dfx_buffer->flag.write_loops;
	if (last_pos != dfx_reader.r_off || write_loops != dfx_reader.r_loops) {
		dfx_report_ready_flag = 1;
    	wake_up_interruptible(&dfx_report_wait_queue);
	}
}

void init_dfx_report_thread(void)
{
	if (g_dfx_report_buffer == NULL) {
		tloge("dfx report buffer is NULL\n");
		return;
	}

    errno_t ret_s = memset_s(&dfx_reader, sizeof(dfx_reader), 0, sizeof(dfx_reader));
    if (ret_s != EOK) {
        tloge("init dfx_reader failed\n");
        return;
    }

	g_dfx_report_thread = kthread_run(dfx_report_memory_poller, g_dfx_report_buffer, "dfx_report_memory_poller");
	if (IS_ERR(g_dfx_report_thread)) {
		tloge("failed to start dfx report thread\n");
		return;
	}

	tlogi("init dfx report thread success\n");
}