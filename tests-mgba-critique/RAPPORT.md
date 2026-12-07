# Test des passages critiques — rapport (7 décembre 2026)

ROM de test : `origin/fr` @ `d1198c91` + harnais local `outils/harnais-rom.patch` (non poussé dans `fr`), `make modern`.
mGBA 0.10.3 (libmgba + bindings Python, patch `outils/mgba-0.10.3.patch` pour éviter un crash à la sauvegarde en jeu).
Méthode : sauvegarde de base créée par script (Debug « Cheat Start » + flags/vars + équipe), puis téléportation juste avant chaque scène.
Captures : `captures/` (planches de captures). Les défauts déjà listés dans `../complet/RAPPORT.md` (A1 à C) ne sont pas recomptés.

## État d'avancement

| Bloc | État |
|---|---|
| 1. Histoire | ✓ Timmy et Papa (le tutoriel de capture est sauté par Modern Emerald), Norman (combat + badge), Mont Chimnée (Max), Musée (Capt. Poupe), Abysses (Arthur), Atalanopolis (Groudon/Kyogre), Rayquaza, Centre Spatial (sbires Magma ; combat duo avec Pierre Rochard non atteint) |
| 2. Ligue | ✓ Conseil 4 (Damien relu en détail, Spectra/Glacia/Aragon joués), Maître Marc, Panthéon, générique |
| 3. Zone de Combat | ✓ accueil et règles des 7 bâtiments, combats Tour/Palace/Dojo, carte adversaire du Dôme, écran de location de l'Usine. Non atteints : arbre du Dôme, suite de l'Usine, Pyramide (sac), As de la Zone |
| 4. Concours | ✓ concours complet (rang Normal) ; Mixeur (écran de jeu) |
| 5. Menus | ✓ PokéNav, Match Call, Rubans, Passe Frontière / Carte de Dresseur, menu et recherche du Pokédex, PC (boîtes), Sac, Super Bonbon → évolution → oubli d'attaque. Non faits : Pension/Œuf, Safari, Base Secrète |
| 6. Fonctions Modern Emerald | ✓ menu des Défis en cours de partie, Nuzlocke (capture, surnom obligatoire, 2e capture bloquée sur la route), suiveur visible. Non vérifiés : message de Pokémon mort, Randomizer en jeu (aucune rencontre sauvage dans les herbes avec mon équipe), plafond de niveau |
| 7. Cas limites | ✓ nom de 7 caractères et surnom de 10 caractères partout, argent 999 999 ₽ (Carte). Non fait : combat double |

## A. Bogues visibles partout

| # | Problème | Capture | Cause / piste |
|---|---|---|---|
| CA1 | **« Ah, Vitesse du Mewtwo baisse beaucoup!baisse! »**, « Ah, Attaque du Colhomard ennemi monte beaucoup!augmente! » (à chaque baisse/hausse forte de stat) | 10 | `sText_StatSharply` / `sText_StatHarshly` (`src/battle_message.c` l.305-307) traduits comme phrases complètes, mais le code les concatène devant `gText_StatRose` / `sText_StatFell`. Il faut revoir la construction (ex. « beaucoup » après le verbe) |
| CA2 | **« Ah, précision du Mewtwo baisse! »** : syntaxe cassée sur toutes les variations de stats | 10 | `sText_AttackersStatRose`, `gText_DefendersStatRose`, `sText_DefendersStatFell`, `sText_AttackersStatFell` (l.309-313). VF : « La Précision de Mewtwo baisse ! » |
| CA3 | **`{POKEBLOCK}S` affiche le glyphe anglais « POKéBLOCKS »** (« Tu veux créer des POKéBLOCKS? ») | 31 | ≈55 occurrences (`data/scripts/berry_blender.inc` 31, `blend_master.inc`, `lilycove_lady.inc`, `pokemon_news.inc`…). Remplacer par « Pokéblocs » |
| CA4 | **Zone de Combat : « ???????? du Onix ennemi restaure son énergie! »** : nom de l'objet tenu (Restes ?) remplacé par ???????? | 20 | À comparer avec `master` (peut venir de Modern Emerald) |

## B. Textes

