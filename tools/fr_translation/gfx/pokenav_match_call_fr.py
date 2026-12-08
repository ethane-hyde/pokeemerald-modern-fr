#!/usr/bin/env python3
"""MATCH CALL -> MATCH PHONE dans le PokéNav (en-tête gauche et bouton du menu).

« Match Phone » est le terme des dialogues de la VF officielle (11 textes). Les lettres sont
reprises des en-têtes déjà francisés (Lot 4), pour garder exactement la même police :
lettres blanches (index 1), ombre (index 2) à droite et en dessous.

Les sprites sont découpés en morceaux : on les remet bout à bout (bande), on réécrit le mot,
puis on redécoupe. Repart des PNG d'origine (origin/master) : rejouable.
"""
import io
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import REPO  # noqa: E402

HEADER = 'graphics/pokenav/left_headers/match_call.png'
OPTION = 'graphics/pokenav/options/match_call.png'
FG, SHADOW = 1, 2


def git_png(ref, path):
    data = subprocess.run(['git', '-C', str(REPO), 'show', f'{ref}:{path}'],
                          check=True, capture_output=True).stdout
    return Image.open(io.BytesIO(data))


# En-tête 64x64 : [0:64, 0:32] puis [0:32, 32:64] affiché à sa droite -> bande 96x32.
def header_to_strip(im):
    s = Image.new('P', (96, 32))
    s.putpalette(im.getpalette())
    s.paste(im.crop((0, 0, 64, 32)), (0, 0))
    s.paste(im.crop((0, 32, 32, 64)), (64, 0))
    return s


def strip_to_header(s, im):
    im = im.copy()
    im.paste(s.crop((0, 0, 64, 32)), (0, 0))
    im.paste(s.crop((64, 0, 96, 32)), (0, 32))
    return im


# Bouton 32x64 : quatre morceaux 32x16 côte à côte -> bande 128x16.
def option_to_strip(im):
    s = Image.new('P', (128, 16))
    s.putpalette(im.getpalette())
    for k in range(4):
        s.paste(im.crop((0, 16 * k, 32, 16 * k + 16)), (32 * k, 0))
    return s


def strip_to_option(s, im):
    im = im.copy()
    for k in range(4):
        im.paste(s.crop((32 * k, 0, 32 * k + 32, 16)), (0, 16 * k))
    return im


def segment(strip, y0, y1, x0, text):
    """Découpe les lettres (pixels FG) d'un mot connu, de gauche à droite, à partir de x0."""
    cols = []
    for x in range(x0, strip.width):
        cols.append(any(strip.getpixel((x, y)) == FG for y in range(y0, y1)))
    glyphs = {}
    letters = [c for c in text if c != ' ']
    x = 0
    for ch in letters:
        while not cols[x]:
            x += 1
        start = x
        while x < len(cols) and cols[x]:
            x += 1
        g = [[strip.getpixel((x0 + cx, y)) == FG for cx in range(start, x)] for y in range(y0, y1)]
        glyphs.setdefault(ch, g)
    return glyphs


def build_font():
    hdr = lambda n: header_to_strip(git_png('origin/fr', f'graphics/pokenav/left_headers/{n}.png'))
    font = {}
    font.update(segment(hdr('main_menu'), 7, 16, 12, 'MENUPRINC'))
    font.update(segment(hdr('condition'), 7, 16, 12, 'CONDITION'))
    font.update(segment(header_to_strip(git_png('origin/master', HEADER)), 7, 16, 12, 'MATCHCALL'))
    return font


def write_word(strip, x, y, word, font, bg, clear):
    cx0, cy0, cx1, cy1 = clear
    for yy in range(cy0, cy1):
        for xx in range(cx0, cx1):
            strip.putpixel((xx, yy), bg)
    pts = set()
    for ch in word:
        if ch == ' ':
            x += 3
            continue
        g = font[ch]
        for r, row in enumerate(g):
            for c, on in enumerate(row):
                if on:
                    pts.add((x + c, y + r))
        x += len(g[0]) + 1
    for (px, py) in pts:
        for q in ((px + 1, py), (px, py + 1), (px + 1, py + 1)):
            if q not in pts:
                strip.putpixel(q, SHADOW)
    for q in pts:
        strip.putpixel(q, FG)
    return x


def main():
    font = build_font()
    word = 'MATCH PHONE'

    im = git_png('origin/master', HEADER)
    s = header_to_strip(im)
    end = write_word(s, 15, 7, word, font, bg=8, clear=(14, 7, 86, 17))
    assert end <= 86, end
    strip_to_header(s, im).save(REPO / HEADER)

    im = git_png('origin/master', OPTION)
    s = option_to_strip(im)
    end = write_word(s, 16, 4, word, font, bg=4, clear=(15, 4, 128, 14))
    assert end <= 120, end
    strip_to_option(s, im).save(REPO / OPTION)
    print('écrit', HEADER, OPTION)


if __name__ == '__main__':
    main()
