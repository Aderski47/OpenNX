"""Inspect progressive H.264 movie timing and frame boundaries with FFmpeg."""
import subprocess as sp,sys,json,re
from fractions import Fraction
from collections import Counter

def inspect(path):
    info=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v:0',
        '-show_entries','stream=width,height,level,profile,time_base,pix_fmt,codec_name,field_order:packet=pts,duration',
        '-of','json',path]))
    s=info['streams'][0]
    if s['codec_name']!='h264' or s['field_order']!='progressive' or s['pix_fmt'] not in ('yuv420p','yuvj420p'):
        raise ValueError('Expected progressive 4:2:0 H.264')
    headers=sp.run(['ffmpeg','-hide_banner','-i',path,'-map','0:v:0','-frames:v','1','-c:v','copy',
        '-bsf:v','trace_headers','-f','null','-'],stderr=sp.PIPE,check=True).stderr.decode(errors='replace')
    def field(key):
        m=re.search(r'\b'+key+r'\s+[01]+\s+=\s+(\d+)',headers)
        if not m:raise ValueError('Missing SPS field '+key)
        return int(m[1])
    if field('frame_mbs_only_flag')!=1:raise ValueError('Unsupported field coding')
    w,h=[16*(field(k)+1) for k in ('pic_width_in_mbs_minus1','pic_height_in_map_units_minus1')]
    l,r,t,b=[2*field('frame_crop_'+edge+'_offset') if field('frame_cropping_flag') else 0
             for edge in ('left','right','top','bottom')]
    timing = {'status': 'no VUI'}
    if field('vui_parameters_present_flag'):
        timing['status'] = 'no timing information'
        if field('timing_info_present_flag'):
            units = field('num_units_in_tick')
            scale = field('time_scale')
            if units <= 0 or scale <= 0:
                raise ValueError('Invalid SPS timing')
            timing = dict(status='present', time_scale=scale, num_units_in_tick=units,
                          fixed_frame_rate=bool(field('fixed_frame_rate_flag')),
                          nominal_two_tick_fps=str(Fraction(scale, 2 * units)))
    pts=sorted(int(p['pts']) for p in info['packets'])
    steps=Counter(y-x for x,y in zip(pts,pts[1:]))
    dt=Fraction(s['time_base'])
    rate=str(1/(dt*min(steps))) if len(steps)==1 and min(steps)>0 else 'unknown or variable'
    return dict(stream=s,first_sps_timing=timing,first_sps_grid=[w,h],crop_lrtb=[l,r,t,b],first_sps_visible=[w-l-r,h-t-b],
        packets=len(pts),pts_intervals_ticks=dict(steps),constant_playback_fps=rate)

if __name__=='__main__':
    for path in sys.argv[1:]:print(json.dumps(inspect(path),indent=2))
