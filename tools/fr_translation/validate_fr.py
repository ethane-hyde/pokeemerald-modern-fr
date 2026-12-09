#!/usr/bin/env python3
"""
Validation and audit script for Pokémon Modern Emerald French translation.

Checks:
  1. Charmap compliance for all _("...") strings in src/ and .string "..." in data/.
  2. Strict C buffer length limits (species, moves, abilities, items, trainer classes, dex categories).
  3. Region map JSON charmap compliance.
  4. Optional GBA proportional font pixel-width audit (--max-px) using src/fonts.c.
  5. Optional untranslated English detection (--audit-en) comparing against git `master`
     plus English stopword heuristics (excludes intentionally ignored Debug/OT files).
  6. Optional 3G ALL-CAPS casing inconsistency audit (--check-caps), including function words
     left in capitals inside mixed-case text ("Sauvegarde EN Cours") and missing É ("Eteignez").
  8. Strict: no {PLAY_BGM}/{PLAY_SE}/{PLAY_FANFARE} without argument, no colour code followed by
     raw bytes, no {PKMN} glyph in visible text.
  7. Strict: item names <= 13 bytes (ITEM_NAME_LENGTH = 14 includes the terminator), no
     mid-sentence "D'" ("le Champion D'Arène" -> "d'Arène"), no function word left in capitals
     and no missing É in mixed-case text ("Sauvegarde EN Cours", "N'Eteignez").
"""

import argparse
import json
import os
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

BUFFER_LIMITS = {
    "src/data/text/species_names.h": ("gSpeciesNames", 10),
    "src/data/text/move_names.h": ("gMoveNames", 12),
    "src/data/text/abilities.h": ("gAbilityNames", 12),
    "src/data/text/trainer_class_names.h": ("gTrainerClassNames", 12),
}

# Files intentionally left in English per project policy
IGNORED_ENGLISH_FILES = {
    "src/debug.c",
    "src/debug_pokemon_creator.c",
    "src/data/text/wonder_trade_OT_names.h",
    "data/scripts/test.inc",
    "data/scripts/debug.inc",
    "src/data/credits.h",  # Credit roles / Japanese dev names
}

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

MACRO_PIXEL_ESTIMATES = {
    "PLAYER": 42,
    "RIVAL": 36,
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
    # Icônes de boutons (largeurs de sKeypadIcons, gflib/text.c)
    "A_BUTTON": 8,
    "B_BUTTON": 8,
    "L_BUTTON": 16,
    "R_BUTTON": 16,
    "START_BUTTON": 24,
    "SELECT_BUTTON": 24,
    "DPAD_UP": 8,
    "DPAD_DOWN": 8,
    "DPAD_LEFT": 8,
    "DPAD_RIGHT": 8,
    "DPAD_UPDOWN": 8,
    "DPAD_LEFTRIGHT": 8,
    "DPAD_NONE": 8,
}

ZERO_WIDTH_MACROS = {
    "COLOR", "HIGHLIGHT", "SHADOW", "COLOR_HIGHLIGHT_SHADOW", "PALETTE",
    "FONT", "FONT_NORMAL", "FONT_SMALL", "FONT_SHORT", "FONT_NARROW", "FONT_SMALL_NARROW",
    "RESET_FONT", "PAUSE", "PAUSE_UNTIL_PRESS", "WAIT_SE",
    "PLAY_BGM", "ESCAPE", "SHIFT_RIGHT", "SHIFT_DOWN", "FILL_WINDOW",
    "PLAY_SE", "CLEAR", "SKIP", "CLEAR_TO", "MIN_LETTER_SPACING",
    "JPN", "ENG", "PAUSE_MUSIC", "RESUME_MUSIC", "DYNAMIC",
    "RED", "GREEN", "BLUE", "DARK_GRAY", "LIGHT_GRAY", "WHITE",
    "LIGHT_RED", "LIGHT_GREEN", "LIGHT_BLUE", "TRANSPARENT",
    "SHADOW_COLOR", "TEXT_SPEED",
}

