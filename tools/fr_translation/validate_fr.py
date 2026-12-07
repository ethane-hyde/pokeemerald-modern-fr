#!/usr/bin/env python3
"""
Validation script for Pokémon Modern Emerald French translation.

Checks:
  1. Charmap compliance for all _("...") strings in src/ and .string "..." in data/.
  2. Strict C buffer length limits (species, moves, abilities, items, trainer classes, dex categories).
  3. Region map JSON charmap compliance.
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

# Constants that expand to 1 byte (or N bytes) in pokeemerald charmap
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


def load_charmap(charmap_path: Path):
    """Parse charmap.txt and return (valid_chars, valid_macros)."""
    valid_chars = set()
    valid_macros = set()

    # Standard escapes supported by preproc
    valid_escapes = {"n", "l", "p", '"', "\\", "$"}

    with charmap_path.open("r", encoding="utf-8") as f:
        for raw_line in f:
            line = raw_line.split("@", 1)[0].strip()
            if not line or "=" not in line:
                continue
            lhs = line.rsplit("=", 1)[0].strip()
            if lhs.startswith("'") and lhs.endswith("'"):
                inner = lhs[1:-1]
                if inner == "\\'":
                    valid_chars.add("'")
                elif inner == "\\\\":
                    valid_chars.add("\\")
                elif inner == '\\"':
                    valid_chars.add('"')
                elif inner.startswith("\\"):
                    valid_escapes.add(inner[1:])
                else:
                    valid_chars.add(inner)
            else:
                # Macro / constant name (e.g. PLAYER, PAUSE, COLOR, PKMN, etc.)
                valid_macros.add(lhs)

    return valid_chars, valid_macros, valid_escapes


def measure_gba_string(text: str, valid_chars: set, valid_macros: set, valid_escapes: set):
    """
    Validate a pokeemerald string body (inside quotes) and return (byte_len, errors).
    """
    errors = []
    byte_len = 0
    i = 0
    n = len(text)

    while i < n:
        ch = text[i]
        if ch == "\\":
            if i + 1 >= n:
                errors.append("Dangling backslash at end of string")
                break
            nxt = text[i + 1]
            if nxt in valid_escapes:
                byte_len += 1
                i += 2
                continue
            elif nxt == "x":
                # hex escape \xNN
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
                # Some dynamic/special macros like COLOR, SHADOW, HIGHLIGHT, PAUSE, CLEAR_TO, etc.
                # are in charmap.txt; flag unknown ones.
                errors.append(f"Unknown macro {{{macro_content}}}")
            byte_len += MULTI_BYTE_MACROS.get(macro_name, 1)
            i = end + 1
            continue
        elif ch == "$":
            # String terminator in .inc files
            i += 1
            continue
        else:
            if ch not in valid_chars:
                errors.append(f"Invalid charmap character: {ch!r} (U+{ord(ch):04X})")
            byte_len += 1
            i += 1

    return byte_len, errors


C_STRING_RE = re.compile(r'_\(\s*"((?:[^"\\]|\\.)*)"\s*\)')
ASM_STRING_RE = re.compile(r'^\s*\.string\s+"((?:[^"\\]|\\.)*)"')


def extract_c_strings(content: str):
    """Yield (line_no, string_body) for all _(...) strings, handling multi-line concatenation."""
    # Handle _("line1"\n "line2") by finding _( and collecting adjacent string literals
    idx = 0
    n = len(content)
    while True:
        pos = content.find("_(", idx)
        if pos == -1:
            break
        # Make sure it's not part of an identifier like foo_(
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


def validate_file(filepath: Path, valid_chars, valid_macros, valid_escapes):
    """Return list of error strings for a single file."""
    errors = []
    rel = filepath.relative_to(REPO_ROOT).as_posix()
    try:
        text = filepath.read_text(encoding="utf-8")
    except UnicodeDecodeError as e:
        return [f"{rel}: UTF-8 decode error: {e}"]

    if filepath.suffix in (".c", ".h"):
        for line_no, body in extract_c_strings(text):
            _, errs = measure_gba_string(body, valid_chars, valid_macros, valid_escapes)
            for err in errs:
                errors.append(f"{rel}:{line_no}: {err} | {body[:60]!r}")
    elif filepath.suffix in (".inc", ".s"):
        for line_no, line in enumerate(text.splitlines(), 1):
            m = ASM_STRING_RE.match(line)
            if m:
                body = m.group(1)
                _, errs = measure_gba_string(body, valid_chars, valid_macros, valid_escapes)
                for err in errs:
                    errors.append(f"{rel}:{line_no}: {err} | {body[:60]!r}")

    return errors


def validate_fixed_buffers(valid_chars, valid_macros, valid_escapes):
    """Validate strict C array buffer sizes."""
    errors = []

    # 1. Simple indexed tables: [KEY] = _("...")
    entry_re = re.compile(r'\[\s*([A-Z0-9_]+)\s*\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')
    for rel, (table_name, max_len) in BUFFER_LIMITS.items():
        path = REPO_ROOT / rel
        if not path.exists():
            continue
        text = path.read_text(encoding="utf-8")
        # Restrict to table_name block if abilities.h (which also has descriptions)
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
            byte_len, _ = measure_gba_string(body, valid_chars, valid_macros, valid_escapes)
            if byte_len > max_len:
                line_no = base_line + block.count("\n", 0, m.start())
                errors.append(
                    f"{rel}:{line_no}: BUFFER OVERFLOW {key} = {body!r} ({byte_len} > {max_len})"
                )

    # 2. src/data/items.h: .name = _("...") <= 14
    items_path = REPO_ROOT / "src/data/items.h"
    if items_path.exists():
        text = items_path.read_text(encoding="utf-8")
        for m in re.finditer(r'\.name\s*=\s*_\("((?:[^"\\]|\\.)*)"\)', text):
            body = m.group(1)
            byte_len, _ = measure_gba_string(body, valid_chars, valid_macros, valid_escapes)
            if byte_len > 14:
                line_no = text.count("\n", 0, m.start()) + 1
                errors.append(
                    f"src/data/items.h:{line_no}: BUFFER OVERFLOW item name {body!r} ({byte_len} > 14)"
                )

    # 3. src/data/pokemon/pokedex_entries.h: .categoryName = _("...") <= 11
    dex_path = REPO_ROOT / "src/data/pokemon/pokedex_entries.h"
    if dex_path.exists():
        text = dex_path.read_text(encoding="utf-8")
        for m in re.finditer(r'\.categoryName\s*=\s*_\("((?:[^"\\]|\\.)*)"\)', text):
            body = m.group(1)
            byte_len, _ = measure_gba_string(body, valid_chars, valid_macros, valid_escapes)
            if byte_len > 11:
                line_no = text.count("\n", 0, m.start()) + 1
                errors.append(
                    f"src/data/pokemon/pokedex_entries.h:{line_no}: BUFFER OVERFLOW categoryName {body!r} ({byte_len} > 11)"
                )

    return errors


def validate_region_map_json(valid_chars, valid_macros, valid_escapes):
    errors = []
    path = REPO_ROOT / "src/data/region_map/region_map_sections.json"
    if not path.exists():
        return errors
    data = json.loads(path.read_text(encoding="utf-8"))
    for entry in data.get("map_sections", []):
        name = entry.get("name", "")
        if not name:
            continue
        _, errs = measure_gba_string(name, valid_chars, valid_macros, valid_escapes)
        for err in errs:
            errors.append(f"region_map_sections.json ({entry.get('map_section')}): {err} | {name!r}")
    return errors


def main():
    parser = argparse.ArgumentParser(description="Validate Modern Emerald FR translation.")
    parser.add_argument("--strict", action="store_true", help="Exit 1 if any error is found.")
    parser.add_argument("--file", type=str, help="Validate a single file relative to repo root.")
    args = parser.parse_args()

    valid_chars, valid_macros, valid_escapes = load_charmap(REPO_ROOT / "charmap.txt")
    all_errors = []

    if args.file:
        target = REPO_ROOT / args.file
        all_errors.extend(validate_file(target, valid_chars, valid_macros, valid_escapes))
    else:
        for root_dir in ("src", "data"):
            base = REPO_ROOT / root_dir
            for dirpath, _, filenames in os.walk(base):
                for fname in filenames:
                    if fname.endswith((".c", ".h", ".inc", ".s")):
                        fpath = Path(dirpath) / fname
                        all_errors.extend(validate_file(fpath, valid_chars, valid_macros, valid_escapes))
        all_errors.extend(validate_fixed_buffers(valid_chars, valid_macros, valid_escapes))
        all_errors.extend(validate_region_map_json(valid_chars, valid_macros, valid_escapes))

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
