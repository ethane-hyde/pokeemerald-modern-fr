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
| Pokéblock | Pokébloc (`{POKEBLOCK}`) | Utiliser la macro quand présente |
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
| Battle Points (BP) | Points de Combat (`Pco`) |

> Vérifié au Lot 0 dans `qigast/pokeemeraude` (classes de `trainer_class_names.h`, noms dans les dialogues de chaque salle, `gText_BP`).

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
| Mint (Nature Mint) | Aromate | Ex. `Aromate Rigide`, abrégé `Arom.` si > 14 car. |
| Outfit / Outfit Box | Tenue / Boîte Tenues | |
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
| Objet (`14`) | Aromate Prudent / Modeste / Mauvais / Discret / Malpoli / Sérieux | `Arom. Prudent`, `Arom. Modeste`, `Arom. Mauvais`, `Arom. Discret`, `Arom. Malpoli`, `Arom. Sérieux` |
| Type (`6`) | Insecte / Spectre / Électrik / Ténèbres | `Insect`, `Spectr`, `Électr`, `Ténèbr` |
