from pathlib import Path
from tempfile import TemporaryDirectory
from subprocess import run
with TemporaryDirectory() as tmp:
    root=Path(tmp)
    card=root/'OPENNX'
    card.mkdir()
    dirs=[root/'usr/etc',root/'etc',root/'opt/etc']
    for p in dirs:p.mkdir(parents=True)
    src=Path('autoexec.sh').read_text().replace('/mnt/mmc/OPENNX',str(card)).replace('sleep 8','sleep 0').replace('2>/dev/null &','2>/dev/null')
    src=src.replace('for dir in /usr/etc /etc /opt/etc /usr/etc/multimedia /etc/multimedia /opt/etc/multimedia;', 'for dir in '+' '.join(map(str,dirs))+';')
    def boot():run(['sh','-c',src],check=True,timeout=4)
    log=card/'A16LOG.TXT'
    boot();assert not log.exists()
    (card/'A16.TXT').touch()
    boot();assert 'Files=0\nEND' in log.read_text()
    log.unlink()
    (dirs[0]/'mmfw_camcorder.ini').write_text('[Video input]\nUseConfCtrl = 1\nConfCtrlFile0=mmfw_camcorder_dev_video_pri.ini\n')
    (dirs[1]/'mmfw_camcorder_dev_video_pri.ini').write_bytes(b'[Camera]\r\nVideoResolution = 1920,1080 | 1920,810 ; hidden\r\nPreviewResolution=720,480\nFPS0=24,25\nFoo=hidden\n;crop=hidden\n')
    (dirs[2]/'unrelated.ini').write_text('crop=hidden\n')
    boot()
    result=log.read_text()
    assert all(k in result for k in ['Files=2','UseConfCtrl=1','ConfCtrlFile0=mmfw_camcorder_dev_video_pri.ini','VideoResolution=1920,1080 | 1920,810','PreviewResolution=720,480','FPS0=24,25','Matched keys=3'])
    assert 'hidden' not in result
    log.write_text('saved')
    boot();assert log.read_text()=='saved'
    log.unlink()
    for name in ['DISABLE.TXT','A16RUN.TXT']:
        marker=card/name
        marker.touch();boot();assert not log.exists() and marker.read_bytes()==b''
        marker.unlink()
    print('PASS: launch guards, empty configuration, field filter, comments, CRLF, log preservation')
