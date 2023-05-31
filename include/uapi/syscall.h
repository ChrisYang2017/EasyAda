#ifndef __UAPI_SYSCALL_H__
#define __UAPI_SYSCALL_H__

enum syscall_number {
	SYS_cache_op,
	SYS_cpu_usage,
	SYS_get_core_id,
	SYS_get_cptr,
	SYS_boottime,
	SYS_thread_id,
	SYS_reg_get_ep,
	SYS_rbtree_left_most,
	SYS_rbnode_next,
	SYS_rbnode_getdata,
	SYS_reg_get_epname,
	SYS_current,
	SYS_current_id,
	SYS_irq_option,
	SYS_COUNT,
};

enum endpoint_number {
	EP_fatfs = 0,
	EP_net,
	EP_csys,
	EP_test,
	EP_proc,
	EP_COUNT,
};

#endif
