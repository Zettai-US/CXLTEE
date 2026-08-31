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
#define CXL_TYPE2_BAR0_COMPONENT_OFFSET	0x150000
#define CXL_TYPE2_BAR0_MEMDEV_OFFSET	0x180000
#define CXL_TYPE2_BAR0_CONFIG_MIRROR_OFFSET	0x0e0000
#define CXL_TYPE2_DVSEC_MIRROR_OFFSET	0x0f00
#define CXL_TYPE2_DVSEC_MIRROR_SIZE	0x38

/* CXL Device DVSEC Cache Enable is bit 0 in Control. */
#define CXL_TYPE2_DVSEC_CACHE_ENABLE	BIT(0)

#define CXL_TYPE2_DEFAULT_HPA_BASE	0x2080000000ULL
#define CXL_TYPE2_DEFAULT_CACHE_SIZE	(128ULL * SZ_1M)
#define CXL_TYPE2_DEFAULT_CACHE_LINE	64U

static bool enable_cache;
module_param(enable_cache, bool, 0444);
MODULE_PARM_DESC(enable_cache,
		 "Request CXL.cache registration (default false; Linux-7.0 port rejects unmanaged activation)");

static bool enable_memdev = true;
module_param(enable_memdev, bool, 0444);
MODULE_PARM_DESC(enable_memdev,
		 "Register the CXL.mem endpoint (default true); enable_memdev=1 is strict");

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

struct cxl_type2_dvsec {
	struct pci_dev *pdev;
	int pos;
	void __iomem *mirror;
	resource_size_t size;
};

struct cxl_type2_root_port_match {
	struct device *host_bridge;
	struct cxl_dport *dport;
};

static int cxl_type2_match_root_port(struct device *dev, const void *data)
{
	struct cxl_type2_root_port_match *ctx = (void *)data;
	struct cxl_dport *dport;
	struct cxl_port *port;

	if (!is_cxl_port(dev))
		return 0;
	port = to_cxl_port(dev);
	if (!is_cxl_root(port))
		return 0;
	dport = cxl_find_dport_by_dev(port, ctx->host_bridge);
	if (!dport)
		return 0;
	ctx->dport = dport;
	return 1;
}

static struct cxl_port *cxl_type2_find_port(struct pci_dev *pdev,
					     struct cxl_dport **dport)
{
	struct cxl_type2_root_port_match ctx = {};
	struct pci_host_bridge *host_bridge;
	struct cxl_port *port;
	struct device *dev;

	port = cxl_pci_find_port(pdev, dport);
	if (port || pci_pcie_type(pdev) != PCI_EXP_TYPE_RC_END)
		return port;

	host_bridge = pci_find_host_bridge(pdev->bus);
	if (!host_bridge)
		return NULL;
	ctx.host_bridge = &host_bridge->dev;
	dev = bus_find_device(&cxl_bus_type, NULL, &ctx,
			      cxl_type2_match_root_port);
	if (!dev)
		return NULL;
	if (dport)
		*dport = ctx.dport;
	return to_cxl_port(dev);
}

static int cxl_type2_setup_bar0_regs(struct pci_dev *pdev,
				      enum cxl_regloc_type type,
				      struct cxl_register_map *map)
{
	resource_size_t resource, start, length, offset;

	switch (type) {
	case CXL_REGLOC_RBI_COMPONENT:
		offset = CXL_TYPE2_BAR0_COMPONENT_OFFSET;
		break;
	case CXL_REGLOC_RBI_MEMDEV:
		offset = CXL_TYPE2_BAR0_MEMDEV_OFFSET;
		break;
	default:
		return -EOPNOTSUPP;
	}
	if (!(pci_resource_flags(pdev, 0) & IORESOURCE_MEM))
		return -ENXIO;
	start = pci_resource_start(pdev, 0);
	length = pci_resource_len(pdev, 0);
	if (!start || length <= offset ||
	    check_add_overflow(start, offset, &resource))
		return -ENXIO;

	*map = (struct cxl_register_map) {
		.host = &pdev->dev,
		.resource = resource,
		.max_size = length - offset,
		.reg_type = type,
	};
	return cxl_setup_regs(map);
}

static int cxl_type2_dvsec_read_word(struct cxl_type2_dvsec *dvsec,
				      int offset, u16 *value)
{
	if (dvsec->pos)
		return pci_read_config_word(dvsec->pdev, dvsec->pos + offset,
					    value);
	if (!dvsec->mirror || offset < 0 || offset > dvsec->size - sizeof(*value))
		return -ENODEV;
	*value = readw(dvsec->mirror + offset);
	return 0;
}

static int cxl_type2_dvsec_read_dword(struct cxl_type2_dvsec *dvsec,
				       int offset, u32 *value)
{
	if (dvsec->pos)
		return pci_read_config_dword(dvsec->pdev, dvsec->pos + offset,
					     value);
	if (!dvsec->mirror || offset < 0 || offset > dvsec->size - sizeof(*value))
		return -ENODEV;
	*value = readl(dvsec->mirror + offset);
	return 0;
}

static int cxl_type2_dvsec_write_word(struct cxl_type2_dvsec *dvsec,
				       int offset, u16 value)
{
	if (dvsec->pos)
		return pci_write_config_word(dvsec->pdev, dvsec->pos + offset,
					     value);
	if (!dvsec->mirror || offset < 0 || offset > dvsec->size - sizeof(value))
		return -ENODEV;
	writew(value, dvsec->mirror + offset);
	return 0;
}

static int cxl_type2_dvsec_init(struct pci_dev *pdev,
				 struct cxl_type2_dvsec *dvsec)
{
	resource_size_t length, mirror_offset, resource;
	u32 header, header1, header2;

