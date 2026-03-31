// SPDX-License-Identifier: GPL-2.0-only
/*
 * net/sched/sch_netsim.c	Network simulator
 */

#include <linux/mm.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/skbuff.h>
#include <linux/rtnetlink.h>
#include <linux/rbtree.h>

#include <net/sock.h>
#include <net/netlink.h>
#include <net/pkt_sched.h>
#include <securec.h>

#define LATENCY_MAX 600000000000ULL // 10mins
#define LOSS_MAX 0xFFFFFFFFU // 100%
#define BANDWIDTH_MAX (1ULL << 40) // 1TB
#define BANDWIDTH_MIN 1 // 1b
#define BANDWIDTH_NOLIMIT 0
#define DURATION_MIN 1000000000ULL // 1s
#define DURATION_MAX 3600000000000ULL // 1h
#define LIMIT_DEFAULT 1000

struct disttable {
	u32 size;
	s16 table[];
};

struct netsim_sched_data {
	/* internal t(ime)fifo qdisc uses t_root and sch->limit */
	struct rb_root t_root;

	/* a linear queue; reduces rbtree rebalancing when jitter is low */
	struct sk_buff	*t_head;
	struct sk_buff	*t_tail;

	struct qdisc_watchdog watchdog;

	u64 time_base;
	u64 duration;
	u32 limit;
	struct tc_netsim_latency latency;
	struct disttable *latency_dist;
	struct tc_netsim_loss loss;
	struct disttable *loss_dist;
	struct tc_netsim_bandwidth bandwidth;
	struct disttable *bandwidth_dist;
};

struct netsim_skb_cb {
	u64 time_to_send;
};

#define is_linear(distribution) \
	((distribution) == NETSIM_LINEAR_INC || (distribution) == NETSIM_LINEAR_DEC)

static inline struct netsim_skb_cb *netsim_skb_cb(struct sk_buff *skb)
{
	/* we assume we can use skb next/prev/tstamp as storage for rb_node */
	qdisc_cb_private_validate(skb, sizeof(struct netsim_skb_cb));
	return (struct netsim_skb_cb *)qdisc_skb_cb(skb)->data;
}

static u64 random_dist(u64 mu, u64 sigma, const struct disttable *dist)
{
	s64 x;
	long t;
	u64 rnd;

	if (sigma == 0)
		return mu;

	rnd = get_random_u64();

	/* default uniform distribution */
	if (dist == NULL)
		return ((rnd % (2 * sigma)) + mu) - sigma;

	t = dist->table[rnd % dist->size];
	x = (sigma % NETSIM_DIST_SCALE) * t;
	if (x >= 0)
		x += NETEM_DIST_SCALE/2;
	else
		x -= NETEM_DIST_SCALE/2;

	return x / NETSIM_DIST_SCALE + (sigma / NETSIM_DIST_SCALE) * t + mu;
}

static u64 packet_time_ns(u64 len, u64 bandwidth)
{
	return div64_u64(len * NSEC_PER_SEC, bandwidth);
}

static void tfifo_reset(struct Qdisc *sch)
{
	struct netsim_sched_data *q = qdisc_priv(sch);
	struct rb_node *p = rb_first(&q->t_root);

	while (p) {
		struct sk_buff *skb = rb_to_skb(p);

		p = rb_next(p);
		rb_erase(&skb->rbnode, &q->t_root);
		rtnl_kfree_skbs(skb, skb);
	}

	rtnl_kfree_skbs(q->t_head, q->t_tail);
	q->t_head = NULL;
	q->t_tail = NULL;
}

static void tfifo_enqueue(struct sk_buff *nskb, struct Qdisc *sch)
{
	struct netsim_sched_data *q = qdisc_priv(sch);
	u64 tnext = netsim_skb_cb(nskb)->time_to_send;

	if (!q->t_tail || tnext >= netsim_skb_cb(q->t_tail)->time_to_send) {
		if (q->t_tail)
			q->t_tail->next = nskb;
		else
			q->t_head = nskb;
		q->t_tail = nskb;
	} else {
		struct rb_node **p = &q->t_root.rb_node, *parent = NULL;

		while (*p) {
			struct sk_buff *skb;

			parent = *p;
			skb = rb_to_skb(parent);
			if (tnext >= netsim_skb_cb(skb)->time_to_send)
				p = &parent->rb_right;
			else
				p = &parent->rb_left;
		}
		rb_link_node(&nskb->rbnode, parent, p);
		rb_insert_color(&nskb->rbnode, &q->t_root);
	}
	sch->q.qlen++;
}

