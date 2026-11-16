#!/bin/sh
# Build into a new directory. Never installs or replaces the host QEMU.
set -eu
if [ "$#" -ne 1 ]; then
    echo "usage: $0 /absolute/new/build-directory" >&2
    exit 2
fi
case "$1" in
    /*) ;;
    *) echo "build directory must be absolute" >&2; exit 2 ;;
esac
task_build_dir=$1
task_script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
mkdir -- "$task_build_dir"
git clone --depth 1 --branch v10.1.0-rc4 \
    https://github.com/qemu/qemu.git "$task_build_dir/source"
test "$(git -C "$task_build_dir/source" rev-parse HEAD)" = \
    88f72048d2f5835a1b9eaba690c7861393aef283
git -C "$task_build_dir/source" apply --check \
    "$task_script_dir/0001-readonly-shared-device-source.patch"
git -C "$task_build_dir/source" apply \
    "$task_script_dir/0001-readonly-shared-device-source.patch"
git -C "$task_build_dir/source" apply --check \
    "$task_script_dir/0002-bounded-ciphertext-ingress.patch"
git -C "$task_build_dir/source" apply \
    "$task_script_dir/0002-bounded-ciphertext-ingress.patch"
mkdir -- "$task_build_dir/build"
cd -- "$task_build_dir/build"
../source/configure --target-list=x86_64-softmmu --without-default-features \
    --enable-kvm --enable-tcg --enable-slirp --enable-trace-backends=log \
    --disable-werror > ../configure.log 2>&1
ninja -j 12 qemu-system-x86_64 > ../build.log 2>&1
sha256sum qemu-system-x86_64 > ../binary.sha256
python3 "$task_script_dir/check_config.py" \
    --qemu ./qemu-system-x86_64 --output ../config-checks.json
python3 "$task_script_dir/check_ingress.py" \
    --qemu ./qemu-system-x86_64 --output ../ingress-checks.json
