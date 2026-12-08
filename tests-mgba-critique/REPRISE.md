# Lancer les tests mGBA

La branche `tests-mgba` ne contient que les outils de test, dans `tests-mgba-critique/`. Elle ne contient pas le jeu.
Elle n'est jamais fusionnée dans `fr`, et elle n'a pas besoin de suivre `fr` : `run.sh` compile la référence demandée dans un worktree séparé (`.cache/worktree`).
Les scripts lisent aussi les constantes et les cartes du jeu dans ce worktree, donc toujours celles de la référence testée.

Dans une session neuve : `git fetch origin tests-mgba && git checkout tests-mgba`, puis la commande ci-dessous.

## Une seule commande

    tests-mgba-critique/run.sh                      # origin/fr, toutes les scènes de régression
    tests-mgba-critique/run.sh origin/fr t06_pokenav_full
    tests-mgba-critique/run.sh claude/ma-branche all   # n'importe quelle référence git
    tests-mgba-critique/run.sh origin/fr list
    tests-mgba-critique/run.sh origin/fr s:c_blender base_post   # scènes historiques (scenes.py)

Chaque étape est sautée quand elle est déjà faite :

| Étape | Script | Cache |
|---|---|---|
| Outils : chaîne ARM, mGBA 0.10.3 + bindings Python, Pillow/numpy | `outils/setup.sh` | `/opt/mgba`, paquets système |
| ROM de test : worktree séparé + `harnais-rom.patch` + `make modern` | `outils/build_rom.sh [ref]` | `.cache/rom-<sha>/` |
| Savestates `base_story`, `base_post`, `base_frontier`, `base_mc` | `outils/make_bases.py` | `.cache/rom-<sha>/etats/` |
| Scènes, planches contact | `outils/regression_fr.py`, `outils/scenes.py` | `resultats/<sha>/` |

`.cache/` et `resultats/` sont ignorés par git. La copie de travail n'est jamais modifiée : le harnais n'est appliqué que dans `.cache/worktree`.

## Sessions cloud

L'environnement cloud personnel « modern-emerald-fr » installe les outils au démarrage de chaque conteneur (même contenu que `outils/setup.sh`).
Dans une session neuve, il ne reste que la compilation de la ROM (quelques minutes) et la génération des états (moins d'une minute).
Sans cet environnement, `run.sh` installe les outils lui-même au premier lancement (environ 10 min).

## Variables utiles

| Variable | Défaut | Rôle |
|---|---|---|
| `MGBA_PREFIX` | `/opt/mgba` | installation de mGBA |
| `MGBA_CACHE` | `tests-mgba-critique/.cache` | ROM et états en cache |
| `MGBA_WORK` | `resultats/<sha>` | captures |
| `MGBA_SRC_ROOT` | `.cache/worktree` | sources du jeu lues par les scripts (constantes, cartes) |
| `ROM_DIR`, `MGBA_ETATS`, `MGBA_PY` | déduits | pour lancer `outils/*.py` à la main |

## Harnais en jeu

`harnais-rom.patch` ajoute `src/test_harness.c` et un appel dans `CB1_Overworld`. Le script Python écrit des commandes dans `gTestCmds` (flag, var, givemon, item, warp, script, argent, soin, appel de fonction), et le jeu les exécute dès que le joueur a la main.
Pendant les combats, `mash()` met les PV adverses à 1 et recharge les PP : chaque combat se règle en un coup.
Le curseur du menu START est mémorisé en EWRAM : utiliser `start_menu(e, 'SAC')` plutôt que des `DOWN`.

## État des tests

- `RAPPORT.md` : test complet sur `fr@d1198c91` (avant les PR #12 et #13).
- `AUDIT_2026-12-08.md` : audit statique de `fr@03348714`, avec les correctifs et ce qui reste.
- `PLAN_REGRESSION_FR.md` : scènes de régression et points vérifiés.