static u64 calculate_linear(u64 lower, u64 upper, u32 distribution, u64 from, u64 duration)
{
	u64 now = jiffies_64;
	u64 delta_time = 0;
	u64 ret = 0;

	if (time_after64(now - from, duration)) {
		delta_time = duration;
	} else {
		delta_time = now - from;
	}

	/*
	 * This general function has no restriction on parameters.
	 * The overflow problem is verified by the caller.
	 */
	if (distribution == NETSIM_LINEAR_INC) {
		ret = lower + delta_time * (upper - lower) / duration;
	} else if (distribution == NETSIM_LINEAR_DEC) {
		ret = upper - delta_time * (upper - lower) / duration;
	}

	return ret;
}

static u64 calculate_latency_linear(struct netsim_sched_data *q)
{
	struct tc_netsim_latency *latency = &q->latency;
	/*
	 * lower/upper: [0~10min] => [0, 34b]
	 * duration: [1s-10min] => to jiffies is [7b, 16b]
	 */
	return calculate_linear(latency->lower, latency->upper, latency->distribution, q->time_base, q->duration);
}

static u64 calculate_latency_random_dist(struct netsim_sched_data *q, const struct disttable *dist)
{
	struct tc_netsim_latency *latency = &q->latency;
	u64 sigma = (latency->upper - latency->lower) / 2;
	u64 mu = latency->lower + sigma;

	return random_dist(mu, sigma, dist);
}

static u64 netsim_calculate_latency(struct netsim_sched_data *q)
{
	u64 latency = 0;

	switch (q->latency.distribution) {
		case NETSIM_LINEAR_INC:
		case NETSIM_LINEAR_DEC:
			latency = calculate_latency_linear(q);
			break;
		case NETSIM_RANDOM:
			latency = calculate_latency_random_dist(q, NULL);
			break;
		case NETSIM_RANDOM_DIST:
			latency = calculate_latency_random_dist(q, q->latency_dist);
			break;
	}

	return latency;
}

static u32 calculate_loss_linear(struct netsim_sched_data *q)
{
	struct tc_netsim_loss *loss = &q->loss;
	/*
	 * lower/upper: [0~u32_max] => [0, 32b]
	 * duration: [1s-10min] => to jiffies is [7b, 16b]
	 */
	return (u32)calculate_linear((u64)loss->lower, (u64)loss->upper, loss->distribution, q->time_base, q->duration);
}

static u32 calculate_loss_random_dist(struct netsim_sched_data *q, const struct disttable *dist)
{
	struct tc_netsim_loss *loss = &q->loss;
	u32 sigma = (loss->upper - loss->lower) / 2;;
	u32 mu = loss->lower + sigma;

	return (u32)random_dist((u64)mu, (u64)sigma, dist);
}

static bool netsim_calculate_loss(struct netsim_sched_data *q)
{
	u32 loss = 0;

	switch (q->loss.distribution) {
		case NETSIM_LINEAR_INC:
		case NETSIM_LINEAR_DEC:
			loss = calculate_loss_linear(q);
			break;
		case NETSIM_RANDOM:
			loss = calculate_loss_random_dist(q, NULL);
			break;
		case NETSIM_RANDOM_DIST:
			loss = calculate_loss_random_dist(q, q->loss_dist);
			break;
	}

	return loss && loss >= prandom_u32();
}

static u64 calculate_bandwidth_linear(struct netsim_sched_data *q)
{
	struct tc_netsim_bandwidth *bandwidth = &q->bandwidth;
	/*
	 * lower/upper: [0~1TB] => [0, 41b]
	 * duration: [1s-10min] => to jiffies is [7b, 16b]
	 */
	return calculate_linear(bandwidth->lower, bandwidth->upper, bandwidth->distribution, q->time_base, q->duration);
}

static u64 calculate_bandwidth_random_dist(struct netsim_sched_data *q, const struct disttable *dist)
{
	struct tc_netsim_bandwidth *bandwidth = &q->bandwidth;
	u64 sigma = (bandwidth->upper - bandwidth->lower) / 2;
	u64 mu = bandwidth->lower + sigma;

	return random_dist(mu, sigma, dist);
}

