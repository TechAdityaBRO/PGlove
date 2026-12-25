#pragma once
#include "include/cef_app.h"
#include "include/cef_browser_process_handler.h"

class PGloveApp final : public CefApp, public CefBrowserProcessHandler {
 public:
  CefRefPtr<CefBrowserProcessHandler> GetBrowserProcessHandler() override {
    return this;
  }
  void OnBeforeCommandLineProcessing(const CefString& process_type,\n                                     CefRefPtr<CefCommandLine> command_line) override;\n  void OnContextInitialized() override;
  CefRefPtr<CefClient> GetDefaultClient() override;
 private:
  IMPLEMENT_REFCOUNTING(PGloveApp);
};
