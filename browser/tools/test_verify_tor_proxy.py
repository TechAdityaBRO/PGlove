"""Unit tests for strict Tor SOCKS endpoint validation."""
import unittest

from browser.tools.verify_tor_proxy import parse_socks_endpoint


class SocksEndpointTests(unittest.TestCase):
    def test_accepts_loopback_ipv4_and_valid_port(self):
        self.assertEqual(parse_socks_endpoint("127.0.0.1:9050"), ("127.0.0.1", 9050))
        self.assertEqual(parse_socks_endpoint("127.0.0.1:1"), ("127.0.0.1", 1))
        self.assertEqual(parse_socks_endpoint("127.0.0.1:65535"), ("127.0.0.1", 65535))

    def test_rejects_non_loopback_and_non_ipv4_hosts(self):
        for endpoint in ("192.168.1.2:9050", "8.8.8.8:9050", "localhost:9050", "[::1]:9050"):
            with self.subTest(endpoint=endpoint):
                with self.assertRaises(ValueError):
                    parse_socks_endpoint(endpoint)

    def test_rejects_malformed_or_out_of_range_ports(self):
        for endpoint in ("127.0.0.1", "127.0.0.1:", "127.0.0.1:0", "127.0.0.1:65536", "127.0.0.1:abc", "127.0.0.1:９０５０"):
            with self.subTest(endpoint=endpoint):
                with self.assertRaises(ValueError):
                    parse_socks_endpoint(endpoint)


if __name__ == "__main__":
    unittest.main()
