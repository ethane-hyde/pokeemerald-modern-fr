import sys,re,os,collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from units import C_STR, files
from incparse import norm
R,M,P,Q=sys.argv[1:5]; APPLY='--apply' in sys.argv
LIT=re.compile(r'"((?:[^"\\]|\\.)*)"')
def bodies(path):
    if not os.path.exists(path): return None
    return [''.join(LIT.findall(m.group(2))) for m in C_STR.finditer(open(path,encoding='utf-8',errors='surrogateescape').read())]
tot=collections.Counter()
for f,rel in files(R):
    if not rel.startswith('src/'): continue
    cur,ma,pr,qi=bodies(f),bodies(os.path.join(M,rel)),bodies(os.path.join(P,rel)),bodies(os.path.join(Q,rel))
    if not (ma and pr and qi) or not (len(cur)==len(ma)==len(pr)==len(qi)): 
        if ma and cur and any(c==m for c,m in zip(cur,ma)) and rel in sys.argv: print('skip',rel,len(cur),len(ma),len(pr or []),len(qi or []))
        continue
    idx=[i for i in range(len(cur)) if cur[i]==ma[i] and norm([ma[i]])==norm([pr[i]]) and qi[i]!=pr[i]]
    if not idx: continue
    tot[rel]=len(idx)
    if APPLY:
        src=open(f,encoding='utf-8',errors='surrogateescape').read(); k=[-1]
        def rep(m):
            k[0]+=1
            if k[0] in idx:
                q=qi[k[0]]
                # keep the original line layout: one literal, split after each \n like the source
                parts=re.findall(r'.*?(?:\\n|\\l|\\p|$)',q); parts=[p for p in parts if p]
                if len(LIT.findall(m.group(2)))==1: lit='"%s"'%q
                else:
                    ind=re.search(r'\n(\s*)"',m.group(2)); ind=ind.group(1) if ind else '    '
                    lit=('\n'+ind).join('"%s"'%p for p in parts)
                return m.group(1)+lit+m.group(3)
            return m.group(0)
        open(f,'w',encoding='utf-8',errors='surrogateescape').write(C_STR.sub(rep,src))
for k,v in tot.most_common(): print(v,k)
print('TOTAL',sum(tot.values()))
