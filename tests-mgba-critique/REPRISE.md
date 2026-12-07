# Reprendre le test des passages critiques

Tout ce qu'il faut est dans `tests-mgba/critique/` (dossier du projet) et sur la branche `claude/project-thread-46kbjv`
du dépôt (dossier `tests-mgba-critique/`, sans ROM ni .gba).

## 1. ROM de test

    git checkout d1198c91            # origin/fr testé
    git apply tests-mgba-critique/outils/harnais-rom.patch
    make modern -j4                  # ne pas pousser ce build dans fr

Le patch ajoute `src/test_harness.c` et un appel dans `CB1_Overworld` : le script Python écrit des commandes
(flag, var, givemon, item, warp, script, argent, soin) dans `gTestCmds` et le jeu les exécute en jeu libre.

## 2. mGBA automatisé (Linux)

    git clone --depth 1 -b 0.10.3 https://github.com/mgba-emu/mgba && cd mgba
    git apply .../outils/mgba-0.10.3.patch      # évite un crash Python à la sauvegarde en jeu
    sudo apt-get install libavcodec-dev libavformat-dev libavutil-dev libswscale-dev libswresample-dev libavfilter-dev libpng-dev python3-cffi
    mkdir b3 && cd b3 && cmake .. -DBUILD_PYTHON=ON -DBUILD_QT=OFF -DBUILD_SDL=OFF -DUSE_FFMPEG=ON -DUSE_LIBZIP=OFF -DUSE_MINIZIP=OFF -DUSE_LUA=OFF -DUSE_EDITLINE=OFF -DUSE_EPOXY=OFF -DBUILD_GL=OFF -DBUILD_GLES2=OFF -DBUILD_GLES3=OFF && make -j4
    pip install cached_property pillow numpy

Adapter les chemins en tête de `outils/emu.py` (`ROOT`, chemin de `python/lib...`) et `W` dans `scenes.py`.

## 3. États de départ

`etats/*.st` sont des savestates mGBA **liés à la ROM exacte** ci-dessus (adresses du harnais) :
- `base_story.st` : après le camion, Cheat Start, Mewtwo N.100 (Lance-Flamme) + Gardevoir/Laggron N.70 + 3 starters, PokéNav, argent max, texte rapide, animations coupées, flag « pas de dégâts ».
- `base_post.st` : + 8 badges, jeu fini, Passe Frontière, villes visitées.
- `base_frontier.st` : base_post avec Mewtwo en dernier (interdit en Zone), Lance-Flamme en 1re attaque.
- `base_mc.st` : base_post + Match Call activé (Maman, Seko, Norman, Timmy, rival, Roxanne, Scott).

Si la ROM diffère, recréer les états : nouvelle partie en appuyant sur A, puis `Cmd().script('Debug_CheatStart')` etc. (voir l'historique dans `scenes.py`).

## 4. Lancer une scène

    python3 outils/scenes.py s02_norman base_story     # captures dans <W>/s02_norman/, planches s02_norman_m*.png
    python3 outils/review.py s02_norman                # planche des seuls textes complets
    python3 outils/scenes.py f_tower base_frontier

Pendant les combats, `mash()` met les PV adverses à 1 et recharge les PP : chaque combat se règle en un coup.

## 5. Ce qui reste (voir RAPPORT.md)

Bloc 5 : Match Call, Carte de Dresseur, recherche Pokédex, PC, Pension/Œuf, évolution + nouvelle attaque, Safari, Base Secrète.
Bloc 6 : Nuzlocke (première rencontre, mort, doublon), Randomizer, défis en combat (plafond de niveau…), suiveurs.
Bloc 7 : combats doubles, argent max. Rattrapage : arbre du Dôme, Usine après location, Pyramide, As de la Zone, combat duo avec Pierre Rochard.
