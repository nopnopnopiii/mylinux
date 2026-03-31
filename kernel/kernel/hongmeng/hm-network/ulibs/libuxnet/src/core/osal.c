/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:  OSAL(OS Abstraction Layer) implementation file
 * Author: Huawei OS Kernel Lab
 * Create: Fri May 5 15:48:34 2023
 */

#include "osal.h"
#include "ux_netlog.h"

#include <libhmactv/actv.h>
#include <libsysif/sysmgr/api.h>
#include <libhmsrv_sys/hm_procmgr.h>
#ifdef CONFIG_NETFS_FUSION
#include <intapi/process/pid.h>
#include <intapi/nsmgr/ns_container.h>
#endif

void osal_hm_send_signal(int signo)
{
	int rc;
	int vtid;
	struct siginfo_set sig_set;

	mem_zero_s(sig_set);
	vtid = hm_actv_local_thread_vtid_of();
	rc = actvxactcall_hmcall_signal_tkill(true, true, vtid, signo, sig_set);
	if (rc < 0) {
		net_warn(HMNET_CORE,
			"send signal failed, vtid=%d, signo=%d, rc=%d\n",
			vtid, signo, rc);
	}
}

static inline bool is_valid_credential(unsigned long credential)
{
	if ((credential >= (unsigned long)__ARCH_ACTV_CRED_INVAL_MIN) ||
	    (credential == (unsigned long)__ARCH_ACTV_CRED_UNDEFINED)) {
		return false;
	}

	return true;
}

/*
 * once cred be set to owner,
 * we can get cred in actv context by callinfo,
 * not traverse owner-tree.
 */
unsigned long osal_hm_actv_cred(void)
{
	unsigned long cred;

	cred = sysif_actv_current_callinfo()->credential;
	if (is_valid_credential(cred)) {
		return cred;
	}

	/* ptr will be null */
	return 0;
}

uint32_t osal_hm_actv_src_cnode(void)
{
	return sysif_actv_src_cnode_idx();
}

uint32_t osal_hm_actv_fwd_cnode(void)
{
	return sysif_actv_fwd_cnode_idx();
}

pid_t osal_hm_root_ns_pid(void)
{
	return hm_actv_local_thread_pid_of();
}

#define COMMERCIAL_USER 1
bool osal_hm_is_nolog_version(void)
{
	return actvcall_hmcall_procfs_get_log_usertype() == COMMERCIAL_USER;
}

bool osal_hm_check_thread_in_dh(void)
{
#ifdef CONFIG_NETFS_FUSION
	return current_thread_in_DH();
#else
	struct __actvret_hmcall_ns_is_current_in_root_uts_ns pret;
	int ret = E_HM_OK;

	mem_zero_s(pret);
	ret = actvxactcall_hmcall_ns_is_current_in_root_uts_ns(true, false, &pret);
	if (ret != E_HM_OK) {
		return false;
	}

	return !pret.is_root_uts_ns;
#endif
}

#ifdef CONFIG_PID_NS
pid_t osal_hm_convert_rootpid_to_current_pidns(pid_t root_pid)
{
	pid_t pid = 0;
	int ret;

	if (root_pid > 0) {
		ret = actvxactcall_hmcall_proc_rootpid_to_current_pidns(true, false, root_pid);
		if (ret < 0) {
			net_error(HMNET_CORE, "convert root_pid = %d to current_pidns failed rc = %s\n",
				  root_pid, hmstrerror(ret));
		} else {
			pid = ret;
		}
	}

	return pid;
}

int osal_hm_lock_pid(pid_t pid, bool is_root)
{
	int root_pid;

#ifndef CONFIG_NETFS_FUSION
	root_pid = actvxactcall_hmcall_proc_lock_pid(true, false, pid, is_root, false /* get */);
#else
	root_pid = pid_val_get_local(pid, is_root);
#endif
	if (root_pid < 0) {
		net_error(HMNET_CORE, "lock pid failed rc = %s\n", hmstrerror(root_pid));
	}

	return root_pid;
}

void osal_hm_unlock_pid(pid_t pid, bool is_root)
{
	int rc;

#ifndef CONFIG_NETFS_FUSION
	rc = actvxactcall_hmcall_proc_lock_pid(true, false, pid, is_root, true /* put */);
#else
	rc = pid_val_put_local(pid, is_root);
#endif
	if (rc < 0) {
		net_error(HMNET_CORE, "unlock pid failed pid = %d rc = %s\n", pid, hmstrerror(rc));
	}
}

#endif
