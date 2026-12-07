# Test des passages critiques — rapport (7 décembre 2026)

ROM de test : `origin/fr` @ `d1198c91` + harnais local `outils/harnais-rom.patch` (non poussé dans `fr`), `make modern`.
mGBA 0.10.3 (libmgba + bindings Python, patch `outils/mgba-0.10.3.patch` pour éviter un crash à la sauvegarde en jeu).
Méthode : sauvegarde de base créée par script (Debug « Cheat Start » + flags/vars + équipe), puis téléportation juste avant chaque scène.
Captures : `captures/` (planches de captures). Les défauts déjà listés dans `../complet/RAPPORT.md` (A1 à C) ne sont pas recomptés.

## État d'avancement

| Bloc | État |
|---|---|
| 1. Histoire | ✓ Complet : Timmy et Papa (tutoriel de capture sauté par Modern Emerald), Norman (combat + badge), Mont Chimnée (Max), Musée (Capt. Poupe), Abysses (Arthur), Atalanopolis (Groudon/Kyogre), Rayquaza, Centre Spatial (sbires Magma + **combat duo 2v2 avec Pierre Rochard contre Max et Kelvin**, capture 79) |
| 2. Ligue | ✓ Complet : Conseil 4 (Damien relu en détail, Spectra/Glacia/Aragon joués), Maître Marc, Panthéon, générique |
| 3. Zone de Combat | ✓ Complet : accueil et règles des 7 bâtiments, combats Tour/Palace/Dojo, carte adversaire et **arbre (Tableau) du Dôme** (81), **Usine complète (location + combat + échange)** (82a, 82b), **Pyramide (accueil + Sac de Combat + exploration Niv.1)** (83), **As de la Zone (Pro du Dojo Carole : intro, combat, victoire, Passe Zone)** (84a, 84b, 84c) |
| 4. Concours | ✓ Complet : concours complet (rang Normal) ; Mixeur (écran de jeu) |
| 5. Menus | ✓ Complet : PokéNav, **Carte de la région (Hoenn + zoom + Vol)** (60), Match Call, Rubans, **Carte de Dresseur recto/verso + Passe Frontière** (61), menu et **recherche Pokédex** (63), **PC (boîtes, fonds d'écran, équipe, cimetière)** (62, 73), Sac, **Super Bonbon → montée de niveau → oubli d'attaque → évolution complète (Massko)** (64, 65), **Pension et Œuf (dépôt, Hôte, obtention, résumé de l'Œuf, éclosion, surnom, retrait)** (66, 67), **Parc Safari (accueil, infos, entrée, combat Safari, capture, sortie)** (68, 69), **Base Secrète (Force Cachée, création, PC Décoration)** (70) |
| 6. Fonctions Modern Emerald | ✓ Complet : **menu des Défis en nouvelle partie (6 onglets)** (71) et **Récap des défis en cours de partie** (76), **Nuzlocke complet** (capture, surnom obligatoire, 2e capture bloquée, **Clause doublons** 74, **K.O. → cimetière PC en niveaux de gris + blocage retrait** 72, 73), **Randomizer en jeu** (rencontres sauvages Route 101 Nénupiot/Mangriff + dresseur randomisé, 76), **plafond de niveau et défis** (Super Bonbon et Exp. bloqués au plafond, Défi Centres Pokémon, Règles compétitives sans objets en combat, 75, 75a), **suiveurs** (désignation `Suivre` + 10 dialogues complets Arcko/Mewtwo, 77) |
| 7. Cas limites | ✓ Complet : nom à 7 caractères (`Maxence`) et surnoms à 10 caractères (`Dracofeu10`, `Alakazam10`) partout, **combats doubles** (Jumelles Gina & Mia + multi Pierre Rochard, 78a, 78b, 79), **argent maximal 999 999 ₽** (Carte 61, Parc Safari 68, Boutique Pokémon 80) |

## A. Bogues visibles partout

| # | Problème | Capture | Cause / piste |
|---|---|---|---|
| CA1 | **« Ah, Vitesse du Mewtwo baisse beaucoup!baisse! »**, « Ah, Attaque du Colhomard ennemi monte beaucoup!augmente! » (à chaque baisse/hausse forte de stat) | 10 | `sText_StatSharply` / `sText_StatHarshly` (`src/battle_message.c` l.305-307) traduits comme phrases complètes, mais le code les concatène devant `gText_StatRose` / `sText_StatFell`. Il faut revoir la construction (ex. « beaucoup » après le verbe) |
| CA2 | **« Ah, précision du Mewtwo baisse! »** : syntaxe cassée sur toutes les variations de stats | 10 | `sText_AttackersStatRose`, `gText_DefendersStatRose`, `sText_DefendersStatFell`, `sText_AttackersStatFell` (l.309-313). VF : « La Précision de Mewtwo baisse ! » |
| CA3 | **`{POKEBLOCK}S` / `{POKEBLOCK}` affiche le glyphe anglais « POKéBLOCKS » / « POKéBLOCK »** (« Tu veux créer des POKéBLOCKS? », menu combat Safari) | 31, 69 | ≈55 occurrences (`data/scripts/berry_blender.inc` 31, `blend_master.inc`, `lilycove_lady.inc`, `pokemon_news.inc`, `src/battle_message.c` l.1302…). Remplacer par « Pokéblocs » / « Pokébloc » |
| CA4 | **« ???????? du Onix ennemi restaure son énergie! »** : nom de la Baie Sitrus remplacé par `????????` | 20 | **Confirmé : bogue de traduction FR, absent de `master`.** Sur `master`, `ITEM_UNUSED_BERRY_1` (`src/data/items.h` l.2190 et l.7050, `gItems` et `gItems2`) s'appelle `"Sitrus Berry"` car Modern Emerald y redirige `ITEM_SITRUS_BERRY` quand `tx_Mode_New_Citrus == 0` (par défaut, `src/item.c` l.929-930). La VF l'a écrasé par `"????????"`, cassant la Baie Sitrus partout en mode Classique |
| CA5 | **Pokédex (espèce non capturée) : taille en impérial `Haut. ??'??"` et poids collé `Poids???,? kg`** | 82a | `gText_UnkHeight` (`src/strings.c` l.103) vaut `"{CLEAR_TO 0x0C}??'??”"` au lieu du métrique (`??,? m`) ; `gText_UnkWeight` (l.104) manque d'espace/tabulation après `Poids` |

## B. Textes

| # | Problème | Capture |
|---|---|---|
| CB1 | « du {Pokémon} » partout en combat (« Intimidation du Grahyèna ennemi », « Ah, esquive du Tengalice ennemi augmente! », « Succès pour Sang-Froid du Gali », « Corps Sain du Métang empêche Intimidation du Grahyèna ennemi ») : en VF « de Mewtwo » | 10, 30, 79 |
| CB2 | « l'Arène de Clémenti », « à Clémenti » (5 textes) au lieu de Clémenti-Ville (27 ailleurs) : `EverGrandeCity_ChampionsRoom` l.438, `LittlerootTown_BrendansHouse_1F` l.387, `PetalburgCity` l.763, `VerdanturfTown_WandasHouse` l.163, `DewfordTown` l.671, `src/mystery_event_msg.c` | 11 |
| CB3 | « Vous avez battu Champion Norman! », « Un combat est lancé par Conseil 4 Damien! », « Un combat est lancé par Pro du Dojo Carole! » : sans article (même famille que B7) | 02, 10, 84a |
| CB4 | « Mewtwo! Go! », « Dracofeu10 et Alakazam10! Go! » à l'envoi du Pokémon (VF : « Go ! Mewtwo ! ») | 02, 78a |
| CB5 | Dôme : « Tournoi De Combat Solo », « Dôme De Combat » (De majuscule ; l'écran Tableau affiche bien « Tournoi de Combat ») | 23, 81 |
| CB6 | Dojo : « Arbitre: Gardevoir Vs Capumain! » ; Palace : « Houhou ! Houhou !! » (espace avant !, aussi vu en Easy Chat « C'était Terrible ! ») | 22, 21, 84c |
| CB7 | Mixeur : adversaire nommé « type » en minuscule (`src/berry_blender.c` l.272) | 31 |
| CB8 | PokéNav : « De L'équipe » (L majuscule) | 40 |
| CB9 | Classe « Leader Aqua Arthur » : à comparer avec la VF officielle | 05 |
| CB10 | Discours Easy Chat des Dresseurs de la Zone : mots capitalisés (« Je Suis Soucieux Déçu Avec Mon Pok… », « C'était Terrible ! Je Suis Facilite Maison », « Je Suis Le Dresseur Mes La Décourage ») | 82b, 84c |
| CB11 | Match Call : « Prof. ᴾᴷᴹᴺ », « Ami des ᴾᴷᴹᴺ » (glyphe PKMN) au lieu de « Prof. Pokémon », « Ami des Pokémon » | 41 |
| CB12 | « Donner un surnom au Zigzaton capturé? » (article devant le nom, comme CB1) ; message Nuzlocke au vouvoiement « Vous avez déjà fait votre rencontre dans cette zone! » / « Vous avez déjà capturé ce Pokémon! » (cf. B8) | 51, 52, 74 |
| CB13 | **Recherche Pokédex : faute d'accent « Indiffèrent »** au lieu de « Indifférent » (`src/strings.c` l.163 `gText_DexSearchDontSpecify`) | 63 |
| CB14 | **Minuscules incohérentes dans les menus** : **`objet`** dans le menu Équipe (`src/strings.c` l.194 `gText_Item`), **`objets`** en en-tête de poche du Sac (l.283 `gText_ItemsPocket`), **`Do/`**, **`type/`** et **`capacités Comb.`** dans le Résumé / oubli d'attaque (l.501, 503, 517, 1815) | 60, 64, 67, 82a |
| CB15 | **Menu combat Safari : « SE RAP. » tout en majuscules** (alors que `Ball` et `Fuite` sont en casse mixte ; `src/battle_message.c` l.1302 `gText_SafariZoneMenu`) | 69 |
| CB16 | **Éclosion d'Œuf : « Voulez-vous donner un surnom au Skitty nouveau-né? »** : article devant le nom d'espèce + vouvoiement (`src/strings.c` l.1346 `gText_NicknameHatchPrompt`, même famille que CB12) | 66 |
| CB17 | **Usine de Combat : « Pokémon A Louer »** (`A` majuscule sans accent au lieu de « à louer » ; `src/strings.c` l.502 `gText_RentalPkmn`) | 82a |
| CB18 | **Classe de dresseur « Ruinemanic »** : coquille, manque le `a` (VF officielle : « Ruinemaniac » ; `src/data/text/trainer_class_names.h` l.18) | 84c |
| CB19 | **Talent Calque : « Gardevoir Calque Moiteur du… »** : `Calque` avec majuscule en milieu de phrase (`src/battle_message.c` l.284 `sText_PkmnTraced`) | 84a, 84c |
| CB20 | **Base Secrète : « Plier Bagage »** (`B` majuscule, même famille que CB5/CB8 ; `src/strings.c` l.652 `gText_PackUp`) | 70 |
| CB21 | **Glyphe `{PKMN}` / `PKMN` et vouvoiement dans les ajouts/menus** : « Que faire avec ce PKMN? » (60, 67), « Drôle d'Œuf de PKMN » (67), « ᴾᴷᴹᴺ K.O. en Nuzlocke! » (73), « Les 423 ᴾᴷᴹᴺ sont disponibles. » / « ᴾᴷᴹᴺ: 60% de l'Exp. en Difficile. » (71), « Choisir un PKMN à échanger. » (82b) ; vouvoiement dans les messages suiveurs (« Arcko vous suit joyeusement. », « Mewtwo vous suit maintenant! », « Votre Pokémon bâille bruyamment! », 77) et les messages de défis (« Désolée, mais vous jouez avec le défi Centres Pokémon! », 75) | 60, 67, 71, 73, 75, 77, 82b |

## C. Graphismes en anglais (nouveaux)

- **PokéNav entier** : POKéMON NAVIGATOR, MAIN MENU, HOENN MAP, CONDITION, SWITCH OFF, PARTY PKMN, SEARCH, CANCEL, HOENN MAP FULL VIEW / ZOOM VIEW, COOL/BEAUTY/CUTE/SMART/TOUGH, « /Lv100 » (40, 60).
- **Carte de Dresseur & Passe Zone** : bandeau **`TRAINER CARD`** sur la Carte de Dresseur (61) ; FRONTIER PASS, CANCEL, mini-carte TRAINER CARD/NAME/MONEY/POKéDEX/TIME (42, 61). Match Call : MATCH CALL, RIBBONS (41).
- **Boîte d'argent** (`graphics/shop/money.png`) : **`MONEY`** en boutique Pokémon et au Parc Safari (68, 80).
- **Pastilles de statut** (`graphics/interface/status_icons.png`) : **`FNT`** vu en jeu sur un Pokémon K.O. dans l'Équipe (72), ainsi que `PSN / PAR / SLP / FRZ / BRN` sur la même planche.
- **Pokédex** : menu START « BACK TO LIST / LIST TOP / LIST BOTTOM / CLOSE POKéDEX », SEEN/OWN/HOENN/NATIONAL, START MENU / SELECT SEARCH ; recherche : SEARCH/SHIFT/CANCEL/NAME/COLOR/TYPE/ORDER/MODE/OK (43, 44, 63) ; **stats de base Modern Emerald `HP / AT / DE / SA / SD / SP`** (63).
- **PC** : PKMN DATA, PARTY POKéMON, CLOSE BOX (45, 62), bouton **`CANCEL`** en bas de la liste de l'équipe (62), niveau **`Lv`** (62, 73 ; aussi dans le Résumé « rencontré au Lv20 », 67, et les barres de combat).
- **Zone de Combat & Concours** : bouton **`CANCEL`** sur l'arbre du Dôme (81) ; NORMAL RANK / COOL CONTEST, APPLAUSE (30) ; Usine : onglets INFO/AREA/STATS/EVO/CRY/SIZE (69, 82a) et barre `STATS START L EVS R IVS` dans le Résumé Modern Emerald (82b).
- **Générique** : titres en anglais (comme la VF d'origine, a priori normal).

## D. Vérifié et correct

- **Histoire & Ligue** : dialogues de Papa/Timmy, Norman (Badge Balancier, CT42 Façade), Max au Mont Chimnée, Capt. Poupe et Team Aqua au Musée, Arthur aux Abysses, **Centre Spatial 2F (dialogues Pierre/Max + combat duo 2v2 avec Pierre Rochard contre Leader Magma Max et Admin Magma Kelvin, 79)**, Conseil 4 et Marc (« Tu as combattu de façon exaspérante, mais cependant glorieuse et élégante! »), Prof. Seko après la Ligue, Panthéon (« Bienvenue au Panthéon! », fiches N°/N./N°ID), « Sauvegarde en cours… Ne pas éteindre. ».
- **Zone de Combat & Concours** : accueil et règles des 7 bâtiments, carte de l'adversaire et **Tableau du Dôme (`Tournoi de Combat`, 81)**, menus Adversaire/Tableau/Combattre/Repos/Partir, **Usine de Combat (location, combat, post-combat, écran `Échange`, 82b)**, **Pyramide de Combat (accueil, échange du Sac de Combat, exploration `Pyramide Niv.1`, 83)**, **As de la Zone Carole (Pro du Dojo : intro, combat, victoire, enregistrement sur Passe Zone, 84a, 84b)**, concours complet (annonces, jury, appels, résultats), sac de Baies du Mixeur.
- **Menus** : Carte de Hoenn et Vol (`Voler où?`, noms de villes/routes, 60), appel de M. Rochard au Match Call, Carte de Dresseur recto/verso (`Nom Maxence`, `Argent 999999₽`, `Carte de Dresseur de Maxence`, 61), textes du PC et des boîtes (déplacer/déposer/retirer/fonds d'écran, 62), Sac (poches, descriptions), montée de niveau → remplacement d'attaque (`1, 2, et… … Tadaa!`, 64) → évolution complète (`Quoi? Arcko évolue!`, `Félicitations! Votre Arcko évolue en Massko!`, 65), écran de surnom (`Surnom de Skitty?`, 66), **Pension et Œuf** (Hôtesse, Hôte, réception d'Œuf, résumé de l'Œuf, éclosion `Skitty vient de sortir de l'Œuf!`, retrait à `100₽`, 66, 67), **Parc Safari** (accueil, infos 30 Safari Balls / 500 pas, entrée 500 ₽, compteur Pas/Balls, capture Mystherbe, sortie, 68, 69), **Base Secrète** (Force Cachée, découverte caverne, création, PC Décoration / catégories / placement / retrait, 70).
- **Fonctions Modern Emerald** : **6 onglets du menu de départ** (`Mode de jeu`, `Fonctions`, `Randomizer`, `Nuzlocke`, `Difficulté`, `Défis`, 71) et **`Récap des défis`** en cours de partie (76) — mise en page propre, sans débordement ; **Nuzlocke** (capture, surnom obligatoire, blocage 2e rencontre et Clause doublons 74, transfert au cimetière PC en niveaux de gris + blocage du retrait `ᴾᴷᴹᴺ K.O. en Nuzlocke!`, 73) ; **Randomizer** actif sur rencontres sauvages (Nénupiot/Mangriff Route 101) et dresseurs (76) ; **plafond de niveau et défis** (Super Bonbon `Ça n'aura aucun effet.`, Exp. bloquée en combat, Défi Centres Pokémon `Désolée, mais vous jouez avec le défi Centres Pokémon! Bonne chance!`, `Règles compétitives! Pas d'objets en combat!`, 75, 75a) ; **suiveurs** (désignation via `Suivre` et 10 dialogues complets en français naturel, 77).
- **Cas limites** : nom de joueur à 7 caractères (`Maxence`) et surnoms à 10 caractères (`Dracofeu10`, `Alakazam10`) sans troncature ni débordement en combat double (`Grainipiot et Nénupiot sont envoyés par Jumelles Gina & Mia!`, `Que doit faire Dracofeu10?`, 78a, 78b) ; argent maximal `999999₽` affiché proprement sur la Carte de Dresseur (61), au Parc Safari (68) et en Boutique Pokémon (80).

## Artefact de test (pas un bogue a priori)

Nom du rival affiché « Ì » / « Çœ » dans la salle du Maître : la partie de test initiale n'a pas saisi de nom de rival (Cheat Start). À revérifier sur une vraie partie.

