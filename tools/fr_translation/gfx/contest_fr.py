#!/usr/bin/env python3
"""Concours : badges de catégorie, CHARME/BLOC., applaudimètre et titre de l'écran des résultats.

- graphics/contest/interface.png (édité sur place) :
  * badges de catégorie de la fenêtre des capacités (5x2 tuiles fixes, cf. contest.c
    PrintContestMoveDescription) : COOL/BEAUTY/CUTE/SMART/TOUGH -> SG-FD/BEAUTÉ/GRÂCE/INTEL./
    ROBUS. (abréviations déjà employées par gText_Cool… ; un badge tient 6 lettres) ;
  * APPEAL / JAM -> CHARME / BLOC. (gText_Appeal = « Charme », gText_Jam = « Blocag. »).
- graphics/contest/applause.png : APPLAUSE -> AMBIANCE.
- graphics/contest/results_screen : le titre « NORMAL RANK COOL CONTEST » devient
  « CONCOURS SANG-FROID NORMAL ». Les tilemaps title*.bin sont régénérés avec une largeur propre
  à chaque mot (TITLE_WIDTHS, reprises dans contest_util.c LoadContestResultsTitleBarTilemaps)
  et leurs tuiles ajoutées après la 256e : la planche est décompressée en entier au bloc de
  caractères 0, où les fenêtres de texte ne commencent qu'à la tuile 770.

Les lettres sont découpées dans les libellés d'origine ; celles qui manquent (et les accents)
sont dessinées dans le même style. Repart des fichiers d'origine (origin/master).
"""
import argparse
import io
import struct
import subprocess
import sys

from PIL import Image

sys.dont_write_bytecode = True
from tilekit import REPO, Sheet, retile, write_tilemap, draw_glyphs, glyphs_width, fill, render_rgb  # noqa: E402

REF = 'origin/master'
C = 'graphics/contest/'
RS = C + 'results_screen/'


def git_bytes(rel):
    return subprocess.run(['git', '-C', str(REPO), 'show', f'{REF}:{rel}'],
                          check=True, capture_output=True).stdout


def git_image(rel):
    im = Image.open(io.BytesIO(git_bytes(rel)))
    im.load()
    return im


def cut(im, x0, x1, r0, r1, fg, text):
    """Découpe les lettres de text dans im (colonnes x0..x1, lignes r0..r1, couleur fg)."""
    cols = [any(im.getpixel((x, y)) % 16 == fg for y in range(r0, r1)) for x in range(x0, x1)]
    segs, cur = [], None
    for i, h in enumerate(cols + [False]):
        if h and cur is None:
            cur = i
        if not h and cur is not None:
            segs.append((cur + x0, i + x0))
            cur = None
    assert len(segs) == len(text), (text, segs)
    return {ch: [''.join('#' if im.getpixel((x, y)) % 16 == fg else '.' for x in range(a, b))
                 for y in range(r0, r1)] for ch, (a, b) in zip(text, segs)}


def accented(g, accent):
    """Ajoute deux lignes au-dessus de chaque glyphe ; accent = {car: (base, [2 lignes])}."""
    out = {k: ['.' * len(v[0])] * 2 + v for k, v in g.items()}
    for ch, (base, rows) in accent.items():
        w = len(g[base][0])
        out[ch] = [r.ljust(w, '.')[:w] for r in rows] + g[base]
    return out


