/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2017-2021. All rights reserved.
 * Description: aios dev drvier to communicate with sensorhub lpc app
 * Create: 2024-11-30
 */
 
#include "smart_lpc_dev.h"
 
#include <asm/io.h>
#include <securec.h>
#include <platform_include/smart/linux/base/ap/protocol.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/notifier.h>
#include <linux/uaccess.h>
#include <linux/module.h>
#include <linux/err.h>
#include <linux/time.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include <linux/kfifo.h>
#include <linux/debugfs.h>
#include <linux/io.h>
#include <linux/delay.h>
#include <linux/syscalls.h>
#include <linux/completion.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/miscdevice.h>
#include <linux/of_address.h>
#include <linux/device.h>
#include <linux/poll.h>
#include "inputhub_api/inputhub_api.h"
#include <platform_include/smart/linux/iomcu_status.h>
#include "shmem/shmem.h"
#include "uniform_id.h"
#ifdef CONFIG_FFRT_HTS
#include "hts_interface.h"
#include "ffrt_configs.h"
#endif

#define LPC_DEV_COMPAT_STR "hisilicon,lpc-dev"

#define lpc_log_info(msg...) pr_info("[I/SMART_LPC]" msg)
#define lpc_log_err(msg...)  pr_err("[E/SMART_LPC]" msg)
#define lpc_log_warn(msg...) pr_warn("[W/SMART_LPC]" msg)
#define LPC_INVALID_USERID   0xFFFFFFFF
#define LPC_WAIT_TMOUT       2000 /* ms */
#ifdef __LLT_UT__
#define STATIC
#else
#define STATIC static
#endif

struct lpc_user_t {
	struct list_head     list;
	struct list_head 	 session_list;
	struct list_head     fd_list;
	struct kfifo read_kfifo;
	wait_queue_head_t read_wait;         /* for read */
	unsigned int read_flag;
	u32 user_id;
	u32 user_cnt;
	struct completion ioctl_sync_complete;
	struct mutex read_mutex;        /* Used to protect ops on read */
	struct mutex ioctl_mutex;       /* Used to protect ops on ioctl */
	u32 ioctl_ret_code;
	int sh_recover_flag;
};

enum session_state {
	SESSION_STATE_IDLE = 0,
	SESSION_STATE_CREATED,
	SESSION_STATE_STOPED,
    SESSION_STATE_RUNNING,
};

struct lpc_session_node {
	struct list_head     list;
	u32 session_id;
	enum session_state state;
	struct lpc_set_node_config_t set_node_config_param;
	struct lpc_update_node_config_t update_node_config_param;
	bool is_update_config;
};

struct lpc_fd_node {
	struct list_head     list;
	void *fd;
};

struct lpc_read_data_t {
	unsigned int recv_len;
	void *p_recv;
};

typedef int (*lpc_ioctl_ops_f)(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg);
typedef int (*lpc_resp_ops_f)(struct pkt_subcmd_resp *p_resp);

struct lpc_ioctl_ops {
	unsigned int cmd;
	lpc_ioctl_ops_f ops;
};

struct lpc_resp_ops {
	unsigned int cmd;
	unsigned int resp_len;
	lpc_resp_ops_f ops;
	unsigned int tag;
};
/* lpc ioctl func */
STATIC int ioctl_create_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg);
STATIC int ioctl_start_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg);
STATIC int ioctl_set_node_config(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg);
STATIC int ioctl_stop_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg);
STATIC int ioctl_destroy_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg);
STATIC int ioctl_update_node_config(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg);

/* lpc app resp func */
STATIC int resp_session_upload(struct pkt_subcmd_resp *p_resp);
STATIC int resp_get_ret_code(struct pkt_subcmd_resp *p_resp);

STATIC struct lpc_ioctl_ops g_lpc_ioctl_ops[] = {
	{LPC_IOCTL_CREATE_SESSION, ioctl_create_session},
	{LPC_IOCTL_START_SESSION, ioctl_start_session},
	{LPC_IOCTL_SET_NODE_CONFIG, ioctl_set_node_config},
	{LPC_IOCTL_STOP_SESSION, ioctl_stop_session},
	{LPC_IOCTL_DESTROY_SESSION, ioctl_destroy_session},
	{LPC_IOCTL_UPDATE_NODE_CONFIG, ioctl_update_node_config},
};

STATIC struct lpc_resp_ops g_lpc_resp_ops[] = {
	{SUB_CMD_LPC_SESSION_UPLOAD, 0, resp_session_upload, TAG_LPC},
	{SUB_CMD_HTS_LITE_CREATE_SESSION, sizeof(struct hts_lite_resp_t), resp_get_ret_code, TAG_HTS_LITE},
	{SUB_CMD_HTS_LITE_START_SESSION, sizeof(struct hts_lite_resp_t), resp_get_ret_code, TAG_HTS_LITE},
	{SUB_CMD_HTS_LITE_STOP_SESSION, sizeof(struct hts_lite_resp_t), resp_get_ret_code, TAG_HTS_LITE},
	{SUB_CMD_HTS_LITE_SET_NODE_CONFIG, sizeof(struct hts_lite_resp_t), resp_get_ret_code, TAG_HTS_LITE},
	{SUB_CMD_HTS_LITE_DESTORY_SESSION, sizeof(struct hts_lite_resp_t), resp_get_ret_code, TAG_HTS_LITE},
	{SUB_CMD_HTS_LITE_UPDATE_CONFIG, sizeof(struct hts_lite_resp_t), resp_get_ret_code, TAG_HTS_LITE},
};

#define  LPC_DFA_SESSION   2
STATIC u32 g_self_recovery_session_arr[] = {LPC_DFA_SESSION};

enum lpc_read_state {
	LPC_READ_UPDATE_OFF,
	LPC_READ_UPDATE_READY,
};

#define LPC_MAX_USER_NUM              1

struct lpc_priv_t {
	struct list_head user_list;      /* support multi process */
	struct device *self;            /* self device. */
	struct mutex lpc_mutex;         /* Used to protect ops on ref_cnt/sh_recover_flg */
	struct mutex user_mutex;        /* Used to protect ops on user_list */
	int ref_cnt;
	struct lpc_user_t lpc_user_arr[LPC_MAX_USER_NUM];
};

#define LPC_READ_CACHE_COUNT          5
#define LPC_DEV_MAX_UPLOAD_LEN        0x1000

static struct lpc_priv_t g_lpc_priv = { 0 };

STATIC inline unsigned int lpc_dev_get_ioctl_ops_num(void)
{
	return (sizeof(g_lpc_ioctl_ops) / sizeof(struct lpc_ioctl_ops));
}

STATIC inline unsigned int lpc_dev_get_resp_ops_num(void)
{
	return (sizeof(g_lpc_resp_ops) / sizeof(struct lpc_resp_ops));
}

STATIC bool is_lpc_user_in_list(struct lpc_user_t *lpc_user)
{
	struct list_head *pos = NULL;
	struct lpc_user_t *temp_lpc_user = NULL;
	mutex_lock(&g_lpc_priv.user_mutex);
	list_for_each(pos, &g_lpc_priv.user_list) {
		temp_lpc_user = container_of(pos, struct lpc_user_t, list);
		if (temp_lpc_user == lpc_user) {
			mutex_unlock(&g_lpc_priv.user_mutex);
			return true;
		}
	}
	mutex_unlock(&g_lpc_priv.user_mutex);
	return false;
}

