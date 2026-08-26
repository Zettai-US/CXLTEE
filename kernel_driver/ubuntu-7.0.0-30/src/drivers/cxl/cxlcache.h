/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __CXL_CACHE_H__
#define __CXL_CACHE_H__

#include "cxlmem.h"

struct cxl_cache_config {
	u64 size;
	u32 line_size;
};

struct cxl_cachedev {
	struct device *host;
	struct cxl_dev_state *cxlds;
	struct cxl_cache_config config;
};

struct cxl_cachedev *
devm_cxl_add_cachedev(struct device *host, struct cxl_dev_state *cxlds,
			      const struct cxl_cache_config *config);

#endif /* __CXL_CACHE_H__ */
