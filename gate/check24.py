"""Screen short NX2000 clips for exact Full HD 24 playback and known retimes."""
import argparse
import json
import subprocess
from pathlib import Path
from inspect_mode import inspect


def frames(path):
    data = subprocess.check_output([
        'ffmpeg', '-v', 'error', '-xerror', '-i', str(path), '-map', '0:v:0',
        '-vsync', '0', '-f', 'framemd5', '-'])
    result = [line.rsplit(b',', 1)[-1].strip() for line in data.splitlines()
              if line and not line.startswith(b'#')]
    if not result:
        raise ValueError('No decoded frames')
    return result


def check(candidate, reference=None):
    meta = inspect(str(candidate))
    stream = meta['stream']
    size = [stream['width'], stream['height']]
    rate = meta['constant_playback_fps']
    timing = meta['first_sps_timing']
    seq = frames(candidate)
    match = None
    if reference is not None:
        original = inspect(str(reference))
        if original['constant_playback_fps'] != '25' or original['first_sps_visible'] != [1920, 1080]:
            raise ValueError('Reference must be a 1080p25 original')
        match = seq == frames(reference)
    if size != [1920, 1080] or size != meta['first_sps_visible'] or rate != '24':
        verdict = 'Outside exact 1920x1080 24 fps target'
    elif match:
        verdict = 'Same decoded sequence as 25 fps reference. Exclude as native evidence.'
    elif timing.get('fixed_frame_rate') and timing['nominal_two_tick_fps'] != rate:
        verdict = 'Fixed two-tick SPS rate differs from playback. Inspect timing manually.'
    elif len(seq) != meta['packets']:
        verdict = 'Packet and decoded frame counts differ. Inspect manually.'
    else:
        verdict = 'Playback target met. Capture rate remains unverified.'
    return dict(size=size, fps=rate, first_sps_timing=timing, frames=len(seq), identical_to_25_reference=match,
                consecutive_repeats=sum(a == b for a, b in zip(seq, seq[1:])), verdict=verdict)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('candidate', type=Path)
    parser.add_argument('--reference', type=Path, help='Known 1080p25 source of a possible retime')
    args = parser.parse_args()
    try:
        print(json.dumps(check(args.candidate.resolve(),
                               args.reference.resolve() if args.reference else None), indent=2))
    except (OSError, subprocess.CalledProcessError, KeyError, IndexError, ValueError) as exc:
        parser.error(str(exc))