| # | Problème | Capture |
|---|---|---|
| CB1 | « du {Pokémon} » partout en combat (« Intimidation du Grahyèna ennemi », « Ah, esquive du Tengalice ennemi augmente! », « Succès pour Sang-Froid du Gali ») : en VF « de Mewtwo » | 10, 30 |
| CB2 | « l'Arène de Clémenti », « à Clémenti » (5 textes) au lieu de Clémenti-Ville (27 ailleurs) : `EverGrandeCity_ChampionsRoom` l.438, `LittlerootTown_BrendansHouse_1F` l.387, `PetalburgCity` l.763, `VerdanturfTown_WandasHouse` l.163, `DewfordTown` l.671, `src/mystery_event_msg.c` | 11 |
| CB3 | « Vous avez battu Champion Norman! », « Un combat est lancé par Conseil 4 Damien! » : sans article (même famille que B7) | 02, 10 |
| CB4 | « Mewtwo! Go! » à l'envoi du Pokémon (VF : « Go ! Mewtwo ! ») | 02 |
| CB5 | Dôme : « Tournoi De Combat Solo », « Dôme De Combat » (De majuscule) | 23 |
| CB6 | Dojo : « Arbitre: Gardevoir Vs Capumain! » ; Palace : « Houhou ! Houhou !! » (seul texte avec espace avant !) | 22, 21 |
| CB7 | Mixeur : adversaire nommé « type » en minuscule (`src/berry_blender.c` l.272) | 31 |
| CB8 | PokéNav : « De L'équipe » (L majuscule) | 40 |
| CB9 | Classe « Leader Aqua Arthur » : à comparer avec la VF officielle | 05 |
| CB11 | Match Call : « Prof. ᴾᴷᴹᴺ », « Ami des ᴾᴷᴹᴺ » (glyphe PKMN) au lieu de « Prof. Pokémon », « Ami des Pokémon » | 41 |
| CB12 | « Donner un surnom au Zigzaton capturé? » (article devant le nom, comme CB1) ; message Nuzlocke au vouvoiement « Vous avez déjà fait votre rencontre dans cette zone! » (cf. B8) | 51, 52 |
| CB10 | Discours Easy Chat des Dresseurs de la Zone : mots capitalisés (« Je Suis Soucieux Déçu Avec Mon Pok… ») | — |

## C. Graphismes en anglais (nouveaux)

PokéNav entier : POKéMON NAVIGATOR, MAIN MENU, HOENN MAP, CONDITION, SWITCH OFF, PARTY PKMN, SEARCH, CANCEL, HOENN MAP FULL VIEW, COOL/BEAUTY/CUTE/SMART/TOUGH, « /Lv100 » (40).
Passe Frontière : FRONTIER PASS, CANCEL, mini-carte TRAINER CARD/NAME/MONEY/POKéDEX/TIME (42). Match Call : MATCH CALL, RIBBONS (41).
Pokédex : menu START « BACK TO LIST / LIST TOP / LIST BOTTOM / CLOSE POKéDEX », SEEN/OWN/HOENN/NATIONAL, START MENU / SELECT SEARCH ;
recherche : SEARCH/SHIFT/CANCEL/NAME/COLOR/TYPE/ORDER/MODE/OK (43, 44). PC : PKMN DATA, PARTY POKéMON, CLOSE BOX (45).
Concours : NORMAL RANK / COOL CONTEST, APPLAUSE (30). Usine : onglets INFO/AREA/… et AREA UNKNOWN dans le résumé de location (déjà connu côté Pokédex).
Générique : titres en anglais (comme la VF d'origine, a priori normal).

## D. Vérifié et correct

Dialogues de Papa/Timmy, Norman (remise du Badge Balancier, CT42 Façade), Max au Mont Chimnée, Capt. Poupe et Team Aqua au Musée,
Arthur aux Abysses, Conseil 4 et Marc (« Tu as combattu de façon exaspérante, mais cependant glorieuse et élégante! »), scène de
Prof. Seko après la Ligue, Panthéon (« Bienvenue au Panthéon! », fiches N°/N./N°ID), « Sauvegarde en cours… Ne pas éteindre. »,
accueil et règles des 7 bâtiments de la Zone, carte de l'adversaire du Dôme, menus Adversaire/Tableau/Combattre/Repos/Partir,
concours complet (annonces, jury, appels, résultats), sac de Baies du Mixeur, appel de M. Rochard au Match Call,
textes du PC et des boîtes, Sac (poches, descriptions), « 1, 2, et… … Tadaa! », « Quoi? Arcko évolue! », montée de niveau et
remplacement d'attaque, écran de surnom (A2 corrigé : « Surnom de Zigzaton? »), transfert au PC, menu des Défis en cours de partie.

## Artefact de test (pas un bogue a priori)

Nom du rival affiché « Ì » / « Çœ » dans la salle du Maître : ma partie de test n'a pas saisi de nom de rival (Cheat Start). À revérifier sur une vraie partie.