static u64 netsim_calculate_bandwidth(struct netsim_sched_data *q)
{
	u64 bandwidth = BANDWIDTH_NOLIMIT;

	// Assume that the minimum bandwidth is 1 bit instead of 0 (no limit).
	switch (q->bandwidth.distribution) {
		case NETSIM_LINEAR_INC:
		case NETSIM_LINEAR_DEC:
			bandwidth = calculate_bandwidth_linear(q) ?: BANDWIDTH_MIN;
			break;
		case NETSIM_RANDOM:
			bandwidth = calculate_bandwidth_random_dist(q, NULL) ?: BANDWIDTH_MIN;
			break;
		case NETSIM_RANDOM_DIST:
			bandwidth = calculate_bandwidth_random_dist(q, q->bandwidth_dist) ?: BANDWIDTH_MIN;
			break;
		default:
			break;
	}

	return bandwidth;
}

static int netsim_enqueue(struct sk_buff *skb, struct Qdisc *sch,
			 struct sk_buff **to_free)
{
	struct netsim_sched_data *q = qdisc_priv(sch);
	struct netsim_skb_cb *cb;
	u64 now;
	s64 latency;
	u64 bandwidth;

	if (netsim_calculate_loss(q)) {
		qdisc_qstats_drop(sch);
		__qdisc_drop(skb, to_free);
		return NET_XMIT_SUCCESS | __NET_XMIT_BYPASS;
	}

	/* If a latency is expected, orphan the skb. (orphaning usually takes
	 * place at TX completion time, so _before_ the link transit latency)
	 */
	if (q->latency.distribution || q->bandwidth.distribution)
		skb_orphan_partial(skb);

	if (unlikely(sch->q.qlen >= sch->limit)) {
		return qdisc_drop(skb, sch, to_free);
	}

	qdisc_qstats_backlog_inc(sch, skb);

	latency = (s64)netsim_calculate_latency(q);
	bandwidth = netsim_calculate_bandwidth(q);
	now = ktime_get_ns();

	if (bandwidth) {
		struct netsim_skb_cb *last = NULL;

		if (q->t_root.rb_node) {
			struct sk_buff *t_skb;
			t_skb = skb_rb_last(&q->t_root);
			last = netsim_skb_cb(t_skb);
		}
		if (q->t_tail) {
			struct netsim_skb_cb *t_last = netsim_skb_cb(q->t_tail);
			if (!last || t_last->time_to_send > last->time_to_send)
				last = t_last;
		}

		if (last) {
			/*
			 * Last packet in queue is reference point (now),
			 * calculate this time bonus and subtract
			 * from latency.
			 */
			latency -= last->time_to_send - now;
			latency = max_t(s64, 0, latency);
			now = last->time_to_send;
		}

		latency += packet_time_ns(qdisc_pkt_len(skb), bandwidth);
	}

	cb = netsim_skb_cb(skb);
	cb->time_to_send = now + latency;
	tfifo_enqueue(skb, sch);

	return NET_XMIT_SUCCESS;
}

static struct sk_buff *netsim_peek(struct netsim_sched_data *q)
{
	struct sk_buff *skb = skb_rb_first(&q->t_root);
	u64 t1, t2;

	if (!skb)
		return q->t_head;
	if (!q->t_head)
		return skb;

	t1 = netsim_skb_cb(skb)->time_to_send;
	t2 = netsim_skb_cb(q->t_head)->time_to_send;
	if (t1 < t2)
		return skb;
	return q->t_head;
}

static void netsim_erase_head(struct netsim_sched_data *q, struct sk_buff *skb)
{
	if (skb == q->t_head) {
		q->t_head = skb->next;
		if (!q->t_head)
			q->t_tail = NULL;
	} else {
		rb_erase(&skb->rbnode, &q->t_root);
	}
}

static struct sk_buff *netsim_dequeue(struct Qdisc *sch)
{
	struct netsim_sched_data *q = qdisc_priv(sch);
	struct sk_buff *skb;