STATIC bool is_file_in_fd_list(struct lpc_user_t *lpc_user, struct file *file)
{
	struct list_head *pos = NULL;
	struct lpc_fd_node *temp_lpc_fd = NULL;
	list_for_each(pos, &lpc_user->fd_list) {
        temp_lpc_fd = container_of(pos, struct lpc_fd_node, list);
        if (temp_lpc_fd->fd == (void *)(uintptr_t)file)
			return true;
	}
	return false;
}

STATIC bool delete_lpc_fd(struct lpc_user_t *lpc_user, struct file *file)
{
	struct lpc_fd_node *fd_node = NULL;
	struct lpc_fd_node *next_fd_node = NULL;
	list_for_each_entry_safe(fd_node, next_fd_node, &lpc_user->fd_list, list) {
		if (fd_node->fd == (void *)(uintptr_t)file) {
			list_del(&(fd_node->list));
			kfree(fd_node);
			fd_node = NULL;
			return true;	
		}
	}
	return false;
}

STATIC struct lpc_user_t *find_lpc_user(unsigned int user_target)
{
	struct list_head *pos = NULL;
	struct lpc_user_t *lpc_user = NULL;
	mutex_lock(&g_lpc_priv.user_mutex);
	list_for_each(pos, &g_lpc_priv.user_list) {
		lpc_user = container_of(pos, struct lpc_user_t, list);
		if (lpc_user == NULL) {
			continue;
		}
		if (user_target == lpc_user->user_id) {
			mutex_unlock(&g_lpc_priv.user_mutex);
			return lpc_user;
		}
	}
	mutex_unlock(&g_lpc_priv.user_mutex);
	return NULL;
}

STATIC struct lpc_session_node *find_session_node(struct lpc_user_t *user, u32 session_id)
{
	struct list_head *pos = NULL;
	struct lpc_session_node *session_node = NULL;
	list_for_each(pos, &user->session_list) {
        session_node = container_of(pos, struct lpc_session_node, list);
        if (session_node == NULL) {
			continue;
		}
		if (session_id == session_node->session_id)
			return session_node;
	}
	return NULL;
}

STATIC void smart_lpc_wait_init(struct completion *p_wait)
{
	if (p_wait == NULL) {
		lpc_log_err("smart lpc wait init: wait NULL\n");
		return;
	}

	init_completion(p_wait);
}

STATIC void smart_lpc_complete(struct completion *p_wait)
{
	if (p_wait == NULL) {
		lpc_log_warn("smart lpc complete: wait NULL\n");
		return;
	}

	complete(p_wait);
}

STATIC int smart_lpc_wait_completion(struct completion *p_wait, unsigned int tm_out)
{
	if (p_wait == NULL) {
		lpc_log_err("smart lpc wait completion: wait NULL\n");
		return -EFAULT;
	}

	lpc_log_info("smart lpc wait completion: waitting\n");
	if (tm_out != 0) {
		if (wait_for_completion_interruptible_timeout(
		    p_wait, msecs_to_jiffies(tm_out)) == 0) {
			lpc_log_warn("smart lpc wait completion: wait timeout\n");
			return -ETIMEOUT;
		}
	} else {
		if (wait_for_completion_interruptible(p_wait)) {
			lpc_log_warn("smart lpc wait completion: wait interrupted.\n");
			return -EFAULT;
		}
	}

	return 0;
}

STATIC int resp_get_ret_code(struct pkt_subcmd_resp *p_resp)
{
	struct hts_lite_resp_t *p_common_resp = NULL;
	u32 sub_cmd = p_resp->subcmd;
	struct lpc_user_t *lpc_user = NULL;
	int ret;

	p_common_resp = (struct hts_lite_resp_t *)(p_resp + 1);
	lpc_user = find_lpc_user(p_common_resp->user_id);
	if (lpc_user == NULL) {
		lpc_log_err("%s: invalid user id[0x%x]\n", __func__, p_common_resp->user_id);
        return -1;
	}

	ret = memcpy_s(&lpc_user->ioctl_ret_code, sizeof(u32), &(p_common_resp->ret_code), sizeof(u32));
	if (ret != EOK)
		lpc_log_err("%s memcpy buffer fail, ret[%d]\n", __func__, ret);

	lpc_log_info("session [0x%x] subcmd [0x%x] ret_code [0x%x]\n", p_common_resp->session_id, sub_cmd,
		p_common_resp->ret_code);
	smart_lpc_complete(&lpc_user->ioctl_sync_complete);

	return ret;
}

STATIC int ioctl_update_node_config(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg)
{
	int ret;
	u32 ret_code;
	struct hts_lite_msg lpc_ioctl_param = {0};
	struct lpc_session_node *session_node = NULL;
	u32 session_id;
	if (arg == 0) {
		lpc_log_err("[%s] arg NULL.\n", __func__);
		return -EFAULT;
	}
	lpc_ioctl_param.user_id = lpc_user->user_id;
	if (copy_from_user((void *)&(lpc_ioctl_param.update_node_config_param), (void *)((uintptr_t)arg), sizeof(struct lpc_update_node_config_t))) {
		lpc_log_err("[%s]copy_from_user error\n", __func__);
		return -EFAULT;
	}
	session_id = lpc_ioctl_param.update_node_config_param.session_id;
	lpc_ioctl_param.session_id = session_id;
	session_node = find_session_node(lpc_user, session_id);
	if (session_node == NULL) {
		lpc_log_err("[%s]can not find session id[%d] node\n", __func__, session_id);
		return -EFAULT;
	}
	if (session_node->state != SESSION_STATE_RUNNING) {
		lpc_log_err("[%s]session id[%d] state[%d] is not running\n", __func__, session_id, session_node->state);
        return -EFAULT;
	}
	if (send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_UPDATE_CONFIG,
				 (char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg))) {
		lpc_log_err("[%s]send cmd error\n", __func__);
		return -EFAULT;
	}

	ret = smart_lpc_wait_completion(&lpc_user->ioctl_sync_complete, LPC_WAIT_TMOUT);
	if (ret) {
		lpc_log_err("[%s]wait timeout\n", __func__);
		return -EFAULT;
	}

	ret = memcpy_s((void *)(&ret_code), sizeof(u32),
		       (void *)(&lpc_user->ioctl_ret_code), sizeof(u32));
	if (ret != EOK) {
		lpc_log_err("%s memcpy resp buffer fail, ret[%d]\n", __func__, ret);
		return -EFAULT;
	}
	lpc_log_info("[%s]ioctl session[%d] update node[%d] config ret:%d\n", __func__, session_id,
				  lpc_ioctl_param.update_node_config_param.node_type, ret_code);
	if (ret_code != EOK) {
		lpc_log_err("[%s]ioctl ret_code fail\n", __func__);
		return -EFAULT;
    }
	ret = memcpy_s(&(session_node->update_node_config_param), sizeof(struct lpc_update_node_config_t),
				 &(lpc_ioctl_param.update_node_config_param), sizeof(struct lpc_update_node_config_t));
	if (ret != 0) {
		lpc_log_err("%s memcpy update_node_config_param fail, ret[%d]\n", __func__, ret);
        return -EFAULT;
    }
	session_node->is_update_config = true;
	lpc_user->ioctl_ret_code = 0xFF;
	return 0;
}

