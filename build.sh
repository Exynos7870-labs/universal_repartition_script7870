#!/bin/bash
# Build universal7870_pit_repartition_aroma.zip from this directory.
#
# Usage: ./build.sh [output.zip]
set -e

HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="${1:-$HERE/universal7870_pit_repartition_aroma.zip}"
STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT

# Prefer the in-tree clang llvm-strip, then the system one.
STRIP=""
for c in \
  "$HERE/../prebuilts/clang/host/linux-x86/clang-r596125/bin/llvm-strip" \
  /usr/bin/llvm-strip \
  /usr/bin/strip; do
  if [ -x "$c" ]; then STRIP="$c"; break; fi
done
if [ -z "$STRIP" ]; then
  echo "error: no strip tool found" >&2
  exit 1
fi

cp -a "$HERE/META-INF" "$STAGE/"
cp -a "$HERE/pit-tool" "$STAGE/pit-tool"
# Stock PIT seeds (reference layouts, never written to the device PIT by
# default). aroma-config pulls them out to /tmp/aroma with ziptotmp.
cp -a "$HERE/pitfiles" "$STAGE/pitfiles"

# Strip the arm64 binaries (debug info) before packaging. A cross llvm-strip
# handles the aarch64 objects; a host x86 strip cannot, so never fail the
# build over it (the checked-in binaries are already stripped anyway).
try_strip() {
  "$STRIP" "$1" 2>/dev/null || echo "warning: could not strip $1 (kept as-is)"
}
try_strip "$STAGE/META-INF/com/google/android/update-binary"
try_strip "$STAGE/pit-tool"

chmod 755 "$STAGE/META-INF/com/google/android/update-binary" \
          "$STAGE/META-INF/com/google/android/update-binary-installer" \
          "$STAGE/pit-tool"
chmod 644 "$STAGE/META-INF/com/google/android/updater-script" \
          "$STAGE/META-INF/com/google/android/aroma-config"
find "$STAGE/META-INF/com/google/android/aroma" -type f -exec chmod 644 {} +
find "$STAGE/pitfiles" -type f -exec chmod 644 {} +

rm -f "$OUT"
(cd "$STAGE" && zip -X -q -r "$OUT" META-INF pit-tool pitfiles)
echo "Built: $OUT"
ls -l "$OUT"
