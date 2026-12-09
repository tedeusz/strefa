#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Usuwa z paczki nagran (np. okrzyki.bin) bajty, do ktorych nie prowadzi zaden wiersz w naglowku (np. po zastapieniu postaci),
i przelicza przesuniecia w naglowku. Dlugosc nagrania IMA ADPCM to (n + 1) / 2 bajtow.

Uzycie:  python3 tools/zageszczaj.py okrzyki   (w katalogu gry; zmienia okrzyki.h i okrzyki.bin)
"""
import re, sys

RX = re.compile(r'(\{ L".*", )(\d+)(, )(\d+)( \})')


def main():
    name = sys.argv[1]
    h = open(name + '.h', encoding='utf-8').read()
    blob = open(name + '.bin', 'rb').read()
    clips = sorted({(int(m.group(2)), int(m.group(4))) for m in RX.finditer(h)})
    new, out, pos = {}, bytearray(), 0
    for at, n in clips:
        size = (n + 1) // 2
        assert at >= pos - 0 or at in new, 'nakladajace sie nagrania'
        new[at] = len(out)
        out += blob[at:at + size]
        pos = at + size
    h2 = RX.sub(lambda m: '%s%d%s%s%s' % (m.group(1), new[int(m.group(2))], m.group(3), m.group(4), m.group(5)), h)
    open(name + '.h', 'w', encoding='utf-8').write(h2)
    open(name + '.bin', 'wb').write(bytes(out))
    print('%s: %d -> %d bajtow (usunieto %d)' % (name, len(blob), len(out), len(blob) - len(out)))


main()