STATIC int ioctl_destroy_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg)
{
	int ret;
	u32 ret_code;
	struct hts_lite_msg lpc_ioctl_param = {0};
	struct lpc_session_node *session_node = NULL;
	u32 session_id;
	if (arg == 0) {
		lpc_log_err("[%s] arg NULL.\n", __func__);
		return -EFAULT;
	}
	lpc_ioctl_param.user_id = lpc_user->user_id;
	if (copy_from_user((void *)&(lpc_ioctl_param.destory_session_param), (void *)((uintptr_t)arg), sizeof(struct lpc_destory_session_t))) {
		lpc_log_err("[%s]copy_from_user error\n", __func__);
		return -EFAULT;
	}
	session_id = lpc_ioctl_param.destory_session_param.session_id;
	lpc_ioctl_param.session_id = session_id;
	session_node = find_session_node(lpc_user, session_id);
	if (session_node == NULL) {
		lpc_log_err("[%s]can not find session id[%d] node\n", __func__, session_id);
		return 0;
	}
	if (send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_DESTORY_SESSION,
				 (char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg))) {
		lpc_log_err("[%s]send cmd error\n", __func__);
		return -EFAULT;
	}

	ret = smart_lpc_wait_completion(&lpc_user->ioctl_sync_complete, LPC_WAIT_TMOUT);
	if (ret) {
		lpc_log_err("[%s]wait timeout\n", __func__);
		return -EFAULT;
	}

	ret = memcpy_s((void *)(&ret_code), sizeof(u32),
		       (void *)(&lpc_user->ioctl_ret_code), sizeof(u32));
	if (ret != EOK) {
		lpc_log_err("%s memcpy resp buffer fail, ret[%d]\n", __func__, ret);
		return -EFAULT;
	}

	if (ret_code != EOK) {
		lpc_log_err("[%s]ioctl ret_code fail\n", __func__);
		return -EFAULT;
    }
	session_node->state = SESSION_STATE_IDLE;
	list_del(&(session_node->list));
	kfree(session_node);
	session_node = NULL;
	lpc_user->ioctl_ret_code = 0xFF;
	return 0;
}

STATIC int ioctl_stop_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg)
{
	int ret;
	u32 ret_code;
	struct hts_lite_msg lpc_ioctl_param = {0};
	struct lpc_session_node *session_node = NULL;
	u32 session_id;
	if (arg == 0) {
		lpc_log_err("[%s] arg NULL.\n", __func__);
		return -EFAULT;
	}
	lpc_ioctl_param.user_id = lpc_user->user_id;
	if (copy_from_user((void *)&(lpc_ioctl_param.stop_session_param), (void *)((uintptr_t)arg), sizeof(struct lpc_stop_session_t))) {
		lpc_log_err("[%s]copy_from_user error\n", __func__);
		return -EFAULT;
	}
	session_id = lpc_ioctl_param.stop_session_param.session_id;
	lpc_ioctl_param.session_id = session_id;
	session_node = find_session_node(lpc_user, session_id);
	if (session_node == NULL) {
		lpc_log_warn("[%s]can not find session id[%d] node\n", __func__, session_id);
		return 0;
	}
	if (session_node->state != SESSION_STATE_RUNNING) {
		lpc_log_err("[%s]session id[%d] state[%d] is not running\n", __func__, session_id, session_node->state);
        return -EFAULT;
	}
	if (send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_STOP_SESSION,
				 (char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg))) {
		lpc_log_err("[%s]send cmd error\n", __func__);
		return -EFAULT;
	}

	ret = smart_lpc_wait_completion(&lpc_user->ioctl_sync_complete, LPC_WAIT_TMOUT);
	if (ret) {
		lpc_log_err("[%s]wait timeout\n", __func__);
		return -EFAULT;
	}

	ret = memcpy_s((void *)(&ret_code), sizeof(u32),
		       (void *)(&lpc_user->ioctl_ret_code), sizeof(u32));
	if (ret != EOK) {
		lpc_log_err("%s memcpy resp buffer fail, ret[%d]\n", __func__, ret);
		return -EFAULT;
	}

	if (ret_code != EOK) {
		lpc_log_err("[%s]ioctl ret_code fail\n", __func__);
		return -EFAULT;
    }
	session_node->state = SESSION_STATE_STOPED;
	session_node->is_update_config = false;
	lpc_user->ioctl_ret_code = 0xFF;
	lpc_log_info("[%s]ioctl stop session[%d] success\n", __func__, session_id);
	return 0;
}

STATIC int ioctl_set_node_config(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg)
{
	int ret;
	u32 ret_code;
	struct hts_lite_msg lpc_ioctl_param = {0};
	struct lpc_session_node *session_node = NULL;
	u32 session_id;
	if (arg == 0) {
		lpc_log_err("[%s] arg NULL.\n", __func__);
		return -EFAULT;
	}
	lpc_ioctl_param.user_id = lpc_user->user_id;
	if (copy_from_user((void *)&(lpc_ioctl_param.set_node_config_param), (void *)((uintptr_t)arg), sizeof(struct lpc_set_node_config_t))) {
		lpc_log_err("[%s]copy_from_user error\n", __func__);
		return -EFAULT;
	}
	session_id = lpc_ioctl_param.set_node_config_param.node_config.session_id;
	lpc_ioctl_param.session_id = session_id;
	session_node = find_session_node(lpc_user, session_id);
	if (session_node == NULL) {
		lpc_log_err("[%s]can not find session id[%d] node\n", __func__, session_id);
        return -EFAULT;
	}
	if (session_node->state != SESSION_STATE_CREATED) {
		lpc_log_err("[%s]session id[%d] state[%d] is not created\n", __func__, session_id, session_node->state);
		return -EFAULT;
	}
	if (send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_SET_NODE_CONFIG,
				 (char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg))) {
		lpc_log_err("[%s]send cmd error\n", __func__);
		return -EFAULT;
	}

	ret = smart_lpc_wait_completion(&lpc_user->ioctl_sync_complete, LPC_WAIT_TMOUT);
	if (ret) {
		lpc_log_err("[%s]wait timeout\n", __func__);
		return -EFAULT;
	}
	ret = memcpy_s((void *)(&ret_code), sizeof(u32),
		       (void *)(&lpc_user->ioctl_ret_code), sizeof(u32));
	if (ret != EOK) {
		lpc_log_err("%s memcpy resp buffer fail, ret[%d]\n", __func__, ret);
		return -EFAULT;
	}

	lpc_log_info("[%s]ioctl session[%d] set node[%d] config ret:%d\n", __func__, session_id,
				  lpc_ioctl_param.set_node_config_param.node_config.node_type, ret_code);
	if (ret_code != EOK) {
		lpc_log_err("[%s]ioctl ret_code fail\n", __func__);
		return -EFAULT;
    }
	ret = memcpy_s(&(session_node->set_node_config_param), sizeof(struct lpc_set_node_config_t),
				   &(lpc_ioctl_param.set_node_config_param), sizeof(struct lpc_set_node_config_t));
	if (ret != EOK) {
		lpc_log_err("%s memcpy set_node_config_param fail, ret[%d]\n", __func__, ret);
		return -EFAULT;
	}
	lpc_user->ioctl_ret_code = 0xFF;
	return 0;
}

