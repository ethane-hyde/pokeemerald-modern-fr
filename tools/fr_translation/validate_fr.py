#!/usr/bin/env python3
"""
Validation script for Pokémon Modern Emerald French translation.

Checks:
  1. Charmap compliance for all _("...") strings in src/ and .string "..." in data/.
  2. Strict C buffer length limits (species, moves, abilities, items, trainer classes, dex categories).
  3. Region map JSON charmap compliance.
  4. Optional GBA proportional font pixel-width audit using gFontNormalLatinGlyphWidths from src/fonts.c.
  5. Optional report of strings that still look English (--english), with an
     optional ceiling (--english-max N) so CI fails if untranslated text grows.
"""

import argparse
import json
import os
import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

BUFFER_LIMITS = {
    "src/data/text/species_names.h": ("gSpeciesNames", 10),
    "src/data/text/move_names.h": ("gMoveNames", 12),
    "src/data/text/abilities.h": ("gAbilityNames", 12),
    "src/data/text/trainer_class_names.h": ("gTrainerClassNames", 12),
}

# Constants that expand to N bytes in pokeemerald charmap
MULTI_BYTE_MACROS = {
    "PKMN": 2,
    "POKEBLOCK": 5,
    "PK": 1,
    "MN": 1,
    "LV": 1,
    "SUPER_ER": 1,
    "SUPER_E": 1,
    "SUPER_RE": 1,
    "UNK_SPACER": 1,
    "UP_ARROW": 1,
    "DOWN_ARROW": 1,
    "LEFT_ARROW": 1,
    "RIGHT_ARROW": 1,
    "EMOJI_TILDE": 1,
}

# Estimated pixel widths for dynamic placeholder macros (worst-case / typical GBA width)
MACRO_PIXEL_ESTIMATES = {
    "PLAYER": 42,       # up to 7 chars (~6px avg)
    "RIVAL": 36,        # Flora / Brice
    "STR_VAR_1": 48,
    "STR_VAR_2": 48,
    "STR_VAR_3": 48,
    "B_ATK_NAME_WITH_PREFIX": 72,
    "B_DEF_NAME_WITH_PREFIX": 72,
    "B_EFF_NAME_WITH_PREFIX": 72,
    "B_CURRENT_MOVE": 66,
    "B_LAST_ITEM": 66,
    "PKMN": 16,
    "POKEBLOCK": 35,
    "LV": 10,
    "KUN": 0,
    "CHAN": 0,
}

# Zero-width control / formatting macros
ZERO_WIDTH_MACROS = {
    "COLOR", "HIGHLIGHT", "SHADOW", "COLOR_HIGHLIGHT_SHADOW", "PALETTE",
    "FONT", "RESET_FONT", "PAUSE", "PAUSE_UNTIL_PRESS", "WAIT_SE",
    "PLAY_BGM", "ESCAPE", "SHIFT_RIGHT", "SHIFT_DOWN", "FILL_WINDOW",
    "PLAY_SE", "CLEAR", "SKIP", "CLEAR_TO", "MIN_LETTER_SPACING",
    "JPN", "ENG", "PAUSE_MUSIC", "RESUME_MUSIC", "DYNAMIC",
    "RED", "GREEN", "BLUE", "DARK_GRAY", "LIGHT_GRAY", "WHITE",
    "LIGHT_RED", "LIGHT_GREEN", "LIGHT_BLUE", "TRANSPARENT",
    "SHADOW_COLOR", "TEXT_SPEED",
}


