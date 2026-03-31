/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE evaluator and filters
* Author: 2012 CSPL
* Create: Mon Mar 31 11:01:33 2025
*/

#include <libsysif/sysmgr/api.h>

#include <libhmhdpe/hdpe_evaluator.h>
#include <libhmhdpe/hdpe_def.h>
#include <libhmhdpe/hdpe_service.h>
#include <libhmhdpe/hdpe_match.h>
#include <libsec/posix_cap_def.h>

/**
 * parse_short_to_literal
 * find the corresponding path string based on the input "uint16_t" parameter
 */
static inline int parse_short_to_literal(uint16_t params, const string_pool *str_pool, char **path)
{
	if (params >= str_pool->offsets_len) {
		hm_error("[HDPE] invalid parameters for string path parsing.\n");
		return E_HM_INVAL;
	}

	*path = str_pool->ch + str_pool->offsets[params];
	return E_HM_OK;
}

/**
 * parse_short_to_marg
 * find the corresponding multi-argument based on the input "uint16_t" parameter
 */
static inline int parse_short_to_marg_int_int(uint16_t params,
	const multiarg_pool *marg_pool, uint32_t *key, uint32_t *value)
{
	if (!marg_pool || params >= marg_pool->multi_arg_len) {
		hm_error("[HDPE] invalid multi argument pool.\n");
		return E_HM_INVAL;
	}

	*key = marg_pool->multi_args[params].key;
	*value = marg_pool->multi_args[params].value;
	return E_HM_OK;
}

/**
 * comm_subpath
 * determine if child is a subpath of parent
 * For example:
 * "/a/b/c/" is a subpath of "/a/b/c", "/a/b", "/a", and "/"
 * but, "/a/bc" is not a subpath of "/a/b"
 */
