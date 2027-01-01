# Dart support in PGlove

PGlove's Dart support has three distinct parts. This integration is deliberately
opt-in: web pages cannot invoke the local Dart SDK or run local Dart files.

## 1. Dart and Flutter web compatibility

PGlove embeds Chromium through CEF. Dart web applications compiled to JavaScript
or WebAssembly (WasmGC) run as ordinary web content in the Chromium renderer.
Flutter web uses its own build pipeline and can also target Wasm.

The pinned CEF distribution is Chromium 158. The CI smoke job compiles a small
Dart program to both JavaScript and Wasm and verifies that the expected output
files are generated. This checks the Dart toolchain outputs; it is not a
substitute for launching the packaged PGlove browser and opening a real Flutter
site on every supported platform.

## 2. Developer tools

The bundled `pglove-dart` helper uses an official Dart SDK already installed
on the user's machine. It provides:

| Command | Purpose |
| --- | --- |
| `pglove-dart doctor` | Check that Dart is available and print its version |
| `pglove-dart analyze <path>` | Run the Dart analyzer |
| `pglove-dart format <path>` | Format Dart source |
| `pglove-dart format-check <path>` | Check formatting without changing files |
| `pglove-dart run <file.dart>` | Run a local Dart entry file |
| `pglove-dart devtools` | Start Dart DevTools |

PGlove currently has no built-in source editor, so editor syntax highlighting and
breakpoint UI are not claimed. Use a Dart-aware editor for editing and source
debugging; PGlove provides the local SDK command bridge and can display web
debugging sessions through the browser's normal developer tools when enabled.

## 3. Native Dart runtime

Native Dart execution is supported through the separately installed official
Dart SDK. The helper starts the SDK as a child process only after a user invokes
a local command. It does not download an SDK, execute code from a website, expose
a local execution endpoint to web pages, or silently run project scripts.

Dart programs are not sandboxed merely because they use this helper. Run only
code you trust. Review dependencies before running `dart pub get` or a project.
The helper does not elevate privileges and does not provide an isolation
boundary.

## Build and test

The desktop CEF CMake build compiles and stages `pglove-dart` beside PGlove.
The helper itself has no third-party Rust dependencies:

```sh
cargo test --manifest-path browser/dart-tooling/Cargo.toml
cargo build --release --manifest-path browser/dart-tooling/Cargo.toml
```

The CI workflow also compiles `browser/dart/smoke.dart` to JavaScript and Wasm
using the stable Dart SDK.

## Platform notes

- Windows, Linux and macOS desktop builds stage the helper for the host platform.
- The Dart SDK must be installed separately and available on `PATH`.
- Android WebView does not include the desktop helper.
- A native Dart runtime is not embedded into Chromium; web Dart and native Dart
  are different execution targets.
