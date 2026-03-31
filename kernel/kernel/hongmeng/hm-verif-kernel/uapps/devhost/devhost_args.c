/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: devhost args parse
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 27 20:01:00 2025
 */

#include <getopt.h>
#include <stdlib.h>
#include <libalgo/rbtree.h>
#include <hongmeng/errno.h>

#include "devhost.h"
#include <devhost/cfg.h>
#include <devhost/log.h>
#include <devhost/mcache.h>

struct arg_node {
	struct rbt_node node;
	char *key;
	char *value;
};
DEFINE_DH_MCACHE_MALLOC(arg_node, sizeof(struct arg_node))

static struct rbt_tree __args_tree = RBT_ROOT;

#define MIN_ARGS_NUM 2
static const struct option long_options[] = {
	{"irqthread_affinity", required_argument, NULL, (int)'i'},
	{"total_poolcfg", required_argument, NULL, (int)'m'},
	{"pools", required_argument, NULL, (int)'p'},
	{"isolate", required_argument, NULL, (int)'s'},
	{"extensions", required_argument, NULL, (int)'e'},
	{"args", required_argument, NULL, (int)'a'},
	{"pre_extensions", required_argument, NULL, (int)'r'},
	{NULL, no_argument, NULL, 0}
};

static __cpuset_t irq_default_affinity = __cpuset_full;
static int __is_root_dh = 0; /* 0: defualt not root devhost */

__cpuset_t devhost_get_default_affinity(void)
{
	return irq_default_affinity;
}

bool dh_is_root(void)
{
	return !!__is_root_dh;
}

static void __release_arg_node(struct rbt_node *p)
{
	struct arg_node *cur_arg = rbt_entry(p, struct arg_node, node);

	BUG_ON(cur_arg == NULL);
	free(cur_arg->key);
	free(cur_arg->value);
	mcache_arg_node_free(cur_arg);
}

static struct arg_node *__search_arg_node(const char *key)
{
	struct rbt_node *p = __args_tree.root;
	struct arg_node *cur = NULL;

	if (key == NULL) {
		return NULL;
	}

	while (p != NULL) {
		cur = rbt_entry(p, struct arg_node, node);
		if (strcmp(key, cur->key) > 0) {
			if (p->rbt_right == NULL) {
				break;
			}
			p = p->rbt_right;
		} else if (strcmp(key, cur->key) < 0) {
			if (p->rbt_left == NULL) {
				break;
			}
			p = p->rbt_left;
		} else {
			return cur;
		}
	}

	return NULL;
}

const char *devhost_args_find(const char *key)
{
	struct arg_node *arg = NULL;

	arg = __search_arg_node(key);
	if (arg == NULL) {
		return NULL;
	}
	return arg->value;
}

static int __insert_arg_node(struct arg_node *arg)
{
	struct rbt_node *p = __args_tree.root;
	struct arg_node *cur = NULL;
	bool is_right = false;

	if (unlikely(arg == NULL)) {
		return E_HM_INVAL;
	}

	while (p != NULL) {
		cur = rbt_entry(p, struct arg_node, node);
		if (strcmp(arg->key, cur->key) > 0) {
			if (p->rbt_right == NULL) {
				is_right = true;
				break;
			}
			p = p->rbt_right;
		} else if (strcmp(arg->key, cur->key) < 0) {
			if (p->rbt_left == NULL) {
				is_right = false;
				break;
			}
			p = p->rbt_left;
		} else {
			return E_HM_POSIX_EXIST;
		}
	}

	rbt_insert(&__args_tree, &arg->node, p, is_right);

	return E_HM_OK;
}

static int __create_arg_node(const char *key, const char *value)
{
	struct arg_node *arg = NULL;
	int err = E_HM_OK;
	arg = (struct arg_node *)mcache_arg_node_malloc(sizeof(struct arg_node));
	if (unlikely(arg == NULL)) {
		return E_HM_NOMEM;
	}
	arg->key = strdup(key);
	arg->value = strdup(value);
	if (unlikely(arg->key == NULL || arg->value == NULL)) {
		if (arg->key != NULL) {
			free(arg->key);
		}
		if (arg->value != NULL) {
			free(arg->value);
		}
		mcache_arg_node_free(arg);
		return E_HM_NOMEM;
	}

	err = __insert_arg_node(arg);
	if (unlikely(err != E_HM_OK)) {
		free(arg->key);
		free(arg->value);
		mcache_arg_node_free(arg);
	}
	return err;
}

