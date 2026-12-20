using System;
using System.IO;
using System.Linq;

namespace PGlove.EngineCheck;

internal static class Program
{
    private static int Main(string[] args)
    {
        if (!OperatingSystem.IsWindows())
        {
            Console.Error.WriteLine("This diagnostic helper is for Windows builds.");
            return 2;
        }

        var root = args.Length > 0 ? args[0] : Environment.GetEnvironmentVariable("PGLOVE_CEF_DIR");
        if (string.IsNullOrWhiteSpace(root) || !Directory.Exists(root))
        {
            Console.Error.WriteLine("Usage: PGlove.EngineCheck.exe <cef-runtime-directory>");
            return 2;
        }

        string[] required =
        [
            "libcef.dll", "chrome_elf.dll", "icudtl.dat", "libEGL.dll",
            "libGLESv2.dll", "snapshot_blob.bin", "v8_context_snapshot.bin",
            "PGloveSubprocess.exe"
        ];

        var missing = required
            .Select(file => Path.Combine(root, file))
            .Where(path => !File.Exists(path))
            .ToArray();

        if (missing.Length != 0)
        {
            Console.Error.WriteLine($"CEF runtime incomplete: {missing.Length} missing file(s).");
            foreach (var file in missing) Console.Error.WriteLine($"  - {file}");
            return 1;
        }

        Console.WriteLine($"CEF runtime file checklist passed: {Path.GetFullPath(root)}");
        Console.WriteLine("File presence is not a substitute for launching and testing the browser.");
        return 0;
    }
}
