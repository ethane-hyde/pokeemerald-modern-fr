"""Outils communs aux scripts de francisation des graphismes en tuiles 4bpp.

Une planche (PNG indexé) est découpée en tuiles 8x8 ; un tilemap GBA (u16 par case :
tuile sur 10 bits, retournement H bit 10, V bit 11, palette bits 12-15) les assemble à l'écran.
Ces fonctions recomposent une zone de tilemap en image d'index, permettent d'y dessiner
du texte, puis réécrivent les tuiles modifiées dans la planche.
"""
from pathlib import Path
import struct

from PIL import Image

REPO = Path(__file__).resolve().parents[3]

# --- Police bâton 5 px de haut (capitales), chasse variable --------------------------------
# Chaque glyphe : liste de lignes, '#' = pixel allumé. Hauteur 7 (accents sur 2 lignes au-dessus).
_F = {
    'A': [".##.", "#..#", "#..#", "####", "#..#", "#..#", "#..#"],
    'B': ["###.", "#..#", "#..#", "###.", "#..#", "#..#", "###."],
    'C': [".##.", "#..#", "#...", "#...", "#...", "#..#", ".##."],
    'D': ["###.", "#..#", "#..#", "#..#", "#..#", "#..#", "###."],
    'E': ["####", "#...", "#...", "###.", "#...", "#...", "####"],
    'F': ["####", "#...", "#...", "###.", "#...", "#...", "#..."],
    'G': [".##.", "#..#", "#...", "#.##", "#..#", "#..#", ".###"],
    'H': ["#..#", "#..#", "#..#", "####", "#..#", "#..#", "#..#"],
    'I': ["###", ".#.", ".#.", ".#.", ".#.", ".#.", "###"],
    'J': ["..##", "...#", "...#", "...#", "#..#", "#..#", ".##."],
    'K': ["#..#", "#.#.", "##..", "#...", "##..", "#.#.", "#..#"],
    'L': ["#...", "#...", "#...", "#...", "#...", "#...", "####"],
    'M': ["#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#"],
    'N': ["#..#", "##.#", "##.#", "#.##", "#.##", "#..#", "#..#"],
    'O': [".##.", "#..#", "#..#", "#..#", "#..#", "#..#", ".##."],
    'P': ["###.", "#..#", "#..#", "###.", "#...", "#...", "#..."],
    'Q': [".##.", "#..#", "#..#", "#..#", "#.##", "#..#", ".##."],
    'R': ["###.", "#..#", "#..#", "###.", "#.#.", "#..#", "#..#"],
    'S': [".###", "#...", "#...", ".##.", "...#", "...#", "###."],
    'T': ["#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."],
    'Ŧ': ["###", ".#.", ".#.", ".#.", ".#.", ".#.", ".#."],  # T étroit (boutons serrés)
    'U': ["#..#", "#..#", "#..#", "#..#", "#..#", "#..#", ".##."],
    'V': ["#...#", "#...#", "#...#", "#...#", ".#.#.", ".#.#.", "..#.."],
    'W': ["#...#", "#...#", "#...#", "#.#.#", "#.#.#", "##.##", "#...#"],
    'X': ["#..#", "#..#", ".##.", ".##.", ".##.", "#..#", "#..#"],
    'Y': ["#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.."],
    'Z': ["####", "...#", "..#.", ".##.", ".#..", "#...", "####"],
    '.': ["#"],
    "'": ["#", "#"],
    '-': ["###"],
    ' ': ["..", "..", "..", "..", "..", "..", ".."],
}


def glyph(ch):
    """Renvoie (lignes, décalage vertical) ; les accents sont dessinés au-dessus (y négatif)."""
    accents = {'É': ('E', ["..#.", ".#.."]), 'È': ('E', [".#..", "..#."]), 'Ê': ('E', [".##.", "#..#"]),
               'À': ('A', [".#..", "..#."]), 'Ô': ('O', [".##.", "#..#"]), 'Î': ('I', [".#.", "#.#"])}
    if ch in accents:
        base, acc = accents[ch]
        return acc + _F[base], -2
    rows = _F[ch]
    if ch == '.':
        return rows, 6
    if ch == "'":
        return rows, 0
    if ch == '-':
        return rows, 3
    return rows, 0


def text_width(text, spacing=1):
    w = 0
    for ch in text:
        w += len(glyph(ch)[0][0]) + spacing
    return w - spacing if text else 0