# --- Polices --------------------------------------------------------------------------------
# Badges (9 lignes, traits de 2 px)
BADGE_EXTRA = {
    'R': ["####.", "##.##", "##.##", "##.##", "####.", "##.##", "##.##", "##.##", "##.##"],
    'F': ["#####", "##...", "##...", "##...", "####.", "##...", "##...", "##...", "##..."],
    'D': ["####.", "##.##", "##.##", "##.##", "##.##", "##.##", "##.##", "##.##", "####."],
    'I': ["####", ".##.", ".##.", ".##.", ".##.", ".##.", ".##.", ".##.", "####"],
    'N': ["##..##", "###.##", "###.##", "######", "##.###", "##.###", "##..##", "##..##", "##..##"],
    '-': ["...", "...", "...", "...", "###", "###", "...", "...", "..."],
    '.': ["..", "..", "..", "..", "..", "..", "..", "##", "##"],
}
# Titre des résultats (11 lignes, traits de 2 px)
TITLE_EXTRA = {
    'F': ["#####", "##...", "##...", "##...", "##...", "####.", "##...", "##...", "##...", "##...", "##..."],
    'D': ["####.", "##.##", "##.##", "##.##", "##.##", "##.##", "##.##", "##.##", "##.##", "##.##", "####."],
    '-': ["...", "...", "...", "...", "...", "###", "###", "...", "...", "...", "..."],
}
ACCENTS = {'É': ('E', ["...##", "..##."]), 'Â': ('A', ["..#..", ".#.#."])}
# Applaudimètre (7 lignes, traits de 1 px, sans ombre)
APPLAUSE_EXTRA = {
    'M': ["#...#", "##.##", "#.#.#", "#...#", "#...#", "#...#", "#...#"],
    'B': ["###.", "#..#", "#..#", "###.", "#..#", "#..#", "###."],
    'I': ["###", ".#.", ".#.", ".#.", ".#.", ".#.", "###"],
    'N': ["#..#", "##.#", "##.#", "#.##", "#.##", "#..#", "#..#"],
    'C': [".##.", "#..#", "#...", "#...", "#...", "#..#", ".##."],
}
# Étiquettes CHARME / BLOC. (5 lignes, traits de 1 px)
TINY = {
    'C': [".##.", "#..#", "#...", "#..#", ".##."],
    'H': ["#..#", "#..#", "####", "#..#", "#..#"],
    'A': [".##.", "#..#", "#..#", "####", "#..#"],
    'R': ["###.", "#..#", "###.", "#.#.", "#..#"],
    'M': ["#...#", "##.##", "#.#.#", "#...#", "#...#"],
    'E': ["####", "#...", "###.", "#...", "####"],
    'B': ["###.", "#..#", "###.", "#..#", "###."],
    'L': ["#..", "#..", "#..", "#..", "###"],
    'O': [".##.", "#..#", "#..#", "#..#", ".##."],
    '.': [".", ".", ".", ".", "#"],
}

# (x, y) du badge dans interface.png, ancien libellé, nouveau
BADGES = [(0, 32, 'COOL', 'SG-FD'), (40, 32, 'BEAUTY', 'BEAUTÉ'), (80, 32, 'CUTE', 'GRÂCE'),
          (80, 48, 'SMART', 'INTEL.'), (80, 64, 'TOUGH', 'ROBUS.')]

# Titre des résultats : fichier, texte, largeur en tuiles (à garder en accord avec contest_util.c)
TITLE_PIECES = [
    ('title.bin', 'CONCOURS', 7),
    ('title_cool.bin', 'SANG-FROID', 8), ('title_beauty.bin', 'BEAUTÉ', 5),
    ('title_cute.bin', 'GRÂCE', 5), ('title_smart.bin', 'INTELLIGENCE', 10),
    ('title_tough.bin', 'ROBUSTESSE', 8),
    ('title_normal.bin', 'NORMAL', 5), ('title_super.bin', 'SUPER', 5),
    ('title_hyper.bin', 'HYPER', 5), ('title_master.bin', 'MASTER', 5),
    ('title_link.bin', 'LINK', 4),
]
TITLE_X, TITLE_Y = 3, 2      # marge gauche et première ligne des lettres
TITLE_BG, TITLE_FG, TITLE_SHADOW = 8, 1, 9


