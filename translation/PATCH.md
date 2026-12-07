# Patch `.bps` et méthode de test mGBA

On ne distribue **que le patch** : aucune ROM (`.gba`) ne doit être publiée ni commitée.

## 1. Principe

| Élément | Origine |
|---|---|
| ROM de base | `make modern` sur la branche `master` (Modern Emerald anglais, identique à `resetes12/pokeemerald`) |
| ROM cible | `make modern` sur la branche `fr` |
| Patch | `dist/modern-emerald-fr.bps`, format BPS (beat), avec les CRC32 de la base et de la cible |

Le patch refuse de s'appliquer sur une autre ROM que la base attendue, et la ROM produite est contrôlée par CRC32.
Format compatible avec Floating IPS (Flips), Rom Patcher JS, beat, et le chargement automatique de mGBA.

## 2. Produire le patch

```bash
tools/fr_translation/make_patch.sh            # base = origin/master
tools/fr_translation/make_patch.sh cbeb4f25   # ou une référence précise
```

Le script construit la base dans un `git worktree` temporaire, construit l'arbre courant, puis écrit :

- `dist/modern-emerald-fr.bps` (≈ 2,5 Mo) ;
- `dist/modern-emerald-fr.txt` : commits, tailles, CRC32 et SHA-1 de la base et de la cible.

`dist/` est ignoré par git. Le workflow GitHub **Patch BPS Modern Emerald FR** (`.github/workflows/patch.yml`)
refait la même chose à chaque push sur `fr` et publie le patch en artefact (90 jours).

L'outil `tools/fr_translation/bps.py` (Python 3 sans dépendance) sert aussi seul :

```bash
python3 tools/fr_translation/bps.py create base.gba cible.gba sortie.bps --meta "texte"
python3 tools/fr_translation/bps.py apply  base.gba patch.bps sortie.gba
python3 tools/fr_translation/bps.py info   patch.bps
```

`create` réapplique toujours le patch qu'il vient d'écrire et échoue si la cible n'est pas reproduite à l'octet près.

## 3. Appliquer le patch (joueur)

1. Obtenir la ROM Modern Emerald anglaise correspondant à la base (voir CRC32 dans `modern-emerald-fr.txt`).
2. Appliquer `modern-emerald-fr.bps` avec Rom Patcher JS (navigateur) ou Floating IPS.
   Avec mGBA, il suffit aussi de nommer le patch comme la ROM (`jeu.gba` + `jeu.bps`) : il est appliqué au lancement.

> À vérifier avant la première publication : que la ROM `master` compilée correspond bien à la ROM officielle
> distribuée par Modern Emerald (même CRC32). Sinon, il faudra publier un patch depuis la ROM officielle.

## 4. Méthode de test sur mGBA (playtest final)

À faire quand les Lots 1, 3 et 4 sont fusionnés sur `fr`.

1. Produire le patch (section 2), puis l'appliquer sur la base avec `bps.py apply` **et** avec l'outil du joueur
   (mGBA ou Rom Patcher JS) : les deux ROM doivent avoir le CRC32 cible.
2. Valider les sources : `python3 tools/fr_translation/validate_fr.py --strict --audit-en --fail-on-en --check-caps`.
3. Parcours en jeu, avec une capture par écran (`tests-mgba/NN-nom.png`) :
   - écran titre (« APPUYEZ SUR START » et version), menu principal, intro du Prof. Seko, choix du mode
     et des défis (pages Fonctions, Randomizer, Nuzlocke, Difficulté, Défis), options générales ;
   - écran de nom : pages MAJ./min./autres, boutons RET. (bouton B) et OK (START) ;
   - premier combat sauvage et combat contre un Dresseur : messages, menu des attaques, badge de type
     de chaque attaque, fin de combat et gain d'EXP ;
   - écran Résumé : badges de types (dont FÉE avec l'option *Type Fée : Moderne*), attaques et concours ;
   - Sac, Équipe, Pokédex, PokéNav, PC, Centre Pokémon, Boutique, Pokémon suiveur ;
   - sauvegarde, puis rechargement de la partie.
4. Pour chaque écran, vérifier : aucun texte anglais hors périmètre ignoré, aucune troncature ni débordement,
   accents corrects, pas de MAJUSCULES 3G. Reporter les anomalies dans `STATUS.md` (lot concerné).

### Captures automatiques

`tools/fr_translation/mgba_capture.c` pilote mGBA sans fenêtre (scénario de touches et captures d'écran), pratique
pour rejouer un parcours après chaque fusion. Le menu Debug (R + START en jeu, s'il est activé par
`VAR_DEBUG_OPTIONS`) permet d'obtenir rapidement un Pokémon et un combat de test. Les états sauvegardés ne sont
valables que pour la ROM exacte qui les a produits.
