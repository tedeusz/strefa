#!/usr/bin/env python3
# Uklady trybu klasycznego: 11 geometrii wzorowanych na prawdziwych mapach CS (Mirage, Dust II, Inferno, Nuke, Cobblestone,
# Santorini, Cache, Vertigo, Ancient, Anubis, Overpass). Wspolrzedne sa moje, ustawione z opisow i nazw miejsc, na siatce 2 m
# (mapy maja po ok. 110-130 m), wiec to przyblizenie topologii, a nie kopia plikow gry: zadne dane ani grafiki z gry nie sa uzyte.
# Kazdy uklad lezy w tools/uklady/<nazwa>.py (opis formatu: ukladlib.py). Ciemni startuja na dole, jasni na gorze.
import os, sys, random
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'uklady'))
import mirage, dust2, inferno, nuke, cobblestone, santorini, cache, vertigo, ancient, anubis, overpass, dom

LAYOUTS = [m.LAYOUT for m in (mirage, dust2, inferno, nuke, cobblestone, santorini, cache, vertigo, ancient, anubis, overpass)]
NCLASSIC = len(LAYOUTS)                          # 11 geometrii z CS; dwunasta (Dom) jest tylko dla mapy Tede
LAYOUTS.append(dom.LAYOUT)

# Losowy (ale zawsze ten sam, ziarno 2137) przydzial 40 map postaci do 11 geometrii; kazda geometria dostaje 3-4 mapy.
def assign(n=40, seed=2137):
    order = list(range(n))
    random.Random(seed).shuffle(order)
    out = {L['name']: [] for L in LAYOUTS}
    for i, idx in enumerate(order):
        out[LAYOUTS[i % NCLASSIC]['name']].append(idx)
    return {k: sorted(v) for k, v in out.items()}

ASSIGN = assign()
# mapy 40-45 (druga seria postaci) dostaja kolejne geometrie bez ruszania przydzialu pierwszych 40
for _i, _k in enumerate((7, 3, 9, 0, 5, 1, 4, 2)):
    ASSIGN[LAYOUTS[_k]['name']] = sorted(ASSIGN[LAYOUTS[_k]['name']] + [40 + _i])

# mapa zawodnika Tede ('Rezydencja', nr 35) dostaje wlasny uklad: dom z ogrodem
TEDE = 35
for _k in ASSIGN: ASSIGN[_k] = [i for i in ASSIGN[_k] if i != TEDE]
ASSIGN['Dom'] = [TEDE]
