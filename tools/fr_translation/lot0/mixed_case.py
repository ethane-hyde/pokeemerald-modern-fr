"""Convert Gen 3 French ALL-CAPS terms to modern mixed case (Pokémon, Bourg-en-Vol, Arène)."""
import sys, re, json, unicodedata, collections, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from units import files, map_text, map_text_fr
REPO = sys.argv[1]; APPLY = '--apply' in sys.argv
def unacc(s):
    s = s.replace('œ', 'oe').replace('Œ', 'OE')
    return ''.join(c for c in unicodedata.normalize('NFD', s) if unicodedata.category(c) != 'Mn')
def key(s): return unacc(s).upper()

# ---- 1. fixed spellings (acronyms kept, special terms) ----
KEEP = set('PC PV PP OK K.O CT CS TV GBA EV IV HP S.S TM II III IV VI VII PKMN PCo EXP.ALL DS N.B LV CD DVD PNJ GO OT ID ¥'.split())
FIXED = {
 'POKéMON':'Pokémon','POKEMON':'Pokémon','POKéDEX':'Pokédex','POKEDEX':'Pokédex','POKéNAV':'PokéNav','POKéNAVS':'PokéNavs',
 'POKéBLOC':'Pokébloc','POKéBLOCS':'Pokéblocs','POKé':'Poké','ATQ':'Atq','SPE':'Spé','DEF':'Déf','EXP':'Exp','MR':'M.',
 'OEUF':'Œuf','OEUFS':'Œufs','BOITE':'Boîte','BOITES':'Boîte','TEAM':'Team','BALL':'Ball','BALLS':'Balls',
 'PROF':'Prof','CAPT':'Capt','MAITRE':'Maître','MAITRES':'Maîtres','ARENE':'Arène','ARENES':'Arènes',
 'ZONE':'Zone','DRESSEUR':'Dresseur','DRESSEURS':'Dresseurs','DRESSEUSE':'Dresseuse','DRESSEUSES':'Dresseuses',
 'VELO':'Vélo','VELOS':'Vélos','PASSE':'Passe','SECRETE':'Secrète','SECRETES':'Secrètes','ECHANGE':'Échange',
 'ESTEBAN':'Esteban','CLEMENTI':'Clémenti','ELECTRIK':'Électrik','MECAPOUPEE':'Mécapoupée','CHIMNEE':'Chimnée','SS':'SS','SP':'SP','INES':'Inès','LEVY':'Lévy','VOLTERE':'Voltère','ALIZEE':'Alizée',
}
FUNC = set('de du des la le les en et au aux à sur d l'.split())

# ---- 2. proper names from translated data (mixed case already) ----
PROPER = {}
def add(name):
    name = name.strip()
    if not name or '{' in name or name.upper() == name: return
    PROPER.setdefault(key(name), name)
rm = json.load(open(os.path.join(REPO, 'src/data/region_map/region_map_sections.json'), encoding='utf-8'))
for e in rm.get('map_sections', rm if isinstance(rm, list) else []):
    if 'name' in e: add(e['name'])
for f in ['src/data/text/species_names.h','src/data/text/move_names.h','src/data/text/abilities.h',
          'src/data/items.h','src/data/text/trainer_class_names.h','src/data/text/nature_names.h']:
    for m in re.finditer(r'_\("([^"\\]*)"\)', open(os.path.join(REPO, f), encoding='utf-8').read()):
        if not re.search(r'[.]$', m.group(1)): add(m.group(1))   # skip abbreviated forms
for n in ('Seko Flora Brice Timmy Norman Roxanne Bastien Voltère Adriane Alizée Lévy Tatia Juan Damien Spectra Glacia '
          'Aragon Marc Arthur Max Scott Annette Marco Poupe Inès Guy Cathy Takim Carole Charline Bayar Esteban Hoenn Kanto '
          'Johto Devon Aqua Magma Groudon Kyogre Rayquaza').split(): add(n)
add('Pierre Rochard'); add('Ligue Pokémon'); add('Centre Pokémon'); add('Boutique Pokémon'); add('Team Aqua'); add('Team Magma')

# ---- 3. accent dictionary: lowercase words seen in the French text, then a French word list ----
corpus = collections.Counter()
def harvest(t):
    for w in re.findall(r"[a-zàâçèéêëîïôœùûü]+", re.sub(r'\{[^}]*\}|\\[nlp]', ' ', t)): corpus[w] += 1
    return t
