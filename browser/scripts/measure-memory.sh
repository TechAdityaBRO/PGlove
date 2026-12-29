#!/usr/bin/env bash
set -euo pipefail

if [[ $# -lt 1 || $# -gt 2 ]]; then
  echo "Usage: $0 <pglove-browser-pid> [--json]" >&2
  exit 2
fi

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
if [[ "${2:-}" == "--json" ]]; then
  exec python3 "${ROOT}/browser/performance/memory_report.py" --pid "$1" --json
fi
exec python3 "${ROOT}/browser/performance/memory_report.py" --pid "$1"
