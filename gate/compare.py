"""Estimate movie field of view relative to a stationary, matching 3:2 still."""
import argparse,json
import cv2 as cv
import numpy as np

def features(im):
    h,w=im.shape[:2]
    s=min(1.,1600/w)
    small=cv.resize(im,None,fx=s,fy=s,interpolation=cv.INTER_AREA)
    kp,desc=cv.SIFT_create(nfeatures=5000).detectAndCompute(cv.cvtColor(small,cv.COLOR_BGR2GRAY),None)
    if len(kp)<30: raise ValueError('Need more detail across frame')
    return np.float32([k.pt for k in kp])*[w/small.shape[1],h/small.shape[0]],desc

def measure(still,frame,ref):
    H,W=still.shape[:2]
    h,w=frame.shape[:2]
    p,d=features(frame)
    q,e=ref
    pairs=cv.BFMatcher().knnMatch(d,e,k=2)
    good=[a for a,b in pairs if a.distance<0.72*b.distance]
    if len(good)<30: raise ValueError('Too few matches')
    a=np.float32([p[m.queryIdx] for m in good])
    b=np.float32([q[m.trainIdx] for m in good])
    M,mask=cv.estimateAffine2D(a,b,ransacReprojThreshold=W*.002)
    if M is None:raise ValueError('No consistent transform')
    keep=mask.ravel().astype(bool)
    if keep.sum()<25 or keep.mean()<.45 or cv.contourArea(cv.convexHull(a[keep]))<.25*w*h:
        raise ValueError('Unreliable alignment or insufficient coverage')
    if min(M[0,0],M[1,1])<=0 or max(abs(M[0,1]),abs(M[1,0]))>.025*min(M[0,0],M[1,1]):
        raise ValueError('Rotation or skew too large')
    corners=np.float32([[0,0],[w,0],[w,h],[0,h]])@M[:,:2].T+M[:,2]
    if np.max(abs(corners.mean(axis=0)/[W,H]-.5))>.035:
        raise ValueError('Off-center framing. Check tripod and focus')
    return dict(pixels=[w,h],width_pct=round(100*M[0,0]*w/W,2),
                height_pct=round(100*M[1,1]*h/H,2),inliers=int(keep.sum()))

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('photo')
    ap.add_argument('movies',nargs='+')
    args=ap.parse_args()
    still=cv.imread(args.photo)
    if still is None or abs(still.shape[1]/still.shape[0]-1.5)>.01:
        ap.error('Use a landscape 3:2 JPEG')
    ref=features(still)
    for name in args.movies:
        cap=cv.VideoCapture(name)
        try:
            n=int(cap.get(cv.CAP_PROP_FRAME_COUNT))
            if n<3:raise ValueError('Unreadable or too short')
            results=[]
            for f in (.25,.5,.75):
                if not cap.set(cv.CAP_PROP_POS_FRAMES,int(n*f)):raise ValueError('Seek failed')
                ok,im=cap.read()
                if not ok:raise ValueError('Frame decode failed')
                results.append(measure(still,im,ref))
            if any(np.ptp([r[k] for r in results])>1 for k in ('width_pct','height_pct')):
                raise ValueError('Framing varies by over one percentage point')
            print(json.dumps(dict(movie=name,reported_fps=cap.get(cv.CAP_PROP_FPS),samples=results)))
        except (ValueError,cv.error) as err:print(json.dumps(dict(movie=name,error=str(err))))
        finally:cap.release()
if __name__=='__main__':main()
