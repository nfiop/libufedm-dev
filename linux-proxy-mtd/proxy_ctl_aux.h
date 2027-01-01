/*
 * SPDX-License-Identifier: GPL-2.0-only
 * Copyright (c) 2026 Liav A
 */

#ifndef __PROXY_CTL_AUX_H
#define __PROXY_CTL_AUX_H

#include "linux-proxy-mtd/defs.h"

/* The auxiliary channel is used for requests that are not page I/O.
 * It works on an open file descriptor of the proxy ctl device:
 *
 * - read(2) returns exactly one `struct proxy_ctl_event`. It blocks until
 *   there's one, or fails with EAGAIN if the file is opened with O_NONBLOCK.
 *   poll(2) reports POLLIN when there's an event to read.
 *
 * - write(2) takes exactly one `struct proxy_ctl_user_reply`. It fails with
 *   ENOENT if no event is waiting for that reply, for example because it
 *   already timed out. Replies can be sent in any order.
 *
 * The user of the upper MTD is blocked until the reply arrives, so the thread
 * that answers events should not issue such requests on the upper MTD itself.
 */

enum proxy_ctl_event_type {
	PROXY_CTL_EVENT_TYPE_UNKNOWN = 0,

	/* For proxy MTDs with real backing, it's only for approving or not
	 * of an erase request, while the kernel is instructed to erase the
	 * block.
	 * For virtual proxy MTDs, userspace actually needs to erase the block
	 * on its own.
	 */
	PROXY_CTL_EVENT_TYPE_ERASE_BLOCK = 1,

	/* Userspace should remember that the block is bad */
	PROXY_CTL_EVENT_TYPE_MARK_BLOCK_BAD = 2,

	/* Userspace should set the result to 1 if the block is bad, or to 0
	 * if it is good.
	 */
	PROXY_CTL_EVENT_TYPE_IS_BLOCK_BAD = 3,
};

enum proxy_ctl_block_erasure_result {
	PROXY_CTL_BLOCK_ERASURE_RESULT_OK = 0,
	PROXY_CTL_BLOCK_ERASURE_RESULT_FAILED = 1,
};

struct proxy_ctl_event {
	u64 seq_num;
	u32 proxy_index;
	u32 type; /* enum proxy_ctl_event_type */

	/* For all current types - offset in bytes of the start of the
	 * eraseblock, from the start of the MTD.
	 */
	u64 arg;
};

struct proxy_ctl_user_reply {
	/* These should be copied from the event */
	u64 seq_num;
	u32 proxy_index;

	/* 0 means success, anything else - error with errno number */
	u8 positive_errno;
	u8 reserved[3]; /* Should be 0 */

	/* The meaning depends on the event type, should be 0 if unused.
	 * Ignored if positive_errno is not 0.
	 */
	u64 result;
};

#endif
