#!/usr/bin/env python3
"""Francise le Passe Zone (graphics/frontier_pass/).

map_screen.png (carte de la Zone) :
  BATTLE FRONTIER -> ZONE DE COMBAT
bg.png (écran principal du Passe) :
  FRONTIER PASS   -> PASSE ZONE
  CANCEL          -> RETOUR (bouton normal et en surbrillance)
  petite Carte Dresseur : TRAINER CARD/NAME/MONEY/TIME, reportés depuis la grande carte
  déjà francisée au Lot 3 (map_and_card.png : CARTE DR., NOM, ARGENT, TEMPS).

Les lettres des titres sont reprises des titres d'origine ; Z, D, C, M (titres) et R, T, O, U
(bouton) sont dessinées dans le même style. Repart des PNG d'origine (origin/master).
"""
import io
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import REPO, Sheet, read_tilemap, compose, decompose  # noqa: E402

FP = 'graphics/frontier_pass/'

TITLE_EXTRA = {
    'Z': ["########", "########", "......##", ".....##.", ".....##.", "....##..", "...##...",
          "..##....", ".##.....", ".##.....", "##......", "########", "########"],
    'D': ["#######.", "########", "##....##", "##....##", "##....##", "##....##", "##....##",
          "##....##", "##....##", "##....##", "##....##", "##.#####", "#######."],
    'C': [".######", "#######", "##.....", "##.....", "##.....", "##.....", "##.....",
          "##.....", "##.....", "##.....", "##.....", "#######", ".######"],
    'M': ["##......##", "###....###", "####..####", "##.####.##", "##..##..##", "##......##",
          "##......##", "##......##", "##......##", "##......##", "##......##", "##......##",
          "##......##"],
}

# Bouton CANCEL : lettres de 6 px, traits de 2 px (#), coins adoucis (+).
BUTTON = {
    'R': ["####+.", "######", "##..##", "##..##", "#####+", "####+.", "##.##.", "##..##", "##..##"],
    'E': ["#####+", "#####+", "##....", "##....", "####+.", "##....", "##....", "#####+", "#####+"],
    'T': ["######", "######", "..##..", "..##..", "..##..", "..##..", "..##..", "..##..", "..##.."],
    'O': [".+##+.", "+####+", "##..##", "##..##", "##..##", "##..##", "##..##", "+####+", ".+##+."],
    'U': ["##..##", "##..##", "##..##", "##..##", "##..##", "##..##", "##..##", "+####+", ".+##+."],
}


def git_png(path, ref='origin/master'):
    data = subprocess.run(['git', '-C', str(REPO), 'show', f'{ref}:{path}'],
                          check=True, capture_output=True).stdout
    return Image.open(io.BytesIO(data))


def sheet_from_master(name):
    sheet = Sheet(REPO / FP / name)
    sheet.img = git_png(FP + name)
    return sheet


def cut_glyphs(img, y0, y1, fg, text, x0=0):
    """Découpe les lettres (pixels fg) d'un mot connu, de gauche à droite."""
    cols = [any(img.getpixel((x, y)) == fg for y in range(y0, y1)) for x in range(img.width)]
    font = {}
    x = x0
    for ch in text:
        while not cols[x]:
            x += 1
        s = x
        while x < img.width and cols[x]:
            x += 1
        font.setdefault(ch, [''.join('#' if img.getpixel((c, y)) == fg else '.' for c in range(s, x))
                             for y in range(y0, y1)])
    return font


def write_title(img, x, y0, y1, words, font, fg, bg):
    for y in range(y0, y1):
        for xx in range(img.width):
            img.putpixel((xx, y), bg)
    for word in words:
        for ch in word:
            for r, row in enumerate(font[ch]):
                for c, p in enumerate(row):
                    if p == '#':
                        img.putpixel((x + c, y0 + r), fg)
            x += len(font[ch][0]) + 1
        x += 4
    return x - 5


def map_screen():
    sheet = sheet_from_master('map_screen.png')
    tm = read_tilemap(REPO / FP / 'map_screen.bin')
    img, cells = compose(sheet, tm, 32, 2, 0, 16, 2)
    font = cut_glyphs(img, 2, 15, 1, 'BATTLEFRONTIER')
    font.update(TITLE_EXTRA)
    end = write_title(img, 2, 2, 15, ('ZONE', 'DE', 'COMBAT'), font, fg=1, bg=14)
    assert end <= img.width, end
    decompose(sheet, img, cells)
    sheet.save()


def main_screen():
    sheet = sheet_from_master('bg.png')
    pal = sheet.img.getpalette()
    tm = read_tilemap(REPO / FP / 'bg.bin')

    # Titre : colonnes 1-15 du tilemap (la colonne 0 et les suivantes sont une tuile de fond partagée)
    img, cells = compose(sheet, tm, 32, 1, 0, 15, 2)
    font = cut_glyphs(img, 2, 15, 1, 'FRONTIERPASS')
    font.update(TITLE_EXTRA)
    end = write_title(img, 4, 2, 15, ('PASSE', 'ZONE'), font, fg=1, bg=14)
    assert end <= img.width, end
    decompose(sheet, img, cells)

    # Bouton RETOUR : texte 4 (normal) ou 13 (surbrillance), adoucissement 3 / 12, fond 1
    for name, fg, soft in (('cancel', 4, 3), ('cancel_highlighted', 13, 12)):
        btm = read_tilemap(REPO / FP / f'{name}.bin')
        img, cells = compose(sheet, btm, 9, 0, 0, 9, 2)
        for y in range(3, 12):
            for x in range(16, 72):
                img.putpixel((x, y), 1)
        x = 17
        for ch in 'RETOUR':
            for r, row in enumerate(BUTTON[ch]):
                for c, p in enumerate(row):
                    if p != '.':
                        img.putpixel((x + c, 3 + r), fg if p == '#' else soft)
            x += 7
        decompose(sheet, img, cells)

    # Petite Carte Dresseur : bg.bin colonnes 16-29, lignes 9-17 ; elle se superpose à la grande
    # carte de map_and_card.png décalée de (32, 48). On y reporte les zones de texte.
    img, cells = compose(sheet, tm, 32, 16, 9, 14, 9)
    big = Image.open(REPO / FP / 'map_and_card.png').convert('RGB')
    for (x0, y0, x1, y1) in [(4, 14, 60, 20), (4, 22, 40, 29), (4, 32, 40, 39), (4, 42, 40, 49)]:
        for y in range(y0, y1):
            for x in range(x0, x1):
                want = big.getpixel((x + 32, y + 48))
                p = img.getpixel((x, y))
                if tuple(pal[p * 3:p * 3 + 3]) == want:
                    continue
                g = p // 16
                img.putpixel((x, y), min(range(g * 16, g * 16 + 16),
                                         key=lambda i: sum((pal[i * 3 + k] - want[k]) ** 2 for k in range(3))))
    decompose(sheet, img, cells)

    # La planche contient une seconde copie de la petite carte (animation de zoom),
    # 120 lignes plus haut et identique à la première : on y recopie le texte francisé.
    for y in range(192, 224):
        for x in range(5, 47):
            sheet.img.putpixel((x, y - 120), sheet.img.getpixel((x, y)))
    sheet.save()


def main():
    map_screen()
    main_screen()
    print('écrit', FP + 'map_screen.png', FP + 'bg.png')


if __name__ == '__main__':
    main()