	skb = netsim_peek(q);
	if (skb) {
		u64 time_to_send;
		u64 now = ktime_get_ns();

		/* if more time remaining? */
		time_to_send = netsim_skb_cb(skb)->time_to_send;
		if (time_to_send <= now) {
			netsim_erase_head(q, skb);
			sch->q.qlen--;
			qdisc_qstats_backlog_dec(sch, skb);
			skb->next = NULL;
			skb->prev = NULL;
			/* skb->dev shares skb->rbnode area,
			 * we need to restore its value.
			 */
			skb->dev = qdisc_dev(sch);
			qdisc_bstats_update(sch, skb);
			return skb;
		}

		qdisc_watchdog_schedule_ns(&q->watchdog, time_to_send);
	}

	return NULL;
}

static void netsim_reset(struct Qdisc *sch)
{
	struct netsim_sched_data *q = qdisc_priv(sch);

	qdisc_reset_queue(sch);
	tfifo_reset(sch);
	qdisc_watchdog_cancel(&q->watchdog);
}

static void dist_free(struct disttable *d)
{
	kvfree(d);
}

static int get_dist_table(struct Qdisc *sch, struct disttable **tbl,
			  const struct nlattr *attr)
{
	size_t n = nla_len(attr)/sizeof(__s16);
	const __s16 *data = nla_data(attr);
	struct disttable *d;
	int i;

	if (!n || n > NETSIM_DIST_MAX)
		return -EINVAL;

	d = kvmalloc(struct_size(d, table, n), GFP_KERNEL);
	if (!d)
		return -ENOMEM;

	d->size = n;
	for (i = 0; i < n; i++)
		d->table[i] = data[i];

	*tbl = d;

	return 0;
}

static int parse_attr(struct nlattr *tb[], int maxtype, struct nlattr *nla,
		      const struct nla_policy *policy, int len)
{
	int nested_len = nla_len(nla) - NLA_ALIGN(len);

	if (nested_len < 0) {
		pr_info("netsim: invalid attributes len %d\n", nested_len);
		return -EINVAL;
	}

	if (nested_len >= nla_attr_size(0))
		return nla_parse_deprecated(tb, maxtype,
					    nla_data(nla) + NLA_ALIGN(len),
					    nested_len, policy, NULL);

	memset_s(tb, sizeof(struct nlattr *) * (maxtype + 1), 0, sizeof(struct nlattr *) * (maxtype + 1));
	return 0;
}

static int check_valid(u64 lower, u64 upper, u64 upper_threshold, u32 distribution, u64 duration)
{
	if (lower > upper)
		return -EINVAL;

	if (upper > upper_threshold)
		return -EINVAL;

	if (distribution <= NETSIM_MIN || distribution >= NETSIM_MAX)
		return -EINVAL;

	if (is_linear(distribution) && (duration < DURATION_MIN || duration > DURATION_MAX))
		return -EINVAL;

	return 0;
}

static int check_netsim_args(struct netsim_sched_data *q, struct nlattr **tb, struct tc_netsim_qopt *qopt)
{
	const struct tc_netsim_latency *tc_lat = NULL;
	const struct tc_netsim_loss *tc_loss = NULL;
	const struct tc_netsim_bandwidth *tc_bw = NULL;

	if (tb[TCA_NETSIM_LATENCY]) {
		tc_lat = nla_data(tb[TCA_NETSIM_LATENCY]);
		if (check_valid(tc_lat->lower, tc_lat->upper, LATENCY_MAX, tc_lat->distribution, qopt->duration))
			return -EINVAL;
	}

	if (tb[TCA_NETSIM_LOSS]) {
		tc_loss = nla_data(tb[TCA_NETSIM_LOSS]);
		if (check_valid(tc_loss->lower, tc_loss->upper, LOSS_MAX, tc_loss->distribution, qopt->duration))
			return -EINVAL;
	}

	if (tb[TCA_NETSIM_BANDWIDTH]) {
		tc_bw = nla_data(tb[TCA_NETSIM_BANDWIDTH]);
		if (check_valid(tc_bw->lower, tc_bw->upper, BANDWIDTH_MAX, tc_bw->distribution, qopt->duration))
			return -EINVAL;
	}

	return 0;
}

static void clear_property(struct netsim_sched_data *q)
{
	memset_s(&q->latency, sizeof(struct tc_netsim_latency), 0, sizeof(struct tc_netsim_latency));
	memset_s(&q->bandwidth, sizeof(struct tc_netsim_bandwidth), 0, sizeof(struct tc_netsim_bandwidth));
	memset_s(&q->loss, sizeof(struct tc_netsim_loss), 0, sizeof(struct tc_netsim_loss));
}

