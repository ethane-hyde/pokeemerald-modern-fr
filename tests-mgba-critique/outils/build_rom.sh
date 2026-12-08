#!/usr/bin/env bash
# Compile la ROM de test (harnais inclus) pour une référence git, sans toucher la copie de travail.
# Usage : outils/build_rom.sh [ref]   (défaut : origin/fr)
# Affiche en dernière ligne le dossier de sortie : .cache/rom-<sha>/ (pokeemerald_modern.gba + .elf)
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TESTS="$(dirname "$HERE")"
REPO="$(git -C "$TESTS" rev-parse --show-toplevel)"
CACHE="${MGBA_CACHE:-$TESTS/.cache}"
REF="${1:-origin/fr}"

case "$REF" in origin/*) git -C "$REPO" fetch -q origin "${REF#origin/}" 2>/dev/null || true ;; esac
SHA="$(git -C "$REPO" rev-parse --short=10 "$REF^{commit}")"
OUT="$CACHE/rom-$SHA"

WT="$CACHE/worktree"   # réutilisé d'une référence à l'autre : la compilation est incrémentale
mkdir -p "$CACHE"
if [ ! -e "$WT/.git" ]; then
  git -C "$REPO" worktree prune
  git -C "$REPO" worktree add -q --detach "$WT" "$SHA"
else
  git -C "$WT" reset -q --hard
  git -C "$WT" clean -fdq          # garde build/ et les outils compilés (ignorés par git)
  git -C "$WT" checkout -q --detach "$SHA"
fi
git -C "$WT" apply "$HERE/harnais-rom.patch"
# Le worktree sert aussi de sources aux scripts Python (constantes, cartes) : il est toujours
# placé sur la référence testée, même quand la ROM est déjà en cache.
if [ -f "$OUT/pokeemerald_modern.gba" ] && [ -f "$OUT/pokeemerald_modern.elf" ]; then
  echo "ROM déjà en cache pour $REF ($SHA)" >&2
  echo "$OUT"; exit 0
fi
echo "Compilation de $REF ($SHA)…" >&2
make -C "$WT" modern -j"$(nproc)" >"$CACHE/build-$SHA.log" 2>&1 || { tail -30 "$CACHE/build-$SHA.log" >&2; exit 1; }
mkdir -p "$OUT"
cp "$WT/pokeemerald_modern.gba" "$WT/pokeemerald_modern.elf" "$OUT/"
git -C "$REPO" log -1 --format='%H %s' "$SHA" > "$OUT/REF.txt"
echo "$OUT"