# Unmistakably English function words / contractions (not French words)
ENGLISH_MARKERS = {
    "the", "this", "that", "these", "those", "with", "from", "your", "you",
    "they", "their", "them", "have", "has", "had", "will", "would", "could",
    "should", "can't", "don't", "doesn't", "didn't", "won't", "isn't", "aren't",
    "you're", "i'm", "we're", "it's", "that's", "what's", "there's", "let's",
    "here", "there", "where", "when", "what", "which", "who", "how", "why",
    "because", "about", "after", "before", "between", "through", "during",
    "without", "again", "always", "never", "really", "very", "just", "only",
    "also", "into", "over", "under", "some", "many", "much", "more", "most",
    "other", "another", "every", "each", "both", "few", "own", "same", "such",
    "than", "then", "now", "well", "back", "even", "still", "way", "take",
    "make", "like", "know", "think", "come", "want", "look", "give", "find",
    "tell", "please", "thank", "thanks", "sorry", "hello", "welcome", "battle",
    "trainer", "wild", "caught", "fainted", "cannot", "enabled", "disabled",
    "settings", "randomizer", "press", "button", "choose", "select", "cancel",
}

# Acronyms allowed to remain ALL-CAPS in mixed-case FR text
ALLOWED_CAPS = {
    "PC", "PV", "PP", "CT", "CS", "KO", "TV", "OK", "ADN", "EV", "IV", "VS",
    "ID", "XP", "NO", "GBA", "AGB", "PNJ", "PKMN", "LV", "HP", "BP", "PCO",
    "LINK", "GTS", "EX", "SELECT", "START", "II", "III", "VI", "VII", "VIII",
    "IX", "XI", "XII", "HM", "TM", "PS", "RN", "MT", "MME", "MLLE", "UNUSED",
    # Sigles des menus Modern Emerald (Lot 2) : STAB, jeux abrégés
    "STAB", "DPPL", "HGSS", "RFVF",
    "BWAHAHA", "MOUAHAHA", "HAHA", "HAHAHA", "HIHI", "HOHO", "STOP", "WHOA",
    "WOAH", "WAOUH", "OUAIS", "GRRR", "ROAR", "BOOM", "BOUM", "CRAC", "CLIC",
    "DING", "DONG", "GLOUPS", "MIAM", "BZZZ", "ZZZZ", "AAAAH", "AAAH", "OHHH",
    "AHHH", "EHHH", "HHHH", "MMMM", "NON", "OUI", "HEY", "YES", "YAY",
    "TEST", "DEBUG", "INFO", "AUTO", "FAST", "SLOW", "HARD", "EASY", "OFF",
    "GAME", "FREAK", "NINTENDO", "CREATURES", "SARL",
}


def load_charmap(charmap_path: Path):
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
    if not fonts_path.exists():
        return []
    txt = fonts_path.read_text(encoding="utf-8", errors="ignore")
    m = re.search(r"gFontNormalLatinGlyphWidths\[\]\s*=\s*\{([^}]+)\};", txt, re.S)
    if not m:
        return []
    return [int(x) for x in re.findall(r"\d+", m.group(1))]


def measure_gba_string(text: str, char_to_bytes: dict, valid_macros: set, valid_escapes: set, font_widths=None):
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
LABEL_RE = re.compile(r'^([A-Za-z0-9_]+)::?')


def extract_c_strings(content: str):
    idx = 0
    n = len(content)
    while True:
        pos = content.find("_(", idx)
        if pos == -1:
            break
        if pos > 0 and content[pos - 1].isalnum():
            idx = pos + 2
            continue
        if pos > 0 and content[pos - 1] == "_":
            if pos >= 2 and (content[pos - 2].isalnum() or content[pos - 2] == "_"):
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


def extract_asm_blocks(content: str):
    """Yield (start_line, label_or_none, joined_body) for contiguous .string blocks."""
    lines = content.splitlines()
    cur_label = None
    i = 0
    while i < len(lines):
        ml = LABEL_RE.match(lines[i])
        if ml:
            cur_label = ml.group(1)
            i += 1
            continue
        m = ASM_STRING_RE.match(lines[i])
        if not m:
            if lines[i].strip() and not lines[i].strip().startswith(("@", "//")):
                cur_label = None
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
        yield start_line, cur_label, "".join(parts)


