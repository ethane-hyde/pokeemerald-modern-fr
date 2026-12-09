# Glossaire français — Modern Emerald FR

Ce glossaire fige les choix terminologiques récurrents du projet afin d'assurer une cohérence parfaite entre les données importées (Phases 3–4) et les textes inédits traduits manuellement (Phase 5).

---

## 1. Terminologie Pokémon commune

| Anglais | Français retenu | Remarque |
|---|---|---|
| Ability | Talent | Terme moderne (remplace « Cap. Spé. ») |
| Accuracy | Précision | Statistique de combat |
| Attack | Attaque | Statistique (`Atq.` si espace réduit) |
| Bag | Sac | Nom du menu |
| Battle | Combat | Selon le contexte |
| Berry | Baie | Majuscule pour un nom d'objet |
| Box | Boîte | Boîte du PC |
| Critical hit | Coup critique | |
| Day Care | Pension | |
| Defense | Défense | Statistique (`Déf.` si espace réduit) |
| Egg | Œuf | Majuscule au terme Pokémon |
| EV / IV | EV / IV | Conservés tels quels dans les menus techniques (Stat Editor, PC) |
| Evasion | Esquive | Statistique de combat |
| Exp. Points | Pts Exp. / Exp. | |
| Fainted | K.O. / est K.O. | Adapter à la phrase et au sujet |
| Gym / Gym Leader | Arène / Champion d'Arène | |
| Held item | Objet tenu | |
| HP | PV | Abréviation officielle de « points de vie » |
| Item | Objet | |
| Level | Niveau (`Niv.`) | Utiliser `Niv.` dans les menus/tableaux |
| Move | Capacité (`Cap.`) | Attaque utilisable par un Pokémon |
| Nature | Nature | |
| Party | Équipe | Pokémon actuellement transportés |
| Poké Mart | Boutique Pokémon | |
| Pokéblock | Pokébloc / Pokéblocs | Texte brut (ne plus utiliser `{POKEBLOCK}`, qui rend le glyphe anglais `POKéBLOCK`) ; `BoîtePokébloc` dans `items.h` |
| Pokédex | Pokédex | Graphie officielle |
| Pokémon Center | Centre Pokémon | Graphie officielle |
| PokéNav | PokéNav | Graphie officielle Hoenn |
| Running Shoes | Chaussures de Sport | Nom officiel |
| Shiny | Chromatique | `Chromat.` si espace très réduit |
| Special Attack | Attaque Spéciale | `Atq. Spé.` ou `Atq.S` si espace réduit |
| Special Defense | Défense Spéciale | `Déf. Spé.` ou `Déf.S` si espace réduit |
| Speed | Vitesse | `Vit.` si espace réduit |
| Stat | Stat / Statistique | |
| TM / HM | CT / CS | |
| Trainer | Dresseur / Dresseuse | Accorder si le genre est connu |
| Wild Pokémon | Pokémon sauvage | |

---

## 2. Commandes et interfaces communes

| Anglais | Français retenu | Remarque |
|---|---|---|
| Back | Retour | |
| Cancel | Annuler | |
| Confirm | Confirmer | |
| Default | Défaut / Par défaut | |
| Disabled / Off | Non / Désactivé | Selon la largeur de la colonne |
| Down | Bas | |
| Enabled / On | Oui / Activé | Selon la largeur de la colonne |
| Exit / Quit | Quitter | |
| Info / Help | Infos / Aide | |
| Next | Suivant | |
| Page | Page | |
| Previous | Précédent | |
| Reset | Réinit. / Réinitialiser | |
| Save | Sauvegarder | |
| Select / Pick | Choisir / Sélectionner | Selon l'espace disponible |
| Sort | Trier | |
| Up | Haut | |

---

## 3. Personnages, factions et lieux de Hoenn (Émeraude FR)

### Personnages clés

| Anglais | Français officiel | Rôle |
|---|---|---|
| Prof. Birch | Prof. Seko | Professeur Pokémon de Bourg-en-Vol |
| May | Flora | Rivale / Héroïne (`{RIVAL}` quand dynamique) |
| Brendan | Brice | Rival / Héros (`{RIVAL}` quand dynamique) |
| Wally | Timmy | Rival de Clémenti-Ville |
| Norman | Norman | Père / Champion de Clémenti-Ville |
| Roxanne | Roxanne | Championne de Mérouville |
| Brawly | Bastien | Champion de Village Myokara |
| Wattson | Voltère | Champion de Lavandia |
| Flannery | Adriane | Championne de Vermilava |
| Winona | Alizée | Championne de Cimetronelle |
| Tate & Liza | Lévy & Tatia | Champions d'Algatia |
| Juan | Juan | Champion d'Atalanopolis |
| Sidney | Damien | Conseil 4 (Ténèbres) |
| Phoebe | Spectra | Conseil 4 (Spectre) |
| Glacia | Glacia | Conseil 4 (Glace) |
| Drake | Aragon | Conseil 4 (Dragon) |
| Wallace | Marc | Maître de la Ligue |
| Steven Stone | Pierre Rochard | Ancien Maître (Site Météore) |
| Archie | Arthur | Leader de la Team Aqua |
| Maxie | Max | Leader de la Team Magma |
| Scott | Scott | Fondateur de la Zone de Combat |
| Lanette | Annette | Gestionnaire du PC de Hoenn |
| Mr. Briney | M. Marco | Marin de la Route 104 |
| Capt. Stern | Capt. Poupe | Chantier naval de Poivressel |
| Gabby & Ty | Inès & Guy | Journalistes télé |

