/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE policy enable hkip protect
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

// libhdpe
#include <libhmhdpe/hdpe_def.h>
#include <libhmhdpe/hdpe_service.h>
#include <libhmhdpe/hdpe_policy_ops.h>

#include <libhwsecurec/securec.h>

#include <lib/utils.h>
#include <vsync/atomic.h>
#include <hongmeng/errno.h>
#include <libhmlog/hmlog.h>
#include <hongmeng/panic.h>
#include <hmkernel/barrier.h>

#ifdef CONFIG_HKIP_HDPE_PROT
#include <libhmkip/prmem.h>
#include <libhmsrv_sys/hm_hkip.h>

#define SZ_1M 0x00100000
#define HDPE_POOL_SIZE 1
#define HDPE_POOL_CAP ((HDPE_POOL_SIZE) * SZ_1M)
#define HDPE_POOL_ALIGNMENT 32

prmem_pool_declare(hm_hdpe_pool, PRMEM_POOL_RO_NO_RECL,
				   HDPE_POOL_ALIGNMENT, PRMEM_UNDEFINED_REFILL, HDPE_POOL_CAP);

int hdpe_prmem_init(void)
{
	enum prmem_states prmem_status = hm_hkip_get_status() == E_HM_OK ? PRMEM_ENABLED : PRMEM_DISABLED;
	set_prmem_status(prmem_status);
	if (prmem_active()) {
		prmem_aux_init();
		prmem_pool(&hm_hdpe_pool, &pool_data(hm_hdpe_pool));
		prmem_init_nodes_cache();
	}
	hm_info("[HDPE] hkip protect status is %s, mprotect status is %d\n",
			get_prmem_status(), prmem_active());
	return E_HM_OK;
}

static void *hdpe_prmem_malloc(size_t size)
{
	if (size > MAX_POLICY_SIZE) {
		hm_error("[HDPE] malloc size is too large\n");
		return NULL;
	}
	if (prmem_active()) {
		return pmalloc(hm_hdpe_pool, size, PRMEM_NO_FLAGS);
	} else {
		void *ptr = malloc(size);
		if (ptr == NULL) {
			hm_error("[HDPE] malloc failed\n");
		}
		return ptr;
	}
}

static void hdpe_prmem_free(void *p)
{
	if (prmem_active()) {
		if (prmem_free_addr(hm_hdpe_pool, p) != E_HM_OK) {
			hm_error("[HDPE] failed to free prmem addr\n");
		}
	} else {
		free(p);
	}
}
#endif

static uint64_t graph_sizes[SIZE_IDX_GRAPH];
static uint64_t pool_sizes[SIZE_IDX_POOL];
static uint64_t caplist_sizes[SIZE_IDX_CAPL];

static int do_load_pool(const unsigned char *raw, uint64_t *offset);
static int do_load_graph(const unsigned char *raw, uint64_t *offset);
static int do_load_caplist(const unsigned char *raw, uint64_t *offset);


static inline uint64_t get_graph_node_size(const binary_metadata *bin_header)
{
	return sizeof(hdpe_node_t) * bin_header->cnode_total_number;
}

static inline uint64_t get_string_pool_size(const binary_metadata *bin_header)
{
	return sizeof(char) * bin_header->string_pool_layer_size;
}

static inline uint64_t get_string_pool_offset(const binary_metadata *bin_header)
{
	return sizeof(uint16_t) * bin_header->string_pool_offsets_number;
}

static inline uint64_t get_multi_arg_size(const binary_metadata *bin_header)
{
	return sizeof(multi_arguments) * bin_header->multi_arg_total_number;
}

static inline uint64_t get_radix_tree_total_size(const binary_metadata *bin_header)
{
	return bin_header->radix_tree_total_size;
}

static inline uint64_t get_radix_tree_node_size(const binary_metadata *bin_header)
{
	return sizeof(s_radix_node) * bin_header->radix_tree_node_number;
}

static inline uint64_t get_radix_tree_child_size(const binary_metadata *bin_header)
{
	return sizeof(uint16_t) * bin_header->radix_tree_child_number;
}

static inline uint64_t get_radix_tree_key_size(const binary_metadata *bin_header)
{
	return sizeof(char) * bin_header->radix_tree_key_size;
}

static inline uint64_t get_caplist_offset(const binary_metadata *bin_header)
{
	return bin_header->serialized_combined_radix_node_layer_start + get_radix_tree_total_size(bin_header);
}

static inline uint32_t get_caplist_item_count(const binary_metadata *bin_header)
{
	return (*(uint32_t *)((char *)bin_header + get_caplist_offset(bin_header)));
}

static inline uint64_t get_caplist_item_size(const binary_metadata *bin_header)
{
	return sizeof(encaps_caps_t) * get_caplist_item_count(bin_header);
}

