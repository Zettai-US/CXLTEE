#!/bin/sh
set -eu
task_evidence_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
task_repo_dir=$(CDPATH= cd -- "$task_evidence_dir/../../../.." && pwd)
task_binary=$(mktemp /tmp/cxltee-gpu-policy-replay.XXXXXX)
trap 'rm -f -- "$task_binary"' EXIT HUP INT TERM
cd -- "$task_repo_dir"
cc -std=c11 -O1 -g -Wall -Wextra -Werror \
    -fsanitize=address,undefined -fno-omit-frame-pointer \
    -Ifirmware/gpu_verifier/include \
    -Ifirmware/gpu_verifier/third_party/BearSSL/inc \
    -Ifirmware/runtime -I"$task_evidence_dir" \
    "$task_evidence_dir/verify.c" \
    firmware/gpu_verifier/src/gv_reader.c \
    firmware/gpu_verifier/src/gv_report.c \
    firmware/gpu_verifier/src/gv_settings.c \
    firmware/gpu_verifier/src/gv_status.c \
    firmware/gpu_verifier/src/gv_opaque.c \
    firmware/gpu_verifier/src/gv_rim.c \
    firmware/gpu_verifier/src/gv_crypto.c \
    firmware/gpu_verifier/src/gv_x509.c \
    firmware/gpu_verifier/src/gv_verify.c \
    firmware/runtime/gpu_profile.c \
    firmware/runtime/generated/cxltee_gpu_profile.c \
    firmware/gpu_verifier/third_party/BearSSL/build/libbearssl.a \
    -o "$task_binary"
ASAN_OPTIONS=detect_leaks=0 "$task_binary"
