#!/bin/sh
# Kompilacja Strefa-<wersja>.exe (MinGW-w64); wersja z pliku WERSJA
set -eu
cd "$(dirname "$0")"
WERSJA=$(cat WERSJA)
x86_64-w64-mingw32-gcc -O2 -municode -mwindows -static -s strefa.c -o "Strefa-$WERSJA.exe" -lopengl32 -lgdi32 -lwinmm -luser32 -lwinhttp -DSTREFA_WERSJA="L\"$WERSJA\""
