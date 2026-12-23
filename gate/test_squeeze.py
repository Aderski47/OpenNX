"""Compare a simulated 3:2 source carried in 16:9 with ordinary crop and stretch."""
from compare import cv, np, features, measure
import sys
cv.setNumThreads(3)
photo=cv.imread(sys.argv[1])
assert photo is not None and abs(photo.shape[1]/photo.shape[0]-1.5)<.01
ref=features(photo)
full=cv.resize(photo,(1920,1280),interpolation=cv.INTER_AREA)
cropped=full[100:1180]
packed=cv.resize(full,(1920,1080),interpolation=cv.INTER_AREA)
for label,image,expected in [('ordinary',cropped,84.375),('ordinary stretched',cv.resize(cropped,(1920,1280)),84.375),('full field packed',packed,100),('full field restored',cv.resize(packed,(1920,1280)),100)]:
    result=measure(photo,image,ref)
    print(label,result)
    assert abs(result['width_pct']-100)<.5 and abs(result['height_pct']-expected)<.5
