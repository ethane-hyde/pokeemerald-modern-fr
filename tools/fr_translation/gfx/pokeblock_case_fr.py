#!/usr/bin/env python3
"""Boîte Pokébloc : « FEEL » devient « ONCT. » (onctuosité, terme français des Pokéblocs).

Le libellé est dessiné dans graphics/pokeblock/menu.png (planche de 8 tuiles de large), dans le
cadre à gauche de la fenêtre du nombre (WIN_FEEL, colonne de tuiles 11). Il occupe les tuiles 25 à
29 et 33 à 37, qui ne servent qu'ici ; les tuiles 30 et 38 (sous la fenêtre du nombre, posées deux
fois par menu.bin) ne sont pas touchées. Intérieur du cadre : x 16 à 47, lignes 28 à 37.

Police du libellé : capitales de 5 x 9 px (index 9), ombre à droite et en dessous (index 11),
fond index 3. « ONCTUOSITÉ » ne tient pas (32 px de large) : abrégé comme INTEL. et ROBUS.

Idempotent. Usage : python3 tools/fr_translation/gfx/pokeblock_case_fr.py
"""
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from tilekit import REPO, draw_glyphs  # noqa: E402

MENU = REPO / 'graphics/pokeblock/menu.png'
FG, SHADOW, BG = 9, 11, 3
TEXT, X, Y = 'ONCT.', 16, 28
BOX = (16, 28, 48, 38)   # x0, y0, x1, y1 exclus

GLYPHS = {
    'O': [".###.", "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."],
    'N': ["#...#", "##..#", "##..#", "#.#.#", "#.#.#", "#.#.#", "#..##", "#..##", "#...#"],
    'C': [".####", "#....", "#....", "#....", "#....", "#....", "#....", "#....", ".####"],
    'T': ["#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."],
    '.': [".", ".", ".", ".", ".", ".", ".", ".", "#"],
}


def main():
    img = Image.open(MENU)
    pal = img.getpalette()
    x0, y0, x1, y1 = BOX
    for y in range(y0, y1):
        for x in range(x0, x1):
            img.putpixel((x, y), BG)
    end = draw_glyphs(img, X, Y, TEXT, GLYPHS, FG, shadow=SHADOW)
    assert end + 1 < x1, end
    img.putpalette(pal)
    img.save(MENU, optimize=False)


if __name__ == '__main__':
    main()
