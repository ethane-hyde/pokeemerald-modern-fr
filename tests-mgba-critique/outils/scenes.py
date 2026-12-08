import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from emu import *
W = ETATS  # savestates de base
OUT = WORK  # captures
B4 = ['FLAG_BADGE0%d_GET' % i for i in range(1, 5)]
B8 = ['FLAG_BADGE0%d_GET' % i for i in range(1, 9)]

def start(base):
    e = Emu(); e.load_state(f'{W}/{base}.st'); fast_text(e); return e

def at(e, mapid, x, y, pre=None, face=None, wait=200):
    c = Cmd(pre or []); c.warp(mapid, -1, x, y); e.cmds(c, wait=wait)
    if face: e.press(face, hold=2, after=10)

SC = {}
def scene(f): SC[f.__name__] = f; return f

@scene
def s02_norman(e):
    at(e, 'MAP_PETALBURG_CITY_GYM', 4, 3, Cmd().flag(*B4).var('VAR_PETALBURG_GYM_STATE', 6), 'UP'); e.press('A')
    return 300
@scene
def s03_chimney(e):
    at(e, 'MAP_MT_CHIMNEY', 13, 7, Cmd().flag(*B4[:3]).clr('FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA', 'FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA'), 'UP'); e.press('A')
    return 300
@scene
def s04_museum(e):
    at(e, 'MAP_SLATEPORT_CITY_OCEANIC_MUSEUM_2F', 13, 7, Cmd().clr('FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_2F_CAPTAIN_STERN'), 'UP'); e.press('A')
    return 250
@scene
def s05_seafloor(e):
    at(e, 'MAP_SEAFLOOR_CAVERN_ROOM9', 17, 43, Cmd().flag(*B4).var('VAR_SEAFLOOR_CAVERN_STATE', 0).clr('FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE', 'FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE_ASLEEP').flag('FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE', 'FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE', 'FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS'))
    e.hold('UP', 20)
    return 350
@scene
def s06_sootopolis(e):
    at(e, 'MAP_SOOTOPOLIS_CITY', 31, 33, Cmd().flag(*B4, 'FLAG_BADGE05_GET', 'FLAG_BADGE06_GET', 'FLAG_BADGE07_GET').var('VAR_SOOTOPOLIS_CITY_STATE', 1))
    return 300
@scene
def s07_skypillar(e):
    at(e, 'MAP_SKY_PILLAR_TOP', 14, 10, Cmd().flag(*B4).var('VAR_SKY_PILLAR_STATE', 0).var('VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE', 0).clr('FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL').flag('FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA'))
    e.hold('UP', 20)
    return 120
@scene
def s07b_rayquaza_soot(e):
    at(e, 'MAP_SOOTOPOLIS_CITY', 31, 33, Cmd().flag(*B4, 'FLAG_BADGE05_GET', 'FLAG_BADGE06_GET', 'FLAG_BADGE07_GET').var('VAR_SOOTOPOLIS_CITY_STATE', 3).var('VAR_SKY_PILLAR_STATE', 1))
    return 300
@scene
def s08_spacecenter(e):
    at(e, 'MAP_MOSSDEEP_CITY_SPACE_CENTER_2F', 3, 8, Cmd().flag(*B4, 'FLAG_BADGE05_GET', 'FLAG_BADGE06_GET', 'FLAG_BADGE07_GET').var('VAR_MOSSDEEP_SPACE_CENTER_STATE', 1).clr('FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_STEVEN', 'FLAG_HIDE_MOSSDEEP_CITY_SPACE_CENTER_2F_TEAM_MAGMA'))
    return 400

def e4(e, mapname, move):
    setmove(e, 0, 0, move)
    c = Cmd().flag(*B8).var('VAR_TEMP_1', 1); c.warp(mapname, -1, 6, 6); e.cmds(c, wait=250)
    e.press('UP', after=20); e.press('A')
