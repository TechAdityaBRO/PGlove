#include <windows.h>
#include "include/cef_app.h"
#include "include/cef_sandbox_win.h"
#include "pglove_app.h"

int APIENTRY wWinMain(HINSTANCE instance,
                      HINSTANCE previous_instance,
                      LPWSTR command_line,
                      int show_command) {
  (void)previous_instance;
  (void)command_line;
  (void)show_command;

  CefMainArgs main_args(instance);
  CefScopedSandboxInfo sandbox_info;

  // CEF dispatches renderer, GPU and utility subprocess work through this
  // executable. This must run before browser-process initialization.
  const int subprocess_exit = CefExecuteProcess(
      main_args, nullptr, sandbox_info.sandbox_info());
  if (subprocess_exit >= 0) return subprocess_exit;

  CefSettings settings;
  settings.no_sandbox = false;
  settings.log_severity = LOGSEVERITY_WARNING;

  CefRefPtr<PGloveApp> app(new PGloveApp());
  if (!CefInitialize(main_args, settings, app,
                     sandbox_info.sandbox_info())) {
    return CefGetExitCode();
  }

  CefRunMessageLoop();
  CefShutdown();
  return 0;
}
