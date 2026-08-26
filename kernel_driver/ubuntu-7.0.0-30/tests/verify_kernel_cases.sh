#!/usr/bin/env bash
set -euo pipefail

script_dir=$(cd -- "$(dirname -- "$0")" && pwd)
preflight=$script_dir/../verify-kernel.sh

tmp_root=$(mktemp -d)
trap 'rm -rf "$tmp_root"' EXIT

fake_tree=$tmp_root/linux-headers-7.0.0-30-generic
canonical_symvers=/usr/src/linux-headers-7.0.0-30-generic/Module.symvers
expected_symvers_sha256=88ec24bc876cce4c2d7947424f964e5b2a76011801288209bd96539647bee4ba
mkdir -p "$fake_tree/include/config"

write_fixture() {
  local kbuild_base=$1
  local abi_release=$2
  local symvers_state=$3

  printf '%s\n' '.PHONY: kernelrelease' 'kernelrelease:' > "$fake_tree/Makefile"
  printf '\t@printf "%%s\\n" "%s"\n' "$kbuild_base" >> "$fake_tree/Makefile"
  printf '%s\n' "$abi_release" > "$fake_tree/include/config/kernel.release"
  if [[ $symvers_state == correct ]]; then
    cp -- "$canonical_symvers" "$fake_tree/Module.symvers"
  elif [[ $symvers_state == wrong ]]; then
    printf '0xdeadbeef\tfake_symbol\tvmlinux\tEXPORT_SYMBOL\n' > "$fake_tree/Module.symvers"
  else
    : > "$fake_tree/Module.symvers"
  fi
}

common_env=(
  "KERNEL_DRIVER_UNAME_R=7.0.0-30-generic"
  "KERNEL_DRIVER_VERSION_SIGNATURE=Ubuntu 7.0.0-30.30-generic 7.0.12"
  "KERNEL_DRIVER_KBUILD_TREE=$fake_tree"
)

assert_pass() {
  local name=$1
  shift
  local output
  if ! output=$(env "${common_env[@]}" "$@" "$preflight" --fixture-mode 2>&1); then
    printf 'FAIL: %s unexpectedly rejected\n%s\n' "$name" "$output" >&2
    exit 1
  fi
  grep -Fq 'FIXTURE PASS: exact injected Ubuntu 7.0.0-30.30-generic ABI input' <<<"$output" || {
    printf 'FAIL: %s did not print the required FIXTURE PASS marker\n%s\n' "$name" "$output" >&2
    exit 1
  }
  if grep -Fq 'PASS: exact Ubuntu 7.0.0-30.30-generic ABI input' <<<"$output"; then
    printf 'FAIL: %s printed the live PASS marker in fixture mode\n%s\n' "$name" "$output" >&2
    exit 1
  fi
  grep -Fq 'Kbuild kernelrelease target: 7.0.12' <<<"$output" || {
    printf 'FAIL: %s did not report the Kbuild kernelrelease target\n%s\n' "$name" "$output" >&2
    exit 1
  }
  grep -Fq 'Kbuild ABI release: 7.0.0-30-generic' <<<"$output" || {
    printf 'FAIL: %s did not report the Kbuild ABI release\n%s\n' "$name" "$output" >&2
    exit 1
  }
  grep -Fq "Module.symvers sha256: $expected_symvers_sha256" <<<"$output" || {
    printf 'FAIL: %s did not report the exact Module.symvers sha256\n%s\n' "$name" "$output" >&2
    exit 1
  }
}

assert_fixture_reject() {
  local name=$1
  local diagnostic=$2
  shift
  shift
  local output
  if output=$(env "${common_env[@]}" "$@" "$preflight" --fixture-mode 2>&1); then
    printf 'FAIL: %s unexpectedly passed\n%s\n' "$name" "$output" >&2
    exit 1
  fi
  grep -Fq "$diagnostic" <<<"$output" || {
    printf 'FAIL: %s did not print expected diagnostic: %s\n%s\n' \
      "$name" "$diagnostic" "$output" >&2
    exit 1
  }
}

assert_live_override_reject() {
  local name=$1
  local diagnostic=$2
  shift
  shift
  local output
  if output=$(env "$@" "$preflight" 2>&1); then
    printf 'FAIL: %s unexpectedly passed in live mode\n%s\n' "$name" "$output" >&2
    exit 1
  fi
  grep -Fq "$diagnostic" <<<"$output" || {
    printf 'FAIL: %s did not print expected diagnostic: %s\n%s\n' \
      "$name" "$diagnostic" "$output" >&2
    exit 1
  }
}

