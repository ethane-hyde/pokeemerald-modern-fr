#!/usr/bin/env python3
"""Regénère les 4 savestates de départ pour la ROM de ROM_DIR (voir REPRISE.md §3).

    base_story    : après le camion, Cheat Start, Mewtwo N.100 (Lance-Flamme) en tête, Gardevoir et
                    Laggron N.70, 3 starters, PokéNav, argent max.
    base_post     : base_story + 8 badges, jeu fini, Passe Zone, toutes les villes visitées.
    base_frontier : base_post avec Mewtwo en dernier (interdit en Zone) et Lance-Flamme en 1re attaque.
    base_mc       : base_post + Match Call (Maman, Seko, Norman, Timmy, rival, Roxanne, Pierre Rochard).

Les états sont liés à la ROM exacte (adresses du harnais) : run.sh les recrée dès que la ROM change.
Usage : python3 outils/make_bases.py [--force]
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *  # noqa: F401,F403

MON_SIZE = 100  # sizeof(struct Pokemon)
B8 = ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]
VILLES = ['FLAG_VISITED_' + v for v in (
    'LITTLEROOT_TOWN', 'OLDALE_TOWN', 'DEWFORD_TOWN', 'LAVARIDGE_TOWN', 'FALLARBOR_TOWN', 'VERDANTURF_TOWN',
    'PACIFIDLOG_TOWN', 'PETALBURG_CITY', 'SLATEPORT_CITY', 'MAUVILLE_CITY', 'RUSTBORO_CITY', 'FORTREE_CITY',
    'LILYCOVE_CITY', 'MOSSDEEP_CITY', 'SOOTOPOLIS_CITY', 'EVER_GRANDE_CITY')]
MATCH_CALL = ['FLAG_HAS_MATCH_CALL', 'FLAG_ADDED_MATCH_CALL_TO_POKENAV'] + ['FLAG_ENABLE_%s_MATCH_CALL' % n for n in (
    'MOM', 'PROF_BIRCH', 'NORMAN', 'WALLY', 'RIVAL', 'ROXANNE', 'SCOTT')]


def cb2(e):
    return e.r32(sym('gMain') + 4) & ~1


def controls_free(e):
    """Jeu libre : CB2_Overworld et aucun script en cours (le harnais ne s'exécute qu'alors)."""
    return cb2(e) == sym('CB2_Overworld') and e.r8(sym('sLockFieldControls')) == 0


def _local_syms(name):
    """Toutes les adresses d'un symbole local (static), qui peut exister dans plusieurs fichiers."""
    import subprocess
    out = subprocess.run(['arm-none-eabi-nm', ELF], capture_output=True, text=True).stdout
    return [int(l.split()[0], 16) & ~1 for l in out.splitlines() if l.split()[-1:] == [name]]


def skip_intro(e, max_steps=4000):
    """Nouvelle partie avec les réglages par défaut, jusqu'au contrôle du joueur dans le camion."""
    naming = sym('CB2_NamingScreen') & ~1
    tx_init = sym('CB2_InitTxRandomizerChallengesMenu') & ~1
    tx_main = min(_local_syms('MainCB2'), key=lambda a: abs(a - tx_init))  # MainCB2 de tx_rac_menu.c
    free_since = 0
    for step in range(max_steps):
        if controls_free(e):
            free_since += 1
            if free_since > 3:
                return step
            e.run(30)
            continue
        free_since = 0
        c = cb2(e)
        if c == naming:
            e.press('START', after=10)  # curseur sur OK (nom par défaut)
            e.press('A', after=30)
        elif c == tx_main:
            e.press('UP', after=8)      # remonte et boucle sur la dernière ligne : « Suivant »
            e.press('A', after=20)
        else:
            e.press('A', hold=3, after=12)
    raise RuntimeError("intro : contrôle du joueur jamais atteint (callback2=%#x)" % cb2(e))


def swap_party(e, i, j):
    base = sym('gPlayerParty')
    a = bytes(e.c.memory.u8[base + MON_SIZE * i + k] for k in range(MON_SIZE))
    b = bytes(e.c.memory.u8[base + MON_SIZE * j + k] for k in range(MON_SIZE))
    for k in range(MON_SIZE):
        e.c.memory.u8[base + MON_SIZE * i + k] = b[k]
        e.c.memory.u8[base + MON_SIZE * j + k] = a[k]


def party_count(e):
    return e.r8(sym('gPlayerPartyCount'))


def name_rival(e):
    """Debug_CheatStart saute la scène où l'on nomme le rival : sans cela, son nom reste vide
    (octets quelconques) et s'affiche mal, par exemple dans la liste Match Phone.
    On lance le special NameRival (nom proposé au hasard) et on valide."""
    table, target = sym('gSpecials'), sym('NameRival') | 1
    idx = next(i for i in range(2000) if e.r32(table + 4 * i) == target)
    ramscript(e, bytes([0x25, idx & 0xff, idx >> 8, 0x27, 0x02]))  # special NameRival ; waitstate ; end
    skip_intro(e)  # écran de nom : START puis A, jusqu'au retour en jeu libre


def make_story(e):
    skip_intro(e)
    e.cmds(Cmd().script('Debug_CheatStart'), wait=240)
    e.cmds(Cmd()
           .mon('SPECIES_MEWTWO', 100)
           .mon('SPECIES_GARDEVOIR', 70)
           .mon('SPECIES_SWAMPERT', 70)
           .flag('FLAG_SYS_POKENAV_GET', 'FLAG_RECEIVED_POKENAV')
           .money(999999), wait=60)
    n = party_count(e)
    if n != 6:
        raise RuntimeError(f'équipe de {n} Pokémon au lieu de 6')
    name_rival(e)
    swap_party(e, 0, 3)  # Mewtwo en tête : Mewtwo, Poussifeu, Gobou, Arcko, Gardevoir, Laggron
    setmove(e, 0, 0, 'MOVE_FLAMETHROWER')
    e.cmds(Cmd().heal(), wait=30)
    fast_text(e)


def make_post(e):
    c = Cmd().flag(*B8).flag('FLAG_SYS_GAME_CLEAR', 'FLAG_SYS_FRONTIER_PASS', 'FLAG_LANDMARK_BATTLE_FRONTIER')
    c.flag(*VILLES)
    e.cmds(c, wait=30)


def make_frontier(e):
    swap_party(e, 0, 5)  # Mewtwo (interdit en Zone) en dernier, Laggron en tête
    setmove(e, 0, 0, 'MOVE_FLAMETHROWER')


def make_mc(e):
    e.cmds(Cmd().flag(*MATCH_CALL), wait=30)


def main():
    force = '--force' in sys.argv
    os.makedirs(ETATS, exist_ok=True)
    out = {n: os.path.join(ETATS, n + '.st') for n in ('base_story', 'base_post', 'base_frontier', 'base_mc')}
    if not force and all(os.path.exists(p) for p in out.values()):
        print('états déjà présents :', ETATS)
        return
    e = Emu()
    make_story(e)
    e.save_state(out['base_story'])
    make_post(e)
    e.save_state(out['base_post'])
    e.load_state(out['base_post'])
    make_mc(e)
    e.save_state(out['base_mc'])
    e.load_state(out['base_post'])
    make_frontier(e)
    e.save_state(out['base_frontier'])
    e.load_state(out['base_story'])
    e.shot(os.path.join(ETATS, 'base_story.png'), 2)
    print('états écrits dans', ETATS)


if __name__ == '__main__':
    main()