	*dvsec = (struct cxl_type2_dvsec) {
		.pdev = pdev,
		.pos = pci_find_dvsec_capability(pdev, PCI_VENDOR_ID_CXL,
						 PCI_DVSEC_CXL_DEVICE),
	};
	if (dvsec->pos)
		return 0;
	if (!(pci_resource_flags(pdev, 0) & IORESOURCE_MEM))
		return -ENODEV;
	length = pci_resource_len(pdev, 0);
	if (check_add_overflow((resource_size_t)
			       CXL_TYPE2_BAR0_CONFIG_MIRROR_OFFSET,
			       (resource_size_t)CXL_TYPE2_DVSEC_MIRROR_OFFSET,
			       &mirror_offset) ||
	    length < mirror_offset + CXL_TYPE2_DVSEC_MIRROR_SIZE ||
	    check_add_overflow(pci_resource_start(pdev, 0), mirror_offset,
			       &resource))
		return -ENXIO;
	dvsec->mirror = devm_ioremap(&pdev->dev, resource,
				     CXL_TYPE2_DVSEC_MIRROR_SIZE);
	if (!dvsec->mirror)
		return -ENOMEM;
	dvsec->size = CXL_TYPE2_DVSEC_MIRROR_SIZE;
	header = readl(dvsec->mirror);
	header1 = readl(dvsec->mirror + PCI_DVSEC_HEADER1);
	header2 = readl(dvsec->mirror + PCI_DVSEC_HEADER2);
	if (PCI_EXT_CAP_ID(header) != PCI_EXT_CAP_ID_DVSEC ||
	    PCI_DVSEC_HEADER1_VID(header1) != PCI_VENDOR_ID_CXL ||
	    PCI_DVSEC_HEADER1_LEN(header1) < CXL_TYPE2_DVSEC_MIRROR_SIZE ||
	    PCI_DVSEC_HEADER2_ID(header2) != PCI_DVSEC_CXL_DEVICE)
		return -ENODEV;
	dev_warn(&pdev->dev,
		 "using validated BAR0 Device DVSEC mirror because PCIe extended configuration is unavailable\n");
	return 0;
}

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
	if (type == CXL_REGLOC_RBI_MEMDEV)
		return cxl_type2_setup_bar0_regs(pdev, type, map);
	if (type != CXL_REGLOC_RBI_COMPONENT ||
	    pci_pcie_type(pdev) != PCI_EXP_TYPE_RC_END)
		return rc;
	rc = cxl_type2_setup_bar0_regs(pdev, type, map);
	if (!rc)
		return 0;

	/* Linux 7.0 keeps this RCRB fallback private to cxl_pci; reconcile it. */
	port = cxl_type2_find_port(pdev, &dport);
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

	port = cxl_type2_find_port(pdev, &dport);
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
	struct resource hpa_res;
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
	bool upstream_hdm_restored;
};

struct cxl_type2_upstream_port_match {
	struct cxl_dport *root_dport;
};

static int cxl_type2_match_upstream_port(struct device *dev,
					 const void *data)
{
	const struct cxl_type2_upstream_port_match *match = data;
	struct cxl_port *port;

	if (!is_cxl_port(dev))
		return 0;
	port = to_cxl_port(dev);
	if (is_cxl_root(port))
		return 0;
	return port->parent_dport == match->root_dport;
}

/* The returned port holds the reference acquired by device_find_child(). */
static struct cxl_port *
cxl_type2_find_upstream_port(struct cxl_type2_topology *topology)
{
	struct cxl_type2_upstream_port_match match = {
		.root_dport = topology->root_dport,
	};
	struct device *dev;

	dev = device_find_child(&topology->root->port.dev, &match,
				cxl_type2_match_upstream_port);
	if (!dev)
		return NULL;
	return to_cxl_port(dev);
}

