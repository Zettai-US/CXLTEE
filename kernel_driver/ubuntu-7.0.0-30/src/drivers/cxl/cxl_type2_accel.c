// SPDX-License-Identifier: GPL-2.0-only
/* Intel IA-780I CXL Type-2 endpoint support for Ubuntu Linux 7.0. */
#include <linux/iopoll.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/overflow.h>
#include <linux/pci.h>
#include <linux/sizes.h>
#include <linux/slab.h>

#include "cxl.h"
#include "cxlcache.h"
#include "cxlmem.h"
#include "cxlpci.h"
#include "core/core.h"

#define CXL_TYPE2_VENDOR_ID		0x8086
#define CXL_TYPE2_DEVICE_ID_IA780I	0x0ddb

/* CXL Device DVSEC Cache Enable is bit 0 in Control. */
#define CXL_TYPE2_DVSEC_CACHE_ENABLE	BIT(0)

#define CXL_TYPE2_DEFAULT_HPA_BASE	0x180000000000ULL
#define CXL_TYPE2_DEFAULT_CACHE_SIZE	(128ULL * SZ_1M)
#define CXL_TYPE2_DEFAULT_CACHE_LINE	64U

static bool enable_cache;
module_param(enable_cache, bool, 0444);
MODULE_PARM_DESC(enable_cache,
		 "Request CXL.cache registration (default false; Linux-7.0 port rejects unmanaged activation)");

static bool enable_memdev;
module_param(enable_memdev, bool, 0444);
MODULE_PARM_DESC(enable_memdev,
		 "Register the CXL.mem endpoint; enable_memdev=1 is strict");

static bool allow_uncommitted_hdm;
module_param(allow_uncommitted_hdm, bool, 0444);
MODULE_PARM_DESC(allow_uncommitted_hdm,
		 "Unsafe debug fallback to an active DVSEC range (default false)");

static unsigned long long type2_hpa_base = CXL_TYPE2_DEFAULT_HPA_BASE;
module_param(type2_hpa_base, ullong, 0444);
MODULE_PARM_DESC(type2_hpa_base,
		 "HPA base requested for component HDM decoder 0");

static unsigned long long type2_hpa_size;
module_param(type2_hpa_size, ullong, 0444);
MODULE_PARM_DESC(type2_hpa_size,
		 "HPA size for component HDM decoder 0 (0 uses a valid DVSEC size)");

static u8 cxl_type2_activation_group;

enum cxl_type2_decoder0_policy {
	CXL_TYPE2_DECODER0_IGNORE,
	CXL_TYPE2_DECODER0_RESET,
	CXL_TYPE2_DECODER0_ACTIVE,
};

static int cxl_type2_setup_regs(struct pci_dev *pdev,
				enum cxl_regloc_type type,
				struct cxl_register_map *map)
{
	struct cxl_dport *dport = NULL;
	struct cxl_port *port;
	resource_size_t component_reg_phys;
	int rc;

	rc = cxl_find_regblock(pdev, type, map);
	if (!rc)
		return cxl_setup_regs(map);
	if (type != CXL_REGLOC_RBI_COMPONENT ||
	    pci_pcie_type(pdev) != PCI_EXP_TYPE_RC_END)
		return rc;

	/* Linux 7.0 keeps this RCRB fallback private to cxl_pci; reconcile it. */
	port = cxl_pci_find_port(pdev, &dport);
	if (!port)
		return -EPROBE_DEFER;
	component_reg_phys = cxl_rcd_component_reg_phys(&pdev->dev, dport);
	put_device(&port->dev);
	if (component_reg_phys == CXL_RESOURCE_NONE)
		return -ENXIO;

	*map = (struct cxl_register_map) {
		.host = &pdev->dev,
		.resource = component_reg_phys,
		.max_size = CXL_COMPONENT_REG_BLOCK_SIZE,
		.reg_type = CXL_REGLOC_RBI_COMPONENT,
	};
	return cxl_setup_regs(map);
}

static int cxl_type2_require_topology(struct pci_dev *pdev)
{
	struct cxl_dport *dport = NULL;
	struct cxl_port *port;

	port = cxl_pci_find_port(pdev, &dport);
	if (!port)
		return -EPROBE_DEFER;
	if (!dport) {
		put_device(&port->dev);
		return -ENODEV;
	}
	dev_info(&pdev->dev, "CXL root topology uses dport %d (%s)\n",
		 dport->port_id, dev_name(dport->dport_dev));
	put_device(&port->dev);
	return 0;
}

struct cxl_type2_root_match {
	struct range hpa_range;
	struct cxl_dport *root_dport;
};

struct cxl_type2_topology {
	struct pci_dev *pdev;
	struct cxl_port *port;
	struct cxl_root *root;
	struct cxl_root_decoder *root_decoder;
	struct cxl_dport *root_dport;
	struct device *root_host;
	struct device_link *root_link;
	struct range hpa_range;
	bool mem_inactive;
	bool hdm_restored;
};

static int cxl_type2_match_root_decoder(struct device *dev, const void *data)
{
	const struct cxl_type2_root_match *ctx = data;
	unsigned long required = CXL_DECODER_F_SYNTHETIC |
				 CXL_DECODER_F_TYPE2 |
				 CXL_DECODER_F_RAM |
				 CXL_DECODER_F_ENABLE;
	struct cxl_root_decoder *cxlrd;
	struct cxl_switch_decoder *cxlsd;
	struct cxl_decoder *cxld;

	if (!is_root_decoder(dev))
		return 0;
	cxlrd = to_cxl_root_decoder(dev);
	cxlsd = &cxlrd->cxlsd;
	cxld = &cxlsd->cxld;
	if ((cxld->flags & required) != required ||
	    cxld->target_type != CXL_DECODER_DEVMEM ||
	    cxld->interleave_ways != 1 || cxlsd->nr_targets != 1 ||
	    cxld->hpa_range.start != ctx->hpa_range.start ||
	    cxld->hpa_range.end != ctx->hpa_range.end || !cxlrd->res ||
	    cxlrd->res->start != ctx->hpa_range.start ||
	    cxlrd->res->end != ctx->hpa_range.end ||
	    cxlsd->target[0] != ctx->root_dport ||
	    cxld->target_map[0] != ctx->root_dport->port_id)
		return 0;
	return 1;
}

