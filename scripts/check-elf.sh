#!/usr/bin/env bash
#
# Verify that a build artifact really targets Linux (ELF) and not Windows (PE).
#
# Usage: ./scripts/check-elf.sh [path/to/binary]
#        Defaults to build/debug/bin/app

set -euo pipefail

artifact="${1:-build/debug/bin/app}"

if [[ ! -f "$artifact" ]]; then
    echo "ERROR: '$artifact' not found - build it first (make build)" >&2
    exit 1
fi

header="$(file -b "$artifact")"

echo "artifact : $artifact"
echo "file(1)  : $header"
echo

if grep -qE 'ELF .*for GNU/Linux|ELF .*LSB' <<<"$header"; then
    echo "RESULT   : OK - native Linux ELF binary, safe to deploy to a Linux host"
    exit 0
fi

echo "RESULT   : FAIL - this is not a Linux ELF binary" >&2
if grep -qi 'PE32' <<<"$header"; then
    echo "           Detected a Windows PE executable (MinGW/MSVC output)." >&2
    echo "           It will NOT run on Linux - rebuild inside WSL with gcc." >&2
fi
exit 1