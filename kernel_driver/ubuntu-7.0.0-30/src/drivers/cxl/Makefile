# SPDX-License-Identifier: GPL-2.0
# External Kbuild for the coherent Ubuntu 7.0 replacement set.

ccflags-y += -I$(src)
CFLAGS_core/trace.o = -DTRACE_INCLUDE_PATH=. -I$(src)/core

obj-m += cxl_core.o
obj-m += cxl_port.o
obj-m += cxl_acpi.o
obj-m += cxl_cache.o
obj-m += cxl_type2_accel.o
obj-m += dax_cxl.o

cxl_core-y += core/port.o
cxl_core-y += core/pmem.o
cxl_core-y += core/regs.o
cxl_core-y += core/memdev.o
cxl_core-y += core/mbox.o
cxl_core-y += core/pci.o
cxl_core-y += core/hdm.o
cxl_core-y += core/pmu.o
cxl_core-y += core/cdat.o
cxl_core-$(CONFIG_TRACING) += core/trace.o
cxl_core-$(CONFIG_CXL_REGION) += core/region.o
cxl_core-$(CONFIG_CXL_MCE) += core/mce.o
cxl_core-$(CONFIG_CXL_FEATURES) += core/features.o
cxl_core-$(CONFIG_CXL_EDAC_MEM_FEATURES) += core/edac.o
cxl_core-$(CONFIG_CXL_RAS) += core/ras.o
cxl_core-$(CONFIG_CXL_RAS) += core/ras_rch.o
cxl_core-$(CONFIG_CXL_ATL) += core/atl.o

cxl_port-y := port.o
cxl_acpi-y := acpi.o
cxl_cache-y := cache.o
