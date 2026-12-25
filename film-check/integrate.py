"""Create a separate build tree from a local, pinned NX Film Studio checkout."""
import pathlib,sys,shutil,hashlib
root,out=map(pathlib.Path,sys.argv[1:])
source=root/'src'/'nx_film.c'
if hashlib.sha256(source.read_bytes()).hexdigest()!='0c8829a85198d4287092d47708164f25b493d079b9cc3769a187217540b6b508':raise SystemExit('Unexpected nx_film.c revision')
shutil.copytree(root/'src',out)
shutil.copyfile(pathlib.Path(__file__).with_name('check.h'),out/'check.h')
s=source.read_text()
def before(anchor,code):
    global s
    if s.count(anchor)!=1:raise ValueError(anchor)
    s=s.replace(anchor,code+'\n'+anchor)
before('typedef struct {\n    uint64_t d_ino;', 'typedef unsigned long long uint64_t;\ntypedef long long int64_t;')
before('static int find_latest_jpgs(', '#include "check.h"')
before('    } else if (g_view == VIEW_SETTINGS) {\n        render_settings_screen();','''    } else if (g_view == NX_CHECK) {
        render_check();
        x11_blit_region(x, x->wid, 0, 0, LW, LH, 0, 0);''')
before('        /* 2. Keep floating pill','''        if (g_view == NX_CHECK && (int32_t)(now-expire)>=0) {
            g_view=VIEW_PILL; x11_present_view(&x,1);
        }''')
before('            /* ---- Handle VIEW_PILL','''            if (g_view==NX_CHECK) {
                if(etype==5u && ly>=392 && ly<454){
                    if(lx>=28 && lx<386)g_view=VIEW_PILL;
                    else if(lx>=408 && lx<770){read_clip();expire=monotonic_ms()+8000;}
                    x11_present_view(&x,1);
                }
                continue;
            }''')
before('                    pill_drag = 1; pill_moved = 0;', '                    pressed_at=monotonic_ms();')
before('                        if (g_film_active_idx > 0 && g_roll_count >= g_roll_exp) g_view = VIEW_ROLL;', '''                        if(monotonic_ms()-pressed_at>=700u){
                            clear_check();g_view=NX_CHECK;expire=monotonic_ms()+8000;
                            x11_present_view(&x,1);continue;
                        }''')
(out/'nx_film.c').write_text(s)
