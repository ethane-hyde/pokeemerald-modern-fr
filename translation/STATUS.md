# Suivi de la traduction — Modern Emerald FR

> Dernière mise à jour : **7 décembre 2026** (branche `fr`, base `resetes12/pokeemerald` commit `cbeb4f25`).
> Tous les compteurs ci-dessous sont vérifiés directement par `tools/fr_translation/validate_fr.py --strict --audit-en --check-caps`.

## Légende des statuts

- `à traduire` : fichier contenant encore des chaînes EN inédites ou modifiées.
- `traduit, à valider en jeu` : 100 % FR dans les sources, casse mixte cohérente et contrôles automatiques verts ; non encore testé visuellement sur mGBA.
- `validé en jeu` : testé visuellement sur émulateur mGBA sans troncature ni débordement.
- `ignoré (choix projet)` : laissé volontairement en anglais (Debug / OT Wonder Trade / crédits techniques).

---

## Synthèse globale par phase

| Phase | Contenu | Statut |
|---|---|---|
| **Phase 1 — Socle Repo & CI** | Branches `master` + `fr`, workflow `.github/workflows/build.yml` (`make modern`, CI verte), `make tools` | `terminé` |
| **Phase 2 — Socle technique FR** | `GAME_LANGUAGE (LANGUAGE_FRENCH)`, fix `region_map_sections.json.txt`, `charmap.txt`, `validate_fr.py` (charmap + buffers + largeurs px + `--audit-en` + `--check-caps`), `decapitalize_fr.py`, dossier `translation/` | `terminé` |
| **Phase 3 — Import vanille FR (casse mixte)** | Import complet depuis `kleeenexfeu/pokeemerald-french` (rejet de tout texte EN + normalisation casse mixte) : **7 679** dialogues `data/` (361 fichiers) + **4 059** chaînes `src/` (53 fichiers) + **1 485** noms (Dresseurs, Zone de Combat, Tente, Concours, Baies, Décorations) | `traduit, à valider en jeu` |
| **Phase 4 — Données Pokémon FR** | Espèces (462), capacités (375 + desc.), talents (81 + desc.), natures (25), types (19), classes Dresseurs (Meneurs de Zone vérifiés VF), objets + desc., Pokédex (435), carte Hoenn + 4 lieux ME | `traduit, à valider en jeu` |
| **Phase 5 — Delta inédit Modern Emerald** | Chaînes inédites/modifiées `src/` (Lots 1 à 3) + **591** labels `data/` (Lot 4, mesurés par `--audit-en`) | `à traduire` (Lots 2 et 4 traduits, à valider en jeu) |
| **Phase 6 — Graphismes & Playtest** | 23 badges types/concours FR + badge `FÉE`, écran titre, compilation finale, playtest mGBA & patch `.bps` (Lot 5) | `à traduire` |

---

## Contrôle qualité automatique actuel (`validate_fr.py`)

- **Charmap, macros & buffers C (`--strict`)** : **0 erreur**
- **Incohérences MAJUSCULES 3G (`--check-caps`)** : **18 occurrences** restantes, toutes dans des fichiers du Lot 1 (`pokemon.c`, `strings.c`, `wonder_trade.c`, `dodrio_berry_picking.c`) ; **0** dans les menus du Lot 2 et les dialogues `data/` du Lot 4
- **Chaînes anglaises restantes détectées (`--audit-en`)** : **156** multi-mots (`156` dans `src/`, `0` dans `data/`, hors fichiers ignorés) — plafond CI abaissé à `--max-en 156` après le Lot 4

---

## Détail des fichiers déjà traduits (Phases 3–4)

