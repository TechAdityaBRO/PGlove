const std = @import("std");

/// Returns true only for HTTP(S) URLs within the browser's accepted URL bound.
/// This keeps non-network schemes out of the request-filtering hot path.
export fn pglove_url_is_http(url: [*]const u8, len: usize) callconv(.c) bool {
    if (len < 7 or len > 16 * 1024) return false;

    const bytes = url[0..len];
    return startsWithIgnoreCase(bytes, "http://") or
        startsWithIgnoreCase(bytes, "https://");
}

fn startsWithIgnoreCase(value: []const u8, prefix: []const u8) bool {
    if (value.len < prefix.len) return false;
    for (prefix, 0..) |expected, index| {
        if (std.ascii.toLower(value[index]) != expected) return false;
    }
    return true;
}

test "accepts HTTP and HTTPS schemes case-insensitively" {
    const http = "http://example.com/";
    const https = "HTTPS://example.com/";
    try std.testing.expect(pglove_url_is_http(http.ptr, http.len));
    try std.testing.expect(pglove_url_is_http(https.ptr, https.len));
}

test "rejects internal and unsupported schemes" {
    const internal = "about:blank";
    const data = "data:text/plain,hello";
    const ftp = "ftp://example.com/";
    try std.testing.expect(!pglove_url_is_http(internal.ptr, internal.len));
    try std.testing.expect(!pglove_url_is_http(data.ptr, data.len));
    try std.testing.expect(!pglove_url_is_http(ftp.ptr, ftp.len));
}

test "rejects empty and oversized inputs" {
    const empty: [0]u8 = .{};
    const oversized = [_]u8{'a'} ** (16 * 1024 + 1);
    try std.testing.expect(!pglove_url_is_http(&empty, 0));
    try std.testing.expect(!pglove_url_is_http(&oversized, oversized.len));
}
