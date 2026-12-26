"""Simulate display endpoint readiness and errors in a temporary ARM build."""
import pathlib,sys,tempfile,subprocess
qemu=pathlib.Path(sys.argv[1]).resolve()
stub="""
static int attempt;
static int fakeConnect(void){
 if(getenv("DENIED")){errno=EACCES;return -1;}
 if(getenv("ABSENT")||attempt++<3){errno=ENOENT;return -1;}
 return 0;
}
#define socket(...) dup(2)
#define setsockopt(...) 0
#define connect(...) fakeConnect()
#define usleep(n) ((void)0)
"""
with tempfile.TemporaryDirectory() as tmp:
 d=pathlib.Path(tmp)
 src=pathlib.Path('hud.c').read_text()
 assert src.count('static int setup(void)')==1
 src=src.replace('static int setup(void)',stub+'\nstatic int setup(void)').replace(' uint16_t hello[6]', ' return 2;\n uint16_t hello[6]')
 (d/'check.c').write_text(src)
 subprocess.run([sys.executable,'-m','ziglang','cc','-I.','-I../dist','-target','arm-linux-musleabi','-mcpu=cortex_a9','-static','-Os','-s','-fno-sanitize=all',str(d/'check.c'),'-o',str(d/'check')],check=True)
 for key,match,rc in [('READY','ready after 3 polls',2),('ABSENT','errno=2',1),('DENIED','errno=13',1)]:
  p=subprocess.run([qemu,d/'check'],env={key:'1'},capture_output=True,timeout=3)
  assert p.returncode==rc and match in p.stdout.decode(),p
  print(key,match)
