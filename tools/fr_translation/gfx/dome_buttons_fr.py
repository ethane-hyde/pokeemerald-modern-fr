#!/usr/bin/env python3
"""Francise graphics/battle_frontier/tourney_buttons.png (arbre du Dôme de Combat).

  CANCEL -> RETOUR, EXIT -> SORTIR   (états normal et sélectionné de chaque bouton)

Les boutons ne laissent que 23 px de texte : police étroite de 3 px (7 px de haut),
texte clair (index 4) avec une ombre d'un pixel à droite, comme l'original.
Repart du PNG d'origine (origin/master) : rejouable.
"""
import io
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import REPO  # noqa: E402

PNG = 'graphics/battle_frontier/tourney_buttons.png'
FG = 4

NARROW = {
    'R': ["##.", "#.#", "#.#", "##.", "#.#", "#.#", "#.#"],
    'E': ["###", "#..", "#..", "##.", "#..", "#..", "###"],
    'T': ["###", ".#.", ".#.", ".#.", ".#.", ".#.", ".#."],
    'O': ["###", "#.#", "#.#", "#.#", "#.#", "#.#", "###"],
    'U': ["#.#", "#.#", "#.#", "#.#", "#.#", "#.#", "###"],
    'S': ["###", "#..", "#..", "###", "..#", "..#", "###"],
    'I': ["#"] * 7,
}

# (première ligne du texte, mot, fond, ombre) pour les 4 boutons de 32x16 de la planche :
# sélectionné = fond vert (6) et ombre bleue (9) ; normal = fond bleu-gris (8) ou bleu-vert (2).
BUTTONS = [(5, 'RETOUR', 6, 9), (21, 'RETOUR', 8, 2), (69, 'SORTIR', 6, 9), (85, 'SORTIR', 2, 8)]
X0, X1 = 4, 28  # zone de texte (colonnes), bordures exclues


def main():
    data = subprocess.run(['git', '-C', str(REPO), 'show', f'origin/master:{PNG}'],
                          check=True, capture_output=True).stdout
    im = Image.open(io.BytesIO(data))
    for y0, word, bg, shadow in BUTTONS:
        for y in range(y0, y0 + 7):
            for x in range(X0, X1):
                im.putpixel((x, y), bg)
        width = sum(len(NARROW[c][0]) for c in word) + len(word) - 1
        x = X0 + (X1 - X0 - 1 - width) // 2
        pts = set()
        for ch in word:
            for r, row in enumerate(NARROW[ch]):
                for c, p in enumerate(row):
                    if p == '#':
                        pts.add((x + c, y0 + r))
            x += len(NARROW[ch][0]) + 1
        for (px, py) in pts:
            for q in ((px + 1, py),):
                if q not in pts and q[1] < y0 + 7 and q[0] < X1:
                    im.putpixel(q, shadow)
        for q in pts:
            im.putpixel(q, FG)
    im.save(REPO / PNG)
    print('écrit', PNG)


if __name__ == '__main__':
    main()
