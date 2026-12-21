"""Produce the test-card distribution from a fixed list of files."""
import hashlib
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_STORED
ROOT = Path(__file__).resolve().parent
VERSION = "0.1.1"
FILES = ("LICENSE", "START-HERE.txt", "Read-log.html", "SD_ROOT/autoexec.sh",
         "SD_ROOT/OPENNX/ENABLE.TXT")
def build():
    dest = ROOT / "dist"
    dest.mkdir(exist_ok=True)
    package = dest / f"OpenNX-{VERSION}.zip"
    with ZipFile(package, "w", compression=ZIP_STORED) as out:
        for filename in FILES:
            path = ROOT / filename
            data = path.read_bytes()
            if path.is_symlink() or b'\r' in data or data.startswith(b'\xef\xbb\xbf'):
                raise ValueError(f"Expected plain LF text at {filename}")
            if filename.endswith("ENABLE.TXT"):
                if data != b"OPENNX-TEST-01\n":
                    raise ValueError("Unexpected activation flag")
            elif filename != "LICENSE" and VERSION.encode() not in data:
                raise ValueError(f"Version mismatch in {filename}")
            member = ZipInfo(filename, (2026, 12, 20, 0, 0, 0))
            member.create_system = 3
            member.external_attr = (0o100755 if filename.endswith('.sh') else 0o100644) << 16
            out.writestr(member, data)
    with ZipFile(package) as z:
        if z.testzip() or tuple(z.namelist()) != FILES:
            raise ValueError("Archive verification failed")
    digest = hashlib.sha256(package.read_bytes()).hexdigest()
    package.with_suffix(".zip.sha256").write_bytes(f"{digest}  {package.name}\n".encode())
    print(package.name, digest)
if __name__ == "__main__":
    build()
