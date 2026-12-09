#!/usr/bin/env python3
"""
Scènes de régression visuelle mGBA pour valider les PR #12 (Lots A-E) et PR #13 (Graphismes UI & Polices).

Usage:
    python3 outils/regression_fr.py <scene> [base]   # ex: t06_pokenav_full base_post
    python3 outils/regression_fr.py all              # lance les 12 scènes + 4 planches contact
    python3 outils/regression_fr.py list             # liste les scènes disponibles
"""
import os
import re
import sys, os
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *  # noqa: F401,F403

W = WORK  # captures ; les savestates sont dans ETATS (voir emu.py)
SC = {}
GROUPS = {
    'planche_ui': ['t01_naming_screen', 't03_summary_and_bag_sort', 't08_slot_machine'],
    'planche_pokenav': ['t06_pokenav_full'],
    'planche_pokebloc': ['t21_pokeblock_use_graph'],
    'planche_combat': ['t02_battle_status_and_moveinfo', 't20_battle_status_icons', 't09_tm_shop_and_ability_multitype', 't12_contest_turn'],
    'planche_sac_pc': ['t13_bag_tm_pocket', 't14_pc_menu'],
    'planche_gfx_lot5': ['t15_pokenav_match_phone', 't16_frontier_pass', 't17_dome_tree', 't18_sliding_puzzle', 't19_contest_badges'],
    'planche_relecture': ['t22_bag_descriptions', 't23_move_info_battle', 't24_summary_moves_and_abilities',
                          't25_hard_mode_items_battle', 't26_pokedex_deoxys_and_stats', 't27_dialogues',
                          't28_nurse_trainer_class'],
    'planche_pokedex_overworld': [
        't04_pokeblock_case_and_berry_pick',
        't05_pokedex_gen89_and_hgss',
        't07_frontier_pass_and_lounge',
        't10_followers_conditional',
        't11_oldale_and_dialogues_p2',
    ],
}


def scene(default_base='base_post'):
    def deco(fn):
        SC[fn.__name__] = (fn, default_base)
        return fn
    return deco


def load_base(base):
    e = Emu()
    e.load_state(f'{ETATS}/{base}.st')
    fast_text(e)
    return e


START_ITEMS = ['POKEDEX', 'POKEMON', 'SAC', 'POKENAV', 'JOUEUR', 'SAUVER', 'OPTIONS', 'QUITTER']


def start_menu(e, item, after=45):
    """Ouvre une entrée du menu START. Le curseur du menu est mémorisé en EWRAM
    (sStartMenuCursorPos) : on le remet à l'entrée voulue au lieu de compter des DOWN."""
    e.c.memory.u8[sym('sStartMenuCursorPos')] = START_ITEMS.index(item)
    e.press('START', after=25)
    e.press('A', after=after)


def back_to_field(e, max_presses=25):
    """Appuie sur B jusqu'au retour en jeu libre (menus fermés, fondus terminés)."""
    over = sym('CB2_Overworld') & ~1
    lock = sym('sLockFieldControls')
    for _ in range(max_presses):
        if (e.r32(sym('gMain') + 4) & ~1) == over and e.r8(lock) == 0:
            e.run(20)
            return
        e.press('B', after=20)
    raise RuntimeError('retour en jeu libre impossible')


def _local_syms(name):
    import subprocess
    out = subprocess.run(['arm-none-eabi-nm', ELF], capture_output=True, text=True).stdout
    return {int(l.split()[0], 16) & ~1 for l in out.splitlines() if l.split()[-1:] == [name]}


