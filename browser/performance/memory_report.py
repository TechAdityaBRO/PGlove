#!/usr/bin/env python3
"""Report PGlove's Linux process-tree memory from /proc (no third-party packages)."""
from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import sys


PROC = Path("/proc")


def read_process_stat(path: Path) -> tuple[int, int] | None:
    """Return (pid, parent_pid), handling spaces and parentheses in comm."""
    try:
        raw = (path / "stat").read_text(encoding="utf-8")
        close = raw.rfind(")")
        if close < 0:
            return None
        fields = raw[close + 2 :].split()
        return int(raw.name), int(fields[1])
    except (OSError, ValueError, IndexError):
        return None


def process_tree(root_pid: int, proc: Path = PROC) -> list[int]:
    parents: dict[int, int] = {}
    try:
        entries = list(proc.iterdir())
    except OSError as error:
        raise RuntimeError(f"cannot read {proc}: {error}") from error

    for entry in entries:
        if entry.name.isdigit():
            stat = read_process_stat(entry)
            if stat:
                pid, parent_pid = stat
                parents[pid] = parent_pid

    if root_pid not in parents:
        raise RuntimeError(f"PID {root_pid} is not visible under {proc}")

    selected = {root_pid}
    changed = True
    while changed:
        changed = False
        for pid, parent_pid in parents.items():
            if parent_pid in selected and pid not in selected:
                selected.add(pid)
                changed = True
    return sorted(selected)


def memory_kib(pid: int, proc: Path = PROC) -> tuple[int, int]:
    """Return (PSS KiB, RSS KiB), preferring smaps_rollup when available."""
    base = proc / str(pid)
    values: dict[str, int] = {}
    for filename in ("smaps_rollup", "status"):
        try:
            lines = (base / filename).read_text(encoding="utf-8").splitlines()
        except OSError:
            continue
        for line in lines:
            if line.startswith(("Pss:", "VmRSS:")):
                key, value, *_ = line.split()
                values[key.rstrip(":")] = int(value)
        if "Pss" in values and "VmRSS" in values:
            break
    rss = values.get("VmRSS", 0)
    pss = values.get("Pss", rss)
    return pss, rss


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pid", type=int, required=True, help="PGlove browser process PID")
    parser.add_argument("--json", action="store_true", help="emit machine-readable JSON")
    args = parser.parse_args()

    try:
        pids = process_tree(args.pid)
        rows = []
        for pid in pids:
            pss, rss = memory_kib(pid)
            rows.append({"pid": pid, "pss_kib": pss, "rss_kib": rss})
    except RuntimeError as error:
        print(f"memory report: {error}", file=sys.stderr)
        return 2

    total_pss = sum(row["pss_kib"] for row in rows)
    total_rss = sum(row["rss_kib"] for row in rows)
    report = {
        "root_pid": args.pid,
        "process_count": len(rows),
        "total_pss_kib": total_pss,
        "total_rss_kib": total_rss,
        "processes": rows,
        "note": "PSS is preferred to reduce shared-library double counting; RSS is also reported.",
    }
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print(f"PGlove process tree: {len(rows)} processes")
        print(f"Total PSS: {total_pss / 1024:.1f} MiB")
        print(f"Total RSS: {total_rss / 1024:.1f} MiB")
        print("Per-process PSS (MiB):")
        for row in rows:
            print(f"  {row['pid']}: {row['pss_kib'] / 1024:.1f}")
        print(report["note"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
