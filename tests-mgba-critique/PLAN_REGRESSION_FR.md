# Plan de régression visuelle mGBA — branche `fr` (PR #12 et #13)

`outils/regression_fr.py` contient 14 scènes ciblées (t01 à t14). Elles produisent des planches contact à relire à l'œil. Les constats du dernier passage sont dans `AUDIT_2026-12-08.md`.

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
| `planche_pokenav.png` | t06 PokéNav (8 écrans) | `MENU PRINC.`, `CARTE HOENN`, `ÉQUIPE`, `RECHERCHE`, `RUBANS`. **CONDITION** (terme officiel) et **MATCH CALL** (graphisme encore en anglais) |
| `planche_combat.png` | t02 combat, t09 boutique CT et Multi-Type, t12 Concours | pastille `SOM` (l'équipe est endormie avant un combat sauvage forcé) ; fenêtre `PUI:/PRÉ:/PRI:` (ouverte avec START) ; « CT38, Déflagration? Bien sûr. », confirmation et « Merci infiniment » (`FLAG_FINITE_TMS`) ; Résumé d'Arceus, talent Multi-Type ; Concours |
| `planche_sac_pc.png` | t13 poche CT, t14 PC | CT et CS du Sac ; menus du PC. **Le graphisme du PC est encore en anglais** |
| `planche_pokedex_overworld.png` | t04 Boîte Pokébloc et cueillette, t05 Pokédex Gen 8–9 et HGSS, t07 Carte Dresseur et Salon 9, t10 suiveurs, t11 École de Mérouville et panneau du Musée | `Baie Oran` / `Baies Oran` ; descriptions Gen 8–9 ; onglets HGSS (encore en anglais) ; recto et verso de la Carte Dresseur ; dialogues des suiveurs |

## 3. Limites connues

- t04 ne remplit pas la Boîte Pokébloc : « Pokébloc Cyan » se voit dans `s:c_blender` et `s:c_contest`.
- t02 ne teste que SOM, pas GEL ni BRU.
- t07 montre la Carte Dresseur (START > Joueur). Le Passe Zone, lui, s'utilise depuis le Sac.
- Musique du Broyeur (`{PLAY_BGM MUS_LEVEL_UP}`) : contrôlée par `validate_fr.py`, pas par une capture.
- Scènes historiques à rejouer à la main si besoin (`scenes.py`) : `c_blender`, `c_contest`, `l2_phoebe`, `l5_champion`. Les captures 61 à 84 du RAPPORT avaient été faites à la main.
