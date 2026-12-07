# Scripts du Lot 0

Scripts qui ont produit le Lot 0 (import vanille depuis `qigast/pokeemeraude`
et passage en casse mixte). Ils sont gardés pour pouvoir refaire ou auditer
l'opération ; ils ne servent pas au travail courant de traduction.

Ordre d'exécution, depuis la racine du dépôt (branche `fr`) :

```bash
# Clones nécessaires (lecture seule) :
#   master  : ce dépôt, branche master (texte anglais de Modern Emerald)
#   pret    : https://github.com/pret/pokeemerald
#   qigast  : https://github.com/qigast/pokeemeraude
#   an-array-of-french-words : https://github.com/words/an-array-of-french-words
L=tools/fr_translation/lot0
python3 $L/plan_import.py . master pret qigast --apply     # dialogues data/**/*.inc
python3 $L/src_import.py  . master pret qigast --apply     # chaînes src/ nommées
python3 $L/restore_en.py  . master                         # anglais remis dans la casse de ME
python3 $L/trainers.py    . master pret qigast             # noms de Dresseurs
python3 $L/pos_import.py  . master pret qigast --apply     # décorations, concours, etc.
python3 $L/ftrainers.py   . master pret qigast             # Dresseurs de la Zone de Combat
ME_MASTER=master FR_WORDS=an-array-of-french-words/index.json python3 $L/mixed_case.py . --apply
ME_MASTER=master FR_WORDS=an-array-of-french-words/index.json python3 $L/initial_accents.py . --apply
python3 $L/remaining.py . master qigast                    # reste à traduire, par fichier
```

Sans `--apply`, `plan_import.py`, `src_import.py`, `pos_import.py`, `mixed_case.py`
et `initial_accents.py` n'écrivent rien et affichent seulement leurs comptes.
