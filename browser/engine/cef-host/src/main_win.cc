#include <windows.h>

#include "include/cef_app.h"
#include "include/cef_sandbox_win.h"
#include "include/cef_version_info.h"
#include "pglove_app.h"

namespace {
int RunMain(HINSTANCE instance, LPWSTR command_line, int show_command,
            void* sandbox_info) {
  (void)command_line;
  (void)show_command;

  CefMainArgs main_args(instance);

  // Dispatch renderer, GPU and utility subprocess work before initializing
  // the browser process. The sandbox bootstrap supplies sandbox_info.
  const int subprocess_exit =
      CefExecuteProcess(main_args, nullptr, sandbox_info);
  if (subprocess_exit >= 0) return subprocess_exit;

  CefSettings settings;
  settings.no_sandbox = false;
  settings.log_severity = LOGSEVERITY_WARNING;

  CefRefPtr<PGloveApp> app(new PGloveApp());
  if (!CefInitialize(main_args, settings, app, sandbox_info)) {
    return CefGetExitCode();
  }

  CefRunMessageLoop();
  CefShutdown();
  return 0;
}
}  // namespace

// Exported entry point called by CEF's bootstrap.exe. The bootstrap process
// provides the sandbox information and starts the matching PGlove.dll.
CEF_BOOTSTRAP_EXPORT int RunWinMain(HINSTANCE instance, LPWSTR command_line,
                                    int show_command, void* sandbox_info,
                                    cef_version_info_t* version_info) {
  (void)version_info;
  return RunMain(instance, command_line, show_command, sandbox_info);
}
