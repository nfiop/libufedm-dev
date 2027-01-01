/*
 * SPDX-License-Identifier: GPL-2.0-only
 * Copyright (c) 2026 Liav A
 */

#ifndef PROXY_CTL_IOCTL_H
#define PROXY_CTL_IOCTL_H

#include "linux-proxy-mtd/proxy_ioctl_types.h"

// Detect whether we are compiling in the kernel or userspace
#ifdef __KERNEL__
#include <linux/ioctl.h> /* _IO, _IOR, _IOW */
#else
#include <sys/ioctl.h>
#endif

/* Magic number for ioctl commands */
#define PROXY_CTL_IOC_MAGIC 'M'

/* ioctl commands */
#define PROXY_CTL_IOC_CREATE_MTD                                               \
	_IOWR(PROXY_CTL_IOC_MAGIC, 0, struct proxy_mtd_attach_desc)
#define PROXY_CTL_IOC_CREATE_VIRTUAL_MTD                                       \
	_IOWR(PROXY_CTL_IOC_MAGIC, 0, struct proxy_virtual_nand_device_desc)
#define PROXY_CTL_IOC_DESTROY_MTD                                              \
	_IOW(PROXY_CTL_IOC_MAGIC, 0, struct proxy_mtd_index_desc)
#define PROXY_CTL_IOC_GET_BACKING_MTD_INFO                                     \
	_IOR(PROXY_CTL_IOC_MAGIC, 2, struct indexed_proxy_mtd_info)

#endif
