import sys
from coverage import cv,np,compare_mode
chart=cv.imread(sys.argv[1])
photo=chart[:,50:1550]
for x,y,w,h,expected in [(0,78,1920,1080,(100,84.4)),(84,0,640,480,(88.8,100)),(188,78,640,480,(74.93,84.4)),(0,78,640,360,(100,84.4))]:
    frame=cv.resize(photo[y:1000-y,x:1500-x],(w,h),interpolation=cv.INTER_AREA)
    if h==360:frame=cv.copyMakeBorder(frame,60,60,0,0,cv.BORDER_CONSTANT)
    frame=cv.imdecode(cv.imencode('.jpg',frame,[cv.IMWRITE_JPEG_QUALITY,82])[1],1)
    res=compare_mode(photo,frame)
    print(res)
    assert np.max(np.abs(np.array([res['width_pct'],res['height_pct']])-expected))<.5
