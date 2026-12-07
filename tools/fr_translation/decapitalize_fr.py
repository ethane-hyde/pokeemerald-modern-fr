#!/usr/bin/env python3
r"""
Normalize 3G Pokémon Émeraude FR ALL-CAPS terms inside dialogues and UI strings
into consistent modern mixed case (e.g. POKéMON -> Pokémon, BOURG-EN-VOL -> Bourg-en-Vol).

Preserves all pokeemerald macros ({PLAYER}, {RIVAL}, {PKMN}, {POKEBLOCK}, {COLOR ...}, etc.),
escape sequences (\n, \l, \p, $), and genuine acronyms (PC, PV, PP, CT, CS, K.O., TV, OK, ...).
"""

import json
import re
import unicodedata
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

# Acronyms and short tokens that MUST stay uppercase
KEEP_UPPER = {
    "PC", "PV", "PP", "CT", "CS", "KO", "K.O.", "TV", "OK", "ADN", "EV", "IV",
    "VS", "ID", "XP", "NO", "S.S.", "GBA", "AGB", "PNJ", "PKMN", "LV", "HP",
    "BP", "PCO", "LINK", "GTS", "EX", "A", "B", "L", "R", "SELECT", "START",
    "II", "III", "IV", "VI", "VII", "VIII", "IX", "X", "XI", "XII",
    "N", "S", "E", "O", "NO", "NE", "SO", "SE",
    "HM", "TM", "PS", "RN", "MT", "M.", "MME", "MLLE",
    # Expressive onomatopoeia / shouts
    "AH", "OH", "EH", "HE", "HA", "HI", "HO", "HU", "OUH", "AIE", "OUF",
    "BRR", "ZZZ", "BZZ", "BZZZ", "BOOM", "BOUM", "CRAC", "CLIC", "BIP",
    "DING", "DONG", "GLOUPS", "MIAM", "OUAIS", "YAY", "YES", "NON", "OUI",
    "STOP", "GO", "HEY", "HÉ", "WAOUH", "WHOA", "WOAH", "GRRR", "ROAR",
    "AAAH", "AAAAH", "AAAAAH", "OHHH", "AHHH", "EHHH", "HHHH", "MMMM",
    "HAHA", "HAHAHA", "HIHI", "HOHO", "MOUAHAHA", "BWAHAHA",
}