static int
cxl_type2_revalidate_hpa_topology(struct cxl_type2_topology *topology)
{
	struct cxl_type2_root_match match = {
		.hpa_range = topology->hpa_range,
		.root_dport = topology->root_dport,
	};
	struct device *decoder = &topology->root_decoder->cxlsd.cxld.dev;

	lockdep_assert_held(&cxl_rwsem.region);
	if (!device_is_registered(&topology->port->dev) ||
	    !device_is_registered(&topology->root->port.dev) ||
	    !device_is_registered(decoder) ||
	    topology->root->port.uport_dev != topology->root_host ||
	    decoder->parent != &topology->root->port.dev ||
	    topology->root_dport->port != &topology->root->port ||
	    !topology->root_dport->rch)
		return -ENXIO;
	if (topology->port->host_bridge &&
	    topology->root_dport->dport_dev != topology->port->host_bridge)
		return -ENXIO;
	if (!cxl_type2_match_root_decoder(decoder, &match))
		return -ENXIO;
	return 0;
}

static void cxl_type2_release_hpa_topology(void *data)
{
	struct cxl_type2_topology *topology = data;

	if (WARN_ON_ONCE(!topology->mem_inactive || !topology->hdm_restored)) {
		dev_crit(&topology->pdev->dev,
			 "retaining CXL topology after unproven protocol/HDM quiescence\n");
		return;
	}
	if (topology->root_decoder)
		put_device(&topology->root_decoder->cxlsd.cxld.dev);
	if (topology->root)
		put_device(&topology->root->port.dev);
	if (topology->port)
		put_device(&topology->port->dev);
	if (topology->root_host)
		put_device(topology->root_host);
}

static int cxl_type2_pin_hpa_topology(struct pci_dev *pdev,
				      u64 requested_base,
				      u64 requested_size,
				      struct cxl_type2_topology **result)
{
	struct cxl_type2_root_match match;
	struct cxl_type2_topology *topology;
	struct cxl_dport *dport = NULL;
	struct device *decoder;
	u64 end;
	int rc;

	if (!requested_size ||
	    check_add_overflow(requested_base, requested_size - 1, &end))
		return -EINVAL;
	if (pci_pcie_type(pdev) != PCI_EXP_TYPE_RC_END)
		return -ENODEV;

	topology = devm_kzalloc(&pdev->dev, sizeof(*topology), GFP_KERNEL);
	if (!topology)
		return -ENOMEM;
	topology->pdev = pdev;
	topology->hpa_range = (struct range) {
		.start = requested_base,
		.end = end,
	};
	topology->mem_inactive = true;
	topology->hdm_restored = true;

	topology->port = cxl_pci_find_port(pdev, &dport);
	if (!topology->port)
		return -EPROBE_DEFER;
	if (!dport) {
		rc = -ENODEV;
		goto err_release;
	}
	topology->root = find_cxl_root(topology->port);
	if (!topology->root) {
		rc = -ENODEV;
		goto err_release;
	}
	topology->root_host = get_device(topology->root->port.uport_dev);
	if (!topology->root_host) {
		rc = -ENODEV;
		goto err_release;
	}
	topology->root_link = device_link_add(&pdev->dev, topology->root_host,
					      DL_FLAG_AUTOREMOVE_CONSUMER);
	if (!topology->root_link) {
		rc = -EPROBE_DEFER;
		goto err_release;
	}
	if (READ_ONCE(topology->root_link->status) !=
	    DL_STATE_CONSUMER_PROBE) {
		rc = -EPROBE_DEFER;
		goto err_release;
	}

	device_lock(&topology->root->port.dev);
	down_read(&cxl_rwsem.region);
	if (dport->port == &topology->root->port)
		topology->root_dport = dport;
	else if (topology->port->host_bridge)
		topology->root_dport =
			cxl_find_dport_by_dev(&topology->root->port,
					      topology->port->host_bridge);
	if (!topology->root_dport || !topology->root_dport->rch) {
		rc = -ENXIO;
		goto out_unlock;
	}

	match = (struct cxl_type2_root_match) {
		.hpa_range = topology->hpa_range,
		.root_dport = topology->root_dport,
	};
	decoder = device_find_child(&topology->root->port.dev, &match,
				    cxl_type2_match_root_decoder);
	if (!decoder) {
		rc = -ENXIO;
		goto out_unlock;
	}
	topology->root_decoder = to_cxl_root_decoder(decoder);
	rc = cxl_type2_revalidate_hpa_topology(topology);

out_unlock:
	up_read(&cxl_rwsem.region);
	device_unlock(&topology->root->port.dev);
	if (rc)
		goto err_release;

	dev_info(&pdev->dev,
		 "pinned HPA aperture %#llx-%#llx to synthetic Type-2 root decoder and RCH dport %d\n",
		 requested_base, end, topology->root_dport->port_id);
	rc = devm_add_action_or_reset(&pdev->dev,
				      cxl_type2_release_hpa_topology,
				      topology);
	if (rc)
		return rc;
	*result = topology;
	return 0;

err_release:
	cxl_type2_release_hpa_topology(topology);
	return rc;
}

static int cxl_type2_validate_hpa_topology(struct pci_dev *pdev,
					   u64 requested_base,
					   u64 requested_size)
{
	struct cxl_type2_root_match match;
	struct cxl_dport *dport = NULL, *root_dport = NULL;
	struct cxl_port *port;
	struct cxl_root *root;
	struct device *decoder;
	u64 end;
	int rc = 0;

	if (!requested_size ||
	    check_add_overflow(requested_base, requested_size - 1, &end))
		return -EINVAL;
	if (pci_pcie_type(pdev) != PCI_EXP_TYPE_RC_END)
		return -ENODEV;

	port = cxl_pci_find_port(pdev, &dport);
	if (!port)
		return -EPROBE_DEFER;
	if (!dport) {
		rc = -ENODEV;
		goto out_port;
	}
	root = find_cxl_root(port);
	if (!root) {
		rc = -ENODEV;
		goto out_port;
	}
	device_lock(&root->port.dev);
	down_read(&cxl_rwsem.region);
	if (dport->port == &root->port)
		root_dport = dport;
	else if (port->host_bridge)
		root_dport = cxl_find_dport_by_dev(&root->port,
						   port->host_bridge);
	if (!root_dport || !root_dport->rch) {
		rc = -ENXIO;
		goto out_unlock;
	}

	match = (struct cxl_type2_root_match) {
		.hpa_range = { .start = requested_base, .end = end },
		.root_dport = root_dport,
	};
	decoder = device_find_child(&root->port.dev, &match,
				    cxl_type2_match_root_decoder);
	if (!decoder) {
		rc = -ENXIO;
		goto out_unlock;
	}
	put_device(decoder);
	dev_info(&pdev->dev,
		 "HPA aperture %#llx-%#llx matches synthetic Type-2 root decoder targeting RCH dport %d\n",
		 requested_base, end, root_dport->port_id);

out_unlock:
	up_read(&cxl_rwsem.region);
	device_unlock(&root->port.dev);
	put_device(&root->port.dev);
out_port:
	put_device(&port->dev);
	return rc;
}

