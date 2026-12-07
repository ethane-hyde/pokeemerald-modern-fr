# Sources de terminologie française et ordre de priorité

Aucune source unique ne couvre simultanément les dialogues vanilles de *Pokémon Émeraude* et les ajouts modernes (Gen 4–9, type Fée, Aromates, menus custom) de *Modern Emerald*. La traduction suit donc une hiérarchie explicite.

## Ordre de priorité

1. **`pokehacking-fr/pokeemeraude-expansion`** *(priorité 1 pour les données structurées modernes)* :
   - Noms officiels en **casse mixte moderne** des espèces (Gen 1–9), capacités, talents, objets (dont les Aromates), catégories Pokédex et descriptions Pokédex récentes.
   - Base de référence pour les noms de lieux Hoenn/Kanto/Sevii.
2. **`qigast/pokeemeraude`** *(priorité 1 pour tous les textes vanilles d'Émeraude FR)* :
   - Décompilation complète de *Pokémon Version Émeraude* FR ; elle reproduit la ROM officielle (`sha1: ca666651…`), donc chaque texte y est le texte officiel.
   - Utilisée au **Lot 0** pour importer tout ce que Modern Emerald a gardé de la vanille : un label / une chaîne n'est repris que si son texte ME est identique (à la casse près) au texte anglais de `pret/pokeemerald`.
   - Référence pour les noms officiels absents des autres sources (Meneurs de Zone, Dresseurs, `Pco`).
3. **`simsor/pokeemerald-fr`** *(historique, ne plus utiliser pour les textes)* :
   - Décompilation française **incomplète** : environ la moitié des dialogues de plusieurs lignes y sont encore en anglais. C'était la source du premier import (7 781 + 4 364 chaînes), d'où les trous corrigés au Lot 0.
   - Reste une piste pour les **badges de types / concours FR** de la Phase 6 (`graphics/types/*.png`), à comparer avec `qigast/pokeemeraude`.
4. **Traduction manuelle guidée par `STYLE_GUIDE.md` + `GLOSSARY.md`** *(pour tout le delta inédit de Modern Emerald)* :
   - Menus et modes (`tx_rac_menu.c`, `tx_rac_viewer.c`, `options_plus_menu.c`, `ui_stat_editor.c`, `sound_check_menu.c`),
   - Pokémon suiveurs (`follower_messages.h`, `follower_helper.c`),
   - Chaînes UI ajoutées/modifiées (`strings.c`, `battle_message.c`, etc.),
   - Dialogues et événements ajoutés/modifiés (`data/maps/**/scripts.inc`, `data/scripts/*.inc`, `data/text/*.inc`).
5. **Référence technique (structure uniquement, jamais texte)** :
   - `smiei/modern-emerald-german` : référence d'architecture pour les pièges techniques spécifiques à `resetes12/pokeemerald` (template `jsonproc`, buffers C, menus étroits, graphismes modifiés).
   - `nhykola/HeartAndSoul-FR` : modèle d'organisation du dossier `translation/` et de discipline de suivi qualité.

## Règles de contrôle avant intégration

Toute donnée importée ou traduite doit satisfaire :

1. **Encodage `charmap.txt`** : zéro caractère inconnu ou macro cassée (`validate_fr.py --strict`).
2. **Limites de buffers C** : respect strict de `10` (espèces), `12` (capacités, talents, classes de Dresseurs), `14` (objets), `11` (catégories Pokédex), `6` (types).
3. **Intégrité `preproc` / `jsonproc`** : génération valide de `region_map_entries.h` et prétraitement sans erreur de `data/event_scripts.s`.
4. **Largeur en pixels GBA** : contrôle automatique sur `gFontNormalLatinGlyphWidths` (`src/fonts.c`) puis vérification visuelle sur mGBA.
5. **Pas de recul de traduction** : `validate_fr.py --english` ne doit pas augmenter (plafond `--english-max` en CI).