for f, rel in files(REPO): map_text(open(f, encoding='utf-8', errors='surrogateescape').read(), rel, harvest)
by_key = collections.defaultdict(collections.Counter)
for w, c in corpus.items(): by_key[key(w)][w] += c
words = json.load(open(os.environ.get('FR_WORDS', 'an-array-of-french-words/index.json'), encoding='utf-8'))
wl = collections.defaultdict(set)
for w in words:
    if w.islower(): wl[key(w)].add(w)
unresolved = collections.Counter(); ambiguous = collections.Counter()
def word_lower(tok):
    k = key(tok)
    if k in by_key: return by_key[k].most_common(1)[0][0]
    cands = wl.get(k, set())
    if len(cands) == 1: return next(iter(cands))
    if cands:
        ambiguous[tok] += 1
        plain = tok.lower()
        return plain if plain in cands else sorted(cands)[0]
    unresolved[tok] += 1
    return tok.lower()

# ---- 4. conversion ----
CAPW = r"[A-ZÀÂÇÈÉÊËÎÏÔŒÙÛ][A-ZÀÂÇÈÉÊËÎÏÔŒÙÛé.]*[A-ZÀÂÇÈÉÊËÎÏÔŒÙÛ.]|[A-ZÀÂÇÈÉÊËÎÏÔŒÙÛ]{2,}"
RUN = re.compile(r"(?<![\w{é])((?:%s)(?:[ \-'](?:%s))*)(?![\wé}])" % (CAPW, CAPW))
used = collections.Counter(); skipped_units = [0]
def conv_word(tok, first):
    if tok.endswith('.') and tok not in KEEP and tok.rstrip('.') not in KEEP and '.' not in tok.rstrip('.'):
        core = tok.rstrip('.')
        if len(core) < 2: return tok
        return conv_word(core, first) + tok[len(core):]
    if tok in KEEP or tok.rstrip('.') in KEEP: return tok
    if tok in FIXED: return FIXED[tok]
    if key(tok) in PROPER: return PROPER[key(tok)]
    lw = word_lower(tok)
    if not first and lw in FUNC: return lw
    return lw[:1].upper() + lw[1:]
def conv_run(run):
    parts = re.split(r"([ \-'])", run)
    toks = parts[0::2]; seps = parts[1::2]; out = []; i = 0
    while i < len(toks):
        for j in range(len(toks), i, -1):          # longest proper-name match
            cand = ''.join(sum(([toks[x], seps[x] if x < j - 1 else ''] for x in range(i, j)), []))
            if j - i > 1 and key(cand) in PROPER:
                out.append(PROPER[key(cand)]); break
        else:
            j = i + 1; out.append(conv_word(toks[i], i == 0))
        if j - 1 < len(seps): out.append(seps[j - 1])
        i = j
    res = ''.join(out); used[(run, res)] += 1
    return res
def is_shouting(text):
    t = re.sub(r'\{[^}]*\}|\\[nlp]', ' ', text)
    letters = [c for c in t if c.isalpha()]
    up = sum(c.isupper() for c in letters)
    words = re.findall(r"[A-Za-zÀ-ÿŒœ]+", t)
    return len(words) >= 4 and up >= 0.7 * len(letters)
def conv_text(t):
    if is_shouting(t):
        skipped_units[0] += 1; return t
    segs = re.split(r'(\{[^}]*\}|\\[nlp])', t)
    return ''.join(s if s.startswith(('{', '\\')) else RUN.sub(lambda m: conv_run(m.group(1)), s) for s in segs)

# .inc labels can span several .string lines: shouting is judged per line, which is close enough.
changed = 0
for f, rel in files(REPO):
    if rel.startswith('src/data/easy_chat/') and False: continue
    old = open(f, encoding='utf-8', errors='surrogateescape').read()
    new = map_text_fr(old, rel, conv_text)
    if new != old:
        changed += 1
        if APPLY: open(f, 'w', encoding='utf-8', errors='surrogateescape').write(new)
print('files changed', changed, 'shouting lines kept', skipped_units[0], 'runs', sum(used.values()))
with open(os.environ.get('LOT0_REPORT', 'mixed_case_report.tsv'), 'w', encoding='utf-8') as o:
    for (a, b), n in used.most_common(): o.write(f"{n}\t{a}\t{b}\n")
print('unresolved', unresolved.most_common(40))
print('ambiguous', ambiguous.most_common(40))
