#include <bta_sys_int.h>

/* Original source:
 * bluedroid <android.googlesource.com/platform/external/bluetooth/bluedroid>
 * bta/sys/bta_sys_cfg.c
 */

#include <bt_trace.h>
#include <gki.h>

#ifndef BTA_MBOX_EVT
# define BTA_MBOX_EVT	TASK_MBOX_2_EVT_MASK
#endif

#ifndef BTA_MBOX
# define BTA_MBOX		TASK_MBOX_2
#endif

#ifndef BTA_TIMER
# define BTA_TIMER		TIMER_1
#endif

tBTA_SYS_CFG const bta_sys_cfg =
{
	BTA_MBOX_EVT,
	BTA_MBOX,
	BTA_TIMER,
	APPL_INITIAL_TRACE_LEVEL
};

tBTA_SYS_CFG *p_bta_sys_cfg = (tBTA_SYS_CFG *)&bta_sys_cfg;
