"""Test the real launcher logic with an isolated directory and a stub executable."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess, time
src=Path(__file__).with_name('autoexec.sh').read_text()
with TemporaryDirectory() as folder:
    card=Path(folder)
    log=card/'CONTROL03.LOG'
    script=src.replace('d=/mnt/mmc/OPENNX','d="$PWD"').replace('sleep 8','sleep 0')
    assert '/mnt/mmc' not in script
    def run():
        subprocess.run(['dash','-c',script],cwd=card,check=True,timeout=3)
        time.sleep(.08)
    run()
    assert not log.exists()
    (card/'CONTROL03.TXT').touch()
    (card/'DISABLE.TXT').touch()
    run()
    assert not log.exists()
    (card/'DISABLE.TXT').unlink()
    (card/'nxcontrol').write_text('#!/bin/sh\necho BEFORE\necho STDERR >&2\nsleep 1\nexit 6\n')
    run()
    partial=log.read_text()
    assert 'BEFORE' in partial and 'STDERR' in partial and 'END' not in partial
    run()
    assert log.read_text()==partial
    time.sleep(1.1)
    assert log.read_text()==partial+'END exit=6\n'
    print('Live SD-style logging, early progress, blocked repeat and failure status passed')