def draw_text(img, x, y, text, fg, outline=None, spacing=1, shadow=None):
    """Dessine sur une Image 'P' (ou tout objet avec putpixel/getpixel). y = haut des capitales."""
    pts = []
    cx = x
    for ch in text:
        rows, dy = glyph(ch)
        for r, line in enumerate(rows):
            for c, p in enumerate(line):
                if p == '#':
                    pts.append((cx + c, y + dy + r))
        cx += len(rows[0]) + spacing
    on = set(pts)
    W, H = img.size
    if outline is not None:
        for (px, py) in pts:
            for ox in (-1, 0, 1):
                for oy in (-1, 0, 1):
                    q = (px + ox, py + oy)
                    if q not in on and 0 <= q[0] < W and 0 <= q[1] < H:
                        img.putpixel(q, outline)
    if shadow is not None:
        for (px, py) in pts:
            for q in ((px + 1, py), (px, py + 1), (px + 1, py + 1)):
                if q not in on and 0 <= q[0] < W and 0 <= q[1] < H:
                    img.putpixel(q, shadow)
    for q in pts:
        if 0 <= q[0] < W and 0 <= q[1] < H:
            img.putpixel(q, fg)
    return cx - spacing


# --- Tuiles et tilemaps ---------------------------------------------------------------------