STATIC int ioctl_create_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg)
{
	int ret;
	u32 ret_code;
	u16 uid;
	struct hts_lite_msg lpc_ioctl_param = {0};
	struct lpc_session_node *node = NULL;
	struct list_head *session_pos = NULL;
	if (arg == 0) {
		lpc_log_err("[%s] arg NULL.\n", __func__);
		return -EFAULT;
	}
	lpc_ioctl_param.user_id = lpc_user->user_id;
	if (copy_from_user((void *)&(lpc_ioctl_param.create_session_param.session_id), (void *)((uintptr_t)arg), sizeof(unsigned int))) {
		lpc_log_err("[%s]copy_from_user error\n", __func__);
		return -EFAULT;
	}
	list_for_each(session_pos, &lpc_user->session_list) {
		node = container_of(session_pos, struct lpc_session_node, list);
		if (node == NULL) {
			continue;
		}
		if (node->session_id == lpc_ioctl_param.create_session_param.session_id) {
			lpc_log_warn("[%s] : current user already create session[%d]\n", __func__, node->session_id);
			return 0;
		}
	}
	uid = ffrt_get_uniform_id(lpc_user->user_id);
	if (uid == FFRT_INVALID_UNIFORM_ID) {
		lpc_log_err("ffrt get uid error uid = %u.r\n", uid);
		return -EFAULT;
	}
	lpc_ioctl_param.create_session_param.uid = uid;
	lpc_ioctl_param.session_id = lpc_ioctl_param.create_session_param.session_id;
	node = kzalloc(sizeof(struct lpc_session_node), GFP_ATOMIC);
	if (node == NULL) {
		lpc_log_err("[%s] : Failed to alloc memory for session node...\n", __func__);
		return -EFAULT;
	}
	node->session_id = lpc_ioctl_param.create_session_param.session_id;
	lpc_log_info("[%s]: len:%d\n", __func__, (u32)(sizeof(struct hts_lite_msg)));
	if (send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_CREATE_SESSION,
				(char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg))) {
		lpc_log_err("[%s]send cmd error\n", __func__);
		kfree(node);
		return -EFAULT;
	}

	ret = smart_lpc_wait_completion(&lpc_user->ioctl_sync_complete, LPC_WAIT_TMOUT);
	if (ret) {
		lpc_log_err("[%s]wait timeout\n", __func__);
		kfree(node);
		return -EFAULT;
	}

	ret = memcpy_s((void *)(&ret_code), sizeof(u32),
		       (void *)(&lpc_user->ioctl_ret_code), sizeof(u32));
	if (ret != EOK) {
		lpc_log_err("%s memcpy resp buffer fail, ret[%d]\n", __func__, ret);
		kfree(node);
		return -EFAULT;
	}

	if (ret_code != EOK) {
		lpc_log_err("[%s]ioctl ret_code fail\n", __func__);
		kfree(node);
		return -EFAULT;
    }
	node->state = SESSION_STATE_CREATED;
	list_add_tail(&node->list, &lpc_user->session_list);
	lpc_user->ioctl_ret_code = 0xFF;
	lpc_log_info("[%s]ioctl create session[%d] success\n", __func__, lpc_ioctl_param.create_session_param.session_id);
	return 0;
}

STATIC int ioctl_start_session(struct lpc_user_t *lpc_user, unsigned int cmd, unsigned long arg)
{
	int ret;
	u32 ret_code;
	struct hts_lite_msg lpc_ioctl_param = {0};
	u32 session_id;
	struct lpc_session_node *session_node = NULL;

	if (arg == 0) {
		lpc_log_err("[%s] arg NULL.\n", __func__);
		return -EFAULT;
	}
	lpc_ioctl_param.user_id = lpc_user->user_id;
	if (copy_from_user((void *)&(lpc_ioctl_param.start_session_param), (void *)((uintptr_t)arg), sizeof(struct lpc_start_session_t))) {
		lpc_log_err("[%s]copy_from_user error\n", __func__);
		return -EFAULT;
	}
	session_id = lpc_ioctl_param.start_session_param.session_id;
	lpc_ioctl_param.session_id = session_id;
	session_node = find_session_node(lpc_user, session_id);
	if (session_node == NULL) {
		lpc_log_err("[%s]can not find session id[%d] node\n", __func__, session_id);
        return -EFAULT;
	}
	if (session_node->state != SESSION_STATE_CREATED && session_node->state != SESSION_STATE_STOPED) {
		lpc_log_err("[%s] can not start session id[%d] because session not created\n", __func__, session_id);
		return -EFAULT;
	}

	if (send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_START_SESSION,
				(char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg))) {
		lpc_log_err("[%s]send cmd error\n", __func__);
		return -EFAULT;
	}

	ret = smart_lpc_wait_completion(&lpc_user->ioctl_sync_complete, LPC_WAIT_TMOUT);
	if (ret) {
		lpc_log_err("[%s]wait timeout\n", __func__);
		return -EFAULT;
	}

	ret = memcpy_s((void *)(&ret_code), sizeof(u32),
		       (void *)(&lpc_user->ioctl_ret_code), sizeof(u32));
	if (ret != EOK) {
		lpc_log_err("%s memcpy resp buffer fail, ret[%d]\n", __func__, ret);
		return -EFAULT;
	}

	if (ret_code != EOK) {
		lpc_log_err("[%s]ioctl ret_code fail\n", __func__);
		return -EFAULT;
    }

	session_node->state = SESSION_STATE_RUNNING;
	lpc_user->ioctl_ret_code = 0xFF;
	lpc_log_info("[%s]ioctl start session[%d] success\n", __func__, session_id);
	return 0;
}

STATIC long lpc_dev_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret = -ENOTTY;
	unsigned int i;
	struct lpc_user_t *lpc_user = NULL;
	unsigned int cmd_num = lpc_dev_get_ioctl_ops_num();

	if (file == NULL) {
		lpc_log_err("[%s] file is null\n", __func__);
		return -ENOTTY;
	}

	lpc_user = (struct lpc_user_t *)(file->private_data);
	if (lpc_user == NULL) {
		lpc_log_err("%s lpc user not found\n", __func__);
		return -EBUSY;
	}
	lpc_log_info("%s tgid [%d] lpc_user id [%d] cmd: [0x%x]\n", __func__, current->tgid, lpc_user->user_id, cmd);
	if (!is_lpc_user_in_list(lpc_user)) {
		lpc_log_err("%s lpc user not in list\n", __func__);
		return -ENOTTY;
	}

	mutex_lock(&lpc_user->ioctl_mutex);
	if (lpc_user->user_cnt == 0) {
		lpc_log_err("%s lpc user not open\n", __func__);
		mutex_unlock(&lpc_user->ioctl_mutex);
		return -ENOTTY;
	}
	if (lpc_user->user_id != current->tgid) {
		lpc_log_err("%s lpc user->user_id %d is not equal to current pid %d\n",
			__func__, lpc_user->user_id, current->tgid);
		mutex_unlock(&lpc_user->ioctl_mutex);
		return -ENOTTY;
	}
	if (!is_file_in_fd_list(lpc_user, file)) {
		lpc_log_err("%s lpc file not in fd list\n", __func__);
        mutex_unlock(&lpc_user->ioctl_mutex);
        return -ENOTTY;
	}
	if (lpc_user->sh_recover_flag == 1) {
		lpc_log_err("%s sensorhub in recover mode\n", __func__);
		mutex_unlock(&lpc_user->ioctl_mutex);
		return -EBUSY;
	}
	reinit_completion(&lpc_user->ioctl_sync_complete);
	lpc_log_info("%s reinit completion\n", __func__);
	for (i = 0; i < cmd_num; i++) {
		if (cmd == g_lpc_ioctl_ops[i].cmd)
			break;
	}

	if (i == cmd_num) {
		mutex_unlock(&lpc_user->ioctl_mutex);
		lpc_log_err("%s unknown cmd: [0x%x]\n", __func__, cmd);
		return -ENOTTY;
	}

	if (g_lpc_ioctl_ops[i].ops != NULL)
		ret = g_lpc_ioctl_ops[i].ops(lpc_user, cmd, arg);

	mutex_unlock(&lpc_user->ioctl_mutex);

	if (ret != 0)
		lpc_log_err("%s err %x\n", __func__, ret);

	return ret;
}