static void get_latency_arg(struct netsim_sched_data *q, const struct nlattr *attr)
{
	const struct tc_netsim_latency *r = nla_data(attr);

	q->latency.lower = r->lower;
	q->latency.upper = r->upper;
	q->latency.distribution = r->distribution;
}

static void get_loss_arg(struct netsim_sched_data *q, const struct nlattr *attr)
{
	const struct tc_netsim_loss *r = nla_data(attr);

	q->loss.lower = r->lower;
	q->loss.upper = r->upper;
	q->loss.distribution = r->distribution;
}

static void get_bandwidth_arg(struct netsim_sched_data *q, const struct nlattr *attr)
{
	const struct tc_netsim_bandwidth *r = nla_data(attr);

	q->bandwidth.lower = r->lower;
	q->bandwidth.upper = r->upper;
	q->bandwidth.distribution = r->distribution;
}

static void get_netsim_base_args(struct Qdisc *sch, struct netsim_sched_data *q, struct nlattr **tb,
				 struct tc_netsim_qopt *qopt)
{
	clear_property(q);

	if (tb[TCA_NETSIM_LATENCY])
		get_latency_arg(q, tb[TCA_NETSIM_LATENCY]);

	if (tb[TCA_NETSIM_LOSS])
		get_loss_arg(q, tb[TCA_NETSIM_LOSS]);

	if (tb[TCA_NETSIM_BANDWIDTH])
		get_bandwidth_arg(q, tb[TCA_NETSIM_BANDWIDTH]);

	sch->limit = !qopt->limit ? LIMIT_DEFAULT : qopt->limit;
	q->limit = sch->limit;
	q->time_base = jiffies_64;
	q->duration = nsecs_to_jiffies64(qopt->duration);
}

static int get_netsim_args(struct Qdisc *sch, struct netsim_sched_data *q, struct nlattr **tb,
			   struct tc_netsim_qopt *qopt)
{
	int ret = 0;
	struct disttable *latency_dist = NULL;
	struct disttable *loss_dist = NULL;
	struct disttable *bandwidth_dist = NULL;

	if (tb[TCA_NETSIM_LATENCY_DIST]) {
		ret = get_dist_table(sch, &latency_dist, tb[TCA_NETSIM_LATENCY_DIST]);
		if (ret)
			goto table_free;
	}

	if (tb[TCA_NETSIM_LOSS_DIST]) {
		ret = get_dist_table(sch, &loss_dist, tb[TCA_NETSIM_LOSS_DIST]);
		if (ret)
			goto table_free;
	}

	if (tb[TCA_NETSIM_BANDWIDTH_DIST]) {
		ret = get_dist_table(sch, &bandwidth_dist, tb[TCA_NETSIM_BANDWIDTH_DIST]);
		if (ret)
			goto table_free;
	}

	sch_tree_lock(sch);

	get_netsim_base_args(sch, q, tb, qopt);

	if (latency_dist)
		swap(q->latency_dist, latency_dist);
	if (loss_dist)
		swap(q->loss_dist, loss_dist);
	if (bandwidth_dist)
		swap(q->bandwidth_dist, bandwidth_dist);

	sch_tree_unlock(sch);

table_free:
	dist_free(latency_dist);
	dist_free(loss_dist);
	dist_free(bandwidth_dist);

	return ret;
}

static void netsim_adjust(struct Qdisc *sch)
{
	struct netsim_sched_data *q = qdisc_priv(sch);
	spinlock_t *root_lock = qdisc_root_sleeping_lock(sch);
	struct sk_buff *skb = NULL;
	struct sk_buff *to_free = NULL;
	struct qdisc_skb_head tmp_q;

	qdisc_skb_head_init(&tmp_q);

	spin_lock(root_lock);
	while (skb = netsim_peek(q)) {
		netsim_erase_head(q, skb);
		sch->q.qlen--;
		qdisc_qstats_backlog_dec(sch, skb);
		skb->next = NULL;
		skb->prev = NULL;
		skb->dev = qdisc_dev(sch);
		__qdisc_enqueue_tail(skb, &tmp_q);
	}

	while (skb = __qdisc_dequeue_head(&tmp_q)) {
		netsim_enqueue(skb, sch, &to_free);
	}
	spin_unlock(root_lock);

	if (unlikely(to_free))
		kfree_skb_list(to_free);
}

