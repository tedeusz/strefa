#!/bin/sh
# Kompilacja Strefa-<wersja>.exe (MinGW-w64); wersja z pliku WERSJA
set -eu
cd "$(dirname "$0")"
WERSJA=$(cat WERSJA)
R2=""
case "$WERSJA" in 2.*|3.*) R2="-DSTREFA_R2";; esac      # silnik graficzny 2.0 (r2.h) tylko w wersjach 2.x i wyzej
x86_64-w64-mingw32-gcc -O2 $R2 -municode -mwindows -static -s strefa.c -o "Strefa-$WERSJA.exe" -lopengl32 -lgdi32 -lwinmm -luser32 -lwinhttp -DSTREFA_WERSJA="L\"$WERSJA\""
