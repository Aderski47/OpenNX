"""Run on a desktop with Python and dash. No camera or camera executable needed."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class DailyLauncher(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.card = Path(folder.name)
        self.log = self.card / 'DAILY.LOG'
        src = (ROOT / 'daily/autoexec.sh').read_text()
        self.assertEqual(src.count('/mnt/mmc'), 1)
        self.assertIn('sleep 8', src)
        src = src.replace('d=/mnt/mmc/OPENNX', 'd="$PWD"')
        self.assertNotIn('/mnt/mmc', src)
        # Run synchronously so tests never rely on host scheduling delays.
        self.assertTrue(src.endswith(') </dev/null >/dev/null 2>&1 &\n:\n'))
        self.script = src.split(') </dev/null')[0].replace('sleep 8', 'sleep 0') + ')\n'
        (self.card / 'nxdaily').write_text('#!/bin/sh\necho simulated\n')

    def launch(self):
        return subprocess.run(['dash', '-c', self.script], cwd=self.card,
                              timeout=4, capture_output=True).returncode

    def test_disabled(self):
        self.assertEqual(self.launch(), 0)
        (self.card / 'ENABLE.TXT').touch()
        (self.card / 'DISABLE.TXT').touch()
        self.assertEqual(self.launch(), 0)
        self.assertFalse(self.log.exists())

    def test_one_session(self):
        (self.card / 'ENABLE.TXT').touch()
        self.assertEqual(self.launch(), 0)
        receipt = self.log.read_text()
        self.assertIn('simulated\nEND exit=0', receipt)
        self.launch()
        self.assertEqual(self.log.read_text(), receipt)

    def test_interrupted(self):
        (self.card / 'ENABLE.TXT').touch()
        (self.card / 'nxdaily').unlink()
        self.assertNotEqual(self.launch(), 0)
        receipt = self.log.read_text()
        self.assertNotIn('END', receipt)
        (self.card / 'nxdaily').write_text('#!/bin/sh\necho unexpected\n')
        self.launch()
        self.assertEqual(self.log.read_text(), receipt)

    def test_withdrawn_launcher(self):
        src = (ROOT / 'archive/alpha19/autoexec.sh').read_text()
        self.assertEqual([s.strip() for s in src.splitlines()
                          if s.strip() and not s.lstrip().startswith('#')], [':'])


if __name__ == '__main__':
    unittest.main()
