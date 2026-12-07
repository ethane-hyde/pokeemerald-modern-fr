#!/usr/bin/env python3
"""Création et application de patchs BPS (format beat de byuu), sans dépendance.

Utilisation :
    python3 bps.py create  base.gba  cible.gba  sortie.bps  [--meta "texte"]
    python3 bps.py apply   base.gba  patch.bps  sortie.gba
    python3 bps.py info    patch.bps

Le patch contient les CRC32 de la ROM de base, de la ROM cible et du patch :
`apply` refuse une ROM de base différente de celle qui a servi à créer le patch,
et vérifie que la ROM produite est identique à la ROM cible.
Les patchs produits sont compatibles avec Floating IPS (Flips), beat, Rom Patcher JS
et le chargement automatique de patch de mGBA (fichier .bps du même nom que la ROM).
"""

import argparse
import sys
import zlib

MAGIC = b"BPS1"
SOURCE_READ, TARGET_READ, SOURCE_COPY, TARGET_COPY = range(4)

KEY = 16          # taille de la clé d'indexation (octets)
STEP = 16         # pas d'indexation de la ROM de base
MIN_COPY = 24     # longueur minimale d'une copie pour qu'elle vaille le coup


def crc32(data):
    return zlib.crc32(data) & 0xFFFFFFFF


def encode_number(n):
    out = bytearray()
    while True:
        x = n & 0x7F
        n >>= 7
        if n == 0:
            out.append(0x80 | x)
            return bytes(out)
        out.append(x)
        n -= 1


def decode_number(buf, pos):
    data, shift = 0, 1
    while True:
        x = buf[pos]
        pos += 1
        data += (x & 0x7F) * shift
        if x & 0x80:
            return data, pos
        shift <<= 7
        data += shift


def encode_signed(n):
    return encode_number((abs(n) << 1) | (1 if n < 0 else 0))


def match_len(a, ai, b, bi, limit):
    """Longueur du préfixe commun a[ai:] / b[bi:], bornée par limit (recherche dichotomique sur memcmp)."""
    limit = min(limit, len(a) - ai, len(b) - bi)
    if limit <= 0 or a[ai] != b[bi]:
        return 0
    lo, hi = 1, limit
    # croissance exponentielle puis dichotomie : rapide sur les longues correspondances
    step = 64
    while lo + step <= hi and a[ai:ai + lo + step] == b[bi:bi + lo + step]:
        lo += step
        step *= 2
    hi = min(hi, lo + step)
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if a[ai:ai + mid] == b[bi:bi + mid]:
            lo = mid
        else:
            hi = mid - 1
    return lo


def create(source, target, metadata=b""):
    src = memoryview(source)
    tgt = memoryview(target)
    n = len(target)

    index = {}
    for s in range(0, len(source) - KEY + 1, STEP):
        k = source[s:s + KEY]
        if k not in index:
            index[k] = s

    out = bytearray(MAGIC)
    out += encode_number(len(source))
    out += encode_number(len(target))
    out += encode_number(len(metadata))
    out += metadata

    literal_start = None
    src_rel = 0   # curseur relatif de SourceCopy
    tgt_rel = 0   # curseur relatif de TargetCopy

    def flush_literal(end):
        nonlocal literal_start
        if literal_start is not None and end > literal_start:
            length = end - literal_start
            out.extend(encode_number(((length - 1) << 2) | TARGET_READ))
            out.extend(target[literal_start:end])
        literal_start = None

    t = 0
    while t < n:
        best_len, best_kind, best_from = 0, None, 0

        # 1) même offset dans la ROM de base (SourceRead)
        if t < len(source):
            L = match_len(src, t, tgt, t, n - t)
            if L >= 4:
                best_len, best_kind = L, SOURCE_READ

        # 2) suite de la dernière copie (SourceCopy)
        if best_len < MIN_COPY * 4:
            L = match_len(src, src_rel, tgt, t, n - t) if src_rel < len(source) else 0
            if L > best_len and L >= MIN_COPY:
                best_len, best_kind, best_from = L, SOURCE_COPY, src_rel

        # 3) recherche dans l'index de la ROM de base
        if best_len < MIN_COPY * 4 and t + KEY <= n:
            for back in range(STEP):
                tt = t + back
                if tt + KEY > n:
                    break
                s = index.get(bytes(tgt[tt:tt + KEY]))
                if s is None:
                    continue
                s0 = s - back
                if s0 < 0:
                    continue
                L = match_len(src, s0, tgt, t, n - t)
                if L > best_len and L >= MIN_COPY:
                    best_len, best_kind, best_from = L, SOURCE_COPY, s0
                break

        # 4) répétition d'un octet (bourrage 0xFF/0x00) : TargetCopy chevauchant
        if best_len < MIN_COPY and t > 0:
            L = match_len(tgt, t - 1, tgt, t, n - t)
            if L >= MIN_COPY:
                best_len, best_kind, best_from = L, TARGET_COPY, t - 1

        if best_kind is None:
            if literal_start is None:
                literal_start = t
            t += 1
            continue

        flush_literal(t)
        out += encode_number(((best_len - 1) << 2) | best_kind)
        if best_kind == SOURCE_COPY:
            out += encode_signed(best_from - src_rel)
            src_rel = best_from + best_len
        elif best_kind == TARGET_COPY:
            out += encode_signed(best_from - tgt_rel)
            tgt_rel = best_from + best_len
        t += best_len

    flush_literal(n)
    out += crc32(source).to_bytes(4, "little")
    out += crc32(target).to_bytes(4, "little")
    out += crc32(out).to_bytes(4, "little")
    return bytes(out)


