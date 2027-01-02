#include "navigation_policy.h"

#include <cassert>
#include <string>

int main() {
  using pglove::navigation::IsSafeTypedDestination;
  using pglove::navigation::NormalizeWebDestination;

  assert(IsSafeTypedDestination("https://example.com"));
  assert(IsSafeTypedDestination("HTTP://example.com"));
  assert(IsSafeTypedDestination("example search"));
  assert(IsSafeTypedDestination("about:blank"));

  assert(NormalizeWebDestination("https://example.com/path") ==
         "https://example.com/path");
  assert(NormalizeWebDestination("HTTP://example.com") ==
         "HTTP://example.com");
  assert(NormalizeWebDestination("example.com/path") ==
         "https://example.com/path");
  assert(NormalizeWebDestination("about:blank") == "about:blank");
  assert(NormalizeWebDestination("search terms").empty());

  assert(!IsSafeTypedDestination("javascript:alert(1)"));
  assert(!IsSafeTypedDestination("data:text/html,hello"));
  assert(!IsSafeTypedDestination("file:///etc/passwd"));
  assert(!IsSafeTypedDestination("vbscript:msgbox(1)"));
  assert(!IsSafeTypedDestination("chrome://settings"));
  assert(!IsSafeTypedDestination("about:config"));
  assert(!IsSafeTypedDestination("https://example.com\njavascript:alert(1)"));
  return 0;
}
