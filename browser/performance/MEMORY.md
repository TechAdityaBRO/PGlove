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

- Switching desktop CEF tabs marks the previous browser hidden and the selected
  one visible, allowing Chromium to throttle background rendering while keeping
  page state.
- On Android, inactive WebViews are paused when a different tab is selected, and
  all WebViews are paused when the activity leaves the foreground. Only the
  selected tab is resumed when the activity returns. Closing a tab removes its
  view hierarchy and destroys its WebView to release resources promptly.
- The upstream adblock-rust 0.14 engine contains non-thread-safe state, so its
  compiled instance must remain thread-local. A process-wide shared instance
  was rejected by Rust's Send/Sync checks and is not part of this optimization.

Paused hidden tabs still retain their renderer and page memory. Android's WebView
provider and Chromium decide when renderer memory can be reclaimed; PGlove does
not force-kill renderers or discard pages because that could lose form state and
unsaved work. Pausing reduces avoidable background activity, but this change
does not claim a fixed MiB reduction. Measure cold startup, one tab, and 5/10-tab
workloads before setting a numeric memory target.

Python is used only by the offline measurement helper; Bash is a thin launcher.
Neither language is placed in the browser's request or rendering hot path.