# Explicit high-priority multi-word and single-word replacements (exact case-sensitive)
EXACT_PHRASES = {
    # Core Pokémon terms
    "CENTRE POKéMON": "Centre Pokémon",
    "CENTRES POKéMON": "Centres Pokémon",
    "BOUTIQUE POKéMON": "Boutique Pokémon",
    "BOUTIQUES POKéMON": "Boutiques Pokémon",
    "LIGUE POKéMON": "Ligue Pokémon",
    "FAN CLUB POKéMON": "Fan Club Pokémon",
    "CONCOURS POKéMON": "Concours Pokémon",
    "PENSION POKéMON": "Pension Pokémon",
    "DRESSEUR POKéMON": "Dresseur Pokémon",
    "DRESSEURS POKéMON": "Dresseurs Pokémon",
    "MAITRE POKéMON": "Maître Pokémon",
    "MAÎTRE POKéMON": "Maître Pokémon",
    "PROF. POKéMON": "Prof. Pokémon",
    "POKéMON": "Pokémon",
    "POKéDEX": "Pokédex",
    "POKéNAV": "PokéNav",
    "POKéNAVS": "PokéNavs",
    "POKéFAN": "Pokéfan",
    "POKéMANIAC": "Pokémaniac",
    "POKéPOUPEE": "Poképoupée",
    "POKéACHAT": "PokéAchat",
    "POKé BALLS": "Poké Balls",
    "POKé BALL": "Poké Ball",
    "POKE BALLS": "Poké Balls",
    "POKE BALL": "Poké Ball",
    "POKéBLOCS": "Pokéblocs",
    "POKéBLOC": "Pokébloc",
    "POKéMATOS": "Pokématos",
    "POKéRUS": "Pokérus",
    "POKé": "Poké",
    # Factions, leagues & Battle Frontier
    "TEAM AQUA": "Team Aqua",
    "TEAM MAGMA": "Team Magma",
    "CONSEIL 4": "Conseil 4",
    "CONSEIL DES 4": "Conseil des 4",
    "ZONE DE COMBAT": "Zone de Combat",
    "TOUR DE COMBAT": "Tour de Combat",
    "DOME DE COMBAT": "Dôme de Combat",
    "DÔME DE COMBAT": "Dôme de Combat",
    "PALACE DE COMBAT": "Palace de Combat",
    "DOJO DE COMBAT": "Dojo de Combat",
    "USINE DE COMBAT": "Usine de Combat",
    "REPTILE DE COMBAT": "Reptile de Combat",
    "PYRAMIDE DE COMBAT": "Pyramide de Combat",
    "TENTE DE COMBAT": "Tente de Combat",
    "MENEURS DE ZONE": "Meneurs de Zone",
    "MENEUR DE ZONE": "Meneur de Zone",
    "AS DU SALON": "As du Salon",
    "STAR DU DOME": "Star du Dôme",
    "STAR DU DÔME": "Star du Dôme",
    "CAPT. PALACE": "Capt. Palace",
    "PRO DU DOJO": "Pro du Dojo",
    "CHEF D'USINE": "Chef d'Usine",
    "REINE VENIN": "Reine Venin",
    "ROI PYRAMIDE": "Roi Pyramide",
    "POINTS DE COMBAT": "Points de Combat",
    "PASS ZONE": "Pass Zone",
    "SALLE DES DRESSEURS": "Salle des Dresseurs",
    "COLLINE DRESSEURS": "Colline Dresseurs",
    # Hoenn locations (including unaccented 3G spellings)
    "BOURG-EN-VOL": "Bourg-en-Vol",
    "ROSYERES": "Rosyères",
    "VILLAGE MYOKARA": "Village Myokara",
    "MYOKARA": "Myokara",
    "VERMILAVA": "Vermilava",
    "AUTEQUIA": "Autéquia",
    "VERGAZON": "Vergazon",
    "PACIFIVILLE": "Pacifiville",
    "CLEMENTI-VILLE": "Clémenti-Ville",
    "BOIS CLEMENTI": "Bois Clémenti",
    "POIVRESSEL": "Poivressel",
    "LAVANDIA": "Lavandia",
    "NEW LAVANDIA": "New Lavandia",
    "MEROUVILLE": "Mérouville",
    "CIMETRONELLE": "Cimetronelle",
    "NENUCRIQUE": "Nénucrique",
    "ALGATIA": "Algatia",
    "ATALANOPOLIS": "Atalanopolis",
    "ETERNARA": "Éternara",
    "TUNNEL MERAZON": "Tunnel Mérazon",
    "GROTTE GRANITE": "Grotte Granite",
    "CHEMIN ARDENT": "Chemin Ardent",
    "SITE METEORE": "Site Météore",
    "SENTIER SINUROC": "Sentier Sinuroc",
    "MONT CHIMNEE": "Mont Chimnée",
    "MT CHIMNEE": "Mont Chimnée",
    "MONT MEMORIA": "Mont Mémoria",
    "MT MEMORIA": "Mont Mémoria",
    "GROTTE TREFONDS": "Grotte Tréfonds",
    "CAVERNE FONDMER": "Caverne Fondmer",
    "GROTTE ORIGINE": "Grotte Origine",
    "ROUTE VICTOIRE": "Route Victoire",
    "PILIER CELESTE": "Pilier Céleste",
    "PARC SAFARI": "Parc Safari",
    "BASE SECRETE": "Base Secrète",
    "BASES SECRETES": "Bases Secrètes",
    "VOIE DU DESERT": "Voie du Désert",
    "GROTTE ATELIER": "Grotte Atelier",
    "GROTTE METAMO": "Grotte Métamo",
    "GROTTE ZENITH": "Grotte Zénith",
    "GROTTE MARINE": "Grotte Marine",
    "GROTTE TERRESTRE": "Grotte Terrestre",
    "PLANQUE AQUA": "Planque Aqua",
    "PLANQUE MAGMA": "Planque Magma",
    "TOUR MIRAGE": "Tour Mirage",
    "ILE DU SUD": "Île du Sud",
    "ILE AURORE": "Île Aurore",
    "ILE LOINTAINE": "Île Lointaine",
    "ROC NOMBRI": "Roc Nombri",
    "CENTRE SPATIAL": "Centre Spatial",
    "INSTITUT METEO": "Institut Météo",
    "CHANTIER NAVAL": "Chantier Naval",
    "MUSEE OCEAN.": "Musée Océan.",
    "MUSEE OCEANOGRAPHIQUE": "Musée Océanographique",
    "MUSEE DE NENUCRIQUE": "Musée de Nénucrique",
    "CENTRE COMMERCIAL": "Centre Commercial",
    "MAISON DES PIEGES": "Maison des Pièges",
    "MAITRE DES PIEGES": "Maître des Pièges",
    "MAISON DES BAIES": "Maison des Baies",
    "MAITRE DES BAIES": "Maître des Baies",
    "FLEURISTE": "Fleuriste",
    "LE CACTUS": "Le Cactus",
    "MARINA": "Marina",
    "HOENN": "Hoenn",
    "KANTO": "Kanto",
    "JOHTO": "Johto",
    # Characters & titles
    "PROF. SEKO": "Prof. Seko",
    "SEKO": "Seko",
    "MAMAN": "Maman",
    "PAPA": "Papa",
    "FLORA": "Flora",
    "BRICE": "Brice",
    "TIMMY": "Timmy",
    "NORMAN": "Norman",
    "ROXANNE": "Roxanne",
    "BASTIEN": "Bastien",
    "VOLTERE": "Voltère",
    "ADRIANE": "Adriane",
    "ALIZEE": "Alizée",
    "LEVY": "Lévy",
    "TATIA": "Tatia",
    "JUAN": "Juan",
    "DAMIEN": "Damien",
    "SPECTRA": "Spectra",
    "GLACIA": "Glacia",
    "ARAGON": "Aragon",
    "MARC": "Marc",
    "PIERRE ROCHARD": "Pierre Rochard",
    "PIERRE": "Pierre",
    "M. ROCHARD": "M. Rochard",
    "ROCHARD": "Rochard",
    "ARTHUR": "Arthur",
    "MAX": "Max",
    "SCOTT": "Scott",
    "ANNETTE": "Annette",
    "M. MARCO": "M. Marco",
    "MARCO": "Marco",
    "CAPT. POUPE": "Capt. Poupe",
    "POUPE": "Poupe",
    "INES": "Inès",
    "GUY": "Guy",
    "CATHY": "Cathy",
    "TAKIM": "Takim",
    "ESTEBAN": "Esteban",
    "CAROLE": "Carole",
    "SAM": "Sam",
    "CHARLINE": "Charline",
    "BAYAR": "Bayar",
    "M. DEVON": "M. Devon",
    "DEVON": "Devon",
    "SARL DEVON": "Devon SARL",
    "COQUELICOT": "Coquelicot",
    "RODOLPHE": "Rodolphe",
    "M. GIDEON": "M. Gidéon",
    "SCOTCH": "Scotch",
    "MATTHIEU": "Matthieu",
    "SARAH": "Sarah",
    "KELVIN": "Kelvin",
    "COURTNEY": "Courtney",
    "TABITHA": "Tabitha",
    # Common 3G ALL-CAPS nouns / items / UI terms in dialogues
    "CHAUSSURES DE SPORT": "Chaussures de Sport",
    "VELO COURSE": "Vélo Course",
    "VELO CROSS": "Vélo Cross",
    "SUPER CANNE": "Super Canne",
    "MEGA CANNE": "Méga Canne",
    "MULTI EXP": "Multi Exp",
    "CARTE DRESSEUR": "Carte Dresseur",
    "CABLE LINK": "Câble Link",
    "SALLE UNION": "Salle Union",
    "BOITE POKéBLOCS": "Boîte Pokéblocs",
    "ORBE ROUGE": "Orbe Rouge",
    "ORBE BLEU": "Orbe Bleu",
    "METEORITE": "Météorite",
    "DEVON SCOPE": "Devon Scope",
    "LUNET. SABLE": "Lunet. Sable",
    "PACK DEVON": "Pack Devon",
    "LETTRE": "Lettre",
    "SCANNER": "Scanner",
    "PASSE BATEAU": "Passe Bateau",
    "TICKET EON": "Ticket Éon",
    "TICKET MYST.": "Ticket Myst.",
    "TICKET AURORA": "Ticket Aurora",
    "VIEILLE CARTE": "Vieille Carte",
    "DRESSEURS": "Dresseurs",
    "DRESSEUR": "Dresseur",
    "CHAMPIONS": "Champions",
    "CHAMPIONNE": "Championne",
    "CHAMPION": "Champion",
    "ARENES": "Arènes",
    "ARENE": "Arène",
    "BADGES": "Badges",
    "BADGE": "Badge",
    "BAIES": "Baies",
    "BAIE": "Baie",
    "OEUFS": "Œufs",
    "OEUF": "Œuf",
    "ŒUFS": "Œufs",
    "ŒUF": "Œuf",
    "RUBANS": "Rubans",
    "RUBAN": "Ruban",
    "CONCOURS": "Concours",
    "PENSION": "Pension",
    "CASINO": "Casino",
    "JETONS": "Jetons",
    "JETON": "Jeton",
    "SAC": "Sac",
    "BOITE": "Boîte",
    "BOITES": "Boîtes",
    "SAUVEGARDER": "Sauvegarder",
    "OPTIONS": "Options",
    "MENU": "Menu",
    "ROUTE": "Route",
    "CHENAL": "Chenal",
    "TYPE": "type",
    "NORMAL": "Normal",
    "COMBAT": "Combat",
    "VOL": "Vol",
    "POISON": "Poison",
    "SOL": "Sol",
    "ROCHE": "Roche",
    "INSECTE": "Insecte",
    "SPECTRE": "Spectre",
    "ACIER": "Acier",
    "FEU": "Feu",
    "EAU": "Eau",
    "PLANTE": "Plante",
    "ELECTRIK": "Électrik",
    "PSY": "Psy",
    "GLACE": "Glace",
    "DRAGON": "Dragon",
    "TENEBRES": "Ténèbres",
    "FEE": "Fée",
    "SANG-FROID": "Sang-Froid",
    "BEAUTE": "Beauté",
    "GRACE": "Grâce",
    "INTELLIGENCE": "Intelligence",
    "ROBUSTESSE": "Robustesse",
    "HYPER": "Hyper",
    "SUPER": "Super",
    "MASTER": "Master",
    "NIVEAU": "Niveau",
    "NIVEAUX": "Niveaux",
    "ATTAQUE": "Attaque",
    "DEFENSE": "Défense",
    "VITESSE": "Vitesse",
    "PRECISION": "Précision",
    "ESQUIVE": "Esquive",
    "CAPACITE": "capacité",
    "CAPACITES": "capacités",
    "TALENT": "talent",
    "TALENTS": "talents",
    "OBJET": "objet",
    "OBJETS": "objets",
    "EQUIPE": "équipe",
    "ANIMATRICE": "Animatrice",
    "ANIMATEUR": "Animateur",
    "JOURNALISTE": "Journaliste",
    "ARBITRE": "Arbitre",
    "GUIDE": "Guide",
    "RECEPTION": "Réception",
    "INFIRMIERE": "Infirmière",
    "VENDEUR": "Vendeur",
    "VENDEUSE": "Vendeuse",
    "GARDE": "Garde",
    "SBIRE": "Sbire",
    "SBIRES": "Sbires",
    "ADMIN": "Admin",
    "LEADER": "Leader",
    "SAUVAGE": "sauvage",
    "SAUVAGES": "sauvages",
    "CHROME": "Chromé",
    "FOSSILE": "Fossile",
    "FOSSILES": "Fossiles",
    "FOSSILE GRIFFE": "Fossile Griffe",
    "FOSSILE RACINE": "Fossile Racine",
    "PIERRE FEU": "Pierre Feu",
    "PIERRE EAU": "Pierre Eau",
    "PIERRE FOUDRE": "Pierre Foudre",
    "PIERRE PLANTE": "Pierre Plante",
    "PIERRE LUNE": "Pierre Lune",
    "PIERRE SOLEIL": "Pierre Soleil",
    "SUPER BONBON": "Super Bonbon",
    "SUPER BONBONS": "Super Bonbons",
    "POTION": "Potion",
    "SUPER POTION": "Super Potion",
    "HYPER POTION": "Hyper Potion",
    "POTION MAX": "Potion Max",
    "GUERISON": "Guérison",
    "RAPPEL": "Rappel",
    "ANTIDOTE": "Antidote",
    "ANTI-PARA": "Anti-Para",
    "ANTI-BRULE": "Anti-Brûle",
    "ANTIGEL": "Antigel",
    "REVEIL": "Réveil",
    "TOTAL SOIN": "Total Soin",
    "CORDE SORTIE": "Corde Sortie",
    "REPOUSSE": "Repousse",
    "SUPEREPOUSSE": "Superepousse",
    "MAX REPOUSSE": "Max Repousse",
    "POUPEE POKé": "Poupée Poké",
    "PEPITE": "Pépite",
    "PERLE": "Perle",
    "GRANDE PERLE": "Grande Perle",
    "POUSS.ETOILE": "Pouss.Étoile",
    "MORC. ETOILE": "Morc. Étoile",
    "ECAILLECOEUR": "Écaille Cœur",
    "TESSON ROUGE": "Tesson Rouge",
    "TESSON BLEU": "Tesson Bleu",
    "TESSON JAUNE": "Tesson Jaune",
    "TESSON VERT": "Tesson Vert",
    "EAU FRAICHE": "Eau Fraîche",
    "SODA COOL": "Soda Cool",
    "LIMONADE": "Limonade",
    "LAIT MEUMEU": "Lait Meumeu",
    "LAVA COOKIE": "Lava Cookie",
    "POUDRENERGIE": "Poudrénergie",
    "RACINERGIE": "Racinénergie",
    "POUDRE SOIN": "Poudre Soin",
    "HERBE RAPPEL": "Herbe Rappel",
    "SEL TREFONDS": "Sel Tréfonds",
    "CO. TREFONDS": "Co. Tréfonds",
    "FLUTE BLEUE": "Flûte Bleue",
    "FLUTE JAUNE": "Flûte Jaune",
    "FLUTE ROUGE": "Flûte Rouge",
    "FLUTE NOIRE": "Flûte Noire",
    "FLUTE BLANCHE": "Flûte Blanche",
    "SAC A SUIE": "Sac à Suie",
    "WAILMERSEAU": "Wailmerseau",
    "BOITE JETONS": "Boîte Jetons",
    "CHERCH'OBJET": "Cherch'Objet",
    "CANNE": "Canne",
    "GIGA BALL": "Giga Ball",
    "HYPER BALL": "Hyper Ball",
    "SUPER BALL": "Super Ball",
    "MASTER BALL": "Master Ball",
    "SAFARI BALL": "Safari Ball",
    "FILET BALL": "Filet Ball",
    "SCUBA BALL": "Scuba Ball",
    "FAIBLO BALL": "Faiblo Ball",
    "BIS BALL": "Bis Ball",
    "CHRONO BALL": "Chrono Ball",
    "LUXE BALL": "Luxe Ball",
    "HONOR BALL": "Honor Ball",
}


