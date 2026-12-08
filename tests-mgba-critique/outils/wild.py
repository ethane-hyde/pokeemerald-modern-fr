import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from menus import *
def cb2(e): return e.r32(sym('gMain') + 4) & ~1
def walk_until_battle(e, maxsteps=400):
    d = ['UP', 'DOWN']; e.hold('RIGHT', 40)
    for i in range(maxsteps):
        e.hold(d[(i // 3) % 2], 16); e.run(4)
        if cb2(e) != sym('CB2_Overworld'):
            e.run(200); return True
    return False
def battle_throw(e, out, prefix):
    files = []; os.makedirs(out, exist_ok=True)
    # wait for command menu
    for _ in range(40):
        e.run(30)
        p = f'{out}/{prefix}_w{_:02d}.png'; e.shot(p, 2); files.append(p)
        e.press('B', after=5)
    files += seq(e, ['RIGHT', 'A', 90, 'SHOT', 'RIGHT', 40, 'SHOT', 'A', 30, 'SHOT', 'A', 60, 'SHOT'], out, prefix + 'b')
    return files
def wildbattle(e, species, level):
    sp = C(species)
    ramscript(e, bytes([0xb6, sp & 0xff, sp >> 8, level, 0, 0, 0xb7, 0x6b, 0x02]))
    e.run(250)
