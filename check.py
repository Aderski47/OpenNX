"""Linux host test. Never run the original script against hardware here."""
from tempfile import TemporaryDirectory
from pathlib import Path
import subprocess,os,shutil
src=(Path(__file__).parent/'SD_ROOT/autoexec.sh').read_text()
assert src.count('/mnt/mmc')==1
with TemporaryDirectory() as td:
    root=Path(td)
    path=root/'OPENNX'
    log=path/'BOOT.LOG'
    script=root/'host.sh'
    script.write_text(src.replace('/mnt/mmc',str(root)))
    def run():
        subprocess.run(['dash',str(script)],timeout=2,check=True)
    run()
    assert not path.exists()
    path.mkdir()
    run()
    assert not log.exists()
    enable=path/'ENABLE.TXT'
    enable.write_text('NO\n')
    run()
    assert not log.exists()
    shutil.copyfile(Path(__file__).parent/'SD_ROOT/OPENNX/ENABLE.TXT',enable)
    for i in range(10):run()
    lines=log.read_text().splitlines()
    assert len(lines)==10 and all(len(l.split('|'))==4 for l in lines)
    disable=path/'DISABLE.TXT'
    disable.touch()
    run()
    assert log.read_text().splitlines()==lines
    disable.unlink()
    log.write_bytes(b'x'*65536)
    run()
    assert log.stat().st_size==65536
    log.unlink()
    log.mkdir()
    run()
    assert not list(log.iterdir())
    print('PASS: absent folder, absent flag, invalid flag, 10 launches, disable, size cap, invalid log')
