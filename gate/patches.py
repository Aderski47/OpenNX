"""Cross-check near-equal-width NX2000 views by local template matching."""
import cv2 as cv
import numpy as np
import argparse

def gray(im):
    return cv.GaussianBlur(cv.cvtColor(im,cv.COLOR_BGR2GRAY),(9,9),2).astype('float32')

def match(reference,frame):
    h,w=frame.shape
    H,W=reference.shape
    if w!=1920 or W!=w or H<h:raise ValueError('Expected 1920-wide views, taller reference first')
    p=[];q=[]
    for y in range(0,h-79,48):
        for x in range(0,w-119,72):
            tile=frame[y:y+80,x:x+120]
            if tile.std()<2:continue
            left=max(0,x-85);top=max(0,y+(H-h)//2-85)
            m=cv.matchTemplate(reference[top:top+250,left:left+290],tile,cv.TM_CCOEFF_NORMED)
            _,score,_,(i,j)=cv.minMaxLoc(m)
            if score<.85:continue
            p.append((x+60,y+40));q.append((left+i+60,top+j+40))
    if len(p)<25:raise ValueError('Insufficient matches')
    p=np.float32(p);q=np.float32(q)
    M,mask=cv.estimateAffine2D(p,q,ransacReprojThreshold=3)
    if M is None:raise ValueError('No fit')
    keep=mask.ravel().astype(bool)
    if keep.sum()<25 or keep.mean()<.65 or np.any(np.ptp(p[keep],axis=0)<[.4*w,.4*h]) or max(abs(M[0,1]),abs(M[1,0]))>.03:
        raise ValueError('Insufficient support or excessive rotation')
    return np.array([100*M[0,0],100*h*M[1,1]/H])

def frames(path):
    v=cv.VideoCapture(path)
    try:
        for t in (.1,.25,.5,.75,.9):
            if not v.set(1,int(v.get(7)*t)):raise ValueError('Seek failed')
            ok,im=v.read()
            if not ok:raise ValueError('Decode failed')
            yield gray(im)
    finally:v.release()

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    for arg in ('still','fullhd','scope'):ap.add_argument(arg)
    args=ap.parse_args()
    im=cv.imread(args.still)
    if im is None or abs(im.shape[1]/im.shape[0]-1.5)>.01:ap.error('Use a landscape 3:2 still')
    ref=cv.resize(gray(im),(1920,1280))
    rows=[]
    for full,scope in zip(frames(args.fullhd),frames(args.scope)):
        if full.shape!=(1080,1920) or scope.shape!=(810,1920):ap.error('Expected 1080 and 810 in order')
        rows.append([match(ref,full),match(ref,scope),match(full,scope)])
    print('Columns: horizontal %, vertical %. Rows: 1080/still, 810/still, 810/1080')
    print('Median',np.median(rows,axis=0).round(2),'Spread',np.ptp(rows,axis=0).round(2))
    if np.max(np.ptp(rows,axis=0))>1:raise ValueError('Unstable framing')