static int cxl_type2_read_dvsec_range(struct pci_dev *pdev, int dvsec,
				      u64 *range_base, u64 *range_size)
{
	u64 first = 0, next = 0, total = 0;
	bool found = false;
	u16 cap;
	int hdm_count, i, rc;

	if (!dvsec)
		return -ENODEV;
	rc = pci_read_config_word(pdev, dvsec + PCI_DVSEC_CXL_CAP, &cap);
	if (rc)
		return -EIO;
	hdm_count = FIELD_GET(PCI_DVSEC_CXL_HDM_COUNT, cap);
	if (!hdm_count || hdm_count > CXL_DVSEC_RANGE_MAX)
		return -EINVAL;

	for (i = 0; i < hdm_count; i++) {
		u32 size_hi, size_lo, base_hi, base_lo;
		u64 base, size, end;

		rc = pci_read_config_dword(pdev,
					   dvsec + PCI_DVSEC_CXL_RANGE_SIZE_HIGH(i), &size_hi);
		rc |= pci_read_config_dword(pdev,
			dvsec + PCI_DVSEC_CXL_RANGE_SIZE_LOW(i), &size_lo);
		rc |= pci_read_config_dword(pdev,
			dvsec + PCI_DVSEC_CXL_RANGE_BASE_HIGH(i), &base_hi);
		rc |= pci_read_config_dword(pdev,
			dvsec + PCI_DVSEC_CXL_RANGE_BASE_LOW(i), &base_lo);
		if (rc)
			return -EIO;
		if (!(size_lo & PCI_DVSEC_CXL_MEM_INFO_VALID))
			return -EAGAIN;

		size = ((u64)size_hi << 32) |
		       (size_lo & PCI_DVSEC_CXL_MEM_SIZE_LOW);
		base = ((u64)base_hi << 32) |
		       (base_lo & PCI_DVSEC_CXL_MEM_BASE_LOW);
		if (!size || check_add_overflow(base, size, &end))
			return -EINVAL;
		if (found && base != next)
			return -EINVAL;
		if (check_add_overflow(total, size, &total))
			return -EOVERFLOW;
		if (!found)
			first = base;
		next = end;
		found = true;
	}

	if (!found)
		return -ENODEV;
	*range_base = first;
	*range_size = total;
	return 0;
}

static int cxl_type2_wait_dvsec_active(struct pci_dev *pdev, int dvsec)
{
	u16 cap;
	int hdm_count, i, rc;

	if (!dvsec)
		return -ENODEV;
	rc = pci_read_config_word(pdev, dvsec + PCI_DVSEC_CXL_CAP, &cap);
	if (rc)
		return -EIO;
	hdm_count = FIELD_GET(PCI_DVSEC_CXL_HDM_COUNT, cap);
	if (!hdm_count || hdm_count > CXL_DVSEC_RANGE_MAX)
		return -EINVAL;

	for (i = 0; i < hdm_count; i++) {
		u32 size_lo = 0;
		int status = 0;

		rc = read_poll_timeout(pci_read_config_dword, status,
				       status ||
			((size_lo & (PCI_DVSEC_CXL_MEM_INFO_VALID |
				     PCI_DVSEC_CXL_MEM_ACTIVE)) ==
			 (PCI_DVSEC_CXL_MEM_INFO_VALID |
			  PCI_DVSEC_CXL_MEM_ACTIVE)),
			1000, 60000000, false, pdev,
			dvsec + PCI_DVSEC_CXL_RANGE_SIZE_LOW(i), &size_lo);
		if (status)
			return -EIO;
		if (rc)
			return rc;
	}

	return 0;
}

static int cxl_type2_wait_dvsec_inactive(struct pci_dev *pdev, int dvsec)
{
	u16 cap;
	int hdm_count, i, rc;

	if (!dvsec)
		return -ENODEV;
	rc = pci_read_config_word(pdev, dvsec + PCI_DVSEC_CXL_CAP, &cap);
	if (rc)
		return -EIO;
	hdm_count = FIELD_GET(PCI_DVSEC_CXL_HDM_COUNT, cap);
	if (!hdm_count || hdm_count > CXL_DVSEC_RANGE_MAX)
		return -EINVAL;

	for (i = 0; i < hdm_count; i++) {
		u32 size_lo = 0;
		int status = 0;

		rc = read_poll_timeout(pci_read_config_dword, status,
				       status || !(size_lo & PCI_DVSEC_CXL_MEM_ACTIVE),
			1000, 60000000, false, pdev,
			dvsec + PCI_DVSEC_CXL_RANGE_SIZE_LOW(i), &size_lo);
		if (status)
			return -EIO;
		if (rc)
			return rc;
	}

	return 0;
}

static int cxl_type2_check_media_status(struct cxl_dev_state *cxlds)
{
	u64 status;

	if (!cxlds->regs.memdev)
		return -ENODEV;
	status = readq(cxlds->regs.memdev + CXLMDEV_STATUS_OFFSET);
	if (status & (CXLMDEV_DEV_FATAL | CXLMDEV_FW_HALT))
		return -EIO;
	if (!CXLMDEV_READY(status) || CXLMDEV_RESET_NEEDED(status))
		return -EAGAIN;
	return 0;
}

struct cxl_type2_dvsec_cleanup {
	struct pci_dev *pdev;
	struct cxl_type2_topology *topology;
	int dvsec;
};

static void cxl_type2_clear_mem_enable(void *data)
{
	struct cxl_type2_dvsec_cleanup *cleanup = data;
	struct cxl_type2_topology *topology = cleanup->topology;
	u16 ctrl, readback = 0;
	int rc;

	rc = pci_read_config_word(cleanup->pdev,
				  cleanup->dvsec + PCI_DVSEC_CXL_CTRL, &ctrl);
	if (rc) {
		dev_crit(&cleanup->pdev->dev,
			 "failed to read CXL.mem state during cleanup\n");
		return;
	}
	ctrl &= ~PCI_DVSEC_CXL_MEM_ENABLE;
	rc = pci_write_config_word(cleanup->pdev,
				   cleanup->dvsec + PCI_DVSEC_CXL_CTRL, ctrl);
	rc |= pci_read_config_word(cleanup->pdev,
				   cleanup->dvsec + PCI_DVSEC_CXL_CTRL,
				   &readback);
	if (rc || (readback & PCI_DVSEC_CXL_MEM_ENABLE)) {
		dev_crit(&cleanup->pdev->dev,
			 "failed to clear CXL.mem during cleanup; HDM rollback will remain blocked\n");
		return;
	}
	rc = cxl_type2_wait_dvsec_inactive(cleanup->pdev, cleanup->dvsec);
	if (rc) {
		dev_crit(&cleanup->pdev->dev,
			 "CXL.mem disable did not clear every DVSEC MEM_ACTIVE range: %d\n",
			 rc);
		return;
	}
	topology->mem_inactive = true;
}

