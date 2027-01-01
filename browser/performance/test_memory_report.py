import tempfile
import unittest
from pathlib import Path

from browser.performance.memory_report import memory_kib, process_tree, read_process_stat


class MemoryReportTests(unittest.TestCase):
    def test_process_stat_handles_spaces_and_parentheses_in_command(self):
        with tempfile.TemporaryDirectory() as directory:
            process = Path(directory) / "123"
            process.mkdir()
            (process / "stat").write_text("123 (PGlove (Renderer)) S 7 0 0\n")
            self.assertEqual(read_process_stat(process), (123, 7))

    def test_process_tree_includes_descendants(self):
        with tempfile.TemporaryDirectory() as directory:
            proc = Path(directory)
            for pid, ppid in ((10, 1), (11, 10), (12, 11), (20, 1)):
                entry = proc / str(pid)
                entry.mkdir()
                (entry / "stat").write_text(f"{pid} (proc) S {ppid} 0 0\n")
            self.assertEqual(process_tree(10, proc), [10, 11, 12])


    def test_process_tree_walks_large_tree_without_repeated_scans(self):
        with tempfile.TemporaryDirectory() as directory:
            proc = Path(directory)
            for pid in range(100, 201):
                parent = 99 if pid == 100 else pid - 1
                entry = proc / str(pid)
                entry.mkdir()
                (entry / "stat").write_text(f"{pid} (proc) S {parent} 0 0\\n")
            self.assertEqual(len(process_tree(100, proc)), 101)

    def test_missing_process_memory_is_not_reported_as_zero(self):
        with tempfile.TemporaryDirectory() as directory:
            proc = Path(directory)
            entry = proc / "42"
            entry.mkdir()
            self.assertEqual(memory_kib(42, proc), (None, None))

    def test_memory_uses_pss_and_rss(self):
        with tempfile.TemporaryDirectory() as directory:
            proc = Path(directory)
            entry = proc / "42"
            entry.mkdir()
            (entry / "smaps_rollup").write_text("Rss: 900 kB\nPss: 600 kB\n")
            (entry / "status").write_text("VmRSS: 900 kB\n")
            self.assertEqual(memory_kib(42, proc), (600, 900))


if __name__ == "__main__":
    unittest.main()
