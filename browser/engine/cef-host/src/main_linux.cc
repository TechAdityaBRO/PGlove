#include <X11/Xlib.h>

#include "include/cef_app.h"
#include "include/cef_command_line.h"
#include "include/base/cef_logging.h"
#include "pglove_app.h"

namespace {
int XErrorHandlerImpl(Display*, XErrorEvent* event) {
  LOG(WARNING) << "X11 error: type=" << event->type
               << " code=" << static_cast<int>(event->error_code)
               << " request=" << static_cast<int>(event->request_code);
  return 0;
}
int XIOErrorHandlerImpl(Display*) {
  LOG(WARNING) << "X11 I/O error received.";
  return 0;
}
}  // namespace

int main(int argc, char* argv[]) {
  CefMainArgs main_args(argc, argv);

  // Linux uses one executable for the browser and all Chromium subprocesses.
  const int subprocess_exit = CefExecuteProcess(main_args, nullptr, nullptr);
  if (subprocess_exit >= 0) return subprocess_exit;

  XSetErrorHandler(XErrorHandlerImpl);
  XSetIOErrorHandler(XIOErrorHandlerImpl);

  CefSettings settings;
  settings.no_sandbox = false;
  settings.log_severity = LOGSEVERITY_WARNING;

  CefRefPtr<PGloveApp> app(new PGloveApp());
  if (!CefInitialize(main_args, settings, app, nullptr)) {
    return CefGetExitCode();
  }

  CefRunMessageLoop();
  CefShutdown();
  return 0;
}
