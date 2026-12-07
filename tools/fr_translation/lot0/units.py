import re, glob, os
IGN={"src/debug.c","src/debug_pokemon_creator.c","src/data/text/wonder_trade_OT_names.h","data/scripts/test.inc","data/scripts/debug.inc"}
INC_STR=re.compile(r'^(\s*\.string\s+")((?:[^"\\]|\\.)*)(".*)$')
C_STR=re.compile(r'(_\(\s*)((?:"(?:[^"\\]|\\.)*"\s*)+)(\))')
def files(root):
    out=[]
    for d in ('data','src'):
        for f in glob.glob(os.path.join(root,d,'**/*'),recursive=True):
            rel=os.path.relpath(f,root)
            if rel in IGN or not f.endswith(('.inc','.c','.h')): continue
            out.append((f,rel))
    return sorted(out)
def map_text(content, rel, fn):
    """apply fn to every user-visible string literal body"""
    if rel.endswith('.inc'):
        lines=content.split('\n')
        for i,l in enumerate(lines):
            m=INC_STR.match(l)
            if m: lines[i]=m.group(1)+fn(m.group(2))+m.group(3)
        return '\n'.join(lines)
    def rep(m):
        body=re.sub(r'"((?:[^"\\]|\\.)*)"', lambda q:'"'+fn(q.group(1))+'"', m.group(2))
        return m.group(1)+body+m.group(3)
    return C_STR.sub(rep, content)

# Strings identical to Modern Emerald's English source are upstream design (e.g. ME's
# all-caps option menus): leave them untouched.
import subprocess as _sp
_MASTER = os.environ.get('ME_MASTER', 'master')
_master_cache = {}
def master_strings(rel):
    if rel not in _master_cache:
        s = set()
        p = os.path.join(_MASTER, rel)
        if os.path.exists(p):
            map_text(open(p, encoding='utf-8', errors='surrogateescape').read(), rel, lambda t: (s.add(t), t)[1])
        _master_cache[rel] = s
    return _master_cache[rel]
def map_text_fr(content, rel, fn):
    ms = master_strings(rel)
    return map_text(content, rel, lambda t: t if t in ms else fn(t))