static int cxl_type2_match_root_decoder(struct device *dev, const void *data)
{
	const struct cxl_type2_root_match *ctx = data;
	unsigned long required = CXL_DECODER_F_RAM |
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
	    !range_contains(&cxld->hpa_range, &ctx->hpa_range) ||
	    !cxlrd->res || !resource_contains(cxlrd->res, &ctx->hpa_res) ||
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
		.hpa_res = {
			.start = topology->hpa_range.start,
			.end = topology->hpa_range.end,
			.flags = IORESOURCE_MEM,
		},
		.root_dport = topology->root_dport,
	};
	struct device *decoder = &topology->root_decoder->cxlsd.cxld.dev;

	lockdep_assert_held(&cxl_rwsem.region);
	if (!device_is_registered(&topology->port->dev) ||
	    !device_is_registered(&topology->root->port.dev) ||
	    !device_is_registered(decoder) ||
	    topology->root->port.uport_dev != topology->root_host ||
	    decoder->parent != &topology->root->port.dev ||
	    topology->root_dport->port != &topology->root->port)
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

	if (WARN_ON_ONCE(!topology->mem_inactive || !topology->hdm_restored ||
			 !topology->upstream_hdm_restored)) {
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
	topology->upstream_hdm_restored = true;

	topology->port = cxl_type2_find_port(pdev, &dport);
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
	if (!topology->root_dport) {
		rc = -ENXIO;
		goto out_unlock;
	}

	match = (struct cxl_type2_root_match) {
		.hpa_range = topology->hpa_range,
		.hpa_res = {
			.start = topology->hpa_range.start,
			.end = topology->hpa_range.end,
			.flags = IORESOURCE_MEM,
		},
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
		 "pinned HPA aperture %#llx-%#llx inside firmware RAM root decoder targeting dport %d\n",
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

	port = cxl_type2_find_port(pdev, &dport);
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
	if (!root_dport) {
		rc = -ENXIO;
		goto out_unlock;
	}

	match = (struct cxl_type2_root_match) {
		.hpa_range = { .start = requested_base, .end = end },
		.hpa_res = {
			.start = requested_base,
			.end = end,
			.flags = IORESOURCE_MEM,
		},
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
		 "HPA aperture %#llx-%#llx is contained by firmware RAM root decoder targeting dport %d\n",
		 requested_base, end, root_dport->port_id);

out_unlock:
	up_read(&cxl_rwsem.region);
	device_unlock(&root->port.dev);
	put_device(&root->port.dev);
out_port:
	put_device(&port->dev);
	return rc;
}

static int cxl_type2_read_dvsec_range(struct cxl_type2_dvsec *dvsec,
				      u64 *range_base, u64 *range_size)
{
	u64 first = 0, next = 0, total = 0;
	bool found = false;
	u16 cap;
	int hdm_count, i, rc;

	rc = cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CAP, &cap);
	if (rc)
		return -EIO;
	hdm_count = FIELD_GET(PCI_DVSEC_CXL_HDM_COUNT, cap);
	if (!hdm_count || hdm_count > CXL_DVSEC_RANGE_MAX)
		return -EINVAL;

	for (i = 0; i < hdm_count; i++) {
		u32 size_hi, size_lo, base_hi, base_lo;
		u64 base, size, end;

		rc = cxl_type2_dvsec_read_dword(
			dvsec, PCI_DVSEC_CXL_RANGE_SIZE_HIGH(i), &size_hi);
		rc |= cxl_type2_dvsec_read_dword(
			dvsec, PCI_DVSEC_CXL_RANGE_SIZE_LOW(i), &size_lo);
		rc |= cxl_type2_dvsec_read_dword(
			dvsec, PCI_DVSEC_CXL_RANGE_BASE_HIGH(i), &base_hi);
		rc |= cxl_type2_dvsec_read_dword(
			dvsec, PCI_DVSEC_CXL_RANGE_BASE_LOW(i), &base_lo);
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

static int cxl_type2_wait_dvsec_active(struct cxl_type2_dvsec *dvsec)
{
	u16 cap;
	int hdm_count, i, rc;

	rc = cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CAP, &cap);
	if (rc)
		return -EIO;
	hdm_count = FIELD_GET(PCI_DVSEC_CXL_HDM_COUNT, cap);
	if (!hdm_count || hdm_count > CXL_DVSEC_RANGE_MAX)
		return -EINVAL;

	for (i = 0; i < hdm_count; i++) {
		u32 size_lo = 0;
		int status = 0;

		rc = read_poll_timeout(cxl_type2_dvsec_read_dword, status,
				       status ||
			((size_lo & (PCI_DVSEC_CXL_MEM_INFO_VALID |
				     PCI_DVSEC_CXL_MEM_ACTIVE)) ==
			 (PCI_DVSEC_CXL_MEM_INFO_VALID |
			  PCI_DVSEC_CXL_MEM_ACTIVE)),
			1000, 60000000, false, dvsec,
			PCI_DVSEC_CXL_RANGE_SIZE_LOW(i), &size_lo);
		if (status)
			return -EIO;
		if (rc)
			return rc;
	}

	return 0;
}

static int cxl_type2_wait_dvsec_inactive(struct cxl_type2_dvsec *dvsec)
{
	u16 cap;
	int hdm_count, i, rc;

	rc = cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CAP, &cap);
	if (rc)
		return -EIO;
	hdm_count = FIELD_GET(PCI_DVSEC_CXL_HDM_COUNT, cap);
	if (!hdm_count || hdm_count > CXL_DVSEC_RANGE_MAX)
		return -EINVAL;

	for (i = 0; i < hdm_count; i++) {
		u32 size_lo = 0;
		int status = 0;

		rc = read_poll_timeout(cxl_type2_dvsec_read_dword, status,
				       status || !(size_lo & PCI_DVSEC_CXL_MEM_ACTIVE),
			1000, 60000000, false, dvsec,
			PCI_DVSEC_CXL_RANGE_SIZE_LOW(i), &size_lo);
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
	struct cxl_type2_dvsec *dvsec;
	struct cxl_type2_topology *topology;
};

static void cxl_type2_clear_mem_enable(void *data)
{
	struct cxl_type2_dvsec_cleanup *cleanup = data;
	struct cxl_type2_topology *topology = cleanup->topology;
	u16 ctrl, readback = 0;
	int rc;

	rc = cxl_type2_dvsec_read_word(cleanup->dvsec,
				       PCI_DVSEC_CXL_CTRL, &ctrl);
	if (rc) {
		dev_crit(&cleanup->dvsec->pdev->dev,
			 "failed to read CXL.mem state during cleanup\n");
		return;
	}
	ctrl &= ~PCI_DVSEC_CXL_MEM_ENABLE;
	rc = cxl_type2_dvsec_write_word(cleanup->dvsec,
					PCI_DVSEC_CXL_CTRL, ctrl);
	rc |= cxl_type2_dvsec_read_word(cleanup->dvsec,
					PCI_DVSEC_CXL_CTRL, &readback);
	if (rc || (readback & PCI_DVSEC_CXL_MEM_ENABLE)) {
		dev_crit(&cleanup->dvsec->pdev->dev,
			 "failed to clear CXL.mem during cleanup; HDM rollback will remain blocked\n");
		return;
	}
	rc = cxl_type2_wait_dvsec_inactive(cleanup->dvsec);
	if (rc) {
		dev_crit(&cleanup->dvsec->pdev->dev,
			 "CXL.mem disable did not clear every DVSEC MEM_ACTIVE range: %d\n",
			 rc);
		return;
	}
	topology->mem_inactive = true;
}

static int
cxl_type2_validate_dvsec_protocols(struct cxl_type2_dvsec *dvsec,
				   struct cxl_type2_topology *topology)
{
	u16 cap, ctrl;
	int rc;

	rc = cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CAP, &cap);
	rc |= cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CTRL, &ctrl);
	if (rc) {
		if (topology)
			topology->mem_inactive = false;
		return -EIO;
	}
	if (topology && (ctrl & PCI_DVSEC_CXL_MEM_ENABLE))
		topology->mem_inactive = false;
	if (!(cap & PCI_DVSEC_CXL_MEM_CAPABLE))
		return -EOPNOTSUPP;
	if (ctrl & CXL_TYPE2_DVSEC_CACHE_ENABLE) {
		dev_err(&dvsec->pdev->dev,
			"pre-enabled CXL.cache is unmanaged by the Linux-7.0 port\n");
		return -EBUSY;
	}
	if (ctrl & PCI_DVSEC_CXL_MEM_ENABLE) {
		if (!dvsec->mirror) {
			dev_err(&dvsec->pdev->dev,
				"pre-enabled CXL.mem is outside the v1 ownership model\n");
			return -EBUSY;
		}
		ctrl &= ~PCI_DVSEC_CXL_MEM_ENABLE;
		rc = cxl_type2_dvsec_write_word(dvsec, PCI_DVSEC_CXL_CTRL,
						 ctrl);
		rc |= cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CTRL,
						  &ctrl);
		if (rc || (ctrl & PCI_DVSEC_CXL_MEM_ENABLE))
			return -EIO;
		rc = cxl_type2_wait_dvsec_inactive(dvsec);
		if (rc)
			return rc;
		dev_warn(&dvsec->pdev->dev,
			 "claimed reset-enabled CXL.mem through the validated DVSEC mirror and proved MEM_ACTIVE clear\n");
	}
	if (topology)
		topology->mem_inactive = true;
	return 0;
}

static int cxl_type2_set_dvsec_protocols(struct cxl_type2_dvsec *dvsec,
					 struct cxl_type2_topology *topology)
{
	struct cxl_type2_dvsec_cleanup *cleanup;
	u16 ctrl, readback = 0;
	int rc;

	/* An explicit enable_memdev=0 must not rewrite firmware protocol state. */
	if (!enable_memdev)
		return 0;
	rc = cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CTRL, &ctrl);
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
		dev_err(&dvsec->pdev->dev,
			"pre-enabled CXL.cache is unmanaged by the Linux-7.0 port\n");
		return -EBUSY;
	}
	if (!enable_memdev)
		return 0;
	cleanup = devm_kzalloc(&dvsec->pdev->dev, sizeof(*cleanup), GFP_KERNEL);
	if (!cleanup)
		return -ENOMEM;
	cleanup->dvsec = dvsec;
	cleanup->topology = topology;
	ctrl |= PCI_DVSEC_CXL_MEM_ENABLE;
	topology->mem_inactive = false;

	rc = cxl_type2_dvsec_write_word(dvsec, PCI_DVSEC_CXL_CTRL, ctrl);
	rc |= cxl_type2_dvsec_read_word(dvsec, PCI_DVSEC_CXL_CTRL,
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
	return devm_add_action_or_reset(&dvsec->pdev->dev,
					cxl_type2_clear_mem_enable, cleanup);
}

