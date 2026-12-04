#!/bin/sh
# Kompilacja Strefa.exe (MinGW-w64)
x86_64-w64-mingw32-gcc -O2 -municode -mwindows -static -s strefa.c -o Strefa.exe -lopengl32 -lgdi32 -lwinmm -luser32