def strip_accents(s: str) -> str:
    return "".join(
        c for c in unicodedata.normalize("NFD", s)
        if unicodedata.category(c) != "Mn"
    )


def build_phrase_dict(repo_root: Path = REPO_ROOT) -> dict:
    """Combine EXACT_PHRASES with species, moves, abilities, items, natures, and map names from the repo."""
    phrases = dict(EXACT_PHRASES)

    def add_from_mixed(mixed: str):
        if not mixed or len(mixed) < 3 or "{" in mixed or "?" in mixed or mixed.endswith("."):
            return
        up_acc = mixed.upper()
        up_plain = strip_accents(up_acc)
        for key in (up_acc, up_plain):
            if key not in phrases and key not in KEEP_UPPER:
                phrases[key] = mixed

    # 1. Species names
    sp_file = repo_root / "src/data/text/species_names.h"
    if sp_file.exists():
        for m in re.finditer(r'_\("([^"]+)"\)', sp_file.read_text(encoding="utf-8")):
            add_from_mixed(m.group(1))

    # 2. Move names
    mv_file = repo_root / "src/data/text/move_names.h"
    if mv_file.exists():
        for m in re.finditer(r'_\("([^"]+)"\)', mv_file.read_text(encoding="utf-8")):
            add_from_mixed(m.group(1))

    # 3. Abilities
    ab_file = repo_root / "src/data/text/abilities.h"
    if ab_file.exists():
        txt = ab_file.read_text(encoding="utf-8")
        idx = txt.find("gAbilityNames")
        if idx != -1:
            for m in re.finditer(r'_\("([^"]+)"\)', txt[idx:]):
                add_from_mixed(m.group(1))

    # 4. Natures
    nat_file = repo_root / "src/data/text/nature_names.h"
    if nat_file.exists():
        for m in re.finditer(r'_\("([^"]+)"\)', nat_file.read_text(encoding="utf-8")):
            add_from_mixed(m.group(1))

    # 5. Items
    it_file = repo_root / "src/data/items.h"
    if it_file.exists():
        for m in re.finditer(r'\.name\s*=\s*_\("([^"]+)"\)', it_file.read_text(encoding="utf-8")):
            val = m.group(1)
            if not re.match(r'^(CT|CS)\d+$', val):
                add_from_mixed(val)

    # 6. Region map locations
    rm_file = repo_root / "src/data/region_map/region_map_sections.json"
    if rm_file.exists():
        data = json.loads(rm_file.read_text(encoding="utf-8"))
        for e in data.get("map_sections", []):
            add_from_mixed(e.get("name", ""))

    # 7. Trainer classes
    tc_file = repo_root / "src/data/text/trainer_class_names.h"
    if tc_file.exists():
        for m in re.finditer(r'_\("([^"]+)"\)', tc_file.read_text(encoding="utf-8")):
            add_from_mixed(m.group(1))

    # Re-apply explicit overrides so curated entries always win
    phrases.update(EXACT_PHRASES)
    return phrases