static u64 cxl_type2_read64(void __iomem *lo_reg, void __iomem *hi_reg)
{
	u32 lo = readl(lo_reg);
	u32 hi = readl(hi_reg);

	return ((u64)hi << 32) | lo;
}

struct cxl_type2_upstream_hdm {
	struct pci_dev *pdev;
	struct cxl_type2_topology *topology;
	struct cxl_type2_dvsec *dvsec;
	struct cxl_port *port;
	struct cxl_switch_decoder *cxlsd;
	struct cxl_dport *target;
	struct device *target_dev;
	int target_port_id;
	struct range hpa_range;
	struct range original_range;
	enum cxl_decoder_type original_target_type;
	struct cxl_dport *original_target;
	unsigned long original_flags;
	u32 original_ctrl;
	u32 original_global;
	u32 original_target_map;
	int original_interleave_ways;
	int original_interleave_granularity;
	bool changed;
	bool global_changed;
	bool adopted;
};

static int
cxl_type2_revalidate_upstream_path(struct cxl_type2_upstream_hdm *state)
{
	struct cxl_decoder *cxld = &state->cxlsd->cxld;
	struct cxl_dport *target;

	lockdep_assert_held(&cxl_rwsem.region);
	if (!device_is_registered(&state->port->dev) ||
	    !device_is_registered(&cxld->dev) ||
	    cxld->dev.parent != &state->port->dev ||
	    state->port->parent_dport != state->topology->root_dport ||
	    state->port->nr_dports != 1)
		return -ENXIO;
	target = cxl_find_dport_by_dev(state->port, state->target_dev);
	if (!target || target->port != state->port ||
	    target->port_id != state->target_port_id)
		return -ENXIO;
	state->target = target;
	return 0;
}

static int
cxl_type2_validate_upstream_hdm_bank(struct cxl_type2_upstream_hdm *state)
{
	struct cxl_hdm *cxlhdm = dev_get_drvdata(&state->port->dev);
	void __iomem *hdm;
	u32 global;
	int i;

	lockdep_assert_held_write(&cxl_rwsem.region);
	if (!cxlhdm || !cxlhdm->regs.hdm_decoder ||
	    cxlhdm->decoder_count < 1) {
		dev_err(&state->pdev->dev,
			"upstream HDM capability unavailable: state=%d registers=%d decoders=%d\n",
			!!cxlhdm, cxlhdm && !!cxlhdm->regs.hdm_decoder,
			cxlhdm ? cxlhdm->decoder_count : 0);
		return -ENXIO;
	}
	hdm = cxlhdm->regs.hdm_decoder;
	global = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
	if (!state->changed && !state->global_changed)
		state->original_global = global;

	for (i = 0; i < cxlhdm->decoder_count; i++) {
		u32 ctrl = readl(hdm + CXL_HDM_DECODER0_CTRL_OFFSET(i));
		u64 base = cxl_type2_read64(
			hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(i),
			hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(i));
		u64 size = cxl_type2_read64(
			hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(i),
			hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(i));
		u64 targets = cxl_type2_read64(
			hdm + CXL_HDM_DECODER0_TL_LOW(i),
			hdm + CXL_HDM_DECODER0_TL_HIGH(i));

		/* Core enumeration may seed HOSTONLY on an idle switch decoder. */
		if ((ctrl & ~CXL_HDM_DECODER0_CTRL_HOSTONLY) || base || size ||
		    targets) {
			dev_err(&state->pdev->dev,
				"upstream decoder %d is not idle: ctrl=%#x base=%#llx size=%#llx targets=%#llx\n",
				i, ctrl, base, size, targets);
			return -EBUSY;
		}
	}
	return 0;
}

static bool
cxl_type2_any_upstream_hdm_committed(struct cxl_type2_upstream_hdm *state)
{
	struct cxl_hdm *cxlhdm = dev_get_drvdata(&state->port->dev);
	void __iomem *hdm = cxlhdm->regs.hdm_decoder;
	int i;

	for (i = 0; i < cxlhdm->decoder_count; i++) {
		u32 ctrl = readl(hdm + CXL_HDM_DECODER0_CTRL_OFFSET(i));

		if (ctrl & (CXL_HDM_DECODER0_CTRL_COMMIT |
			    CXL_HDM_DECODER0_CTRL_COMMITTED |
			    CXL_HDM_DECODER0_CTRL_COMMIT_ERROR))
			return true;
	}
	return false;
}

static int cxl_type2_match_upstream_decoder(struct device *dev,
					    const void *data)
{
	struct cxl_decoder *cxld;

	if (!is_switch_decoder(dev) || is_root_decoder(dev))
		return 0;
	cxld = to_cxl_decoder(dev);
	return cxld->id == 0;
}

/*
 * Firmware-owned upstream decode: on this platform the CEDT CFMWS window
 * already routes the pinned HPA aperture to the endpoint's root dport, and
 * the upstream port's HDM decoder bank is not OS-writable (the global
 * enable write does not stick).  Adopt that firmware decision instead of
 * programming the bank: mirror it into the software decoder so region
 * attach can bind to it, mark it enabled and locked so neither this driver
 * nor the region machinery will ever commit or reset it, and leave the
 * bank registers untouched.  The pinning step already proved the window
 * contains the aperture and targets our dport, so the mirror states
 * exactly what the firmware published.
 */
static int
cxl_type2_adopt_firmware_upstream(struct cxl_type2_upstream_hdm *state)
{
	struct pci_dev *pdev = state->pdev;
	struct cxl_decoder *cxld = &state->cxlsd->cxld;

	lockdep_assert_held_write(&cxl_rwsem.region);
	/* The enable write did not land: nothing to restore in the bank. */
	state->global_changed = false;
	cxld->hpa_range = state->hpa_range;
	cxld->interleave_ways = 1;
	cxld->interleave_granularity = 256;
	cxld->target_type = CXL_DECODER_DEVMEM;
	state->cxlsd->target[0] = state->target;
	cxld->target_map[0] = state->target->port_id;
	cxld->flags |= CXL_DECODER_F_ENABLE | CXL_DECODER_F_LOCK;
	state->port->commit_end = cxld->id;
	state->adopted = true;
	state->topology->upstream_hdm_restored = true;
	dev_info(&pdev->dev,
		 "upstream decoder%d.%d adopted from firmware window %#llx-%#llx to dport %d (bank not OS-writable)\n",
		 state->port->id, cxld->id,
		 state->hpa_range.start, state->hpa_range.end,
		 state->target_port_id);
	return 0;
}

