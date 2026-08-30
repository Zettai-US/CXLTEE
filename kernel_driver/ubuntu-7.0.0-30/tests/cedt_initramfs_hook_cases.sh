#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
HOOK="$ROOT/initramfs-tools/hooks/cxltee-acpi-cedt"
CEDT="$ROOT/firmware/x14sbi-f/CEDT-type2-initrd.aml"
TESTDIR=$(mktemp -d /tmp/cxltee-initramfs-hook.XXXXXX)
trap 'rm -rf -- "$TESTDIR"' EXIT HUP INT TERM

EARLY="$TESTDIR/early.cpio"
: >"$EARLY"

CXLTEE_CEDT_OVERRIDE_PATH="$CEDT" \
    __TMPEARLYCPIO="$EARLY" \
    sh "$HOOK"

mkdir "$TESTDIR/unpack"
(cd "$TESTDIR/unpack" && cpio -id --quiet <"$EARLY")
cmp "$CEDT" "$TESTDIR/unpack/kernel/firmware/acpi/CEDT.aml"

if CXLTEE_CEDT_OVERRIDE_PATH="$TESTDIR/missing.aml" \
    __TMPEARLYCPIO="$TESTDIR/missing.cpio" \
    sh "$HOOK" >"$TESTDIR/missing.out" 2>"$TESTDIR/missing.err"; then
    echo "FAIL: hook accepted a missing CEDT override" >&2
    exit 1
fi

cp "$CEDT" "$TESTDIR/tampered.aml"
printf x >>"$TESTDIR/tampered.aml"
if CXLTEE_CEDT_OVERRIDE_PATH="$TESTDIR/tampered.aml" \
    __TMPEARLYCPIO="$TESTDIR/tampered.cpio" \
    sh "$HOOK" >"$TESTDIR/tampered.out" 2>"$TESTDIR/tampered.err"; then
    echo "FAIL: hook accepted a tampered CEDT override" >&2
    exit 1
fi

echo "cedt-initramfs-hook: PASS"