### Zone de Combat & Meneurs de Zone

*(Recoupé directement sur la décompilation officielle de Pokémon Émeraude FR — `kleeenexfeu/pokeemerald-french`.)*

| Anglais | Français officiel |
|---|---|
| Battle Frontier | Zone de Combat |
| Frontier Brains | Meneurs de Zone |
| Battle Tower / Salon Maiden Anabel | Tour de Combat / As du Salon Cathy |
| Battle Dome / Dome Ace Tucker | Dôme de Combat / Star du Dôme Takim |
| Battle Palace / Palace Maven Spenser | Palace de Combat / Capt. Palace Esteban |
| Battle Arena / Arena Tycoon Greta | Dojo de Combat / Pro du Dojo Carole |
| Battle Factory / Factory Head Noland | Usine de Combat / Chef d'Usine Sam |
| Battle Pike / Pike Queen Lucy | Reptile de Combat / Reine Venin Charline |
| Battle Pyramid / Pyramid King Brandon | Pyramide de Combat / Roi Pyramide Bayar |
| Battle Points (BP) | Points de Combat (PCo) |

### Nouveaux lieux propres à *Modern Emerald*

| Identifiant | Anglais | Français retenu |
|---|---|---|
| `MAPSEC_ROUTE_132_NORTH` | Route 132 North | Route 132 Nord |
| `MAPSEC_ROUTE_110_EAST` | Route 110 East | Route 110 Est |
| `MAPSEC_DRACO_CHAMBER` | Draco Chamber | Chambre Draco |
| `MAPSEC_CAVE_OF_SHOCK` | Cave of Shock | Grotte Choc |

---

## 4. Mécaniques et menus propres à *Modern Emerald*

| Anglais | Français retenu | Contexte / remarque |
|---|---|---|
| Classic Mode | Mode Classique | Fidèle à Émeraude 3G |
| Modern Mode | Mode Moderne | Équilibrages, type Fée, Split Phys/Spé, nouvelles espèces |
| Randomizer | Randomizer | Terme communautaire largement compris (ou « Mode Aléatoire » en titre long) |
| Nuzlocke | Nuzlocke | Terme universel en FR |
| Hardcore Nuzlocke | Nuzlocke Hardcore | |
| Challenge / Challenges | Défi / Défis | Menu `tx_rac_menu.c` / `tx_rac_viewer.c` |
| Level Cap | Plafond de Niv. | Limite de niveau par badge |
| Exp. Multiplier | Multi. Exp. | |
| Party Exp. Share | Multi Exp Équipe | |
| Physical/Special Split | Split Phys./Spé. | |
| Follower Pokémon | Pokémon suiveur | |
| Wonder Trade | Échange Miracle | Nom officiel FR (Gen 6+) |
| Stat Editor | Éditeur de Stats | |
| Auto-Run | Course auto | |
| Fast Battles / Fast Intro | Combats rapides / Intro rapide | |
| Shiny Odds | Taux Chromatique | |
| Fake RTC | Horloge virtuelle | 1 h réelle = 1 jour en jeu |
| No-Trade Evolutions | Évol. sans échange | |
| Portable PC | PC Portable | Objet clé |
| Healing Heart | Cœur Soin | Objet clé |
| Infinite Repel | Repousse Inf. | Objet clé |
| Rarecandy Box | Boîte Bonbons | Objet clé |
| Mint (Nature Mint) | Aromate | Ex. `Aromate Rigide`, abrégé `Arom.` si > 13 car. |
| Outfit / Outfit Box | Tenue / Boîte Tenues | |
| Bike (objet clé, ex-Mach Bike) | Vélo | Vélo unique de *Modern Emerald* (vitesse et sauts). Les dialogues de Rodolphe gardent `Vélo Course` / `Vélo Cross`, comme l'anglais |
| Hard Mode held items (`ITEM_072`–`ITEM_076`) | Pendentif / Baie Sitrus / Baie Maron / Restes / Baie Lichii | Objets tenus par les Dresseurs en mode Difficile, visibles dans les messages de combat |
| Event | Évènement | Graphie rectifiée, retenue partout |
| Sound Check | Test sonore | `src/sound_check_menu.c` |

