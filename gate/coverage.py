"""Compare scene coverage for the OpenNX monitor target on NX2000."""
import sys
import numpy as np
import cv2 as cv
from compare import features, measure

def active(frame):
    # For this bright target only. Refuse inconsistent framing or dark borders.
    gray=cv.cvtColor(frame,cv.COLOR_BGR2GRAY)
    rows=np.flatnonzero(gray.mean(axis=1)>22)
    cols=np.flatnonzero(gray.mean(axis=0)>22)
    if len(rows)<.65*len(gray) or len(cols)<.65*gray.shape[1]:
        raise ValueError('Target too dark or too small')
    y,b=rows[0],rows[-1]+1
    x,r=cols[0],cols[-1]+1
    if abs(y-(gray.shape[0]-b))>6 or abs(x-(gray.shape[1]-r))>6:
        raise ValueError('Asymmetric dark edges. Check screen framing')
    return frame[y:b,x:r]

def compare_mode(photo,frame):
    frame=active(frame)
    W=round(frame.shape[1]*1.12)
    ref=cv.resize(photo,(W,round(W*photo.shape[0]/photo.shape[1])),interpolation=cv.INTER_AREA)
    return measure(ref,frame,features(ref))

def run(photo,movie):
    v=cv.VideoCapture(movie)
    results=[]
    try:
        for t in (.2,.5,.8):
            if not v.set(1,int(t*v.get(7))):raise ValueError('Seek failed')
            ok,frame=v.read()
            if not ok:raise ValueError('Decode failed')
            r=compare_mode(photo,frame)
            print(movie,r)
            results.append([r['width_pct'],r['height_pct']])
    finally:v.release()
    if np.max(np.ptp(results,axis=0))>1:raise ValueError('Unstable framing')
    return np.median(results,axis=0)

if __name__=='__main__':
    if len(sys.argv)!=4:sys.exit('coverage.py still.jpg fullhd.mp4 vga.mp4')
    photo=cv.imread(sys.argv[1])
    if photo is None or abs(photo.shape[1]/photo.shape[0]-1.5)>.01:sys.exit('Expected 3:2 still')
    h=run(photo,sys.argv[2])
    s=run(photo,sys.argv[3])
    print('VGA minus Full HD (percentage points, width then height)',(s-h).round(2))