static int
cxl_type2_validate_dvsec_protocols(struct pci_dev *pdev, int dvsec,
				   struct cxl_type2_topology *topology)
{
	u16 cap, ctrl;
	int rc;

	if (!dvsec) {
		if (topology)
			topology->mem_inactive = false;
		return -ENODEV;
	}
	rc = pci_read_config_word(pdev, dvsec + PCI_DVSEC_CXL_CAP, &cap);
	rc |= pci_read_config_word(pdev, dvsec + PCI_DVSEC_CXL_CTRL, &ctrl);
	if (rc) {
		if (topology)
			topology->mem_inactive = false;
		return -EIO;
	}
	if (ctrl & PCI_DVSEC_CXL_MEM_ENABLE) {
		if (topology)
			topology->mem_inactive = false;
		dev_err(&pdev->dev,
			"pre-enabled CXL.mem is outside the v1 ownership model\n");
		return -EBUSY;
	}
	if (!(cap & PCI_DVSEC_CXL_MEM_CAPABLE))
		return -EOPNOTSUPP;
	if (ctrl & CXL_TYPE2_DVSEC_CACHE_ENABLE) {
		dev_err(&pdev->dev,
			"pre-enabled CXL.cache is unmanaged by the Linux-7.0 port\n");
		return -EBUSY;
	}
	return 0;
}

static int cxl_type2_set_dvsec_protocols(struct pci_dev *pdev, int dvsec,
					 struct cxl_type2_topology *topology)
{
	struct cxl_type2_dvsec_cleanup *cleanup;
	u16 ctrl, readback = 0;
	int rc;

	/* The boot-safe default must not rewrite firmware protocol state. */
	if (!enable_memdev)
		return 0;
	if (!dvsec) {
		topology->mem_inactive = false;
		return -ENODEV;
	}

	rc = pci_read_config_word(pdev, dvsec + PCI_DVSEC_CXL_CTRL, &ctrl);
	if (rc) {
		topology->mem_inactive = false;
		return -EIO;
	}
	if (ctrl & PCI_DVSEC_CXL_MEM_ENABLE) {
		topology->mem_inactive = false;
		/* Refuse a concurrent firmware or driver state transition. */
		return -EBUSY;
	}
	if (ctrl & CXL_TYPE2_DVSEC_CACHE_ENABLE) {
		dev_err(&pdev->dev,
			"pre-enabled CXL.cache is unmanaged by the Linux-7.0 port\n");
		return -EBUSY;
	}
	if (!enable_memdev)
		return 0;
	cleanup = devm_kzalloc(&pdev->dev, sizeof(*cleanup), GFP_KERNEL);
	if (!cleanup)
		return -ENOMEM;
	cleanup->pdev = pdev;
	cleanup->topology = topology;
	cleanup->dvsec = dvsec;
	ctrl |= PCI_DVSEC_CXL_MEM_ENABLE;
	topology->mem_inactive = false;

	rc = pci_write_config_word(pdev, dvsec + PCI_DVSEC_CXL_CTRL, ctrl);
	rc |= pci_read_config_word(pdev, dvsec + PCI_DVSEC_CXL_CTRL,
				   &readback);
	if (rc) {
		cxl_type2_clear_mem_enable(cleanup);
		return -EIO;
	}
	if (!(readback & PCI_DVSEC_CXL_MEM_ENABLE) ||
	    (readback & CXL_TYPE2_DVSEC_CACHE_ENABLE)) {
		cxl_type2_clear_mem_enable(cleanup);
		return -EIO;
	}
	return devm_add_action_or_reset(&pdev->dev,
					cxl_type2_clear_mem_enable, cleanup);
}

static u64 cxl_type2_read64(void __iomem *lo_reg, void __iomem *hi_reg)
{
	u32 lo = readl(lo_reg);
	u32 hi = readl(hi_reg);

	return ((u64)hi << 32) | lo;
}

struct cxl_type2_hdm_cleanup {
	struct pci_dev *pdev;
	struct cxl_type2_topology *topology;
	void __iomem *hdm;
	int dvsec;
	int decoder_count;
	u32 original_global;
	u32 original_ctrl;
	u32 programmed_ctrl;
	u64 original_base;
	u64 original_size;
	u64 original_skip;
	u64 programmed_base;
	u64 programmed_size;
	bool decoder_changed;
	bool global_changed;
};

static int cxl_type2_validate_hdm_decoder_bank(struct cxl_type2_hdm_cleanup *state,
					       u64 requested_base,
					       u64 requested_size,
					       enum cxl_type2_decoder0_policy
					       decoder0_policy)
{
	void __iomem *hdm = state->hdm;
	u32 global;
	int i;

	lockdep_assert_held(&cxl_rwsem.region);
	global = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
	for (i = 0; i < state->decoder_count; i++) {
		u32 ctrl = readl(hdm + CXL_HDM_DECODER0_CTRL_OFFSET(i));
		u64 base = cxl_type2_read64(hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(i),
					     hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(i));
		u64 size = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(i),
					     hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(i));
		u64 skip = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SKIP_LOW(i),
					     hdm + CXL_HDM_DECODER0_SKIP_HIGH(i));

		if (i == 0) {
			switch (decoder0_policy) {
			case CXL_TYPE2_DECODER0_IGNORE:
				continue;
			case CXL_TYPE2_DECODER0_RESET:
				if ((global & CXL_HDM_DECODER_ENABLE) || ctrl || base ||
				    size || skip) {
					dev_err(&state->pdev->dev,
						"HDM decoder 0 is not fully reset for the uncommitted fallback\n");
					return -EBUSY;
				}
				continue;
			case CXL_TYPE2_DECODER0_ACTIVE:
				if (!(global & CXL_HDM_DECODER_ENABLE) ||
				    !(ctrl & CXL_HDM_DECODER0_CTRL_COMMITTED) ||
				    (ctrl & (CXL_HDM_DECODER0_CTRL_COMMIT_ERROR |
					     CXL_HDM_DECODER0_CTRL_HOSTONLY |
					     CXL_HDM_DECODER0_CTRL_IW_MASK |
					     CXL_HDM_DECODER0_CTRL_IG_MASK)) ||
				    base != requested_base ||
				    size != requested_size || skip) {
					dev_err(&state->pdev->dev,
						"HDM decoder 0 changed before CXL.mem enable\n");
					return -EIO;
				}
				continue;
			}
			return -EINVAL;
		}

		/* V1 owns decoder 0 only; every other decoder must be reset. */
		if (ctrl || base || size || skip) {
			dev_err(&state->pdev->dev,
				"HDM decoder %d is not reset: ctrl=%#x base=%#llx size=%#llx skip=%#llx\n",
				i, ctrl, base, size, skip);
			return -EBUSY;
		}
	}
	return 0;
}

