#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Buduje modele broni w Blenderze (modul bpy) i zapisuje bron3d.glb w katalogu gry.
Uzycie (z katalogu gry):  python3 tools/modele/zbuduj.py [podglad_katalog]
Wymaga: pip install bpy (Blender jako modul Pythona). Wynik jest w repozytorium, wiec do zwyklej kompilacji Blender nie jest potrzebny."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from blib import *
import bron1, bron2, bron3, bron4, bron5

def modele():
    return [bron1.glock(), bron2.usp(), bron2.p228(), bron2.deagle(), bron2.fiveseven(), bron2.elite(),
            bron3.m3(), bron3.xm1014(), bron3.mac10(), bron3.tmp(), bron3.mp5(), bron3.ump45(), bron3.p90(),
            bron4.galil(), bron4.famas(), bron4.scout(), bron1.ak(), bron4.m4a1(), bron4.sg552(), bron4.aug(), bron4.awp(), bron4.g3sg1(), bron4.sg550(), bron4.m249(),
            bron5.he(), bron5.flash(), bron5.smoke()]

if __name__ == '__main__':
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'bron3d.glb')
    reset()
    ms = modele()
    objs = finish(ms)
    export_glb(os.path.abspath(out), objs)
    tris = 0
    for o in objs: tris += sum(len(p.vertices) - 2 for p in o.data.polygons)
    print('modele: %d, obiektow: %d, trojkatow ok. %d, plik %d bajtow' % (len(ms), len(objs), tris, os.path.getsize(out)))
    if len(sys.argv) > 1:
        os.makedirs(sys.argv[1], exist_ok=True)
        for m in ms:
            o = [x for x in objs if x.name.startswith(m.name + '.')]
            render(os.path.join(sys.argv[1], m.name + '.png'), o, 'side', center=(0, -0.04, -0.12), size=1.1, res=(700, 360), samples=10)
