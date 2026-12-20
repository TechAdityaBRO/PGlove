#import <Cocoa/Cocoa.h>

#include "include/cef_app.h"
#include "include/cef_application_mac.h"
#include "include/wrapper/cef_helpers.h"
#include "include/wrapper/cef_library_loader.h"
#include "pglove_app.h"

@interface PGloveApplication : NSApplication <CefAppProtocol> {
 @private
  BOOL handlingSendEvent_;
}
@end

@implementation PGloveApplication
- (BOOL)isHandlingSendEvent { return handlingSendEvent_; }
- (void)setHandlingSendEvent:(BOOL)value { handlingSendEvent_ = value; }
- (void)sendEvent:(NSEvent*)event {
  CefScopedSendingEvent scoped_event;
  [super sendEvent:event];
}
- (void)terminate:(id)sender {
  // Close browser windows through their CEF delegates so browser shutdown
  // completes before CefShutdown is called.
  NSArray* windows = [NSArray arrayWithArray:[NSApp windows]];
  if ([windows count] == 0) {
    CefQuitMessageLoop();
    return;
  }
  for (NSWindow* window in windows) {
    [window performClose:sender];
  }
}
@end

int main(int argc, char* argv[]) {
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
