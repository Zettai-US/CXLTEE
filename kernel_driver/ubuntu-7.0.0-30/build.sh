#!/bin/bash
set -euo pipefail
umask 022

release=7.0.0-30-generic
kbuild_tree=/usr/src/linux-headers-7.0.0-30-generic
compiler=/usr/bin/x86_64-linux-gnu-gcc
expected_compiler_realpath=/usr/bin/x86_64-linux-gnu-gcc-15
expected_compiler='x86_64-linux-gnu-gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0'
bundle_dir=$(cd -- "$(/usr/bin/dirname -- "$0")" && /usr/bin/pwd -P)
verify_kernel=$bundle_dir/verify-kernel.sh
checker=$bundle_dir/check-modules.sh
atomic_exchange=$bundle_dir/tools/atomic_exchange.py
out_dir=$bundle_dir/out

fail() {
  printf 'FAIL: %s\n' "$1" >&2
  exit 1
}

[[ $# -eq 0 ]] || fail 'build.sh accepts no arguments or overrides'
[[ -x $verify_kernel ]] || fail "live kernel gate is not executable: $verify_kernel"
[[ -x $checker ]] || fail "module checker is not executable: $checker"
[[ -f $atomic_exchange && ! -L $atomic_exchange ]] || \
  fail "atomic publication helper is missing or unsafe: $atomic_exchange"
[[ -d $kbuild_tree ]] || fail "exact Kbuild tree is missing: $kbuild_tree"
[[ -x $compiler ]] || fail "exact compiler is missing: $compiler"
[[ $(/usr/bin/readlink -f -- "$compiler") == "$expected_compiler_realpath" ]] || \
  fail "compiler symlink does not resolve to $expected_compiler_realpath"

observed_compiler=$(/usr/bin/env -i PATH=/usr/bin:/bin LC_ALL=C \
  "$compiler" --version | /usr/bin/head -n 1)
[[ $observed_compiler == "$expected_compiler" ]] || \
  fail "compiler identity mismatch: observed '$observed_compiler'; expected '$expected_compiler'"

# This must remain the first executable validation gate.
preflight_output=$(/usr/bin/env -i PATH=/usr/bin:/bin:/usr/sbin LC_ALL=C \
  "$verify_kernel") || {
  printf '%s\n' "$preflight_output" >&2
  fail 'live exact-kernel verification rejected the build'
}

source_log=$bundle_dir/.source-verify.$$.log
trap '/usr/bin/rm -f -- "$source_log"' EXIT
if ! (cd -- "$bundle_dir" && \
  /usr/bin/env -i PATH=/usr/bin:/bin LC_ALL=C \
  /usr/bin/sha256sum -c source.sha256) \
  >"$source_log" 2>&1; then
  /usr/bin/cat -- "$source_log" >&2
  fail 'source.sha256 verification failed'
fi
read -r source_manifest_digest _ < <(/usr/bin/sha256sum -- "$bundle_dir/source.sha256")
build_input_digest=$(
  /usr/bin/sha256sum -- \
    "$bundle_dir/source.sha256" \
    "$bundle_dir/build.sh" \
    "$bundle_dir/check-modules.sh" \
    "$bundle_dir/tools/check_modules.py" \
    "$atomic_exchange" \
    "$bundle_dir/verify-kernel.sh" \
    "$kbuild_tree/Module.symvers" \
    "$compiler" | /usr/bin/cut -d ' ' -f 1 | /usr/bin/sha256sum | \
      /usr/bin/cut -d ' ' -f 1
)

if /usr/bin/find "$bundle_dir/src" -type l -print -quit | /usr/bin/grep -q .; then
  fail 'source tree contains a forbidden symlink'
fi
if /usr/bin/find "$bundle_dir/src" -type f \
  \( -name '*.o' -o -name '*.ko' -o -name '*.cmd' -o -name '*.a' \
     -o -name '*.so' -o -name '*.zst' \) -print -quit | /usr/bin/grep -q .; then
  fail 'source tree contains a generated or copied binary artifact'
fi

lock_file=$bundle_dir/.build.lock
exec 9>"$lock_file"
/usr/bin/flock -n 9 || fail 'another bundle build holds the build lock'

work_root=$bundle_dir/.build-work
if [[ -e $work_root || -L $work_root ]]; then
  [[ -d $work_root && ! -L $work_root ]] || \
    fail "refusing to clean non-directory or symlink work path: $work_root"
  /usr/bin/rm -rf -- "$work_root"
fi

stage_root=$(/usr/bin/mktemp -d "$bundle_dir/.build-stage.XXXXXX")
candidate=$stage_root/artifact
work_src=$work_root/src/drivers/cxl
/usr/bin/mkdir -p -- "$candidate/modules/$release" "$work_src"

cleanup() {
  if [[ -n ${stage_root:-} && $stage_root == "$bundle_dir"/.build-stage.* ]]; then
    /usr/bin/rm -rf -- "$stage_root"
  fi
  if [[ -n ${work_root:-} && $work_root == "$bundle_dir"/.build-work ]]; then
    /usr/bin/rm -rf -- "$work_root"
  fi
  /usr/bin/rm -f -- "$source_log"
  /usr/bin/rm -f -- "$lock_file"
}
trap cleanup EXIT

/usr/bin/cp -a -- "$bundle_dir/src/drivers/cxl/." "$work_src/"

build_log=$candidate/build.log
{
  printf 'COMMAND: env -i PATH=/usr/bin:/bin:/usr/sbin LC_ALL=C '
  printf 'CC=%s HOSTCC=%s LD=/usr/bin/ld HOSTLD=/usr/bin/ld ' "$compiler" "$compiler"
  printf 'KBUILD_BUILD_TIMESTAMP=@0 KBUILD_BUILD_USER=cxl-bundle '
  printf 'KBUILD_BUILD_HOST=ubuntu7-builder KBUILD_BUILD_VERSION=1 '
  printf 'SOURCE_DATE_EPOCH=0 make -C %s M=<fixed-clean-work>/src/drivers/cxl ' "$kbuild_tree"
  printf 'W=1 KBUILD_ABS_SRCTREE=0 KCFLAGS=<prefix-maps> -j1 modules\n'
  /usr/bin/env -i \
    PATH=/usr/bin:/bin:/usr/sbin \
    LC_ALL=C \
    CC=$compiler \
    HOSTCC=$compiler \
    LD=/usr/bin/ld \
    HOSTLD=/usr/bin/ld \
    AR=/usr/bin/ar \
    NM=/usr/bin/nm \
    OBJCOPY=/usr/bin/objcopy \
    OBJDUMP=/usr/bin/objdump \
    STRIP=/usr/bin/strip \
    PAHOLE=/usr/bin/pahole \
    KBUILD_BUILD_TIMESTAMP=@0 \
    KBUILD_BUILD_USER=cxl-bundle \
    KBUILD_BUILD_HOST=ubuntu7-builder \
    KBUILD_BUILD_VERSION=1 \
    SOURCE_DATE_EPOCH=0 \
    /usr/bin/make --no-print-directory \
      -C "$kbuild_tree" \
      M="$work_src" \
      CC="$compiler" \
      HOSTCC="$compiler" \
      LD=/usr/bin/ld \
      HOSTLD=/usr/bin/ld \
      AR=/usr/bin/ar \
      NM=/usr/bin/nm \
      OBJCOPY=/usr/bin/objcopy \
      OBJDUMP=/usr/bin/objdump \
      STRIP=/usr/bin/strip \
      PAHOLE=/usr/bin/pahole \
      W=1 \
      KBUILD_ABS_SRCTREE=0 \
      KCFLAGS="-fdebug-prefix-map=$work_root=/usr/src/cxl-ubuntu7 -fmacro-prefix-map=$work_root=/usr/src/cxl-ubuntu7" \
      -j1 \
      modules
} >"$build_log" 2>&1 || {
  /usr/bin/cat -- "$build_log" >&2
  fail 'Kbuild module compilation failed'
}

expected_modules=(cxl_core.ko cxl_port.ko cxl_acpi.ko cxl_cache.ko cxl_type2_accel.ko dax_cxl.ko)
for module in "${expected_modules[@]}"; do
  [[ -f $work_src/$module && ! -L $work_src/$module ]] || \
    fail "Kbuild did not produce regular $module"
  /usr/bin/cp -- "$work_src/$module" "$candidate/modules/$release/$module"
done
/usr/bin/cp -- "$work_src/Module.symvers" "$candidate/Module.symvers"

dep_release=$stage_root/depmod-tree/lib/modules/$release
/usr/bin/mkdir -p -- "$dep_release/updates/cxl" "$dep_release/external"
/usr/bin/touch -- "$dep_release/modules.order" "$dep_release/modules.builtin" \
  "$dep_release/modules.builtin.modinfo"
for module in "${expected_modules[@]}"; do
  /usr/bin/cp -- "$candidate/modules/$release/$module" "$dep_release/updates/cxl/$module"
done

for external in cxl_mem cxl_pmem; do
  external_path=$(/usr/bin/env -i PATH=/usr/bin:/bin:/usr/sbin LC_ALL=C \
    /usr/sbin/modinfo -n "$external") || fail "unable to locate installed $external"
  [[ -f $external_path && ! -L $external_path ]] || \
    fail "installed $external is not a regular file: $external_path"
  /usr/bin/cp -- "$external_path" "$dep_release/external/$external.ko.zst"
done

{
  printf 'COMMAND: depmod -b <candidate>/depmod-tree %s\n' "$release"
  /usr/sbin/depmod -b "$stage_root/depmod-tree" "$release"
} >"$candidate/depmod.log" 2>&1 || {
  /usr/bin/cat -- "$candidate/depmod.log" >&2
  fail 'bundle-local depmod failed'
}
/usr/bin/mkdir -p -- "$candidate/dependency"
/usr/bin/cp -- "$dep_release/modules.dep" "$candidate/dependency/modules.dep"

(
  cd -- "$candidate"
  for module in "${expected_modules[@]}"; do
    /usr/bin/sha256sum -- "modules/$release/$module"
  done
) >"$candidate/SHA256SUMS"
printf '%s\n' "$source_manifest_digest" >"$candidate/source.sha256.digest"
printf '%s\n' "$build_input_digest" >"$candidate/build-input.sha256.digest"

check_output=$(/bin/bash "$checker" --artifact-root "$candidate") || {
  printf '%s\n' "$check_output" >&2
  fail 'candidate module checks failed'
}
printf '%s\n' "$check_output" >"$candidate/check-modules.log"

reproducibility='REPRODUCIBILITY: NOT YET COMPARABLE (no prior artifact from identical authenticated build inputs)'
if [[ -f $out_dir/build-input.sha256.digest && -f $out_dir/SHA256SUMS && \
      ! -L $out_dir/build-input.sha256.digest && ! -L $out_dir/SHA256SUMS ]]; then
  read -r prior_build_input_digest < "$out_dir/build-input.sha256.digest"
  if [[ $prior_build_input_digest == "$build_input_digest" ]]; then
    if ! /usr/bin/cmp -s -- "$out_dir/SHA256SUMS" "$candidate/SHA256SUMS"; then
      /usr/bin/diff -u -- "$out_dir/SHA256SUMS" "$candidate/SHA256SUMS" >&2 || true
      fail 'reproducibility failure: same authenticated source produced different module hashes'
    fi
    reproducibility='REPRODUCIBILITY: PASS (cmp -s prior/SHA256SUMS candidate/SHA256SUMS; identical)'
  fi
fi

{
  printf 'Ubuntu 7.0.0-30 CXL Type-2 persistent module build verification\n'
  printf '================================================================\n'
  printf 'COMMAND: %s\n' "$verify_kernel"
  printf '%s\n' "$preflight_output"
  printf '\nCOMMAND: (cd %s && env -i PATH=/usr/bin:/bin LC_ALL=C sha256sum -c source.sha256)\n' "$bundle_dir"
  /usr/bin/cat -- "$source_log"
  printf '\nSOURCE MANIFEST SHA256:\n'
  /usr/bin/sha256sum -- "$bundle_dir/source.sha256"
  printf '\nLIVE KERNEL SIGNATURE:\n'
  printf 'uname -r: %s\n' "$(/usr/bin/uname -r)"
  printf '/proc/version_signature: %s\n' "$(< /proc/version_signature)"
  printf '\nEXACT COMPILER:\n%s\n' "$observed_compiler"
  printf '\nCOMMAND: exact clean-environment Kbuild command (see build.log)\n'
  printf 'RESULT: exit 0; exactly six requested .ko files copied from fixed clean work path\n'
  printf '\nMODULE SHA256SUMS:\n'
  /usr/bin/cat -- "$candidate/SHA256SUMS"
  printf '\n%s\n' "$reproducibility"
  printf '\nCOMMAND: %s --artifact-root <atomic-candidate>\n' "$checker"
  printf '%s\n' "$check_output"
  printf '\nDEPENDENCY COMMAND: depmod -b <candidate>/depmod-tree %s\n' "$release"
  printf 'RESULT: exit 0; see depmod.log and dependency/modules.dep\n'
  printf '\nBOUNDARY: compile, ELF, modversion, hash, and local dependency evidence only.\n'
  printf 'NOT INSTALLED / NOT LOADED\n'
} >"$candidate/verification.txt"

if [[ -e $out_dir || -L $out_dir ]]; then
  [[ -d $out_dir && ! -L $out_dir ]] || fail "refusing to replace non-directory or symlink: $out_dir"
  /usr/bin/python3 "$atomic_exchange" "$candidate" "$out_dir" || \
    fail 'atomic exchange publication of out/ failed'
else
  /usr/bin/mv -- "$candidate" "$out_dir" || \
    fail 'initial atomic rename publication of out/ failed'
fi

printf 'PASS: persistent matched module bundle published atomically\n'
printf '  output: %s\n' "$out_dir"
/usr/bin/cat -- "$out_dir/SHA256SUMS"
printf 'NOT INSTALLED / NOT LOADED\n'
