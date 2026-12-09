#!/usr/bin/env python3
"""POKéMON NAVIGATOR -> NAVIGATEUR POKéMON dans l'en-tête du PokéNav (graphics/pokenav/header.*).

C'est la forme longue de « PokéNav » ; le dialogue de M. Rochard (Devon SARL, 3e étage) dit déjà
« un Navigateur Pokémon ou PokéNav pour faire plus court ».

Le texte est écrit deux fois sur le BG0 du PokéNav :
  * en grand (lignes 0-1 du tilemap) : chaque lettre occupe exactement une colonne de tuiles
    (8 px de pas, 16 px de haut). On recopie les colonnes des lettres existantes et on
    dessine E et U dans le même style (traits de 2 px, lettres carrées comme le O) ;
  * en petit (lignes 22-23, à droite de la barre d'aide) : police proportionnelle, lettres
    blanches (index 1) et ombre (index 5) à droite, en dessous et en diagonale. Les lettres
    sont découpées dans le texte d'origine, E et U sont dessinés comme le O, et le texte reste
    calé à droite au même endroit, sans déborder sur la barre d'aide (colonnes 1-16).

Le français demande 56 tuiles au lieu de 53. La planche passe donc à 56 tuiles sur une rangée
(règle -num_tiles 56 de graphics_file_rules.mk) et la fenêtre de la barre d'aide, qui suit les
tuiles de l'en-tête dans le même bloc de VRAM, commence à 0x38 au lieu de 0x36
(sHelpBarWindowTemplate, src/pokenav_main_menu.c). Le tilemap du BG0 est à la tuile 320
(mapBaseIndex 5) : la place ne manque pas.

Repart des fichiers d'origine (origin/master) : rejouable.
Usage : python3 tools/fr_translation/gfx/pokenav_header_fr.py [--preview apercu.png]
"""
import struct
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import REPO, Sheet, compose, render_rgb, retile, write_tilemap  # noqa: E402

PNG = 'graphics/pokenav/header.png'
BIN = 'graphics/pokenav/header.bin'
MAP_W = 32
NUM_TILES = 0x38  # = baseBlock de la barre d'aide = -num_tiles de la règle Makefile
FG, SHADOW = 1, 5
HELP_BAR_END_X = 17 * 8  # la barre d'aide occupe les colonnes 1-16 des lignes 22-23


def git_bytes(ref, path):
    return subprocess.run(['git', '-C', str(REPO), 'show', f'{ref}:{path}'],
                          check=True, capture_output=True).stdout


# --- Grand texte -------------------------------------------------------------------------

BIG_E = ['#######', '#######', '##.....', '##.....', '##.....', '##.....',
         '######.', '######.', '##.....', '##.....', '##.....', '#######', '#######']
BIG_U = ['##...##'] * 11 + ['#######', '#######']


def big_columns(img):
    """Colonnes de 8x16 px des lettres de « POKéMON  NAVIGATOR » (x = 24 + 8k et 96 + 8k)."""
    cols = {}
    for k, ch in enumerate('POKéMON'):
        cols.setdefault(ch, img.crop((24 + 8 * k, 0, 32 + 8 * k, 16)))
    for k, ch in enumerate('NAVIGATOR'):
        cols.setdefault(ch, img.crop((96 + 8 * k, 0, 104 + 8 * k, 16)))
    cols[' '] = img.crop((80, 0, 88, 16))
    return cols


def big_letter(blank, rows):
    """Lettre dessinée sur une colonne vide : 13 lignes (y = 3..15) de 7 px, comme les autres."""
    im = blank.copy()
    for y, line in enumerate(rows):
        for x, c in enumerate(line):
            if c == '#':
                im.putpixel((x, 3 + y), FG)
    return im


# --- Petit texte -------------------------------------------------------------------------

# Ligne 0 vide (réservée à l'accent du é), capitales carrées de 4 px comme le O.
SMALL_E = ['....', '####', '#...', '#...', '###.', '#...', '#...', '####']
SMALL_U = ['....'] + ['#..#'] * 6 + ['####']


