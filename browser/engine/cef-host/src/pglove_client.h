#pragma once
#include "include/cef_client.h"
#include "include/cef_display_handler.h"

class PGloveClient final : public CefClient, public CefDisplayHandler {
 public:
  CefRefPtr<CefDisplayHandler> GetDisplayHandler() override {
    return this;
  }
  void OnTitleChange(CefRefPtr<CefBrowser> browser,
                     const CefString& title) override;
 private:
  IMPLEMENT_REFCOUNTING(PGloveClient);
};