def do_interface():
    im = git_image(C + 'interface.png')
    g = {}
    for bx, by, old, _ in BADGES:
        x1, txt = (bx + 23, 'SMA') if old == 'SMART' else (bx + 39, old)  # R et T se touchent
        g.update(cut(im, bx + 1, x1, by + 3, by + 12, 13, txt))
    g.update(BADGE_EXTRA)
    g = accented(g, ACCENTS)
    for bx, by, old, new in BADGES:
        grp = im.getpixel((bx + 1, by + 1)) & 0xF0
        bg = im.getpixel((bx + 1, by + 1)) & 15
        counts = {}
        for y in range(by + 3, by + 13):
            for x in range(bx + 1, bx + 39):
                v = im.getpixel((x, y)) & 15
                if v not in (bg, 13):
                    counts[v] = counts.get(v, 0) + 1
        shadow = max(counts, key=counts.get)
        fill(im, (bx + 1, by + 1, bx + 39, by + 15), grp | bg)
        w = glyphs_width(new, g)
        assert w + 1 <= 38, new
        draw_glyphs(im, bx + 1 + (38 - (w + 1)) // 2, by + 1, new, g, grp | 13, shadow=grp | shadow)
    # APPEAL / JAM (x 72-103 ; lignes 10-14 sur fond 1, lignes 18-22 sur fond 12 ; texte 10)
    for y0, bg, txt in ((10, 1, 'CHARME'), (18, 12, 'BLOC.')):
        grp = im.getpixel((72, y0)) & 0xF0
        fill(im, (72, y0 - 1, 104, y0 + 6), grp | bg)
        draw_glyphs(im, 73, y0, txt, TINY, grp | 10)
    im.save(REPO / C / 'interface.png', optimize=False)
    return im


def do_applause():
    im = git_image(C + 'applause.png')
    g = cut(im, 5, 52, 7, 14, 5, 'APPLAUSE')
    g.update(APPLAUSE_EXTRA)
    fill(im, (7, 7, 49, 14), 4)
    w = glyphs_width('AMBIANCE', g)
    assert w == 39, w
    draw_glyphs(im, 8, 7, 'AMBIANCE', g, 5)
    im.save(REPO / C / 'applause.png', optimize=False)
    return im


def do_results():
    s = Sheet.__new__(Sheet)
    s.path = REPO / RS / 'tiles.png'
    s.img = git_image(RS + 'tiles.png')
    s.tw, s.th = s.img.width // 8, s.img.height // 8
    # Glyphes du titre d'origine
    g = {}
    from tilekit import compose
    for name, w, txt in [('title_normal.bin', 10, 'NORMALRANK'), ('title_super.bin', 10, 'SUPER'),
                         ('title_hyper.bin', 10, 'HYPER'), ('title_master.bin', 10, 'MASTER'),
                         ('title_link.bin', 5, 'LINK'), ('title_cool.bin', 5, 'COOL'),
                         ('title_beauty.bin', 5, 'BEAUTY'), ('title_cute.bin', 5, 'CUTE'),
                         ('title_smart.bin', 5, 'SMART'), ('title_tough.bin', 5, 'TOUGH'),
                         ('title.bin', 6, 'CONTEST')]:
        data = git_bytes(RS + name)
        tm = list(struct.unpack('<%dH' % (len(data) // 2), data))
        img, _ = compose(s, tm, w, 0, 0, w, 2)
        cw = 40 if name in ('title_super.bin', 'title_hyper.bin', 'title_master.bin') else w * 8
        g.update(cut(img, 0, cw, 2, 13, 1, txt))
    g.update(TITLE_EXTRA)
    g = accented(g, ACCENTS)
    maps, edits, imgs = {}, [], []
    for name, txt, tiles in TITLE_PIECES:
        data = git_bytes(RS + name)
        pal = struct.unpack('<H', data[:2])[0] >> 12
        img = Image.new('P', (tiles * 8, 16), TITLE_BG)
        img.putpalette(s.img.getpalette())
        w = glyphs_width(txt, g)
        assert TITLE_X + w + 1 <= tiles * 8, (txt, w)
        draw_glyphs(img, TITLE_X, TITLE_Y - 2, txt, g, TITLE_FG, shadow=TITLE_SHADOW)
        maps[name] = ([pal << 12 | 0x3FF] * (tiles * 2), tiles)
        edits.append((name, 0, 0, img))
        imgs.append(img)
    new = retile(s, maps, edits, 512, protect=set(range(256)))
    s.save(REPO / RS / 'tiles.png')
    for name, (tm, _) in maps.items():
        write_tilemap(REPO / RS / name, tm)
    return s, maps, new, imgs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--preview')
    args = ap.parse_args()
    inter = do_interface()
    appl = do_applause()
    s, maps, new, imgs = do_results()
    print(f'interface.png, applause.png réécrits ; results_screen : {new} tuiles neuves '
          f'(planche {s.tw * s.th} tuiles)')
    if args.preview:
        from tilekit import compose
        rows = [render_rgb(inter.crop((0, 0, 128, 96)), 4), render_rgb(appl, 4)]
        bar = []
        for cat in ('title_cool.bin', 'title_smart.bin', 'title_cute.bin'):
            for rank in ('title_normal.bin', 'title_master.bin'):
                parts = ['title.bin', cat, rank]
                line = Image.new('P', (sum(maps[p][1] for p in parts) * 8, 16))
                line.putpalette(s.img.getpalette())
                x = 0
                for p in parts:
                    tm, w = maps[p]
                    img, _ = compose(s, tm, w, 0, 0, w, 2)
                    line.paste(img, (x, 0))
                    x += w * 8
                bar.append(render_rgb(line, 3))
        H = sum(r.height for r in rows) + sum(b.height + 4 for b in bar)
        out = Image.new('RGB', (max([r.width for r in rows] + [b.width for b in bar]), H), 'black')
        y = 0
        for r in rows + bar:
            out.paste(r, (0, y))
            y += r.height + 4
        out.save(args.preview)


if __name__ == '__main__':
    main()