static int netsim_change(struct Qdisc *sch, struct nlattr *opt,
			struct netlink_ext_ack *extack)
{
	struct netsim_sched_data *q = (struct netsim_sched_data *)qdisc_priv(sch);
	struct nlattr *tb[TCA_NETSIM_MAX + 1];
	struct tc_netsim_qopt *qopt;
	int ret;

	qopt = nla_data(opt);
	ret = parse_attr(tb, TCA_NETSIM_MAX, opt, NULL, sizeof(struct tc_netsim_qopt));
	if (ret < 0)
		return ret;

	ret = check_netsim_args(q, tb, qopt);
	if (ret < 0)
		return ret;

	ret = get_netsim_args(sch, q, tb, qopt);
	if (ret < 0)
		return ret;

	/*
	 * To prevent packets with a large value of time_to_send from blocking the queue,
	 * recalculate time_to_send after the configuration is modified.
	 */
	netsim_adjust(sch);

	return ret;
}

static int netsim_init(struct Qdisc *sch, struct nlattr *opt,
		      struct netlink_ext_ack *extack)
{
	struct netsim_sched_data *q = qdisc_priv(sch);
	int ret;

	if (!opt)
		return -EINVAL;

	qdisc_watchdog_init(&q->watchdog, sch);
	ret = netsim_change(sch, opt, extack);
	if (ret)
		pr_info("netsim: change failed\n");

	return ret;
}

static void netsim_destroy(struct Qdisc *sch)
{
	struct netsim_sched_data *q = qdisc_priv(sch);

	qdisc_watchdog_cancel(&q->watchdog);
	dist_free(q->latency_dist);
	dist_free(q->loss_dist);
	dist_free(q->bandwidth_dist);
}

static int netsim_dump(struct Qdisc *sch, struct sk_buff *skb)
{
	const struct netsim_sched_data *q = qdisc_priv(sch);
	struct nlattr *nla = (struct nlattr *)skb_tail_pointer(skb);
	struct tc_netsim_qopt qopt;
	struct tc_netsim_latency latency;
	struct tc_netsim_loss loss;
	struct tc_netsim_bandwidth bandwidth;

	qopt.duration = jiffies64_to_nsecs(q->duration);
	qopt.limit = q->limit;
	if (nla_put(skb, TCA_OPTIONS, sizeof(qopt), &qopt))
		goto nla_put_failure;

	latency.lower = q->latency.lower;
	latency.upper = q->latency.upper;
	latency.distribution = q->latency.distribution;
	if (nla_put(skb, TCA_NETSIM_LATENCY, sizeof(latency), &latency))
		goto nla_put_failure;

	loss.lower = q->loss.lower;
	loss.upper = q->loss.upper;
	loss.distribution = q->loss.distribution;
	if (nla_put(skb, TCA_NETSIM_LOSS, sizeof(loss), &loss))
		goto nla_put_failure;

	bandwidth.lower = q->bandwidth.lower;
	bandwidth.upper = q->bandwidth.upper;
	bandwidth.distribution = q->bandwidth.distribution;
	if (nla_put(skb, TCA_NETSIM_BANDWIDTH, sizeof(bandwidth), &bandwidth))
		goto nla_put_failure;

	return nla_nest_end(skb, nla);

nla_put_failure:
	nlmsg_trim(skb, nla);
	return -1;
}

static struct Qdisc_ops netsim_qdisc_ops __read_mostly = {
	.id		=	"netsim",
	.priv_size	=	sizeof(struct netsim_sched_data),
	.enqueue	=	netsim_enqueue,
	.dequeue	=	netsim_dequeue,
	.peek		=	qdisc_peek_dequeued,
	.init		=	netsim_init,
	.reset		=	netsim_reset,
	.destroy	=	netsim_destroy,
	.change		=	netsim_change,
	.dump		=	netsim_dump,
	.owner		=	THIS_MODULE,
};

static int __init netsim_module_init(void)
{
	return register_qdisc(&netsim_qdisc_ops);
}
static void __exit netsim_module_exit(void)
{
	unregister_qdisc(&netsim_qdisc_ops);
}
module_init(netsim_module_init)
module_exit(netsim_module_exit)
MODULE_LICENSE("GPL");