STATIC int resp_session_upload(struct pkt_subcmd_resp *p_resp)
{
	struct lpc_upload_t *p_upload = NULL;
	struct lpc_read_data_t read_data = {0};
	struct lpc_user_t *lpc_user = NULL;
	struct list_head *pos = NULL;
	struct list_head *session_pos = NULL;
	struct lpc_session_node *session_node = NULL;
	int ret = 0;
	if (p_resp->hd.length < 8 + (u32)sizeof(struct lpc_upload_t)) {
		lpc_log_err("[%s] resp length error\n", __func__);
        return -EFAULT;
    }
	p_upload = (struct lpc_upload_t *)(p_resp + 1);

	mutex_lock(&g_lpc_priv.lpc_mutex);
	mutex_lock(&g_lpc_priv.user_mutex);
	list_for_each(pos, &g_lpc_priv.user_list) {
		lpc_user = container_of(pos, struct lpc_user_t, list);
		if (lpc_user == NULL) {
			continue;
		}
		list_for_each(session_pos, &lpc_user->session_list) {
			session_node = container_of(session_pos, struct lpc_session_node, list);
			if (session_node == NULL) {
				continue;
			}
            if (p_upload->session_id == session_node->session_id)
				break;
			session_node = NULL;
		}
		if (session_node != NULL)
			break;
		lpc_user = NULL;
	}
	mutex_unlock(&g_lpc_priv.user_mutex);
	mutex_unlock(&g_lpc_priv.lpc_mutex);
	if (lpc_user == NULL) {
		lpc_log_err("%s: session id[%d] not found lpc user.\n", __func__, p_upload->session_id);
		return EFAULT;
	}

	mutex_lock(&lpc_user->read_mutex);

	if (kfifo_avail(&lpc_user->read_kfifo) < sizeof(struct lpc_read_data_t)) {
		lpc_log_err("%s read_kfifo is full, drop upload data.\n", __func__);
		ret = -EFAULT;
		goto ret_err;
	}

	if (p_upload->notify_len > LPC_DEV_MAX_UPLOAD_LEN) {
		lpc_log_err("%s upload length err 0x%x.\n", __func__, p_upload->notify_len);
		ret = -EFAULT;
		goto ret_err;
	}

	if (p_upload->notify_len + 8 + (u32)sizeof(struct lpc_upload_t) != p_resp->hd.length) {
		lpc_log_err("%s upload length not match 0x%x.\n", __func__, p_resp->hd.length);
		ret = -EFAULT;
		goto ret_err;
	}

	read_data.recv_len = (u32)sizeof(struct lpc_upload_t) + p_upload->notify_len;
	read_data.p_recv = kzalloc(read_data.recv_len, GFP_ATOMIC);
	if (read_data.p_recv == NULL) {
		lpc_log_err("Failed to alloc memory to save upload resp...\n");
		ret = -EFAULT;
		goto ret_err;
	}

	ret = memcpy_s(read_data.p_recv, read_data.recv_len, p_upload, read_data.recv_len);
	if (ret != 0) {
		lpc_log_err("%s memcpy_s failed...\n", __func__);
		ret = -EFAULT;
		goto ret_err;
	}

	if (kfifo_in(&lpc_user->read_kfifo, (unsigned char *)&read_data,
		(u32)sizeof(struct lpc_read_data_t)) == 0) {
		lpc_log_err("%s: kfifo_in failed\n", __func__);
		ret = -EFAULT;
		goto ret_err;
	}

	lpc_user->read_flag = LPC_READ_UPDATE_READY;
	mutex_unlock(&lpc_user->read_mutex);
	wake_up_interruptible(&lpc_user->read_wait);
	lpc_log_info("Session Upload Received, [0x%x].\n", p_upload->session_id);

	return 0;
ret_err:
	if (read_data.p_recv != NULL) {
		kfree(read_data.p_recv);
		read_data.p_recv = NULL;
	}

	mutex_unlock(&lpc_user->read_mutex);

	return ret;
}

STATIC int lpc_get_resp(const struct pkt_header *head)
{
	struct pkt_subcmd_resp *p_resp = NULL;
	int ret = 0;
	unsigned int i;
	unsigned int cmd_num = lpc_dev_get_resp_ops_num();

	p_resp = (struct pkt_subcmd_resp *)(head);

	if (p_resp == NULL) {
		lpc_log_err("%s: p_resp is null\n", __func__);
		return -EFAULT;
	}
	lpc_log_info("%s: cmd[%d], length[%d], tag[%d], sub_cmd[%d]\n",
			   __func__, p_resp->hd.cmd, p_resp->hd.length, p_resp->hd.tag, p_resp->subcmd);

	for (i = 0; i < cmd_num; i++) {
		if (p_resp->subcmd == g_lpc_resp_ops[i].cmd) {
			if (p_resp->hd.tag != g_lpc_resp_ops[i].tag) {
				lpc_log_err("%s: invalid tag [0x%x]\n", __func__, p_resp->hd.tag);
				return -EFAULT;
			}
			break;
		}
	}

	if (i == cmd_num) {
		lpc_log_warn("unhandled cmd: tag[%d], sub_cmd[%d]\n", p_resp->hd.tag, p_resp->subcmd);
		return -EFAULT;
	}

	if (g_lpc_resp_ops[i].resp_len != 0) {
		if ((g_lpc_resp_ops[i].resp_len + 8) != head->length) {
			lpc_log_err("%s: invalid payload length: tag[%d], sub_cmd[%d], length[0x%x]\n",
					  __func__, p_resp->hd.tag, p_resp->subcmd, head->length);
			return -EFAULT;
		}
	}

	if (g_lpc_resp_ops[i].ops != NULL)
		ret = g_lpc_resp_ops[i].ops(p_resp);

	return ret;
}

STATIC bool is_self_recovery_session(u32 session_id)
{
	for (u32 i = 0; i < sizeof(g_self_recovery_session_arr) / sizeof(u32); i++) {
		if (g_self_recovery_session_arr[i] == session_id)
			return true;
	}
	return false;
}