---

## 5. Abréviations validées pour les limites strictes de buffers C

Ne pas modifier les constantes de taille dans `include/constants/global.h`. Les noms suivants dépassant les limites GBA ont été abrégés de manière homogène :

| Catégorie (limite) | Nom officiel FR | Valeur retenue dans le code |
|---|---|---|
| Espèce (`10`) | Courrousinge | `Courrousi.` |
| Espèce (`10`) | Deusolourdo | `Deusolourd` |
| Espèce (`10`) | Hachécateur | `Hachécat.` |
| Capacité (`12`) | Pouvoir Lunaire | `Pouv.Lunaire` |
| Capacité (`12`) | Regard Glaçant | `Reg. Glaçant` |
| Capacité (`12`) | Coup Fulgurant | `Coup Fulgur.` |
| Capacité (`12`) | Fureur Ardente | `Fur. Ardente` |
| Talent (`12`) | Dent de Dragon | `Dent Dragon` |
| Talent (`12`) | Peau Féérique | `Peau Féériq.` |
| Objet (`13` + terminateur) | Aromate Prudent / Modeste / Mauvais / Discret / Malpoli / Sérieux / Rigide / Assuré / Gentil / Pressé / Jovial / Foufou / Timide | `Arom. Prudent`, `Arom. Modeste`, `Arom. Mauvais`, `Arom. Discret`, `Arom. Malpoli`, `Arom. Sérieux`, `Arom. Rigide`, `Arom. Assuré`, `Arom. Gentil`, `Arom. Pressé`, `Arom. Jovial`, `Arom. Foufou`, `Arom. Timide` |
| Objet (`13` + terminateur) | Super Repousse / Bracelet Macho / Graine Miracle / Ceinture Noire / Passe Concours / Lunettes Sable / Fossile Racine / Fossile Griffe | `Superepousse`, `Brac. Macho`, `Grain Miracle`, `Ceint. Noire`, `Pass Concours`, `Lunet. Sable`, `Foss. Racine`, `Foss. Griffe` |
| Type (`6`) | Insecte / Spectre / Électrik / Ténèbres | `Insect`, `Spectr`, `Électr`, `Ténèbr` |

---

## 6. Menus Options & Défis (Lot 2 : `options_plus_menu.c`, `tx_rac_menu.c`, `tx_rac_viewer.c`)

Colonnes très étroites : libellé à gauche ≤ ~90 px, choix à droite entre x = 104 et 198 px (2 ou 3 choix visibles), description ≤ 200 px par ligne. Abréviations ci-dessous à réutiliser telles quelles.

| Anglais | Français retenu | Remarque |
|---|---|---|
| On / Off, Yes / No | Oui / Non | Comme les options vanilles d'Émeraude FR |
| Easy / Normal / Hard | Facile / Normal / Diff. | `Difficile` en toutes lettres seulement s'il y a la place (récap, menu principal) |
| Scale / Extreme | Progr. / Extr. | `Progressif` / `Extrême` dans le récap (une seule valeur affichée) |
| Shift / Set | Choix / Défini | Style de combat, vanille FR |
| Slow / Mid / Fast / Faster | Lente / Moy. / Rapide / Turbo | Vitesse du texte |
| Classic / Modern / Custom | Classique / Moderne / Perso | Mode de jeu |
| Gamemode / Features / Randomizer / Nuzlocke / Difficulty / Challenges | Mode de jeu / Fonctions / Randomizer / Nuzlocke / Difficulté / Défis | Pages du menu de début de partie |
| Challenge Viewer | Récap des défis | |
| STAB | STAB | « bonus de même type » dans les descriptions |
| Reusable TMs | CT infinies | |
| Nature Mints | Aromates | |
| Sturdy / Synchronize / Pressure | Fermeté / Synchro / Pression | Noms officiels des talents |
| Feebas | Barpau | |
| Wonder Trade (WT) | Échange Miracle (ÉM) | `ÉM illimités` |
| Frontier Bans | Interdits Zone | Zone de Combat |
| Static Pokémon | Pokémon fixes | |
| Dupes Clause / Shiny Clause | Clause doublons / Clause Chromat. | |
| Cemetery / Release | Cimetière / Libérer | Choix Nuzlocke (« relâchés » dans la description) |
| Level Cap / Exp. Multiplier | Plafond de Niv. / Multi. Exp. | |
| Hard Mode Exp. | Exp. Difficile | |
| Escape Rope / Dig | Corde S./Tunnel | `Corde Sortie` en toutes lettres dans les descriptions |
| Pokécenter (défi) | Centres {PKMN} | |
| BST Equalizer | Égaliseur stats | |
| Mirror Mode / Mirror Thief | Mode Miroir / Voleur Miroir | |
| One Type Only | Monotype | |
| RTC / Fake RTC | Réelle / Virtuelle | Libellé `Horloge` |
| No (HP) | 30-31 | IV à 30-31 pour varier Puissance Cachée |
| FRLG / HGSS / DPPL | RFVF / HGSS / DPPL | Sigles autorisés par `--check-caps` |
| Nurse Joy | Joëlle | `Joëlle express` |
| Unova | Unys | |
| Decimal point | Virgule (`x1,5`, `0,5x`) | |

