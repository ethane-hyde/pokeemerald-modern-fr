# Plan de régression visuelle mGBA — Branche `fr` (PR #12 + PR #13)

Ce plan complète le harnais `tests-mgba-critique/outils/` avec **12 nouvelles scènes ciblées** (`outils/regression_fr.py`) et s'appuie sur les **11 scènes déjà scriptées** pour vérifier visuellement 100 % des correctifs en une seule passe.

## 1. Préparation unique (1 build + 4 savestates)

```bash
git checkout origin/fr
git apply tests-mgba-critique/outils/harnais-rom.patch
make modern -j$(nproc)
```

Regénérer les 4 états de départ (`base_story.st`, `base_post.st`, `base_frontier.st`, `base_mc.st`) selon `REPRISE.md`.

## 2. Scènes existantes à rejouer (comparaison directe avec `captures/*.png`)

- `69_safari_combat` : `Pokébloc` en `FONT_NARROW` (non tronqué), `Se rap.`, `N.`
- `70_base_secrete` : `Base de <Joueur>`, `Plier bagage`
- `c_blender` : `Pokébloc ... a été fait!`, `Baie <Nom>`, `tr/min`, `Type`, `Veuillez patienter.`
- `c_contest` : `La démo de {STR_VAR_1}`, `Pokébloc`
- `63_pokedex_recherche` : `Indifférent`, `FILTRE`, `VUS`, `PRIS`, `PV/AT/DÉ/AS/DS/VI`, `??,? m` / `???,? kg`
- `61_carte_dresseur` : `CARTE DRESSEUR`, `Pokéblocs en Link`
- `80_boutique_argent_max` : `ARGENT`, `Objets`
- `77_suiveurs_dialogues` : tutoiement `follower_messages.h`
- `82b_usine_combat_echange` : `Pokémon à louer`, `Choisis un Pokémon à échanger / recevoir.`
- `84c_dojo_ruinemanic_calque` : `Ruinemaniac`, `calque`, `vs`
- `l2_phoebe` / `l5_champion` : `Ténèbres`, `Clémenti-Ville`, `Go! {Pokémon}!`

## 3. 12 nouvelles scènes (`outils/regression_fr.py`)

```bash
python3 tests-mgba-critique/outils/regression_fr.py all
```

Génère automatiquement **4 planches contact** dans `$MGBA_WORK` (par défaut `/home/user/work`) :

| Planche contact | Scènes incluses | Points clés vérifiés |
|---|---|---|
| `planche_ui.png` | `t01_naming_screen`, `t03_summary_and_bag_sort`, `t08_slot_machine` | Clavier `3+4+1` (`-`, `'`), Résumé (`PV/ATQ/DÉF/AtS/DéS/VIT`, `N.`), Sac (`Type`, `BoîtePokébloc`, `Multi Exp`, `Co. Tréfonds`, `Défense +`), Casino (`CRÉDIT`, `GAINS`, `FIN`, `RETOUR`) |
| `planche_pokenav.png` | `t06_pokenav_full` | 23 planches PokéNav (`MENU PRINC.`, `CARTE HOENN`, `VUE GLOB.`, `VUE ZOOM`, légende ville, `ÉQUIPE`, `RECHERCHE`, `SANG-FROID`..`ROBUSTESSE`, `RUBANS`, `RETOUR`, Match Call) |
| `planche_combat.png` | `t02_battle_status_and_moveinfo`, `t09_tm_shop_and_ability_multitype`, `t12_contest_turn` | Pastilles statut combat (`SOM`/`GEL`/`BRU`), `PUI:`/`PRÉ:`/`PRI:`, `augmente beaucoup!`, achat CT (`CT13, Laser Glace?`), `Multi-Type`, Concours (`TOUR SUIV.`) |
| `planche_pokedex_overworld.png` | `t04_pokeblock_case_and_berry_pick`, `t05_pokedex_gen89_and_hgss`, `t07_frontier_pass_and_lounge`, `t10_followers_conditional`, `t11_oldale_and_dialogues_p2` | `Pokébloc Cyan`, `Baie Oran`/`Baies Oran`, 6 descriptions Gen 8–9 + `≤ 224 px` + `ZONE INCONNUE`, Passe Zone (`CARTE DR.`/`NOM`/`ARGENT`/`TEMPS`), `Personnaliser`, suiveurs (`follower_helper.c`), dialogues P2 |
