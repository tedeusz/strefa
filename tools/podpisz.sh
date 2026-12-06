#!/bin/sh
# Podpisuje Strefa-<wersja>.exe podpisem kodu (Authenticode) lokalnie, u ciebie.
# Klucz prywatny NIGDY nie trafia do repozytorium ani do nikogo innego.
#
# Potrzebne: osslsigncode (Linux: apt install osslsigncode) i certyfikat PODPISYWANIA KODU
# w pliku .pfx. Certyfikat TLS (np. z No-IP, Let's Encrypt) się do tego NIE nadaje.
#
# uzycie:  tools/podpisz.sh Strefa-1.14.exe /sciezka/do/certyfikat.pfx
# haslo do .pfx: zmienna STREFA_PFX_HASLO albo pytanie w terminalu (nie jest zapisywane).
set -e
EXE="$1"; PFX="$2"
[ -f "$EXE" ] && [ -f "$PFX" ] || { echo "uzycie: $0 Strefa-X.exe certyfikat.pfx"; exit 2; }
command -v osslsigncode >/dev/null || { echo "brak osslsigncode (apt install osslsigncode)"; exit 2; }
if [ -z "$STREFA_PFX_HASLO" ]; then
  printf "Haslo do .pfx: "; stty -echo; read -r STREFA_PFX_HASLO; stty echo; echo
fi
export STREFA_PFX_HASLO
# sprawdz, czy certyfikat ma prawo podpisywac kod (Code Signing)
if ! openssl pkcs12 -in "$PFX" -nokeys -passin env:STREFA_PFX_HASLO -legacy 2>/dev/null | openssl x509 -noout -text 2>/dev/null | grep -q "Code Signing"; then
  echo "UWAGA: ten certyfikat nie ma uzycia 'Code Signing'. Windows nie uzna takiego podpisu." >&2
  [ "$STREFA_WYMUS" = 1 ] || exit 3
fi
OUT="${EXE%.exe}-podpisany.exe"
osslsigncode sign -pkcs12 "$PFX" -readpass /dev/stdin \
  -n "Strefa" -h sha256 \
  -ts http://timestamp.digicert.com \
  -in "$EXE" -out "$OUT" <<EOF
$STREFA_PFX_HASLO
EOF
osslsigncode verify -in "$OUT" | tail -n 5
echo "gotowe: $OUT"
unset STREFA_PFX_HASLO
