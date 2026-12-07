import os, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from incparse import *
REPO, MASTER, PRET, QIG = sys.argv[1:5]
skip = ('debug.inc', 'test.inc')
master = index(MASTER); pret = index(PRET); qig = index(QIG)
stats = collections.Counter(); delta = collections.Counter()
apply = '--apply' in sys.argv
for f in sorted(glob.glob(os.path.join(REPO, 'data/**/*.inc'), recursive=True)):
    rel = os.path.relpath(f, REPO)
    if rel.endswith(skip): continue
    lines, bl = parse(f); changed = False
    for lab, s, e, strs in reversed(bl):
        stats['labels'] += 1
        m = master.get(lab)
        if not m or norm(m[1]) != norm(strs):
            stats['already_fr_or_new'] += 1; continue
        # untranslated: fr == english master
        p = pret.get(lab)
        if p and norm(p[1]) == norm(m[1]) and lab in qig:
            stats['import_vanilla'] += 1
            if apply:
                lines[s:e] = ['\t.string "%s"' % x for x in qig[lab][1]]; changed = True
        else:
            stats['delta_me' if p else 'new_me'] += 1; delta[rel] += 1
    if changed:
        open(f, 'w', encoding='utf-8', errors='surrogateescape').write('\n'.join(lines))
print(stats)
for r, n in delta.most_common(15): print(n, r)
print('delta files', len(delta), 'labels', sum(delta.values()))
