#!/bin/sh
# Smoke test: build the image, list employees through the real menu, exit cleanly, check non-root.
set -eu

IMG="${IMG:-ems:smoke}"

[ "${SKIP_BUILD:-0}" = "1" ] || docker build -t "$IMG" .

# menu 10 = display all employees, empty line = continue, 0 = exit
out="$(printf '10\n\n0\n' | timeout 30 docker run -i --rm "$IMG")"

printf '%s\n' "$out" | grep -q "John Doe"          || { echo "FAIL: sample employee not listed"; exit 1; }
printf '%s\n' "$out" | grep -q "Program finished." || { echo "FAIL: program did not exit cleanly"; exit 1; }

uid="$(docker run --rm --entrypoint id "$IMG" -u)"
[ "$uid" != "0" ] || { echo "FAIL: container runs as root"; exit 1; }

echo "PASS: smoke test (uid=$uid)"
