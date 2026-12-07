import re,sys
REPO,MASTER,PRET,QIG=sys.argv[1:5]
E=re.compile(r'\[(FRONTIER_TRAINER_\w+)\]\s*=\s*\{(.*?)\n    \}',re.S)
N=re.compile(r'\.trainerName\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')
def idx(root):
    d={}
    for m in E.finditer(open(root+'/src/data/battle_frontier/battle_frontier_trainers.h',encoding='utf-8').read()):
        n=N.search(m.group(2))
        if n: d[m.group(1)]=n.group(1)
    return d
ma,pr,qi=idx(MASTER),idx(PRET),idx(QIG)
src=open(REPO+'/src/data/battle_frontier/battle_frontier_trainers.h',encoding='utf-8').read(); c=[0,0]
def rep(m):
    t=m.group(1); n=N.search(m.group(2))
    if not n: return m.group(0)
    cur=n.group(1)
    if t in ma and cur==ma[t] and t in pr and pr[t].lower()==ma[t].lower() and t in qi and qi[t]!=pr[t]:
        c[0]+=1; return m.group(0).replace('.trainerName = _("%s")'%cur,'.trainerName = _("%s")'%qi[t],1)
    c[1]+=1; return m.group(0)
new=E.sub(rep,src); open(REPO+'/src/data/battle_frontier/battle_frontier_trainers.h','w',encoding='utf-8').write(new); print('imported',c[0],'kept',c[1], len(ma),len(pr),len(qi))
