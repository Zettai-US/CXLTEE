#!/bin/bash
set -euo pipefail

target=7.0.0-30-generic
bundle_dir=/home/5iri/ia780i_type2_vortex/kernel_driver/ubuntu-7.0.0-30
module_src="$bundle_dir/out/modules/$target"
module_dst="/lib/modules/$target/updates/cxltee"
backup=/var/backups/cxltee-7.0-preinstall-20260826T140409Z

if [[ $EUID -ne 0 ]]; then
    echo "run as root" >&2
    exit 1
fi
if [[ -e $backup ]]; then
    echo "backup already exists: $backup" >&2
    exit 1
fi

/usr/bin/mkdir -p "$backup/modules" "$backup/modprobe"
/usr/bin/cp -a "/boot/initrd.img-$target" "$backup/"

for file in \
    /etc/modprobe.d/cxl-type2-tmatmul.conf \
    /etc/modprobe.d/cxl-real-mem.conf \
    /etc/modprobe.d/cxl-ia780i-rch.conf; do
    if [[ -e $file ]]; then
        /usr/bin/cp -a "$file" "$backup/modprobe/"
        /usr/bin/mv "$file" "$backup/modprobe/removed-${file##*/}"
    fi
done

for file in \
    "/lib/modules/$target/updates/cxl_type2_accel.ko" \
    "/lib/modules/$target/updates/type2_common.ko"; do
    if [[ -e $file ]]; then
        /usr/bin/mv "$file" "$backup/modules/"
    fi
done

/usr/bin/mkdir -p "$module_dst"
for module in cxl_core cxl_port cxl_acpi cxl_cache cxl_type2_accel; do
    /usr/bin/install -m 0644 "$module_src/$module.ko" "$module_dst/$module.ko"
done
/usr/bin/install -m 0644 "$bundle_dir/cxltee-7.0-safe.conf" \
    /etc/modprobe.d/cxltee-7.0-safe.conf

/usr/sbin/depmod -a "$target"
/usr/sbin/update-initramfs -u -k "$target"

echo "staged $target replacement; backup=$backup"
