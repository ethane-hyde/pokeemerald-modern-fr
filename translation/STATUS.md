# Suivi de la traduction — Modern Emerald FR

> Dernière mise à jour : **7 décembre 2026**, après le **Lot 0** (branche `fr`, base `resetes12/pokeemerald` commit `cbeb4f25`).

## Légende des statuts

- `à traduire` : fichier contenant encore des chaînes EN inédites ou modifiées.
- `traduit, à valider en jeu` : 100 % FR dans les sources et contrôles automatiques (`validate_fr.py --strict`) verts ; non encore testé visuellement sur mGBA.
- `validé en jeu` : testé visuellement sur émulateur mGBA sans troncature ni débordement.
- `ignoré (choix projet)` : laissé volontairement en anglais (Debug / OT Wonder Trade).

## Comment les chiffres sont mesurés

- **Reste à traduire (structurel)** : chaîne identique au texte anglais de Modern Emerald (`master`) et absente, même à la casse près, de l'Émeraude FR officielle (`qigast/pokeemeraude`). Pour `data/`, l'unité est le label ; pour `src/`, la ligne de chaîne.
- **Détecteur d'anglais** : `python3 tools/fr_translation/validate_fr.py --english` repère les chaînes qui *se lisent* en anglais (mots-outils). Il rate les libellés courts de menus (`GAMEMODE`), d'où la mesure structurelle ci-dessus. Au Lot 0 : **1 064 chaînes**. La CI échoue si ce nombre augmente (`--english-max`).

---

## Synthèse globale par phase

| Phase | Contenu | Statut |
|---|---|---|
| **Phase 1 — Socle Repo & CI** | Branches `master` + `fr`, workflow `.github/workflows/build.yml` (`make modern`), `make tools` | `terminé` |
| **Phase 2 — Socle technique FR** | `GAME_LANGUAGE (LANGUAGE_FRENCH)`, fix `region_map_sections.json.txt`, `charmap.txt`, `validate_fr.py`, dossier `translation/` | `terminé` |
| **Phase 3 — Import vanille FR** | Tous les textes que Modern Emerald a gardés de l'Émeraude d'origine (voir Lot 0) | `traduit, à valider en jeu` |
| **Phase 4 — Données Pokémon FR** | Espèces, capacités, talents, natures, types, classes de Dresseurs, objets, Pokédex, carte de Hoenn | `traduit, à valider en jeu` |
| **Phase 5 — Delta inédit Modern Emerald** | ~1 200 lignes `src/` + 457 labels `data/` (Lots 1 à 4) | `à traduire` |
| **Phase 6 — Graphismes & Playtest** | Badges de types FR + `FÉE`, écran titre, playtest mGBA, patch `.bps` (Lot 5) | `à traduire` |

---

## Lot 0 — Remise à plat (terminé)

Le premier import (depuis `simsor/pokeemerald-fr`) n'avait pris que ce que simsor avait traduit : **environ la moitié des dialogues vanille étaient restés en anglais**, et ces textes anglais avaient été passés en majuscules (`Pokémon` → `POKéMON`). Le Lot 0 corrige cela :

| Étape | Résultat |
|---|---|
| Nouvelle source vanille : `qigast/pokeemeraude` (reproduit la ROM FR officielle) | voir `SOURCES.md` |
| Dialogues `data/**/*.inc` importés (labels dont le texte ME = texte vanille) | **4 342 labels** |
| Chaînes `src/` nommées importées (UI, Match Call, Union Room, mots Easy Chat…) | **1 828 chaînes** |
| Décorations, concours, Mont Dresseur, Tente de Combat (import par position) | **663 chaînes** |
| Noms de Dresseurs (`trainers.h`) et de la Zone de Combat (`battle_frontier_trainers.h`) | **614 + 211 noms** |
| Textes anglais remis dans la casse de Modern Emerald en attendant leur traduction | **259 chaînes** |
| Conversion des majuscules 3G en casse mixte (`POKéMON` → `Pokémon`, `BOURG-EN-VOL` → `Bourg-en-Vol`, `ARENE` → `Arène`) | **~13 500 occurrences** ; acronymes (`PC`, `PV`, `CT`, `K.O.`) conservés ; lignes volontairement en majuscules (quiz Mécapoupée) conservées |
| Accents rendus aux capitales (`Echanger` → `Échanger`, `A bientôt` → `À bientôt`) | ~350 corrections |
| `validate_fr.py --english` + plafond en CI | ajouté |

