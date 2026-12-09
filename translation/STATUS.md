# Suivi de la traduction — Modern Emerald FR

> Dernière mise à jour : **9 décembre 2026** (branche `fr`, base `resetes12/pokeemerald` commit `cbeb4f25`).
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
| **Phase 5 — Delta inédit Modern Emerald** | Chaînes inédites/modifiées `src/` (Lots 1 à 3) + **591** labels `data/` (Lot 4, mesurés par `--audit-en`) | `traduit, à valider en jeu` (Lots 1 à 4) |
| **Phase 6 — Graphismes & Playtest** | Badges types/concours FR + badge `FÉE`, écran titre, écran de nom, écran Résumé, invites Équipe/Sac, outillage patch `.bps` (Lot 5) ; reste : playtest final | `traduit, à valider en jeu` (graphismes validés en jeu) |

---

## Contrôle qualité automatique actuel (`validate_fr.py`)

- **Charmap, macros & buffers C (`--strict`)** : **0 erreur**
- **Incohérences MAJUSCULES 3G (`--check-caps`)** : **1 occurrence** restante : `ABCDEFG` du mini-jeu Dodrio (volontaire) ; **0** dans les fichiers des Lots 1 à 4
- **Chaînes anglaises restantes détectées (`--audit-en`)** : **0** (« Has Been », terme de la VF officielle de l'Easy Chat, est reconnu comme français) — la CI échoue désormais dès la première chaîne anglaise (`--fail-on-en`)
- **Largeurs en pixels (`--strict`)** : Pokédex <= 224 px, descriptions de talents <= 146 px, descriptions d'objets <= 103 px (fenêtre du Sac, mesurée en jeu), descriptions du Match Phone <= 74 px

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

| Fichier | Périmètre | Statut |
|---|---|---|
| `src/battle_message.c` | Chaînes combat ME, `sauvage`/`ennemi` placés **après** le nom (modif. de `HANDLE_NICKNAME_STRING_CASE` et `B_BUFF_MON_NICK_WITH_PREFIX`), cap. de type invalide, défaite/hors-jeu, Multi Exp. | `traduit, à valider en jeu` |
| `src/strings.c` | Tout le fichier (~300 chaînes) : sauvegarde, boutiques & prix (Jetons, PCo), Mémo du Résumé (nature cachée), page Stats/Évolutions/Formes du Pokédex HGSS, Multi Exp., Repousse Inf., Boîte Tenues, Nuzlocke, Monotype, Easy Chat ; MAJUSCULES 3G et accents corrigés | `traduit, à valider en jeu` |
| `src/main_menu.c` | Mise à jour de sauvegarde (5 écrans) ; fenêtre Facile/Normal/Difficile de Seko élargie de 6 à 7 tuiles | `traduit, à valider en jeu` |
| `src/naming_screen.c` | `Nom du rival?` (+ `Votre nom?` dans `strings.c`) | `traduit, à valider en jeu` |
| `src/item_menu.c` | Tri du Sac, enregistrement Select bref/long | `traduit, à valider en jeu` |
| `src/ui_stat_editor.c` | Éditeur de Stats | `traduit, à valider en jeu` |
| `src/sound_check_menu.c` | Menu Test sonore | `traduit, à valider en jeu` |
| `src/pokemon_size_record.c` | Unités de mesure | `traduit, à valider en jeu` |
| `src/data/union_room.h` | Salle Union, Tableau des Échanges, MAJUSCULES 3G | `traduit, à valider en jeu` |
| `src/sliding_puzzle.c`, `src/party_menu.c` (Aromates, changement de Ball), `src/item_use.c`, `src/mystery_event_msg.c`, `src/berry.c`, `src/landmark.c`, `src/pokemon.c` (libellés Randomizer, journal mGBA uniquement), `src/data/text/ribbon_descriptions.h` | Chaînes restantes | `traduit, à valider en jeu` |

Points à vérifier en priorité sur mGBA : `Zigzaton sauvage utilise…` et `… ennemi` en combat Dresseur ; fenêtre de difficulté de Seko ; page Stats du Pokédex (police réduite, colonnes `Capt.`, `Exp.`, `Éclosion`, groupes Œuf) ; boutons du Résumé et de l'Éditeur de Stats ; Mémo du Résumé avec nature cachée (Aromate).

### Lot 2 — Menus Modern Emerald (`src/`)

| Fichier | Chaînes totales du fichier | Statut |
|---|---:|---|
| `src/options_plus_menu.c` | 145 | `traduit, à valider en jeu` |
| `src/tx_rac_menu.c` | 303 | `traduit, à valider en jeu` |
| `src/tx_rac_viewer.c` | 151 | `traduit, à valider en jeu` |
| `src/strings.c` (bloc options, bloc `gText_Option*` / `gText_TextSpeed*`) | 20 chaînes `gText_*` affichées dans le menu Options (vitesse du texte, Oui/Non, Choix/Défini, Facile/Difficile…) | `traduit, à valider en jeu` (le reste de `strings.c` relève du Lot 1) |

Points à vérifier en priorité sur mGBA (colonnes de choix les plus serrées) : `Facile / Normal / Diff.` (Options › Difficulté et Nuzlocke), `Classique / Moderne` (Mode de jeu), `Cimetière / Libérer` (Nuzlocke › K.O.), `Progr. / Diff. / Extr.` (EV Dresseurs), et la police RFVF sur les descriptions de 197–200 px. Abréviations retenues : voir [GLOSSARY.md §6](GLOSSARY.md).

### Lot 3 — Pokémon suiveurs (`src/`)

| Fichier | Chaînes totales du fichier | Statut |
|---|---:|---|
| `src/data/text/follower_messages.h` | 138 | `traduit, à valider en jeu` |
| `src/follower_helper.c` | 48 | `traduit, à valider en jeu` |

Conventions du Lot 3 : narration au vouvoiement (`Votre Pokémon…`, `…avec vous!`) comme dans les dialogues vanilles FR ; accords au masculin (« le Pokémon ») ; aucune tournure `de {STR_VAR_1}` pour éviter les élisions impossibles (`de Arcko`). Largeurs vérifiées avec un surnom pire cas de 60 px : ligne la plus large à 199 px.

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
| `graphics/types/*.png` (18 badges types + `???` + 5 concours) | Versions FR importées de `kleeenexfeu/pokeemerald-french` (`INSECT`, `TENEBR`, `GRACE`, `ROBUS.`…) | `validé en jeu` (Résumé : `NORMAL`, `GRACE`, `ROBUS.`) |
| `graphics/types/fairy.png` | Badge **`FÉE`** créé (glyphes de `FEU`, É accentué, palette rose d'origine) | `validé en jeu` (Résumé, option *Type Fée : Moderne*) |
| `graphics/battle_interface/move_type_icons_battle.png` | Planche de combat régénérée avec les 19 libellés FR (fond bicolore d'origine conservé) | `validé en jeu` (`PLANTE`, `POISON`) |
| Écran titre (`press_start.png`) | « APPUYEZ SUR START » (tuiles FR officielles), version `v3.6.1` conservée | `validé en jeu` |
| Écran titre (`emerald_version.png`) | Logo « Modern Emerald » conservé (nom du projet) | `ignoré (choix projet)` |
| Écran de nom (`graphics/naming_screen/`) | `MAJ.` / `min.` / `autres`, `RET.` + `BOUTON B`, `OK` + `START` | `validé en jeu` |
| Écran Résumé (`graphics/summary_screen/tiles.png`, `page_info*.bin`) | `PROFIL`, `TALENT`, `MEMO DRESSEUR`, `ETAT` (œuf), `OBJET`, `RUBAN`, `CAPACITES`, `EFFET` ; `STATS`, `EXP.`, `DESCRIPTION`, `IVS`/`EVS` identiques en FR. Glyphes de la VF officielle, sans accent sur les capitales comme en 3G ; `MEMO DRESSEUR` déborde sur la tuile 233 (tilemap ajusté) | `validé en jeu` |
| Équipe (`graphics/party_menu/bg.png`) et Sac (`graphics/bag/menu.png`) | `SEL◆ORDRE` et `STA◆Trier` | `validé en jeu` |
| Pastille `HP` → `PV` (`graphics/party_menu/bg.png`, `graphics/battle_interface/hpbar.png`) | Équipe et barres de combat | `validé en jeu` |
| En-tête du PokéNav (`graphics/pokenav/header.png`, `header.bin`) | `POKéMON NAVIGATOR` → `NAVIGATEUR POKéMON` (grand titre et mention à droite de la barre d'aide), comme le dialogue de M. Rochard. Lettres d'origine, E et U dessinés dans le même style ; 56 tuiles au lieu de 53, barre d'aide décalée à la tuile 0x38. Script : `tools/fr_translation/gfx/pokenav_header_fr.py` | `validé en jeu` (scène `t06_pokenav_full` : 8 écrans, barre d'aide inchangée au pixel près) |
| Patch `.bps` | `tools/fr_translation/make_patch.sh` + `bps.py`, base = Pokémon Version Émeraude (France) officielle, SHA-1 vérifié, patch produit en local ; patch vérifié à l'octet près (`bps.py` et moteur BPS de mGBA). Voir [PATCH.md](PATCH.md) | `terminé` |
| Validation finale (`--strict --audit-en --fail-on-en --check-caps`) | 0 erreur, 0 anglais restant ; 1 faux positif CAPS (`ABCDEFG`, `dodrio_berry_picking.c`) | `terminé` (CI : `--fail-on-en`) |
| Relecture comparée à `master` et à la vanilla (EN et FR) | Objets du mode Difficile (ex-« ???????? »), Boîte Tenues (ex-Colis Chen), Vélo, descriptions alignées sur les mécaniques de Modern Emerald (Ténèbres, Acide, Mâchouille, Baie Sitrus, Pièce Rune, Cacophonie, Engrais/Brasier/Torrent/Essaim, Torche, 15 capacités « beaucoup »), Deoxys, accents et coquilles, descriptions du Sac <= 103 px | `validé en jeu` (scènes `t22` à `t28` de `tests-mgba`) |
| Playtest complet mGBA | Fait le 7 décembre 2026 sur `fr` (méthode : [PATCH.md §4](PATCH.md)) ; 7 bogues prioritaires corrigés et revérifiés à l'écran (PR #9), pastilles `HP` → `PV` (Équipe et combat). Restent les points secondaires B1-B11 et les graphismes C du rapport | `fait` |