def load_charmap(charmap_path: Path):
    """Parse charmap.txt and return (char_to_bytes, valid_macros, valid_escapes)."""
    char_to_bytes = {}
    valid_macros = set()
    valid_escapes = {"n", "l", "p", '"', "\\", "$"}

    with charmap_path.open("r", encoding="utf-8") as f:
        for raw_line in f:
            line = raw_line.split("@", 1)[0].strip()
            if not line or "=" not in line:
                continue
            lhs, rhs = line.rsplit("=", 1)
            lhs = lhs.strip()
            hex_bytes = [int(tok, 16) for tok in rhs.strip().split() if re.fullmatch(r"[0-9A-Fa-f]{2}", tok)]
            if lhs.startswith("'") and lhs.endswith("'"):
                inner = lhs[1:-1]
                if inner == "\\'":
                    char_to_bytes["'"] = hex_bytes
                elif inner == "\\\\":
                    char_to_bytes["\\"] = hex_bytes
                elif inner == '\\"':
                    char_to_bytes['"'] = hex_bytes
                elif inner.startswith("\\"):
                    valid_escapes.add(inner[1:])
                else:
                    char_to_bytes[inner] = hex_bytes
            else:
                valid_macros.add(lhs)

    return char_to_bytes, valid_macros, valid_escapes


def load_font_widths(fonts_path: Path):
    """Parse gFontNormalLatinGlyphWidths from src/fonts.c."""
    if not fonts_path.exists():
        return []
    txt = fonts_path.read_text(encoding="utf-8", errors="ignore")
    m = re.search(r"gFontNormalLatinGlyphWidths\[\]\s*=\s*\{([^}]+)\};", txt, re.S)
    if not m:
        return []
    return [int(x) for x in re.findall(r"\d+", m.group(1))]


def measure_gba_string(text: str, char_to_bytes: dict, valid_macros: set, valid_escapes: set, font_widths=None):
    """
    Validate a pokeemerald string body (inside quotes) and return:
      (byte_len, max_line_px, widest_segment, errors)
    """
    errors = []
    byte_len = 0
    cur_px = 0
    max_px = 0
    cur_seg = []
    widest_seg = ""
    i = 0
    n = len(text)

    def flush_line():
        nonlocal cur_px, max_px, cur_seg, widest_seg
        if cur_px > max_px:
            max_px = cur_px
            widest_seg = "".join(cur_seg)
        cur_px = 0
        cur_seg = []

    while i < n:
        ch = text[i]
        if ch == "\\":
            if i + 1 >= n:
                errors.append("Dangling backslash at end of string")
                break
            nxt = text[i + 1]
            if nxt in ("n", "l", "p"):
                flush_line()
                byte_len += 1
                i += 2
                continue
            elif nxt in valid_escapes:
                byte_len += 1
                i += 2
                continue
            elif nxt == "x":
                byte_len += 1
                i += 4
                continue
            else:
                errors.append(f"Unknown escape sequence \\{nxt}")
                i += 2
                continue
        elif ch == "{":
            end = text.find("}", i + 1)
            if end == -1:
                errors.append(f"Unclosed macro brace at: {text[i:i+20]}")
                break
            macro_content = text[i + 1 : end].strip()
            macro_name = macro_content.split()[0] if macro_content else ""
            if not macro_name:
                errors.append("Empty {} macro")
            elif (
                macro_name not in valid_macros
                and not macro_name.startswith("0x")
                and not macro_name.isdigit()
            ):
                errors.append(f"Unknown macro {{{macro_content}}}")
            byte_len += MULTI_BYTE_MACROS.get(macro_name, 1)
            if macro_name not in ZERO_WIDTH_MACROS:
                cur_px += MACRO_PIXEL_ESTIMATES.get(macro_name, 6)
                cur_seg.append("{" + macro_content + "}")
            i = end + 1
            continue
        elif ch == "$":
            i += 1
            continue
        else:
            if ch not in char_to_bytes:
                errors.append(f"Invalid charmap character: {ch!r} (U+{ord(ch):04X})")
                cur_px += 6
            else:
                if font_widths:
                    for b in char_to_bytes[ch]:
                        cur_px += font_widths[b] if b < len(font_widths) else 6
                else:
                    cur_px += 6
            cur_seg.append(ch)
            byte_len += 1
            i += 1

    flush_line()
    return byte_len, max_px, widest_seg, errors


ASM_STRING_RE = re.compile(r'^\s*\.string\s+"((?:[^"\\]|\\.)*)"')