static bool
cxl_type2_any_hdm_committed(struct cxl_type2_hdm_cleanup *state)
{
	int i;

	for (i = 0; i < state->decoder_count; i++) {
		u32 ctrl = readl(state->hdm +
				 CXL_HDM_DECODER0_CTRL_OFFSET(i));

		if (ctrl & (CXL_HDM_DECODER0_CTRL_COMMIT |
			    CXL_HDM_DECODER0_CTRL_COMMITTED))
			return true;
	}
	return false;
}

static int
cxl_type2_verify_hdm_restored(struct cxl_type2_hdm_cleanup *cleanup)
{
	void __iomem *hdm = cleanup->hdm;
	u32 ctrl_mask = CXL_HDM_DECODER0_CTRL_HOSTONLY |
			CXL_HDM_DECODER0_CTRL_IW_MASK |
			CXL_HDM_DECODER0_CTRL_IG_MASK |
			CXL_HDM_DECODER0_CTRL_COMMIT |
			CXL_HDM_DECODER0_CTRL_COMMITTED |
			CXL_HDM_DECODER0_CTRL_COMMIT_ERROR |
			CXL_HDM_DECODER0_CTRL_LOCK;
	u32 ctrl, global;
	u64 base, size, skip;

	if (cleanup->decoder_changed) {
		ctrl = readl(hdm + CXL_HDM_DECODER0_CTRL_OFFSET(0));
		base = cxl_type2_read64(hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(0),
					hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(0));
		size = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(0),
					hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(0));
		skip = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SKIP_LOW(0),
					hdm + CXL_HDM_DECODER0_SKIP_HIGH(0));
		if (base != cleanup->original_base ||
		    size != cleanup->original_size ||
		    skip != cleanup->original_skip ||
		    (ctrl & ctrl_mask) != (cleanup->original_ctrl & ctrl_mask))
			return -EIO;
	}
	if (cleanup->global_changed) {
		global = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
		if (global != cleanup->original_global)
			return -EIO;
	}
	return 0;
}

static void
cxl_type2_hdm_cleanup_locked(struct cxl_type2_hdm_cleanup *cleanup)
{
	struct cxl_type2_topology *topology = cleanup->topology;
	void __iomem *hdm = cleanup->hdm;
	void __iomem *ctrl_reg = hdm + CXL_HDM_DECODER0_CTRL_OFFSET(0);
	u32 config_mask = CXL_HDM_DECODER0_CTRL_HOSTONLY |
			  CXL_HDM_DECODER0_CTRL_IW_MASK |
			  CXL_HDM_DECODER0_CTRL_IG_MASK;
	u64 base, size, skip;
	u16 dvsec_ctrl;
	u32 ctrl, global;
	bool core_reset;
	int rc;

	lockdep_assert_held_write(&cxl_rwsem.region);
	rc = pci_read_config_word(cleanup->pdev,
				  cleanup->dvsec + PCI_DVSEC_CXL_CTRL,
				  &dvsec_ctrl);
	if (rc || (dvsec_ctrl & PCI_DVSEC_CXL_MEM_ENABLE)) {
		dev_crit(&cleanup->pdev->dev,
			 "CXL.mem is not visibly disabled; refusing HDM rollback\n");
		return;
	}
	rc = cxl_type2_wait_dvsec_inactive(cleanup->pdev, cleanup->dvsec);
	if (rc) {
		dev_crit(&cleanup->pdev->dev,
			 "DVSEC MEM_ACTIVE did not clear; refusing HDM decommit: %d\n",
			 rc);
		return;
	}
	topology->mem_inactive = true;
	rc = cxl_type2_revalidate_hpa_topology(topology);
	if (rc) {
		dev_crit(&cleanup->pdev->dev,
			 "pinned HPA topology changed; refusing HDM rollback: %d\n",
			 rc);
		return;
	}

	if (cleanup->decoder_changed) {
		ctrl = readl(ctrl_reg);
		base = cxl_type2_read64(hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(0),
					hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(0));
		size = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(0),
					hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(0));
		skip = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SKIP_LOW(0),
					hdm + CXL_HDM_DECODER0_SKIP_HIGH(0));
		core_reset = !base && !size && !skip &&
			     !(ctrl & (CXL_HDM_DECODER0_CTRL_COMMIT |
				       CXL_HDM_DECODER0_CTRL_COMMITTED |
				       CXL_HDM_DECODER0_CTRL_COMMIT_ERROR)) &&
			     (ctrl & config_mask) ==
				(cleanup->programmed_ctrl & config_mask);
		if (!core_reset &&
		    (base != cleanup->programmed_base ||
		     size != cleanup->programmed_size || skip ||
		     (ctrl & config_mask) !=
			(cleanup->programmed_ctrl & config_mask))) {
			dev_crit(&cleanup->pdev->dev,
				 "HDM decoder changed by another owner; skipping rollback\n");
			return;
		}

		if (!core_reset) {
			ctrl &= ~CXL_HDM_DECODER0_CTRL_COMMIT;
			writel(ctrl, ctrl_reg);
			rc = read_poll_timeout(readl, ctrl,
					       !(ctrl & (CXL_HDM_DECODER0_CTRL_COMMIT |
					   CXL_HDM_DECODER0_CTRL_COMMITTED |
					   CXL_HDM_DECODER0_CTRL_COMMIT_ERROR)),
				1000, 20000, false, ctrl_reg);
			if (rc) {
				dev_crit(&cleanup->pdev->dev,
					 "HDM decoder rollback did not quiesce\n");
				return;
			}
		}

		writel(upper_32_bits(cleanup->original_base),
		       hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(0));
		writel(lower_32_bits(cleanup->original_base),
		       hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(0));
		writel(upper_32_bits(cleanup->original_size),
		       hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(0));
		writel(lower_32_bits(cleanup->original_size),
		       hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(0));
		writel(upper_32_bits(cleanup->original_skip),
		       hdm + CXL_HDM_DECODER0_SKIP_HIGH(0));
		writel(lower_32_bits(cleanup->original_skip),
		       hdm + CXL_HDM_DECODER0_SKIP_LOW(0));
		/* Restore address registers before making the saved control visible. */
		wmb();
		writel(cleanup->original_ctrl, ctrl_reg);
	}

	if (cleanup->global_changed) {
		if (cxl_type2_any_hdm_committed(cleanup)) {
			dev_crit(&cleanup->pdev->dev,
				 "another HDM decoder is committed; global state cannot be restored\n");
			return;
		}
		global = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
		if (global == cleanup->original_global) {
			cleanup->global_changed = false;
		} else if (global == (cleanup->original_global |
				      CXL_HDM_DECODER_ENABLE)) {
			writel(cleanup->original_global,
			       hdm + CXL_HDM_DECODER_CTRL_OFFSET);
		} else {
			dev_crit(&cleanup->pdev->dev,
				 "HDM global control changed by another owner; refusing restore\n");
			return;
		}
	}
	if (cxl_type2_verify_hdm_restored(cleanup)) {
		dev_crit(&cleanup->pdev->dev,
			 "HDM decoder/global rollback readback mismatch; device requires recovery\n");
		return;
	}
	topology->hdm_restored = true;
}

