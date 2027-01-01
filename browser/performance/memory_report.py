#!/usr/bin/env python3
"""Report PGlove's Linux process-tree memory from /proc (no third-party packages)."""
from __future__ import annotations

import argparse
import json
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
        return int(path.name), int(fields[1])
    except (OSError, ValueError, IndexError):
        return None


def process_tree(root_pid: int, proc: Path = PROC) -> list[int]:
    if root_pid <= 0:
        raise RuntimeError("PID must be a positive integer")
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

    # Build an adjacency list once; avoid repeatedly scanning every process
    # while walking large Chromium process trees.
    children: dict[int, list[int]] = {}
    for pid, parent_pid in parents.items():
        children.setdefault(parent_pid, []).append(pid)

    selected: set[int] = set()
    pending = [root_pid]
    while pending:
        pid = pending.pop()
        if pid in selected:
            continue
        selected.add(pid)
        pending.extend(children.get(pid, ()))
    return sorted(selected)


def memory_kib(pid: int, proc: Path = PROC) -> tuple[int | None, int | None]:
    """Return (PSS KiB, RSS KiB); None values mean the process vanished or is unreadable."""
    base = proc / str(pid)
    values: dict[str, int] = {}
    for filename in ("smaps_rollup", "status"):
        try:
            lines = (base / filename).read_text(encoding="utf-8").splitlines()
        except OSError:
            continue
        for line in lines:
            if line.startswith(("Pss:", "VmRSS:")):
                fields = line.split()
                if len(fields) < 2:
                    continue
                try:
                    values[fields[0].rstrip(":")] = int(fields[1])
                except ValueError:
                    # /proc can change while it is being sampled. Ignore a
                    # malformed metric rather than aborting the whole report.
                    continue
        if "Pss" in values and "VmRSS" in values:
            break
    rss = values.get("VmRSS")
    pss = values.get("Pss", rss)
    if pss is None and rss is None:
        return None, None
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

    known_pss = [row["pss_kib"] for row in rows if row["pss_kib"] is not None]
    known_rss = [row["rss_kib"] for row in rows if row["rss_kib"] is not None]
    missing = [row["pid"] for row in rows if row["pss_kib"] is None and row["rss_kib"] is None]
    total_pss = sum(known_pss)
    total_rss = sum(known_rss)
    report = {
        "root_pid": args.pid,
        "process_count": len(rows),
        "measured_process_count": len(rows) - len(missing),
        "unmeasured_pids": missing,
        "partial": bool(missing),
        "total_pss_kib": total_pss,
        "total_rss_kib": total_rss,
        "processes": rows,
        "note": "PSS is preferred to reduce shared-library double counting; totals are partial when a process exits or /proc denies access during sampling.",
    }
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print(f"PGlove process tree: {len(rows)} processes")
        print(f"Measured processes: {report['measured_process_count']}")
        print(f"Total PSS: {total_pss / 1024:.1f} MiB")
        print(f"Total RSS: {total_rss / 1024:.1f} MiB")
        if missing:
            print("Warning: incomplete sample; unavailable PIDs: " + ", ".join(map(str, missing)))
        print("Per-process PSS (MiB):")
        for row in rows:
            value = row["pss_kib"]
            display = "unavailable" if value is None else f"{value / 1024:.1f}"
            print(f"  {row['pid']}: {display}")
        print(report["note"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