| Fichier / Ensemble | Périmètre | Statut |
|---|---|---|
| `src/data/text/species_names.h` | 462 espèces (casse mixte + 3 abréviations) | `traduit, à valider en jeu` |
| `src/data/text/move_names.h` | 375 capacités (casse mixte + 4 abréviations) | `traduit, à valider en jeu` |
| `src/data/text/move_descriptions.h` | 375 descriptions de capacités (casse mixte) | `traduit, à valider en jeu` |
| `src/data/text/abilities.h` | 81 talents + descriptions (casse mixte) | `traduit, à valider en jeu` |
| `src/data/text/nature_names.h` | 25 natures officielles | `traduit, à valider en jeu` |
| `src/battle_main.c` (`gTypeNames`) | 19 types dont `Fée` | `traduit, à valider en jeu` |
| `src/data/text/trainer_class_names.h` | Classes de Dresseurs (incl. 7 Meneurs de Zone officiels) | `traduit, à valider en jeu` |
| `src/data/trainers.h` | 819 noms de Dresseurs FR (casse mixte, `{RIVAL}` préservé) | `traduit, à valider en jeu` |
| `src/data/battle_frontier/battle_frontier_trainers.h` & `battle_tent.h` | 390 noms de Dresseurs Zone/Tente FR | `traduit, à valider en jeu` |
| `src/data/contest_opponents.h` | 104 Dresseurs + surnoms Concours FR | `traduit, à valider en jeu` |
| `src/berry.c` | 43 noms de Baies + descriptions FR (casse mixte) | `traduit, à valider en jeu` |
| `src/data/decoration/header.h` & `description.h` | 121 noms & descriptions de décorations FR | `traduit, à valider en jeu` |
| `src/data/items.h` | Objets (tables Classic & Modern) | `traduit, à valider en jeu` |
| `src/data/text/item_descriptions.h` | Descriptions de tous les objets (+31 ME, casse mixte) | `traduit, à valider en jeu` |
| `src/data/pokemon/pokedex_entries.h` & `pokedex_text.h` | 435 catégories & descriptions Pokédex (casse mixte) | `traduit, à valider en jeu` |
| `src/data/region_map/region_map_sections.json` (+ `.h`) | Tous les lieux Hoenn/Kanto/Sevii + 4 lieux ME | `traduit, à valider en jeu` |
| `data/**/*.inc` + `data/event_scripts.s` (partie vanille) | 7 679 labels officiels FR depuis `kleeenexfeu` (casse mixte) | `traduit, à valider en jeu` |
| `src/**/*` (partie vanille) | 4 059 chaînes `const u8` depuis `kleeenexfeu` (casse mixte) | `traduit, à valider en jeu` |

### Fichiers volontairement laissés en anglais

| Fichier | Statut |
|---|---|
| `src/debug.c` | `ignoré (choix projet)` |
| `src/debug_pokemon_creator.c` | `ignoré (choix projet)` |
| `src/data/text/wonder_trade_OT_names.h` | `ignoré (choix projet)` |
| `data/scripts/test.inc` | `ignoré (choix projet)` |
| `data/scripts/debug.inc` | `ignoré (choix projet)` |
| `src/data/credits.h` | `ignoré (choix projet)` |

---

## Plan des lots restants (Phases 5 & 6)

### Lot 1 — Combat, UI globale & écrans système (`src/`)

| Fichier | Périmètre restant | Statut |
|---|---|---|
| `src/battle_message.c` | Chaînes combat ME + grammaire FR | `à traduire` |
| `src/strings.c` | Chaînes UI globales ME, Stat Editor, tri du sac | `à traduire` |
| `src/sound_check_menu.c` | Menu Test sonore | `à traduire` |
| `src/pokemon_summary_screen.c` | Ajouts écran Résumé (EV/IV, split, etc.) | `à traduire` |
| `src/pokemon_size_record.c` | Mesures / records | `à traduire` |
| `src/ui_stat_editor.c` | Éditeur de Stats | `à traduire` |
| `src/item_menu.c` | Tri du Sac et ajouts ME | `à traduire` |
| `src/main_menu.c` | Écran titre / Nouvelle partie / options ME | `à traduire` |
| `src/sliding_puzzle.c` | Puzzle | `à traduire` |
| `src/pokedex_plus_hgss.c` | Ajouts Pokédex moderne | `à traduire` |
| Petits fichiers UI (`union_room.h`, `party_menu.c`, `pokenav_*.c`, `trade.h`, `item_use.c`, `naming_screen.c`, `start_menu.c`, etc.) | Chaînes restantes | `à traduire` |

### Lot 2 — Menus Modern Emerald (`src/`)