static int check_metadata_size(const uint64_t raw_size)
{
	if (raw_size <= sizeof(binary_metadata)) {
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static int write_size(uint64_t *sizes, int idx, uint64_t offset, const uint64_t size)
{
	if (size <= offset) {
		return E_HM_INVAL;
	}

	sizes[idx] = offset;
	return E_HM_OK;
}

static int write_size_sum(uint64_t *sizes, int len, uint64_t *output, const uint64_t size)
{
	sizes[SIZE_IDX_TOTAL] = 0;
	*output = 0;
	for (int i = 1; i < len; ++i) {
		*output += sizes[i];
	}
	if (size <= *output) {
		return E_HM_INVAL;
	}
	sizes[SIZE_IDX_TOTAL] = *output;
	return E_HM_OK;
}

static int cal_all_struct_size(const uint64_t raw_size)
{
	int rc = E_HM_OK;
	rc = write_size(graph_sizes, SIZE_IDX_STRUCT, sizeof(hdpe_graph_t), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] write graph_sizes error\n");
		return rc;
	}
	rc = write_size(pool_sizes, SIZE_IDX_STRUCT, sizeof(hdpe_pool_t), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] write pool_sizes error\n");
		return rc;
	}
	rc = write_size(caplist_sizes, SIZE_IDX_STRUCT, sizeof(hdpe_caplist_t), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] write caplist_sizes error\n");
		return rc;
	}
	return E_HM_OK;
}

