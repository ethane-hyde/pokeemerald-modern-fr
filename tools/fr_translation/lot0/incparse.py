import re, glob, os
LAB = re.compile(r'^([A-Za-z_]\w*)::?\s*(@.*)?$')
STR = re.compile(r'^\s*\.string\s+"(.*)"\s*$')
def parse(path):
    """return lines, blocks: list of (label, start, end_exclusive, [strings])"""
    lines = open(path, encoding='utf-8', errors='surrogateescape').read().split('\n')
    blocks = []; i = 0
    while i < len(lines):
        m = LAB.match(lines[i])
        if m:
            j = i + 1; strs = []
            while j < len(lines) and STR.match(lines[j]):
                strs.append(STR.match(lines[j]).group(1)); j += 1
            if strs:
                blocks.append((m.group(1), i + 1, j, strs))
            i = j if j > i + 1 else i + 1
        else:
            i += 1
    return lines, blocks
def index(root, skip=()):
    idx = {}
    for f in glob.glob(os.path.join(root, 'data/**/*.inc'), recursive=True):
        rel = os.path.relpath(f, root)
        if any(rel.endswith(s) for s in skip): continue
        _, bl = parse(f)
        for lab, s, e, strs in bl:
            idx.setdefault(lab, (rel, strs))
    return idx
def norm(strs):
    t = ''.join(strs)
    t = re.sub(r'\\[nlp]', ' ', t).replace('$', '')
    t = t.replace('POKéMON', 'pokemon').replace('Pokémon', 'pokemon').replace('POKéBLOCK','pokeblock')
    t = re.sub(r'\s+', ' ', t).strip().lower()
    return t
