# Traduction française de Pokémon Modern Emerald

Ce dossier regroupe les règles, le glossaire, les sources de référence et le suivi de la localisation française de **Pokémon Modern Emerald** (`resetes12/pokeemerald`).

## Base technique

- **Projet source (upstream)** : [`resetes12/pokeemerald`](https://github.com/resetes12/pokeemerald)
- **Commit de départ** : `cbeb4f25` (v3.6.x)
- **Texte FR officiel de référence** : [`qigast/pokeemeraude`](https://github.com/qigast/pokeemeraude) (voir [SOURCES.md](SOURCES.md))
- **Branche de synchronisation** : `master` (strictement identique à `upstream/master`)
- **Branche de traduction** : `fr`
- **Convention de casse** : casse mixte moderne (`Arcko`, `Vibrobscur`, `Bourg-en-Vol`), fidèle à *Modern Emerald*.
- **Éléments laissés volontairement en anglais** : menus Debug (`src/debug.c`, `src/debug_pokemon_creator.c`, `data/scripts/test.inc`) et noms dresseurs OT Wonder Trade (`src/data/text/wonder_trade_OT_names.h`).

## Principes

1. Traduire directement les sources C / ASM / JSON, jamais une ROM compilée.
2. Employer les noms et termes français officiels de Pokémon lorsqu'ils existent.
3. Préserver exactement les variables (`{PLAYER}`, `{RIVAL}`, `{STR_VAR_1}`, etc.), les commandes et les codes de contrôle (`\n`, `\l`, `\p`, `$`).
4. Respecter strictement les limites de buffers C (`POKEMON_NAME_LENGTH`, `MOVE_NAME_LENGTH`, `ABILITY_NAME_LENGTH`, `ITEM_NAME_LENGTH`) afin de préserver la compatibilité des sauvegardes GBA.
5. Vérifier les largeurs en pixels sur la police proportionnelle GBA via `tools/fr_translation/validate_fr.py` puis visuellement en jeu sur émulateur (mGBA).
6. Garder des commits propres et thématiques par lot / fichier.
7. Ne jamais commiter de ROM `.gba` dans le dépôt.

## Organisation du travail (Phase 5 & 6)

- Le travail se fait par lots thématiques définis dans [STATUS.md](STATUS.md).
- Pour chaque lot, valider avec `python3 tools/fr_translation/validate_fr.py --strict` (et `--file <fichier> --max-px 208` pour les boîtes de dialogue, `--english --file <fichier>` pour l'anglais restant) avant commit.
- Mettre à jour [STATUS.md](STATUS.md) à la fin de chaque lot.
- États employés dans le suivi :
  - `à traduire` : chaînes EN restantes ;
  - `traduit, à valider en jeu` : textes FR en place et contrôles automatiques verts, non encore testés sur émulateur ;
  - `validé en jeu` : vérifié visuellement pendant une partie sur mGBA ;
  - `ignoré (choix projet)` : laissé volontairement en anglais (Debug / OT Wonder Trade).

## Documents du dossier `translation/`

- [Guide de style](STYLE_GUIDE.md) — règles rédactionnelles, typographiques et techniques GBA
- [Glossaire](GLOSSARY.md) — terminologie Pokémon officielle, noms de Hoenn, mécaniques *Modern Emerald* et abréviations C
- [Sources et priorité](SOURCES.md) — hiérarchie des dépôts et bases françaises utilisées
- [Suivi de la traduction](STATUS.md) — avancement fichier par fichier et découpage en lots
- [Notice IA de reprise](AI_HANDOFF.md) — consignes prêtes à l'emploi pour reprendre la traduction dans une nouvelle session