static int __parse_args(char *subopts)
{
	int err = E_HM_OK;
	char *pair = NULL;
	char *key = NULL;
	char *buf = NULL;
	char *value = NULL;
	char *tok_buf = NULL;

	if (unlikely(subopts == NULL)) {
		return E_HM_INVAL;
	}
	pair = strtok_r(subopts, ",", &tok_buf);

	while (pair != NULL) {
		key = pair;
		buf = strstr(pair, "=");
		if (buf == NULL) {
			err = E_HM_INVAL;
			break;
		}
		buf[0] = '\0';
		value = buf + 1;
		err = __create_arg_node(key, value);
		if (err != E_HM_OK) {
			break;
		}
		pair = strtok_r(NULL, ",", &tok_buf);
	}

	if (err != E_HM_OK) {
		rbt_destroy_tree(&__args_tree, __release_arg_node);
		dh_panic("parse args failed (%s)\n", hmstrerror(err));
	}
	return err;
}

static void devhost_parse_irq_default_affinity(char* buf)
{
	long long num;
	char *str = NULL;
	char *next_token = NULL;
	unsigned int beg, end;
	__cpuset_t affinity_mask = __cpuset_empty;

	if (strcmp(buf, "") == 0) {
		return;
	}

	str = strtok_s(buf, ",", &next_token);
	BUG_ON(str == NULL);
	while(str != NULL) {
		if (strstr(str, "-")) {
			/* ensure that all 2 parameters are obtained successfully */
			if (sscanf_s(str, "%u-%u", &beg, &end) != 2) {
				dh_error("devhost irq sscanf_s affinity buf[%s] failed.\n", buf);
				break;
			}

			do {
				affinity_mask = __cpuset_add(affinity_mask, beg);
				beg++;
			} while (beg <= end);
		} else {
			num = strtoll(str, NULL, 0);
			if ((errno != 0) || (num < 0)) {
				dh_error("devhost irq strtoll affinity buf[%s] failed.\n", buf);
				break;
			}
			affinity_mask = __cpuset_add(affinity_mask, (unsigned int)num);
		}

		str = strtok_s(NULL, ",", &next_token);
	}

	irq_default_affinity = affinity_mask;
}

static void devhost_parse_isolate(char *buf)
{
	if (__is_root_dh != 0) {
		return;
	}

	if (buf == NULL || *buf == '\0') {
		__is_root_dh = 1;
	}
}

int devhost_argv_parse(int argc, char **argv)
{
	int opt;
	int ret = E_HM_OK;
	int backend_argc;
	char **backend_argv;

	/* must have a backend args. extension is optional */
	if (argc <= 1 || argv[1] == NULL) {
		return E_HM_INVAL;
	}

	backend_argc = argc - 1;
	backend_argv = argv + 1;

	if (backend_argc < MIN_ARGS_NUM) {
		return E_HM_OK;
	}
	while ((opt = getopt_long(backend_argc, backend_argv, "", long_options, NULL)) != -1) {
		switch (opt) {
		case (int) 'i':
			devhost_parse_irq_default_affinity(optarg);
			break;
		case (int) 'm':
			devhost_parse_poolcfg(optarg);
			break;
		case (int) 'p':
			devhost_parse_pools(optarg);
			break;
		case (int) 's':
			devhost_parse_isolate(optarg);
			break;
		case (int) 'a':
			ret = __parse_args(optarg);
			if (ret != E_HM_OK) {
				hm_error("args parse failed, args: '%s'\n", optarg);
			}
			break;
		case (int) 'e':
			ret = __create_arg_node("extensions", optarg);
			if (ret != E_HM_OK) {
				hm_error("extensions parse failed, args: '%s'\n", optarg);
			}
			break;
		case (int) 'r':
			ret = __create_arg_node("pre_extensions", optarg);
			if (ret != E_HM_OK) {
				hm_error("pre_extensions parse failed, args: '%s'\n", optarg);
			}
			break;
		default:
			break;
		}
		if (ret != E_HM_OK) {
			break;
		}
	}
	optind = 0;

	return ret;
}
