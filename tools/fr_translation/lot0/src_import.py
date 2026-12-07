import sys, re, glob, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from incparse import norm
REPO, MASTER, PRET, QIG = sys.argv[1:5]; apply='--apply' in sys.argv
SKIP=('src/debug.c','src/debug_pokemon_creator.c','src/data/text/wonder_trade_OT_names.h')
DEF = re.compile(r'(\b(?:g|s)Text_\w+|\b\w+)\s*\[\s*\w*\s*\]\s*=\s*_\(\s*"((?:[^"\\]|\\.)*)"\s*\)\s*;')
def idx(root):
    d={}
    for f in glob.glob(os.path.join(root,'src/**/*.[ch]'),recursive=True):
        rel=os.path.relpath(f,root)
        for m in DEF.finditer(open(f,encoding='utf-8',errors='surrogateescape').read()):
            d.setdefault(m.group(1),[]).append(m.group(2))
    return {k:v[0] for k,v in d.items() if len(v)==1}
master,pret,qig=idx(MASTER),idx(PRET),idx(QIG)
st=collections.Counter(); delta=collections.Counter()
for f in sorted(glob.glob(os.path.join(REPO,'src/**/*.[ch]'),recursive=True)):
    rel=os.path.relpath(f,REPO)
    if rel in SKIP: continue
    src=open(f,encoding='utf-8',errors='surrogateescape').read()
    def rep(m):
        name,txt=m.group(1),m.group(2)
        if name not in master or norm([master[name]])!=norm([txt]): return m.group(0)
        st['untranslated']+=1
        if name in pret and name in qig and norm([pret[name]])==norm([master[name]]) and norm([qig[name]])!=norm([txt]):
            st['import']+=1
            return m.group(0).replace('"%s"'%txt,'"%s"'%qig[name],1)
        st['delta']+=1; delta[rel]+=1; return m.group(0)
    new=DEF.sub(rep,src)
    if apply and new!=src: open(f,'w',encoding='utf-8',errors='surrogateescape').write(new)
print(st)
for r,n in delta.most_common(12): print(n,r)
