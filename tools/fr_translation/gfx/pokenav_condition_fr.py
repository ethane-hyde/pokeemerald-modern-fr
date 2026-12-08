#!/usr/bin/env python3
"""Francise les restes anglais de l'écran Condition du PokéNav.

1. Graphe de Condition (graphics/pokenav/condition/graph.png, et la même planche pour l'écran
   « Donner un Pokébloc », graphics/pokeblock/use_screen/graph.png) : les étiquettes COOL / BEAUTY /
   CUTE / SMART / TOUGH deviennent SANG-FROID / BEAUTÉ / GRÂCE / INTEL. / ROBUS. (abréviations
   des badges de Concours). Le graphe occupe les colonnes 1 à 15 de la planche, posées telles
   quelles par graph.bin (tuile 16*ligne + colonne) : on dessine directement dans la planche,
   sans toucher la colonne 0 ni la tuile 15, partagées avec le cadre.
2. Libellés de la recherche (graphics/pokenav/options/{cool,…}.png) : le texte français avait
   été posé à x=17 par-dessus le libellé anglais, qui commençait à x=8 ; la première lettre
   anglaise (C, B, C, S, T) restait visible. On efface les colonnes 8 à 16.
3. Libellé ÉQUIPE (options/party.png) et en-tête ÉQUIPE (left_headers/party.png) : restes du
   « PKMN » anglais sous le texte, effacés.

Les libellés d'options sont des sprites 128x16 découpés en 4 morceaux de 32x16 empilés dans
le PNG (32x64) ; le jeu les affiche côte à côte (pokenav_menu_handler_gfx.c, x2 = 32 * j).

Idempotent : le graphe est refait à partir de sa version d'origine (commit GRAPH_BASE),
les libellés n'effacent que des pixels résiduels.
Usage : python3 tools/fr_translation/gfx/pokenav_condition_fr.py [--preview DOSSIER]
"""
import io
import subprocess
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from tilekit import REPO, _F, glyph  # noqa: E402

GRAPH = REPO / 'graphics/pokenav/condition/graph.png'
# Même planche pour l'écran « Donner un Pokébloc » (seules les lignes 96-103 diffèrent ; graph.bin
# y pose la tuile 640 + n au lieu de n) : mêmes étiquettes, mêmes positions.
POKEBLOCK_GRAPH = REPO / 'graphics/pokeblock/use_screen/graph.png'
OPTIONS = REPO / 'graphics/pokenav/options'

# Planche d'origine (étiquettes anglaises) : le graphe est toujours refait à partir d'elle.
GRAPH_BASE = '4c74aaef7c'

FILL, EDGE, CORNER = 1, 4, 15      # index de la planche du graphe : lettre, contour, coin
LABEL_PIX = {FILL, EDGE, CORNER}

# Étiquettes : (zone à effacer x0, y0, x1, y1 inclus, texte, centre x, haut des lettres y)
LABELS = [
    ((55, 1, 81, 9), 'SANG-FROID', 67, 2),    # COOL, en haut
    ((12, 23, 45, 33), 'ROBUS.', 28, 25),     # TOUGH, à gauche
    ((87, 23, 123, 33), 'BEAUTÉ', 105, 25),   # BEAUTY, à droite
    ((19, 83, 52, 93), 'INTEL.', 35, 85),     # SMART, en bas à gauche
    ((66, 83, 110, 93), 'GRÂCE', 95, 85),     # CUTE, en bas à droite
]
FORBIDDEN = {(x, y) for x in range(120, 128) for y in range(8)}  # tuile 15 (cadre)


def glyph_rows(ch):
    if ch == 'Â':
        return [".##.", "#..#"] + _F['A'], -2
    return glyph(ch)


def label_points(text, x, y):
    pts, cx = [], x
    for ch in text:
        rows, dy = glyph_rows(ch)
        for j, row in enumerate(rows):
            for i, c in enumerate(row):
                if c == '#':
                    pts.append((cx + i, y + dy + j))
        cx += len(rows[0]) + 1
    return pts, cx - 1 - x


