# Suivi de la traduction — Modern Emerald FR

> Dernière mise à jour : **7 décembre 2026** (branche `fr`, base `resetes12/pokeemerald` commit `cbeb4f25`).

## Légende des statuts

- `à traduire` : fichier contenant encore des chaînes EN inédites ou modifiées.
- `traduit, à valider en jeu` : 100 % FR dans les sources et contrôles automatiques (`validate_fr.py --strict`) verts ; non encore testé visuellement sur mGBA.
- `validé en jeu` : testé visuellement sur émulateur mGBA sans troncature ni débordement.
- `ignoré (choix projet)` : laissé volontairement en anglais (Debug / OT Wonder Trade).

---

## Synthèse globale par phase

| Phase | Contenu | Statut |
|---|---|---|
| **Phase 1 — Socle Repo & CI** | Branches `master` + `fr`, workflow `.github/workflows/build.yml` (`make modern`), `make tools` | `terminé` |
| **Phase 2 — Socle technique FR** | `GAME_LANGUAGE (LANGUAGE_FRENCH)`, fix `region_map_sections.json.txt`, `charmap.txt`, `validate_fr.py` (charmap + buffers + largeurs px), dossier `translation/` | `terminé` |
| **Phase 3 — Import vanille FR** | 7 781 chaînes `data/**/*.inc` (346 fichiers) + 4 364 chaînes `src/` (34 fichiers) | `traduit, à valider en jeu` |
| **Phase 4 — Données Pokémon FR** | Espèces (462), capacités (375 + desc.), talents (81 + desc.), natures (25), types (19), classes Dresseurs, objets + desc., Pokédex (435), carte Hoenn + 4 nouveaux lieux | `traduit, à valider en jeu` |
| **Phase 5 — Delta inédit Modern Emerald** | 1 222 chaînes `src/` + 435 labels `data/**/*.inc` (Lots 1 à 4 ci-dessous) | `à traduire` |
| **Phase 6 — Graphismes & Playtest** | 23 badges types/concours FR + badge `FÉE`, écran titre, compilation finale, playtest mGBA & patch `.bps` (Lot 5) | `à traduire` |

---

## Détail des fichiers déjà traduits (Phases 3–4)

| Fichier / Ensemble | Périmètre | Statut |
|---|---|---|
| `src/data/text/species_names.h` | 462 espèces (casse mixte + 3 abréviations) | `traduit, à valider en jeu` |
| `src/data/text/move_names.h` | 375 capacités (casse mixte + 4 abréviations) | `traduit, à valider en jeu` |
| `src/data/text/move_descriptions.h` | 375 descriptions de capacités | `traduit, à valider en jeu` |
| `src/data/text/abilities.h` | 81 talents + descriptions | `traduit, à valider en jeu` |
| `src/data/text/nature_names.h` | 25 natures officielles | `traduit, à valider en jeu` |
| `src/battle_main.c` (`gTypeNames`) | 19 types dont `Fée` | `traduit, à valider en jeu` |
| `src/data/text/trainer_class_names.h` | Classes de Dresseurs | `traduit, à valider en jeu` |
| `src/data/items.h` | Objets (tables Classic & Modern) | `traduit, à valider en jeu` |
| `src/data/text/item_descriptions.h` | Descriptions de tous les objets (+31 ME) | `traduit, à valider en jeu` |
| `src/data/pokemon/pokedex_entries.h` | 435 catégories Pokédex | `traduit, à valider en jeu` |
| `src/data/pokemon/pokedex_text.h` | 435 descriptions Pokédex | `traduit, à valider en jeu` |
| `src/data/region_map/region_map_sections.json` (+ `.h`) | Tous les lieux Hoenn/Kanto/Sevii + 4 lieux ME | `traduit, à valider en jeu` |
| `data/**/*.inc` (partie vanille) | 7 781 labels sur 346 fichiers | `traduit, à valider en jeu` |
| `src/**/*` (partie vanille) | 4 364 chaînes sur 34 fichiers | `traduit, à valider en jeu` |

### Fichiers volontairement laissés en anglais

| Fichier | Chaînes | Statut |
|---|---|---|
| `src/debug.c` | 186 | `ignoré (choix projet)` |
| `src/debug_pokemon_creator.c` | 90 | `ignoré (choix projet)` |
| `src/data/text/wonder_trade_OT_names.h` | 502 | `ignoré (choix projet)` |
| `data/scripts/test.inc` | 58 | `ignoré (choix projet)` |
| `data/scripts/debug.inc` | 10 | `ignoré (choix projet)` |

---

## Plan des lots restants (Phases 5 & 6)

### Lot 1 — Combat, UI globale & écrans système (`src/`, ~437 chaînes)

| Fichier | Chaînes restantes | Statut |
|---|---:|---|
| `src/battle_message.c` | 21 | `à traduire` |
| `src/strings.c` | 283 | `à traduire` |
| `src/sound_check_menu.c` | 21 | `à traduire` |
| `src/pokemon_summary_screen.c` | 20 | `à traduire` |
| `src/pokemon_size_record.c` | 18 | `à traduire` |
| `src/ui_stat_editor.c` | 17 | `à traduire` |
| `src/item_menu.c` | 16 | `à traduire` |
| `src/main_menu.c` | 10 | `à traduire` |
| `src/sliding_puzzle.c` | 6 | `à traduire` |
| `src/pokedex_plus_hgss.c` | 4 | `à traduire` |
| Autres petits fichiers UI (`union_room.h`, `party_menu.c`, `berry.c`, `landmark.c`, `pokenav_*.c`, `trade.h`, `item_use.c`, `naming_screen.c`, `start_menu.c`, `easy_chat_group_people.h`) | 21 | `à traduire` |

### Lot 2 — Menus Modern Emerald (`src/`, 599 chaînes)

| Fichier | Chaînes restantes | Statut |
|---|---:|---|
| `src/options_plus_menu.c` | 145 | `à traduire` |
| `src/tx_rac_menu.c` | 303 | `à traduire` |
| `src/tx_rac_viewer.c` | 151 | `à traduire` |

### Lot 3 — Pokémon suiveurs (`src/`, 186 chaînes)

| Fichier | Chaînes restantes | Statut |
|---|---:|---|
| `src/data/text/follower_messages.h` | 138 | `à traduire` |
| `src/follower_helper.c` | 48 | `à traduire` |

### Lot 4 — Dialogues et scripts inédits/modifiés (`data/**/*.inc`, 425 labels hors `debug.inc`)

Principaux fichiers concernés (106 fichiers au total) :

| Fichier | Labels restants | Statut |
|---|---:|---|
| `data/maps/BattleFrontier_Lounge9/scripts.inc` | 69 | `à traduire` |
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

### Lot 5 (Phase 6) — Graphismes FR, compilation finale & playtest mGBA

| Élément | Détail | Statut |
|---|---|---|
| `graphics/types/*.png` (22 badges vanilles + concours) | Importer versions FR (`simsor/pokeemerald-fr`) | `à traduire` |
| `graphics/types/fairy.png` | Créer le badge **`FÉE`** (palette et dimensions GBA) | `à traduire` |
| `graphics/battle_interface/move_type_icons_battle.png` | Mettre à jour la planche de badges combat | `à traduire` |
| Écran titre (`emerald_version.png`, `press_start.png`) | Vérifier / localiser en FR | `à traduire` |
| Compilation `make modern` & patch `.bps` | Vérifier build CI vert et playtest complet sur mGBA | `à traduire` |