def small_glyphs(img, y0, y1, x0, text):
    """Découpe les lettres (pixels FG) d'un texte connu, de gauche à droite, à partir de x0.
    Renvoie les glyphes et les abscisses de début / fin (exclue) de chaque lettre."""
    on = lambda x: any(img.getpixel((x, y)) == FG for y in range(y0, y1))
    glyphs, starts, ends, x = {}, [], [], x0
    for ch in text.replace(' ', ''):
        while not on(x):
            x += 1
        s = x
        while on(x):
            x += 1
        starts.append(s)
        ends.append(x)
        glyphs.setdefault(ch, [''.join('#' if img.getpixel((cx, y)) == FG else '.'
                                       for cx in range(s, x)) for y in range(y0, y1)])
    return glyphs, starts, ends


def small_width(text, glyphs, space):
    return sum(space if c == ' ' else len(glyphs[c][0]) + 1 for c in text) - 1


def draw_small(img, x, y, text, glyphs, space):
    pts = set()
    for ch in text:
        if ch == ' ':
            x += space
            continue
        for r, row in enumerate(glyphs[ch]):
            for c, p in enumerate(row):
                if p == '#':
                    pts.add((x + c, y + r))
        x += len(glyphs[ch][0]) + 1
    for px, py in pts:
        for q in ((px + 1, py), (px, py + 1), (px + 1, py + 1)):
            if q not in pts:
                img.putpixel(q, SHADOW)
    for q in pts:
        img.putpixel(q, FG)


def main():
    # Planche d'origine (53 tuiles sur une rangée), élargie à NUM_TILES tuiles.
    (REPO / PNG).write_bytes(git_bytes('origin/master', PNG))
    sheet = Sheet(REPO / PNG)
    assert sheet.th == 1 and sheet.tw == 53, (sheet.tw, sheet.th)
    wide = Image.new('P', (NUM_TILES * 8, 8), 0)
    wide.putpalette(sheet.img.getpalette())
    wide.paste(sheet.img, (0, 0))
    sheet.img, sheet.tw = wide, NUM_TILES
    data = git_bytes('origin/master', BIN)
    tmap = list(struct.unpack('<%dH' % (len(data) // 2), data))

    # Grand texte : lignes 0-1. Même marge gauche (3 colonnes) et même blanc entre les mots.
    top, _ = compose(sheet, tmap, MAP_W, 0, 0, 30, 2)
    cols = big_columns(top)
    cols['E'] = big_letter(cols[' '], BIG_E)
    cols['U'] = big_letter(cols[' '], BIG_U)
    new_top = top.copy()
    text = 'NAVIGATEUR  POKéMON'
    assert 3 + len(text) <= 30
    for c in range(3, 30):
        new_top.paste(cols[' '], (8 * c, 0))
    for k, ch in enumerate(text):
        new_top.paste(cols[ch], (8 * (3 + k), 0))

    # Petit texte : lignes 22-23 (y 0-15 de la zone), lettres sur y 4..11.
    bot, _ = compose(sheet, tmap, MAP_W, 0, 22, 30, 2)
    glyphs, starts, ends = small_glyphs(bot, 4, 12, HELP_BAR_END_X, 'POKéMON NAVIGATOR')
    space = starts[7] - ends[6] - 1  # blanc entre « POKéMON » et « NAVIGATOR »
    glyphs['E'], glyphs['U'] = SMALL_E, SMALL_U
    text = 'NAVIGATEUR POKéMON'
    x = ends[-1] - small_width(text, glyphs, space)  # même bord droit que l'original
    assert x >= HELP_BAR_END_X, (x, "déborde sur la barre d'aide")
    new_bot = bot.copy()
    bg = bot.getpixel((HELP_BAR_END_X, 8))
    for yy in range(3, 14):
        for xx in range(HELP_BAR_END_X, 30 * 8):
            new_bot.putpixel((xx, yy), bg)
    draw_small(new_bot, x, 4, text, glyphs, space)

    new = retile(sheet, {'h': (tmap, MAP_W)}, [('h', 0, 0, new_top), ('h', 0, 22, new_bot)],
                 NUM_TILES)
    assert sheet.th == 1
    last = max(e & 0x3FF for e in tmap)
    sheet.save(REPO / PNG)
    write_tilemap(REPO / BIN, tmap)
    print(f'écrit {PNG} et {BIN} : {new} tuiles neuves, dernière tuile 0x{last:02x} '
          f'(< 0x{NUM_TILES:02x}), petit texte x = {x}')
    if '--preview' in sys.argv:
        out = sys.argv[sys.argv.index('--preview') + 1]
        a, _ = compose(Sheet(REPO / PNG), tmap, MAP_W, 0, 0, 30, 24)
        render_rgb(a, 3).save(out)


if __name__ == '__main__':
    main()
