#import <Cocoa/Cocoa.h>

#include "include/cef_app.h"
#include "include/cef_application_mac.h"
#include "include/wrapper/cef_library_loader.h"
#include "pglove_app.h"

@interface PGloveApplication : NSApplication <CefAppProtocol> {
 @private
  BOOL handlingSendEvent_;
}
@end

@implementation PGloveApplication
- (BOOL)isHandlingSendEvent {
  return handlingSendEvent_;
}
- (void)setHandlingSendEvent:(BOOL)value {
  handlingSendEvent_ = value;
}
- (void)sendEvent:(NSEvent*)event {
  CefScopedSendingEvent scoped_event;
  [super sendEvent:event];
}
@end

int main(int argc, char* argv[]) {
  // CEF must be loaded dynamically on macOS, including when sandboxing is used.
  CefScopedLibraryLoader library_loader;
  if (!library_loader.LoadInMain()) return 1;

  @autoreleasepool {
    CefMainArgs main_args(argc, argv);
    [PGloveApplication sharedApplication];

    CefSettings settings;
    settings.no_sandbox = false;
    settings.log_severity = LOGSEVERITY_WARNING;

    CefRefPtr<PGloveApp> app(new PGloveApp());
    if (!CefInitialize(main_args, settings, app, nullptr)) {
      return CefGetExitCode();
    }

    CefRunMessageLoop();
    CefShutdown();
  }
  return 0;
}