def extract_c_strings(content: str):
    """Yield (line_no, string_body) for all _(...) strings, handling multi-line concatenation."""
    idx = 0
    n = len(content)
    while True:
        pos = content.find("_(", idx)
        if pos == -1:
            break
        if pos > 0 and (content[pos - 1].isalnum() or content[pos - 1] == "_"):
            idx = pos + 2
            continue
        line_no = content.count("\n", 0, pos) + 1
        j = pos + 2
        parts = []
        ok = True
        while j < n:
            while j < n and content[j] in " \t\r\n":
                j += 1
            if j < n and content[j] == '"':
                j += 1
                buf = []
                while j < n:
                    c = content[j]
                    if c == "\\" and j + 1 < n:
                        buf.append(c)
                        buf.append(content[j + 1])
                        j += 2
                    elif c == '"':
                        j += 1
                        break
                    else:
                        buf.append(c)
                        j += 1
                parts.append("".join(buf))
            elif j < n and content[j] == ")":
                j += 1
                break
            else:
                ok = False
                break
        if ok and parts:
            yield line_no, "".join(parts)
        idx = max(j, pos + 2)


def validate_file(filepath: Path, char_to_bytes, valid_macros, valid_escapes, font_widths=None, max_px=None):
    """Return (errors, width_warnings) for a single file."""
    errors = []
    warnings = []
    rel = filepath.relative_to(REPO_ROOT).as_posix()
    try:
        text = filepath.read_text(encoding="utf-8")
    except UnicodeDecodeError as e:
        return [f"{rel}: UTF-8 decode error: {e}"], []

    if filepath.suffix in (".c", ".h"):
        for line_no, body in extract_c_strings(text):
            _, line_px, widest, errs = measure_gba_string(body, char_to_bytes, valid_macros, valid_escapes, font_widths)
            for err in errs:
                errors.append(f"{rel}:{line_no}: {err} | {body[:60]!r}")
            if max_px and line_px > max_px:
                warnings.append(f"{rel}:{line_no}: {line_px}px > {max_px}px | {widest[:60]!r}")
    elif filepath.suffix in (".inc", ".s"):
        lines = text.splitlines()
        i = 0
        while i < len(lines):
            m = ASM_STRING_RE.match(lines[i])
            if not m:
                i += 1
                continue
            start_line = i + 1
            parts = []
            while i < len(lines):
                ms = ASM_STRING_RE.match(lines[i])
                if ms:
                    parts.append(ms.group(1))
                    i += 1
                else:
                    break
            body = "".join(parts)
            _, line_px, widest, errs = measure_gba_string(body, char_to_bytes, valid_macros, valid_escapes, font_widths)
            for err in errs:
                errors.append(f"{rel}:{start_line}: {err} | {body[:60]!r}")
            if max_px and line_px > max_px:
                warnings.append(f"{rel}:{start_line}: {line_px}px > {max_px}px | {widest[:60]!r}")

    return errors, warnings


def validate_fixed_buffers(char_to_bytes, valid_macros, valid_escapes):
    """Validate strict C array buffer sizes."""
    errors = []
    entry_re = re.compile(r'\[\s*([A-Z0-9_]+)\s*\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')
    for rel, (table_name, max_len) in BUFFER_LIMITS.items():
        path = REPO_ROOT / rel
        if not path.exists():
            continue
        text = path.read_text(encoding="utf-8")
        start = text.find(table_name)
        if start == -1:
            continue
        block = text[start:]
        end = block.find("};")
        if end != -1:
            block = block[:end]
        base_line = text.count("\n", 0, start) + 1
        for m in entry_re.finditer(block):
            key, body = m.group(1), m.group(2)
            byte_len, _, _, _ = measure_gba_string(body, char_to_bytes, valid_macros, valid_escapes)
            if byte_len > max_len:
                line_no = base_line + block.count("\n", 0, m.start())
                errors.append(
                    f"{rel}:{line_no}: BUFFER OVERFLOW {key} = {body!r} ({byte_len} > {max_len})"
                )

    items_path = REPO_ROOT / "src/data/items.h"
    if items_path.exists():
        text = items_path.read_text(encoding="utf-8")
        for m in re.finditer(r'\.name\s*=\s*_\("((?:[^"\\]|\\.)*)"\)', text):
            body = m.group(1)
            byte_len, _, _, _ = measure_gba_string(body, char_to_bytes, valid_macros, valid_escapes)
            if byte_len > 14:
                line_no = text.count("\n", 0, m.start()) + 1
                errors.append(
                    f"src/data/items.h:{line_no}: BUFFER OVERFLOW item name {body!r} ({byte_len} > 14)"
                )

    dex_path = REPO_ROOT / "src/data/pokemon/pokedex_entries.h"
    if dex_path.exists():
        text = dex_path.read_text(encoding="utf-8")
        for m in re.finditer(r'\.categoryName\s*=\s*_\("((?:[^"\\]|\\.)*)"\)', text):
            body = m.group(1)
            byte_len, _, _, _ = measure_gba_string(body, char_to_bytes, valid_macros, valid_escapes)
            if byte_len > 11:
                line_no = text.count("\n", 0, m.start()) + 1
                errors.append(
                    f"src/data/pokemon/pokedex_entries.h:{line_no}: BUFFER OVERFLOW categoryName {body!r} ({byte_len} > 11)"
                )

    return errors


