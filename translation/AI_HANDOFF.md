# Notice IA — poursuivre la traduction française

Ce document permet à n'importe quelle nouvelle session IA (ou contributeur) de reprendre immédiatement la traduction de **Pokémon Modern Emerald FR** dans le strict respect des conventions du projet.

## Prompt de reprise

```text
Tu poursuis la traduction française de Pokémon Modern Emerald, dépôt
ethane-hyde/modern-emerald-fr, branche de travail `fr`.

DÉMARRAGE
1. Vérifie que tu es sur la branche `fr` avec un arbre de travail propre.
2. Lis `translation/README.md`, `translation/STYLE_GUIDE.md`,
   `translation/GLOSSARY.md`, `translation/SOURCES.md` et `translation/STATUS.md`.
3. Consulte `git log -n 10 --oneline` pour situer le dernier lot terminé.

MÉTHODE PAR LOT
Travaille lot par lot selon l'ordre défini dans `translation/STATUS.md`
(Lot 2 → Lot 1 → Lot 3 → Lot 4 → Lot 5 ; le Lot 0 est terminé).
Dans un lot, traduis intégralement chaque fichier avant de passer au suivant,
avec des commits propres par fichier ou sous-lot thématique :
  fr(<zone>): translate <fichier>
À la fin du lot, mets à jour `translation/STATUS.md` dans un commit dédié :
  docs(translation): update STATUS.md after Lot N

CONTRAINTES TECHNIQUES
- Casse mixte moderne (`Pokémon`, `Arcko`, `Bourg-en-Vol`).
- Préserve à l'identique toutes les macros `{PLAYER}`, `{RIVAL}`, `{STR_VAR_1}`,
  `{B_...}`, `{COLOR ...}`, `{PAUSE ...}` ainsi que `\n`, `\l`, `\p` et `$`.
- Ne modifie jamais les constantes de taille de buffer (`global.h`),
  les identifiants, labels, flags ou mécaniques de jeu.
- Casse mixte partout, y compris dans les dialogues (voir STYLE_GUIDE.md).
- Pour un texte vanille modifié par Modern Emerald, pars du texte FR officiel
  du même label dans `qigast/pokeemeraude` et n'adapte que ce qui a changé.
- Ne traduis pas les fichiers ignorés (`debug.c`, `debug_pokemon_creator.c`,
  `wonder_trade_OT_names.h`, `data/scripts/test.inc`, `data/scripts/debug.inc`).
- Exécute impérativement avant chaque commit :
    python3 tools/fr_translation/validate_fr.py --strict
  Et sur les fichiers modifiés :
    python3 tools/fr_translation/validate_fr.py --file <fichier> --max-px 208
  Vérifie qu'il ne reste plus d'anglais dans le fichier traduit :
    python3 tools/fr_translation/validate_fr.py --english --verbose --file <fichier>
  et baisse la valeur `--english-max` de `.github/workflows/build.yml`
  au nouveau total (`--english` sans argument).
  Si des fichiers `data/**/*.inc` ont été modifiés, vérifie aussi :
    ./tools/preproc/preproc data/event_scripts.s charmap.txt > /dev/null
- Ne marque jamais un fichier `validé en jeu` sans test visuel sur mGBA :
  le statut maximal après contrôles automatiques est `traduit, à valider en jeu`.
```

## Commandes utiles

```bash
# Validation globale (charmap, macros, buffers C, region_map_sections.json)
python3 tools/fr_translation/validate_fr.py --strict

# Contrôle de largeur en pixels (police normale GBA, boîte standard = 208 px)
python3 tools/fr_translation/validate_fr.py --file src/strings.c --max-px 208

# Régénération de region_map_entries.h après modification du JSON
./tools/jsonproc/jsonproc \
  src/data/region_map/region_map_sections.json \
  src/data/region_map/region_map_sections.json.txt \
  src/data/region_map/region_map_entries.h

# Compilation de la ROM (requiert gcc-arm-none-eabi 13.x / devkitARM r62-r65)
make modern -j$(nproc)
```