static void cxl_type2_hdm_cleanup(void *data)
{
	struct cxl_type2_hdm_cleanup *cleanup = data;

	down_write(&cxl_rwsem.region);
	cxl_type2_hdm_cleanup_locked(cleanup);
	up_write(&cxl_rwsem.region);
}

static int cxl_type2_program_hdm(struct pci_dev *pdev,
				 struct cxl_register_map *map,
				 int dvsec,
				 u64 requested_base, u64 requested_size,
				 struct cxl_type2_topology *topology,
				 struct cxl_type2_hdm_cleanup **state_out)
{
	struct cxl_reg_map *rmap = &map->component_map.hdm_decoder;
	struct cxl_type2_hdm_cleanup *cleanup;
	resource_size_t hdm_phys;
	void __iomem *hdm, *ctrl_reg;
	u64 readback_base, readback_size, readback_skip, end;
	u32 global_ctrl, ctrl, cap;
	int decoder_count, rc;

	*state_out = NULL;

	if (!rmap->valid || map->resource == CXL_RESOURCE_NONE)
		return -ENODEV;
	if (!requested_size || !IS_ALIGNED(requested_base, SZ_256M) ||
	    !IS_ALIGNED(requested_size, SZ_256M) ||
	    check_add_overflow(requested_base, requested_size - 1, &end))
		return -EINVAL;
	if (check_add_overflow(map->resource, rmap->offset, &hdm_phys))
		return -EOVERFLOW;
	if (rmap->size < sizeof(u32))
		return -ENXIO;

	hdm = devm_ioremap(&pdev->dev, hdm_phys, rmap->size);
	if (!hdm)
		return -ENOMEM;
	cap = readl(hdm + CXL_HDM_DECODER_CAP_OFFSET);
	decoder_count = cxl_hdm_decoder_count(cap);
	if (CXL_HDM_DECODER0_SKIP_HIGH(decoder_count - 1) >
		rmap->size - sizeof(u32))
		return -ENXIO;

	cleanup = devm_kzalloc(&pdev->dev, sizeof(*cleanup), GFP_KERNEL);
	if (!cleanup)
		return -ENOMEM;
	cleanup->pdev = pdev;
	cleanup->topology = topology;
	cleanup->hdm = hdm;
	cleanup->dvsec = dvsec;
	cleanup->decoder_count = decoder_count;
	cleanup->programmed_base = requested_base;
	cleanup->programmed_size = requested_size;
	*state_out = cleanup;

	down_write(&cxl_rwsem.region);
	rc = cxl_type2_revalidate_hpa_topology(topology);
	if (rc)
		goto out_unlock;
	rc = cxl_type2_validate_hdm_decoder_bank(cleanup, requested_base,
						 requested_size,
						 CXL_TYPE2_DECODER0_IGNORE);
	if (rc)
		goto out_unlock;

	ctrl_reg = hdm + CXL_HDM_DECODER0_CTRL_OFFSET(0);
	ctrl = readl(ctrl_reg);
	if ((ctrl & CXL_HDM_DECODER0_CTRL_COMMIT) &&
	    !(ctrl & (CXL_HDM_DECODER0_CTRL_COMMITTED |
		      CXL_HDM_DECODER0_CTRL_COMMIT_ERROR))) {
		rc = read_poll_timeout(readl, ctrl,
				       ctrl & (CXL_HDM_DECODER0_CTRL_COMMITTED |
					CXL_HDM_DECODER0_CTRL_COMMIT_ERROR),
			1000, 20000, false, ctrl_reg);
		if (rc)
			goto out_unlock;
	}
	if (ctrl & CXL_HDM_DECODER0_CTRL_COMMIT_ERROR) {
		rc = -EIO;
		goto out_unlock;
	}

	global_ctrl = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
	cleanup->original_global = global_ctrl;
	cleanup->original_ctrl = ctrl;
	cleanup->original_base =
		cxl_type2_read64(hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(0),
				 hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(0));
	cleanup->original_size =
		cxl_type2_read64(hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(0),
				 hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(0));
	cleanup->original_skip =
		cxl_type2_read64(hdm + CXL_HDM_DECODER0_SKIP_LOW(0),
				 hdm + CXL_HDM_DECODER0_SKIP_HIGH(0));
	if (!(ctrl & CXL_HDM_DECODER0_CTRL_COMMITTED)) {
		if (ctrl & CXL_HDM_DECODER0_CTRL_LOCK) {
			rc = -EPERM;
			goto out_unlock;
		}
		/* Do not mutate a decoder while any CXL.mem range may be active. */
		rc = cxl_type2_validate_dvsec_protocols(pdev, dvsec, topology);
		if (rc)
			goto out_unlock;
		rc = cxl_type2_wait_dvsec_inactive(pdev, dvsec);
		if (rc) {
			topology->mem_inactive = false;
			goto out_unlock;
		}
		topology->hdm_restored = false;
		if (!(global_ctrl & CXL_HDM_DECODER_ENABLE)) {
			cleanup->global_changed = true;
			writel(global_ctrl | CXL_HDM_DECODER_ENABLE,
			       hdm + CXL_HDM_DECODER_CTRL_OFFSET);
			global_ctrl = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
			if (!(global_ctrl & CXL_HDM_DECODER_ENABLE)) {
				rc = -EIO;
				goto rollback;
			}
		}

		cleanup->decoder_changed = true;
		writel(upper_32_bits(requested_base),
		       hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(0));
		writel(lower_32_bits(requested_base),
		       hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(0));
		writel(upper_32_bits(requested_size),
		       hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(0));
		writel(lower_32_bits(requested_size),
		       hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(0));
		writel(0, hdm + CXL_HDM_DECODER0_SKIP_HIGH(0));
		writel(0, hdm + CXL_HDM_DECODER0_SKIP_LOW(0));
		/* Publish the complete address tuple before requesting commit. */
		wmb();
		ctrl &= ~(CXL_HDM_DECODER0_CTRL_HOSTONLY |
			  CXL_HDM_DECODER0_CTRL_IW_MASK |
			  CXL_HDM_DECODER0_CTRL_IG_MASK);
		cleanup->programmed_ctrl = ctrl;
		writel(ctrl | CXL_HDM_DECODER0_CTRL_COMMIT, ctrl_reg);

		rc = read_poll_timeout(readl, ctrl,
				       ctrl & (CXL_HDM_DECODER0_CTRL_COMMITTED |
					       CXL_HDM_DECODER0_CTRL_COMMIT_ERROR),
				       1000, 20000, false, ctrl_reg);
		if (rc)
			goto rollback;
		if (ctrl & CXL_HDM_DECODER0_CTRL_COMMIT_ERROR) {
			rc = -EIO;
			goto rollback;
		}
	}