def clean_plain_text(body: str) -> str:
    s = re.sub(r'\{[^{}]*\}', ' ', body)
    s = re.sub(r'\\x[0-9A-Fa-f]{2}|\\[nlp"\\$]', ' ', s)
    s = s.replace("$", " ")
    return re.sub(r'\s+', ' ', s).strip()


# Anglicismes présents tels quels dans la VF officielle (Easy Chat « Expressions branchées »).
OFFICIAL_FR_ANGLICISMS = {
    "has been",
}

ROUTE_SIGN_RE = re.compile(r'(?:Route \d+\s*)+')


def looks_english(body: str) -> bool:
    """Heuristic: returns True if string has clear English markers and no French accents."""
    plain = clean_plain_text(body)
    if len(plain) < 6:
        return False
    if plain.lower() in OFFICIAL_FR_ANGLICISMS:
        return False
    # French accents are strong evidence of French (except POKéMON / Café)
    plain_no_poke = re.sub(r'pok[ée](?:mon|dex|nav|ball|bloc)?', '', plain, flags=re.I)
    if re.search(r'[àâçèéêëîïôœùûÀÂÇÈÉÊËÎÏÔŒÙÛ]', plain_no_poke):
        return False
    words = re.findall(r"[a-z]+(?:'[a-z]+)?", plain.lower())
    if not words:
        return False
    hits = [w for w in words if w in ENGLISH_MARKERS]
    if len(hits) >= 2:
        return True
    if len(hits) == 1 and len(words) <= 4:
        return True
    return False


def get_master_content(rel: str) -> str:
    for ref in ("master", "origin/master"):
        try:
            return subprocess.check_output(
                ["git", "show", f"{ref}:{rel}"],
                cwd=REPO_ROOT,
                stderr=subprocess.DEVNULL,
                text=True,
            )
        except subprocess.CalledProcessError:
            continue
    return ""


def audit_english_file(filepath: Path):
    """Return list of (line_no, reason, preview) for strings likely still in English."""
    rel = filepath.relative_to(REPO_ROOT).as_posix()
    if rel in IGNORED_ENGLISH_FILES:
        return []
    text = filepath.read_text(encoding="utf-8", errors="ignore")
    master_text = get_master_content(rel)
    findings = []

    if filepath.suffix in (".inc", ".s"):
        master_by_label = {}
        if master_text:
            for _, lbl, body in extract_asm_blocks(master_text):
                if lbl:
                    master_by_label[lbl] = clean_plain_text(body).lower()
        for line_no, lbl, body in extract_asm_blocks(text):
            plain = clean_plain_text(body)
            pl = plain.lower()
            words = re.findall(r'[a-zA-Z]+', plain)
            if len(words) <= 1 and len(plain) <= 10:
                continue
            # Route signs ("Route 110 <- Route 103") are identical in French.
            if ROUTE_SIGN_RE.fullmatch(plain):
                continue
            same_as_master = bool(lbl and lbl in master_by_label and master_by_label[lbl] == pl and len(words) >= 2)
            en_heur = looks_english(body)
            if same_as_master or en_heur:
                reason = "same-as-master" if same_as_master else "english-heuristic"
                findings.append((line_no, reason, plain[:65]))
    elif filepath.suffix in (".c", ".h"):
        master_set = set()
        if master_text:
            for _, body in extract_c_strings(master_text):
                pl = clean_plain_text(body).lower()
                if len(re.findall(r'[a-z]+', pl)) >= 2:
                    master_set.add(pl)
        for line_no, body in extract_c_strings(text):
            plain = clean_plain_text(body)
            pl = plain.lower()
            words = re.findall(r'[a-zA-Z]+', plain)
            if len(words) <= 1 and len(plain) <= 10:
                continue
            same_as_master = (pl in master_set and looks_english(body))
            en_heur = looks_english(body)
            if same_as_master or en_heur:
                reason = "same-as-master" if same_as_master else "english-heuristic"
                findings.append((line_no, reason, plain[:65]))
    return findings


