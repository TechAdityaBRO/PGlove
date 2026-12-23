#!/usr/bin/env python3
"""Summarize real Speedometer 3.1 runs; never launches or fabricates a benchmark."""
from __future__ import annotations

import argparse
import json
import statistics
import sys


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--device", required=True)
    parser.add_argument("--os", required=True)
    parser.add_argument("--pglove-version", required=True)
    parser.add_argument("--cef-version", required=True)
    parser.add_argument("--runs", type=float, nargs="+", required=True)
    parser.add_argument("--target", type=float, default=42.0)
    args = parser.parse_args()

    if len(args.runs) < 5:
        parser.error("at least five completed runs are required")
    if any(value <= 0 for value in args.runs):
        parser.error("scores must be positive numbers")

    median = statistics.median(args.runs)
    report = {
        "benchmark": "Speedometer 3.1",
        "device": args.device,
        "os": args.os,
        "pglove_version": args.pglove_version,
        "cef_version": args.cef_version,
        "runs": args.runs,
        "median": median,
        "target": args.target,
        "target_met": median >= args.target,
        "measurement_status": "user-recorded; not independently verified",
    }
    print(json.dumps(report, indent=2))
    return 0 if median >= args.target else 1


if __name__ == "__main__":
    sys.exit(main())
