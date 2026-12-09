# Patch `.bps` et méthode de test mGBA

On ne distribue **que le patch** : aucune ROM (`.gba`) ne doit être publiée ni commitée.

## 1. Principe

| Élément | Origine |
|---|---|
| ROM de base | **Pokémon Version Émeraude (France)** officielle, ROM propre de la cartouche AGB-BPEF : 16 777 216 octets, CRC32 `A3FDCCB1`, SHA-1 `ca666651374d89ca439007bed54d839eb7bd14d0` |
| ROM cible | `make modern` sur la branche `fr` |
| Patch | `dist/modern-emerald-fr.bps`, format BPS (beat), avec les CRC32 de la base et de la cible |

Pourquoi cette base : un `.bps` peut partir de n'importe quelle ROM, mais il doit partir d'une ROM que les joueurs
possèdent. La version 3.6.1 de Modern Emerald n'existe pas en release officielle, et notre `make modern` de `master`
ne correspond à aucune ROM distribuée (chaîne de compilation différente). La VF officielle d'Émeraude est la ROM la
plus probable chez un joueur français. Le patch contient donc toute la ROM française (≈ 20 Mo) et ne réutilise
presque rien de la base : c'est normal, la base sert surtout de « clé » vérifiée.

Le patch refuse de s'appliquer sur une autre ROM que la base attendue, et la ROM produite est contrôlée par CRC32.
Format compatible avec Floating IPS (Flips), Rom Patcher JS, beat, et le chargement automatique de mGBA.

## 2. Produire le patch

```bash
tools/fr_translation/make_patch.sh chemin/vers/emeraude_fr.gba
```

Le script vérifie le SHA-1 de la ROM de base et refuse toute autre ROM (ROM US/EU, ROM déjà patchée ou modifiée),
construit l'arbre courant, puis écrit :

- `dist/modern-emerald-fr.bps` (≈ 20 Mo, environ 2 minutes de calcul) ;
- `dist/modern-emerald-fr.txt` : commit, tailles, CRC32 et SHA-1 de la base et de la cible.

`dist/` est ignoré par git. La ROM de base ne pouvant être ni commitée ni publiée, le patch se produit en local :
il n'y a plus de workflow GitHub de patch. Le workflow de compilation vérifie toujours que la ROM se construit,
mais ne la publie pas (dépôt public) : il n'en affiche que la taille et le SHA-1 dans le résumé du job.

L'outil `tools/fr_translation/bps.py` (Python 3 sans dépendance) sert aussi seul :

```bash
python3 tools/fr_translation/bps.py create base.gba cible.gba sortie.bps --meta "texte"
python3 tools/fr_translation/bps.py apply  base.gba patch.bps sortie.gba
python3 tools/fr_translation/bps.py info   patch.bps
```

`create` réapplique toujours le patch qu'il vient d'écrire et échoue si la cible n'est pas reproduite à l'octet près.

## 3. Appliquer le patch (joueur)

1. Faire une copie (dump) de sa cartouche **Pokémon Version Émeraude** française. Vérifier si besoin son SHA-1 :
   `ca666651374d89ca439007bed54d839eb7bd14d0` (CRC32 `A3FDCCB1`).
2. Appliquer `modern-emerald-fr.bps` avec Rom Patcher JS (navigateur) ou Floating IPS.
   Avec mGBA, il suffit aussi de nommer le patch comme la ROM (`jeu.gba` + `jeu.bps`) : il est appliqué au lancement.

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