def parse_header(patch):
    if patch[:4] != MAGIC:
        raise ValueError("ce fichier n'est pas un patch BPS")
    if crc32(patch[:-4]) != int.from_bytes(patch[-4:], "little"):
        raise ValueError("patch corrompu (CRC32 du patch invalide)")
    pos = 4
    src_size, pos = decode_number(patch, pos)
    tgt_size, pos = decode_number(patch, pos)
    meta_size, pos = decode_number(patch, pos)
    meta = patch[pos:pos + meta_size]
    pos += meta_size
    src_crc = int.from_bytes(patch[-12:-8], "little")
    tgt_crc = int.from_bytes(patch[-8:-4], "little")
    return src_size, tgt_size, meta, pos, src_crc, tgt_crc


def apply(source, patch):
    src_size, tgt_size, _meta, pos, src_crc, tgt_crc = parse_header(patch)
    if len(source) != src_size or crc32(source) != src_crc:
        raise ValueError(
            "mauvaise ROM de base : attendu %d octets, CRC32 %08X ; reçu %d octets, CRC32 %08X"
            % (src_size, src_crc, len(source), crc32(source)))
    out = bytearray(tgt_size)
    o = 0
    src_rel = tgt_rel = 0
    end = len(patch) - 12
    while pos < end:
        data, pos = decode_number(patch, pos)
        cmd, length = data & 3, (data >> 2) + 1
        if cmd == SOURCE_READ:
            out[o:o + length] = source[o:o + length]
        elif cmd == TARGET_READ:
            out[o:o + length] = patch[pos:pos + length]
            pos += length
        else:
            d, pos = decode_number(patch, pos)
            d = -(d >> 1) if d & 1 else d >> 1
            if cmd == SOURCE_COPY:
                src_rel += d
                out[o:o + length] = source[src_rel:src_rel + length]
                src_rel += length
            else:
                tgt_rel += d
                for i in range(length):  # chevauchement possible : copie octet par octet
                    out[o + i] = out[tgt_rel + i]
                tgt_rel += length
        o += length
    if crc32(out) != tgt_crc:
        raise ValueError("la ROM produite ne correspond pas à la cible (CRC32 %08X)" % crc32(out))
    return bytes(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("create")
    c.add_argument("base"); c.add_argument("cible"); c.add_argument("sortie")
    c.add_argument("--meta", default="")
    a = sub.add_parser("apply")
    a.add_argument("base"); a.add_argument("patch"); a.add_argument("sortie")
    i = sub.add_parser("info")
    i.add_argument("patch")
    args = ap.parse_args()

    try:
        if args.cmd == "create":
            src = open(args.base, "rb").read()
            tgt = open(args.cible, "rb").read()
            patch = create(src, tgt, args.meta.encode("utf-8"))
            # contrôle systématique : le patch doit reconstruire exactement la cible
            if apply(src, patch) != tgt:
                raise ValueError("auto-vérification du patch échouée")
            open(args.sortie, "wb").write(patch)
            print("%s : %d octets (base CRC32 %08X -> cible CRC32 %08X)"
                  % (args.sortie, len(patch), crc32(src), crc32(tgt)))
        elif args.cmd == "apply":
            out = apply(open(args.base, "rb").read(), open(args.patch, "rb").read())
            open(args.sortie, "wb").write(out)
            print("%s : %d octets, CRC32 %08X" % (args.sortie, len(out), crc32(out)))
        else:
            src_size, tgt_size, meta, _p, src_crc, tgt_crc = parse_header(open(args.patch, "rb").read())
            print("base  : %d octets, CRC32 %08X" % (src_size, src_crc))
            print("cible : %d octets, CRC32 %08X" % (tgt_size, tgt_crc))
            if meta:
                print("meta  :", meta.decode("utf-8", "replace"))
    except (ValueError, OSError) as e:
        print("Erreur :", e, file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
