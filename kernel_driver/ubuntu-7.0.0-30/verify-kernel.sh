#!/usr/bin/env bash
set -u -o pipefail

expected_release='7.0.0-30-generic'
expected_signature='Ubuntu 7.0.0-30.30-generic 7.0.12'
expected_kbuild_release='7.0.12'
default_kbuild_tree='/usr/src/linux-headers-7.0.0-30-generic'
manifest_file=$(cd -- "$(dirname -- "$0")" && pwd)/series.manifest

fail() {
  printf 'FAIL: %s\n' "$1" >&2
  exit 1
}

fixture_mode=false
case $# in
  0) ;;
  1)
    [[ $1 == --fixture-mode ]] || fail "unknown option '$1'; use --fixture-mode only for injected fixtures"
    fixture_mode=true
    ;;
  *)
    fail 'expected no arguments or --fixture-mode'
    ;;
esac

if [[ $fixture_mode == false ]]; then
  [[ ${KERNEL_DRIVER_UNAME_R+x} != x ]] || \
    fail 'live mode rejects KERNEL_DRIVER_UNAME_R; use --fixture-mode'
  [[ ${KERNEL_DRIVER_VERSION_SIGNATURE+x} != x ]] || \
    fail 'live mode rejects KERNEL_DRIVER_VERSION_SIGNATURE; use --fixture-mode'
  [[ ${KERNEL_DRIVER_KBUILD_TREE+x} != x ]] || \
    fail 'live mode rejects KERNEL_DRIVER_KBUILD_TREE; use --fixture-mode'
fi

if [[ $fixture_mode == true ]]; then
  [[ ${KERNEL_DRIVER_UNAME_R+x} == x ]] || \
    fail 'fixture mode requires KERNEL_DRIVER_UNAME_R'
  observed_release=$KERNEL_DRIVER_UNAME_R
else
  observed_release=$(uname -r) || fail 'unable to read uname -r'
fi
[[ $observed_release == "$expected_release" ]] || \
  fail "uname -r is '$observed_release'; expected '$expected_release'"

if [[ $fixture_mode == true ]]; then
  [[ ${KERNEL_DRIVER_VERSION_SIGNATURE+x} == x ]] || \
    fail 'fixture mode requires KERNEL_DRIVER_VERSION_SIGNATURE'
  observed_signature=$KERNEL_DRIVER_VERSION_SIGNATURE
else
  [[ -r /proc/version_signature ]] || fail 'missing or unreadable /proc/version_signature'
  observed_signature=$(< /proc/version_signature)
fi
[[ $observed_signature == "$expected_signature" ]] || \
  fail "version signature is '$observed_signature'; expected '$expected_signature'"

if [[ $fixture_mode == true ]]; then
  [[ ${KERNEL_DRIVER_KBUILD_TREE+x} == x ]] || \
    fail 'fixture mode requires KERNEL_DRIVER_KBUILD_TREE'
  kbuild_tree=$KERNEL_DRIVER_KBUILD_TREE
else
  kbuild_tree=$default_kbuild_tree
fi
[[ -d $kbuild_tree ]] || fail "Kbuild tree does not exist: $kbuild_tree"

if ! kbuild_target_release=$(env -i PATH=/usr/bin:/bin LC_ALL=C \
  make -s --no-print-directory -C "$kbuild_tree" kernelrelease 2>/dev/null); then
  fail "unable to query Kbuild kernelrelease target in '$kbuild_tree'"
fi
[[ $kbuild_target_release == "$expected_kbuild_release" ]] || \
  fail "Kbuild kernelrelease target is '$kbuild_target_release'; expected '$expected_kbuild_release'"

release_file=$kbuild_tree/include/config/kernel.release
[[ -f $release_file && -r $release_file ]] || \
  fail "missing or unreadable Kbuild ABI release file: $release_file"
kbuild_abi_release=$(< "$release_file")
[[ $kbuild_abi_release == "$expected_release" ]] || \
  fail "Kbuild ABI release is '$kbuild_abi_release'; expected '$expected_release'"
[[ $kbuild_abi_release == "$observed_release" ]] || \
  fail "Kbuild ABI release '$kbuild_abi_release' does not match uname '$observed_release'"

symvers=$kbuild_tree/Module.symvers
[[ -f $symvers && -r $symvers ]] || fail "missing or unreadable Module.symvers: $symvers"
[[ -s $symvers ]] || fail "Module.symvers is empty: $symvers"

[[ -f $manifest_file && -r $manifest_file ]] || \
  fail "missing or unreadable series manifest: $manifest_file"
in_live_target=false
expected_symvers_sha256=
symvers_hash_count=0
while IFS= read -r line || [[ -n $line ]]; do
  if [[ $line == '[live-target]' ]]; then
    in_live_target=true
  elif [[ $line == \[*\] ]]; then
    in_live_target=false
  elif [[ $in_live_target == true && $line == module_symvers_sha256=* ]]; then
    expected_symvers_sha256=${line#module_symvers_sha256=}
    ((symvers_hash_count += 1))
  fi
done < "$manifest_file"
[[ $symvers_hash_count -eq 1 ]] || \
  fail "series manifest must record exactly one live-target Module.symvers sha256"
[[ $expected_symvers_sha256 =~ ^[0-9a-f]{64}$ ]] || \
  fail "series manifest records an invalid Module.symvers sha256"
if ! read -r observed_symvers_sha256 _ < <(sha256sum -- "$symvers"); then
  fail "unable to hash Module.symvers: $symvers"
fi
[[ $observed_symvers_sha256 == "$expected_symvers_sha256" ]] || \
  fail "Module.symvers sha256 mismatch: observed '$observed_symvers_sha256'; expected '$expected_symvers_sha256'"

if [[ $fixture_mode == true ]]; then
  printf 'FIXTURE PASS: exact injected Ubuntu 7.0.0-30.30-generic ABI input\n'
else
  printf 'PASS: exact Ubuntu 7.0.0-30.30-generic ABI input\n'
fi
printf '  uname -r: %s\n' "$observed_release"
printf '  Kbuild tree: %s\n' "$kbuild_tree"
printf '  Kbuild kernelrelease target: %s\n' "$kbuild_target_release"
printf '  Kbuild ABI release: %s\n' "$kbuild_abi_release"
printf '  Module.symvers sha256: %s\n' "$observed_symvers_sha256"