/* An adopted decoder is a pure software mirror: verify only the mirror. */
static int
cxl_type2_verify_upstream_mirror(struct cxl_type2_upstream_hdm *state)
{
	struct cxl_decoder *cxld = &state->cxlsd->cxld;

	lockdep_assert_held(&cxl_rwsem.region);
	if (!(cxld->flags & CXL_DECODER_F_ENABLE) ||
	    !(cxld->flags & CXL_DECODER_F_LOCK) ||
	    cxld->hpa_range.start != state->hpa_range.start ||
	    cxld->hpa_range.end != state->hpa_range.end ||
	    cxld->interleave_ways != 1 ||
	    cxld->interleave_granularity != 256 ||
	    cxld->target_type != CXL_DECODER_DEVMEM ||
	    state->cxlsd->target[0] != state->target ||
	    cxld->target_map[0] != state->target->port_id ||
	    state->port->commit_end != cxld->id)
		return -EIO;
	return 0;
}

static int
cxl_type2_verify_upstream_hdm(struct cxl_type2_upstream_hdm *state)
{
	struct cxl_decoder *cxld = &state->cxlsd->cxld;
	struct cxl_hdm *cxlhdm = dev_get_drvdata(&state->port->dev);
	void __iomem *hdm;
	u64 base, size, targets;
	u32 ctrl, global;

	lockdep_assert_held(&cxl_rwsem.region);
	if (state->adopted)
		return cxl_type2_verify_upstream_mirror(state);
	if (!cxlhdm || !cxlhdm->regs.hdm_decoder)
		return -ENXIO;
	hdm = cxlhdm->regs.hdm_decoder;
	global = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
	ctrl = readl(hdm + CXL_HDM_DECODER0_CTRL_OFFSET(cxld->id));
	base = cxl_type2_read64(
		hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(cxld->id),
		hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(cxld->id));
	size = cxl_type2_read64(
		hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(cxld->id),
		hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(cxld->id));
	targets = cxl_type2_read64(
		hdm + CXL_HDM_DECODER0_TL_LOW(cxld->id),
		hdm + CXL_HDM_DECODER0_TL_HIGH(cxld->id));

	if (global != (state->original_global | CXL_HDM_DECODER_ENABLE) ||
	    !(ctrl & CXL_HDM_DECODER0_CTRL_COMMITTED) ||
	    (ctrl & (CXL_HDM_DECODER0_CTRL_COMMIT_ERROR |
		     CXL_HDM_DECODER0_CTRL_HOSTONLY |
		     CXL_HDM_DECODER0_CTRL_IW_MASK |
		     CXL_HDM_DECODER0_CTRL_IG_MASK)) ||
	    base != state->hpa_range.start ||
	    size != range_len(&state->hpa_range) ||
	    FIELD_GET(GENMASK_ULL(7, 0), targets) != state->target->port_id ||
	    (targets & ~GENMASK_ULL(7, 0)) ||
	    !(cxld->flags & CXL_DECODER_F_ENABLE) ||
	    cxld->hpa_range.start != state->hpa_range.start ||
	    cxld->hpa_range.end != state->hpa_range.end ||
	    cxld->interleave_ways != 1 ||
	    cxld->interleave_granularity != 256 ||
	    cxld->target_type != CXL_DECODER_DEVMEM ||
	    state->cxlsd->target[0] != state->target ||
	    cxld->target_map[0] != state->target->port_id ||
	    state->port->commit_end != cxld->id)
		return -EIO;
	return 0;
}

static void
cxl_type2_restore_upstream_cache(struct cxl_type2_upstream_hdm *state)
{
	struct cxl_decoder *cxld = &state->cxlsd->cxld;

	cxld->hpa_range = state->original_range;
	cxld->interleave_ways = state->original_interleave_ways;
	cxld->interleave_granularity =
		state->original_interleave_granularity;
	cxld->target_type = state->original_target_type;
	cxld->flags = state->original_flags;
	cxld->target_map[0] = state->original_target_map;
	state->cxlsd->target[0] = state->original_target;
}

static int
cxl_type2_restore_upstream_hdm_locked(struct cxl_type2_upstream_hdm *state)
{
	struct cxl_decoder *cxld = &state->cxlsd->cxld;
	struct cxl_hdm *cxlhdm = dev_get_drvdata(&state->port->dev);
	void __iomem *hdm;
	void __iomem *ctrl_reg;
	u32 ctrl, global;
	int rc;

	lockdep_assert_held_write(&cxl_rwsem.region);
	if (!cxlhdm || !cxlhdm->regs.hdm_decoder)
		return -ENXIO;
	hdm = cxlhdm->regs.hdm_decoder;
	ctrl_reg = hdm + CXL_HDM_DECODER0_CTRL_OFFSET(cxld->id);
	if (state->changed) {
		ctrl = readl(ctrl_reg);
		ctrl &= ~CXL_HDM_DECODER0_CTRL_COMMIT;
		writel(ctrl, ctrl_reg);
		rc = read_poll_timeout(readl, ctrl,
				       !(ctrl & (CXL_HDM_DECODER0_CTRL_COMMIT |
						   CXL_HDM_DECODER0_CTRL_COMMITTED |
						   CXL_HDM_DECODER0_CTRL_COMMIT_ERROR)),
				       1000, 20000, false, ctrl_reg);
		if (rc)
			return rc;
		/* Only now may core publish the decoder as free. */
		if ((cxld->flags & CXL_DECODER_F_ENABLE) && cxld->reset)
			cxld->reset(cxld);

		writel(0, hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(cxld->id));
		writel(0, hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(cxld->id));
		writel(0, hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(cxld->id));
		writel(0, hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(cxld->id));
		writel(0, hdm + CXL_HDM_DECODER0_TL_HIGH(cxld->id));
		writel(0, hdm + CXL_HDM_DECODER0_TL_LOW(cxld->id));
		wmb();
		writel(state->original_ctrl, ctrl_reg);

		ctrl = readl(ctrl_reg);
		if (ctrl != state->original_ctrl ||
		    state->port->commit_end != -1 ||
		    cxl_type2_read64(
			hdm + CXL_HDM_DECODER0_BASE_LOW_OFFSET(cxld->id),
			hdm + CXL_HDM_DECODER0_BASE_HIGH_OFFSET(cxld->id)) ||
		    cxl_type2_read64(
			hdm + CXL_HDM_DECODER0_SIZE_LOW_OFFSET(cxld->id),
			hdm + CXL_HDM_DECODER0_SIZE_HIGH_OFFSET(cxld->id)) ||
		    cxl_type2_read64(
			hdm + CXL_HDM_DECODER0_TL_LOW(cxld->id),
			hdm + CXL_HDM_DECODER0_TL_HIGH(cxld->id)))
			return -EIO;
		cxl_type2_restore_upstream_cache(state);
		state->changed = false;
	}

	if (state->global_changed) {
		if (cxl_type2_any_upstream_hdm_committed(state))
			return -EBUSY;
		global = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
		if (global == state->original_global) {
			state->global_changed = false;
		} else if (global == (state->original_global |
				      CXL_HDM_DECODER_ENABLE)) {
			writel(state->original_global,
			       hdm + CXL_HDM_DECODER_CTRL_OFFSET);
			global = readl(hdm + CXL_HDM_DECODER_CTRL_OFFSET);
			if (global != state->original_global)
				return -EIO;
			state->global_changed = false;
		} else {
			return -EBUSY;
		}
	}
	/*
	 * An adopted decoder never touched the bank: restore only the
	 * software mirror and the commit cursor, after the region is gone.
	 */
	if (state->adopted) {
		if (cxld->region)
			return -EBUSY;
		cxl_type2_restore_upstream_cache(state);
		state->port->commit_end = -1;
		state->adopted = false;
	}
	state->topology->upstream_hdm_restored = true;
	return 0;
}

