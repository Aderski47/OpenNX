"""Generate a deterministic monitor target with distinct edges for matching."""
import random
rng=random.Random(2000)
print('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1600 1000" width="100%" height="100%" font-family="Arial,sans-serif" text-anchor="middle">')
print('<rect x="-1600" y="-1000" width="4800" height="3000" fill="#e4e7e3"/>')
for j in range(10):
 for i in range(16):
  if j in (4,5) and 4<=i<=11:continue
  x,y=i*100+50,j*100+50
  print(f'<g transform="translate({x},{y}) rotate({rng.randrange(360)})" fill="#162128">')
  print(f'<path d="M-28,-28 h{rng.randrange(30,57)} v13 h-17 v27 h-14 v-18 h-12 Z"/>')
  print(f'<circle cx="19" cy="19" r="{rng.randrange(6,16)}" fill="#205671"/>')
  print(f'<text x="-20" y="32" font-size="21" font-weight="bold">{chr(65+j)}{i}</text></g>')
print('<rect x="410" y="410" width="780" height="180" rx="10" fill="#162128"/>')
print('<g fill="#ffb348" font-size="26" font-weight="bold"><text x="600" y="510">OPENNX</text><text x="1000" y="510">GATE  /  01</text></g>')
print('<circle cx="800" cy="500" r="63" fill="none" stroke="#fff" stroke-width="3"/>')
print('<path d="M720 500H880 M800 420V580" stroke="white" stroke-width="3"/>')
for x,y in [(106,58),(1494,58),(106,942),(1494,942)]:
 print(f'<path d="M{x} {y+26} v-26 h26" transform="translate({x} {y}) scale({1 if x<800 else -1} {1 if y<500 else -1}) translate({-x} {-y})" fill="none" stroke="#e65a15" stroke-width="8"/>')
print('</svg>')
