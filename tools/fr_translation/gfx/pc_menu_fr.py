#!/usr/bin/env python3
"""Francise graphics/pokemon_storage/menu.png (boutons du PC de stockage).

  PKMN DATA     -> INFOS       (pkmn_data.bin, versions normale et grisée sur les mêmes tuiles)
  CLOSE BOX     -> FERMER      (close_box_button.bin, normal et sélectionné)
  PARTY POKéMON -> ÉQUIPE      (party_menu.bin, onglet du bas)
  CANCEL        -> RETOUR      (party_menu.bin, bouton de l'équipe ; T étroit pour tenir en 30 px)

Repart toujours de la planche d'origine (origin/master) pour être rejouable.
Usage : python3 tools/fr_translation/gfx/pc_menu_fr.py [--preview fichier.png]
"""
import io
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import REPO, Sheet, read_tilemap, compose, decompose, draw_text, text_width, fill, render_rgb  # noqa: E402

PNG = 'graphics/pokemon_storage/menu.png'
BASE = 256  # la planche est chargée à la tuile 256 du BG1


def master_png(path):
    data = subprocess.run(['git', '-C', str(REPO), 'show', f'origin/master:{path}'],
                          check=True, capture_output=True).stdout
    return Image.open(io.BytesIO(data))


def tmap(name):
    return read_tilemap(REPO / f'graphics/pokemon_storage/{name}.bin')


def retext(sheet, tm, map_w, region, box, bg, text, **style):
    """Recompose region=(x,y,w,h) en tuiles, efface box (pixels, relatif à la région) avec bg,
    y centre le texte, puis réécrit les tuiles."""
    x0, y0, w, h = region
    img, cells = compose(sheet, tm, map_w, x0, y0, w, h, BASE)
    fill(img, box, bg)
    bold = style.pop('bold', False)
    tw = bold_width(text) if bold else text_width(text)
    bx0, by0, bx1, _ = box
    x = bx0 + (bx1 - bx0 - tw) // 2
    y = style.pop('y')
    if bold:
        draw_bold(img, x, by0 + y, text, **style)
    else:
        draw_text(img, x, by0 + y, text, **style)
    decompose(sheet, img, cells)
    return img


BOLD = {  # lettres grasses (fûts de 2 px), 7 px de haut, dans le style de « PKMN DATA »
    'I': ["##"] * 7,
    'N': ["##..##", "###.##", "######", "##.###", "##..##", "##..##", "##..##"],
    'F': ["#####", "##...", "##...", "####.", "##...", "##...", "##..."],
    'O': [".####.", "##..##", "##..##", "##..##", "##..##", "##..##", ".####."],
    'S': [".#####", "##....", "##....", ".####.", "....##", "....##", "#####."],
}


def bold_width(text):
    return sum(len(BOLD[c][0]) + 1 for c in text) - 1


def draw_bold(img, x, y, text, rows, outline):
    """Lettres grasses en dégradé vertical (rows = index par ligne), contour 1 px."""
    pts = set()
    cx = x
    for ch in text:
        for r, line in enumerate(BOLD[ch]):
            for c, p in enumerate(line):
                if p == '#':
                    pts.add((cx + c, y + r))
        cx += len(BOLD[ch][0]) + 1
    for (px, py) in pts:
        for ox in (-1, 0, 1):
            for oy in (-1, 0, 1):
                q = (px + ox, py + oy)
                if q not in pts:
                    img.putpixel(q, outline)
    for (px, py) in pts:
        img.putpixel((px, py), rows[py - y])


def main():
    sheet = Sheet(REPO / PNG)
    sheet.img = master_png(PNG)
    shots = []

    # PKMN DATA : 8x2 tuiles (les lignes 2-3 du tilemap réutilisent les mêmes tuiles en gris).
    # Fond 2, contour 3, dégradé blanc (14) -> jaune (10) -> orange (5).
    shots.append(retext(sheet, tmap('pkmn_data'), 8, (0, 0, 8, 2), (3, 4, 61, 14), 2, 'INFOS',
                        bold=True, y=1, rows=[14, 14, 14, 10, 10, 5, 5], outline=3))

    # CLOSE BOX : 9x2 (normal) puis 9x2 (sélectionné, autres tuiles). Texte 14, ombre 9, fond 8.
    cb = tmap('close_box_button')
    shots.append(retext(sheet, cb, 9, (0, 0, 9, 2), (4, 4, 66, 13), 8, 'FERMER',
                        y=1, fg=14, shadow=9))
    # version grisée (bouton inactif) : texte 9 sans ombre sur fond 8
    shots.append(retext(sheet, cb, 9, (0, 2, 9, 2), (4, 4, 67, 13), 8, 'FERMER',
                        y=1, fg=9))

    # PARTY POKéMON (onglet) : party_menu.bin 12x22, lignes 20-21. Texte 24, ombre 23, fond 30.
    pm = tmap('party_menu')
    shots.append(retext(sheet, pm, 12, (0, 20, 12, 2), (4, 3, 67, 12), 30, 'ÉQUIPE',
                        y=1, fg=24, shadow=23))
    # CANCEL : party_menu.bin, colonnes 7-10, lignes 17-18. Texte 24, ombre 23, fond 22.
    shots.append(retext(sheet, pm, 12, (7, 17, 5, 2), (1, 3, 31, 13), 22, 'REŦOUR',
                        y=1, fg=24, shadow=23))

    sheet.save()
    if '--preview' in sys.argv:
        out = sys.argv[sys.argv.index('--preview') + 1]
        ims = [render_rgb(i, 4) for i in shots]
        W = max(i.width for i in ims)
        H = sum(i.height + 8 for i in ims)
        o = Image.new('RGB', (W, H), (255, 0, 255))
        yy = 0
        for i in ims:
            o.paste(i, (0, yy))
            yy += i.height + 8
        o.save(out)
    print('écrit', PNG)


if __name__ == '__main__':
    main()
