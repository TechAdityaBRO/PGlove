#!/usr/bin/env python3
"""Verify that a local SOCKS5 endpoint reaches the Tor network.

This intentionally checks a Tor Project endpoint through the supplied proxy;
it does not make requests directly and never treats a generic SOCKS proxy as Tor.
"""
from __future__ import annotations

import argparse
import http.client
import ipaddress
import json
import socket
import ssl


def read_exact(sock: socket.socket, size: int) -> bytes:
    chunks = bytearray()
    while len(chunks) < size:
        chunk = sock.recv(size - len(chunks))
        if not chunk:
            raise RuntimeError("SOCKS5 proxy closed the connection unexpectedly")
        chunks.extend(chunk)
    return bytes(chunks)


def connect_via_socks5(host: str, port: int, target: str, target_port: int) -> socket.socket:
    address = ipaddress.ip_address(host)
    if not isinstance(address, ipaddress.IPv4Address) or not address.is_loopback:
        raise ValueError("Refusing to connect to a non-loopback IPv4 SOCKS5 endpoint")
    if not target or not 1 <= target_port <= 65535:
        raise ValueError("SOCKS5 destination must have a hostname and valid TCP port")

    sock = socket.create_connection((host, port), timeout=15)
    sock.settimeout(20)
    try:
        sock.sendall(b"\x05\x01\x00")
        if read_exact(sock, 2) != b"\x05\x00":
            raise RuntimeError("SOCKS5 proxy does not accept unauthenticated local connections")

        encoded_host = target.encode("idna")
        if len(encoded_host) > 255:
            raise ValueError("Target hostname is too long")
        request = (
            b"\x05\x01\x00\x03"
            + bytes([len(encoded_host)])
            + encoded_host
            + target_port.to_bytes(2, "big")
        )
        sock.sendall(request)
        reply = read_exact(sock, 4)
        if reply[0] != 5 or reply[2] != 0:
            raise RuntimeError("SOCKS5 proxy returned an invalid reply header")
        if reply[1] != 0:
            raise RuntimeError(f"SOCKS5 CONNECT failed with reply code {reply[1]}")
        if reply[3] == 1:
            read_exact(sock, 4)
        elif reply[3] == 3:
            read_exact(sock, read_exact(sock, 1)[0])
        elif reply[3] == 4:
            read_exact(sock, 16)
        else:
            raise RuntimeError("SOCKS5 proxy returned an unknown address type")
        read_exact(sock, 2)
        return sock
    except Exception:
        sock.close()
        raise


def parse_socks_endpoint(value: str) -> tuple[str, int]:
    """Accept only a loopback IPv4 SOCKS5 listener and a valid TCP port."""
    host, separator, port_text = value.rpartition(":")
    if not separator or not host or not port_text.isascii() or not port_text.isdigit():
        raise ValueError("SOCKS5 endpoint must be HOST:PORT")
    try:
        address = ipaddress.ip_address(host)
    except ValueError as exc:
        raise ValueError("SOCKS5 host must be a loopback IPv4 address") from exc
    if not isinstance(address, ipaddress.IPv4Address) or not address.is_loopback:
        raise ValueError("SOCKS5 host must be a loopback IPv4 address")
    port = int(port_text)
    if not 1 <= port <= 65535:
        raise ValueError("SOCKS5 port must be between 1 and 65535")
    return str(address), port


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Check that PGlove's local SOCKS5 endpoint exits through Tor."
    )
    parser.add_argument("--socks", default="127.0.0.1:9050", help="loopback SOCKS5 endpoint")
    args = parser.parse_args()
    try:
        host, port = parse_socks_endpoint(args.socks)
    except ValueError as exc:
        parser.error(str(exc))

    raw = connect_via_socks5(host, port, "check.torproject.org", 443)
    context = ssl.create_default_context()
    tls = context.wrap_socket(raw, server_hostname="check.torproject.org")
    connection = http.client.HTTPSConnection("check.torproject.org", timeout=20, context=context)
    connection.sock = tls
    try:
        connection.request("GET", "/api/ip", headers={"Host": "check.torproject.org", "Connection": "close"})
        response = connection.getresponse()
        body = response.read()
        if response.status != 200:
            raise RuntimeError(f"Tor check endpoint returned HTTP {response.status}")
        result = json.loads(body)
        if result.get("IsTor") is not True:
            raise RuntimeError("The SOCKS5 endpoint did not exit through the Tor network")
        print(f"Tor routing verified. Exit IP: {result.get('IP', 'not provided')}")
        return 0
    finally:
        connection.close()


if __name__ == "__main__":
    raise SystemExit(main())