Points à surveiller au playtest : la conversion de casse est automatique (dictionnaire du projet, puis accents relevés dans le texte FR et une liste de mots français). Les cas ambigus probables sont les noms communs en tête de phrase et les rares mots en majuscules voulues hors du quiz Mécapoupée.

---

## Détail des fichiers déjà traduits (Phases 3–4)

| Fichier / Ensemble | Périmètre | Statut |
|---|---|---|
| `src/data/text/species_names.h` | Espèces (casse mixte + 3 abréviations) | `traduit, à valider en jeu` |
| `src/data/text/move_names.h` / `move_descriptions.h` | Capacités et descriptions | `traduit, à valider en jeu` |
| `src/data/text/abilities.h` | Talents + descriptions | `traduit, à valider en jeu` |
| `src/data/text/nature_names.h` | 25 natures | `traduit, à valider en jeu` |
| `src/battle_main.c` (`gTypeNames`) | 19 types dont `Fée` | `traduit, à valider en jeu` |
| `src/data/text/trainer_class_names.h` | Classes de Dresseurs | `traduit, à valider en jeu` |
| `src/data/items.h` / `item_descriptions.h` | Objets + descriptions | `traduit, à valider en jeu` |
| `src/data/pokemon/pokedex_entries.h` / `pokedex_text.h` | Catégories et descriptions Pokédex | `traduit, à valider en jeu` |
| `src/data/region_map/region_map_sections.json` | Lieux Hoenn/Kanto/Sevii + 4 lieux ME | `traduit, à valider en jeu` |
| `src/data/trainers.h`, `battle_frontier_trainers.h` | Noms de Dresseurs vanille | `traduit, à valider en jeu` |
| `src/data/decoration/*.h`, `contest_opponents.h`, `trainer_hill.h`, `battle_tent.h` | Décorations, concours, Mont Dresseur | `traduit, à valider en jeu` |
| `src/data/easy_chat/*.h` | Mots Easy Chat vanille | `traduit, à valider en jeu` (l'ordre alphabétique `easy_chat_words_by_letter.h` reste celui de l'anglais) |
| `data/**/*.inc` (partie vanille) | ~7 750 labels | `traduit, à valider en jeu` |

### Fichiers volontairement laissés en anglais

| Fichier | Statut |
|---|---|
| `src/debug.c`, `src/debug_pokemon_creator.c` | `ignoré (choix projet)` |
| `src/data/text/wonder_trade_OT_names.h` | `ignoré (choix projet)` |
| `data/scripts/test.inc`, `data/scripts/debug.inc` | `ignoré (choix projet)` |

---

## Plan des lots restants (Phases 5 & 6)

Ordre conseillé : **Lot 2 → Lot 1 → Lot 3 → Lot 4 → Lot 5**, avec un **premier test mGBA dès la fin du Lot 2** (menus de début de partie, colonnes étroites).

### Lot 1 — Combat, UI globale & écrans système (`src/`, ~420 lignes)

