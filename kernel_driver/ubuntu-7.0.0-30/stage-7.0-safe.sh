#!/bin/bash
set -euo pipefail

target=7.0.0-30-generic
bundle_dir=/home/5iri/ia780i_type2_vortex/kernel_driver/ubuntu-7.0.0-30
module_src="$bundle_dir/out/modules/$target"
module_dst="/lib/modules/$target/updates/cxltee"

if [[ $EUID -ne 0 ]]; then
    echo "run as root" >&2
    exit 1
fi

for module in cxl_core cxl_port cxl_acpi cxl_cache cxl_type2_accel dax_cxl; do
    if [[ ! -f $module_src/$module.ko ]]; then
        echo "missing replacement module: $module_src/$module.ko" >&2
        exit 1
    fi
done
if [[ ! -f $bundle_dir/cxltee-7.0-safe.conf ]]; then
    echo "missing modprobe configuration: $bundle_dir/cxltee-7.0-safe.conf" >&2
    exit 1
fi
if [[ ! -f /boot/initrd.img-$target ]]; then
    echo "missing target initramfs: /boot/initrd.img-$target" >&2
    exit 1
fi

backup=$(/usr/bin/mktemp -d \
    /var/backups/cxltee-7.0-preinstall-XXXXXXXX)
report_exit()
{
    local exit_status=$1

    if [[ $exit_status -ne 0 ]]; then
        echo "staging failed; recovery backup=$backup" >&2
    fi
}
trap 'report_exit "$?"' EXIT

/usr/bin/mkdir -p "$backup/modules/updates" "$backup/modprobe"
/usr/bin/cp -a "/boot/initrd.img-$target" "$backup/"

for file in \
    /etc/modprobe.d/cxl-tmatmul-devdax.conf \
    /etc/modprobe.d/cxl-type2-tmatmul.conf \
    /etc/modprobe.d/cxl-real-mem.conf \
    /etc/modprobe.d/cxl-ia780i-rch.conf \
    /etc/modprobe.d/cxltee-7.0-safe.conf; do
    if [[ -e $file || -L $file ]]; then
        /usr/bin/mv -- "$file" "$backup/modprobe/${file##*/}"
    fi
done

shopt -s nullglob
legacy_paths=(
    "/lib/modules/$target/updates/cxl-tmatmul-devdax-"*
    "$module_dst"
    "/lib/modules/$target/updates/cxl_type2_accel.ko"*
    "/lib/modules/$target/updates/type2_common.ko"*
    "/lib/modules/$target/updates/ia780i_eth.ko"*
)
shopt -u nullglob

for path in "${legacy_paths[@]}"; do
    if [[ -e $path || -L $path ]]; then
        destination="$backup/modules/updates/${path##*/}"
        if [[ -e $destination || -L $destination ]]; then
            echo "duplicate legacy path basename: $path" >&2
            exit 1
        fi
        /usr/bin/mv -- "$path" "$destination"
    fi
done

/usr/bin/install -d -m 0755 "$module_dst"
for module in cxl_core cxl_port cxl_acpi cxl_cache cxl_type2_accel dax_cxl; do
    /usr/bin/install -m 0644 "$module_src/$module.ko" "$module_dst/$module.ko"
done
/usr/bin/install -m 0644 "$bundle_dir/cxltee-7.0-safe.conf" \
    /etc/modprobe.d/cxltee-7.0-safe.conf

/usr/sbin/depmod -a "$target"
"$bundle_dir/check-modules.sh" --pre-load
/usr/sbin/update-initramfs -u -k "$target"

for module in cxl_core cxl_port cxl_acpi cxl_cache cxl_type2_accel dax_cxl; do
    resolved=$(/usr/sbin/modinfo -k "$target" -n "$module")
    if [[ $resolved != "$module_dst/$module.ko" ]]; then
        echo "replacement resolution mismatch: $module -> $resolved" >&2
        exit 1
    fi
done

for legacy_module in ia780i_eth type2_common; do
    if /usr/sbin/modinfo -k "$target" -n "$legacy_module" >/dev/null 2>&1; then
        echo "legacy module remains resolvable: $legacy_module" >&2
        exit 1
    fi
done

initramfs_listing=$(/usr/bin/lsinitramfs "/boot/initrd.img-$target")
if /usr/bin/grep -Eq \
    'cxl-tmatmul-devdax|/(ia780i_eth|type2_common)[.]ko([.](gz|xz|zst))?$' \
    <<<"$initramfs_listing"; then
    echo "legacy IA-780I/TMM1 module remains in target initramfs" >&2
    exit 1
fi

echo "staged $target replacement; backup=$backup"