def validate_region_map_json(char_to_bytes, valid_macros, valid_escapes):
    errors = []
    path = REPO_ROOT / "src/data/region_map/region_map_sections.json"
    if not path.exists():
        return errors
    data = json.loads(path.read_text(encoding="utf-8"))
    for entry in data.get("map_sections", []):
        name = entry.get("name", "")
        if not name:
            continue
        _, _, _, errs = measure_gba_string(name, char_to_bytes, valid_macros, valid_escapes)
        for err in errs:
            errors.append(f"region_map_sections.json ({entry.get('map_section')}): {err} | {name!r}")
    return errors


# --- Untranslated (English) text detection -----------------------------------

# Files intentionally left in English (see translation/README.md).
ENGLISH_IGNORED = {
    "src/debug.c",
    "src/debug_pokemon_creator.c",
    "src/data/text/wonder_trade_OT_names.h",
    "data/scripts/test.inc",
    "data/scripts/debug.inc",
}

EN_WORDS = set("""
the you your you're i'm i've i'll it's is are was were and this that these those with what
have has had don't can't won't didn't isn't wasn't doesn't will would there their they here
from of to for on in at my me we our be been being if when where which who how why not but
please thanks thank let's just only some any all every very more most into out up about
""".split())
FR_WORDS = set("""
le la les un une des du de tu te toi ton ta tes vous votre vos est sont et ce cet cette ces
avec pour pas ne je j'ai mon ma mes nous notre il elle ils on qui que quoi où dans sur au aux
mais ou donc très bien c'est n'est d'un d'une l' qu'il s'il j'
""".split())
WORD_RE = re.compile(r"[A-Za-zÀ-ÿŒœ']+")


def looks_english(text: str) -> bool:
    """Heuristic: True if a string reads as English rather than French."""
    plain = re.sub(r"\\[nlp]|\{[^}]*\}|\$", " ", text)
    words = [w.lower() for w in WORD_RE.findall(plain)]
    if len(words) < 2:
        return False
    en = sum(w in EN_WORDS for w in words)
    fr = sum(w in FR_WORDS or w.startswith(("l'", "d'", "j'", "qu'", "n'", "s'", "c'")) for w in words)
    return en >= 2 and en > fr or (en >= 1 and fr == 0 and len(words) >= 3 and en * 3 >= len(words))




def english_units(rel: str, content: str):
    """Yield (line_no, text) per translatable unit: a .inc label's text, or a _() string."""
    if rel.endswith(".inc"):
        label_line, buf = None, []
        for no, line in enumerate(content.split("\n"), 1):
            m = ASM_STRING_RE.match(line)
            if m:
                if label_line is None:
                    label_line = no
                buf.append(m.group(1))
                continue
            if buf:
                yield label_line, "".join(buf)
            label_line, buf = None, []
        if buf:
            yield label_line, "".join(buf)
    else:
        yield from extract_c_strings(content)


