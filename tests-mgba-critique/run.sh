#!/usr/bin/env bash
# Point d'entrée unique des tests mGBA.
#
#   tests-mgba-critique/run.sh [ref] [scène|all|list] [base]
#
#   ref    référence git à tester (défaut : origin/fr). La ROM est compilée dans un worktree
#          séparé avec le harnais, puis mise en cache dans .cache/rom-<sha>/.
#   scène  une scène de outils/regression_fr.py (t01_… à t20_…), « all » (défaut) ou « list ».
#          Les scènes historiques de outils/scenes.py se lancent avec le préfixe « s: »
#          (ex. s:c_blender base_post).
#
# Étapes, chacune sautée si déjà faite : outils (setup.sh), ROM (build_rom.sh), savestates
# (make_bases.py), puis scènes. Résultats : resultats/<sha>/ (captures, planches contact).
set -euo pipefail
TESTS="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REF="${1:-origin/fr}"
SCENE="${2:-all}"
BASE="${3:-}"

"$TESTS/outils/setup.sh" >&2
ROM_DIR="$("$TESTS/outils/build_rom.sh" "$REF" | tail -1)"
SHA="$(basename "$ROM_DIR")"; SHA="${SHA#rom-}"
export ROM_DIR
export MGBA_WORK="${MGBA_WORK:-$TESTS/resultats/$SHA}"
mkdir -p "$MGBA_WORK"
ln -sfn "$ROM_DIR" "${MGBA_CACHE:-$TESTS/.cache}/rom-courante"

python3 "$TESTS/outils/make_bases.py"

case "$SCENE" in
  s:*) python3 "$TESTS/outils/scenes.py" "${SCENE#s:}" ${BASE:+"$BASE"} ;;
  *)   python3 "$TESTS/outils/regression_fr.py" "$SCENE" ${BASE:+"$BASE"} ;;
esac
echo "Résultats : $MGBA_WORK" >&2
