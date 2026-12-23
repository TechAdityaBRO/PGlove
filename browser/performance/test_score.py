import json
import subprocess
import sys
import unittest
from pathlib import Path

SCRIPT = Path(__file__).with_name("score.py")


class SpeedometerReportTests(unittest.TestCase):
    def run_report(self, *args):
        return subprocess.run(
            [sys.executable, str(SCRIPT), "--device", "test machine",
             "--os", "test OS", "--pglove-version", "dev",
             "--cef-version", "158.0.7", *args],
            text=True, capture_output=True,
        )

    def test_reports_median_and_target_success(self):
        result = self.run_report("--runs", "41", "42", "43", "44", "45")
        self.assertEqual(result.returncode, 0, result.stderr)
        report = json.loads(result.stdout)
        self.assertEqual(report["median"], 43)
        self.assertTrue(report["target_met"])

    def test_target_failure_returns_nonzero(self):
        result = self.run_report("--runs", "38", "39", "40", "41", "42")
        self.assertEqual(result.returncode, 1)
        self.assertFalse(json.loads(result.stdout)["target_met"])

    def test_requires_five_runs(self):
        result = self.run_report("--runs", "42", "42", "42", "42")
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("at least five", result.stderr)


if __name__ == "__main__":
    unittest.main()