def check_3g_caps_file(filepath: Path):
    """Detect lingering 3G ALL-CAPS terms (POKéMON or 4+ letter ALL-CAPS words not in whitelist)."""
    rel = filepath.relative_to(REPO_ROOT).as_posix()
    if rel in IGNORED_ENGLISH_FILES:
        return []
    text = filepath.read_text(encoding="utf-8", errors="ignore")
    findings = []

    def scan_body(line_no, body):
        plain = re.sub(r'\{[^{}]*\}|\\x[0-9A-Fa-f]{2}|\\[nlp"\\$]', ' ', body)
        if "POKé" in plain:
            findings.append((line_no, "POKé*", plain.strip()[:60]))
            return
        if re.search(r'[a-zà-öø-ÿ]', plain):
            fw = FUNCTION_WORDS_CAPS_RE.search(plain)
            if fw:
                findings.append((line_no, "mot-outil " + fw.group(1), plain.strip()[:60]))
                return
            me = MISSING_E_ACUTE_RE.search(plain)
            if me:
                findings.append((line_no, "É manquant", plain.strip()[:60]))
                return
        for m in re.finditer(r'(?<![A-Za-zÀ-ÖØ-öø-ÿ])([A-ZÀ-ÖØ-Þ]{4,})(?![A-Za-zÀ-ÖØ-öø-ÿ])', plain):
            w = m.group(1)
            if w in ALLOWED_CAPS or re.search(r'(.)\1\1', w) or re.match(r'^(CT|CS)\d+', w):
                continue
            findings.append((line_no, w, plain.strip()[:60]))
            break

    if filepath.suffix in (".inc", ".s"):
        for line_no, _, body in extract_asm_blocks(text):
            scan_body(line_no, body)
    elif filepath.suffix in (".c", ".h"):
        for line_no, body in extract_c_strings(text):
            scan_body(line_no, body)
    return findings


# « le Champion D'Arène » : D' majuscule après un mot ou une virgule (y compris après \n / \l).
# Les mots isolés du Easy Chat (« D'Accord ») ne sont pas des phrases et sont exclus.
MID_SENTENCE_D_RE = re.compile(r"(?:(?<=[A-Za-zÀ-ÖØ-öø-ÿ,] )|(?<=[A-Za-zÀ-ÖØ-öø-ÿ,]\\[nl])|(?<=[A-Za-zÀ-ÖØ-öø-ÿ,] \\[nl]))D'(?=[A-Za-zÀ-ÖØ-öø-ÿ])")
MID_SENTENCE_D_SKIP_PREFIXES = ("src/data/easy_chat/",)

# Mots-outils restés en majuscules au milieu d'une phrase en casse mixte (« Sauvegarde EN Cours »,
# « N'Eteignez PAS LA Console ») : résidus de la décapitalisation 3G que --check-caps (4+ lettres) ne voit pas.
FUNCTION_WORDS_CAPS = {
    "EN", "PAS", "LA", "LE", "LES", "NE", "DE", "DES", "DU", "UN", "UNE", "ET", "OU", "AU", "AUX",
    "EST", "SUR", "DANS", "POUR", "PAR", "NOS", "VOS", "SON", "SA", "SES", "CE", "CET", "CETTE",
}
FUNCTION_WORDS_CAPS_RE = re.compile(
    r"(?<![A-Za-zÀ-ÖØ-öø-ÿ'])(" + "|".join(sorted(FUNCTION_WORDS_CAPS, key=len, reverse=True)) + r")(?![A-Za-zÀ-ÖØ-öø-ÿ'.])"
)
# Majuscule initiale sans accent sur des mots courants (« Eteignez », « Ecran ») : É attendu.
MISSING_E_ACUTE_RE = re.compile(r"(?<![A-Za-zÀ-ÖØ-öø-ÿ])E(?=teign|cran|tat|quipe|change|volu|lectri|nergi|toile|crit)")


def find_case_issues(rel: str, body: str):
    """Mots-outils en majuscules et É manquant dans un texte en casse mixte (erreurs strictes)."""
    if rel in IGNORED_ENGLISH_FILES:
        return []
    plain = re.sub(r'\{[^{}]*\}|\\x[0-9A-Fa-f]{2}|\\[nlp"\\$]', ' ', body)
    if not re.search(r'[a-zà-öø-ÿ]', plain):
        return []
    issues = []
    for m in FUNCTION_WORDS_CAPS_RE.finditer(plain):
        issues.append(f"mot-outil en majuscules « {m.group(1)} »")
    for m in MISSING_E_ACUTE_RE.finditer(plain):
        issues.append(f"É manquant « {plain[m.start():m.start() + 10].split()[0]} »")
    return issues