static int common_subpath(const char *parent, const char *child)
{
	size_t parent_len = strlen(parent);
	size_t child_len = strlen(child);

	if (parent_len == 1 && parent[0] == '/') {
		return (child_len >= 1 && child[0] == '/') ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
	}

	if (parent_len > child_len) {
		return HDPE_RESULT_MISMATCH;
	}

	if (strncmp(parent, child, parent_len) != 0) {
		return HDPE_RESULT_MISMATCH;
	}

	if (parent_len == child_len) {
		return HDPE_RESULT_MATCH;
	}

	return (child[parent_len] == '/') ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static inline int check_and_parse_path(uint16_t params, const hdpe_context_t *ctx,
									   const hdpe_pool_t *pool, char **path)
{
	int ret = E_HM_OK;
	if (ctx->type != HDPE_CONTEXT_VFS) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	if (!ctx->context.hdpe_fs_ctx.path) {
		return HDPE_RESULT_MISMATCH;
	}
	ret = parse_short_to_literal(params, &(pool->literal_layer), path);
	return ret;
}

static int filter_path_literal(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	char *path = NULL;
	ret = check_and_parse_path(params, ctx, pool, &path);
	if (ret != E_HM_OK) {
		return ret;
	}
	return (strcmp(path, ctx->context.hdpe_fs_ctx.path) == 0) ? \
		HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static int filter_path_prefix(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	char *path = NULL;
	ret = check_and_parse_path(params, ctx, pool, &path);
	if (ret != E_HM_OK) {
		return ret;
	}
	return (strncmp(path, ctx->context.hdpe_fs_ctx.path,
		strlen(path)) == 0) ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static int filter_subpath(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	char *path = NULL;
	ret = check_and_parse_path(params, ctx, pool, &path);
	if (ret != E_HM_OK) {
		return ret;
	}
	return common_subpath(path, ctx->context.hdpe_fs_ctx.path);
}

static int filter_encaps_bitarray(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	uint64_t bitarray[ENCAPS_BITARRAY_SIZE_UL] = {0};
	bitarray_putbit(bitarray, params, 1);
	return bitmap_and_is_zero(bitarray, ctx->shared.encaps_bitarray,
		ENCAPS_BITARRAY_SIZE) ? HDPE_RESULT_MISMATCH : HDPE_RESULT_MATCH;
}

static int filter_proc_encaps(uint16_t params, const hdpe_context_t  *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	if (ctx->type != HDPE_CONTEXT_SYSMGR) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	uint64_t bitarray[ENCAPS_BITARRAY_SIZE_UL] = {0};
	bitarray_putbit(bitarray, params, 1);
	return bitmap_and_is_zero(bitarray, ctx->context.hdpe_sysmgr_ctx.proc_encaps_bitarray,
		ENCAPS_BITARRAY_SIZE) ? HDPE_RESULT_MISMATCH : HDPE_RESULT_MATCH;
}

static int filter_path_bitarray(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	if (ctx->type != HDPE_CONTEXT_VFS) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	uint64_t bitarray[PATH_BITARRAY_SIZE_UL] = {0};
	bitarray_putbit(bitarray, params, 1);
	return bitmap_and_is_zero(bitarray, ctx->context.hdpe_fs_ctx.path_bitarray,
		PATH_BITARRAY_SIZE) ? HDPE_RESULT_MISMATCH : HDPE_RESULT_MATCH;
}

static int filter_require_psl(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	return params == ctx->shared.proc_psl? HDPE_RESULT_MATCH: HDPE_RESULT_MISMATCH;
}

static int filter_proc_psl(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	if (ctx->type != HDPE_CONTEXT_SYSMGR) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	return params == ctx->context.hdpe_sysmgr_ctx.obj_psl ? HDPE_RESULT_MATCH: HDPE_RESULT_MISMATCH;
}

static int filter_signal(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	if (ctx->type != HDPE_CONTEXT_SYSMGR) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	hm_debug("[HDPE-SIGNAL] param %d signal %d\n", params, ctx->context.hdpe_sysmgr_ctx.signal);
	return params == ctx->context.hdpe_sysmgr_ctx.signal? HDPE_RESULT_MATCH: HDPE_RESULT_MISMATCH;
}

static int filter_socket(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	if (ctx->type != HDPE_CONTEXT_NETWORK) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	return params == ctx->context.hdpe_net_ctx.socket? HDPE_RESULT_MATCH: HDPE_RESULT_MISMATCH;
}

static int filter_ioctl(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	uint32_t value;
	uint32_t empty;
	if (ctx->type != HDPE_CONTEXT_VFS) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	int ret = parse_short_to_marg_int_int(params, &(pool->multi_arg_layer),
		&value, &empty);
	if (ret != E_HM_OK) {
		return ret;
	}
	hm_debug("[HDPE-IOCTL] params %x  ioctl value %x\n", params, ctx->context.hdpe_fs_ctx.ioctl_value);
	return value == ctx->context.hdpe_fs_ctx.ioctl_value ? HDPE_RESULT_MATCH: HDPE_RESULT_MISMATCH;
}

static int filter_socket_specs(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	uint32_t key;
	uint32_t value;
	if (ctx->type != HDPE_CONTEXT_NETWORK) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	int ret = parse_short_to_marg_int_int(params, &(pool->multi_arg_layer),
		&key, &value);
	if (ret != E_HM_OK) {
		return ret;
	}
	hm_debug("[HDPE] Filter socket specs expected %d:0x%04x vs. got %d:0x%04x\n",
		key, value, ctx->context.hdpe_net_ctx.socket,
		ctx->context.hdpe_net_ctx.socket_value);

	return (key == ctx->context.hdpe_net_ctx.socket
		&& value == ctx->context.hdpe_net_ctx.socket_value) ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static int filter_dev_name(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	char *name = NULL;
	if (ctx->type != HDPE_CONTEXT_DEVHOST) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	ret = parse_short_to_literal(params, &(pool->literal_layer), &name);
	if (ret != E_HM_OK) {
		return ret;
	}
	return (strcmp(name, ctx->context.hdpe_devhost_ctx.name) == 0) ? \
		HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static int filter_dev_specs(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	uint32_t value;
	uint32_t empty;
	if (ctx->type != HDPE_CONTEXT_DEVHOST) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	int ret = parse_short_to_marg_int_int(params, &(pool->multi_arg_layer),
		&value, &empty);
	if (ret != E_HM_OK) {
		return ret;
	}
	hm_debug("[HDPE-DEV-IOCTL] params %x  ioctl value %x\n", params, ctx->context.hdpe_devhost_ctx.ioctl_value);
	return value == ctx->context.hdpe_devhost_ctx.ioctl_value ? HDPE_RESULT_MATCH: HDPE_RESULT_MISMATCH;
}

static int filter_require_id_type(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	return params == ctx->shared.id_type ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static int filter_proc_id_type(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	UNUSED(pool);
	if (ctx->type != HDPE_CONTEXT_SYSMGR) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	return params == ctx->context.hdpe_sysmgr_ctx.id_type ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static int filter_proc_uid_lt(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	uint32_t value;
	uint32_t empty;
	if (ctx->type != HDPE_CONTEXT_SYSMGR) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	int ret = parse_short_to_marg_int_int(params, &(pool->multi_arg_layer), &value, &empty);
	if (ret != E_HM_OK) {
		return ret;
	}
	hm_debug("[HDPE] value %d uid %d\n", value, ctx->context.hdpe_sysmgr_ctx.uid);
	return ctx->context.hdpe_sysmgr_ctx.uid < value ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static int filter_proc_uid_gt(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	uint32_t value;
	uint32_t empty;
	if (ctx->type != HDPE_CONTEXT_SYSMGR) {
		hm_error("[HDPE] invalid hdpe context information.\n");
		return E_HM_INVAL;
	}
	int ret = parse_short_to_marg_int_int(params, &(pool->multi_arg_layer), &value, &empty);
	if (ret != E_HM_OK) {
		return ret;
	}
	hm_debug("[HDPE] value %d uid %d\n", value, ctx->context.hdpe_sysmgr_ctx.uid);
	return ctx->context.hdpe_sysmgr_ctx.uid > value ? HDPE_RESULT_MATCH : HDPE_RESULT_MISMATCH;
}

static filter_eval_func_t g_evaluate_table[FILTER_COUNT] = {
	[FILTER_PATH_LITERAL]               =   filter_path_literal,
	[FILTER_PATH_PREFIX]                =   filter_path_prefix,
	[FILTER_SUBPATH]                    =   filter_subpath,
	[FILTER_PATH_RADIX]                 =   filter_path_bitarray,

	[FILTER_SOCKET]                     =   filter_socket,
	[FILTER_SOCKET_SPECS]               =   filter_socket_specs,
	[FILTER_SIGNAL]                     =   filter_signal,
	[FILTER_IOCTL_SPECS]                =   filter_ioctl,
	[FILTER_DEV_NAME]                   =   filter_dev_name,
	[FILTER_DEV_SPECS]                  =   filter_dev_specs,
	[FILTER_PROC_ENCAPS]                =   filter_proc_encaps,
	[FILTER_PROC_PSL]                   =   filter_proc_psl,
	[FILTER_PROC_ID_TYPE]               =   filter_proc_id_type,

	[FILTER_REQUIRE_ENCAPS]             =   filter_encaps_bitarray,
	[FILTER_REQUIRE_PSL]                =   filter_require_psl,
	[FILTER_REQUIRE_ID_TYPE]            =   filter_require_id_type,
	[FILTER_PROC_UID_LT]                =   filter_proc_uid_lt,
	[FILTER_PROC_UID_GT]                =   filter_proc_uid_gt,
};

static int evaluate_hdpe_graph(const hdpe_graph_t *graph, uint32_t op,
							   const hdpe_context_t *ctx, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	int depth = 0;

	if (op >= OP_COUNT || !ctx || !pool || !graph) {
		hm_error("[HDPE] invalid hdpe policy context information.\n");
		return E_HM_INVAL;
	}

	const hdpe_node_t *ptr = graph->nodes + graph->op[op];

	while (ptr->node_type == NODE_TYPE_NONTERMINAL) {
		hm_debug("[HDPE_EVAL] filter_type: %d, filter_param: %d\n", ptr->filter_type, ptr->filter_param);

		ret = g_evaluate_table[ptr->filter_type](ptr->filter_param, ctx, pool);
		if (ret == HDPE_RESULT_MATCH) {
			hm_debug("[HDPE_EVAL] HDPE_RESULT_MATCH!\n");
			ptr = graph->nodes + ptr->match_offset;
		} else if (ret == HDPE_RESULT_MISMATCH) {
			hm_debug("[HDPE_EVAL] HDPE_RESULT_MISMATCH!\n");
			ptr = graph->nodes + ptr->mismatch_offset;
		} else {
			hm_error("[HDPE] Evaluation terminated due to error code: %d.\n", ret);
			return ret;
		}
		depth += 1;
		if (depth > MAX_EVALUATION_DEPTH) {
			hm_error("[HDPE] Evaluation depth exceeded the limit, potential dead loop detected.\n");
			return E_HM_INVAL;
		}
	}
	return (ptr->node_type == NODE_TYPE_ALLOW) ? E_HM_OK : E_HM_ACCES;
}

int get_encaps_bitarray_from_b_cred(struct base_cred *b_cred, encaps_bitarray_t *encaps_bitarray)
{
	int ret = E_HM_OK;

	if (b_cred->encaps_idx == 0) {
		return E_HM_INVAL;
	}

	struct sec_cred_encaps *encaps_cred = sec_encaps_coobj_idx_to_ptr(b_cred->encaps_idx);
	if (encaps_cred == NULL) {
		return E_HM_INVAL;
	}

	int count = (int)encaps_cred->count;
	if (count == 0 || count > ENCAPS_BITARRAY_SIZE) {
		return E_HM_INVAL;
	}

	size_t encaps_list_idx = encaps_cred->idx;
	if (encaps_list_idx == 0) {
		return E_HM_INVAL;
	}

	struct sec_encaps *encaps_list = sec_encaps_coobj_idx_to_ptr(encaps_list_idx);
	if (encaps_list == NULL) {
		return E_HM_INVAL;
	}

	for (int i = 0; i < count; ++i) {
		if (encaps_list[i].key < HDPE_ENCAPS_OFFSET || encaps_list[i].key >= HDPE_ENCAPS_OFFSET + ENCAPS_BITARRAY_SIZE) {
			continue;
		}
		uint32_t bit = encaps_list[i].key - HDPE_ENCAPS_OFFSET;
		if (bit < UINT64_LEN) {
			encaps_bitarray->bit0 |= 1UL << (bit);
		} else {
			encaps_bitarray->bit1 |= 1UL << (bit - UINT64_LEN);
		}
	}
	return ret;
}

int get_encaps_bitarray(const struct sec_chk_cred *cred, encaps_bitarray_t *encaps_bitarray)
{
	int ret = E_HM_OK;
	if (cred == NULL || cred->base_cred == NULL) {
		hm_debug("[HDPE] failed to get encaps bitarray due to NULL cred/base_cred\n");
		return E_HM_INVAL;
	}
	struct base_cred *b_cred = (struct base_cred *)(cred->base_cred);
	if (b_cred == NULL) {
		return E_HM_INVAL;
	}

#ifdef ENABLE_PAC_HARD_CODE
	if (cred->local_mem_flag == LOCAL_CRED_FLAG) {
		/* local */
		hm_pacga_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, PAC_CHECK_NO_RETRY);
	} else {
		/* shared_mem */
		hm_pacdb_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, cred->cred_idx, PAC_CHECK_NO_RETRY);
	}
#endif

	ret = get_encaps_bitarray_from_b_cred(b_cred, encaps_bitarray);

	return ret;
}

int hdpe_evaluate(uint32_t op, hdpe_context_t *ctx)
{
	int err = E_HM_OK;

	hdpe_policy_t *hdpe_pol = hdpe_policy_get();
	if (hdpe_pol == NULL || ctx == NULL) {
		return E_HM_INVAL;
	}

	hdpe_graph_t *graph = hdpe_pol->graph;
	hdpe_pool_t *pool = hdpe_pol->pool;

	if (ctx->type == HDPE_CONTEXT_VFS && ctx->context.hdpe_fs_ctx.path != NULL) {
		uint64_t path_bitarray[PATH_BITARRAY_SIZE_UL] = {0};
		err = hdpe_path_match(ctx->context.hdpe_fs_ctx.path, pool, path_bitarray);
		if (err != E_HM_OK) {
			return err;
		}
		ctx->context.hdpe_fs_ctx.path_bitarray[0] = path_bitarray[0];
		ctx->context.hdpe_fs_ctx.path_bitarray[1] = path_bitarray[1];
	}
	err = evaluate_hdpe_graph(graph, op, ctx, pool);
	return err;
}

static inline int lookup_capability(uint32_t encaps, hdpe_caplist_t *caplist, int cap, uint32_t psl)
{
	for (uint32_t i = 0; i < caplist->len; ++i) {
		if (caplist->items[i].encaps != encaps || caplist->items[i].psl > psl) {
			continue;
		}

		if ((caplist->items[i].cap_bitmap >> cap) & 1u) {
			return HDPE_RESULT_MATCH;
		}
	}
	return HDPE_RESULT_MISMATCH;
}

static int hdpe_filter_capability(struct sec_encaps *encaps_list, uint32_t count,
								  hdpe_caplist_t *caplist, int cap, uint32_t psl)
{
	int ret = HDPE_RESULT_MISMATCH;
	if (caplist == NULL) {
		hm_error("[HDPE] encaps cabaility map does not exist\n");
		return E_HM_INVAL;
	}

	for (uint32_t i = 0; i < count; ++i) {
		if (encaps_list[i].key >= HDPE_ENCAPS_OFFSET && encaps_list[i].key < HDPE_ENCAPS_OFFSET + ENCAPS_BITARRAY_SIZE) {
			ret = lookup_capability(encaps_list[i].key - HDPE_ENCAPS_OFFSET, caplist, cap, psl);
			if (ret == HDPE_RESULT_MATCH) {
				hm_debug("[HDPE] found capability %d for encaps %d\n", cap, encaps_list[i].key);
				return ret;
			}
		}
	}

	return HDPE_RESULT_MISMATCH;
}

int hdpe_cap_check(const struct sec_chk_cred *cred, hmsel_sid_t sid, int cap, unsigned int opts, bool initns)
{
	UNUSED(sid, opts, initns);
	int rc = E_HM_ACCES;
	switch (cap) {
		case POSIX_CAP_NET_RAW:
		case POSIX_CAP_SYS_PTRACE:
		case POSIX_CAP_KILL:
			if (cred == NULL || cred->base_cred == NULL) {
				return E_HM_INVAL;
			}
			struct base_cred *b_cred = (struct base_cred *)(cred->base_cred);
			struct sec_cred_encaps *encaps_cred = sec_encaps_coobj_idx_to_ptr(b_cred->encaps_idx);
			if (encaps_cred == NULL) {
				return E_HM_INVAL;
			}

			uint32_t count = encaps_cred->count;
			if (count == 0 || count > ENCAPS_BITARRAY_SIZE) {
				return E_HM_INVAL;
			}

			size_t encaps_list_idx = encaps_cred->idx;
			if (encaps_list_idx == 0) {
				return E_HM_INVAL;
			}

			struct sec_encaps *encaps_list = sec_encaps_coobj_idx_to_ptr(encaps_list_idx);
			if (encaps_list == NULL) {
				return E_HM_INVAL;
			}

			int psl = actvcall_hmcall_sec_get_psl();
			rc = hdpe_filter_capability(encaps_list, count, hdpe_caplist_of_rlx(), cap, psl);
			if (rc == HDPE_RESULT_MATCH) {
				hm_debug("[HDPE] encaps filter cap %d matched\n", cap);
				return E_HM_OK;
			}
			return E_HM_ACCES;
		default:
			break;
	}

	return rc;
}
