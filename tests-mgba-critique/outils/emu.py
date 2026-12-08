import sys, os, subprocess, re, glob as _glob
from pathlib import Path

# Chemins : tout est configurable par variables d'environnement, avec des valeurs par défaut
# relatives au dépôt (voir ../run.sh).
TESTS = Path(__file__).resolve().parents[1]
# Sources (constantes, cartes) : celles de la référence testée, dans le worktree de build_rom.sh.
ROOT = os.environ.get('MGBA_SRC_ROOT') or str(Path(os.environ.get('MGBA_CACHE') or TESTS / '.cache') / 'worktree')
ROM_DIR = os.environ.get('ROM_DIR') or str(TESTS / '.cache' / 'rom-courante')
ROM = os.path.join(ROM_DIR, 'pokeemerald_modern.gba')
ELF = os.path.join(ROM_DIR, 'pokeemerald_modern.elf')
ETATS = os.environ.get('MGBA_ETATS') or os.path.join(ROM_DIR, 'etats')  # savestates liés à la ROM
WORK = os.environ.get('MGBA_WORK') or str(TESTS / 'resultats')
_mgba_py = os.environ.get('MGBA_PY') or next(iter(sorted(_glob.glob('/opt/mgba/python/lib.linux*'))), '')
if _mgba_py:
    sys.path.insert(0, _mgba_py)
import mgba.core, mgba.image, mgba.log, mgba.vfs
from mgba.gba import GBA
from PIL import Image
mgba.log.silence()
_syms = None
def sym(name):
    global _syms
    if _syms is None:
        _syms = {}
        out = subprocess.run(['arm-none-eabi-nm', ELF], capture_output=True, text=True).stdout
        for l in out.splitlines():
            p = l.split()
            if len(p) == 3: _syms[p[2]] = int(p[0], 16)
    return _syms[name]

K = {'A': GBA.KEY_A, 'B': GBA.KEY_B, 'START': GBA.KEY_START, 'SELECT': GBA.KEY_SELECT,
     'UP': GBA.KEY_UP, 'DOWN': GBA.KEY_DOWN, 'LEFT': GBA.KEY_LEFT, 'RIGHT': GBA.KEY_RIGHT,
     'L': GBA.KEY_L, 'R': GBA.KEY_R}

class Emu:
    def __init__(self, save=None):
        self.c = mgba.core.load_path(ROM)
        self.w, self.h = self.c.desired_video_dimensions()
        self.img = mgba.image.Image(self.w, self.h)
        self.c.set_video_buffer(self.img)
        if save:
            pass
        self.c.reset()

        self._sv = mgba.vfs.VFile(mgba.core.lib.VFileMemChunk(mgba.core.ffi.NULL, 0))
        self.c.load_save(self._sv)
    def run(self, n=1):
        for _ in range(n): self.c.run_frame()
    def press(self, key, hold=4, after=12, times=1):
        for _ in range(times):
            self.c.add_keys(K[key]); self.run(hold); self.c.clear_keys(K[key]); self.run(after)
    def hold(self, key, frames):
        self.c.add_keys(K[key]); self.run(frames); self.c.clear_keys(K[key])
    def shot(self, path, scale=2):
        im = self.img.to_pil().convert('RGB')
        if scale != 1: im = im.resize((self.w*scale, self.h*scale), Image.NEAREST)
        im.save(path)
    def r32(self, a): return self.c.memory.u32[a]
    def r16(self, a): return self.c.memory.u16[a]
    def r8(self, a): return self.c.memory.u8[a]
    def w32(self, a, v): self.c.memory.u32[a] = v & 0xffffffff
    def save_state(self, path):
        st = self.c.save_raw_state()
        open(path, 'wb').write(bytes(mgba.core.ffi.buffer(st)))
    def load_state(self, path):
        data = open(path, 'rb').read()
        buf = mgba.core.ffi.new('unsigned char[]', data)
        self.c.load_raw_state(buf)
    def cmds(self, words, wait=60):
        base = sym('gTestCmds')
        for i, wv in enumerate(list(words) + [0]):
            self.w32(base + 4*i, wv)
        d0 = self.r32(sym('gTestCmdDone'))
        self.w32(sym('gTestCmdReady'), 1)
        for _ in range(600):
            self.run(1)
            if self.r32(sym('gTestCmdDone')) != d0: break
        else:
            raise RuntimeError('cmds not executed')
        self.run(wait)