static void cxl_type2_upstream_hdm_cleanup(void *data)
{
	struct cxl_type2_upstream_hdm *state = data;
	struct cxl_type2_topology *topology = state->topology;
	struct cxl_decoder *cxld;
	u16 ctrl;
	int rc = 0;

	if (!state->port || !state->cxlsd)
		return;
	cxld = &state->cxlsd->cxld;
	device_lock(&state->port->dev);
	down_write(&cxl_rwsem.region);
	if (state->changed || state->global_changed || state->adopted) {
		rc = cxl_type2_dvsec_read_word(state->dvsec,
					       PCI_DVSEC_CXL_CTRL, &ctrl);
		if (!rc && (ctrl & PCI_DVSEC_CXL_MEM_ENABLE))
			rc = -EBUSY;
		if (!rc)
			rc = cxl_type2_wait_dvsec_inactive(state->dvsec);
		if (!rc && !topology->mem_inactive)
			rc = -EBUSY;
		if (!rc)
			rc = cxl_type2_revalidate_hpa_topology(topology);
		if (!rc)
			rc = cxl_type2_revalidate_upstream_path(state);
		if (!rc && state->changed)
			rc = cxl_type2_verify_upstream_hdm(state);
		if (!rc && !state->changed)
			rc = cxl_type2_validate_upstream_hdm_bank(state);
		if (!rc && cxld->region)
			rc = -EBUSY;
		if (!rc)
			rc = cxl_type2_restore_upstream_hdm_locked(state);
		if (rc)
			dev_crit(&state->pdev->dev,
				 "retaining upstream HDM decoder after failed ownership validation: %d\n",
				 rc);
	}
	up_write(&cxl_rwsem.region);
	device_unlock(&state->port->dev);
	if (rc)
		return;
	if (state->target_dev)
		put_device(state->target_dev);
	put_device(&cxld->dev);
	put_device(&state->port->dev);
}

static int
cxl_type2_prepare_upstream_hdm(struct pci_dev *pdev,
			       struct cxl_type2_topology *topology,
			       struct cxl_type2_dvsec *dvsec,
			       struct cxl_type2_upstream_hdm **state_out)
{
	struct cxl_type2_upstream_hdm *state;
	int rc;

	state = devm_kzalloc(&pdev->dev, sizeof(*state), GFP_KERNEL);
	if (!state)
		return -ENOMEM;
	state->pdev = pdev;
	state->topology = topology;
	state->dvsec = dvsec;
	rc = devm_add_action_or_reset(&pdev->dev,
				      cxl_type2_upstream_hdm_cleanup, state);
	if (rc)
		return rc;
	*state_out = state;
	return 0;
}

