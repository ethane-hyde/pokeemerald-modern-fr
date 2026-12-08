import sys, os, glob, hashlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
def review(d, out, per=96):
    s = sorted(glob.glob(f'{d}/*.png'))
    t = textframes(s)
    seen = set(); u = []
    for f in t:
        h = hashlib.md5(Image.open(f).resize((240,160)).crop((0,104,240,160)).tobytes()).hexdigest()
        if h in seen: continue
        seen.add(h); u.append(f)
    for i in range(0, len(u), per): textmontage(u[i:i+per], f'{out}_t{i//per}.png')
    return len(s), len(u)
if __name__ == '__main__':
    for d in sys.argv[1:]: print(d, review(d, d))
