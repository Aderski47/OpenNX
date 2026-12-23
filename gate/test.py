from compare import *
rng=np.random.default_rng(123)
still=np.zeros((1280,1920,3),np.uint8)
for x,y,r in rng.integers([0,0,3],[1920,1280,18],size=(1600,3)):
    cv.circle(still,(int(x),int(y)),int(r),tuple(map(int,rng.integers(50,255,3))),-1)
ref=features(still)
for h in (1280,1080,810):
    y=(1280-h)//2
    res=measure(still,still[y:y+h],ref)
    print(res)
    assert abs(res['width_pct']-100)<.2 and abs(res['height_pct']-100*h/1280)<.2
try:measure(still,np.zeros_like(still),ref)
except ValueError:pass
else:raise AssertionError('Blank input accepted')
