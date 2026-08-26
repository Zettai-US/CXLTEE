// SPDX-License-Identifier: GPL-2.0-only
/* Minimal Linux-7.0 cache-registration dependency for vendor accelerators. */
#include <linux/module.h>
#include <linux/slab.h>

#include "cxlcache.h"

/**
 * devm_cxl_add_cachedev - validate and retain a vendor cache registration
 * @host: PCI device that owns the registration
 * @cxlds: shared CXL endpoint state
 * @config: cache capacity and line size read by the vendor driver
 *
 * Linux 7.0 has Type-2 decoder support but no generic cachedev bus object.
 * Keep the backport narrow: validate the vendor-provided cache geometry and
 * retain it for the lifetime of @host. Protocol enablement remains the vendor
 * driver's responsibility and is opt-in there.
 */
struct cxl_cachedev *
devm_cxl_add_cachedev(struct device *host, struct cxl_dev_state *cxlds,
			      const struct cxl_cache_config *config)
{
	struct cxl_cachedev *cxlcd;

	if (!host || !cxlds || !config || !config->size ||
	    !is_power_of_2(config->line_size) || config->line_size < 64 ||
	    !IS_ALIGNED(config->size, config->line_size))
		return ERR_PTR(-EINVAL);

	cxlcd = devm_kzalloc(host, sizeof(*cxlcd), GFP_KERNEL);
	if (!cxlcd)
		return ERR_PTR(-ENOMEM);
	cxlcd->host = host;
	cxlcd->cxlds = cxlds;
	cxlcd->config = *config;

	dev_info(host, "registered CXL.cache geometry: %llu bytes, %u-byte lines\n",
		 cxlcd->config.size, cxlcd->config.line_size);
	return cxlcd;
}
EXPORT_SYMBOL_NS_GPL(devm_cxl_add_cachedev, "CXL");

MODULE_DESCRIPTION("CXL: Type-2 accelerator cache registration");
MODULE_LICENSE("GPL");
