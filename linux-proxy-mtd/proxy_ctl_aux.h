/*
 * SPDX-License-Identifier: GPL-2.0-only
 * Copyright (c) 2026 Liav A
 */

#ifndef __PROXY_CTL_AUX_H
#define __PROXY_CTL_AUX_H

#include "linux-proxy-mtd/defs.h"

enum proxy_ctl_event_type {
	PROXY_CTL_EVENT_TYPE_UNKNOWN = 0,
	PROXY_CTL_EVENT_TYPE_ERASE_BLOCK = 1,
	PROXY_CTL_EVENT_TYPE_MARK_BLOCK_BAD = 2,
};

struct proxy_ctl_event {
	u64 seq_num;
	u32 proxy_index;
	u32 type;

	u64 arg;
};

struct proxy_ctl_user_reply {
	u64 seq_num;
	u32 proxy_index;

	/* 0 means success, anything else - error with errno number */
	u8 positive_errno;
};

#endif