static int check_pool_size(const binary_metadata *bh, const uint64_t raw_size)
{
	int rc = write_size(pool_sizes, SIZE_IDX_POOL_LITERAL_CH, get_string_pool_size(bh), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-pool size verification failed: STRING POOL SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size(pool_sizes, SIZE_IDX_POOL_LITERAL_OF, get_string_pool_offset(bh), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-pool size verification failed: STRING POOL OFFSET SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size(pool_sizes, SIZE_IDX_POOL_MULTARG, get_multi_arg_size(bh), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-pool size verification failed: MULTI ARG SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size(pool_sizes, SIZE_IDX_POOL_RDX_TOTAL, get_radix_tree_total_size(bh), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-pool size verification failed: RADIX TREE SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size(pool_sizes, SIZE_IDX_POOL_RDX_NODE, get_radix_tree_node_size(bh), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-pool size verification failed: RADIX TREE NODE SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size(pool_sizes, SIZE_IDX_POOL_RDX_CHILD, get_radix_tree_child_size(bh), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-pool size verification failed: RADIX TREE CHILD SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size(pool_sizes, SIZE_IDX_POOL_RDX_KEY, get_radix_tree_key_size(bh), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-pool size verification failed: RADIX TREE KEY SIZE OUT OF BOUND\n");
		return rc;
	}
	return E_HM_OK;
}

static int cal_policy_sizes(const uint64_t raw_size, uint64_t *policy_size)
{
	uint64_t total_graph = 0;
	uint64_t total_pool = 0;
	uint64_t total_caplist = 0;
	*policy_size = 0;
	int rc = write_size_sum(graph_sizes, SIZE_IDX_GRAPH, &total_graph, raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy size verification failed: GRAPH SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size_sum(pool_sizes, SIZE_IDX_POOL_S, &total_pool, raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy size verification failed: POOL SIZE OUT OF BOUND\n");
		return rc;
	}
	rc = write_size_sum(caplist_sizes, SIZE_IDX_CAPL, &total_caplist, raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy size verification failed: CAPLIST SIZE OUT OF BOUND\n");
		return rc;
	}
	*policy_size = total_graph + total_pool + total_caplist;

	return E_HM_OK;
}

static int check_raw_stack_sequence(const unsigned char *raw, const uint64_t raw_size)
{
	uint64_t offset = sizeof(binary_metadata);
	binary_metadata *bh = (binary_metadata *)raw;
	if (bh->string_pool_offsets != offset || (offset + pool_sizes[SIZE_IDX_POOL_LITERAL_OF] >= raw_size)) {
		hm_error("[HDPE] policy size verification failed: STRING POOL OFFSET OUT OF BOUND\n");
		return E_HM_INVAL;
	}

	offset += pool_sizes[SIZE_IDX_POOL_LITERAL_OF];
	if (bh->string_pool_layer_start != offset || (offset + pool_sizes[SIZE_IDX_POOL_LITERAL_CH] >= raw_size)) {
		hm_error("[HDPE] policy size verification failed: STRING POOL CHAR OUT OF BOUND\n");
		return E_HM_INVAL;
	}

	offset += pool_sizes[SIZE_IDX_POOL_LITERAL_CH];
	if (bh->multi_arg_layer_start != offset || (offset + pool_sizes[SIZE_IDX_POOL_MULTARG] >= raw_size)) {
		hm_error("[HDPE] policy size verification failed: MULTIARG OUT OF BOUND\n");
		return E_HM_INVAL;
	}

	offset += pool_sizes[SIZE_IDX_POOL_MULTARG];
	if (bh->cnode_layer_start != offset || (offset + graph_sizes[SIZE_IDX_GRAPH_NODES] >= raw_size)) {
		hm_error("[HDPE] policy size verification failed: GRAPH OUT OF BOUND\n");
		return E_HM_INVAL;
	}

	offset += graph_sizes[SIZE_IDX_GRAPH_NODES];
	if (bh->serialized_combined_radix_node_layer_start != offset ||
		(offset + bh->radix_tree_total_size >= raw_size) ||
		(pool_sizes[SIZE_IDX_POOL_RDX_NODE] + pool_sizes[SIZE_IDX_POOL_RDX_CHILD]
		+ pool_sizes[SIZE_IDX_POOL_RDX_KEY] != bh->radix_tree_total_size)) {
		hm_error("[HDPE] policy size verification failed: RADIX POOL OUT OF BOUND\n");
		return E_HM_INVAL;
	}

	offset += bh->radix_tree_total_size + sizeof(uint32_t);
	if (offset + caplist_sizes[SIZE_IDX_CAPL_ITEM] != raw_size) {
		hm_error("[HDPE] policy size verification failed: CAPLIST OUT OF BOUND\n");
		return E_HM_INVAL;
	}

	return E_HM_OK;
}

static int check_and_calculate_policy_size(const unsigned char *raw, const uint64_t raw_size,
										   uint64_t *policy_size)
{
	int rc = E_HM_OK;
	rc = check_metadata_size(raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy size verification failed: BINARY HEADER MISMATCH\n");
		return rc;
	}
	rc = cal_all_struct_size(raw_size);
	if (rc != E_HM_OK) {
		return rc;
	}

	binary_metadata *bin_header = (binary_metadata *)raw;
	rc = write_size(graph_sizes, SIZE_IDX_GRAPH_NODES, get_graph_node_size(bin_header), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-graph size verification failed: GRAPH NODES SIZE OUT OF BOUND\n");
		return rc;
	}

	rc = check_pool_size(bin_header, raw_size);
	if (rc != E_HM_OK) {
		return rc;
	}

	uint64_t caplist_offset = get_caplist_offset(bin_header);
	if (caplist_offset + sizeof(uint32_t) > raw_size || caplist_offset > UINT64_MAX - sizeof(uint32_t)) {
		hm_error("[HDPE] policy-graph size verification failed: CAPLIST SIZE FETCH\n");
		return E_HM_INVAL;
	}

	rc = write_size(caplist_sizes, SIZE_IDX_CAPL_ITEM, get_caplist_item_size(bin_header), raw_size);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] policy-graph size verification failed: CAPLIST ITEM SIZE OUT OF BOUND\n");
		return rc;
	}

	rc = cal_policy_sizes(raw_size, policy_size);
	if (rc != E_HM_OK) {
		return rc;
	}

	rc = check_raw_stack_sequence(raw, raw_size);
	if (rc != E_HM_OK) {
		return rc;
	}

	return E_HM_OK;
}

struct hdpe_state hdpe_states = {0};

hdpe_policy_t *hdpe_policy_get(void)
{
	return &(hdpe_states.policy);
}

static hdpe_graph_t *hdpe_graph_of_rlx(void)
{
	return hdpe_states.policy.graph;
}

static hdpe_pool_t *hdpe_pool_of_rlx(void)
{
	return hdpe_states.policy.pool;
}

hdpe_caplist_t *hdpe_caplist_of_rlx(void)
{
	return hdpe_states.policy.caplist;
}

static void hdpe_free_graph(hdpe_graph_t *g)
{
#ifdef CONFIG_HKIP_HDPE_PROT
	hdpe_prmem_free(g->nodes);
	hdpe_prmem_free(g);
#else
	free(g->nodes);
	g->nodes= NULL;
	free(g);
#endif
}

static void hdpe_free_pool(hdpe_pool_t *p)
{
#ifdef CONFIG_HKIP_HDPE_PROT
	hdpe_prmem_free(p);
#else
	free(p);
#endif
}

static void hdpe_free_caplist(hdpe_caplist_t *c)
{
#ifdef CONFIG_HKIP_HDPE_PROT
	hdpe_prmem_free(c->items);
	hdpe_prmem_free(c);
#else
	free(c->items);
	c->items = NULL;
	free(c);
#endif
}

#ifdef CONFIG_HKIP_HDPE_PROT
static hdpe_graph_t *hdpe_graph_of(void)
{
	hdpe_policy_t *pol = hdpe_policy_get();
	vatomicptr_t *vptr = (vatomicptr_t *)(uintptr_t)(&pol->graph);
	return (hdpe_graph_t *)vatomicptr_read_acq(vptr);
}

static hdpe_pool_t *hdpe_pool_of(void)
{
	hdpe_policy_t *pol = hdpe_policy_get();
	vatomicptr_t *vptr = (vatomicptr_t *)(uintptr_t)(&pol->pool);
	return (hdpe_pool_t *)vatomicptr_read_acq(vptr);
}

static hdpe_caplist_t *hdpe_caplist_of(void)
{
	hdpe_policy_t *pol = hdpe_policy_get();
	vatomicptr_t *vptr = (vatomicptr_t *)(uintptr_t)(&pol->caplist);
	return (hdpe_caplist_t *)vatomicptr_read_acq(vptr);
}
#else
static hdpe_graph_t *hdpe_graph_of(void)
{
	hdpe_graph_t *temp = __read_once(hdpe_states.policy.graph);
	__smp_rmb();
	return temp;
}

static hdpe_pool_t *hdpe_pool_of(void)
{
	hdpe_pool_t *temp = __read_once(hdpe_states.policy.pool);
	__smp_rmb();
	return temp;
}

static hdpe_caplist_t *hdpe_caplist_of(void)
{
	hdpe_caplist_t *temp = __read_once(hdpe_states.policy.caplist);
	__smp_rmb();
	return temp;
}
#endif

/* graph resource allocator */
#ifdef CONFIG_HKIP_HDPE_PROT
static int graph_resource_alloc(hdpe_graph_t **gp)
{
	int rc = E_HM_OK;
	uint64_t struct_size = graph_sizes[SIZE_IDX_STRUCT];
	hdpe_graph_t *graph = (hdpe_graph_t *)hdpe_prmem_malloc(struct_size);
	if (graph == NULL) {
		hm_error("[HDPE] failed to alloc hdpe graph memory\n");
		return E_HM_NOMEM;
	}

	rc = memset_s(graph, struct_size, 0, struct_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init graph data\n");
		hdpe_prmem_free(graph);
		return E_HM_INVAL;
	}

	uint64_t nodesize = graph_sizes[SIZE_IDX_GRAPH_NODES];
	graph->nodes = (hdpe_node_t *)hdpe_prmem_malloc(nodesize);
	if (graph->nodes == NULL) {
		rc = E_HM_NOMEM;
		hm_error("[HDPE] failed to alloc node memory for hdpe graph\n");
		hdpe_prmem_free(graph);
		return E_HM_NOMEM;
	}

	rc = memset_s(graph->nodes, nodesize, 0, nodesize);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init node memory for hdpe graph\n");
		hdpe_prmem_free(graph->nodes);
		hdpe_prmem_free(graph);
		return E_HM_INVAL;
	}

	*gp = graph;
	return E_HM_OK;
}
#else
static int graph_resource_alloc(hdpe_graph_t **gp)
{
	int rc = E_HM_OK;
	uint64_t struct_size = graph_sizes[SIZE_IDX_STRUCT];
	hdpe_graph_t *graph = (hdpe_graph_t *)malloc(struct_size);
	if (graph == NULL) {
		hm_error("[HDPE] failed to alloc hdpe graph memory\n");
		return E_HM_NOMEM;
	}

	rc = memset_s(graph, struct_size, 0, struct_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init graph data\n");
		free(graph);
		return E_HM_INVAL;
	}

	uint64_t nodesize = graph_sizes[SIZE_IDX_GRAPH_NODES];
	graph->nodes = (hdpe_node_t *)malloc(nodesize);
	if (graph->nodes == NULL) {
		rc = E_HM_NOMEM;
		hm_error("[HDPE] failed to alloc node memory for hdpe graph\n");
		free(graph);
		return E_HM_NOMEM;
	}

	rc = memset_s(graph->nodes, nodesize, 0, nodesize);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init node memory for hdpe graph\n");
		free(graph->nodes);
		free(graph);
		return E_HM_INVAL;
	}

	*gp = graph;
	return E_HM_OK;
}
#endif

/* pool resource allocator */
#ifdef CONFIG_HKIP_HDPE_PROT
static int pool_resource_alloc(hdpe_pool_t **gp)
{
	int rc = E_HM_OK;
	uint64_t pool_size = pool_sizes[SIZE_IDX_TOTAL];

	hdpe_pool_t *pool = (hdpe_pool_t *)hdpe_prmem_malloc(pool_size);
	if (pool == NULL) {
		hm_error("[HDPE] failed to alloc hdpe pool memory\n");
		return E_HM_NOMEM;
	}

	rc = memset_s(pool, pool_size, 0, pool_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init pool data\n");
		hdpe_prmem_free(pool);
		return E_HM_INVAL;
	}

	*gp = pool;
	return E_HM_OK;
}
#else
static int pool_resource_alloc(hdpe_pool_t **gp)
{
	int rc = E_HM_OK;
	uint64_t pool_size = pool_sizes[SIZE_IDX_TOTAL];

	hdpe_pool_t *pool = (hdpe_pool_t *)malloc(pool_size);
	if (pool == NULL) {
		hm_error("[HDPE] failed to alloc hdpe pool memory\n");
		return E_HM_NOMEM;
	}

	rc = memset_s(pool, pool_size, 0, pool_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init pool data\n");
		free(pool);
		return E_HM_INVAL;
	}

	*gp = pool;
	return E_HM_OK;
}
#endif

#ifdef CONFIG_HKIP_HDPE_PROT
static int caplist_resource_allocate(hdpe_caplist_t **cp)
{
	int rc = E_HM_OK;
	uint64_t struct_size = caplist_sizes[SIZE_IDX_STRUCT];
	hdpe_caplist_t *caplist = (hdpe_caplist_t *)hdpe_prmem_malloc(struct_size);
	if (caplist == NULL) {
		hm_error("[HDPE] failed to alloc hdpe caplist memory\n");
		return E_HM_NOMEM;
	}

	rc = memset_s(caplist, struct_size, 0, struct_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init caplist data\n");
		hdpe_prmem_free(caplist);
		return E_HM_INVAL;
	}

	uint64_t cap_size = caplist_sizes[SIZE_IDX_CAPL_ITEM];
	caplist->items = (encaps_caps_t *)hdpe_prmem_malloc(cap_size);
	if (caplist->items == NULL) {
		hm_error("[HDPE] failed to alloc item memory for hdpe caplist\n");
		hdpe_prmem_free(caplist);
		return E_HM_NOMEM;
	}

	rc = memset_s(caplist->items, cap_size, 0, cap_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init item memory for hdpe caplist\n");
		hdpe_prmem_free(caplist->items);
		hdpe_prmem_free(caplist);
		return E_HM_INVAL;
	}

	*cp = caplist;
	return E_HM_OK;
}
#else
static int caplist_resource_allocate(hdpe_caplist_t **cp)
{
	int rc = E_HM_OK;
	uint64_t struct_size = caplist_sizes[SIZE_IDX_STRUCT];
	hdpe_caplist_t *caplist = (hdpe_caplist_t *)malloc(struct_size);
	if (caplist == NULL) {
		hm_error("[HDPE] failed to alloc hdpe caplist memory\n");
		return E_HM_NOMEM;
	}

	rc = memset_s(caplist, struct_size, 0, struct_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init caplist data\n");
		free(caplist);
		return E_HM_INVAL;
	}

	uint64_t cap_size = caplist_sizes[SIZE_IDX_CAPL_ITEM];
	caplist->items = (encaps_caps_t *)malloc(cap_size);
	if (caplist->items == NULL) {
		hm_error("[HDPE] failed to alloc item memory for hdpe caplist\n");
		free(caplist);
		return E_HM_NOMEM;
	}

	rc = memset_s(caplist->items, cap_size, 0, cap_size);
	if (rc != EOK) {
		hm_error("[HDPE] failed to init item memory for hdpe caplist\n");
		free(caplist->items);
		free(caplist);
		return E_HM_INVAL;
	}

	*cp = caplist;
	return E_HM_OK;
}
#endif

static void hdpe_graph_set(hdpe_graph_t *graph)
{
#ifdef CONFIG_HKIP_HDPE_PROT
	vatomicptr_t *vptr = (vatomicptr_t *)(uintptr_t)(&hdpe_states.policy.graph);
	vatomicptr_write_rel(vptr, (void *)graph);
#else
	__smp_wmb();
	__write_once(hdpe_states.policy.graph, graph);
#endif
}

static void hdpe_pool_set(hdpe_pool_t *pool)
{
#ifdef CONFIG_HKIP_HDPE_PROT
	vatomicptr_t *vptr = (vatomicptr_t *)(uintptr_t)(&hdpe_states.policy.pool);
	vatomicptr_write_rel(vptr, (void *)pool);
#else
	__smp_wmb();
	__write_once(hdpe_states.policy.pool, pool);
#endif
}

static void hdpe_caplist_set(hdpe_caplist_t *caplist)
{
#ifdef CONFIG_HKIP_HDPE_PROT
	vatomicptr_t *vptr = (vatomicptr_t *)(uintptr_t)(&hdpe_states.policy.caplist);
	vatomicptr_write_rel(vptr, (void *)caplist);
#else
	__smp_wmb();
	__write_once(hdpe_states.policy.caplist, caplist);
#endif
}

static void graph_load_uncommit(void)
{
	hdpe_graph_set(NULL);
}

static void pool_load_uncommit(void)
{
	hdpe_pool_set(NULL);
}

static void caplist_load_uncommit(void)
{
	hdpe_caplist_set(NULL);
}

static int policy_load_ptr_check(void)
{
	if (hdpe_graph_of() != NULL) {
		hm_error("[HDPE] graph existed\n");
		return E_HM_INVAL;
	}
	if (hdpe_pool_of() != NULL) {
		hm_error("[HDPE] pool existed\n");
		return E_HM_INVAL;
	}
	if (hdpe_caplist_of() != NULL) {
		hm_error("[HDPE] caplist existed\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static int policy_load_fallback_graph_check(void)
{
	if (hdpe_graph_of() == NULL) {
		hm_error("[HDPE] graph does not exist\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static int policy_load_fallback_pool_check(void)
{
	if (hdpe_pool_of() == NULL) {
		hm_error("[HDPE] pool does not exist\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static int policy_load_fallback_caplist_check(void)
{
	if (hdpe_caplist_of() == NULL) {
		hm_error("[HDPE] caplist does not exist\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static int hdpe_policy_check_and_load(const unsigned char *data, uint64_t *offset)
{
	int rc = E_HM_OK;
	rc = policy_load_ptr_check();
	if (rc != E_HM_OK) {
		hm_error("[HDPE] load ptr check failed\n");
		return rc;
	}

	rc = do_load_graph(data, offset);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] load graph failed\n");
		return rc;
	}

	rc = do_load_pool(data, offset);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] load pool failed, fallback\n");
		(void)hdpe_load_policy_fallback(FBK_GRAPH);
		return rc;
	}

	rc = do_load_caplist(data, offset);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] load caplist failed, fallback\n");
		(void)hdpe_load_policy_fallback(FBK_GRAPH | FBK_POOL);
		return rc;
	}
	return E_HM_OK;
}

int hdpe_load_policy_prmem(const unsigned char *data, const size_t size)
{
	int rc = E_HM_OK;
	uint64_t offset = 0;
	uint64_t total_size = 0;

	rc = check_and_calculate_policy_size(data, size, &total_size);
	if (rc != E_HM_OK) {
		return rc;
	}

	raw_mutex_lock(&hdpe_states.load_lock);

	rc = hdpe_policy_check_and_load(data, &offset);
	if (rc != E_HM_OK) {
		raw_mutex_unlock(&hdpe_states.load_lock);
		return rc;
	}

	if (offset != total_size) {
		hm_error("[HDPE] serialized data length check failed\n");
		(void)hdpe_load_policy_fallback(FBK_GRAPH | FBK_POOL | FBK_CAPLST);
		raw_mutex_unlock(&hdpe_states.load_lock);
		return E_HM_INVAL;
	}

	rc = check_hdpe_policy_sanity(&hdpe_states.policy);
	if (rc != E_HM_OK) {
		hm_error("[HDPE] serialized data sanity check failed, fallback\n");
		(void)hdpe_load_policy_fallback(FBK_GRAPH | FBK_POOL | FBK_CAPLST);
		raw_mutex_unlock(&hdpe_states.load_lock);
		return E_HM_INVAL;
	}

#ifdef CONFIG_HKIP_HDPE_PROT
	if (prmem_active()) {
		prmem_protect_pool(hm_hdpe_pool);
	}
#endif
	raw_mutex_unlock(&hdpe_states.load_lock);
	return E_HM_OK;
}

static int do_load_graph(const unsigned char *raw, uint64_t *offset)
{
	int rc = E_HM_OK;
	hdpe_graph_t *graph = NULL;
	hdpe_node_t *cnode_layer = NULL;
	binary_metadata *bin_header = (binary_metadata *)raw;

	rc = graph_resource_alloc(&graph);
	if (rc != E_HM_OK) {
		return rc;
	}

	__write_once(graph->nodes_len, bin_header->cnode_total_number);
	for (int i = 0; i < OP_COUNT; i++) {
		__write_once(graph->op[i], bin_header->op[i]);
	}

	uint64_t nodes_size = graph_sizes[SIZE_IDX_GRAPH_NODES];
	cnode_layer = (hdpe_node_t *)(raw + bin_header->cnode_layer_start);
	rc = memcpy_s(graph->nodes, nodes_size, cnode_layer, nodes_size);
	if (rc != EOK) {
		hdpe_free_graph(graph);
		hm_error("[HDPE] load graph->nodes failed\n");
		return rc;
	}

	hdpe_graph_set(graph);
	*offset += sizeof(hdpe_graph_t);
	*offset += nodes_size;
	return E_HM_OK;
}

static int fill_string_pool(hdpe_pool_t **gp, const unsigned char *raw, uint64_t *offset)
{
	int rc = E_HM_OK;
	hdpe_pool_t *pool = *gp;
	char *s_pool_layer = NULL;
	uint16_t *s_pool_offset = NULL;
	binary_metadata *bin_header = (binary_metadata *) raw;

	__write_once(pool->literal_layer.ch_len, bin_header->string_pool_layer_size);
	uint64_t ch_size = pool_sizes[SIZE_IDX_POOL_LITERAL_CH];
	if (pool->literal_layer.ch_len > 0) {
		pool->literal_layer.ch = (char *)((char *)pool + *offset);
		s_pool_layer = (char *)(raw + bin_header->string_pool_layer_start);
		rc = memcpy_s(pool->literal_layer.ch, ch_size, s_pool_layer, ch_size);
		if (rc != EOK) {
			hm_error("[HDPE] load pool->literal_layer.ch failed\n");
			return rc;
		}
	}
	*offset += ch_size;

	__write_once(pool->literal_layer.offsets_len, bin_header->string_pool_offsets_number);
	uint64_t offset_size = pool_sizes[SIZE_IDX_POOL_LITERAL_OF];
	if (pool->literal_layer.offsets_len > 0) {
		pool->literal_layer.offsets = (uint16_t *)((char *)pool + *offset);
		s_pool_offset = (uint16_t *)(raw + bin_header->string_pool_offsets);
		rc = memcpy_s(pool->literal_layer.offsets, offset_size, s_pool_offset, offset_size);
		if (rc != EOK) {
			hm_error("[HDPE] load pool->literal_layer.offsets failed\n");
			return rc;
		}
	}

	*offset += offset_size;
	*gp = pool;
	return E_HM_OK;
}

static int fill_multiarg(hdpe_pool_t **gp, const unsigned char *raw, uint64_t *offset)
{
	int rc = E_HM_OK;
	hdpe_pool_t *pool = *gp;
	multi_arguments *multi_arg_layer;
	binary_metadata *bin_header = (binary_metadata *)raw;

	pool->multi_arg_layer.multi_args = (multi_arguments *)((char *)pool + *offset);
	__write_once(pool->multi_arg_layer.multi_arg_len, bin_header->multi_arg_total_number);
	uint64_t multi_size = pool_sizes[SIZE_IDX_POOL_MULTARG];
	if (pool->multi_arg_layer.multi_arg_len > 0) {
		multi_arg_layer = (multi_arguments *)(raw + bin_header->multi_arg_layer_start);
		rc = memcpy_s(pool->multi_arg_layer.multi_args, multi_size, multi_arg_layer, multi_size);
		if (rc != EOK) {
			hm_error("[HDPE] load pool->multi_arg_layer.multi_args failed\n");
			return rc;
		}
	}

	*offset += multi_size;
	*gp = pool;
	return E_HM_OK;
}

static int fill_radix_nodes(hdpe_pool_t **gp, const unsigned char *raw, uint64_t *offset)
{
	int rc = E_HM_OK;
	char *rt_layer = NULL;
	hdpe_pool_t *pool = *gp;
	binary_metadata *bin_header = (binary_metadata *)raw;

	__write_once(pool->radix_tree_layer.radix_tree_size, bin_header->radix_tree_total_size);
	uint64_t cur_radix_size = pool_sizes[SIZE_IDX_POOL_RDX_TOTAL];
	pool->radix_tree_layer.radix_nodes = (s_radix_node *)((char *)pool + *offset);
	pool->radix_tree_layer.child_array = (uint16_t *)((char *)pool + *offset);
	pool->radix_tree_layer.keys = (char *)((char *)pool + *offset);
	if (pool->radix_tree_layer.radix_tree_size > 0) {
		rt_layer = (char *)(raw + bin_header->serialized_combined_radix_node_layer_start);
		rc = memcpy_s(pool->radix_tree_layer.radix_nodes, cur_radix_size, rt_layer, cur_radix_size);
		if (rc != EOK) {
			hm_error("[HDPE] load pool->radix_tree_layer.radix_nodes failed\n");
			return rc;
		}

		pool->radix_tree_layer.child_array = (uint16_t *)((char *)pool->radix_tree_layer.radix_nodes
												+ get_radix_tree_node_size(bin_header));
		pool->radix_tree_layer.keys = (char *)pool->radix_tree_layer.child_array
												+ get_radix_tree_child_size(bin_header);
		pool->radix_tree_layer.radix_node_number = bin_header->radix_tree_node_number;
		pool->radix_tree_layer.radix_child_number = bin_header->radix_tree_child_number;
		pool->radix_tree_layer.radix_keys_number = bin_header->radix_tree_key_size;
	} else {
		pool->radix_tree_layer.keys = NULL;
		pool->radix_tree_layer.child_array = NULL;
		pool->radix_tree_layer.radix_nodes = NULL;
		pool->radix_tree_layer.radix_node_number = 0;
		pool->radix_tree_layer.radix_child_number = 0;
		pool->radix_tree_layer.radix_keys_number = 0;
	}

	*offset += pool->radix_tree_layer.radix_tree_size;
	*gp = pool;
	return rc;
}

static int do_load_pool(const unsigned char *raw, uint64_t *offset)
{
	int rc = E_HM_OK;
	uint64_t cur_offset = sizeof(hdpe_pool_t);
	hdpe_pool_t *pool = NULL;
	rc = pool_resource_alloc(&pool);
	if (rc != E_HM_OK) {
		return rc;
	}

	rc = fill_string_pool(&pool, raw, &cur_offset);
	if (rc != E_HM_OK) {
		hdpe_free_pool(pool);
		return rc;
	}

	rc = fill_multiarg(&pool, raw, &cur_offset);
	if (rc != E_HM_OK) {
		hdpe_free_pool(pool);
		return rc;
	}

	rc = fill_radix_nodes(&pool, raw, &cur_offset);
	if (rc != E_HM_OK) {
		hdpe_free_pool(pool);
		return rc;
	}

	hdpe_pool_set(pool);
	*offset += cur_offset;
	return E_HM_OK;
}

static int do_load_caplist(const unsigned char *raw, uint64_t *offset)
{
	int rc = E_HM_OK;
	encaps_caps_t *caplist_layer = NULL;
	binary_metadata *bin_header = (binary_metadata *)raw;

	hdpe_caplist_t *caplist = NULL;
	rc = caplist_resource_allocate(&caplist);
	if (rc != E_HM_OK) {
		return rc;
	}

	uint64_t last_offset = bin_header->serialized_combined_radix_node_layer_start + bin_header->radix_tree_total_size;
	caplist_layer = (encaps_caps_t*)(raw + last_offset + sizeof(uint32_t));
	uint32_t clen = *(uint32_t*)(raw + last_offset);
	__write_once(caplist->len, clen);

	uint64_t items_size = caplist_sizes[SIZE_IDX_CAPL_ITEM];
	rc = memcpy_s(caplist->items, items_size, caplist_layer, items_size);
	if (rc != EOK) {
		hdpe_free_caplist(caplist);
		return rc;
	}

	hdpe_caplist_set(caplist);
	*offset += sizeof(hdpe_caplist_t);
	*offset += items_size;
	return E_HM_OK;
}

int hdpe_load_policy_fallback(uint16_t opt)
{
	int rc = E_HM_OK;
	hdpe_graph_t *graph;
	hdpe_pool_t *pool;
	hdpe_caplist_t *caplist;

	raw_mutex_lock(&hdpe_states.load_fallback_lock);
	if ((opt & (FBK_GRAPH | FBK_POOL | FBK_CAPLST)) == 0) {
		hm_error("[HDPE] no policy to fallback!\n");
		raw_mutex_unlock(&hdpe_states.load_fallback_lock);
		return E_HM_INVAL;
	}

	if ((opt & FBK_GRAPH) == FBK_GRAPH) {
		rc = policy_load_fallback_graph_check();
		if (rc != E_HM_OK) {
			hm_error("[HDPE] hdpe graph fallback failed\n");
			raw_mutex_unlock(&hdpe_states.load_fallback_lock);
			return rc;
		}
		graph = hdpe_graph_of_rlx();
		hdpe_free_graph(graph);
		graph_load_uncommit();
	}

	if ((opt & FBK_POOL) == FBK_POOL) {
		rc = policy_load_fallback_pool_check();
		if (rc != E_HM_OK) {
			hm_error("[HDPE] hdpe pool fallback failed\n");
			raw_mutex_unlock(&hdpe_states.load_fallback_lock);
			return E_HM_INVAL;
		}
		pool = hdpe_pool_of_rlx();
		hdpe_free_pool(pool);
		pool_load_uncommit();
	}

	if ((opt & FBK_CAPLST) == FBK_CAPLST) {
		rc = policy_load_fallback_caplist_check();
		if (rc != E_HM_OK) {
			hm_error("[HDPE] hdpe caplist fallback failed\n");
			raw_mutex_unlock(&hdpe_states.load_fallback_lock);
			return E_HM_INVAL;
		}
		caplist = hdpe_caplist_of_rlx();
		hdpe_free_caplist(caplist);
		caplist_load_uncommit();
	}

	raw_mutex_unlock(&hdpe_states.load_fallback_lock);
	return E_HM_OK;
}
