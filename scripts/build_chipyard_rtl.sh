#!/usr/bin/env bash
set -euo pipefail

# Build Chipyard RTL for IA780iRocketConfig and collect outputs.
# Prereqs: Java 11+, sbt. Chipyard cloned under external/chipyard.

BASE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CY_DIR="${BASE_DIR}/external/chipyard"
OUT_DIR="${BASE_DIR}/output/rtl"

if [ ! -d "${CY_DIR}" ]; then
  echo "Chipyard not found at ${CY_DIR}. Run scripts/fetch_and_patch_sources.sh first." >&2
  exit 1
fi

## Ensure an sbt launcher is available via the bundled jar
if [ ! -x "${CY_DIR}/sbt" ]; then
  cat > "${CY_DIR}/sbt" <<'EOS'
#!/usr/bin/env bash
set -euo pipefail
HERE="$(cd "$(dirname "$0")" && pwd)"
exec java -Xms1G -Xmx4G -Xss256M -jar "$HERE/scripts/sbt-launch.jar" "$@"
EOS
  chmod +x "${CY_DIR}/sbt"
fi

echo "[chipyard] Emitting Verilog for IA780iRocketConfig"
PATH="${CY_DIR}:$PATH" make -C "${CY_DIR}" verilog CONFIG=IA780iRocketConfig

echo "[collect] Searching for emitted Verilog"
mkdir -p "${OUT_DIR}"

# Try common locations across Chipyard versions
found=
while IFS= read -r -d '' f; do
  found="$f"
  break
done < <(find "${CY_DIR}" -type f -name "*.v" \( -path "*/verilog/*" -o -path "*/generated-src/*" \) -print0 | sort -z)

if [ -z "${found:-}" ]; then
  echo "No Verilog found. Check Chipyard build logs for errors." >&2
  exit 2
fi

echo "[copy] Example RTL: $found"
cp -f "$found" "${OUT_DIR}/top.v"
echo "[done] RTL staged at ${OUT_DIR}/top.v"
echo "Update QSYS RTL: make -C relelase rv64-update RTL_FILE=${OUT_DIR}/top.v"