	global_ctrl = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
	ctrl = readl(ctrl_reg);
	readback_base = cxl_type2_read64(hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(0),
					 hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(0));
	readback_size = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(0),
					 hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(0));
	readback_skip = cxl_type2_read64(hdm + CXL_HDM_DECODER0_SKIP_LOW(0),
					 hdm + CXL_HDM_DECODER0_SKIP_HIGH(0));
	dev_info(&pdev->dev,
		 "HDM decoder 0 readback: global=%#x ctrl=%#x base=%#llx size=%#llx skip=%#llx\n",
		 global_ctrl, ctrl, readback_base, readback_size, readback_skip);

	if (!(global_ctrl & CXL_HDM_DECODER_ENABLE) ||
	    !(ctrl & CXL_HDM_DECODER0_CTRL_COMMITTED) ||
	    (ctrl & CXL_HDM_DECODER0_CTRL_COMMIT_ERROR) ||
	    (ctrl & CXL_HDM_DECODER0_CTRL_HOSTONLY) ||
	    (ctrl & (CXL_HDM_DECODER0_CTRL_IW_MASK |
		     CXL_HDM_DECODER0_CTRL_IG_MASK)) ||
	    readback_base != requested_base || readback_size != requested_size ||
	    readback_skip) {
		dev_err(&pdev->dev,
			"HDM readback mismatch; refusing unsafe memdev registration\n");
		rc = -EIO;
		goto rollback;
	}
	up_write(&cxl_rwsem.region);
	return devm_add_action_or_reset(&pdev->dev, cxl_type2_hdm_cleanup,
					cleanup);

rollback:
	cxl_type2_hdm_cleanup_locked(cleanup);
out_unlock:
	up_write(&cxl_rwsem.region);
	return rc;
}

static int cxl_type2_register_cache(struct pci_dev *pdev,
				    struct cxl_dev_state *cxlds)
{
	const struct cxl_cache_config config = {
		.size = CXL_TYPE2_DEFAULT_CACHE_SIZE,
		.line_size = CXL_TYPE2_DEFAULT_CACHE_LINE,
	};
	struct cxl_cachedev *cxlcd;

	if (!enable_cache)
		return 0;
	cxlcd = devm_cxl_add_cachedev(&pdev->dev, cxlds, &config);
	return PTR_ERR_OR_ZERO(cxlcd);
}

static int cxl_type2_memdev_attached(struct cxl_memdev *cxlmd)
{
	struct cxl_dev_state *cxlds = cxlmd->cxlds;
	struct cxl_memdev_state *mds;

	if (!cxlds || !cxlmd->endpoint || !dev_is_pci(cxlds->dev))
		return -ENXIO;
	mds = to_cxl_memdev_state(cxlds);
	if (!mds)
		return -EINVAL;
	return cxl_type2_validate_hpa_topology(to_pci_dev(cxlds->dev),
					       type2_hpa_base,
					       mds->total_bytes);
}

static const struct cxl_memdev_attach cxl_type2_memdev_attach = {
	.probe = cxl_type2_memdev_attached,
};

static int cxl_type2_mbox_send_unsupported(struct cxl_mailbox *cxl_mbox,
					   struct cxl_mbox_cmd *cmd)
{
	cmd->return_code = CXL_MBOX_CMD_RC_UNSUPPORTED;
	return -EOPNOTSUPP;
}

static int cxl_type2_register_memdev(struct pci_dev *pdev,
				     struct cxl_memdev_state *mds,
				     int dvsec,
				     u64 dvsec_base, u64 dvsec_size,
				     bool have_dvsec_range)
{
	struct cxl_dev_state *cxlds = &mds->cxlds;
	struct cxl_type2_hdm_cleanup *hdm_state = NULL;
	struct cxl_type2_topology *topology;
	struct cxl_dpa_info dpa_info = {};
	struct cxl_memdev *cxlmd;
	u64 requested_base = type2_hpa_base;
	u64 requested_size = type2_hpa_size;
	bool hdm_verified = false;
	int rc;

	if (!enable_memdev)
		return 0;
	rc = cxl_mailbox_init(&cxlds->cxl_mbox, &pdev->dev);
	if (rc)
		return rc;
	cxlds->cxl_mbox.mbox_send = cxl_type2_mbox_send_unsupported;
	if (!requested_size) {
		if (!have_dvsec_range)
			return dev_err_probe(&pdev->dev, -EINVAL,
				"type2_hpa_size is required without a valid DVSEC range\n");
		requested_size = dvsec_size;
	}
	if (have_dvsec_range && requested_size > dvsec_size)
		return dev_err_probe(&pdev->dev, -EINVAL,
				     "requested HDM size exceeds DVSEC capacity\n");
	if (!devres_open_group(&pdev->dev, &cxl_type2_activation_group,
			       GFP_KERNEL))
		return -ENOMEM;
	rc = cxl_type2_pin_hpa_topology(pdev, requested_base, requested_size,
					&topology);
	if (rc) {
		rc = dev_err_probe(&pdev->dev, rc,
				   "requested HPA aperture is not the exact synthetic Type-2 RCH window\n");
		goto err_release_group;
	}

	down_read(&cxl_rwsem.region);
	rc = cxl_type2_revalidate_hpa_topology(topology);
	up_read(&cxl_rwsem.region);
	if (rc) {
		rc = dev_err_probe(&pdev->dev, rc,
				   "pinned Type-2 HPA topology changed before HDM programming\n");
		goto err_release_group;
	}

	rc = cxl_type2_program_hdm(pdev, &cxlds->reg_map, dvsec, requested_base,
				   requested_size, topology, &hdm_state);
	if (rc) {
		if (!allow_uncommitted_hdm) {
			rc = dev_err_probe(&pdev->dev, rc,
					   "component HDM verification failed; refusing unsafe memdev registration\n");
			goto err_release_group;
		}
		if (!have_dvsec_range) {
			rc = dev_err_probe(&pdev->dev, rc,
					   "allow_uncommitted_hdm needs an active DVSEC range\n");
			goto err_release_group;
		}
		if (requested_base != dvsec_base || requested_size != dvsec_size) {
			rc = dev_err_probe(&pdev->dev, -EINVAL,
					   "allow_uncommitted_hdm requires an exact DVSEC base and size match\n");
			goto err_release_group;
		}
		if (!hdm_state || hdm_state->decoder_changed ||
		    hdm_state->global_changed) {
			rc = dev_err_probe(&pdev->dev, rc,
					   "allow_uncommitted_hdm cannot bypass failed or rolled-back HDM ownership\n");
			goto err_release_group;
		}
		dev_warn(&pdev->dev,
			 "allow_uncommitted_hdm=1: using unverified DVSEC range %#llx-%#llx; do not online as System RAM\n",
			 dvsec_base, dvsec_base + dvsec_size - 1);
		requested_base = dvsec_base;
		requested_size = dvsec_size;
		cxlds->reg_map.resource = CXL_RESOURCE_NONE;
	} else {
		hdm_verified = true;
	}

	/* Keep CXL.mem quiesced until the component decoder is committed. */
	down_read(&cxl_rwsem.region);
	rc = cxl_type2_revalidate_hpa_topology(topology);
	if (!rc)
		rc = cxl_type2_validate_hdm_decoder_bank(hdm_state,
							 requested_base,
							 requested_size,
							 hdm_verified ?
							 CXL_TYPE2_DECODER0_ACTIVE :
							 CXL_TYPE2_DECODER0_RESET);
	if (!rc)
		rc = cxl_type2_set_dvsec_protocols(pdev, dvsec, topology);
	if (!rc)
		rc = cxl_type2_wait_dvsec_active(pdev, dvsec);
	up_read(&cxl_rwsem.region);
	if (rc) {
		rc = dev_err_probe(&pdev->dev, rc,
				   "pre-enable topology or all-decoder HDM validation failed\n");
		goto err_release_group;
	}
	rc = cxl_await_media_ready(cxlds);
	if (rc)
		goto err_release_group;
	rc = cxl_type2_check_media_status(cxlds);
	if (rc)
		goto err_release_group;
	mds->total_bytes = requested_size;
	mds->volatile_only_bytes = requested_size;
	mds->active_volatile_bytes = requested_size;
	cxlds->media_ready = true;
	rc = cxl_mem_dpa_fetch(mds, &dpa_info);
	if (rc)
		goto err_release_group;
	rc = cxl_dpa_setup(cxlds, &dpa_info);
	if (rc)
		goto err_release_group;

	cxlmd = devm_cxl_add_memdev(cxlds, &cxl_type2_memdev_attach);
	if (IS_ERR(cxlmd)) {
		rc = PTR_ERR(cxlmd);
		goto err_release_group;
	}
	devres_close_group(&pdev->dev, &cxl_type2_activation_group);
	dev_info(&pdev->dev,
		 "registered Type-2 mem%d: HPA %#llx size %#llx\n",
		 cxlmd->id, requested_base, requested_size);
	return 0;

err_release_group:
	devres_release_group(&pdev->dev, &cxl_type2_activation_group);
	return rc;
}

