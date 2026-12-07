# Guide de style français — Modern Emerald FR

> Adapté des bonnes pratiques de localisation Pokémon GBA (inspiré notamment de `nhykola/HeartAndSoul-FR`).

## Objectif

La traduction doit donner l'impression d'un jeu Pokémon officiellement localisé en français par Nintendo / The Pokémon Company. Une traduction littérale n'est pas une bonne traduction si elle paraît raide, ambiguë ou trop longue à l'écran.

## Terminologie

- Consulter le [glossaire](GLOSSARY.md) avant de traduire un terme récurrent.
- Employer les noms français officiels des Pokémon, capacités, talents, objets, types et lieux lorsqu'ils existent.
- Ne pas inventer ni traduire un nom propre sans décision documentée dans le glossaire.
- Distinguer **capacité** (employée en combat) de **Attaque** (statistique) et **talent** (terme moderne remplaçant « Cap. Spé. » dans les nouveaux textes).
- Respecter la **casse mixte moderne** choisie pour le projet (`Arcko`, `Vibrobscur`, `Bourg-en-Vol`, `Pokémon`).

## Ton

- Conserver l'intention du personnage : âge, registre, humour et niveau de politesse (tutoiement pour les jeunes Dresseurs / rivaux, vouvoiement pour les adultes, vendeurs, chercheurs et personnel de la Zone de Combat).
- Préférer une phrase française naturelle à un calque mot à mot de l'anglais.
- Éviter les anglicismes lorsqu'un terme Pokémon officiel existe (ex. `Échange Miracle` plutôt que `Wonder Trade` dans les dialogues, `Chromatique` plutôt que `Shiny`, `Équipe` plutôt que `Party`).
- Ne pas ajouter d'information absente du texte source.

## Contraintes techniques GBA

- **Macros & variables** : conserver à l'identique `{PLAYER}`, `{RIVAL}`, `{STR_VAR_1}`, `{STR_VAR_2}`, `{STR_VAR_3}`, `{B_ATK_NAME_WITH_PREFIX}`, `{B_CURRENT_MOVE}`, etc. Le nombre et la fonction des variables doivent rester identiques.
- **Commandes de texte** : conserver `\n` (saut de ligne), `\l` (défilement), `\p` (nouvelle boîte), `$` (fin de chaîne `.inc`) et les séquences de couleur/pause (`{COLOR ...}`, `{PAUSE ...}`).
- **Largeur en pixels** : la police GBA est proportionnelle (`src/fonts.c`). Le nombre de caractères seul ne suffit pas :
  - Viser **<= 208 px** (~32–34 caractères moyens) par ligne dans les boîtes de dialogue standard.
  - Les menus *Modern Emerald* (`tx_rac_menu.c`, `tx_rac_viewer.c`, `options_plus_menu.c`) ont des colonnes serrées : rester proche de la largeur en pixels de la chaîne anglaise d'origine.
  - Contrôler avec `python3 tools/fr_translation/validate_fr.py --file <fichier> --max-px 208`.
- **Limites de buffers C** : ne jamais modifier les constantes `POKEMON_NAME_LENGTH` (10), `MOVE_NAME_LENGTH` (12), `ABILITY_NAME_LENGTH` (12), `ITEM_NAME_LENGTH` (14), `TYPE_NAME_LENGTH` (6) ni les structs de sauvegarde.
- **Caractères autorisés (`charmap.txt`)** : `À Â Ç È É Ê Ë Î Ï Ô Œ Ù Û` et minuscules (`à â ç è é ê ë î ï ô œ ù û`), `…`, `♂`, `♀`, `É`, `’`, `'`.
- **Nouveaux textes** : utiliser l'apostrophe droite `'` (encodée `0xB4`, identique à `’` dans `charmap.txt`) et éviter `«` / `»` dans les nouvelles traductions (privilégier `“...”` uniquement si nécessaire).

## Typographie

- Conserver les accents sur les majuscules : `É`, `À`, `Ç`, `È`, `Ê`, `Î`, `Ô`, `Œ`.
- Écrire `Pokémon`, `Pokédex`, `PokéNav`, `Poké Ball`, `Centre Pokémon`, `Boutique Pokémon`, `Baie` et `Œuf` avec leur graphie officielle.
- **Ponctuation haute (`:`, `;`, `?`, `!`)** : dans l'espace contraint d'une boîte GBA (et par cohérence avec les dialogues vanilles FR de *Pokémon Émeraude*), ne pas ajouter d'espace insécable avant `?`, `!`, `:` ou `;` si cela provoque un débordement ou un retour à la ligne isolé.

## Grammaire de combat (`src/battle_message.c`)

- En français, les qualificatifs `sauvage` et `ennemi` se placent **après** le nom du Pokémon (`Un Zigzaton sauvage apparaît !`, `Chenipotte ennemi utilise Charge !`).
- Formuler les phrases avec les macros `{B_...}` de façon à limiter les collisions d'élision (`de`/`d'`, `le`/`l'`) : ex. `Attaque de {B_ATK_NAME_WITH_PREFIX}` ou tournures neutres validées dans *Émeraude FR*.

## Checklist de relecture

Avant de valider un fichier ou un lot :

1. Vérifier le sens par rapport au texte anglais original.
2. Vérifier la conformité au [glossaire](GLOSSARY.md).
3. Vérifier l'intégrité des variables `{...}` et codes `\n`, `\l`, `\p`, `$`.
4. Exécuter `python3 tools/fr_translation/validate_fr.py --strict` et le contrôle de largeur `--max-px`.
5. Relire le `git diff` complet.
6. Valider visuellement sur émulateur **mGBA** avant de passer le statut à `validé en jeu`.