write_fixture 7.0.12 7.0.0-30-generic correct
assert_pass 'valid injected ABI and Kbuild inputs'

assert_fixture_reject 'wrong release 6.18.0-rc5' \
  "uname -r is '6.18.0-rc5'; expected '7.0.0-30-generic'" \
  KERNEL_DRIVER_UNAME_R=6.18.0-rc5
assert_fixture_reject 'wrong release 6.17.0-1008-intel' \
  "uname -r is '6.17.0-1008-intel'; expected '7.0.0-30-generic'" \
  KERNEL_DRIVER_UNAME_R=6.17.0-1008-intel
assert_fixture_reject 'wrong Ubuntu version signature' \
  "version signature is 'Ubuntu 7.0.0-30.29-generic 7.0.12'; expected 'Ubuntu 7.0.0-30.30-generic 7.0.12'" \
  'KERNEL_DRIVER_VERSION_SIGNATURE=Ubuntu 7.0.0-30.29-generic 7.0.12'

write_fixture 7.0.11 7.0.0-30-generic correct
assert_fixture_reject 'wrong Kbuild kernelrelease target' \
  "Kbuild kernelrelease target is '7.0.11'; expected '7.0.12'"

write_fixture 7.0.12 6.18.0-rc5 correct
assert_fixture_reject 'wrong Kbuild ABI release file' \
  "Kbuild ABI release is '6.18.0-rc5'; expected '7.0.0-30-generic'"

write_fixture 7.0.12 7.0.0-30-generic correct
assert_fixture_reject 'missing Kbuild tree' \
  "Kbuild tree does not exist: $tmp_root/does-not-exist" \
  KERNEL_DRIVER_KBUILD_TREE="$tmp_root/does-not-exist"

write_fixture 7.0.12 7.0.0-30-generic empty
assert_fixture_reject 'empty Module.symvers' \
  "Module.symvers is empty: $fake_tree/Module.symvers"

write_fixture 7.0.12 7.0.0-30-generic wrong
assert_fixture_reject 'wrong nonempty Module.symvers' \
  'Module.symvers sha256 mismatch'

assert_live_override_reject 'live uname override' \
  'live mode rejects KERNEL_DRIVER_UNAME_R; use --fixture-mode' \
  KERNEL_DRIVER_UNAME_R=6.18.0-rc5
assert_live_override_reject 'live signature override' \
  'live mode rejects KERNEL_DRIVER_VERSION_SIGNATURE; use --fixture-mode' \
  KERNEL_DRIVER_VERSION_SIGNATURE='Ubuntu 7.0.0-30.29-generic 7.0.12'
assert_live_override_reject 'live Kbuild tree override' \
  'live mode rejects KERNEL_DRIVER_KBUILD_TREE; use --fixture-mode' \
  KERNEL_DRIVER_KBUILD_TREE="$tmp_root/does-not-exist"

marker=$tmp_root/kbuild-output-marker
malicious_kbuild_output=$(printf '%s' '$' '(shell touch ' "$marker" ')')
live_output=$(env "KBUILD_OUTPUT=$malicious_kbuild_output" "$preflight" 2>&1) || {
  printf 'FAIL: live installed-header preflight rejected\n%s\n' "$live_output" >&2
  exit 1
}
if [[ -e $marker ]]; then
  printf 'FAIL: live Kbuild query executed injected KBUILD_OUTPUT shell\n%s\n' "$live_output" >&2
  exit 1
fi
grep -Fq 'PASS: exact Ubuntu 7.0.0-30.30-generic ABI input' <<<"$live_output" || {
  printf 'FAIL: live preflight did not print the required PASS marker\n%s\n' "$live_output" >&2
  exit 1
}
grep -Fq 'Kbuild kernelrelease target: 7.0.12' <<<"$live_output" || {
  printf 'FAIL: live preflight did not report the Kbuild kernelrelease target\n%s\n' "$live_output" >&2
  exit 1
}
grep -Fq 'Kbuild ABI release: 7.0.0-30-generic' <<<"$live_output" || {
  printf 'FAIL: live preflight did not report the Kbuild ABI release\n%s\n' "$live_output" >&2
  exit 1
}
grep -Fq "Module.symvers sha256: $expected_symvers_sha256" <<<"$live_output" || {
  printf 'FAIL: live preflight did not report the exact Module.symvers sha256\n%s\n' "$live_output" >&2
  exit 1
}

printf 'PASS: verify-kernel negative and live-positive tests\n'