STATIC void self_recovery_func(struct lpc_user_t *lpc_user, struct lpc_session_node *session_node)
{
	struct hts_lite_msg lpc_ioctl_param = {0};
	lpc_ioctl_param.user_id = lpc_user->user_id;
	u16 uid = ffrt_get_uniform_id(lpc_user->user_id);
	lpc_ioctl_param.session_id = session_node->session_id;
	if (uid == FFRT_INVALID_UNIFORM_ID) {
		lpc_log_err("ffrt get uid error uid = %u.r\n", uid);
		return;
	}
	if (session_node->state > SESSION_STATE_IDLE) {
		lpc_ioctl_param.create_session_param.uid = uid;
		lpc_ioctl_param.create_session_param.session_id = session_node->session_id;
		(void)send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_CREATE_SESSION,
			(char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg));

		(void)memcpy_s(&(lpc_ioctl_param.set_node_config_param), sizeof(struct lpc_set_node_config_t),
					   &(session_node->set_node_config_param), sizeof(struct lpc_set_node_config_t));
		(void)send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_SET_NODE_CONFIG,
			(char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg));
	}
	if (session_node->state > SESSION_STATE_STOPED) {
		lpc_ioctl_param.start_session_param.session_id = session_node->session_id;
		(void)send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_START_SESSION,
			(char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg));
	}

	if (session_node->state == SESSION_STATE_RUNNING && session_node->is_update_config == true) {
		(void)memcpy_s(&(lpc_ioctl_param.update_node_config_param), sizeof(struct lpc_update_node_config_t),
					   &(session_node->update_node_config_param), sizeof(struct lpc_update_node_config_t));
		(void)send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_UPDATE_CONFIG,
			(char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg));
	}
}

STATIC void lpc_sensorhub_reset_handler(void)
{
	struct lpc_user_t *lpc_user = NULL;
	struct list_head *pos = NULL;
	struct lpc_session_node *session_node = NULL;
	struct lpc_session_node *next_session_node = NULL;
	char *envp[2] = { "sensorhub_reset", NULL };
	lpc_log_info("enter [%s]\n", __func__);
	if (g_lpc_priv.ref_cnt == 0) {
		lpc_log_err("%s: device not open\n", __func__);
		return;
	}
	if (g_lpc_priv.self == NULL) {
		lpc_log_err("%s: recovery dev is null\n", __func__);
		return;
	}
	mutex_lock(&g_lpc_priv.lpc_mutex);
	mutex_lock(&g_lpc_priv.user_mutex);
	list_for_each(pos, &g_lpc_priv.user_list) {
		lpc_user = container_of(pos, struct lpc_user_t, list);
		if (lpc_user == NULL) {
			continue;
		}
		mutex_lock(&lpc_user->ioctl_mutex);
		lpc_user->sh_recover_flag = 1;
		list_for_each_entry_safe(session_node, next_session_node, &lpc_user->session_list, list) {
			if (!is_self_recovery_session(session_node->session_id)) {
				list_del(&(session_node->list));
				kfree(session_node);
				session_node = NULL;
			} else {
				self_recovery_func(lpc_user, session_node);
			}
		}
		mutex_unlock(&lpc_user->ioctl_mutex);
	}
	mutex_unlock(&g_lpc_priv.user_mutex);
	mutex_unlock(&g_lpc_priv.lpc_mutex);
	if (kobject_uevent_env(&(g_lpc_priv.self->kobj), KOBJ_CHANGE, envp) != 0)
		lpc_log_err("%s: send uevent failed", __func__);
	return;
}

STATIC int lpc_sensorhub_reset_notifier(struct notifier_block *nb, unsigned long action, void *data)
{
	switch (action) {
	case IOM3_RECOVERY_START:
		lpc_log_info("[%s] iom3 recovery start\n", __func__);
#ifdef CONFIG_FFRT_HTS
		(void)hts_disconnect(SOC_SENSORHUB);
#endif
		break;
	case IOM3_RECOVERY_IDLE:
#ifdef CONFIG_FFRT_HTS
		(void)hts_connect(SOC_SENSORHUB);
#endif
		lpc_sensorhub_reset_handler();
		break;
	default:
		break;
	}

	return 0;
}

static struct notifier_block lpc_reboot_notify = {
	.notifier_call = lpc_sensorhub_reset_notifier,
	.priority = -1,
};

STATIC ssize_t lpc_dev_read(struct file *file,
				  char __user *buf, size_t count, loff_t *pos)
{
	struct lpc_read_data_t read_data = {0};
	struct lpc_user_t *lpc_user = NULL;
	u32 error = 0;
	u32 length;

	lpc_log_info("[%s]\n", __func__);
	if (buf == NULL || count == 0 || file == NULL)
		goto ERR;
	lpc_user = file->private_data;
	if (lpc_user == NULL)
		goto ERR;

	if (!is_lpc_user_in_list(lpc_user)) {
		lpc_log_err("%s lpc user not in list\n", __func__);
		goto ERR;
	}
	if (!(file->f_flags & O_NONBLOCK)) {
		if (wait_event_interruptible(lpc_user->read_wait, (lpc_user->read_flag == LPC_READ_UPDATE_READY))) {
			lpc_log_err("%s: LPC_READ_STATE not change.\n", __func__);
			goto ERR;
		}
	}

	mutex_lock(&lpc_user->read_mutex);
	lpc_user->read_flag = LPC_READ_UPDATE_OFF;
	if (kfifo_len(&lpc_user->read_kfifo) < sizeof(struct lpc_read_data_t)) {
		lpc_log_err("%s: read data failed.\n", __func__);
		mutex_unlock(&lpc_user->read_mutex);
		goto ERR;
	}

	if (kfifo_out(&lpc_user->read_kfifo, (unsigned char *)&read_data,
		(u32)sizeof(struct lpc_read_data_t)) == 0
		|| !read_data.p_recv) {
		lpc_log_err("%s: kfifo out failed.\n", __func__);
		mutex_unlock(&lpc_user->read_mutex);
		goto ERR;
	}

	if (count < read_data.recv_len) {
		length = (u32)count;
		lpc_log_err("%s user buffer is too small\n", __func__);
		mutex_unlock(&lpc_user->read_mutex);
		goto ERR;
	} else {
		length = read_data.recv_len;
	}

	lpc_log_info("[%s] copy len[0x%x], count[0x%x]\n", __func__, read_data.recv_len, (u32)count);

	error = length;
	/* copy to user */
	if (copy_to_user(buf, read_data.p_recv, length)) {
		lpc_log_err("%s failed to copy to user\n", __func__);
		error = 0;
	}

	mutex_unlock(&lpc_user->read_mutex);

ERR:
	if (read_data.p_recv != NULL) {
		kfree(read_data.p_recv);
		read_data.p_recv = NULL;
		read_data.recv_len = 0;
	}

	return error;
}

STATIC ssize_t lpc_dev_write(struct file *file, const char __user *data,
				   size_t len, loff_t *ppos)
{
	lpc_log_info("%s need to do...\n", __func__);
	return (ssize_t)len;
}

STATIC struct lpc_user_t *kmalloc_lpc_user()
{
	if (g_lpc_priv.ref_cnt >= LPC_MAX_USER_NUM) {
		lpc_log_err("%s: too many users\n", __func__);
		return NULL;
	}
	for (unsigned int i = 0; i < LPC_MAX_USER_NUM; i++) {
		if (g_lpc_priv.lpc_user_arr[i].user_id == 0)
			return &g_lpc_priv.lpc_user_arr[i];
	}
	lpc_log_err( "%s: no available user\n", __func__);
	return NULL;
}