def wait_action_menu(e, max_frames=1800):
    """Attend le menu « Que doit faire … ? » du joueur (HandleInputChooseAction), en passant les messages."""
    targets = _local_syms('HandleInputChooseAction')
    funcs = sym('gBattlerControllerFuncs')
    for i in range(max_frames // 20):
        if (e.r32(funcs) & ~1) in targets:
            e.run(30)
            return
        e.run(10)
        if i % 6 == 5:
            e.press('B', hold=2, after=8)  # fait défiler les messages sans rien choisir
    raise RuntimeError("menu d'action du combat jamais atteint")


def snap(e, outdir, name, shots):
    os.makedirs(outdir, exist_ok=True)
    p = f'{outdir}/{name}.png'
    e.shot(p, scale=2)
    shots.append(p)
    return p


# ---------------------------------------------------------------------------
# A. Saisie, Menus & Graphismes UI
# ---------------------------------------------------------------------------

@scene('base_post')
def t01_naming_screen(e, outdir):
    """P0-1: clavier Naming Screen aligné sur grille 3+4+1 (a..z, A..Z, - et ')."""
    shots = []
    goto_npc(e, 'SlateportCity_NameRatersHouse_EventScript_NameRater', side='S')
    e.press('A', after=30)
    mash(e, 10, outdir, 'nr_intro', repeat_stop=2)
    e.press('A', after=40)  # Oui (évaluer)
    mash(e, 6, outdir, 'nr_pick', repeat_stop=2)
    e.press('A', after=60)  # 1er Pokémon
    e.press('A', after=40)  # Oui (renommer)
    e.run(60)
    # Page MAJUSCULES : saisir A, puis D (3 droite), puis passer en minuscules et symboles
    snap(e, outdir, '01_upper_grid', shots)
    e.press('A', after=15)  # A
    e.press('RIGHT', times=3, after=10)
    e.press('A', after=15)  # D
    e.press('SELECT', after=25)  # page minuscules
    snap(e, outdir, '02_lower_grid', shots)
    e.press('A', after=15)
    e.press('SELECT', after=25)  # page symboles
    snap(e, outdir, '03_symbols_grid', shots)
    return shots


@scene('base_post')
def t03_summary_and_bag_sort(e, outdir):
    """P1-1, P1-3, P2-1, P2-2, PR #13: Résumé (PV/ATQ..VIT, N.) + Sac (tri Type, BoîtePokébloc, Multi Exp)."""
    shots = []
    e.cmds(
        Cmd()
        .item('ITEM_POKEBLOCK_CASE', 1)
        .item('ITEM_EXP_SHARE', 1)
        .item('ITEM_SHOAL_SHELL', 1)
        .item('ITEM_X_DEFEND', 1),
        wait=30,
    )
    # 1) Résumé Pokémon (Start -> Équipe -> 1er mon -> Résumé)
    start_menu(e, 'POKEMON')
    e.press('A', after=20)
    e.press('A', after=45)  # Infos Pokémon
    snap(e, outdir, '01_summary_info', shots)
    e.press('RIGHT', after=30)  # Aptitudes Pokémon (PV/ATQ/DÉF/AtS/DéS/VIT)
    snap(e, outdir, '02_summary_skills', shots)
    e.press('RIGHT', after=30)  # Capacités Comb.
    snap(e, outdir, '03_summary_moves', shots)
    back_to_field(e)

    # 2) Sac -> menu de tri (Type) + poche Objets Rares (BoîtePokébloc, Multi Exp)
    start_menu(e, 'SAC')
    snap(e, outdir, '04_bag_items', shots)
    e.press('START', after=25)  # Menu de tri (Nom / Type / Valeur / Quantité)
    snap(e, outdir, '05_bag_sort', shots)
    e.press('B', after=20)
    e.press('LEFT', after=25)  # Poche Objets Rares
    snap(e, outdir, '06_bag_key_items', shots)
    return shots


@scene('base_mc')
def t06_pokenav_full(e, outdir):
    """PR #13 Lot 4 + CB8/CB11: parcours complet du PokéNav (23 planches).

    base_mc débloque MATCH PHONE ; le ruban Effort du Pokémon de tête (FLAG_SYS_RIBBON_GET)
    débloque RUBANS. Sans eux, le menu n'a que 3 entrées et la scène éteint le PokéNav."""
    shots = []
    e.cmds(Cmd().call('GiveLeadMonEffortRibbon'), wait=30)

    def open_nav(entry):
        """Rouvre le PokéNav (curseur sur CARTE HOENN) et entre dans la rubrique n° entry.
        back_to_field ferme tout le PokéNav : chaque rubrique repart donc du terrain."""
        start_menu(e, 'POKENAV', after=60)
        for _ in range(entry):
            e.press('DOWN', after=15)

    open_nav(0)
    snap(e, outdir, '01_main_menu', shots)

    # 1) Carte Hoenn (globale + zoom)
    e.press('A', after=150)
    snap(e, outdir, '02_hoenn_map_full', shots)
    e.press('A', after=90)
    snap(e, outdir, '03_hoenn_map_zoom', shots)
    back_to_field(e)

    # 2) Condition -> Équipe & Recherche (Sang-Froid..Robustesse)
    open_nav(1)
    e.press('A', after=45)
    snap(e, outdir, '04_condition_menu', shots)
    e.press('A', after=150)  # Équipe + bouton RETOUR
    snap(e, outdir, '05_condition_party', shots)
    back_to_field(e)
    open_nav(1)
    e.press('A', after=45)
    e.press('DOWN', after=15)
    e.press('A', after=45)  # Recherche
    snap(e, outdir, '06_condition_search', shots)
    back_to_field(e)

    # 3) Match Phone
    open_nav(2)
    e.press('A', after=150)
    snap(e, outdir, '07_match_call', shots)
    back_to_field(e)

    # 4) Rubans
    open_nav(3)
    e.press('A', after=150)
    snap(e, outdir, '08_ribbons', shots)
    back_to_field(e)
    return shots


@scene('base_post')
def t08_slot_machine(e, outdir):
    """PR #13 Lot 3: Casino de Lavandia (CRÉDIT, GAINS, INFO., FIN, RETOUR)."""
    shots = []
    e.cmds(Cmd().item('ITEM_COIN_CASE', 1).warp('MAP_MAUVILLE_CITY_GAME_CORNER', -1, 5, 6), wait=120)
    e.press('LEFT', hold=2, after=10)
    e.press('A', after=30)
    mash(e, 5, outdir, 'slot_open', repeat_stop=2)
    e.run(45)
    snap(e, outdir, '01_slot_main', shots)
    e.press('SELECT', after=35)
    snap(e, outdir, '02_slot_info', shots)
    return shots


# ---------------------------------------------------------------------------
# B. Combat, Statuts & Mécaniques Modern Emerald
# ---------------------------------------------------------------------------

@scene('base_story')
def t02_battle_status_and_moveinfo(e, outdir):
    """CA1, CA2, R3, P1-3, PR #13: pastille SOM en combat, fenêtre d'infos (START), N., stat +2."""
    shots = []
    setmove(e, 0, 0, 'MOVE_SWORDS_DANCE')
    setmove(e, 0, 1, 'MOVE_SCREECH')
    # Sommeil (3 tours) sur le 1er Pokémon : la healthbox affiche la pastille SOM dès l'entrée en combat
    # (écrire gBattleMons pendant le combat ne redessine pas la pastille).
    e.w32(sym('gPlayerParty') + 0x50, 0x03)
    e.cmds(Cmd().warp('MAP_ROUTE101', -1, 10, 12), wait=100)
    # Combat sauvage forcé (setwildbattle + dowildbattle), comme outils/wild.py
    sp = C('SPECIES_ZIGZAGOON')
    ramscript(e, bytes([0xb6, sp & 0xff, sp >> 8, 5, 0, 0, 0xb7, 0x02]))
    wait_action_menu(e)
    bm = sym('gBattleMons')
    snap(e, outdir, '01_battle_status_som', shots)
    e.w32(bm + 0x4C, 0)     # réveil pour pouvoir attaquer
    e.press('A', after=25)  # Menu Attaque
    e.press('START', after=25)  # Fenêtre d'infos de la capacité (battle_controller_player.c)
    snap(e, outdir, '02_battle_move_info', shots)
    e.press('B', after=15)
    e.press('A', after=15)
    mash(e, 6, outdir, '03_stat_sharply', repeat_stop=2, cheat=False)
    return shots


@scene('base_post')
def t09_tm_shop_and_ability_multitype(e, outdir):
    """P1-1: achat CT (« CT38, Déflagration? » avec FLAG_FINITE_TMS) + talent Multi-Type d'Arceus."""
    shots = []
    party = sym('gPlayerParty')
    for k in range(100):  # vide la 6e place (Laggron) : Arceus n'ira pas au PC
        e.c.memory.u8[party + 5 * 100 + k] = 0
    e.c.memory.u8[sym('gPlayerPartyCount')] = 5
    e.cmds(Cmd().mon('SPECIES_ARCEUS', 50).flag('FLAG_FINITE_TMS')
           .warp('MAP_LILYCOVE_CITY_DEPARTMENT_STORE_4F', -1, 5, 5), wait=120)
    # Résumé d'Arceus (6e Pokémon : HAUT depuis le 1er -> Sortir -> 6e)
    start_menu(e, 'POKEMON', after=80)
    e.press('UP', times=2, after=25)
    e.press('A', after=20)
    e.press('A', after=40)
    e.press('RIGHT', after=30)
    snap(e, outdir, '01_arceus_multitype', shots)
    back_to_field(e)
    # Parler à la vendeuse de CT
    goto_npc(e, 'LilycoveCity_DepartmentStore_4F_EventScript_ClerkLeft', side='S')
    e.press('A', after=60)
    e.run(90)               # « En quoi puis-je vous aider? » + menu Acheter/Vendre
    e.press('A', after=150)  # Acheter, puis fondu vers la liste
    snap(e, outdir, '02_tm_shop_list', shots)
    e.press('A', after=90)   # le 1er A tombe encore dans le fondu
    for name in ('03_tm_shop_prompt', '04_tm_shop_confirm', '05_tm_shop_merci'):
        e.press('A', after=90)  # CT38 -> quantité -> Oui
        snap(e, outdir, name, shots)
    return shots


@scene('base_post')
def t12_contest_turn(e, outdir):
    """PR #13 Lot 3 + CB1: Concours jusqu'au bandeau TOUR SUIV. + La démo de {STR_VAR_1}."""
    shots = []
    e.cmds(Cmd().item('ITEM_CONTEST_PASS').warp('MAP_LILYCOVE_CITY_CONTEST_LOBBY', -1, 14, 4), wait=150)
    e.press('UP', hold=2, after=10)
    e.cmds(Cmd().script('LilycoveCity_ContestLobby_EventScript_ContestReceptionist'), wait=10)
    shots.extend(mash(e, 35, outdir, 'contest', interval=30, repeat_stop=4))
    # Scène du Concours (badges de catégorie, CHARME/BLOC., APPLAUDIMÈTRE) puis résultats.
    # A choisit la première capacité à chaque tour.
    stage = mash(e, 600, outdir, 'stage', interval=40, repeat_stop=0)
    # Toutes les captures restent dans le dossier ; la planche n'en garde qu'une sur 12.
    shots.extend(stage[::12])
    return shots



@scene('base_post')
def t18_sliding_puzzle(e, outdir):
    """Puzzle coulissant (Roc Nombril) : barres d'aide en FONT_SMALL dans 240 px.
    « Dépl. Échanger Tourner Quitter » est mesurée à 228 px en police normale par le validateur."""
    shots = []
    e.cmds(Cmd().script('NavelRock_Fork_Puzzle_Kabuto'), wait=120)
    snap(e, outdir, '01_puzzle', shots)
    for name, keys in (('02_sur_piece', []), ('03_piece_prise', ['A']), ('04_echange', ['RIGHT']),
                       ('05_echange_b', ['DOWN']), ('06_pose', ['LEFT', 'LEFT'])):
        for k in keys:
            e.press(k, after=20)
        snap(e, outdir, name, shots)
    # Chercher une case de pièce : parcourir la grille jusqu'à la barre « Prendre »
    for i in range(12):
        e.press('RIGHT' if i % 4 != 3 else 'DOWN', after=15)
        snap(e, outdir, f'07_parcours_{i:02d}', shots)
    return shots


@scene('base_post')
def t19_contest_badges(e, outdir):
    """Badges de catégorie du Concours : SG-FD, GRÂCE, INTEL., ROBUS. (BEAUTÉ est vu dans t12).
    Le premier Pokémon reçoit Coupe, Amnésie, Soin et Armure ; on avance jusqu'au premier menu
    des capacités puis on descend dans la liste."""
    shots = []
    for slot, move in enumerate(('MOVE_CUT', 'MOVE_AMNESIA', 'MOVE_RECOVER', 'MOVE_HARDEN')):
        setmove(e, 0, slot, move)
    e.cmds(Cmd().item('ITEM_CONTEST_PASS').warp('MAP_LILYCOVE_CITY_CONTEST_LOBBY', -1, 14, 4), wait=150)
    e.press('UP', hold=2, after=10)
    e.cmds(Cmd().script('LilycoveCity_ContestLobby_EventScript_ContestReceptionist'), wait=10)
    for _ in range(400):  # jusqu'au menu des capacités (fond bleu en bas à gauche)
        e.run(30)
        r, g, b = e.img.to_pil().convert('RGB').getpixel((10, 150))[:3]
        if b > 150 and r < 120:
            break
        e.press('A', hold=3, after=2)
    else:
        raise RuntimeError('menu des capacités du Concours jamais atteint')
    e.run(30)
    snap(e, outdir, '01_coupe_sg-fd', shots)
    for name in ('02_amnesie_grace', '03_soin_intel', '04_armure_robus'):
        e.press('DOWN', after=20)
        snap(e, outdir, name, shots)
    return shots


@scene('base_post')
def t20_battle_status_icons(e, outdir):
    """Pastilles de statut en combat : PSN, BRU, GEL, PAR, TOX (SOM est dans t02).
    Le statut est posé sur le 1er Pokémon avant chaque combat sauvage forcé ; l'état de départ
    est rechargé entre deux combats."""
    shots = []
    os.makedirs(outdir, exist_ok=True)
    start = os.path.join(outdir, '_depart.st')
    e.save_state(start)
    sp = C('SPECIES_ZIGZAGOON')
    for name, status in (('01_poison', 0x08), ('02_brulure', 0x10), ('03_gel', 0x20),
                         ('04_paralysie', 0x40), ('05_toxik', 0x80)):
        e.load_state(start)
        e.w32(sym('gPlayerParty') + 0x50, status)
        e.cmds(Cmd().warp('MAP_ROUTE101', -1, 10, 12), wait=100)
        ramscript(e, bytes([0xb6, sp & 0xff, sp >> 8, 5, 0, 0, 0xb7, 0x02]))
        wait_action_menu(e)
        snap(e, outdir, name, shots)
    os.remove(start)
    return shots

# ---------------------------------------------------------------------------
# C. Pokédex, Overworld & Polissage
# ---------------------------------------------------------------------------

@scene('base_post')
def t04_pokeblock_case_and_berry_pick(e, outdir):
    """R2, P0-3, PR #13: Boîte Pokébloc dans les Objets Rares, et cueillette Baie Oran / Baies Oran."""
    shots = []
    e.cmds(Cmd().item('ITEM_POKEBLOCK_CASE', 1), wait=30)
    e.c.memory.u8[sym('gBagPosition') + 5] = 4   # gBagPosition.pocket = KEYITEMS_POCKET (Objets Rares)
    start_menu(e, 'SAC')
    snap(e, outdir, '01_pokeblock_case_item', shots)
    back_to_field(e)
    # Un Pokébloc Cyan dans gSaveBlock1Ptr->pokeblocks (offset 0x938, calculé avec
    # offsetof(struct SaveBlock1, pokeblocks)), puis ouverture de la Boîte depuis le terrain.
    # NB : l'écran s'affiche rayé, à l'identique sur master (hors traduction) ; seul le libellé compte.
    pb = e.r32(sym('gSaveBlock1Ptr')) + 0x938
    for k, v in enumerate((9, 10, 10, 10, 10, 10, 20)):
        e.c.memory.u8[pb + k] = v
    # Comme au Parc Safari : fadescreen FADE_TO_BLACK ; special OpenPokeblockCaseOnFeeder ; waitstate
    table, target = sym('gSpecials'), sym('OpenPokeblockCaseOnFeeder') | 1
    idx = next(i for i in range(2000) if e.r32(table + 4 * i) == target)
    ramscript(e, bytes([0x97, 0x01, 0x25, idx & 0xff, idx >> 8, 0x27, 0x02]))
    e.run(90)
    snap(e, outdir, '01b_pokeblock_case_open', shots)
    e.press('B', after=60)
    back_to_field(e)
    # Cueillette sur Route 102 (arbre à Baies Oran)
    e.cmds(Cmd().warp('MAP_ROUTE102', -1, 14, 2), wait=120)
    e.press('UP', hold=2, after=10)
    e.press('A', after=30)
    shots.extend(mash(e, 8, outdir, '02_berry_pick', repeat_stop=2))
    return shots


@scene('base_post')
def t21_pokeblock_use_graph(e, outdir):
    """Graphe de l'écran « Donner un Pokébloc » (SANG-FROID / BEAUTÉ / GRÂCE / INTEL. / ROBUS.) :
    Sac > Objets Rares > BoîtePokébloc > Utiliser, puis Pokébloc > Utiliser."""
    shots = []
    e.cmds(Cmd().item('ITEM_POKEBLOCK_CASE', 1), wait=30)
    pb = e.r32(sym('gSaveBlock1Ptr')) + 0x938      # offsetof(struct SaveBlock1, pokeblocks)
    for k, v in enumerate((9, 10, 10, 10, 10, 10, 20)):
        e.c.memory.u8[pb + k] = v
    bp = sym('gBagPosition')
    e.c.memory.u8[bp + 5] = 4                      # pocket = Objets Rares
    e.c.memory.u16[bp + 8 + 2 * 4] = 1    # cursorPosition[4] : BoîtePokébloc (après le Vélo)
    e.c.memory.u16[bp + 18 + 2 * 4] = 0   # scrollPosition[4]
    # Délais relevés image par image : un appui pendant une transition est ignoré
    # (l'émulation est déterministe à partir de base_post).
    start_menu(e, 'SAC')
    e.press('A', after=30)                         # ignoré (ouverture du Sac)
    snap(e, outdir, '01_sac', shots)
    e.press('A', after=400)                        # BoîtePokébloc : menu de l'objet
    snap(e, outdir, '02_menu_objet', shots)
    e.press('A', after=60)                         # Utilis. : ouverture de la Boîte
    e.press('A', after=60)                         # Pokébloc : menu Utilis. / Jeter / Retour
    snap(e, outdir, '03_boite_menu', shots)
    e.press('A', after=150)                        # Utilis. : écran du graphe
    snap(e, outdir, '04_graphe', shots)
    return shots


@scene('base_post')
def t05_pokedex_gen89_and_hgss(e, outdir):
    """P0-4 + PR #13 Lot 2: Pokédex HGSS (FILTRE/VUS/PRIS), menu de fiche, ZONE INCONNUE.
    Les 9 espèces sont données (drapeaux vu/capturé) ; la largeur <= 224 px des descriptions
    Gen 8-9 est contrôlée statiquement par validate_fr.py."""
    shots = []
    species_list = [
        'SPECIES_BUDEW', 'SPECIES_MISMAGIUS', 'SPECIES_ANNIHILAPE', 'SPECIES_FARIGIRAF',
        'SPECIES_DUDUNSPARCE', 'SPECIES_WYRDEER', 'SPECIES_URSALUNA', 'SPECIES_KLEAVOR',
        'SPECIES_ARCEUS', 'SPECIES_MEWTWO',  # Mewtwo, en tête de liste, doit être pris (CRI/TAILLE)
    ]
    c = Cmd()
    for sp in species_list:
        c.mon(sp, 50)
    e.cmds(c, wait=40)
    # Ouvrir Pokédex (HGSS : FILTRE, VUS, PRIS)
    start_menu(e, 'POKEDEX', after=60)
    snap(e, outdir, '01_pokedex_list_hgss', shots)
    e.press('A', after=40)
    snap(e, outdir, '01b_pokedex_menu_hgss', shots)
    e.press('B', after=40)
    e.press('A', after=40)
    snap(e, outdir, '02_pokedex_entry', shots)
    e.press('RIGHT', after=120)  # Onglet Zone (ZONE INCONNUE si sans habitat)
    snap(e, outdir, '03_pokedex_area', shots)
    # Onglets STATS, ÉVO, CRI, TAILLE (planches menu1/2/3 superposées)
    for name in ('04_stats', '05_evo', '06_cri', '07_taille'):
        e.press('RIGHT', after=150)
        snap(e, outdir, name, shots)
    # Retour à la liste : menu START (RETOUR LISTE…) puis écran de recherche (SELECT)
    e.press('B', after=90)
    e.press('START', after=40)
    snap(e, outdir, '08_list_start_menu', shots)
    e.press('B', after=40)
    e.press('SELECT', after=80)
    snap(e, outdir, '09_search', shots)
    e.press('DOWN', after=20)
    snap(e, outdir, '10_search_nom', shots)
    return shots


@scene('base_post')
def t07_frontier_pass_and_lounge(e, outdir):
    """PR #13 Lot 3, P1-3, P2-1..3: Carte de Dresseur recto/verso, Personnaliser (Salon 9), Salon 2."""
    shots = []
    # Passe Zone via Carte Dresseur -> A
    start_menu(e, 'JOUEUR', after=60)
    snap(e, outdir, '01_trainer_card', shots)
    e.press('A', after=50)  # verso
    snap(e, outdir, '01b_trainer_card_back', shots)
    back_to_field(e)

    # Salon 9 : IV-Man (Personnaliser)
    goto_npc(e, 'BattleFrontier_Lounge9_IV_Man', side='S')
    e.press('A', after=30)
    shots.extend(mash(e, 6, outdir, '02_lounge9_iv', repeat_stop=2))

    # Salon 2 : PNJ (affronté, Légendaire, Éon, Pic Rocheux)
    back_to_field(e, max_presses=60)
    e.cmds(Cmd().warp('MAP_BATTLE_FRONTIER_LOUNGE2', -1, 5, 5), wait=120)
    snap(e, outdir, '03_lounge2', shots)
    return shots


@scene('base_post')
def t10_followers_conditional(e, outdir):
    """R4: tutoiement des messages conditionnels suiveurs (follower_helper.c)."""
    shots = []
    e.cmds(Cmd().warp('MAP_SLATEPORT_CITY', -1, 16, 20), wait=120)
    e.press('UP', hold=12, after=10)
    e.press('DOWN', hold=2, after=10)  # Se retourner vers le suiveur
    e.press('A', after=30)
    snap(e, outdir, '01_follower_sea', shots)
    return shots


@scene('base_post')
def t11_oldale_and_dialogues_p2(e, outdir):
    """P1-3, P2-1: tableau noir de l'École de Mérouville (≤ 208 px), panneau du Musée de Nénucrique.
    (Rosyères et la Marina, annoncées dans l'ancien plan, ne sont pas visitées.)"""
    shots = []
    # École de Mérouville (tableau noir <= 208 px)
    e.cmds(Cmd().warp('MAP_RUSTBORO_CITY_POKEMON_SCHOOL', -1, 4, 2), wait=120)
    e.press('UP', hold=2, after=10)
    e.press('A', after=30)
    shots.extend(mash(e, 6, outdir, '01_school', repeat_stop=2))

    # Panneau Musée Nénucrique
    e.cmds(Cmd().warp('MAP_LILYCOVE_CITY', -1, 24, 15), wait=120)
    e.press('UP', hold=2, after=10)
    e.press('A', after=30)
    snap(e, outdir, '02_museum_sign', shots)
    return shots


# ---------------------------------------------------------------------------
# D. Écrans ajoutés après l'audit statique
# ---------------------------------------------------------------------------

@scene('base_post')
def t13_bag_tm_pocket(e, outdir):
    """Poche CT/CS du Sac (noms et descriptions). Modern Emerald n'y affiche pas la fenêtre
    TYPE/PUISS. de menu_info.png : ces badges servent surtout au Club Union."""
    shots = []
    e.cmds(Cmd().item('ITEM_TM35', 1).item('ITEM_TM29', 1)
           .item('ITEM_TM13', 1), wait=30)  # Lance-Flammes, Psyko, Laser Glace
    start_menu(e, 'SAC')
    for i in range(4):  # parcourt les poches jusqu'à CT/CS
        e.press('RIGHT', after=30)
        snap(e, outdir, f'01_pocket_{i}', shots)
    for i in range(2):
        e.press('DOWN', after=20)
        snap(e, outdir, f'02_tm_{i}', shots)
    return shots


@scene('base_post')
def t14_pc_menu(e, outdir):
    """pokemon_storage/menu.png : PKMN DATA, PARTY POKéMON, CANCEL, CLOSE BOX (encore en anglais)."""
    shots = []
    e.cmds(Cmd().script('EventScript_PC'), wait=60)
    shots.extend(mash(e, 6, outdir, '01_pc_menu', repeat_stop=2))
    e.press('A', after=30)  # PC de Lanette / Bill
    e.press('A', after=60)
    e.press('A', after=120)  # Retirer Pokémon
    snap(e, outdir, '02_pc_boxes', shots)
    e.press('UP', after=20)   # titre de la Boîte
    e.press('UP', after=20)   # boutons ÉQUIPE / FERMER
    snap(e, outdir, '03_pc_buttons', shots)
    e.press('A', after=60)    # ouvre l'équipe (bouton RETOUR)
    snap(e, outdir, '04_pc_party', shots)
    return shots


@scene('base_mc')
def t15_pokenav_match_phone(e, outdir):
    """MATCH CALL -> MATCH PHONE : bouton du menu principal et en-tête du PokéNav."""
    shots = []
    start_menu(e, 'POKENAV', after=60)
    snap(e, outdir, '01_main_menu', shots)
    e.press('DOWN', after=15)
    e.press('DOWN', after=15)
    snap(e, outdir, '02_cursor_match_phone', shots)
    e.press('A', after=80)
    snap(e, outdir, '03_match_phone', shots)  # en-tête MATCH PHONE + liste des Dresseurs
    return shots


@scene('base_post')
def t16_frontier_pass(e, outdir):
    """Passe Zone (START > Joueur) : PASSE ZONE, RETOUR, petite carte, puis carte ZONE DE COMBAT."""
    shots = []
    start_menu(e, 'JOUEUR', after=80)
    snap(e, outdir, '01_pass', shots)
    e.hold('UP', 22)          # curseur sur la carte : « Voir la Carte de la Zone de Combat. »
    e.run(5)
    snap(e, outdir, '02_cursor_map', shots)
    e.press('A', after=100)
    snap(e, outdir, '03_map', shots)
    return shots


@scene('base_frontier')
def t17_dome_tree(e, outdir):
    """Arbre du Dôme de Combat (tournoi précédent) : boutons RETOUR / SORTIR."""
    shots = []
    e.cmds(Cmd().warp('MAP_BATTLE_FRONTIER_BATTLE_DOME_LOBBY', -1, 5, 6), wait=120)
    e.cmds(Cmd().script('BattleFrontier_BattleDomeLobby_EventScript_ShowPrevTourneyTree'), wait=10)
    shots.extend(mash(e, 6, outdir, '01_tree', interval=40, repeat_stop=3))
    for k in ('RIGHT', 'DOWN', 'LEFT'):
        e.press(k, after=30)
        snap(e, outdir, f'02_tree_{k.lower()}', shots)
    return shots


# ---------------------------------------------------------------------------
# G. Relecture comparée à master et à la vanilla (fr@d59ecb13)
# ---------------------------------------------------------------------------

def _le32(v):
    return bytes([v & 0xff, (v >> 8) & 0xff, (v >> 16) & 0xff, (v >> 24) & 0xff])


def show_text(e, outdir, label, prefix, n=12):
    """Affiche un texte quelconque (étiquette .inc ou C) dans une boîte de dialogue standard :
    msgbox <label>, MSGBOX_DEFAULT puis end, depuis l'IWRAM. Garde les images où le texte est complet."""
    back_to_field(e)
    ramscript(e, bytes([0x0f, 0]) + _le32(sym(label)) + bytes([0x09, 4, 0x02]))
    files = mash(e, n, outdir, prefix, interval=30, repeat_stop=2, cheat=False)
    return textframes(files) or files[-1:]


def give_item_msg(e, outdir, item, prefix, n=8):
    """giveitem <item> : message « … obtient … » puis « … range … dans la poche … »."""
    back_to_field(e)
    it = C(item)
    code = bytes([0x1a, 0x00, 0x80, it & 0xff, it >> 8,      # setorcopyvar VAR_0x8000, item
                  0x1a, 0x01, 0x80, 1, 0,                    # setorcopyvar VAR_0x8001, 1
                  0x09, 0, 0x02])                            # callstd STD_OBTAIN_ITEM ; end
    ramscript(e, code)
    files = mash(e, n, outdir, prefix, interval=30, repeat_stop=2, cheat=False)
    return textframes(files) or files[-1:]


def bag_select(e, item):
    """Place le curseur du Sac sur `item` (poche et position) avant d'ouvrir le Sac."""
    it = C(item)
    pockets = sym('gBagPockets')
    for p in range(5):
        slots = e.r32(pockets + 8 * p)
        cap = e.r8(pockets + 8 * p + 4)
        ids = [e.r16(slots + 4 * k) for k in range(cap)]
        if it in ids:
            idx = ids.index(it)
            total = sum(1 for i in ids if i) + 1        # + « Fermer le Sac »
            shown = min(total, 8)
            scroll = max(0, min(idx, total - shown))
            bp = sym('gBagPosition')
            e.c.memory.u8[bp + 5] = p
            e.c.memory.u16[bp + 8 + 2 * p] = idx - scroll   # cursorPosition (dans la fenêtre)
            e.c.memory.u16[bp + 18 + 2 * p] = scroll        # scrollPosition (1re ligne visible)
            return
    raise RuntimeError(f'{item} absent du Sac')


@scene('base_post')
def t22_bag_descriptions(e, outdir):
    """Noms et descriptions d'objets corrigés : objets du mode Difficile (ex-« ???????? »),
    Boîte Tenues (ex-Colis Chen), Vélo, Baie Sitrus 25 %, Pièce Rune, accents, Aromates."""
    shots = []
    items = ['ITEM_072', 'ITEM_073', 'ITEM_074', 'ITEM_075', 'ITEM_076',
             'ITEM_SITRUS_BERRY', 'ITEM_AMULET_COIN', 'ITEM_RASH_MINT', 'ITEM_CAREFUL_MINT',
             'ITEM_STICK', 'ITEM_RETRO_MAIL', 'ITEM_X_SPECIAL', 'ITEM_OAKS_PARCEL', 'ITEM_MACH_BIKE',
             # lignes de 104 à 109 px, plus larges que la fenêtre (103 px utiles)
             'ITEM_RAZZ_BERRY', 'ITEM_OLD_AMBER', 'ITEM_CHESTO_BERRY', 'ITEM_ASPEAR_BERRY']
    c = Cmd()
    for it in items:
        c.item(it, 1)
    e.cmds(c, wait=30)
    for it in items:
        bag_select(e, it)
        start_menu(e, 'SAC', after=60)
        snap(e, outdir, f'{it.lower()[5:]}', shots)
        back_to_field(e)
    # Option « Baie Sitrus moderne » (tx_Mode_New_Citrus, octet 0x3DA5 de SaveBlock1 en -mabi=apcs-gnu, bit 4) :
    # désactivée, le Sac montre sSitrusBerryDesc_Old (30 PV) ; activée, sSitrusBerryDesc (25 %).
    sb1 = e.r32(sym('gSaveBlock1Ptr'))
    e.c.memory.u8[sb1 + 0x3DA5] |= 0x10
    bag_select(e, 'ITEM_SITRUS_BERRY')
    start_menu(e, 'SAC', after=60)
    snap(e, outdir, 'sitrus_berry_option_moderne', shots)
    back_to_field(e)
    return shots


def _battle(e, moves, enemy_item='ITEM_NONE', species='SPECIES_ZIGZAGOON'):
    for k, mv in enumerate(moves):
        setmove(e, 0, k, mv)
    e.cmds(Cmd().heal().warp('MAP_ROUTE101', -1, 10, 12), wait=100)
    sp, it = C(species), C(enemy_item)
    ramscript(e, bytes([0xb6, sp & 0xff, sp >> 8, 5, it & 0xff, it >> 8, 0xb7, 0x02]))
    wait_action_menu(e)


MOVE_SETS = [
    ['MOVE_NIGHT_SHADE', 'MOVE_ACID', 'MOVE_CRUNCH', 'MOVE_SWORDS_DANCE'],
    ['MOVE_AGILITY', 'MOVE_SCREECH', 'MOVE_BARRIER', 'MOVE_AMNESIA'],
    ['MOVE_ACID_ARMOR', 'MOVE_COTTON_SPORE', 'MOVE_SCARY_FACE', 'MOVE_SWAGGER'],
    ['MOVE_TAIL_GLOW', 'MOVE_FEATHER_DANCE', 'MOVE_FAKE_TEARS', 'MOVE_OVERHEAT'],
    ['MOVE_IRON_DEFENSE', 'MOVE_PSYCHO_BOOST', 'MOVE_REVERSAL', 'MOVE_FIRE_SPIN'],
]


@scene('base_post')
def t23_move_info_battle(e, outdir):
    """Fenêtre d'infos des capacités en combat (START), la plus étroite (~150 px) : Ténèbres, Acide,
    Mâchouille et les 15 descriptions qui ont retrouvé « beaucoup ». Contre-Coup et Danse Flamme
    (149 px, déjà dans le jeu) servent de témoins de largeur."""
    shots = []
    for n, moves in enumerate(MOVE_SETS):
        e = load_base('base_post')
        _battle(e, moves)
        e.press('A', after=25)  # menu Attaque, curseur sur la 1re capacité
        for k, key in enumerate([None, 'RIGHT', 'DOWN', 'LEFT']):
            if key:
                e.press(key, after=15)
            e.press('START', after=25)
            snap(e, outdir, f'{n}{k}_{moves[k].lower()[5:]}', shots)
            e.press('START', after=20)  # referme la fenêtre d'infos
    return shots


@scene('base_post')
def t24_summary_moves_and_abilities(e, outdir):
    """Résumé : descriptions de capacités (fenêtre de 154 px) et des talents corrigés :
    Cacophonie (Noctali, 2e talent), Brasier, Engrais, Torrent, Essaim, Torche, Cran."""
    shots = []
    for k, mv in enumerate(['MOVE_ACID', 'MOVE_FEATHER_DANCE', 'MOVE_COTTON_SPORE', 'MOVE_FAKE_TEARS']):
        setmove(e, 0, k, mv)
    start_menu(e, 'POKEMON', after=80)
    e.press('A', after=30)
    e.press('A', after=120)
    e.press('RIGHT', after=60)
    e.press('RIGHT', after=60)
    snap(e, outdir, '01_summary_moves_page', shots)
    e.press('A', after=60)  # sélection des capacités : description affichée
    for k in range(4):
        snap(e, outdir, f'01_summary_move_{k}', shots)
        e.press('DOWN', after=30)
    back_to_field(e)
    # Cacophonie n'est le 2e talent de Noarfang qu'avec l'option « types modernes »
    # (tx_Mode_Modern_Types : octet 0x3DA5 de SaveBlock1, bit 5, lue par GetAbilityBySpecies) ;
    # sans elle, c'est Regard Vif (abilities_old).
    sb1 = e.r32(sym('gSaveBlock1Ptr'))
    e.c.memory.u8[sb1 + 0x3DA5] |= 0x20

    species = ['SPECIES_NOCTOWL', 'SPECIES_NOCTOWL', 'SPECIES_NOCTOWL',
               'SPECIES_TORCHIC', 'SPECIES_TREECKO', 'SPECIES_MUDKIP',
               'SPECIES_BEEDRILL', 'SPECIES_VULPIX', 'SPECIES_MACHOP']
    party = sym('gPlayerParty')
    for group in (species[:5], species[5:]):
        for k in range(100 * 5):  # ne garde que le 1er Pokémon de l'équipe
            e.c.memory.u8[party + 100 + k] = 0
        e.c.memory.u8[sym('gPlayerPartyCount')] = 1
        c = Cmd()
        for sp in group:
            c.mon(sp, 30)
        e.cmds(c, wait=40)
        start_menu(e, 'POKEMON', after=80)
        e.press('DOWN', after=20)
        e.press('A', after=30)
        e.press('A', after=120)  # Résumé du 2e Pokémon (page Infos : talent et description)
        for sp in group:
            snap(e, outdir, f'02_ability_{sp.lower()[8:]}_{len(shots)}', shots)
            e.press('DOWN', after=40)  # Pokémon suivant
        back_to_field(e)
    return shots


def _enemy_hp(e, hp):
    e.c.memory.u16[sym('gBattleMons') + 88 + 0x28] = hp


@scene('base_post')
def t25_hard_mode_items_battle(e, outdir):
    """Objets tenus du mode Difficile (ITEM_073 à 076) : leur nom s'affiche dans les messages
    de combat (ex-« ???????? »). Pokémon sauvage porteur, PV baissés, puis Danse Lames."""
    shots = []
    cases = [('ITEM_073', 'sitrus', 1), ('ITEM_075', 'restes', 5), ('ITEM_076', 'lichii', 1),
             ('ITEM_074', 'maron', None)]
    for item, tag, hp in cases:
        e = load_base('base_post')
        _battle(e, ['MOVE_SWORDS_DANCE', 'MOVE_SPORE', 'MOVE_NONE', 'MOVE_NONE'], enemy_item=item)
        if hp is None:   # Baie Maron : endormir l'adversaire avec Spore
            e.press('A', after=25)
            e.press('RIGHT', after=15)
        else:
            _enemy_hp(e, hp)
            e.press('A', after=25)
        e.press('A', after=20)
        files = mash(e, 70, outdir, f'{tag}', interval=20, repeat_stop=8, cheat=False)
        shots.extend(textframes(files) or files[-3:])
    return shots


@scene('base_post')
def t26_pokedex_deoxys_and_stats(e, outdir):
    """Pokédex HGSS : entrée de Deoxys (réécrite dans Modern Emerald) et onglet STATS,
    où les descriptions de capacités passent en petite police (~139 px)."""
    shots = []
    e.cmds(Cmd().mon('SPECIES_DEOXYS', 50), wait=40)
    # Index de Deoxys dans la liste affichée : on ouvre le Pokédex, on lit sPokedexView->pokedexList
    # (struct PokedexListItem { u16 dexNum; u16 seen:1, owned:1; }), puis on referme.
    start_menu(e, 'POKEDEX', after=80)
    views = [a for a in _local_syms('sPokedexView') if e.r32(a)]
    view = e.r32(views[0])
    natnum = 386  # NATIONAL_DEX_DEOXYS
    idx = next(i for i in range(460) if e.r16(view + 4 * i) == natnum)
    back_to_field(e)
    for addr in _local_syms('sLastSelectedPokemon'):  # statique dans pokedex.c et pokedex_plus_hgss.c
        e.c.memory.u16[addr] = idx
    start_menu(e, 'POKEDEX', after=80)
    snap(e, outdir, '01_list', shots)
    e.press('A', after=40)
    e.press('B', after=40)
    e.press('A', after=60)
    snap(e, outdir, '02_entry', shots)
    e.press('RIGHT', after=120)
    e.press('RIGHT', after=150)  # STATS
    snap(e, outdir, '03_stats', shots)
    # (A bascule vers les effets de Concours : on reste sur les descriptions de combat)
    for k in range(6):
        e.press('DOWN', after=25)
        snap(e, outdir, f'04_stats_move_{k}', shots)
    return shots


@scene('base_post')
def t27_dialogues(e, outdir):
    """Dialogues corrigés (accents, coquilles, Boîte Pokébloc, Vélo) dans une boîte standard,
    plus les messages d'objet de la Boîte Tenues (script de Maman) et du Vélo."""
    shots = []
    e.cmds(Cmd().clr('FLAG_OUTFIT_BOX_OBTAINED').script('PlayersHouse_1F_EventScript_Mom_GiveOutfitBox'), wait=10)
    files = mash(e, 30, outdir, 'maman', interval=30, repeat_stop=3, cheat=False)
    shots.extend(textframes(files) or files[-3:])
    shots.extend(give_item_msg(e, outdir, 'ITEM_MACH_BIKE', 'velo'))
    for lab in ['LilycoveCity_Text_MayShoppingLetsBattle', 'LilycoveCity_Text_MotelSign',
                'MossdeepCity_SpaceCenter_1F_Text_Grunt2Defeat', 'Route110_Text_RideBikeAtFullSpeed',
                'Route111_Text_OldLadysRestStopSign', 'SlateportCity_Text_WhatsNewSchemeIWonder',
                'MauvilleCity_BikeShop_Text_ExplainBikesChooseWhichOne',
                'BattleFrontier_Lounge9_NurseChampionText', 'Route119_Text_MayIntro',
                'BerryBlender_Text_PokeblockCaseIsFull']:
        shots.extend(show_text(e, outdir, lab, lab.split('_Text_')[-1].lower()[:20]))
    return shots


@scene('base_post')
def t28_nurse_trainer_class(e, outdir):
    """Classe de Dresseur « Infirmière » (ex-« Nurse ») : combat de l'Infirmière Exp. du Salon 9."""
    shots = []
    goto_npc(e, 'BattleFrontier_Lounge9_Nurse', side='S')
    e.press('A', after=40)
    files = mash(e, 60, outdir, 'nurse', interval=25, repeat_stop=4, cheat=False)
    shots.extend(textframes(files) or files[-3:])
    return shots


# ---------------------------------------------------------------------------
# Runner CLI + génération des 4 planches contact
# ---------------------------------------------------------------------------

def run_one(name, base_override=None):
    fn, default_base = SC[name]
    base = base_override or default_base
    outdir = f'{W}/reg_{name}'
    e = load_base(base)
    shots = fn(e, outdir) or []
    if shots:
        montage(shots, f'{W}/reg_{name}_sheet.png', cols=4, scale=1)
    print(f'[OK] {name} ({len(shots)} captures) -> {outdir}')
    return shots


if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] == 'list':
        print('Scènes disponibles:', ', '.join(SC.keys()))
        sys.exit(0)
    target = sys.argv[1]
    if target == 'all':
        by_scene = {}
        errors = []
        for name in SC:
            try:
                by_scene[name] = run_one(name)
            except Exception as exc:
                print(f'[ERR] {name}: {exc}')
                errors.append(name)
                by_scene[name] = []
        for sheet_name, scene_names in GROUPS.items():
            imgs = []
            for sn in scene_names:
                imgs.extend(by_scene.get(sn, []))
            if imgs:
                out = f'{W}/{sheet_name}.png'
                montage(imgs, out, cols=4, scale=1)
                print(f'[SHEET] {out} ({len(imgs)} images)')
        if errors:
            print(f'[ECHEC] {len(errors)} scène(s) : ' + ', '.join(errors))
            sys.exit(1)
    else:
        run_one(target, sys.argv[2] if len(sys.argv) > 2 else None)
