#!/usr/bin/env python3
"""Pokédex HGSS : liste et écran de recherche.

- Liste (HGSS_tileset_menu_list.png + HGSS_tilemap_list_screen.bin) : SEARCH sous le bouton
  SELECT -> FILTRE (même mot que le sprite déjà francisé de l'écran d'infos).
- Menu START de la liste (HGSS_tilemap_start_menu*.bin) : BACK TO LIST / LIST TOP / LIST BOTTOM /
  BACK TO POKéDEX / CLOSE POKéDEX -> RETOUR LISTE / HAUT DE LISTE / BAS DE LISTE /
  RETOUR POKéDEX / FERMER POKéDEX.
- Recherche (HGSS_tileset_menu_search.png + HGSS_tilemap_search_screen_{hoenn,national}.bin) :
  SEARCH / SHIFT / CANCEL -> FILTRE / TRIER / RETOUR ; NAME / COLOR / ORDER -> NOM / COUL. /
  ORDRE (TYPE, MODE et OK restent).

Les libellés anglais partagent des tuiles (« LIST » en tête de deux lignes, bords de boutons…) :
les zones sont donc redessinées puis réaffectées à des tuiles propres (tilekit.retile), ce qui
modifie aussi les tilemaps .bin. Les deux planches sont chargées avec une taille fixe de 0x2000
octets (256 tuiles) dans un bloc de caractères où rien d'autre n'est chargé au-delà : elles
peuvent grandir jusqu'à 256 tuiles.

Les lettres sont découpées dans les libellés d'origine ; celles qui manquent sont dessinées dans
le même style. Repart des fichiers d'origine (origin/master), donc relançable.
"""
import argparse
import io
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import (REPO, Sheet, compose, read_tilemap, write_tilemap, retile,  # noqa: E402
                     draw_glyphs, glyphs_width, fill, render_rgb)

H = 'graphics/pokedex/hgss/'
REF = 'origin/master'
MAX_TILES = 256


def git_bytes(rel):
    return subprocess.run(['git', '-C', str(REPO), 'show', f'{REF}:{rel}'],
                          check=True, capture_output=True).stdout


def load_sheet(name):
    s = Sheet.__new__(Sheet)
    s.path = REPO / H / name
    s.img = Image.open(io.BytesIO(git_bytes(H + name)))
    s.img.load()
    s.tw, s.th = s.img.width // 8, s.img.height // 8
    return s


