# Plan de régression visuelle mGBA — branche `fr` (PR #12 et #13)

`outils/regression_fr.py` contient 28 scènes ciblées (t01 à t28). Elles produisent des planches contact à relire à l'œil. Les constats du dernier passage sont dans `AUDIT_2026-12-08.md`.

## 1. Lancement : une seule commande

```bash
tests-mgba-critique/run.sh origin/fr all
```

Le script enchaîne quatre étapes. Chacune est sautée si elle est déjà faite (voir `REPRISE.md`) :

1. outils (`outils/setup.sh`) ;
2. ROM avec le harnais, compilée dans un worktree séparé ;
3. les 4 savestates (`outils/make_bases.py`) ;
4. les scènes.

Durée : environ 15 s avec la ROM en cache, environ 5 min pour une nouvelle référence.

Une seule scène : `run.sh origin/fr t09_tm_shop_and_ability_multitype`. Une scène historique de `scenes.py` : `run.sh origin/fr s:c_blender base_post`. La liste : `run.sh origin/fr list`.

Le code de retour est non nul si une scène lève une exception (`[ERR]`, puis `[ECHEC]` à la fin de `all`).

## 2. Scènes et planches (`resultats/<sha>/`)

| Planche | Scènes | Ce qu'il faut lire |
|---|---|---|
| `planche_ui.png` | t01 clavier, t03 Résumé et tri du Sac, t08 Casino | `-` et `'` au clavier ; `PV/ATQ/DÉF/AtS/DéS/VIT`, `N.` ; tri du Sac ; `CRÉDIT`, `GAINS` |
| `planche_pokenav.png` | t06 PokéNav (8 écrans) | `MENU PRINC.`, `CARTE HOENN`, `ÉQUIPE`, `RECHERCHE`, `RUBANS`, `MATCH PHONE`. **CONDITION** est le terme officiel |
| `planche_combat.png` | t02 combat, t20 pastilles PSN/BRU/GEL/PAR, t09 boutique CT et Multi-Type, t12 Concours complet | pastille `SOM` (l'équipe est endormie avant un combat sauvage forcé) ; fenêtre `PUI:/PRÉ:/PRI:` (ouverte avec START) ; « CT38, Déflagration? Bien sûr. », confirmation et « Merci infiniment » (`FLAG_FINITE_TMS`) ; Résumé d'Arceus, talent Multi-Type ; Concours jusqu'aux résultats : `AMBIANCE`, badge et `CHARME`/`BLOC.`, titre « CONCOURS … » (environ 590 captures `stage_*`) |
| `planche_sac_pc.png` | t13 poche CT, t14 PC | CT et CS du Sac ; menus du PC : `INFOS`, `ÉQUIPE`, `RETOUR`, `FERMER` |
| `planche_pokedex_overworld.png` | t04 Boîte Pokébloc et cueillette, t05 Pokédex Gen 8–9 et HGSS, t07 Carte Dresseur et Salon 9, t10 suiveurs, t11 École de Mérouville et panneau du Musée | `Baie Oran` / `Baies Oran` ; descriptions Gen 8–9 ; onglets HGSS `ZONE`/`STATS`/`ÉVO`/`CRI`/`TAILLE`, menu START de la liste, écran de recherche ; recto et verso de la Carte Dresseur ; dialogues des suiveurs |

| `planche_gfx_lot5.png` | t15 Match Phone, t16 Passe Zone, t17 arbre du Dôme, t18 puzzle coulissant, t19 badges de Concours | `MATCH PHONE` et la liste (« Ami Pokémon » sans débordement) ; `PASSE ZONE`, `RETOUR`, mini-carte, carte `ZONE DE COMBAT` ; `SORTIR` ; barres d'aide du puzzle ; badges `SG-FD`, `GRÂCE`, `INTEL.`, `ROBUS.` |
| `planche_relecture.png` | t22 Sac, t23 infos des capacités en combat, t24 Résumé, t25 objets du mode Difficile, t26 Pokédex de Deoxys, t27 dialogues, t28 Infirmière | noms `Pendentif`/`Baie Sitrus`/`Baie Maron`/`Restes`/`Baie Lichii` (ex-`????????`), `Boîte Tenues`, `Vélo` ; aucune description du Sac sur le cadre ; « Baie Sitrus de … restaure son énergie! » et les messages des autres objets ; Cacophonie ; entrée de Deoxys ; « Un combat est lancé par Infirmière Joyce! » |

## 3. Limites connues

- t04 met un Pokébloc Cyan dans la Boîte ; l'écran de la Boîte s'affiche rayé dans le harnais (comme sur `master`).
- t07 montre la Carte Dresseur (START > Joueur sans Passe Zone) ; t16 ouvre le Passe Zone (même entrée une fois `FLAG_SYS_FRONTIER_PASS` levé).
- Le rival s'appelle « A » dans les états de test (`make_bases.py` le nomme pour que le Match Phone ait un nom valide).
- Musique du Broyeur (`{PLAY_BGM MUS_LEVEL_UP}`) : contrôlée par `validate_fr.py`, pas par une capture.
- Scènes historiques à rejouer à la main si besoin (`scenes.py`) : `c_blender`, `c_contest`, `l2_phoebe`, `l5_champion`. Les captures 61 à 84 du RAPPORT avaient été faites à la main.
- Options de Modern Emerald (champs de bits de `SaveBlock1`) : `tx_Mode_New_Citrus` et `tx_Mode_Modern_Types` sont dans l'octet `0x3DA5`, bits 4 et 5. Ces positions ne valent qu'en `-mabi=apcs-gnu`, comme le jeu : sans cette option, gcc donne une autre position. Si `SaveBlock1` change, recalculer en compilant `const struct SaveBlock1 x = {.champ = 1};` avec les CFLAGS du Makefile.
- t22 force l'option « Baie Sitrus moderne » pour sa dernière capture : sans elle, le Sac montre `sSitrusBerryDesc_Old` (30 PV), ce qui est correct. t24 force « types modernes » : sans elle, Noarfang a Regard Vif au lieu de Cacophonie.
- Fenêtre de description du Sac : le fond blanc s'arrête à x=105 et le texte commence à x=3, soit 103 px utiles. `validate_fr.py --strict` le contrôle (`ITEM_DESC_MAX_PX`). La fenêtre d'infos des capacités en combat a plus de marge que la mesure en FONT_NORMAL ne l'indique.
- t26 : `sPokedexView` et `sLastSelectedPokemon` existent dans `pokedex.c` et dans `pokedex_plus_hgss.c`, et `sym()` n'en retient qu'un. La liste n'est pas dans l'ordre des numéros : la scène lit `pokedexList` pour trouver l'index de Deoxys.
- t27 : les répliques « Un logo Pokémon se trouve sur le carton » sont du bruit, l'appui sur A finit sur un carton du décor.