_cc = {}
def const(*names):
    need = [n for n in names if n not in _cc]
    if need:
        src = '#include "global.h"\n#include "constants/flags.h"\n#include "constants/vars.h"\n#include "constants/species.h"\n#include "constants/items.h"\n#include "constants/map_groups.h"\n#include "constants/moves.h"\n#include "constants/opponents.h"\n'
        for i, n in enumerate(need): src += f'@@K{i}@@ = ({n});\n'
        out = subprocess.run(['arm-none-eabi-gcc', '-E', '-P', '-Iinclude', '-Igflib', '-DMODERN=1', '-x', 'c', '-'], input=src, capture_output=True, text=True, cwd=ROOT).stdout
        for l in out.splitlines():
            m = re.match(r'@@K(\d+)@@ = (.*);', l)
            if m:
                _cc[need[int(m.group(1))]] = eval(m.group(2).replace('u)', ')').replace('/', '//'))
    return [_cc[n] for n in names] if len(names) > 1 else _cc[names[0]]

def C(n): return const(n)

class Cmd(list):
    def flag(self, *ns):
        for n in ns: self += [1, C(n) if isinstance(n, str) else n]
        return self
    def clr(self, *ns):
        for n in ns: self += [2, C(n) if isinstance(n, str) else n]
        return self
    def var(self, n, v):
        self += [3, C(n) if isinstance(n, str) else n, v]; return self
    def mon(self, sp, lvl, item='ITEM_NONE'):
        self += [4, C(sp), lvl, C(item)]; return self
    def item(self, it, q=1):
        self += [5, C(it), q]; return self
    def warp(self, mapname, warpid=-1, x=0, y=0):
        m = C(mapname); self += [6, m >> 8, m & 0xff, warpid & 0xffffffff, x, y]; return self
    def script(self, label):
        self += [7, sym(label)]; return self
    def money(self, v):
        self += [8, v]; return self
    def heal(self):
        self += [9]; return self
    def call(self, fn):
        self += [10, sym(fn) | 1]; return self

import hashlib
def fast_text(e, v=3):
    sb2 = e.r32(sym('gSaveBlock2Ptr'))
    w = e.r16(sb2 + 0x14)
    e.c.memory.u16[sb2 + 0x14] = (w & ~7) | v | (1 << 9) | (1 << 10)

def mash(e, n, outdir, prefix, interval=25, key='A', scale=2, start=0, repeat_stop=3, cheat=True, party_pick=0):
    picks = 0
    os.makedirs(outdir, exist_ok=True)
    last = None; saved = []; seen = {}
    bm = sym('gBattleMons')
    for i in range(n):
        if cheat:
            for b in (1, 3):
                a = bm + 88*b + 0x28
                if e.r16(a) > 1: e.c.memory.u16[a] = 1
            for b in (0, 2):
                for k in range(4): e.c.memory.u8[bm + 88*b + 0x24 + k] = 20
        e.run(interval)
        im = e.img.to_pil().convert('RGB')
        hsh = hashlib.md5(im.tobytes()).hexdigest()
        seen[hsh] = seen.get(hsh, 0) + 1
        if repeat_stop and seen[hsh] >= repeat_stop and hsh != last:
            break
        if hsh != last:
            p = f'{outdir}/{prefix}_{start+i:03d}.png'
            im.resize((240*scale, 160*scale), Image.NEAREST).save(p); saved.append(p)
            last = hsh
        if party_pick and e.r32(sym('gMain') + 4) == (sym('CB2_UpdatePartyMenu') | 1) and picks < party_pick:
            e.run(30)
            for _i in range(3):
                e.press('A', after=20); e.press('A', after=30)
                if _i < 2: e.press('DOWN', after=15)
            e.run(30); picks += 1
            e.press('A', after=40)
            continue
        if key: e.press(key, hold=3, after=2)
    return saved

