# Undo the previous import's upper-casing of strings that are still English:
# if a label/string equals Modern Emerald's English text up to case, restore the English text.
import sys,re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from incparse import parse, index, norm
import glob, os, collections
REPO,MASTER=sys.argv[1:3]; st=collections.Counter()
master=index(MASTER)
for f in glob.glob(os.path.join(REPO,'data/**/*.inc'),recursive=True):
    lines,bl=parse(f); ch=False
    for lab,s,e,strs in reversed(bl):
        m=master.get(lab)
        if m and strs!=m[1] and norm(strs)==norm(m[1]) and ''.join(strs).lower()==''.join(m[1]).lower().replace('pokémon','poké'+'mon') or (m and strs!=m[1] and [x.lower() for x in strs]==[x.lower() for x in m[1]]):
            lines[s:e]=['\t.string "%s"'%x for x in m[1]]; ch=True; st['inc']+=1
    if ch: open(f,'w',encoding='utf-8',errors='surrogateescape').write('\n'.join(lines))
DEF=re.compile(r'(\b\w+)\s*\[\s*\w*\s*\]\s*=\s*_\(\s*"((?:[^"\\]|\\.)*)"\s*\)\s*;')
def idx(root):
    d=collections.defaultdict(list)
    for f in glob.glob(os.path.join(root,'src/**/*.[ch]'),recursive=True):
        for m in DEF.finditer(open(f,encoding='utf-8',errors='surrogateescape').read()): d[m.group(1)].append(m.group(2))
    return {k:v[0] for k,v in d.items() if len(v)==1}
ms=idx(MASTER)
IGN={"src/debug.c","src/debug_pokemon_creator.c","src/data/text/wonder_trade_OT_names.h"}
for f in glob.glob(os.path.join(REPO,'src/**/*.[ch]'),recursive=True):
    if os.path.relpath(f,REPO) in IGN: continue
    src=open(f,encoding='utf-8',errors='surrogateescape').read()
    def rep(m):
        n,t=m.group(1),m.group(2)
        if n in ms and t!=ms[n] and t.lower()==ms[n].lower():
            st['src']+=1; return m.group(0).replace('"%s"'%t,'"%s"'%ms[n],1)
        return m.group(0)
    new=DEF.sub(rep,src)
    if new!=src: open(f,'w',encoding='utf-8',errors='surrogateescape').write(new)
print(st)
