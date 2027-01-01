#include "navigation_policy.h"

#include <cassert>
#include <string>

int main() {
  using pglove::navigation::IsSafeTypedDestination;

  assert(IsSafeTypedDestination("https://example.com"));
  assert(IsSafeTypedDestination("HTTP://example.com"));
  assert(IsSafeTypedDestination("example search"));
  assert(IsSafeTypedDestination("about:blank"));

  assert(!IsSafeTypedDestination("javascript:alert(1)"));
  assert(!IsSafeTypedDestination("data:text/html,hello"));
  assert(!IsSafeTypedDestination("file:///etc/passwd"));
  assert(!IsSafeTypedDestination("vbscript:msgbox(1)"));
  assert(!IsSafeTypedDestination("chrome://settings"));
  assert(!IsSafeTypedDestination("about:config"));
  assert(!IsSafeTypedDestination("https://example.com\njavascript:alert(1)"));
  return 0;
}
