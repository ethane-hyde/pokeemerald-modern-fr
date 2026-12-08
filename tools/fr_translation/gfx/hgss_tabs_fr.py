#!/usr/bin/env python3
"""Onglets du Pokédex HGSS : AREA -> ZONE, EVO -> ÉVO, CRY -> CRI, SIZE -> TAILLE
(INFO et STATS restent tels quels).

La barre d'onglets est la ligne 0-1 des tilemaps de chaque écran. Les planches se superposent
en VRAM : menu1 (Infos, Stats, et la barre de l'écran Zone : HGSS_SelectBar.bin), menu2 chargé
par-dessus pour Évolution/Formes, menu3 par-dessus menu2 pour Cri/Taille. Chaque libellé reste
dans les colonnes de tuiles de l'original, si bien que les tuiles partagées entre écrans gardent
le même contenu : ZONE en colonnes 7-10, ÉVO en 17-19, CRI + TAILLE en 20-27 (CRI et SIZE
occupaient déjà ces 8 tuiles ; TAILLE, plus long, y tient en serrant CRI).

Les lettres sont découpées dans la barre d'origine ; L et l'accent de É sont dessinés.
Repart des PNG d'origine (origin/master).
"""
import io
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import REPO, read_tilemap, compose, decompose  # noqa: E402

H = 'graphics/pokedex/hgss/'
BG = 7
DIM = (6, 9)       # texte, contour (onglet inactif)
HI = (1, 15)       # texte, contour (onglet actif)
Y0 = 3             # première ligne des lettres


