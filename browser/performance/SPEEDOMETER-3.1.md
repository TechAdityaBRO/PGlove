# PGlove Speedometer 3.1 performance gate

## Goal

PGlove's initial performance target is a **median Speedometer 3.1 score of at least 42**. This is a target, not a measured result. Do not claim the target is met until results from the actual PGlove build have been recorded.

Benchmark: https://browserbench.org/Speedometer3.1/

## Required test environment

Record the exact machine model/CPU, RAM, OS build, PGlove version, CEF and Chromium versions, display scale, power mode, and whether the machine is on AC power. Keep these settings identical when comparing builds. Close unrelated high-load applications and avoid running concurrent benchmark instances.

## Run procedure

1. Build and launch the actual PGlove native CEF application. Do not substitute Chrome, Edge, a WebView, or a standalone Chromium binary.
2. Open the official Speedometer 3.1 page in PGlove.
3. Allow the page to finish loading and wait for the machine to become idle.
4. Run the benchmark at least five times in the same session, following the benchmark page's own run controls.
5. Record every completed score, not just the best result.
6. Use the median of the recorded runs. Discard a run only for a documented external interruption or benchmark error; rerun it and keep a note.
7. Repeat the full set after a browser/CEF change.

## Acceptance

- At least five valid runs from the same PGlove build and environment.
- Median score >= 42.
- No crash, hang, or visibly broken benchmark workload.
- Report all individual scores and the median.
- Compare only results from the same Speedometer version. Do not compare Speedometer 2.x and 3.1 scores as if they were interchangeable.

A score alone is not a complete browser quality measure. Also track cold/warm startup, memory with multiple tabs, CPU at idle, page compatibility, and security/sandbox status.

## Recording results

Use the helper to calculate the median and emit a JSON record:

```sh
python browser/performance/score.py --device "..." --os "..." --pglove-version "..." --cef-version "..." --runs 41.2 42.1 42.4 41.9 42.3
```

The helper reports whether the target is met. It does not run the benchmark or manufacture measurements. Only enter scores actually displayed by Speedometer 3.1 inside PGlove.
