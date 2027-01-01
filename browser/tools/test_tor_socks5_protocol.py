"""Protocol-level tests for PGlove's Tor SOCKS5 verifier.

These tests use a loopback fake SOCKS5 server; they do not claim to verify a
real Tor daemon or prove that operating-system traffic cannot bypass it.
"""
from __future__ import annotations

import socket
import threading
import unittest

from browser.tools.verify_tor_proxy import connect_via_socks5


def recv_exact(sock: socket.socket, size: int) -> bytes:
    data = bytearray()
    while len(data) < size:
        chunk = sock.recv(size - len(data))
        if not chunk:
            raise RuntimeError("client closed early")
        data.extend(chunk)
    return bytes(data)


class Socks5ProtocolTests(unittest.TestCase):
    def run_fake_proxy(self, method_reply: bytes, connect_reply: bytes | None):
        listener = socket.socket()
        listener.bind(("127.0.0.1", 0))
        listener.listen(1)
        listener.settimeout(3)
        host, port = listener.getsockname()
        observed = {}

        def serve():
            try:
                client, _ = listener.accept()
                with client:
                    client.settimeout(3)
                    observed["greeting"] = recv_exact(client, 3)
                    client.sendall(method_reply)
                    if method_reply == b"\x05\x00":
                        header = recv_exact(client, 4)
                        observed["request_header"] = header
                        if header[3] == 3:
                            length = recv_exact(client, 1)[0]
                            observed["destination"] = recv_exact(client, length)
                        elif header[3] == 1:
                            observed["destination"] = recv_exact(client, 4)
                        elif header[3] == 4:
                            observed["destination"] = recv_exact(client, 16)
                        observed["destination_port"] = recv_exact(client, 2)
                        if connect_reply is not None:
                            client.sendall(connect_reply)
            except Exception as exc:  # surfaced in the assertion thread result
                observed["server_error"] = repr(exc)
            finally:
                listener.close()

        thread = threading.Thread(target=serve, daemon=True)
        thread.start()
        return host, port, observed, thread

    def test_sends_hostname_as_domain_to_socks_proxy(self):
        host, port, observed, thread = self.run_fake_proxy(
            b"\x05\x00", b"\x05\x00\x00\x01\x7f\x00\x00\x01\x23\x45"
        )
        connection = connect_via_socks5(host, port, "check.torproject.org", 443)
        connection.close()
        thread.join(timeout=3)

        self.assertEqual(observed.get("greeting"), b"\x05\x01\x00")
        self.assertEqual(observed.get("request_header"), b"\x05\x01\x00\x03")
        self.assertEqual(observed.get("destination"), b"check.torproject.org")
        self.assertEqual(observed.get("destination_port"), b"\x01\xbb")
        self.assertNotIn("server_error", observed)

    def test_rejects_proxy_that_requires_authentication(self):
        host, port, observed, thread = self.run_fake_proxy(b"\x05\xff", None)
        with self.assertRaisesRegex(RuntimeError, "does not accept unauthenticated"):
            connect_via_socks5(host, port, "check.torproject.org", 443)
        thread.join(timeout=3)

    def test_rejects_invalid_reserved_reply_byte(self):
        host, port, observed, thread = self.run_fake_proxy(
            b"\x05\x00", b"\x05\x00\x01\x01\x7f\x00\x00\x01\x23\x45"
        )
        with self.assertRaisesRegex(RuntimeError, "invalid reply header"):
            connect_via_socks5(host, port, "check.torproject.org", 443)
        thread.join(timeout=3)

    def test_rejects_invalid_destination_port(self):
        with self.assertRaises(ValueError):
            connect_via_socks5("127.0.0.1", 9050, "example.org", 0)


if __name__ == "__main__":
    unittest.main()