static void cxl_type2_remove(struct pci_dev *pdev)
{
	devres_release_group(&pdev->dev, &cxl_type2_activation_group);
}

static int cxl_type2_probe(struct pci_dev *pdev,
			   const struct pci_device_id *id)
{
	struct cxl_memdev_state *mds;
	struct cxl_dev_state *cxlds;
	struct cxl_register_map device_map = {};
	u64 dvsec_base = 0, dvsec_size = 0;
	bool have_dvsec_range = false;
	int rc;

	if (pdev->is_virtfn || PCI_FUNC(pdev->devfn) != 0)
		return -ENODEV;
	if (!enable_memdev && !enable_cache) {
		dev_info(&pdev->dev,
			 "Type-2 probe inactive; set enable_memdev=1 explicitly\n");
		return -ENODEV;
	}
	if (enable_cache) {
		dev_err(&pdev->dev,
			"CXL.cache activation requires snoop-filter/ID programming unavailable in the Linux-7.0 baseline\n");
		return -EOPNOTSUPP;
	}

	rc = pcim_enable_device(pdev);
	if (rc)
		return rc;

	rc = cxl_type2_require_topology(pdev);
	if (rc)
		return rc;
	mds = cxl_memdev_state_create(&pdev->dev);
	if (IS_ERR(mds))
		return PTR_ERR(mds);
	cxlds = &mds->cxlds;
	cxlds->serial = pci_get_dsn(pdev);
	cxlds->rcd = pci_pcie_type(pdev) == PCI_EXP_TYPE_RC_END;
	/* cxl_mem callbacks require the class-memory state allocated above. */
	cxlds->type = CXL_DEVTYPE_CLASSMEM;
	cxlds->cxl_dvsec = pci_find_dvsec_capability(pdev, PCI_VENDOR_ID_CXL,
						     PCI_DVSEC_CXL_DEVICE);
	pci_set_drvdata(pdev, cxlds);
	rc = cxl_type2_setup_regs(pdev, CXL_REGLOC_RBI_MEMDEV, &device_map);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "memory-device register discovery failed\n");
	rc = cxl_map_device_regs(&device_map, &cxlds->regs);
	if (rc || !cxlds->regs.memdev)
		return dev_err_probe(&pdev->dev, rc ?: -ENODEV,
				     "memory-device status register mapping failed\n");

	rc = cxl_type2_validate_dvsec_protocols(pdev, cxlds->cxl_dvsec, NULL);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "required CXL DVSEC state validation failed\n");
	rc = cxl_type2_read_dvsec_range(pdev, cxlds->cxl_dvsec,
					&dvsec_base, &dvsec_size);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "valid CXL DVSEC memory range unavailable\n");
	have_dvsec_range = true;

	rc = cxl_type2_register_cache(pdev, cxlds);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "CXL.cache registration failed\n");
	if (!enable_memdev) {
		dev_info(&pdev->dev,
			 "Type-2 probe complete with memdev registration disabled\n");
		return 0;
	}

	rc = cxl_type2_setup_regs(pdev, CXL_REGLOC_RBI_COMPONENT,
				  &cxlds->reg_map);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "component register discovery failed\n");
	return cxl_type2_register_memdev(pdev, mds, cxlds->cxl_dvsec,
					dvsec_base, dvsec_size,
					have_dvsec_range);
}

static const struct pci_device_id cxl_type2_pci_ids[] = {
	{ PCI_DEVICE(CXL_TYPE2_VENDOR_ID, CXL_TYPE2_DEVICE_ID_IA780I) },
	{ }
};
MODULE_DEVICE_TABLE(pci, cxl_type2_pci_ids);

static struct pci_driver cxl_type2_driver = {
	.name = KBUILD_MODNAME,
	.id_table = cxl_type2_pci_ids,
	.probe = cxl_type2_probe,
	.remove = cxl_type2_remove,
};
module_pci_driver(cxl_type2_driver);

MODULE_SOFTDEP("pre: cxl_core cxl_port cxl_acpi cxl_mem cxl_cache");
MODULE_DESCRIPTION("Intel IA-780I CXL Type-2 accelerator");
MODULE_AUTHOR("Victor Yang and Ubuntu 7.0 port maintainers");
MODULE_LICENSE("GPL");
MODULE_IMPORT_NS("CXL");