class Sheet:
    """Planche de tuiles 8x8 (PNG indexé). Les index sont conservés tels quels (0-255)."""

    def __init__(self, path):
        self.path = Path(path)
        self.img = Image.open(self.path)
        assert self.img.mode == 'P', self.path
        self.tw = self.img.width // 8
        self.th = self.img.height // 8

    def tile(self, n):
        x, y = (n % self.tw) * 8, (n // self.tw) * 8
        return [[self.img.getpixel((x + i, y + j)) for i in range(8)] for j in range(8)]

    def set_tile(self, n, t):
        x, y = (n % self.tw) * 8, (n // self.tw) * 8
        for j in range(8):
            for i in range(8):
                self.img.putpixel((x + i, y + j), t[j][i])

    def save(self, path=None):
        self.img.save(path or self.path, optimize=False)


def read_tilemap(path, lz=False):
    data = Path(path).read_bytes()
    return list(struct.unpack('<%dH' % (len(data) // 2), data))


def decode(e):
    return e & 0x3FF, bool(e & 0x400), bool(e & 0x800), e >> 12


def flip(t, h, v):
    if h:
        t = [row[::-1] for row in t]
    if v:
        t = t[::-1]
    return t


def compose(sheet, tmap, map_w, x0, y0, w, h, tile_base=0):
    """Recompose une zone (en tuiles) du tilemap. Renvoie (Image 'P', cases) où cases[(i,j)] =
    (tuile, hflip, vflip, pal). Les pixels gardent l'index de la planche."""
    out = Image.new('P', (w * 8, h * 8))
    out.putpalette(sheet.img.getpalette())
    cells = {}
    for j in range(h):
        for i in range(w):
            e = tmap[(y0 + j) * map_w + x0 + i]
            n, hf, vf, pal = decode(e)
            n -= tile_base
            cells[(i, j)] = (n, hf, vf, pal)
            if not (0 <= n < sheet.tw * sheet.th):
                continue
            t = flip(sheet.tile(n), hf, vf)
            for y in range(8):
                for x in range(8):
                    out.putpixel((i * 8 + x, j * 8 + y), t[y][x])
    return out, cells


def decompose(sheet, img, cells, only=None):
    """Réécrit dans la planche les tuiles de la zone recomposée. Refuse si une même tuile
    reçoit deux contenus différents (tuile partagée dans la zone)."""
    written = {}
    for (i, j), (n, hf, vf, pal) in cells.items():
        if only is not None and (i, j) not in only:
            continue
        if not (0 <= n < sheet.tw * sheet.th):
            continue
        t = [[img.getpixel((i * 8 + x, j * 8 + y)) for x in range(8)] for y in range(8)]
        t = flip(t, hf, vf)
        if n in written and written[n] != t:
            raise ValueError(f'tuile {n} partagée avec deux contenus ({sheet.path.name}, case {i},{j})')
        written[n] = t
    for n, t in written.items():
        sheet.set_tile(n, t)
    return sorted(written)


def render_rgb(img, scale=4):
    return img.convert('RGB').resize((img.width * scale, img.height * scale), Image.NEAREST)


def fill(img, box, color):
    x0, y0, x1, y1 = box
    for y in range(y0, y1):
        for x in range(x0, x1):
            img.putpixel((x, y), color)


# --- Réallocation de tuiles -------------------------------------------------------------------

def grow(sheet, ntiles):
    """Agrandit la planche (en hauteur) pour contenir au moins ntiles tuiles."""
    rows = -(-ntiles // sheet.tw)
    if rows <= sheet.th:
        return
    img = Image.new('P', (sheet.img.width, rows * 8), 0)
    img.putpalette(sheet.img.getpalette())
    img.paste(sheet.img, (0, 0))
    sheet.img, sheet.th = img, rows


def retile(sheet, maps, edits, max_tiles, protect=(0,)):
    """Réécrit des zones de tilemaps en allouant des tuiles propres.

    maps  : {nom: (liste d'entrées u16, largeur)}, tous les tilemaps qui utilisent la planche ;
    edits : [(nom, x0, y0, image)] où image (multiple de 8) est le rendu voulu de la zone.
    Seules les cases dont le contenu change sont réaffectées. Une tuile encore utilisée par une
    case non modifiée n'est jamais réécrite ; les cases modifiées reprennent une tuile existante
    de même contenu (retournements compris) ou une tuile libre (jusqu'à max_tiles, la planche
    est agrandie au besoin). Les entrées gardent leur palette. Renvoie le nombre de tuiles neuves.
    """
    ntiles = sheet.tw * sheet.th
    changed = {}
    for name, x0, y0, img in edits:
        tm, w = maps[name]
        for j in range(img.height // 8):
            for i in range(img.width // 8):
                t = tuple(tuple(img.getpixel((i * 8 + x, j * 8 + y)) for x in range(8)) for y in range(8))
                n, hf, vf, _ = decode(tm[(y0 + j) * w + x0 + i])
                old = tuple(map(tuple, flip(sheet.tile(n), hf, vf))) if n < ntiles else None
                if t != old:
                    changed[(name, x0 + i, y0 + j)] = t
    kept = set()
    for name, (tm, w) in maps.items():
        for k, e in enumerate(tm):
            if (name, k % w, k // w) not in changed:
                kept.add(e & 0x3FF)
    lookup = {}
    for n in sorted(kept):
        if n < ntiles:
            for hf in (False, True):
                for vf in (False, True):
                    lookup.setdefault(tuple(map(tuple, flip(sheet.tile(n), hf, vf))), (n, hf, vf))
    free = [n for n in range(max_tiles) if n not in kept and n not in protect]
    new = 0
    for (name, x, y), t in sorted(changed.items()):
        if t not in lookup:
            n = free.pop(0)
            grow(sheet, n + 1)
            sheet.set_tile(n, [list(r) for r in t])
            lookup[t] = (n, False, False)
            new += 1
        n, hf, vf = lookup[t]
        tm, w = maps[name]
        pal = tm[y * w + x] >> 12
        tm[y * w + x] = n | hf << 10 | vf << 11 | pal << 12
    return new


def write_tilemap(path, tmap):
    Path(path).write_bytes(struct.pack('<%dH' % len(tmap), *tmap))


def draw_glyphs(img, x, y, text, glyphs, fg, shadow=None, space=3):
    """Écrit text avec un jeu de glyphes {car: [lignes '#.']} ; ombre portée à droite, en dessous
    et en diagonale (style des polices de l'interface). Avance = largeur + 1 ; espace = +space."""
    pts, sh = [], set()
    cx = x
    for ch in text:
        if ch == ' ':
            cx += space
            continue
        g = glyphs[ch]
        for j, row in enumerate(g):
            for i, c in enumerate(row):
                if c == '#':
                    pts.append((cx + i, y + j))
        cx += len(g[0]) + 1
    if shadow is not None:
        for px, py in pts:
            sh.update({(px + 1, py), (px, py + 1), (px + 1, py + 1)})
        for q in sh - set(pts):
            img.putpixel(q, shadow)
    for q in pts:
        img.putpixel(q, fg)
    return cx - 1


def glyphs_width(text, glyphs, space=3):
    return sum(space if c == ' ' else len(glyphs[c][0]) + 1 for c in text) - 1