def find_mid_sentence_d(rel: str, body: str):
    if rel.startswith(MID_SENTENCE_D_SKIP_PREFIXES) or rel in IGNORED_ENGLISH_FILES:
        return []
    return [m.start() for m in MID_SENTENCE_D_RE.finditer(body)]


def validate_file(filepath: Path, char_to_bytes, valid_macros, valid_escapes, font_widths=None, max_px=None):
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
            for pos in find_mid_sentence_d(rel, body):
                errors.append(f"{rel}:{line_no}: D' majuscule en milieu de phrase (d') | {body[max(0, pos - 25):pos + 20]!r}")
            for issue in find_case_issues(rel, body):
                errors.append(f"{rel}:{line_no}: {issue} | {body[:60]!r}")
            if max_px and line_px > max_px:
                warnings.append(f"{rel}:{line_no}: {line_px}px > {max_px}px | {widest[:60]!r}")
    elif filepath.suffix in (".inc", ".s"):
        for start_line, _, body in extract_asm_blocks(text):
            _, line_px, widest, errs = measure_gba_string(body, char_to_bytes, valid_macros, valid_escapes, font_widths)
            for err in errs:
                errors.append(f"{rel}:{start_line}: {err} | {body[:60]!r}")
            for pos in find_mid_sentence_d(rel, body):
                errors.append(f"{rel}:{start_line}: D' majuscule en milieu de phrase (d') | {body[max(0, pos - 25):pos + 20]!r}")
            for issue in find_case_issues(rel, body):
                errors.append(f"{rel}:{start_line}: {issue} | {body[:60]!r}")
            if max_px and line_px > max_px:
                warnings.append(f"{rel}:{start_line}: {line_px}px > {max_px}px | {widest[:60]!r}")

    return errors, warnings


def validate_fixed_buffers(char_to_bytes, valid_macros, valid_escapes):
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
            # u8 name[ITEM_NAME_LENGTH] (14) sans +1 : le terminateur $ prend le 14e octet.
            if byte_len > 13:
                line_no = text.count("\n", 0, m.start()) + 1
                errors.append(
                    f"src/data/items.h:{line_no}: BUFFER OVERFLOW item name {body!r} ({byte_len} > 13, + terminateur)"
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


def validate_pokedex_widths(char_to_bytes, valid_macros, valid_escapes, font_widths, max_px=224):
    """Vérifie que toutes les descriptions du Pokédex tiennent dans <= 224 px (FONT_NORMAL)."""
    errors = []
    path = REPO_ROOT / "src/data/pokemon/pokedex_text.h"
    if not path.exists() or not font_widths:
        return errors
    text = path.read_text(encoding="utf-8")
    for line_no, body in extract_c_strings(text):
        _, line_px, widest, _ = measure_gba_string(body, char_to_bytes, valid_macros, valid_escapes, font_widths)
        if line_px > max_px:
            errors.append(
                f"src/data/pokemon/pokedex_text.h:{line_no}: POKEDEX OVERFLOW {line_px}px > {max_px}px | {widest[:60]!r}"
            )
    return errors


PLACEHOLDER_RE = re.compile(r'\{(?:STR_VAR_[123]|B_[A-Z0-9_]+)\}')


def validate_string_append_placeholders():
    """Détecte tout StringAppend(..., sym) où sym contient un placeholder {STR_VAR_*}/{B_*} non expansé."""
    errors = []
    str_def_re = re.compile(
        r'\b(?:const\s+)?u8\s+([A-Za-z_][A-Za-z0-9_]*)\[\s*\]\s*=\s*_\(((?:\s*"(?:[^"\\]|\\.)*"\s*)+)\);'
    )
    append_re = re.compile(r'\bStringAppend\s*\(\s*([^,]+?)\s*,\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)')

    global_defs = {}
    strings_c = REPO_ROOT / "src/strings.c"
    if strings_c.exists():
        for m in str_def_re.finditer(strings_c.read_text(encoding="utf-8", errors="ignore")):
            body = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(2)))
            global_defs[m.group(1)] = body

    src_dir = REPO_ROOT / "src"
    for dirpath, _, filenames in os.walk(src_dir):
        for fname in sorted(filenames):
            if not fname.endswith(".c"):
                continue
            fpath = Path(dirpath) / fname
            rel = fpath.relative_to(REPO_ROOT).as_posix()
            if rel in IGNORED_ENGLISH_FILES:
                continue
            text = fpath.read_text(encoding="utf-8", errors="ignore")
            if "StringAppend" not in text:
                continue
            local_defs = {}
            for m in str_def_re.finditer(text):
                body = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(2)))
                local_defs[m.group(1)] = body
            for m in append_re.finditer(text):
                dst_expr, sym = m.group(1), m.group(2)
                body = local_defs.get(sym, global_defs.get(sym))
                if body and PLACEHOLDER_RE.search(body):
                    after = text[m.end():m.end() + 400]
                    if re.search(r'\bStringExpandPlaceholders\s*\([^,]+,\s*' + re.escape(dst_expr) + r'\s*\)', after):
                        continue
                    line_no = text.count("\n", 0, m.start()) + 1
                    errors.append(
                        f"{rel}:{line_no}: StringAppend({sym}) contient un placeholder non expansé | {body[:60]!r}"
                    )
    return errors


