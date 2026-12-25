import base64,json,sys
from pathlib import Path
import numpy as np
root=Path(sys.argv[1])
stocks=[]
for p in sorted(root.glob('NX_*.cube')):
    tab=np.loadtxt(p,skiprows=2)
    assert tab.shape==(33**3,3) and tab.min()>=0 and tab.max()<=1
    stocks.append([p.stem,base64.b64encode(np.rint(tab*255).astype('uint8').tobytes()).decode()])
assert len(stocks)==16
(root/'OpenNX-Video.html').write_text(Path('preview.html').read_text().replace('/*PROFILES*/null',json.dumps(stocks)),encoding='utf-8')
