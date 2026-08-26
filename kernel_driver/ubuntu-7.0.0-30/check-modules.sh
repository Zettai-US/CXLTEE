#!/usr/bin/env bash
set -euo pipefail

script_dir=$(cd -- "$(dirname -- "$0")" && pwd -P)

artifact_root=$script_dir/out
pre_load=0
while (($#)); do
  case $1 in
    --artifact-root)
      [[ $# -ge 2 ]] || { printf 'FAIL: --artifact-root needs PATH\n' >&2; exit 2; }
      artifact_root=$2
      shift 2
      ;;
    --pre-load)
      pre_load=1
      shift
      ;;
    *)
      printf 'FAIL: usage: %s [--artifact-root PATH] [--pre-load]\n' "$0" >&2
      exit 2
      ;;
  esac
done

extra=()
((pre_load == 0)) || extra+=(--pre-load)

exec env -i \
  PATH=/usr/bin:/bin:/usr/sbin \
  LC_ALL=C \
  /usr/bin/python3 "$script_dir/tools/check_modules.py" \
  --artifact-root "$artifact_root" "${extra[@]}"