class Sheet:
    def __init__(self, name):
        self.path = REPO / H / name
        data = subprocess.run(['git', '-C', str(REPO), 'show', f'origin/master:{H}{name}'],
                              check=True, capture_output=True).stdout
        self.img = Image.open(io.BytesIO(data))
        self.tw, self.th = self.img.width // 8, self.img.height // 8

    def tile(self, n):
        x, y = (n % self.tw) * 8, (n // self.tw) * 8
        return [[self.img.getpixel((x + i, y + j)) for i in range(8)] for j in range(8)]

    def set_tile(self, n, t):
        x, y = (n % self.tw) * 8, (n // self.tw) * 8
        for j in range(8):
            for i in range(8):
                self.img.putpixel((x + i, y + j), t[j][i])


class Vram:
    """Superposition de planches : la première qui contient la tuile n la fournit."""

    def __init__(self, layers):
        self.layers = layers
        self.img = layers[-1].img
        self.tw, self.th = 16, 16

    def owner(self, n):
        return next(L for L in self.layers if n < L.tw * L.th)

    def tile(self, n):
        return self.owner(n).tile(n)

    def set_tile(self, n, t):
        self.owner(n).set_tile(n, t)


def cut_font(img):
    """Découpe les lettres (pixels de texte) des libellés de la barre d'Infos d'origine."""
    font = {}

    def cut(x0, x1, fg, text):
        cols = [x for x in range(x0, x1) if any(img.getpixel((x, y)) == fg for y in range(2, 13))]
        groups, cur = [], [cols[0]]
        for x in cols[1:]:
            if x == cur[-1] + 1:
                cur.append(x)
            else:
                groups.append(cur)
                cur = [x]
        groups.append(cur)
        assert len(groups) == len(text), (text, len(groups))
        for ch, g in zip(text, groups):
            font.setdefault(ch, [[img.getpixel((x, y)) == fg for x in range(g[0], g[-1] + 1)]
                                 for y in range(Y0, 13)])

    cut(16, 48, HI[0], 'INFO')
    cut(48, 128, DIM[0], 'AREASTATS')
    cut(128, 224, DIM[0], 'EVOCRYSIZE')
    rows = 13 - Y0
    L = ["##....", "##....", "##....", "##....", "##....", "##....", "######", "######"]
    font['L'] = [[c == '#' for c in r] for r in L] + [[False] * 6] * (rows - len(L))
    return font


def draw(img, x, word, font, colors):
    fg, outline = colors
    pts = set()
    for ch in word:
        accent = ch == 'É'
        g = font['E' if accent else ch]
        for r, row in enumerate(g):
            for c, on in enumerate(row):
                if on:
                    pts.add((x + c, Y0 + r))
        if accent:  # accent aigu sur deux lignes au-dessus de la lettre
            pts.update({(x + 3, 1), (x + 4, 1), (x + 4, 0), (x + 5, 0)})
        x += len(g[0]) + 1
    for (px, py) in pts:
        for ox in (-1, 0, 1):
            for oy in (-1, 0, 1):
                q = (px + ox, py + oy)
                if q not in pts and q[1] >= 0:
                    img.putpixel(q, outline)
    for q in pts:
        img.putpixel(q, fg)


def width(word, font):
    return sum(len(font['E' if c == 'É' else c][0]) for c in word) + len(word) - 1


def relabel(vram, tm, active, font):
    img, cells = compose(vram, tm, 32, 0, 0, 30, 2)
    for (x0, x1) in ((56, 88), (136, 160), (160, 224)):
        for y in range(0, 13):
            for x in range(x0, x1):
                img.putpixel((x, y), BG)
    col = lambda w: HI if w == active else DIM
    draw(img, 56 + (32 - width('ZONE', font)) // 2, 'ZONE', font, col('ZONE'))
    draw(img, 136 + (24 - width('ÉVO', font)) // 2, 'ÉVO', font, col('ÉVO'))
    w_cri, w_taille = width('CRI', font), width('TAILLE', font)
    gap = (64 - 4 - w_cri - w_taille) // 3       # 4 px de contours, le reste réparti
    x_cri = 160 + 1 + gap
    x_taille = x_cri + w_cri + 2 + gap
    assert x_taille + w_taille + 1 <= 224, (x_cri, x_taille, w_taille)
    draw(img, x_cri, 'CRI', font, col('CRI'))
    draw(img, x_taille, 'TAILLE', font, col('TAILLE'))
    return img, cells


def main():
    m1, m2, m3 = Sheet('HGSS_tileset_menu1.png'), Sheet('HGSS_tileset_menu2.png'), Sheet('HGSS_tileset_menu3.png')
    tm = lambda n: read_tilemap(REPO / H / f'{n}.bin')
    info_img, _ = compose(Vram([m1]), tm('HGSS_tilemap_info_screen'), 32, 0, 0, 30, 2)
    font = cut_font(info_img)

    screens = [  # (vram, tilemap, onglet actif)
        (Vram([m1]), 'HGSS_tilemap_info_screen', 'INFO'),
        (Vram([m1]), 'HGSS_tilemap_stats_screen', 'STATS'),
        (Vram([m1]), 'HGSS_SelectBar', 'ZONE'),
        (Vram([m2, m1]), 'HGSS_tilemap_evo_screen', 'ÉVO'),
        (Vram([m2, m1]), 'HGSS_tilemap_evo_screen_PE', 'ÉVO'),
        (Vram([m2, m1]), 'HGSS_tilemap_forms_screen', 'ÉVO'),
        (Vram([m3, m2, m1]), 'HGSS_tilemap_cry_screen', 'CRI'),
        (Vram([m3, m2, m1]), 'HGSS_tilemap_size_screen', 'TAILLE'),
    ]
    wanted = []
    for vram, name, active in screens:
        img, cells = relabel(vram, tm(name), active, font)
        decompose(vram, img, cells)
        wanted.append((vram, name, img))
    # contrôle : chaque écran, recomposé après coup, doit montrer exactement ce qu'on a dessiné
    for vram, name, img in wanted:
        again, _ = compose(vram, tm(name), 32, 0, 0, 30, 2)
        bad = sum(again.getpixel((x, y)) != img.getpixel((x, y)) for x in range(240) for y in range(16))
        assert bad == 0, f'{name}: {bad} pixels écrasés par un autre écran (tuile partagée)'
    for s in (m1, m2, m3):
        s.img.save(s.path)
    print('écrit', H + 'HGSS_tileset_menu{1,2,3}.png')
    return wanted


if __name__ == '__main__':
    wanted = main()
    if '--preview' in sys.argv:
        out = sys.argv[sys.argv.index('--preview') + 1]
        o = Image.new('RGB', (240, 18 * len(wanted)))
        for i, (_, _, img) in enumerate(wanted):
            o.paste(img.convert('RGB'), (0, 18 * i))
        o.resize((o.width * 4, o.height * 4), Image.NEAREST).save(out)
