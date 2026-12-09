#!/usr/bin/env python3
"""Generuje serwer/bron_tab.h z tabeli WEAP w arsenal.h (nazwa pomijana). Uzycie: python3 tools/serwer_bron.py"""
import re, sys, os
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(root, 'arsenal.h'), encoding='utf-8').read()
enum = re.search(r'enum \{ W_KNIFE.*?W_COUNT \};', src, re.S).group(0)
names = re.findall(r'\b(W_[A-Z0-9]+)\b', enum)
a = src.index('static const WeaponDef WEAP[W_COUNT] = {')
b = src.index('};', a)
rows = []
for line in src[a if False else src.index('static const WeaponDef WEAP'):b].splitlines():
    m = re.match(r'\s*\{ L"[^"]*",\s*(.*?)\s*\},?\s*$', line)
    if m:
        f = [x.strip().rstrip('f') for x in m.group(1).split(',')]
        assert len(f) == 20, f
        rows.append(f)
assert len(rows) == len(names) - 1, (len(rows), len(names))
out = ['/* bron_tab.h - tabela broni dla serwera (generuje tools/serwer_bron.py z arsenal.h; nie edytowac recznie) */\n',
       'enum { ' + ', '.join(names) + ' };\n',
       'enum { K_KNIFE, K_PISTOL, K_SHOTGUN, K_SMG, K_RIFLE, K_SNIPER, K_MG, K_GRENADE, K_BOMB };\n',
       'typedef struct { int kind, price; float dmg; int pellets; float pen, range, rpm; int automatic, mag, reserve; float reload; int mobility; } SWeap;\n',
       'static const SWeap SW[W_COUNT] = {\n']
for n, r in zip(names, rows):
    kind, price, award, dmg, pel, pen, rng, rpm, aut, mag, res, pack, pp, reload, spread, mv, kick, climb, mob, zoom = r
    F = lambda x: repr(float(x)) + 'f'
    out.append(' /* %s */ { %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s, %s },\n' % (n, kind, price, F(dmg), pel, F(pen), F(rng), F(rpm), aut, mag, res, F(reload), mob))
out.append('};\n')
open(os.path.join(root, 'serwer', 'bron_tab.h'), 'w').write(''.join(out))
print('ok', len(rows))