@scene
def l1_sidney(e): e4(e, 'MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM', 'MOVE_SEISMIC_TOSS'); return 300
@scene
def l2_phoebe(e): e4(e, 'MAP_EVER_GRANDE_CITY_PHOEBES_ROOM', 'MOVE_NIGHT_SHADE'); return 300
@scene
def l3_glacia(e): e4(e, 'MAP_EVER_GRANDE_CITY_GLACIAS_ROOM', 'MOVE_SEISMIC_TOSS'); return 300
@scene
def l4_drake(e): e4(e, 'MAP_EVER_GRANDE_CITY_DRAKES_ROOM', 'MOVE_SEISMIC_TOSS'); return 300
@scene
def l5_champion(e):
    setmove(e, 0, 0, 'MOVE_SEISMIC_TOSS')
    c = Cmd().flag(*B8); c.warp('MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM', 0); e.cmds(c, wait=60)
    return 1600

FR = {'tower': ('MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY', 6, 5), 'dome': ('MAP_BATTLE_FRONTIER_BATTLE_DOME_LOBBY', 5, 10),
      'palace': ('MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY', 5, 6), 'arena': ('MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY', 7, 7),
      'factory': ('MAP_BATTLE_FRONTIER_BATTLE_FACTORY_LOBBY', 4, 7), 'pike': ('MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY', 5, 5),
      'pyramid': ('MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY', 7, 12)}
def frontier(e, k, info):
    m, x, y = FR[k]
    lbl = {'tower': 'BattleFrontier_BattleTowerLobby_EventScript_SinglesAttendant', 'dome': 'BattleFrontier_BattleDomeLobby_EventScript_SinglesAttendant',
           'palace': 'BattleFrontier_BattlePalaceLobby_EventScript_SinglesAttendant', 'arena': 'BattleFrontier_BattleArenaLobby_EventScript_Attendant',
           'factory': 'BattleFrontier_BattleFactoryLobby_EventScript_SinglesAttendant', 'pike': 'BattleFrontier_BattlePikeLobby_EventScript_Attendant',
           'pyramid': 'BattleFrontier_BattlePyramidLobby_EventScript_Attendant'}[k]
    at(e, m, x, y+2, None, 'UP'); e.cmds(Cmd().script(lbl), wait=10)
    if info:
        for _ in range(6): e.press('A', after=25)
        e.press('DOWN', after=10)
    return 250 if info else 700
for _k in FR:
    SC['f_'+_k] = (lambda k: (lambda e: frontier(e, k, False)))(_k)
    SC['fi_'+_k] = (lambda k: (lambda e: frontier(e, k, True)))(_k)

@scene
def c_contest(e):
    at(e, 'MAP_LILYCOVE_CITY_CONTEST_LOBBY', 14, 4, Cmd().item('ITEM_CONTEST_PASS'), 'UP')
    e.cmds(Cmd().script('LilycoveCity_ContestLobby_EventScript_ContestReceptionist'), wait=10)
    return 1100
@scene
def c_blender(e):
    at(e, 'MAP_LILYCOVE_CITY_CONTEST_LOBBY', 27, 10, Cmd().item('ITEM_POKEBLOCK_CASE').flag('FLAG_RECEIVED_POKEBLOCK_CASE').item('ITEM_CHERI_BERRY', 10).item('ITEM_PECHA_BERRY', 10), 'UP')
    e.cmds(Cmd().script('BerryBlender_EventScript_BerryBlender2'), wait=10)
    return 500

if __name__ == '__main__':
    name = sys.argv[1]; base = sys.argv[2] if len(sys.argv) > 2 else 'base_story'
    e = start(base)
    n = SC[name](e)
    out = f'{OUT}/{name}'
    os.makedirs(out, exist_ok=True)
    s = mash(e, n, out, 'f', repeat_stop=(0 if name.startswith(('l5', 'f_', 'c_')) else 3), party_pick=(3 if name.startswith('f_') else 0))
    e.save_state(f'{out}/{name}_end.st')
    for i in range(0, len(s), 32):
        montage(s[i:i+32], f'{OUT}/{name}_m{i//32}.png')
    print(name, len(s), 'shots,', (len(s)+31)//32, 'montages')
