#!/usr/bin/env python3
"""
Scènes de régression visuelle mGBA pour valider les PR #12 (Lots A-E) et PR #13 (Graphismes UI & Polices).

Usage:
    python3 outils/regression_fr.py <scene> [base]   # ex: t06_pokenav_full base_post
    python3 outils/regression_fr.py all              # lance les 12 scènes + 4 planches contact
    python3 outils/regression_fr.py list             # liste les scènes disponibles
"""
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, '/home/user/harness')
from emu import *  # noqa: F401,F403

W = os.environ.get('MGBA_WORK', '/home/user/work')
SC = {}
GROUPS = {
    'planche_ui': ['t01_naming_screen', 't03_summary_and_bag_sort', 't08_slot_machine'],
    'planche_pokenav': ['t06_pokenav_full'],
    'planche_combat': ['t02_battle_status_and_moveinfo', 't09_tm_shop_and_ability_multitype', 't12_contest_turn'],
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
    e.load_state(f'{W}/{base}.st')
    fast_text(e)
    return e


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
    e.press('START', after=20)
    e.press('DOWN', after=12)  # Équipe
    e.press('A', after=40)
    e.press('A', after=20)
    e.press('A', after=45)  # Infos Pokémon
    snap(e, outdir, '01_summary_info', shots)
    e.press('RIGHT', after=30)  # Aptitudes Pokémon (PV/ATQ/DÉF/AtS/DéS/VIT)
    snap(e, outdir, '02_summary_skills', shots)
    e.press('RIGHT', after=30)  # Capacités Comb.
    snap(e, outdir, '03_summary_moves', shots)
    e.press('B', times=3, after=25)

    # 2) Sac -> menu de tri (Type) + poche Objets Rares (BoîtePokébloc, Multi Exp)
    e.press('START', after=20)
    e.press('DOWN', times=2, after=12)  # Sac
    e.press('A', after=40)
    snap(e, outdir, '04_bag_items', shots)
    e.press('START', after=25)  # Menu de tri (Nom / Type / Valeur / Quantité)
    snap(e, outdir, '05_bag_sort', shots)
    e.press('B', after=20)
    e.press('LEFT', after=25)  # Poche Objets Rares
    snap(e, outdir, '06_bag_key_items', shots)
    return shots


@scene('base_post')
def t06_pokenav_full(e, outdir):
    """PR #13 Lot 4 + CB8/CB11: parcours complet du PokéNav (23 planches)."""
    shots = []
    e.press('START', after=20)
    e.press('DOWN', times=3, after=12)  # PokéNav
    e.press('A', after=60)
    snap(e, outdir, '01_main_menu', shots)

    # 1) Carte Hoenn (globale + zoom)
    e.press('A', after=55)
    snap(e, outdir, '02_hoenn_map_full', shots)
    e.press('A', after=35)
    snap(e, outdir, '03_hoenn_map_zoom', shots)
    e.press('B', times=2, after=40)

    # 2) Condition -> Équipe & Recherche (Sang-Froid..Robustesse)
    e.press('DOWN', after=15)
    e.press('A', after=45)
    snap(e, outdir, '04_condition_menu', shots)
    e.press('A', after=50)  # Équipe + bouton RETOUR
    snap(e, outdir, '05_condition_party', shots)
    e.press('B', after=40)
    e.press('DOWN', after=15)
    e.press('A', after=45)  # Recherche
    snap(e, outdir, '06_condition_search', shots)
    e.press('B', times=2, after=40)

    # 3) Match Call
    e.press('DOWN', after=15)
    e.press('A', after=50)
    snap(e, outdir, '07_match_call', shots)
    e.press('B', after=40)

    # 4) Rubans
    e.press('DOWN', after=15)
    e.press('A', after=50)
    snap(e, outdir, '08_ribbons', shots)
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
    """CA1, CA2, R3, P1-3, PR #13: statuts combat SOM/GEL/BRU, PUI/PRÉ/PRI, N., stats +2/-2."""
    shots = []
    setmove(e, 0, 0, 'MOVE_SWORDS_DANCE')
    setmove(e, 0, 1, 'MOVE_SCREECH')
    e.cmds(Cmd().warp('MAP_ROUTE101', -1, 10, 12), wait=100)
    # Marche dans les herbes jusqu'au combat
    cb_battle = sym('CB2_InitBattle') | 1
    for step in range(80):
        e.press('UP' if step % 2 == 0 else 'DOWN', hold=8, after=4)
        if e.r32(sym('gMain') + 4) == cb_battle:
            break
    e.run(220)
    # Injecter statuts SOM (0x01) sur le joueur et BRU (0x10) sur l'ennemi dans gBattleMons
    bm = sym('gBattleMons')
    e.w32(bm + 0x4C, 0x03)       # Battler 0: Sommeil (SOM)
    e.w32(bm + 88 + 0x4C, 0x10)  # Battler 1: Brûlure (BRU)
    e.run(15)
    snap(e, outdir, '01_battle_status_som_bru', shots)
    e.press('A', after=25)  # Menu Attaque
    e.press('L', after=25)  # Fenêtre infos capacité (PUI / PRÉ / PRI)
    snap(e, outdir, '02_battle_move_info', shots)
    e.press('B', after=15)
    # Remettre sain pour exécuter Danse-Lames (augmente beaucoup!)
    e.w32(bm + 0x4C, 0)
    e.press('A', after=15)
    mash(e, 6, outdir, '03_stat_sharply', repeat_stop=2, cheat=False)
    return shots


@scene('base_post')
def t09_tm_shop_and_ability_multitype(e, outdir):
    """P1-1: achat CT (CT13, Laser Glace?) + talent Multi-Type d'Arceus."""
    shots = []
    e.cmds(Cmd().mon('SPECIES_ARCEUS', 50).warp('MAP_LILYCOVE_CITY_DEPARTMENT_STORE_4F', -1, 5, 5), wait=120)
    # Résumé d'Arceus (dernier mon de l'équipe)
    e.press('START', after=20)
    e.press('DOWN', after=12)
    e.press('A', after=40)
    e.press('UP', times=2, after=12)
    e.press('A', after=20)
    e.press('A', after=40)
    e.press('RIGHT', after=30)
    snap(e, outdir, '01_arceus_multitype', shots)
    e.press('B', times=3, after=25)
    # Parler à la vendeuse de CT
    goto_npc(e, 'LilycoveCity_DepartmentStore_4F_EventScript_ClerkLeft', side='S')
    e.press('A', after=30)
    e.press('A', after=35)  # Acheter
    e.press('A', after=35)  # Sélectionner 1re CT
    snap(e, outdir, '02_tm_shop_prompt', shots)
    return shots


@scene('base_post')
def t12_contest_turn(e, outdir):
    """PR #13 Lot 3 + CB1: Concours jusqu'au bandeau TOUR SUIV. + La démo de {STR_VAR_1}."""
    shots = []
    goto_npc(e, 'LilycoveCity_ContestLobby_EventScript_Receptionist', side='S')
    e.press('A', after=30)
    shots.extend(mash(e, 35, outdir, 'contest', interval=30, repeat_stop=4))
    return shots


# ---------------------------------------------------------------------------
# C. Pokédex, Overworld & Polissage
# ---------------------------------------------------------------------------

@scene('base_post')
def t04_pokeblock_case_and_berry_pick(e, outdir):
    """R2, P0-3, PR #13: Pokébloc Cyan + N.50 dans WIN_LIST, et cueillette Baie Oran / Baies Oran."""
    shots = []
    e.cmds(Cmd().item('ITEM_POKEBLOCK_CASE', 1), wait=30)
    # Injecter un Pokébloc Cyan (color=9 PBLK_COLOR_LITEBLUE, spicy=50, feel=20) dans gSaveBlock1Ptr->pokeblocks[0]
    sb1 = e.r32(sym('gSaveBlock1Ptr'))
    # Offset standard pokeblocks dans SaveBlock1: ouvrir Boîte Pokéblocs via le Sac
    e.press('START', after=20)
    e.press('DOWN', times=2, after=12)
    e.press('A', after=40)
    e.press('LEFT', after=25)  # Objets Rares
    snap(e, outdir, '01_pokeblock_case_item', shots)
    e.press('B', times=2, after=25)
    # Cueillette sur Route 102 (arbre à Baies Oran)
    e.cmds(Cmd().warp('MAP_ROUTE102', -1, 14, 2), wait=120)
    e.press('UP', hold=2, after=10)
    e.press('A', after=30)
    shots.extend(mash(e, 8, outdir, '02_berry_pick', repeat_stop=2))
    return shots


@scene('base_post')
def t05_pokedex_gen89_and_hgss(e, outdir):
    """P0-4 + PR #13 Lot 2: 6 descriptions Gen 8-9, largeur <= 224 px (Budew/Mismagius), ZONE INCONNUE."""
    shots = []
    species_list = [
        'SPECIES_BUDEW', 'SPECIES_MISMAGIUS', 'SPECIES_ANNIHILAPE', 'SPECIES_FARIGIRAF',
        'SPECIES_DUDUNSPARCE', 'SPECIES_WYRDEER', 'SPECIES_URSALUNA', 'SPECIES_KLEAVOR',
        'SPECIES_ARCEUS',
    ]
    c = Cmd()
    for sp in species_list[:6]:
        c.mon(sp, 50)
    e.cmds(c, wait=40)
    # Ouvrir Pokédex (HGSS : FILTRE, VUS, PRIS)
    e.press('START', after=20)
    e.press('A', after=50)
    snap(e, outdir, '01_pokedex_list_hgss', shots)
    # Aller vers la fin de la liste (Gen 8-9)
    e.press('UP', times=5, after=15)
    e.press('A', after=40)
    snap(e, outdir, '02_pokedex_entry_gen89', shots)
    e.press('RIGHT', after=35)  # Onglet Zone (ZONE INCONNUE si sans habitat)
    snap(e, outdir, '03_pokedex_area', shots)
    return shots


@scene('base_post')
def t07_frontier_pass_and_lounge(e, outdir):
    """PR #13 Lot 3, P1-3, P2-1..3: Passe Zone (CARTE DR./NOM/ARGENT/TEMPS), Personnaliser, C'est fait!, Salon 2."""
    shots = []
    # Passe Zone via Carte Dresseur -> A
    e.press('START', after=20)
    e.press('DOWN', times=4, after=12)
    e.press('A', after=50)
    snap(e, outdir, '01_trainer_card', shots)
    e.press('B', times=2, after=25)

    # Salon 9 : IV-Man (Personnaliser)
    goto_npc(e, 'BattleFrontier_Lounge9_EventScript_IVSetter', side='S')
    e.press('A', after=30)
    shots.extend(mash(e, 6, outdir, '02_lounge9_iv', repeat_stop=2))

    # Salon 2 : PNJ (affronté, Légendaire, Éon, Pic Rocheux)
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
    """P1-3, P2-1, P2-3: Rosyères (D'accord!), École Mérouville (Arènes.), Musée, Marina."""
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
        for name in SC:
            try:
                by_scene[name] = run_one(name)
            except Exception as exc:
                print(f'[ERR] {name}: {exc}')
                by_scene[name] = []
        for sheet_name, scene_names in GROUPS.items():
            imgs = []
            for sn in scene_names:
                imgs.extend(by_scene.get(sn, []))
            if imgs:
                out = f'{W}/{sheet_name}.png'
                montage(imgs, out, cols=4, scale=1)
                print(f'[SHEET] {out} ({len(imgs)} images)')
    else:
        run_one(target, sys.argv[2] if len(sys.argv) > 2 else None)
