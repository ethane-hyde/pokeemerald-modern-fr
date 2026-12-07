import sys,re,os,collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from units import files,map_text
R,M,Q=sys.argv[1:4]
def strs(root,rel):
    p=os.path.join(root,rel); s=collections.Counter()
    if os.path.exists(p): map_text(open(p,encoding='utf-8',errors='surrogateescape').read(),rel,lambda t:(s.__setitem__(t,s[t]+1),t)[1])
    return s
out=collections.Counter()
for f,rel in files(R):
    cur=strs(R,rel); ms=strs(M,rel); qs=strs(Q,rel)
    n=0; qsl={x.lower() for x in qs}
    for t,c in cur.items():
        letters=re.sub(r'\{[^}]*\}|\\[nlp]','',t)
        if len(re.findall(r'[A-Za-z]',letters))<3: continue
        if t in ms and t.lower() not in qsl: n+=c
    if n: out[rel]=n
for k,v in sorted(out.items(),key=lambda x:-x[1]): print(v,k)
print('TOTAL',sum(out.values()),len(out))