# Codes de contrôle dont l'argument a été remplacé par des octets bruts lors de l'import de la VF
# (ex. "{PLAY_BGM}íÀ" = 0x16F, qui ne vaut plus MUS_LEVEL_UP dans Modern Emerald).
BARE_SOUND_RE = re.compile(r'\{(PLAY_BGM|PLAY_SE|PLAY_FANFARE)\}')
BARE_COLOR_RE = re.compile(r'\{(COLOR|SHADOW|HIGHLIGHT|COLOR_HIGHLIGHT_SHADOW)\}(?!\{)')
# Occurrences déjà vérifiées : l'octet littéral correspond bien à l'argument d'origine.
BARE_COLOR_ALLOWED = {
    'src/strings.c:gText_Color161Shadow161',
    'src/strings.c:gText_ColorDynamic6WhiteDynamic5',
}
PKMN_GLYPH_RE = re.compile(r'\{PKMN\}')


def validate_control_codes_and_glyphs():
    """Erreurs : {PLAY_BGM}/{PLAY_SE}/{PLAY_FANFARE} sans argument, {COLOR}... suivis d'octets bruts,
    glyphe {PKMN} (ᴾᴷᴹᴺ) dans un texte visible."""
    errors = []
    for fpath in iter_target_files():
        rel = fpath.relative_to(REPO_ROOT).as_posix()
        if rel in IGNORED_ENGLISH_FILES:
            continue
        text = fpath.read_text(encoding="utf-8", errors="ignore")
        for line_no, line in enumerate(text.splitlines(), 1):
            code = line.split("//", 1)[0] if fpath.suffix in (".c", ".h") else line
            if '"' not in code:
                continue
            m = BARE_SOUND_RE.search(code)
            if m:
                errors.append(f"{rel}:{line_no}: {{{m.group(1)}}} sans argument (octets bruts ?) | {code.strip()[:80]!r}")
            if BARE_COLOR_RE.search(code):
                sym = re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*\[', code)
                key = f"{rel}:{sym.group(1) if sym else ''}"
                if key not in BARE_COLOR_ALLOWED:
                    errors.append(f"{rel}:{line_no}: code couleur suivi d'octets bruts | {code.strip()[:80]!r}")
            if PKMN_GLYPH_RE.search(code):
                errors.append(f"{rel}:{line_no}: glyphe {{PKMN}} : écrire « Pokémon » | {code.strip()[:80]!r}")
    return errors


# Fenêtre de description du Sac (item_menu.c, WIN_DESCRIPTION, texte à x=3) : le cadre du Sac
# recouvre la droite de la fenêtre, et le fond blanc s'arrête à x=105. Une ligne de plus de 103 px
# touche le cadre (vu en jeu : « Ingrédient Pokébloc. », 109 px, « +Atq. Spé., -Déf. Spé. », 108 px).
ITEM_DESC_MAX_PX = 103
ITEM_DESC_RE = re.compile(r'static const u8 (s\w+)\[\]\s*=\s*_\(((?:\s*"(?:[^"\\]|\\.)*")+)\s*\);')


def validate_item_description_widths(char_to_bytes, valid_macros, valid_escapes, font_widths):
    errors = []
    path = REPO_ROOT / "src/data/text/item_descriptions.h"
    if not path.exists() or not font_widths:
        return errors
    text = path.read_text(encoding="utf-8")
    for m in ITEM_DESC_RE.finditer(text):
        line_no = text.count("\n", 0, m.start()) + 1
        body = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(2)))
        for part in body.split("\\n"):
            _, px, _, _ = measure_gba_string(part, char_to_bytes, valid_macros, valid_escapes, font_widths)
            if px > ITEM_DESC_MAX_PX:
                errors.append(f"src/data/text/item_descriptions.h:{line_no}: description d'objet {m.group(1)} "
                              f"trop large ({px} px > {ITEM_DESC_MAX_PX}) | {part!r}")
    return errors