class FrenchDecapitalizer:
    def __init__(self, repo_root: Path = REPO_ROOT):
        self.phrases = build_phrase_dict(repo_root)
        # Sort longest first so multi-word phrases match before single words
        sorted_keys = sorted(self.phrases.keys(), key=len, reverse=True)
        # Match whole words / phrases (careful with accents & apostrophes)
        pattern = "|".join(re.escape(k) for k in sorted_keys)
        self.phrase_re = re.compile(rf'(?<![A-Za-zÀ-ÖØ-öø-ÿ])({pattern})(?![A-Za-zÀ-ÖØ-öø-ÿ])')
        # Protect macros {...} and escape sequences \n \l \p \xNN
        self.token_re = re.compile(r'(\{[^{}]*\}|\\x[0-9A-Fa-f]{2}|\\[nlp"\\$])')
        # Catch remaining 3G ALL-CAPS words (>= 4 letters, e.g. POKéMON items/classes not in dict)
        self.rem_caps_re = re.compile(r'(?<![A-Za-zÀ-ÖØ-öø-ÿ])([A-ZÀ-ÖØ-Þ]{4,})(?![A-Za-zÀ-ÖØ-öø-ÿ])')

    def _replace_segment(self, seg: str, is_dialogue: bool = True) -> str:
        # Normalize typographic apostrophe to straight ASCII apostrophe (both are 0xB4)
        seg = seg.replace("’", "'").replace("‘", "'")
        # 1. Exact phrase/dictionary pass
        seg = self.phrase_re.sub(lambda m: self.phrases[m.group(1)], seg)
        # 2. Catch any remaining 3G ALL-CAPS words >= 4 letters (except acronyms & shouting)
        if is_dialogue:
            def fix_rem(m):
                w = m.group(1)
                if w in KEEP_UPPER:
                    return w
                # Keep expressive repeated-letter shouts (e.g., AAAAAH, OHHH, WOOOW, ZZZZ)
                if re.search(r'(.)\1\1', w):
                    return w
                # Keep CT01/CS01 style
                if re.match(r'^(CT|CS)\d+', w):
                    return w
                return w[0] + w[1:].lower()
            seg = self.rem_caps_re.sub(fix_rem, seg)
        return seg

    def normalize(self, text: str, is_dialogue: bool = True) -> str:
        parts = self.token_re.split(text)
        out = []
        for idx, part in enumerate(parts):
            if idx % 2 == 1:
                # Macro or escape sequence: keep untouched!
                out.append(part)
            else:
                out.append(self._replace_segment(part, is_dialogue=is_dialogue))
        return "".join(out)


if __name__ == "__main__":
    dec = FrenchDecapitalizer()
    tests = [
        "MAMAN: {PLAYER}, on est là, chouchou!\\pVoilà, c'est BOURG-EN-VOL.\\p",
        "Bienvenue dans le monde des POKéMON! Je m'appelle PROF. SEKO.",
        "J’examine ce bateau pour le CAPT. POUPE.\\pIl m’a demandé un SCANNER.",
        "Voici la PRO DU DOJO CAROLE et le CHEF D'USINE SAM au PC! PV: 100, CT05!",
        "BWAHAHA! AAAAAH! ARCKO utilise ECO-SPHERE dans la ZONE DE COMBAT!",
    ]
    for t in tests:
        print("IN :", t)
        print("OUT:", dec.normalize(t))
        print()
