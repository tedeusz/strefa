#!/usr/bin/env python3
"""Pakuje glowy postaci (h00.glb .. hNN.glb z tools/glowy/mkhead.py) do glowy.bin:
uint32 liczba, potem dla kazdej glowy uint32 przesuniecie i uint32 rozmiar (little endian), potem dane.
Uzycie: python3 tools/pakuj_glowy.py katalog_z_glb glowy.bin"""
import struct, sys, os
d, out = sys.argv[1], sys.argv[2]
files = []
i = 0
while os.path.exists(os.path.join(d, "h%02d.glb" % i)):
    files.append(open(os.path.join(d, "h%02d.glb" % i), "rb").read()); i += 1
head = 4 + 8 * len(files)
buf = struct.pack("<I", len(files)); off = head
for f in files:
    buf += struct.pack("<II", off, len(f)); off += len(f)
open(out, "wb").write(buf + b"".join(files))
print(len(files), "glow,", off, "bajtow")
