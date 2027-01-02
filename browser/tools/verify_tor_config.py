#!/usr/bin/env python3
"""Static guard for PGlove's desktop Tor command-line configuration.

This verifies that expected protections remain wired into the CEF host. It is
not a network leak test; real-daemon packet-capture testing is still required.
"""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "browser/engine/cef-host/src/pglove_app.cc"

REQUIRED = (
    "bool IsLoopbackTorSocksEndpoint(const std::string& endpoint)",
    'return value > 0 && value <= 65535;',
    'endpoint = "127.0.0.1:1";',
    'AppendSwitchWithValue("proxy-server", "socks5://" + endpoint)',
    'AppendSwitchWithValue("proxy-bypass-list", "<-loopback>")',
    '"MAP * ~NOTFOUND, EXCLUDE 127.0.0.1"',
    'AppendSwitch("dns-prefetch-disable")',
    'AppendSwitch("disable-async-dns")',
    'AppendSwitchWithValue("disable-features", "DnsOverHttps")',
    'AppendSwitch("disable-background-networking")',
    'AppendSwitch("disable-quic")',
    '"webrtc-ip-handling-policy", "disable_non_proxied_udp"',
    '"PGlove — SOCKS5 proxy (Tor unverified)"',
    'AppendSwitch("force-webrtc-ip-handling-policy")',
)

def main() -> int:
    source = SOURCE.read_text(encoding="utf-8")
    missing = [item for item in REQUIRED if item not in source]
    if missing:
        print("Tor configuration is missing required protections:", file=sys.stderr)
        for item in missing:
            print(f"  - {item}", file=sys.stderr)
        return 1
    if "Tor via SOCKS5" in source:
        print("Misleading verified-Tor UI label found.", file=sys.stderr)
        return 1
    if "direct://" in source.lower():
        print("Unexpected explicit DIRECT proxy fallback found.", file=sys.stderr)
        return 1
    print("Tor source configuration guard passed (static check only).")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