# Fenêtre de description du talent dans le Résumé (pokemon_summary_screen.c) : environ 146 px
# utiles en FONT_NORMAL ; au-delà, la fin du texte est coupée à l'écran (ex. Multi-Type).
ABILITY_DESC_MAX_PX = 146
ABILITY_DESC_RE = re.compile(r'static const u8 (s\w+Description)\[\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')


def validate_ability_description_widths(char_to_bytes, valid_macros, valid_escapes, font_widths):
    errors = []
    path = REPO_ROOT / "src/data/text/abilities.h"
    if not path.exists() or not font_widths:
        return errors
    for line_no, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        m = ABILITY_DESC_RE.search(line)
        if not m:
            continue
        _, px, _, _ = measure_gba_string(m.group(2), char_to_bytes, valid_macros, valid_escapes, font_widths)
        if px > ABILITY_DESC_MAX_PX:
            errors.append(f"src/data/text/abilities.h:{line_no}: description de talent {m.group(1)} "
                          f"trop large ({px} px > {ABILITY_DESC_MAX_PX}) | {m.group(2)!r}")
    return errors


# Liste Match Phone du PokéNav : la description (colonne de gauche) doit laisser la place au nom
# affiché à sa droite. « La Résistante » (73 px) tient ; « Ami des Pokémon » (82 px) débordait.
MATCH_CALL_DESC_MAX_PX = 74
MATCH_CALL_DESC_RE = re.compile(r'const u8 (gText_\w+MatchCallDesc)\[\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')


def validate_match_call_desc_widths(char_to_bytes, valid_macros, valid_escapes, font_widths):
    errors = []
    path = REPO_ROOT / "src/strings.c"
    if not font_widths:
        return errors
    for line_no, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        m = MATCH_CALL_DESC_RE.search(line)
        if not m:
            continue
        _, px, _, _ = measure_gba_string(m.group(2), char_to_bytes, valid_macros, valid_escapes, font_widths)
        if px > MATCH_CALL_DESC_MAX_PX:
            errors.append(f"src/strings.c:{line_no}: description Match Phone {m.group(1)} trop large "
                          f"({px} px > {MATCH_CALL_DESC_MAX_PX}) | {m.group(2)!r}")
    return errors


def iter_target_files(single_file=None):
    if single_file:
        yield REPO_ROOT / single_file
        return
    for root_dir in ("src", "data"):
        base = REPO_ROOT / root_dir
        for dirpath, _, filenames in os.walk(base):
            for fname in sorted(filenames):
                if fname.endswith((".c", ".h", ".inc", ".s")):
                    yield Path(dirpath) / fname


