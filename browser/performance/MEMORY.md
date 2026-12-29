# PGlove memory profiling

PGlove uses CEF/Chromium, so total memory includes the browser process and its
renderer, GPU, utility and network subprocesses. Measuring only the launcher
PID substantially understates actual usage.

## Linux snapshot

Find the main PGlove PID, then run:

```bash
pgrep -a -x PGlove
browser/scripts/measure-memory.sh <PID>
browser/scripts/measure-memory.sh <PID> --json
```

The report walks the process tree and reads `/proc/<pid>/smaps_rollup` when
available. PSS is the preferred aggregate because it apportions shared pages;
RSS is also shown for comparison. Run the same workload on the same machine
before and after a change (same pages, same number of tabs, same idle wait).

## What this optimization changes

- Switching tabs marks the previous CEF browser hidden and the selected one
  visible. This allows Chromium to throttle background rendering/work while
  preserving tab state.
- The upstream adblock-rust 0.14 engine contains non-thread-safe state, so its
  compiled instance must remain thread-local. A process-wide shared instance
  was rejected by Rust's Send/Sync checks and is not part of this optimization.

Hidden tabs still retain their renderer and page memory. This change does not
claim to unload tabs or guarantee a fixed MiB reduction. Measure cold startup,
one tab, and 5/10-tab workloads before setting a numeric memory target.

Python is used only by the offline measurement helper; Bash is a thin launcher.
Neither language is placed in the browser's request or rendering hot path.
