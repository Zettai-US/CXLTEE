# Makefile for Vortex CXL Type-2 Userspace Driver

CC = gcc
CFLAGS = -O2 -Wall -Wextra -g
LDFLAGS = -lrt -lpthread

# Targets
PROGS = vortex_cxl test_vortex_cxl

.PHONY: all clean install

all: $(PROGS)

# Main driver program
vortex_cxl: vortex_cxl_driver.c vortex_cxl.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

# Simple test program
test_vortex_cxl: test_vortex_cxl.c vortex_cxl.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	rm -f $(PROGS) *.o

install: $(PROGS)
	install -m 755 vortex_cxl /usr/local/bin/
	install -m 644 vortex_cxl.h /usr/local/include/

# Test targets
test-basic: vortex_cxl
	sudo ./vortex_cxl /root/CXLMemUring/vortex/tests/regression/basic/kernel.vxbin

test-vecadd: vortex_cxl
	sudo ./vortex_cxl -v

test-sgemm: vortex_cxl
	sudo ./vortex_cxl -g 4,4,1 -b 16,16,1 /root/CXLMemUring/vortex/tests/regression/sgemm/kernel.vxbin

.PHONY: test-basic test-vecadd test-sgemm