def main():
    parser = argparse.ArgumentParser(description="Validate and audit Modern Emerald FR translation.")
    parser.add_argument("--strict", action="store_true", help="Exit 1 if any charmap/macro/buffer error is found.")
    parser.add_argument("--file", type=str, help="Validate/audit a single file relative to repo root.")
    parser.add_argument("--max-px", type=int, default=0, help="Warn on lines wider than N pixels (e.g. 208).")
    parser.add_argument("--audit-en", action="store_true", help="Report remaining untranslated English strings per file.")
    parser.add_argument("--check-caps", action="store_true", help="Report lingering 3G ALL-CAPS terms.")
    parser.add_argument("--fail-on-en", action="store_true", help="Exit 1 if any untranslated English is detected (use with --audit-en).")
    parser.add_argument("--max-en", type=int, default=None, help="Exit 1 if more than N untranslated English strings remain (use with --audit-en). Lets CI block regressions while lots are in progress.")
    args = parser.parse_args()

    char_to_bytes, valid_macros, valid_escapes = load_charmap(REPO_ROOT / "charmap.txt")
    font_widths = load_font_widths(REPO_ROOT / "src/fonts.c")
    all_errors = []
    all_warnings = []
    en_by_file = Counter()
    en_samples = []
    caps_by_file = Counter()
    caps_samples = []

    for fpath in iter_target_files(args.file):
        errs, warns = validate_file(
            fpath, char_to_bytes, valid_macros, valid_escapes, font_widths if args.max_px else None, args.max_px or None
        )
        all_errors.extend(errs)
        all_warnings.extend(warns)

        rel = fpath.relative_to(REPO_ROOT).as_posix()
        if args.audit_en:
            en_f = audit_english_file(fpath)
            if en_f:
                en_by_file[rel] = len(en_f)
                for ln, reason, prev in en_f[:3]:
                    if len(en_samples) < 30:
                        en_samples.append(f"{rel}:{ln} [{reason}] {prev!r}")
        if args.check_caps:
            c_f = check_3g_caps_file(fpath)
            if c_f:
                caps_by_file[rel] = len(c_f)
                for ln, tok, prev in c_f[:2]:
                    if len(caps_samples) < 30:
                        caps_samples.append(f"{rel}:{ln} [{tok}] {prev!r}")

    if not args.file:
        all_errors.extend(validate_fixed_buffers(char_to_bytes, valid_macros, valid_escapes))
        all_errors.extend(validate_region_map_json(char_to_bytes, valid_macros, valid_escapes))
        all_errors.extend(validate_pokedex_widths(char_to_bytes, valid_macros, valid_escapes, font_widths))
        all_errors.extend(validate_string_append_placeholders())
        all_errors.extend(validate_control_codes_and_glyphs())
        all_errors.extend(validate_ability_description_widths(char_to_bytes, valid_macros, valid_escapes, font_widths))
        all_errors.extend(validate_item_description_widths(char_to_bytes, valid_macros, valid_escapes, font_widths))
        all_errors.extend(validate_match_call_desc_widths(char_to_bytes, valid_macros, valid_escapes, font_widths))

    if all_warnings:
        print(f"Found {len(all_warnings)} pixel-width warning(s) (> {args.max_px}px):")
        for w in all_warnings[:50]:
            print(f"  [WARN]  {w}")

    if args.audit_en:
        total_en = sum(en_by_file.values())
        src_en = sum(v for k, v in en_by_file.items() if k.startswith("src/"))
        data_en = sum(v for k, v in en_by_file.items() if k.startswith("data/"))
        print(f"English audit: {total_en} string(s) across {len(en_by_file)} file(s) (src/: {src_en}, data/: {data_en})")
        for rel, cnt in en_by_file.most_common(25):
            print(f"  {cnt:4d}  {rel}")
        if args.file and en_samples:
            print("Samples:")
            for s in en_samples:
                print(f"  [EN]    {s}")

    if args.check_caps:
        total_caps = sum(caps_by_file.values())
        print(f"3G ALL-CAPS audit: {total_caps} occurrence(s) across {len(caps_by_file)} file(s)")
        for rel, cnt in caps_by_file.most_common(15):
            print(f"  {cnt:4d}  {rel}")
        for s in caps_samples[:15]:
            print(f"  [CAPS]  {s}")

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

    if args.audit_en and args.fail_on_en and sum(en_by_file.values()) > 0:
        sys.exit(1)
    if args.audit_en and args.max_en is not None and sum(en_by_file.values()) > args.max_en:
        print(f"ERROR: {sum(en_by_file.values())} English string(s) > --max-en {args.max_en}")
        sys.exit(1)


if __name__ == "__main__":
    main()