STATIC int lpc_dev_open(struct inode *inode, struct file *file)
{
	int ret = 0;
	int count = 0;
	struct lpc_user_t *lpc_user = NULL;
	struct lpc_fd_node *fd_node = NULL;
	struct list_head *pos = NULL;
	lpc_log_info("enter %s\n", __func__);
	if (file == NULL) {
		lpc_log_err("lpc_dev_open file is null\n");
		return -EACCES;
	}
	mutex_lock(&g_lpc_priv.lpc_mutex);
	mutex_lock(&g_lpc_priv.user_mutex);
	list_for_each(pos, &g_lpc_priv.user_list) {
		lpc_user = container_of(pos, struct lpc_user_t, list);
		if (lpc_user == NULL) {
			continue;
		}
		if (lpc_user->user_id == current->tgid) {
			file->private_data = lpc_user;
			mutex_lock(&lpc_user->ioctl_mutex);
			lpc_user->user_cnt++;
			lpc_user->sh_recover_flag = 0;
			fd_node = kzalloc(sizeof(struct lpc_fd_node), GFP_ATOMIC);
			if (fd_node == NULL) {
				lpc_log_err("Failed to alloc memory to save fd_node1...\n");
				mutex_unlock(&lpc_user->ioctl_mutex);
				mutex_unlock(&g_lpc_priv.user_mutex);
				mutex_unlock(&g_lpc_priv.lpc_mutex);
				return -ENOMEM;
			}
			fd_node->fd = (void *)(uintptr_t)file;
			list_add_tail(&fd_node->list, &lpc_user->fd_list);
			lpc_log_warn("lpc_dev_open: current user[%d] user_cnt[%d] already open dev\n",
						  lpc_user->user_id, lpc_user->user_cnt);
			mutex_unlock(&lpc_user->ioctl_mutex);
			mutex_unlock(&g_lpc_priv.user_mutex);
			mutex_unlock(&g_lpc_priv.lpc_mutex);
			return 0;
		}
		count++;
	}
	mutex_unlock(&g_lpc_priv.user_mutex);

	if (count > LPC_MAX_USER_NUM) {
		lpc_log_err("lpc_dev_open client limit\n");
		ret = -EACCES;
		goto LPC_OPEN_ERR;
	}

	lpc_user = kmalloc_lpc_user();
	if (lpc_user == NULL) {
		lpc_log_err("lpc open no mem\n");
		ret = -ENOMEM;
		goto LPC_OPEN_ERR;
	}

	if (kfifo_alloc(&lpc_user->read_kfifo,
			sizeof(struct lpc_read_data_t) * LPC_READ_CACHE_COUNT, GFP_KERNEL)) {
		lpc_log_err("%s kfifo alloc failed.\n", __func__);
		ret = -ENOMEM;
		goto LPC_OPEN_ERR;
	}
	mutex_lock(&lpc_user->ioctl_mutex);
	fd_node = kzalloc(sizeof(struct lpc_fd_node), GFP_ATOMIC);
	if (fd_node == NULL) {
		lpc_log_err("Failed to alloc memory to save fd_node2...\n");
		mutex_unlock(&lpc_user->ioctl_mutex);
		mutex_unlock(&g_lpc_priv.lpc_mutex);
		return -ENOMEM;
	}
	fd_node->fd = (void *)(uintptr_t)file;
	lpc_user->user_id = (u32)(current->tgid);
	lpc_user->read_flag = LPC_READ_UPDATE_OFF;
	lpc_user->sh_recover_flag = 0;
	lpc_user->ioctl_ret_code = 0xFF;
	lpc_user->user_cnt = 1;
	list_add_tail(&fd_node->list, &lpc_user->fd_list);
	reinit_completion(&lpc_user->ioctl_sync_complete);
	init_waitqueue_head(&lpc_user->read_wait);
	mutex_unlock(&lpc_user->ioctl_mutex);
	if (g_lpc_priv.ref_cnt == 0) {
		ret = send_cmd_from_kernel(TAG_LPC, CMD_CMN_OPEN_REQ, 0, NULL, (size_t)0);
		if (ret != 0) {
			lpc_log_err("%s send open cmd failed.\n", __func__);
			goto LPC_IPC_ERR;
		}
	}
	mutex_lock(&g_lpc_priv.user_mutex);
	list_add_tail(&lpc_user->list, &g_lpc_priv.user_list);
	mutex_unlock(&g_lpc_priv.user_mutex);
	g_lpc_priv.ref_cnt++;
	file->private_data = lpc_user;
	mutex_unlock(&g_lpc_priv.lpc_mutex);
	lpc_log_info("%s user[%d] open dev ok\n", __func__, lpc_user->user_id);
	return ret;
LPC_IPC_ERR:
	kfifo_free(&lpc_user->read_kfifo);
LPC_OPEN_ERR:
	if (lpc_user != NULL)
		lpc_user->user_id = 0;
    mutex_unlock(&g_lpc_priv.lpc_mutex);
    return ret;
}

STATIC int lpc_dev_release(struct inode *inode, struct file *filep)
{
	struct read_info rd;
	struct lpc_user_t *lpc_user = NULL;
	struct lpc_session_node *session_node = NULL;
	struct lpc_session_node *next_session_node = NULL;
	struct hts_lite_msg lpc_ioctl_param = {0};
	lpc_log_info("enter %s\n", __func__);
	if (filep == NULL) {
		lpc_log_err("lpc_dev_release file is NULL\n");
		return -EINVAL;
	}
	lpc_user = (struct lpc_user_t *)filep->private_data;
	if (lpc_user == NULL) {
		lpc_log_err("lpc_close parameter error\n");
		return -EINVAL;
	}

	if (!is_lpc_user_in_list(lpc_user)) {
		lpc_log_err("%s lpc user not in list\n", __func__);
		return -EINVAL;
	}
	mutex_lock(&g_lpc_priv.lpc_mutex);
	mutex_lock(&lpc_user->ioctl_mutex);
	lpc_log_info("%s current tgid [%d], lpc_user id [%d] lpc user cnt:%d\n", __func__, current->tgid, lpc_user->user_id, lpc_user->user_cnt);
	if (lpc_user->user_cnt < 1) {
		mutex_unlock(&lpc_user->ioctl_mutex);
		mutex_unlock(&g_lpc_priv.lpc_mutex);
		return -EINVAL;
	}
	if (!delete_lpc_fd(lpc_user, filep)) {
		lpc_log_err("%s: delete_lpc_fd failed\n", __func__);
        mutex_unlock(&lpc_user->ioctl_mutex);
        mutex_unlock(&g_lpc_priv.lpc_mutex);
		return -EINVAL;
	}
	lpc_user->user_cnt--;
	if (lpc_user->user_cnt != 0) {
		mutex_unlock(&lpc_user->ioctl_mutex);
		mutex_unlock(&g_lpc_priv.lpc_mutex);
		return 0;
	}
	reinit_completion(&lpc_user->ioctl_sync_complete);
	lpc_ioctl_param.user_id = lpc_user->user_id;
	list_for_each_entry_safe(session_node, next_session_node, &lpc_user->session_list, list) {
		lpc_ioctl_param.session_id = session_node->session_id;
		lpc_ioctl_param.destory_session_param.session_id = session_node->session_id;
		send_cmd_from_kernel(TAG_HTS_LITE, CMD_CMN_CONFIG_REQ, SUB_CMD_HTS_LITE_DESTORY_SESSION,
				 (char *)(&lpc_ioctl_param), sizeof(struct hts_lite_msg));
		smart_lpc_wait_completion(&lpc_user->ioctl_sync_complete, LPC_WAIT_TMOUT);
		list_del(&(session_node->list));
		kfree(session_node);
		session_node = NULL;
		lpc_user->ioctl_ret_code = 0xFF;
	}
	lpc_user->user_id = 0;
	mutex_unlock(&lpc_user->ioctl_mutex);
	mutex_lock(&g_lpc_priv.user_mutex);
	list_del(&lpc_user->list);
	mutex_unlock(&g_lpc_priv.user_mutex);
	kfifo_free(&lpc_user->read_kfifo);
	filep->private_data = NULL;
	if (g_lpc_priv.ref_cnt == 0) {
		lpc_log_err("%s: ref cnt is 0.\n", __func__);
		mutex_unlock(&g_lpc_priv.lpc_mutex);
		return -EFAULT;
	}
	g_lpc_priv.ref_cnt--;
	if (g_lpc_priv.ref_cnt == 0) {
		(void)memset_s((void *)&rd, sizeof(struct read_info), 0, sizeof(struct read_info));

		send_cmd_from_kernel_response(TAG_LPC, CMD_CMN_CLOSE_REQ, 0, NULL, (size_t)0, &rd);
		lpc_log_info("%s: got close resp\n", __func__);
	}

	mutex_unlock(&g_lpc_priv.lpc_mutex);
	return 0;
}