def montage(files, out, cols=4, scale=1):
    ims = [Image.open(f) for f in files]
    if not ims: return
    w, h = 240*scale, 160*scale
    ims = [im.resize((w, h)) for im in ims]
    rows = (len(ims)+cols-1)//cols
    M = Image.new('RGB', (cols*w, rows*h), 'white')
    for i, im in enumerate(ims): M.paste(im, ((i%cols)*w, (i//cols)*h))
    M.save(out)

import json, glob
_mapidx = None
def find_script(label):
    """Return (map_id, kind, x, y, var, var_value) of an event using `label`."""
    global _mapidx
    if _mapidx is None:
        _mapidx = []
        for f in glob.glob(ROOT + '/data/maps/*/map.json'):
            d = json.load(open(f))
            for kind in ('coord_events', 'object_events', 'bg_events'):
                for ev in d.get(kind) or []:
                    _mapidx.append((d['id'], kind, ev.get('x'), ev.get('y'), ev.get('var'), ev.get('var_value'), ev.get('script')))
    return [t[:6] for t in _mapidx if t[6] == label]

def map_warp_xy(mapid):
    return None

def goto_npc(e, label, pre=None, idx=0, side='S', wait=200):
    """Warp next to the object event whose script is `label`, face it."""
    evs = [t for t in find_script(label) if t[1] == 'object_events']
    mapid, kind, x, y = evs[idx][:4]
    dx, dy, face = {'S': (0, 1, 'UP'), 'N': (0, -1, 'DOWN'), 'W': (-1, 0, 'RIGHT'), 'E': (1, 0, 'LEFT')}[side]
    c = Cmd(pre or [])
    c.warp(mapid, -1, x+dx, y+dy)
    e.cmds(c, wait=wait)
    e.press(face, hold=2, after=10)
    return mapid, x, y

def goto_coord(e, label, pre=None, idx=0, wait=200, step=None):
    evs = [t for t in find_script(label) if t[1] == 'coord_events']
    mapid, kind, x, y, var, val = evs[idx]
    c = Cmd(pre or [])
    if var and str(val).lstrip('-').isdigit(): c.var(var, int(val))
    if step:
        dx, dy = {'UP': (0, 1), 'DOWN': (0, -1), 'LEFT': (1, 0), 'RIGHT': (-1, 0)}[step]
        c.warp(mapid, -1, x+dx, y+dy); e.cmds(c, wait=wait); e.press(step, hold=10, after=10)
    else:
        c.warp(mapid, -1, x, y); e.cmds(c, wait=wait)
    return evs[idx]

def ramscript(e, code):
    """code: bytes of a script (must end with 0x02 end). Runs it from IWRAM."""
    addr = sym('gTestCmds') + 384
    for i, b in enumerate(code): e.c.memory.u8[addr+i] = b
    e.cmds([7, addr], wait=30)

def setmove(e, party, slot, move):
    m = C(move)
    ramscript(e, bytes([0x7b, party, slot, m & 0xff, m >> 8, 0x02]))

import numpy as np
def textframes(files, y0=104):
    """keep frames whose bottom text area is 'complete' (not a subset of next frame's ink)."""
    arrs = []
    for f in files:
        im = Image.open(f).convert('L').resize((240, 160))
        a = np.array(im)[y0:160, :] < 90
        arrs.append(a)
    keep = []
    for i, a in enumerate(arrs):
        if a.sum() < 30: continue
        if i + 1 < len(arrs):
            b = arrs[i+1]
            if (a & ~b).sum() < 5 and b.sum() > a.sum() + 5: continue  # partial
            if (a ^ b).sum() < 5: continue  # identical, keep later
        keep.append(files[i])
    return keep

def textmontage(files, out, y0=104, cols=4):
    ims = [Image.open(f).resize((240, 160)).crop((0, y0, 240, 160)) for f in files]
    if not ims: return
    h = 160 - y0; rows = (len(ims)+cols-1)//cols
    M = Image.new('RGB', (cols*240, rows*h), 'white')
    for i, im in enumerate(ims): M.paste(im, ((i%cols)*240, (i//cols)*h))
    M.save(out)
