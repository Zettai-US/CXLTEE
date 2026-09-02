#!/bin/sh
set -eu

BDF=${CXLTEE_BDF:-0000:15:00.0}
EXPECTED_BYTES=${CXLTEE_EXPECTED_BYTES:-0x800000000}
DEVICE="/sys/bus/pci/devices/$BDF"
DRIVER=/sys/bus/pci/drivers/cxl_type2_accel
DECODER=/sys/bus/cxl/devices/decoder0.0

if [ "$(id -u)" -ne 0 ]; then
    echo "SKIP: live Type-2 probe test requires root" >&2
    exit 77
fi

test "$(cat "$DECODER/cap_type2")" = 1
test "$(cat "$DECODER/cap_type3")" = 0
test "$(cat "$DECODER/target_list")" = 3
test "$(cat "$DECODER/start")" = 0x2080000000

if [ ! -L "$DEVICE/driver" ]; then
    printf '%s\n' "$BDF" >"$DRIVER/bind"
fi

test "$(readlink -f "$DEVICE/driver")" = "$DRIVER"

set -- /sys/bus/cxl/devices/mem*
test "$#" -eq 1
test -e "$1"
test "$(readlink -f "$1/driver")" = /sys/bus/cxl/drivers/cxl_mem
test "$(cat "$1/ram/size")" = "$EXPECTED_BYTES"

set -- /sys/bus/cxl/devices/endpoint*
test "$#" -eq 1
test -e "$1"
test "$(readlink -f "$1/driver")" = /sys/bus/cxl/drivers/cxl_port
test "$(basename "$(readlink -f "$1/uport")")" = mem0
test "$(basename "$(readlink -f "$1/parent_dport")")" = 0000:14:08.0
echo "live-type2-probe: PASS"