STATIC unsigned int lpc_dev_poll(struct file *filp, poll_table *wait)
{
	unsigned int mask = 0;
	struct lpc_user_t *lpc_user = NULL;
	if (filp == NULL) {
		lpc_log_err("%s: filp is null\n", __func__);
        return mask;
	}
	lpc_user = filp->private_data;
	if (lpc_user == NULL) {
		lpc_log_err("%s: lpc_user is null\n", __func__);
		return mask;
	}
	if (!is_lpc_user_in_list(lpc_user)) {
		lpc_log_err("%s lpc user not in list\n", __func__);
		return mask;
	}
	poll_wait(filp, &lpc_user->read_wait, wait);
	if (lpc_user->read_flag == LPC_READ_UPDATE_READY)
		mask = POLLIN | POLLRDNORM;
	return mask;
}

static const struct file_operations lpc_dev_fops = {
	.owner             = THIS_MODULE,
	.llseek            = no_llseek,
	.unlocked_ioctl    = lpc_dev_ioctl,
	.open              = lpc_dev_open,
	.release           = lpc_dev_release,
	.read              = lpc_dev_read,
	.write             = lpc_dev_write,
	.poll              = lpc_dev_poll,
};

static struct miscdevice lpc_miscdev = {
	.minor =    MISC_DYNAMIC_MINOR,
	.name =     "smart_lpc_dev",
	.fops =     &lpc_dev_fops,
};

STATIC int __init lpc_dev_init(struct platform_device *pdev)
{
	int ret = 0;

	if (is_sensorhub_disabled()) {
		lpc_log_err("sensorhub disabled....\n");
		return -EFAULT;
	}

	ret = misc_register(&lpc_miscdev);
	if (ret != 0) {
		lpc_log_err("%s cannot register miscdev err=%d\n", __func__, ret);
		return ret;
	}
	mutex_init(&g_lpc_priv.lpc_mutex);
	mutex_init(&g_lpc_priv.user_mutex);
	INIT_LIST_HEAD(&g_lpc_priv.user_list);
	ret = register_mcu_event_notifier(TAG_LPC, CMD_CMN_CONFIG_RESP, lpc_get_resp);
	if (ret != 0) {
		lpc_log_err("[%s]: register CMD_CMN_CONFIG_RESP notifier failed. [%d]\n", __func__, ret);
		goto ERR1;
	}
	ret = register_mcu_event_notifier(TAG_HTS_LITE, CMD_CMN_CONFIG_RESP, lpc_get_resp);
	if (ret != 0) {
		lpc_log_err("[%s]: register CMD_CMN_CONFIG_RESP notifier failed. [%d]\n", __func__, ret);
		goto ERR2;
	}

	ret = register_iom3_recovery_notifier(REC_USR_LPC, &lpc_reboot_notify);
	if (ret < 0) {
		lpc_log_err("[%s]register_iom3_recovery_notifier fail\n", __func__);
		goto ERR3;
	}

	g_lpc_priv.ref_cnt = 0;
	g_lpc_priv.self = &(pdev->dev);
	for (unsigned int i = 0; i < LPC_MAX_USER_NUM; i++) {
		mutex_init(&g_lpc_priv.lpc_user_arr[i].read_mutex);
		mutex_init(&g_lpc_priv.lpc_user_arr[i].ioctl_mutex);
		smart_lpc_wait_init(&g_lpc_priv.lpc_user_arr[i].ioctl_sync_complete);
		INIT_LIST_HEAD(&g_lpc_priv.lpc_user_arr[i].session_list);
		INIT_LIST_HEAD(&g_lpc_priv.lpc_user_arr[i].fd_list);
	}
	return 0;
ERR3:
	unregister_mcu_event_notifier(TAG_HTS_LITE, CMD_CMN_CONFIG_RESP, lpc_get_resp);
ERR2:
	unregister_mcu_event_notifier(TAG_LPC, CMD_CMN_CONFIG_RESP, lpc_get_resp);
ERR1:
	misc_deregister(&lpc_miscdev);

	lpc_log_err("%s : init failed....\n", __func__);

	return ret;
}

STATIC void __exit lpc_dev_exit(void)
{
	lpc_log_info("%s : enter....\n", __func__);

	unregister_mcu_event_notifier(TAG_LPC, CMD_CMN_CONFIG_RESP, lpc_get_resp);
	unregister_mcu_event_notifier(TAG_HTS_LITE, CMD_CMN_CONFIG_RESP, lpc_get_resp);
	for (unsigned int i = 0; i < LPC_MAX_USER_NUM; i++) {
		mutex_destroy(&g_lpc_priv.lpc_user_arr[i].read_mutex);
		mutex_destroy(&g_lpc_priv.lpc_user_arr[i].ioctl_mutex);
		(void)memset_s(&g_lpc_priv.lpc_user_arr[i], sizeof(struct lpc_user_t), 0, sizeof(struct lpc_user_t));
	}
	mutex_destroy(&g_lpc_priv.user_mutex);
	mutex_destroy(&g_lpc_priv.lpc_mutex);

	misc_deregister(&lpc_miscdev);
}

/* probe() function for platform driver */
static int lpc_probe(struct platform_device *pdev)
{
	if (pdev == NULL) {
		lpc_log_err("lpc probe: pdev is NULL\n");
		return -EFAULT;
	}

	lpc_log_info("lpc probe...\n");

	return lpc_dev_init(pdev);
}

/* remove() function for platform driver */
static int __exit lpc_remove(struct platform_device *pdev)
{
	(void)pdev;
	lpc_log_info("lpc remove...\n");

	lpc_dev_exit();

	return 0;
}

static const struct of_device_id lpc_match_table[] = {
	{ .compatible = LPC_DEV_COMPAT_STR, },
	{},
};

static struct platform_driver lpc_platdev = {
	.driver = {
		.name = "smart_lpc_dev",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(lpc_match_table),
	},
	.probe  = lpc_probe,
	.remove = lpc_remove,
};

static int __init lpc_main_init(void)
{
	return platform_driver_register(&lpc_platdev);
}

static void __exit lpc_main_exit(void)
{
	platform_driver_unregister(&lpc_platdev);
}

late_initcall_sync(lpc_main_init);
module_exit(lpc_main_exit);