| Fichier | Lignes restantes | Statut |
|---|---:|---|
| `src/strings.c` | 244 | `à traduire` |
| `src/berry.c` | 33 | `à traduire` |
| `src/battle_message.c` | 32 | `à traduire` |
| `src/sound_check_menu.c` | 21 | `à traduire` |
| `src/item_menu.c` | 16 | `à traduire` |
| `src/ui_stat_editor.c` | 13 | `à traduire` |
| `src/pokemon.c` (libellés Randomizer `TX RANDOM …`) | 12 | `à traduire` |
| `src/pokemon_size_record.c` | 12 | `à traduire` |
| `src/naming_screen.c` | 9 | `à traduire` |
| `src/main_menu.c` | 8 | `à traduire` |
| Autres (`pokemon_summary_screen.c`, `sliding_puzzle.c`, `party_menu.c`, `battle_controller_player.c`, `landmark.c`, `start_menu.c`, `item_use.c`, `wonder_trade.c`, `berry_blender.c`, `union_room.h`, `credits.h`, `decoration/description.h`) | ~30 | `à traduire` |
| Noms ajoutés par ME (`species_names.h` 11, `trainers.h` 9, `battle_frontier_trainers.h` 18, `pokedex_entries.h` 5, `move_names.h`/`abilities.h`/`trainer_class_names.h` 3) | ~46 | `à vérifier` (souvent identiques en FR) |

### Lot 2 — Menus Modern Emerald (`src/`, ~540 lignes)

| Fichier | Lignes restantes | Statut |
|---|---:|---|
| `src/tx_rac_menu.c` | 277 | `à traduire` |
| `src/options_plus_menu.c` | 137 | `à traduire` |
| `src/tx_rac_viewer.c` | 125 | `à traduire` |

### Lot 3 — Pokémon suiveurs (`src/`, 186 lignes)

| Fichier | Lignes restantes | Statut |
|---|---:|---|
| `src/data/text/follower_messages.h` | 138 | `à traduire` |
| `src/follower_helper.c` | 48 | `à traduire` |

### Lot 4 — Dialogues et scripts inédits/modifiés (`data/**/*.inc`, 457 labels)

131 labels vanille modifiés par Modern Emerald et 326 labels nouveaux, répartis sur 107 fichiers.

| Fichier | Labels restants | Statut |
|---|---:|---|
| `data/maps/BattleFrontier_Lounge9/scripts.inc` | 69 | `à traduire` |
| `data/text/contest_strings.inc` | 32 | `à traduire` |
| `data/text/match_call.inc` | 32 | `à traduire` |
| `data/maps/BattleFrontier_PokemonCenter_1F/scripts.inc` | 20 | `à traduire` |
| `data/text/apprentice.inc` | 14 | `à traduire` |
| `data/maps/BattleFrontier_ExchangeServiceCorner/scripts.inc` | 13 | `à traduire` |
| `data/maps/PetalburgWoods/scripts.inc` | 12 | `à traduire` |
| `data/maps/OldaleTown_PokemonCenter_3F/scripts.inc` | 9 | `à traduire` |
| `data/scripts/change_deoxys_form.inc` | 9 | `à traduire` |
| `data/maps/EverGrandeCity_SidneysRoom/scripts.inc` | 7 | `à traduire` |
| `data/text/birch_speech.inc` | 7 | `à traduire` |
| Autres cartes & scripts (96 fichiers, 1 à 6 labels chacun) | 233 | `à traduire` |

Pour un label vanille modifié par ME, partir du texte FR officiel (`qigast/pokeemeraude`, même label) et n'adapter que la partie changée.

### Lot 5 (Phase 6) — Graphismes FR, compilation finale & playtest mGBA

| Élément | Détail | Statut |
|---|---|---|
| `graphics/types/*.png` (badges vanilles + concours) | Importer les versions FR | `à traduire` |
| `graphics/types/fairy.png` | Créer le badge **`FÉE`** (palette et dimensions GBA) | `à traduire` |
| `graphics/battle_interface/move_type_icons_battle.png` | Mettre à jour la planche de badges combat | `à traduire` |
| Écran titre (`emerald_version.png`, `press_start.png`) | Vérifier / localiser en FR | `à traduire` |
| `src/data/easy_chat/easy_chat_words_by_letter.h` | Retrier l'index alphabétique sur les mots FR | `à faire` |
| Compilation `make modern` & patch `.bps` | Build CI vert et playtest complet sur mGBA | `à faire` |
