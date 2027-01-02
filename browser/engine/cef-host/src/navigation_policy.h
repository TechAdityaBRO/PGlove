#pragma once

#include <string>

namespace pglove::navigation {

// Validate a destination typed into PGlove's address field. Search text is
// allowed; explicit URI schemes are restricted to web URLs and about:blank.
inline bool IsSafeTypedDestination(const std::string& value) {
  for (unsigned char c : value) {
    if (c < 0x20 || c == 0x7f) return false;
  }

  const auto separator = value.find("://");
  if (separator != std::string::npos) {
    std::string scheme = value.substr(0, separator);
    for (char& c : scheme) {
      if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return scheme == "http" || scheme == "https";
  }

  std::string lowered = value;
  for (char& c : lowered) {
    if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
  }
  if (lowered.rfind("about:", 0) == 0) return lowered == "about:blank";

  constexpr const char* kBlockedSchemes[] = {
      "javascript:", "data:", "file:", "vbscript:", "chrome:", "devtools:"};
  for (const char* scheme : kBlockedSchemes) {
    if (lowered.rfind(scheme, 0) == 0) return false;
  }
  return true;
}

 
// Convert a validated address-bar value into a navigable web destination.
// Search text is intentionally left to the caller's search handling.
inline std::string NormalizeWebDestination(const std::string& value) {
  if (!IsSafeTypedDestination(value)) return {};
  if (value == "about:blank" || value.find("://") != std::string::npos) {
    return value;
  }
  if (value.find(' ') == std::string::npos &&
      value.find('.') != std::string::npos) {
    return "https://" + value;
  }
  return {};
}

}  // namespace pglove::navigation