def load_map(name):
    data = git_bytes(H + name)
    import struct
    return list(struct.unpack('<%dH' % (len(data) // 2), data)), 32


def cut(img, r0, r1, c0, c1, fg, text):
    """Découpe les lettres de text (sans espaces) dans img, lignes r0..r1, colonnes c0..c1."""
    cols = [any(img.getpixel((x, y)) % 16 == fg for y in range(r0, r1)) for x in range(c0, c1)]
    segs, cur = [], None
    for i, h in enumerate(cols + [False]):
        if h and cur is None:
            cur = i
        if not h and cur is not None:
            segs.append((cur + c0, i + c0))
            cur = None
    letters = text.replace(' ', '')
    assert len(segs) == len(letters), (text, segs)
    return {ch: [''.join('#' if img.getpixel((x, y)) % 16 == fg else '.' for x in range(a, b))
                 for y in range(r0, r1)] for ch, (a, b) in zip(letters, segs)}


# --- Liste ----------------------------------------------------------------------------------
# Police du menu START (5x9, texte 15, ombre 3, fond 1)
MENU_EXTRA = {
    'R': ["####.", "#...#", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#", "#...#"],
    'U': ["#...#", "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."],
    'H': ["#...#", "#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#", "#...#"],
    'F': ["#####", "#....", "#....", "#....", "####.", "#....", "#....", "#....", "#...."],
}
MENU_MAIN = ['RETOUR LISTE', 'HAUT DE LISTE', 'BAS DE LISTE', 'FERMER POKéDEX']
MENU_RESULTS = ['RETOUR LISTE', 'HAUT DE LISTE', 'BAS DE LISTE', 'RETOUR POKéDEX', 'FERMER POKéDEX']

# Police du libellé sous SELECT (4x9, texte 15, ombre 4, fond 1 ; ligne de quadrillage en y=16)
SEL_EXTRA = {
    'F': ["####", "#...", "#...", "#...", "###.", "#...", "#...", "#...", "#..."],
    'I': ["###", ".#.", ".#.", ".#.", ".#.", ".#.", ".#.", ".#.", "###"],
    'L': ["#...", "#...", "#...", "#...", "#...", "#...", "#...", "#...", "####"],
    'T': ["#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."],
}


def do_list():
    sheet = load_sheet('HGSS_tileset_menu_list.png')
    names = ['HGSS_tilemap_list_screen.bin', 'HGSS_tilemap_list_screen_underlay.bin',
             'HGSS_tilemap_start_menu.bin', 'HGSS_tilemap_start_menu_search_results.bin']
    maps = {n: load_map(n) for n in names}
    edits, previews = [], []

    # SEARCH -> FILTRE (zone colonnes 17-22, lignes 17-19 du tilemap)
    img, _ = compose(sheet, maps[names[0]][0], 32, 17, 17, 6, 3)
    g = cut(img, 14, 23, 13, 46, 15, 'SEARCH')
    g.update(SEL_EXTRA)
    for y in range(14, 24):
        for x in range(13, 46):
            img.putpixel((x, y), 4 if y == 16 else 1)
    w = glyphs_width('FILTRE', g)
    draw_glyphs(img, 14 + (31 - (w + 1)) // 2 + 1, 14, 'FILTRE', g, 15, shadow=4)
    edits.append((names[0], 17, 17, img))
    previews.append(img)

    # Menu START (zone colonnes 16-28, lignes 0-11)
    ref, _ = compose(sheet, maps[names[3]][0], 32, 16, 0, 13, 12)
    g = {}
    for i, txt in enumerate(['BACK TO LIST', 'LIST TOP', 'LIST BOTTOM', 'BACK TO POKéDEX', 'CLOSE POKéDEX']):
        g.update(cut(ref, 8 + 16 * i + 3, 8 + 16 * i + 12, 12, 104, 15, txt))
    g.update(MENU_EXTRA)
    for name, lines in ((names[2], MENU_MAIN), (names[3], MENU_RESULTS)):
        img, _ = compose(sheet, maps[name][0], 32, 16, 0, 13, 12)
        fill(img, (8, 8, 104, 8 + 16 * len(lines)), 1)
        for i, txt in enumerate(lines):
            assert 16 + glyphs_width(txt, g) + 1 <= 104, txt
            draw_glyphs(img, 16, 8 + 16 * i + 3, txt, g, 15, shadow=3)
        edits.append((name, 16, 0, img))
        previews.append(img)

    new = retile(sheet, maps, edits, MAX_TILES)
    return sheet, maps, new, previews


# --- Recherche ------------------------------------------------------------------------------
# Police des boutons (5x7 ; variante étroite 4x7 pour les mots de 6 lettres), texte 3,
# ombre b (boutons orange, fond a) ou 9 (boutons verts, fond 8).
BTN_EXTRA = {
    'U': ["#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."],
    '.': [".", ".", ".", ".", ".", ".", "#"],
}
NARROW_EXTRA = {
    'F': ["####", "#...", "#...", "###.", "#...", "#...", "#..."],
    'I': ["###", ".#.", ".#.", ".#.", ".#.", ".#.", "###"],
    'O': [".##.", "#..#", "#..#", "#..#", "#..#", "#..#", ".##."],
    'U': ["#..#", "#..#", "#..#", "#..#", "#..#", "#..#", ".##."],
}
# (x du bouton, y du texte, ancien libellé, nouveau libellé) ; intérieur du bouton : x+4 .. x+35
BUTTONS = [(0, 4, 'SEARCH', 'FILTRE'), (48, 4, 'SHIFT', 'TRIER'), (96, 4, 'CANCEL', 'RETOUR'),
           (0, 20, 'NAME', 'NOM'), (0, 36, 'COLOR', 'COUL.'), (0, 68, 'ORDER', 'ORDRE')]


def do_search():
    sheet = load_sheet('HGSS_tileset_menu_search.png')
    names = ['HGSS_tilemap_search_screen_hoenn.bin', 'HGSS_tilemap_search_screen_national.bin']
    maps = {n: load_map(n) for n in names}
    ref, _ = compose(sheet, maps[names[1]][0], 32, 0, 0, 17, 14)
    wide, narrow = {}, {}
    for bx, y, old, _ in BUTTONS + [(0, 52, 'TYPE', ''), (0, 84, 'MODE', '')]:
        (narrow if len(old) == 6 else wide).update(cut(ref, y, y + 7, bx + 4, bx + 36, 3, old))
    wide.update(BTN_EXTRA)
    narrow = {**wide, **narrow, **NARROW_EXTRA, 'T': wide['T']}
    edits, previews = [], []
    for name in names:
        img, _ = compose(sheet, maps[name][0], 32, 0, 0, 17, 14)
        for bx, y, old, new in BUTTONS:
            assert cut(img, y, y + 7, bx + 4, bx + 36, 3, old)  # le libellé attendu est bien là
            bg = img.getpixel((bx + 4, y))
            shadow = {0xa: 0xb, 0x8: 0x9}[bg % 16]
            fill(img, (bx + 4, y, bx + 36, y + 8), bg)
            g = narrow if len(new) == 6 else wide
            w = glyphs_width(new, g)
            assert w + 1 <= 32, new
            draw_glyphs(img, bx + 4 + (32 - (w + 1)) // 2, y, new, g, 3, shadow=shadow)
        edits.append((name, 0, 0, img))
        previews.append(img)
    new = retile(sheet, maps, edits, MAX_TILES)
    return sheet, maps, new, previews


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--preview', help='planche de contrôle (PNG)')
    args = ap.parse_args()
    shots = []
    for fn, png in ((do_list, 'HGSS_tileset_menu_list.png'), (do_search, 'HGSS_tileset_menu_search.png')):
        sheet, maps, new, previews = fn()
        sheet.save(REPO / H / png)
        for name, (tm, _) in maps.items():
            write_tilemap(REPO / H / name, tm)
        print(f'{png}: {new} tuiles neuves, planche {sheet.tw * sheet.th} tuiles')
        # Contrôle : les tilemaps réécrits redonnent bien les zones dessinées
        for name, (tm, _) in maps.items():
            img, _ = compose(sheet, tm, 32, 0, 0, 32, len(tm) // 32)
            shots.append(img)
    if args.preview:
        out = Image.new('RGB', (256 * 2 * 3, sum(s.height for s in shots[::2]) * 3 + 60))
        y = 0
        for i in range(0, len(shots), 2):
            for k in (0, 1):
                if i + k < len(shots):
                    out.paste(render_rgb(shots[i + k], 3).crop((0, 0, 768, shots[i + k].height * 3)), (768 * k, y))
            y += shots[i].height * 3 + 10
        out.save(args.preview)


if __name__ == '__main__':
    main()
