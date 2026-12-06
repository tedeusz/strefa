#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Okrzyk "widze bombe" (3 na postac: bez miejsca, na A, na B), glosem postaci. Tworzy widze.h i widze.bin.

Uzycie:  python3 tools/widze.py KATALOG_Z_MODELAMI      (w katalogu gry; wymagania jak w tools/okrzyki.py)
Glosy i kolejnosc postaci sa brane z okrzyki.py. Pozostalych nagran ten skrypt nie rusza.
"""
import sys, tempfile

from okrzyki import CHARS, adpcm, check_names, synth, RATE

SEE = {
 'Papież': 'Dzieci, widzę bombę! Błagam, uważajcie.',
 'Biskup': 'Wizytacja! Widzę bombę, bracia!',
 'Król': 'Straż! Widzę bombę, na koń!',
 'Królowa': 'Widzę bombę! Któż ją przyniósł na mój dwór?',
 'Policjant': 'Widzę bombę! Zgłaszam podejrzany ładunek.',
 'Strażak': 'Widzę bombę! Ewakuacja, brachu!',
 'Żołnierz': 'Kontakt! Widzę bombę, kompania w ruch!',
 'Strażniczka': 'Widzę bombę. Nikt mi jej nie wyniesie.',
 'Marynarz': 'Bomba na horyzoncie! Widzę ją, załoga!',
 'Pilot': 'Bomba w zasięgu wzroku, widzę cel.',
 'Lekarka': 'Widzę bombę. To będzie pilny zabieg.',
 'Pielęgniarka': 'Widzę bombę! Bez paniki, kochani.',
 'Ratownik': 'Widzę bombę! Akcja ratunkowa, ruszać!',
 'Kucharz': 'Widzę bombę! Przypali nam całą kuchnię.',
 'Górnik': 'Widzę bombę, kamraci! Szczęść Boże!',
 'Budowlaniec': 'Szefie, widzę bombę! Rozbiórka!',
 'Elektryk': 'Widzę bombę! Wysokie napięcie!',
 'Rolnik': 'Widzę bombę! Takie coś nie wyrośnie.',
 'Listonosz': 'Widzę bombę! Przesyłka niebezpieczna!',
 'Sędzia': 'Widzę bombę. Sąd nakazuje ją zabezpieczyć.',
 'Zakonnica': 'Widzę bombę! Zmiłuj się nad nami.',
 'Astronautka': 'Houston, widzę bombę!',
 'Klaun': 'Hi hi, widzę bombę! Zaraz będzie wybuch śmiechu.',
 'Kominiarz': 'Widzę bombę! Szczęście, że nie w kominie.',
 'Leśnik': 'Widzę bombę! Trop jest świeży.',
 'Programista': 'Widzę bombę! Krytyczny błąd na produkcji.',
 'Thomas Blacksmither': 'No świetnie, widzę bombę. Znowu muszę to mówić ja.',
 'Prostytutka': 'Widzę bombę, skarbie. Ale ognista!',
 'Święty Mikołaj': 'Ho ho ho, widzę bombę! Nie było jej na liście.',
 'Piekarz': 'Widzę bombę! Tylko nie w mojej piekarni.',
 'Pszczelarz': 'Widzę bombę! Uwaga, bo użądli.',
 'Malarz': 'Widzę bombę! Co za mroczny kolor.',
 'Karateka': 'Widzę bombę. Skupcie się, bracia.',
 'Tenisistka': 'Widzę bombę! Piłka meczowa po naszej stronie.',
 'Michael Goat': 'Zespół, widzę bombę! To priorytet na dziś.',
 'Tede': 'Widzę bombę! Odłączcie zasilanie.',
 'Prince': 'Widzę bombę! Kebab może poczekać.',
 'Pezet': 'Widzę bombę. Miał nie być dramatu, a jednak.',
 'Stefan': 'Widzę bombę! To nie błąd, to funkcja.',
 'Mechanik': 'Widzę bombę! Zaraz sprawdzę, czego jej brakuje.',
}


# wersje z miejscem: "widze bombe na A / na B"; Marynarz i Pilot maja inny szyk
OV = {'Marynarz': 'Bomba na {X}! Widzę ją, załoga!', 'Pilot': 'Bomba na {X}, widzę cel.'}


def variant(name, x):
    t = OV[name] if name in OV else SEE[name].replace('idzę bombę', 'idzę bombę na {X}', 1)
    assert '{X}' in t, name
    return t.replace('{X}', x)


def spoken(text):                                   # glos czyta litery: "a" i "be"
    return text.replace(' na A', ' na a').replace(' na B', ' na be')


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    models, voices = sys.argv[1], {}
    check_names()
    assert list(SEE) == [c[0] for c in CHARS], 'kolejnosc postaci inna niz w okrzyki.py'
    blob, rows = bytearray(), []
    with tempfile.TemporaryDirectory() as tmp:
        for name, model, pitch, tempo, fx, _ in CHARS:
            row = []
            for text in (SEE[name], variant(name, 'A'), variant(name, 'B')):
                assert all(ord(ch) < 384 for ch in text), text          # tyle znakow ma czcionka gry
                s = synth(model, pitch, tempo, fx, spoken(text), voices, models, tmp)
                assert 0.4 * RATE < len(s) < 7.0 * RATE, (name, text, len(s) / RATE)
                row.append((text, len(blob), len(s)))
                blob += adpcm(s)
            rows.append((name, row))
    with open('widze.bin', 'wb') as f:
        f.write(blob)
    with open('widze.h', 'w', encoding='utf-8') as f:
        f.write('/* wygenerowane przez tools/widze.py - nie edytowac recznie */\n')
        f.write('enum { SEE_ANY, SEE_A, SEE_B, SEE_KINDS };\n')
        f.write('static const Taunt SEEBOMB[%d][SEE_KINDS] = {      /* at: bajt w widze.bin */\n' % len(rows))
        for name, row in rows:
            f.write(' { /* %s */\n' % name)
            for text, at, n in row:
                f.write('  { L"%s", %d, %d },\n' % (text, at, n))
            f.write(' },\n')
        f.write('};\n')
    print('widze: %d nagran, %.1f MB, najdluzsze %.2f s' % (len(rows) * 3, len(blob) / 1e6, max(n for _, r in rows for *_, n in r) / RATE))


if __name__ == '__main__':
    main()