static int
cxl_type2_program_upstream_hdm(struct cxl_type2_upstream_hdm *state,
			       u64 requested_base, u64 requested_size)
{
	struct pci_dev *pdev = state->pdev;
	struct cxl_type2_topology *topology = state->topology;
	struct cxl_hdm *cxlhdm;
	struct cxl_switch_decoder *cxlsd;
	struct cxl_decoder *cxld;
	struct cxl_dport *target;
	struct cxl_port *port;
	struct device *decoder_dev;
	u64 end;
	u32 global;
	int rc = 0;

	if (!requested_size ||
	    check_add_overflow(requested_base, requested_size - 1, &end))
		return -EINVAL;
	port = cxl_type2_find_upstream_port(topology);
	if (!port)
		return -ENXIO;
	decoder_dev = device_find_child(&port->dev, NULL,
					cxl_type2_match_upstream_decoder);
	if (!decoder_dev) {
		dev_err(&pdev->dev,
			"upstream decoder0 is unavailable under port%d\n",
			port->id);
		rc = -ENXIO;
		goto out_put_port;
	}
	cxlsd = to_cxl_switch_decoder(decoder_dev);
	cxld = &cxlsd->cxld;
	device_lock(&port->dev);
	down_write(&cxl_rwsem.region);
	/* Transfer both device references to the pre-registered cleanup. */
	state->port = port;
	state->cxlsd = cxlsd;
	target = cxl_find_dport_by_dev(port, pdev->dev.parent);
	if (!device_is_registered(&port->dev) ||
	    port->parent_dport != topology->root_dport ||
	    port->nr_dports != 1 || !target || target->port != port ||
	    cxlsd->nr_targets < 1 || cxld->id != 0 || !cxld->commit ||
	    !cxld->reset || cxld->region) {
		dev_err(&pdev->dev,
			"upstream port preflight failed: registered=%d parent_match=%d nr_dports=%d target=%s target_port_match=%d nr_targets=%d decoder_id=%d commit=%d reset=%d region=%s\n",
			device_is_registered(&port->dev),
			port->parent_dport == topology->root_dport,
			port->nr_dports,
			target ? dev_name(target->dport_dev) : "none",
			target && target->port == port, cxlsd->nr_targets,
			cxld->id, !!cxld->commit, !!cxld->reset,
			cxld->region ? dev_name(&cxld->region->dev) : "none");
		rc = -ENXIO;
		goto out_unlock;
	}
	state->hpa_range = (struct range) {
		.start = requested_base,
		.end = end,
	};
	state->target = target;
	state->target_dev = get_device(target->dport_dev);
	if (!state->target_dev) {
		rc = -ENODEV;
		goto out_unlock;
	}
	state->target_port_id = target->port_id;
	state->original_range = cxld->hpa_range;
	state->original_interleave_ways = cxld->interleave_ways;
	state->original_interleave_granularity =
		cxld->interleave_granularity;
	state->original_target_type = cxld->target_type;
	state->original_flags = cxld->flags;
	state->original_target_map = cxld->target_map[0];
	state->original_target = cxlsd->target[0];

	if (cxld->flags & CXL_DECODER_F_ENABLE) {
		dev_err(&pdev->dev,
			"upstream decoder%d.%d is already enabled: flags=%#lx\n",
			port->id, cxld->id, cxld->flags);
		rc = -EBUSY;
		goto out_unlock;
	}
	rc = cxl_type2_validate_upstream_hdm_bank(state);
	if (rc)
		goto out_unlock;
	cxlhdm = dev_get_drvdata(&port->dev);
	state->original_ctrl = readl(cxlhdm->regs.hdm_decoder +
				     CXL_HDM_DECODER0_CTRL_OFFSET(cxld->id));
	if (port->commit_end != -1 ||
	    (cxld->flags & CXL_DECODER_F_LOCK) ||
	    cxld->hpa_range.start || cxld->hpa_range.end != U64_MAX ||
	    cxlsd->target[0] || cxld->target_map[0]) {
		dev_err(&pdev->dev,
			"upstream decoder%d.%d cache is busy: commit_end=%d flags=%#lx range=%#llx-%#llx target=%s target_map=%#x\n",
			port->id, cxld->id, port->commit_end, cxld->flags,
			cxld->hpa_range.start, cxld->hpa_range.end,
			cxlsd->target[0] ?
			dev_name(cxlsd->target[0]->dport_dev) : "none",
			cxld->target_map[0]);
		rc = -EBUSY;
		goto out_unlock;
	}
	global = readl(cxlhdm->regs.hdm_decoder +
		       CXL_HDM_DECODER_CTRL_OFFSET);
	if (global != state->original_global) {
		dev_err(&pdev->dev,
			"upstream HDM global changed during preflight: original=%#x current=%#x\n",
			state->original_global, global);
		rc = -EBUSY;
		goto out_unlock;
	}
	if (!(global & CXL_HDM_DECODER_ENABLE)) {
		topology->upstream_hdm_restored = false;
		state->global_changed = true;
		writel(state->original_global | CXL_HDM_DECODER_ENABLE,
		       cxlhdm->regs.hdm_decoder + CXL_HDM_DECODER_CTRL_OFFSET);
		global = readl(cxlhdm->regs.hdm_decoder +
			       CXL_HDM_DECODER_CTRL_OFFSET);
		if (global != (state->original_global |
			       CXL_HDM_DECODER_ENABLE)) {
			/*
			 * The bank rejected the enable write: the firmware
			 * CFMWS window owns the upstream decode.  Adopt it
			 * instead of failing closed on a bank we cannot
			 * program.
			 */
			rc = cxl_type2_adopt_firmware_upstream(state);
			if (rc)
				goto rollback;
			goto out_unlock;
		}
	}

	cxld->hpa_range = state->hpa_range;
	cxld->interleave_ways = 1;
	cxld->interleave_granularity = 256;
	cxld->target_type = CXL_DECODER_DEVMEM;
	cxlsd->target[0] = target;
	cxld->target_map[0] = target->port_id;
	state->changed = true;
	topology->upstream_hdm_restored = false;
	rc = cxld->commit(cxld);
	if (!rc)
		rc = cxl_type2_verify_upstream_hdm(state);
	if (rc)
		goto rollback;
	goto out_unlock;

rollback:
	{
		int restore_rc = cxl_type2_restore_upstream_hdm_locked(state);

		if (restore_rc)
			dev_crit(&pdev->dev,
				 "failed to restore upstream HDM after commit error: %d\n",
				 restore_rc);
	}

out_unlock:
	up_write(&cxl_rwsem.region);
	device_unlock(&port->dev);
	if (rc)
		return rc;
	if (state->adopted)
		return 0;
	dev_info(&pdev->dev,
		 "upstream decoder%d.%d maps %#llx-%#llx to dport %d\n",
		 port->id, cxld->id, requested_base, end,
		 state->target_port_id);
	return 0;

out_put_port:
	put_device(&port->dev);
	return rc;
}

struct cxl_type2_hdm_cleanup {
	struct pci_dev *pdev;
	struct cxl_type2_topology *topology;
	struct cxl_type2_dvsec *dvsec;
	void __iomem *hdm;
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
	rc = cxl_type2_dvsec_read_word(cleanup->dvsec,
				       PCI_DVSEC_CXL_CTRL, &dvsec_ctrl);
	if (rc || (dvsec_ctrl & PCI_DVSEC_CXL_MEM_ENABLE)) {
		dev_crit(&cleanup->pdev->dev,
			 "CXL.mem is not visibly disabled; refusing HDM rollback\n");
		return;
	}
	rc = cxl_type2_wait_dvsec_inactive(cleanup->dvsec);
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
				 struct cxl_type2_dvsec *dvsec,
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
		rc = cxl_type2_validate_dvsec_protocols(dvsec, topology);
		if (rc)
			goto out_unlock;
		rc = cxl_type2_wait_dvsec_inactive(dvsec);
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

static int cxl_type2_match_endpoint_decoder(struct device *dev,
					    const void *data)
{
	struct cxl_decoder *cxld;

	if (!is_endpoint_decoder(dev))
		return 0;
	cxld = to_cxl_decoder(dev);
	return cxld->id == 0;
}

static int
cxl_type2_validate_auto_region_locked(struct cxl_memdev *cxlmd,
				      struct cxl_endpoint_decoder *cxled)
{
	struct cxl_region *cxlr = cxled->cxld.region;
	struct cxl_port *endpoint = cxlmd->endpoint;

	lockdep_assert_held(&cxl_rwsem.region);
	if (!endpoint || !device_is_registered(&endpoint->dev) ||
	    !device_is_bound(&endpoint->dev) ||
	    !device_is_registered(&cxled->cxld.dev) ||
	    cxled->cxld.dev.parent != &endpoint->dev || !cxlr ||
	    !device_is_registered(&cxlr->dev) || cxled->pos != 0 ||
	    cxlr->params.state != CXL_CONFIG_COMMIT ||
	    cxlr->params.nr_targets != 1 ||
	    cxlr->params.targets[0] != cxled)
		return -ENXIO;
	return 0;
}

static int
cxl_type2_attach_auto_region(struct cxl_memdev *cxlmd,
			     struct cxl_endpoint_decoder **cxled_out)
{
	struct cxl_endpoint_decoder *cxled;
	struct device *decoder_dev;
	int rc;

