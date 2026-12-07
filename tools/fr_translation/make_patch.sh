#!/usr/bin/env bash
# Produit le patch BPS de la traduction française.
#
#   ROM de base  = `make modern` sur la branche master (Modern Emerald anglais, identique à upstream)
#   ROM cible    = `make modern` sur l'arbre courant (branche fr)
#   Sortie       = dist/modern-emerald-fr.bps (+ dist/modern-emerald-fr.txt avec les CRC32)
#
# Usage : tools/fr_translation/make_patch.sh [référence_de_base]   (défaut : origin/master)
# Variables : JOBS (parallélisme de make, défaut nproc), KEEP_WORKTREE=1 pour garder l'arbre de base.
# Seul le patch se distribue : aucune ROM ne doit être publiée ni commitée.
set -euo pipefail

BASE_REF="${1:-origin/master}"
JOBS="${JOBS:-$(nproc)}"
ROOT="$(git rev-parse --show-toplevel)"
DIST="$ROOT/dist"
WT="$(mktemp -d "${TMPDIR:-/tmp}/mefr-base.XXXXXX")"

cleanup() {
    if [ "${KEEP_WORKTREE:-0}" != "1" ]; then
        git -C "$ROOT" worktree remove --force "$WT" >/dev/null 2>&1 || rm -rf "$WT"
    fi
}
trap cleanup EXIT

cd "$ROOT"
git rev-parse --verify --quiet "$BASE_REF^{commit}" >/dev/null || git fetch origin master
BASE_SHA="$(git rev-parse --short "$BASE_REF")"
FR_SHA="$(git rev-parse --short HEAD)"
DIRTY=""
git diff --quiet HEAD -- . ':!dist' || DIRTY="-modifié"

echo "==> ROM de base : $BASE_REF ($BASE_SHA)"
git worktree add --detach --force "$WT" "$BASE_REF" >/dev/null
make -C "$WT" tools -j"$JOBS" >/dev/null
make -C "$WT" modern -j"$JOBS" >/dev/null

echo "==> ROM française : HEAD ($FR_SHA$DIRTY)"
make -C "$ROOT" tools -j"$JOBS" >/dev/null
make -C "$ROOT" modern -j"$JOBS" >/dev/null

mkdir -p "$DIST"
META="Modern Emerald FR $FR_SHA$DIRTY (base master $BASE_SHA)"
python3 "$ROOT/tools/fr_translation/bps.py" create \
    "$WT/pokeemerald_modern.gba" "$ROOT/pokeemerald_modern.gba" \
    "$DIST/modern-emerald-fr.bps" --meta "$META"

{
    echo "$META"
    python3 "$ROOT/tools/fr_translation/bps.py" info "$DIST/modern-emerald-fr.bps"
    echo "sha1 base  : $(sha1sum "$WT/pokeemerald_modern.gba" | cut -d' ' -f1)"
    echo "sha1 cible : $(sha1sum "$ROOT/pokeemerald_modern.gba" | cut -d' ' -f1)"
} > "$DIST/modern-emerald-fr.txt"
cat "$DIST/modern-emerald-fr.txt"
