#!/usr/bin/env bash
# Produit le patch BPS de Modern Emerald FR à partir de la ROM officielle Pokémon Version Émeraude (France).
#
#   ROM de base  = Pokémon Version Émeraude (France), code AGB-BPEF, ROM propre (No-Intro)
#                  16 777 216 octets, CRC32 A3FDCCB1, SHA-1 ca666651374d89ca439007bed54d839eb7bd14d0
#   ROM cible    = `make modern` sur l'arbre courant (branche fr)
#   Sortie       = dist/modern-emerald-fr.bps (+ dist/modern-emerald-fr.txt avec CRC32 et SHA-1)
#
# Usage : tools/fr_translation/make_patch.sh chemin/vers/emeraude_fr.gba
#         (ou BASE_ROM=chemin/vers/emeraude_fr.gba tools/fr_translation/make_patch.sh)
# Variables : JOBS (parallélisme de make, défaut nproc).
#
# La ROM de base doit venir de la cartouche du joueur : elle n'est jamais commitée ni publiée,
# et le script refuse toute autre ROM (SHA-1 différent : ROM US, ROM déjà patchée, en-tête modifié…).
# Seul le patch se distribue.
set -euo pipefail

EXPECTED_SHA1="ca666651374d89ca439007bed54d839eb7bd14d0"
EXPECTED_SIZE=16777216
BASE_ROM="${1:-${BASE_ROM:-}}"
JOBS="${JOBS:-$(nproc)}"
ROOT="$(git rev-parse --show-toplevel)"
DIST="$ROOT/dist"

if [ -z "$BASE_ROM" ]; then
    echo "Usage : $0 chemin/vers/emeraude_fr.gba" >&2
    echo "ROM attendue : Pokémon Version Émeraude (France), SHA-1 $EXPECTED_SHA1" >&2
    exit 2
fi
if [ ! -f "$BASE_ROM" ]; then
    echo "ROM de base introuvable : $BASE_ROM" >&2
    exit 2
fi

SIZE="$(wc -c < "$BASE_ROM" | tr -d ' ')"
SHA1="$(sha1sum "$BASE_ROM" | cut -d' ' -f1)"
if [ "$SHA1" != "$EXPECTED_SHA1" ]; then
    echo "ROM de base refusée : SHA-1 $SHA1 ($SIZE octets)." >&2
    echo "Attendu : Pokémon Version Émeraude (France) propre, SHA-1 $EXPECTED_SHA1 ($EXPECTED_SIZE octets)." >&2
    echo "Vérifiez qu'il s'agit bien de la VF (et non de la ROM US/EU), sans patch ni en-tête modifié." >&2
    exit 1
fi

cd "$ROOT"
FR_SHA="$(git rev-parse --short HEAD)"
DIRTY=""
git diff --quiet HEAD -- . ':!dist' || DIRTY="-modifié"

echo "==> ROM de base : Pokémon Version Émeraude (France), SHA-1 vérifié"
echo "==> ROM française : HEAD ($FR_SHA$DIRTY)"
make -C "$ROOT" tools -j"$JOBS" >/dev/null
make -C "$ROOT" modern -j"$JOBS" >/dev/null

mkdir -p "$DIST"
META="Modern Emerald FR $FR_SHA$DIRTY (base Pokémon Version Émeraude France, SHA-1 $EXPECTED_SHA1)"
python3 "$ROOT/tools/fr_translation/bps.py" create \
    "$BASE_ROM" "$ROOT/pokeemerald_modern.gba" \
    "$DIST/modern-emerald-fr.bps" --meta "$META"

{
    echo "$META"
    python3 "$ROOT/tools/fr_translation/bps.py" info "$DIST/modern-emerald-fr.bps"
    echo "sha1 base  : $SHA1 (Pokémon Version Émeraude, France)"
    echo "sha1 cible : $(sha1sum "$ROOT/pokeemerald_modern.gba" | cut -d' ' -f1)"
} > "$DIST/modern-emerald-fr.txt"
cat "$DIST/modern-emerald-fr.txt"