	device_lock_assert(&cxlmd->dev);
	if (!cxlmd->endpoint)
		return -ENXIO;
	device_lock_assert(&cxlmd->endpoint->dev);
	decoder_dev = device_find_child(&cxlmd->endpoint->dev, NULL,
					cxl_type2_match_endpoint_decoder);
	if (!decoder_dev)
		return -ENXIO;
	cxled = to_cxl_endpoint_decoder(decoder_dev);
	if (!cxled->cxld.region) {
		rc = -ENXIO;
		goto out_put;
	}
	set_bit(CXL_REGION_F_TYPE2_DEVDAX, &cxled->cxld.region->flags);
	rc = cxl_add_to_region(cxled);
	if (rc) {
		clear_bit(CXL_REGION_F_TYPE2_DEVDAX,
			  &cxled->cxld.region->flags);
		goto out_put;
	}

	down_read(&cxl_rwsem.region);
	rc = cxl_type2_validate_auto_region_locked(cxlmd, cxled);
	up_read(&cxl_rwsem.region);
	if (!rc) {
		*cxled_out = cxled;
		return 0;
	}

out_put:
	put_device(decoder_dev);
	return rc;
}

static int cxl_type2_mbox_send_unsupported(struct cxl_mailbox *cxl_mbox,
					   struct cxl_mbox_cmd *cmd)
{
	cmd->return_code = CXL_MBOX_CMD_RC_UNSUPPORTED;
	return -EOPNOTSUPP;
}

static int cxl_type2_register_memdev(struct pci_dev *pdev,
				     struct cxl_memdev_state *mds,
				     struct cxl_type2_dvsec *dvsec,
				     u64 dvsec_base, u64 dvsec_size,
				     bool have_dvsec_range)
{
	struct cxl_dev_state *cxlds = &mds->cxlds;
	struct cxl_type2_hdm_cleanup *hdm_state = NULL;
	struct cxl_type2_upstream_hdm *upstream_state;
	struct cxl_type2_topology *topology;
	struct cxl_dpa_info dpa_info = {};
	struct cxl_endpoint_decoder *cxled = NULL;
	struct cxl_port *endpoint;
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
				   "requested HPA aperture is not contained by the UID-3 firmware RAM window\n");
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
	rc = cxl_type2_prepare_upstream_hdm(pdev, topology, dvsec,
					   &upstream_state);
	if (rc)
		goto err_release_group;

	/* Keep CXL.mem quiesced while the endpoint creates the switch path. */
	down_read(&cxl_rwsem.region);
	rc = cxl_type2_revalidate_hpa_topology(topology);
	if (!rc)
		rc = cxl_type2_validate_hdm_decoder_bank(hdm_state,
							 requested_base,
							 requested_size,
							 hdm_verified ?
							 CXL_TYPE2_DECODER0_ACTIVE :
							 CXL_TYPE2_DECODER0_RESET);
	up_read(&cxl_rwsem.region);
	if (rc) {
		rc = dev_err_probe(&pdev->dev, rc,
				   "pre-registration topology or endpoint HDM validation failed\n");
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

	/* Serialize activation against cxl_mem unbind and endpoint deletion. */
	device_lock(&cxlmd->dev);
	endpoint = cxlmd->endpoint;
	if (!endpoint)
		rc = -ENXIO;
	/* The first endpoint dport makes decoder1.* available on this kernel. */
	if (!rc)
		rc = cxl_type2_program_upstream_hdm(upstream_state,
						   requested_base,
						   requested_size);
	if (!rc) {
		device_lock(&endpoint->dev);
		rc = cxl_type2_attach_auto_region(cxlmd, &cxled);
		device_unlock(&endpoint->dev);
	}
	if (!rc) {
		device_lock(&upstream_state->port->dev);
		device_lock(&endpoint->dev);
		down_read(&cxl_rwsem.region);
		rc = cxl_type2_revalidate_hpa_topology(topology);
		if (!rc)
			rc = cxl_type2_revalidate_upstream_path(upstream_state);
		if (!rc)
			rc = cxl_type2_verify_upstream_hdm(upstream_state);
		if (!rc)
			rc = cxl_type2_validate_auto_region_locked(cxlmd, cxled);
		if (!rc)
			rc = cxl_type2_validate_hdm_decoder_bank(hdm_state,
							 requested_base,
							 requested_size,
							 hdm_verified ?
							 CXL_TYPE2_DECODER0_ACTIVE :
							 CXL_TYPE2_DECODER0_RESET);
		if (!rc)
			rc = cxl_type2_set_dvsec_protocols(dvsec, topology);
		if (!rc)
			rc = cxl_type2_wait_dvsec_active(dvsec);
		up_read(&cxl_rwsem.region);
		device_unlock(&endpoint->dev);
		device_unlock(&upstream_state->port->dev);
	}
	if (cxled)
		put_device(&cxled->cxld.dev);
	device_unlock(&cxlmd->dev);
	if (rc) {
		rc = dev_err_probe(&pdev->dev, rc,
				   "serialized upstream, region, or pre-enable validation failed\n");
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
	struct cxl_type2_dvsec *dvsec;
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
	/*
	 * The IA-780I IP reports the PCIe RCiEP type, but this driver is
	 * activated only after validating the firmware CXL 2.0 VH topology.
	 * Treating that encoding as an RCH skips endpoint enumeration and leaves
	 * the VH port without the cxl_ep required by devm_cxl_add_endpoint().
	 */
	cxlds->rcd = false;
	/* cxl_mem callbacks require the class-memory state allocated above. */
	cxlds->type = CXL_DEVTYPE_CLASSMEM;
	dvsec = devm_kzalloc(&pdev->dev, sizeof(*dvsec), GFP_KERNEL);
	if (!dvsec)
		return -ENOMEM;
	rc = cxl_type2_dvsec_init(pdev, dvsec);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "Device DVSEC discovery failed\n");
	cxlds->cxl_dvsec = dvsec->pos;
	pci_set_drvdata(pdev, cxlds);
	rc = cxl_type2_setup_regs(pdev, CXL_REGLOC_RBI_MEMDEV, &device_map);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "memory-device register discovery failed\n");
	rc = cxl_map_device_regs(&device_map, &cxlds->regs);
	if (rc || !cxlds->regs.memdev)
		return dev_err_probe(&pdev->dev, rc ?: -ENODEV,
				     "memory-device status register mapping failed\n");

	rc = cxl_type2_validate_dvsec_protocols(dvsec, NULL);
	if (rc)
		return dev_err_probe(&pdev->dev, rc,
				     "required CXL DVSEC state validation failed\n");
	rc = cxl_type2_read_dvsec_range(dvsec,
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
	return cxl_type2_register_memdev(pdev, mds, dvsec,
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
