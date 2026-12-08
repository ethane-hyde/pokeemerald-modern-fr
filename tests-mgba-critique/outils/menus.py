import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
W = ETATS  # savestates de base
OUT = WORK  # captures
def seq(e, steps, out, prefix):
    os.makedirs(out, exist_ok=True); files = []
    for i, st in enumerate(steps):
        if isinstance(st, int): e.run(st); continue
        k, n = (st.split('*') + ['1'])[:2]
        if k == 'SHOT':
            p = f'{out}/{prefix}_{len(files):02d}.png'; e.shot(p, 2); files.append(p); continue
        e.press(k, after=25, times=int(n))
    return files