---

## 7. Combat & interface globale (Lot 1 : `battle_message.c`, `strings.c`, Pokédex HGSS, Sac…)

| Anglais | Français retenu | Remarque |
|---|---|---|
| Wild X / Foe X | X sauvage / X ennemi | Suffixe ajouté par le code après le surnom (`sText_WildPkmnPrefix`, `sText_FoePkmnPrefix`) |
| Wild X appeared! Run? | Un X sauvage apparaît! Fuir? | |
| Gotcha! X was caught! | Et hop! X est attrapé! | Vanille FR |
| X whited out! | X est hors-jeu! | Vanille FR |
| Normal Level / Hard Level (Zone de Combat) | Niveau Normal / Niveau Difficile | Remplace « Niv. 50 / Niv. Libre » d'Émeraude ; `Diff.` dans les tableaux serrés |
| BP (prix) | PCo | `48PCo` |
| Coins | Jetons | `1000 Jetons`, sans séparateur de milliers |
| a Fire move (cap. invalide) | une cap. Feu | Buffer de 17 : `Électr.`, `Ténèbr.` |
| Toggle / Moves (boutons) | Changer / Cap. | Page Stats du Pokédex |
| Evos / Check / Forms | Évol. / Voir / Formes | |
| LvlUp to N | Niveau N | `Niv+` = monter d'un niveau (évolutions par amitié, objet tenu, lieu…) |
| Catch % / Exp. Yield / Hatch Steps / Growth / Friendship | Capt. % / Exp. / Éclosion / Courbe / Amitié | |
| Growth rates | Rapide / Moyenne / Parabol. / Lente / Erratique / Fluctuante | Noms officiels (Parabolique abrégé) |
| Egg groups | Monstre / Aqua. ①②③ / Insecte / Aérien / Terrestre / Féerique / Végétal / Humain / Minéral / Amorphe / Métamorph / Dragon | Abrégés pour la colonne |
| Atk / Def / Spe / Sp.A / Sp.D (Pokédex) | Atq / Déf / Vit / A.Sp / D.Sp | |
| Stat Editor (titre) | Modif. Stats | 72 px max avant l'icône R |
| Seen / Own | Vus / Pris | |
| Exp. Share (objet clé ME) | Multi Exp. | |
| Outfit Box | Boîte Tenues | |
| Sound Test | Test sonore | |
| Tap / Hold (Select) | Bref / Long | Enregistrement d'objet sur Select |
| Decimal metric (`1.5cm`) | `1,5cm` | Virgule décimale |

---

## 8. Dialogues propres à *Modern Emerald* (Lot 4 : `data/`)

| Anglais | Français retenu | Remarque |
|---|---|---|
| Normal / Hard (niveaux Zone de Combat) | Normal / Difficile | Ex-`Level 50` / `Open Level` ; Tentes de Combat : `niveau 50` / `niveau libre` |
| Options Menu | menu Options | |
| Pokécenter challenge | défi Centres Pokémon | `Centres {PKMN}` dans les menus |
| Outfit Box | Boîte Tenues | |
| Hyper Training Gym | Arène d'Hyper Training | `BattleFrontier_Lounge9` |
| EV-Man / IV-Man | EV-Man / IV-Man | Evan et Ivan, noms conservés |
| Experience Nurse / Ability Expert | Infirmière Exp. / Expert Talents | Classe de Dresseur : `Infirmière` |
| Elemental Tutor | Maître Élémentaire | |
| Self-Trader app | application Auto-Échange | Devon Sarl |
| Wondertrade Station | Station d'Échange Miracle | |
| Fishing strike | enchaînement (de pêche) | Chaînes de pêche chromatiques |
| Forest Guardian | Gardien de la Forêt | Évènement Celebi |
| Thunder / Volcano / Aurora Pokémon | Pokémon Tonnerre / Volcan / Aurore | Catégories officielles de Raikou, Entei, Suicune |
| Rydel | Rodolphe | Vendeur de vélos (nom officiel) |