def erase(img, box):
    """Efface une étiquette : pixels de lettre et contour qui la touchent, puis bouche les trous
    avec la couleur majoritaire des voisins (fond bleu ou disque de couleur en dessous)."""
    x0, y0, x1, y1 = box
    fill = {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if img.getpixel((x, y)) == FILL}
    mask = set(fill)
    for (x, y) in fill:
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                q = (x + dx, y + dy)
                if img.getpixel(q) in LABEL_PIX:
                    mask.add(q)
    assert not (mask & FORBIDDEN)
    while mask:
        done = {}
        for (x, y) in mask:
            votes = {}
            for q in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                if q not in mask:
                    v = img.getpixel(q)
                    votes[v] = votes.get(v, 0) + 1
            if votes:
                done[(x, y)] = max(sorted(votes), key=lambda v: votes[v])
        for q, v in done.items():
            img.putpixel(q, v)
        mask -= set(done)


def draw(img, text, cx, y):
    pts, w = label_points(text, 0, y)
    x = cx - w // 2
    pts = [(px + x, py) for px, py in pts]
    on = set(pts)
    for (px, py) in pts:
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                q = (px + dx, py + dy)
                if q in on:
                    continue
                ortho = any((q[0] + ox, q[1] + oy) in on for ox, oy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
                if ortho:
                    img.putpixel(q, EDGE)
                elif img.getpixel(q) != EDGE:
                    img.putpixel(q, CORNER)
    for q in pts:
        assert q not in FORBIDDEN and 8 <= q[0] < 128, (text, q)
        img.putpixel(q, FILL)


def fix_graph(path=GRAPH):
    raw = subprocess.run(['git', '-C', str(REPO), 'show', f'{GRAPH_BASE}:{path.relative_to(REPO)}'],
                         check=True, capture_output=True).stdout
    img = Image.open(io.BytesIO(raw))
    pal = img.getpalette()
    for box, text, cx, y in LABELS:
        erase(img, box)
        draw(img, text, cx, y)
    img.putpalette(pal)
    img.save(path, optimize=False)
    return img


def strip(name):
    im = Image.open(OPTIONS / f'{name}.png')
    s = Image.new('P', (128, 16))
    s.putpalette(im.getpalette())
    for j in range(4):
        s.paste(im.crop((0, 16 * j, 32, 16 * j + 16)), (32 * j, 0))
    return im, s


def unstrip(name, im, s):
    out = Image.new('P', im.size)
    out.putpalette(im.getpalette())
    for j in range(4):
        out.paste(s.crop((32 * j, 0, 32 * j + 32, 16)), (0, 16 * j))
    out.save(OPTIONS / f'{name}.png', optimize=False)


def fix_options():
    for name in ('cool', 'beauty', 'cute', 'smart', 'tough'):
        im, s = strip(name)
        for y in range(4, 14):
            body = s.getpixel((100, y))
            assert s.getpixel((16, y)) == body, (name, y)   # le texte français commence à x=17
            for x in range(8, 17):
                s.putpixel((x, y), body)
        unstrip(name, im, s)
    im, s = strip('party')
    for y in range(12, 16):
        ref = s.getpixel((20, y))
        for x in range(16, 128):
            if s.getpixel((x, y)) in (1, 2):
                s.putpixel((x, y), ref)
    unstrip('party', im, s)
    # En-tête ÉQUIPE de l'écran du graphe : mêmes restes, en bas du 2e morceau (lignes 30-31).
    path = REPO / 'graphics/pokenav/left_headers/party.png'
    h = Image.open(path)
    pal = h.getpalette()
    for y in (30, 31):
        ref = h.getpixel((0, y))
        for x in range(h.width):
            if h.getpixel((x, y)) in (1, 2):
                h.putpixel((x, y), ref)
    h.putpalette(pal)
    h.save(path, optimize=False)


def preview(folder):
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    g = Image.open(GRAPH).convert('RGB')
    g.resize((g.width * 4, g.height * 4), Image.NEAREST).save(folder / 'graph.png')
    names = ['cool', 'beauty', 'cute', 'smart', 'tough', 'party']
    m = Image.new('RGB', (128, 18 * len(names)), (255, 0, 255))
    for k, n in enumerate(names):
        m.paste(strip(n)[1].convert('RGB'), (0, 18 * k))
    m.resize((m.width * 4, m.height * 4), Image.NEAREST).save(folder / 'options.png')


if __name__ == '__main__':
    fix_graph()
    fix_graph(POKEBLOCK_GRAPH)
    fix_options()
    if '--preview' in sys.argv:
        preview(sys.argv[sys.argv.index('--preview') + 1])
