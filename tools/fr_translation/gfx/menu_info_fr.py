#!/usr/bin/env python3
"""Francise graphics/interface/menu_info.png (poche CT/CS du Sac, Salle d'Union).

- Badges de type : le texte des badges français de graphics/types/*.png (même police 7 px)
  remplace le texte anglais, sur le fond d'origine du badge.
- Ajoute le badge FÉE (offset 0x4, vide en amont : les CT Fée n'affichaient aucun badge).
- Étiquettes : POWER -> PUISS., ACCURACY -> PRÉCIS. (TYPE et PP sont identiques en français).

Idempotent : repart toujours de la version anglaise (git show <ref>:graphics/interface/menu_info.png).
Usage : python3 tools/fr_translation/gfx/menu_info_fr.py [--ref origin/master]
"""
import argparse, io, subprocess
from pathlib import Path
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[3]
PNG = 'graphics/interface/menu_info.png'
WHITE, DARK = 15, 14

BADGES = {  # offset menu_info -> badge français
    0x20: 'normal', 0x64: 'fight', 0x60: 'flying', 0x80: 'poison', 0x48: 'ground', 0x44: 'rock',
    0x6C: 'bug', 0x68: 'ghost', 0x88: 'steel', 0xA4: 'mystery', 0x24: 'fire', 0x28: 'water',
    0x2C: 'grass', 0x40: 'electric', 0x84: 'psychic', 0x4C: 'ice', 0xA0: 'dragon', 0x8C: 'dark',
    0x04: 'fairy',
}
FAIRY_FRAME = 0x84  # le badge Fée reprend le cadre rose du badge Psy

def xy(off):
    return (off % 16) * 8, (off // 16) * 8

def text_band(badge):
    """Texte du badge français : 8 lignes (7 px + ombre) et, au-dessus, la ligne d'accent éventuelle.
    Renvoie (blanc, ombre, accent_blanc, accent_ombre)."""
    im = Image.open(ROOT / 'graphics/types' / f'{badge}.png')
    pal = im.getpalette()
    a = np.array(im)
    rgb = lambda i: tuple(pal[3 * i:3 * i + 3])
    white = np.vectorize(lambda i: rgb(i) == (255, 255, 255))(a)
    bg = np.bincount(a[3]).argmax()
    ink = (a != bg) & np.vectorize(lambda i: rgb(i) not in ((0, 0, 0),))(a)
    ink[:, 0] = ink[:, -1] = False
    rows = [y for y in range(2, a.shape[0] - 2) if white[y].any()]
    bottom = rows[-1] + 1          # ligne d'ombre sous la dernière ligne blanche
    top = bottom - 7
    w = white[top:bottom + 1]
    s = ink[top:bottom + 1] & ~w
    aw = white[top - 2:top]          # 2 lignes d'accent (lignes 0-1 du badge menu_info)
    as_ = ink[top - 2:top] & ~aw
    return w, s, aw, as_

def put_badge(a, off, badge, frame_off=None):
    x, y = xy(off)
    if frame_off is not None:
        fx, fy = xy(frame_off)
        a[y:y + 12, x:x + 32] = a[fy:fy + 12, fx:fx + 32]
    blk = a[y:y + 12, x:x + 32]
    bg = np.bincount(blk[1]).argmax()
    blk[2:10][(blk[2:10] == WHITE) | (blk[2:10] == DARK)] = bg
    w, s, aw, as_ = text_band(badge)
    blk[2:10][s] = DARK
    blk[2:10][w] = WHITE
    blk[0:2][as_] = DARK
    blk[0:2][aw] = WHITE

# Police des étiquettes (lettres de 7 px, contour sombre), relevée sur POWER/ACCURACY/TYPE.
GLYPHS = {
    'P': ['fff.', 'f..f', 'f..f', 'fff.', 'f...', 'f...', 'f...'],
    'U': ['f..f', 'f..f', 'f..f', 'f..f', 'f..f', 'f..f', '.ff.'],
    'I': ['f', 'f', 'f', 'f', 'f', 'f', 'f'],
    'S': ['.fff', 'f...', 'f...', '.ff.', '...f', '...f', 'fff.'],
    'R': ['fff.', 'f..f', 'f..f', 'fff.', 'f..f', 'f..f', 'f..f'],
    'E': ['ffff', 'f...', 'f...', 'fff.', 'f...', 'f...', 'ffff'],
    'C': ['.ff.', 'f..f', 'f...', 'f...', 'f...', 'f..f', '.ff.'],
    '.': ['.', '.', '.', '.', '.', '.', 'f'],
}

def put_label(a, off, text):
    x0, y0 = xy(off)
    blk = a[y0:y0 + 12, x0:x0 + 48]
    pill = blk.copy()
    # pastille de base : la forme sombre de l'original sur les lignes 4-8, rien au-dessus/dessous
    base = np.zeros_like(pill)
    base[4:9] = np.where(pill[4:9] != 0, DARK, 0)
    fg = np.zeros(pill.shape, bool)
    width = sum(len(GLYPHS[c][0]) for c in text) + len(text) - 1
    cx = (40 - width) // 2
    for c in text:
        g = GLYPHS[c]
        for r, row in enumerate(g):
            for k, ch in enumerate(row):
                if ch == 'f':
                    fg[3 + r, cx + k] = True
        if c == 'É':
            pass
        cx += len(g[0]) + 1
    # accent aigu sur É (ligne 1-2)
    out = base.copy()
    outline = np.zeros_like(fg)
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            outline |= np.roll(np.roll(fg, dy, 0), dx, 1)
    out[outline] = DARK
    out[fg] = WHITE
    blk[:] = out
    return blk

def put_label_with_accent(a, off, text):
    """text peut contenir É : on dessine E puis un accent au-dessus."""
    plain = text.replace('É', 'E')
    blk = put_label(a, off, plain)
    if 'É' in text:
        i = text.index('É')
        cx = (40 - (sum(len(GLYPHS[c][0]) for c in plain) + len(plain) - 1)) // 2
        cx += sum(len(GLYPHS[c][0]) + 1 for c in plain[:i])
        # accent : 2 pixels en diagonale sur les lignes 1-2, contour sombre autour
        acc = [(1, cx + 2), (2, cx + 1)]
        for (r, c) in acc:
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    rr, cc = r + dy, c + dx
                    if 0 <= rr < 12 and blk[rr, cc] != WHITE:
                        blk[rr, cc] = DARK
        for (r, c) in acc:
            blk[r, c] = WHITE

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--ref', default='origin/master')
    args = ap.parse_args()
    raw = subprocess.run(['git', 'show', f'{args.ref}:{PNG}'], cwd=ROOT, capture_output=True, check=True).stdout
    im = Image.open(io.BytesIO(raw))
    pal = im.getpalette()
    a = np.array(im)
    for off, badge in BADGES.items():
        put_badge(a, off, badge, FAIRY_FRAME if badge == 'fairy' else None)
    put_label(a, 0xC0, 'PUISS.')
    put_label_with_accent(a, 0xC8, 'PRÉCIS.')
    out = Image.fromarray(a, 'P')
    out.putpalette(pal)
    out.save(ROOT / PNG, optimize=False)
    print('écrit', PNG)

if __name__ == '__main__':
    main()