| Fichier | Chaînes totales du fichier | Statut |
|---|---:|---|
| `src/options_plus_menu.c` | 145 | `traduit, à valider en jeu` |
| `src/tx_rac_menu.c` | 303 | `traduit, à valider en jeu` |
| `src/tx_rac_viewer.c` | 151 | `traduit, à valider en jeu` |
| `src/strings.c` (bloc options, bloc `gText_Option*` / `gText_TextSpeed*`) | 20 chaînes `gText_*` affichées dans le menu Options (vitesse du texte, Oui/Non, Choix/Défini, Facile/Difficile…) | `traduit, à valider en jeu` (le reste de `strings.c` reste dans le Lot 1) |

Points à vérifier en priorité sur mGBA (colonnes de choix les plus serrées) : `Facile / Normal / Diff.` (Options › Difficulté et Nuzlocke), `Classique / Moderne` (Mode de jeu), `Cimetière / Libérer` (Nuzlocke › K.O.), `Progr. / Diff. / Extr.` (EV Dresseurs), et la police RFVF sur les descriptions de 197–200 px. Abréviations retenues : voir [GLOSSARY.md §6](GLOSSARY.md).

### Lot 3 — Pokémon suiveurs (`src/`)

| Fichier | Chaînes totales du fichier | Statut |
|---|---:|---|
| `src/data/text/follower_messages.h` | 138 | `à traduire` |
| `src/follower_helper.c` | 48 | `à traduire` |

### Lot 4 — Dialogues et scripts restants (`data/`, 591 labels mesurés par `--audit-en`)

Les 591 labels ont été traduits (0 restant dans `data/` selon `--audit-en`). Les dialogues vanilles encore en anglais (Match Call des Champions d'Arène, notes d'Annette, etc.) reprennent le texte officiel d'*Émeraude FR* (`kleeenexfeu/pokeemerald-french`) ; les textes propres à *Modern Emerald* sont traduits à la main.

| Fichier / ensemble | Labels traduits | Statut |
|---|---:|---|
| `data/text/birch_speech.inc` (difficulté, défis, présentation) | 8 | `traduit, à valider en jeu` |
| `data/maps/LittlerootTown*` (rencontre du rival, Boîte Tenues, Labo) | 19 | `traduit, à valider en jeu` |
| `data/maps/BattleFrontier_Lounge9/scripts.inc` (Arène d'Hyper Training) | 68 | `traduit, à valider en jeu` |
| `data/text/match_call.inc` | 33 | `traduit, à valider en jeu` |
| Zone de Combat (halls, Tour, Usine, Dôme, Palace, Dojo, Reptile, Pyramide, comptoir d'échange, désactivation des défis) | ~150 | `traduit, à valider en jeu` |
| Autres cartes & scripts `data/` (Échange Miracle, Auto-Échange, évènements légendaires, indices d'évolution, revanches du Conseil 4, Concours…) | ~310 | `traduit, à valider en jeu` |

Choix à signaler :
- Les niveaux de la Zone de Combat (`Level 50` / `Open Level`, renommés `Normal` / `Hard` par *Modern Emerald*) deviennent **Normal / Difficile** dans les dialogues, comme `Difficile` dans les menus du Lot 2. Les Tentes de Combat gardent `niveau 50 / niveau libre` comme dans *Émeraude FR*.
- Les panneaux de route (`Route 110 ← Route 103`) sont identiques en français : `validate_fr.py --audit-en` ne les compte plus.

### Lot 5 (Phase 6) — Graphismes FR, compilation finale & playtest mGBA

| Élément | Détail | Statut |
|---|---|---|
| `graphics/types/*.png` (22 badges vanilles + concours) | Importer versions FR (`kleeenexfeu/pokeemerald-french`) | `à traduire` |
| `graphics/types/fairy.png` | Créer le badge **`FÉE`** (palette et dimensions GBA) | `à traduire` |
| `graphics/battle_interface/move_type_icons_battle.png` | Mettre à jour la planche de badges combat | `à traduire` |
| Écran titre (`emerald_version.png`, `press_start.png`) | Vérifier / localiser en FR | `à traduire` |
| Validation finale (`--strict --audit-en --fail-on-en --check-caps`) | 0 erreur, 0 anglais restant, 0 CAPS 3G | `à traduire` |
| Compilation `make modern` & patch `.bps` | Vérifier build CI vert et playtest complet sur mGBA | `à traduire` |