def report_english(single_file=None):
    """Return {rel_path: [(line_no, text), ...]} of strings that still look English."""
    found = {}
    if single_file:
        paths = [REPO_ROOT / single_file]
    else:
        paths = []
        for root_dir in ("src", "data"):
            for dirpath, _, filenames in os.walk(REPO_ROOT / root_dir):
                paths += [Path(dirpath) / f for f in filenames if f.endswith((".c", ".h", ".inc"))]
    for path in sorted(paths):
        rel = path.relative_to(REPO_ROOT).as_posix()
        if rel in ENGLISH_IGNORED:
            continue
        content = path.read_text(encoding="utf-8", errors="replace")
        hits = [(no, t) for no, t in english_units(rel, content) if looks_english(t)]
        if hits:
            found[rel] = hits
    return found


def main():
    parser = argparse.ArgumentParser(description="Validate Modern Emerald FR translation.")
    parser.add_argument("--strict", action="store_true", help="Exit 1 if any error is found.")
    parser.add_argument("--file", type=str, help="Validate a single file relative to repo root.")
    parser.add_argument(
        "--max-px",
        type=int,
        default=0,
        help="Warn on lines wider than N pixels using gFontNormalLatinGlyphWidths (e.g. 208 for dialogue boxes).",
    )
    parser.add_argument("--english", action="store_true",
                        help="Report strings that still look English, counted per file.")
    parser.add_argument("--english-max", type=int, default=None,
                        help="With --english: exit 1 if more than N English strings remain.")
    parser.add_argument("--verbose", action="store_true", help="With --english: list every string.")
    args = parser.parse_args()

    if args.english:
        found = report_english(args.file)
        total = sum(len(v) for v in found.values())
        for rel, hits in sorted(found.items(), key=lambda kv: -len(kv[1])):
            print(f"{len(hits):5d}  {rel}")
            if args.verbose:
                for no, text in hits:
                    print(f"         {rel}:{no}: {text[:70]!r}")
        print(f"English-looking strings: {total} in {len(found)} file(s)")
        if args.english_max is not None and total > args.english_max:
            print(f"ERROR: {total} > --english-max {args.english_max}")
            sys.exit(1)
        return

    char_to_bytes, valid_macros, valid_escapes = load_charmap(REPO_ROOT / "charmap.txt")
    font_widths = load_font_widths(REPO_ROOT / "src/fonts.c") if args.max_px else None
    all_errors = []
    all_warnings = []

    if args.file:
        target = REPO_ROOT / args.file
        errs, warns = validate_file(
            target, char_to_bytes, valid_macros, valid_escapes, font_widths, args.max_px or None
        )
        all_errors.extend(errs)
        all_warnings.extend(warns)
    else:
        for root_dir in ("src", "data"):
            base = REPO_ROOT / root_dir
            for dirpath, _, filenames in os.walk(base):
                for fname in filenames:
                    if fname.endswith((".c", ".h", ".inc", ".s")):
                        fpath = Path(dirpath) / fname
                        errs, warns = validate_file(
                            fpath, char_to_bytes, valid_macros, valid_escapes, font_widths, args.max_px or None
                        )
                        all_errors.extend(errs)
                        all_warnings.extend(warns)
        all_errors.extend(validate_fixed_buffers(char_to_bytes, valid_macros, valid_escapes))
        all_errors.extend(validate_region_map_json(char_to_bytes, valid_macros, valid_escapes))

    if all_warnings:
        print(f"Found {len(all_warnings)} pixel-width warning(s) (> {args.max_px}px):")
        for w in all_warnings[:50]:
            print(f"  [WARN]  {w}")
        if len(all_warnings) > 50:
            print(f"  ... and {len(all_warnings) - 50} more.")

    if all_errors:
        print(f"Found {len(all_errors)} validation error(s):")
        for e in all_errors[:100]:
            print(f"  [ERROR] {e}")
        if len(all_errors) > 100:
            print(f"  ... and {len(all_errors) - 100} more.")
        if args.strict:
            sys.exit(1)
    else:
        print("OK: All charmap, macro, and buffer length checks passed!")


if __name__ == "__main__":
    main()
