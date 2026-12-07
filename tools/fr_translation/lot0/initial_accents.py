"""Restore accents on capitalised words written without them in Gen 3 French (Echanger -> Échanger, A bientôt -> À bientôt)."""
import os, sys, re, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from units import files, map_text, map_text_fr
from validate_fr import looks_english
import unicodedata
REPO=sys.argv[1]; APPLY='--apply' in sys.argv
def key(s):
    s=s.replace('œ','oe').replace('Œ','OE')
    return ''.join(c for c in unicodedata.normalize('NFD',s) if unicodedata.category(c)!='Mn').lower()
words=set(w for w in json.load(open(os.environ.get('FR_WORDS', 'an-array-of-french-words/index.json'),encoding='utf-8')) if w.islower())
corpus=collections.Counter()
def harvest(t):
    for w in re.findall(r"[a-zàâçèéêëîïôœùûü]+",re.sub(r'\{[^}]*\}|\\[nlp]',' ',t)): corpus[w]+=1
    return t
for f,rel in files(REPO): map_text(open(f,encoding='utf-8',errors='surrogateescape').read(),rel,harvest)
cands=collections.defaultdict(collections.Counter)
for w in words: cands[key(w)][w]+=0
for w,c in corpus.items(): cands[key(w)][w]+=c+1
log=collections.Counter()
W=re.compile(r"(?<![\wÀ-ÿ'])([AEIOUC])([a-zàâçèéêëîïôœùûü]+)\b")
A=re.compile(r"(^|[.!?…] |\\[nlp])A( (?:la|le|les|l'|bientôt|plus|moins|une|un|ce|cette|ma|ta|sa|mon|ton|son|moi|toi|lui|nous|vous|eux|demain|tout|quoi|qui|propos|part|terre|table|vos|nos|tes|mes|ses|peine|force|partir|chaque)\b)")
def fix(t):
    if looks_english(t): return t
    def w(m):
        word=m.group(1)+m.group(2); low=word.lower()
        if word in ('Eve','Eva','Edit','Elise','Emerald','Easy','Each','Exit','Executive','Infinite','Immediate','Imperial','Competitive','Credits') or re.search('[^a-z]',low): return word
        if word=='Eleve': log[(word,'Élève')]+=1; return 'Élève'
        if low in words or low in corpus: return word
        first=[x+low[1:] for x in {'e':'éèê','a':'àâ','i':'î','o':'ô','u':'ù','c':'ç'}[low[0]] if x+low[1:] in words or x+low[1:] in corpus]
        if first:
            best=max(first,key=lambda x:corpus[x]); new=best[0].upper()+best[1:]; log[(word,new)]+=1; return new
        c=cands.get(key(low))
        if not c: return word
        best=c.most_common(1)[0][0]
        if best==low: return word
        new=best[0].upper()+best[1:]; log[(word,new)]+=1; return new
    segs=re.split(r'(\{[^}]*\})',t)
    segs=[s if s.startswith('{') else W.sub(w,s) for s in segs]
    t2=''.join(segs)
    def a(m): log[('A …','À …')]+=1; return m.group(1)+'À'+m.group(2)
    return A.sub(a,t2)
n=0
for f,rel in files(REPO):
    old=open(f,encoding='utf-8',errors='surrogateescape').read(); new=map_text_fr(old,rel,fix)
    if new!=old:
        n+=1
        if APPLY: open(f,'w',encoding='utf-8',errors='surrogateescape').write(new)
print('files',n); print(' | '.join(f"{a}→{b}:{c}" for (a,b),c in log.most_common(80)))
