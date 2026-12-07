#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Okrzyki o bombie, glosem postaci (7 na postac): widze bombe (bez miejsca, na A, na B), podnioslem, wyrzucilem, zginalem (bomba lezy), super radosc po zabiciu przedmiotem po wlasnej smierci. Tworzy widze.h i widze.bin.

Uzycie:  python3 tools/widze.py KATALOG_Z_MODELAMI      (w katalogu gry; wymagania jak w tools/okrzyki.py)
Glosy i kolejnosc postaci sa brane z okrzyki.py. Pozostalych nagran ten skrypt nie rusza.
"""
import sys, tempfile

from okrzyki import CHARS, START_NEW, REPLACE, adpcm, args, check_names, old_blob, synth, write_rows, RATE

SEE = {
 'Papież': 'Dzieci, widzę bombę! Błagam, uważajcie.',
 'Biskup': 'Wizytacja! Widzę bombę, bracia!',
 'Król': 'Straż! Widzę bombę, na koń!',
 'Królowa': 'Widzę bombę! Któż ją przyniósł na mój dwór?',
 'Policjant': 'Widzę bombę! Zgłaszam podejrzany ładunek.',
 'Strażak': 'Widzę bombę! Ewakuacja, brachu!',
 'Żołnierz': 'Kontakt! Widzę bombę, kompania w ruch!',
 'Żul': 'Widzę bombę, szefie! Ale jakaś głośna.',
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
 'Tomek': 'Widzę bombę! Zgłaszam incydent krytyczny.',
 'Marek': 'Widzę bombę. Według moich obliczeń, jest groźna.',
 'Katarzyna': 'Widzę bombę! Zwołuję konferencję prasową.',
 'Krzychu': 'Widzę bombę! To nie błąd, to funkcja!',
 'Żona Krzycha': 'Widzę bombę. Ktoś znowu zostawił bałagan.',
 'PeeDee': 'Widzę bombę! Namierzam cel, panowie.',
 'Michał': 'Widzę bombę. Proszę nie panikować i mówić poprawnie.',
 'Prezydent': 'Widzę bombę. Zachowajmy spokój i porządek.'
}

PICK = {
 'Papież': 'Błogosławię ten ciężar. Mam bombę.',
 'Biskup': 'Mam bombę, bracia. Niech Bóg mnie prowadzi.',
 'Król': 'Bomba w mych rękach! Naprzód, rycerze!',
 'Królowa': 'Bomba należy teraz do mnie.',
 'Policjant': 'Mam bombę. Dowód w sprawie zabezpieczony.',
 'Strażak': 'Mam bombę, brachu! Zaraz ją ugasimy.',
 'Żołnierz': 'Mam bombę! Osłaniać mnie, kompania!',
 'Żul': 'Mam bombę, szefie, ale to nie moja torba.',
 'Marynarz': 'Mam bombę na pokładzie! Pełną parą!',
 'Pilot': 'Mam bombę na pokładzie, kurs na cel.',
 'Lekarka': 'Mam bombę. Wynoszę pacjenta na stół.',
 'Pielęgniarka': 'Mam bombę, kochani. Ostrożnie z nią.',
 'Ratownik': 'Mam bombę! Ruszamy, osłaniajcie mnie!',
 'Kucharz': 'Mam bombę! Gorąca jak patelnia.',
 'Górnik': 'Mam bombę, kamraci! Szczęść Boże!',
 'Budowlaniec': 'Szefie, mam bombę! Zaraz coś rozbierzemy.',
 'Elektryk': 'Mam bombę! Trzymam pod napięciem.',
 'Rolnik': 'Mam bombę! Ciężka jak worek ziemniaków.',
 'Listonosz': 'Mam przesyłkę! Bomba do doręczenia.',
 'Sędzia': 'Mam bombę. Dowód przyjęty do akt.',
 'Zakonnica': 'Mam bombę. Zmiłuj się, Panie.',
 'Astronautka': 'Houston, mam bombę na pokładzie.',
 'Klaun': 'Hi hi, mam bombę! Będzie huk!',
 'Kominiarz': 'Mam bombę! To na szczęście.',
 'Leśnik': 'Mam bombę. Idę cicho jak po lesie.',
 'Programista': 'Mam bombę. Zaraz wdrożę na produkcję.',
 'Thomas Blacksmither': 'Świetnie, to ja mam bombę. Jak zwykle.',
 'Prostytutka': 'Mam bombę, skarbie. Gorący towar.',
 'Święty Mikołaj': 'Ho ho ho, mam bombę! Prezent dla Jasnych.',
 'Piekarz': 'Mam bombę! Gorąca jak świeży chleb.',
 'Pszczelarz': 'Mam bombę! Niosę ją jak ul, z szacunkiem.',
 'Malarz': 'Mam bombę. To będzie mój szczyt sztuki.',
 'Karateka': 'Mam bombę. Spokój i skupienie.',
 'Tenisistka': 'Mam bombę! Serwis w moich rękach.',
 'Michael Goat': 'Zespół, mam bombę. Biorę to na siebie.',
 'Tede': 'Mam bombę! Dźwigam to na plecach.',
 'Prince': 'Mam bombę! Kebab poczeka.',
 'Pezet': 'Mam bombę. Ciężar na barkach, jak zawsze.',
 'Stefan': 'Mam bombę! Przynajmniej się kompiluje.',
 'Mechanik': 'Mam bombę! Zaraz zajrzę pod maskę.',
 'Tomek': 'Mam bombę. Wdrażam ją na produkcję.',
 'Marek': 'Mam bombę. Niosę ją ostrożnie, jak dowód.',
 'Katarzyna': 'Mam bombę. Ostatni komunikat przed wybuchem.',
 'Krzychu': 'Mam bombę! Najlepszy test w moim życiu.',
 'Żona Krzycha': 'Mam bombę. Sprzątam, skoro nikt inny nie chce.',
 'PeeDee': 'Mam bombę. Zeskakuję z nią na miejsce.',
 'Michał': 'Mam bombę. Wolałbym siedzieć w domu.',
 'Prezydent': 'Mam bombę. Biorę to na siebie.'
}

THROW = {
 'Papież': 'Porzucam ten ciężar. Bomba leży.',
 'Biskup': 'Wyrzuciłem bombę, bracia. Niech ktoś ją weźmie.',
 'Król': 'Precz z bombą! Niech ją podniosą moi ludzie.',
 'Królowa': 'Wyrzuciłam bombę. Niech ją ktoś posprząta.',
 'Policjant': 'Bomba odłożona. Zabezpieczcie ją.',
 'Strażak': 'Rzucam bombę, brachu! Podnoście ją!',
 'Żołnierz': 'Bomba na ziemi! Ktoś ją bierze!',
 'Żul': 'Odkładam bombę. Niech ktoś jej popilnuje, ja idę po piwo.',
 'Marynarz': 'Bomba za burtę! Znaczy na ziemię!',
 'Pilot': 'Zrzuciłem bombę. Podnieść ją, załoga.',
 'Lekarka': 'Odkładam bombę. Ktoś przejmie pacjenta.',
 'Pielęgniarka': 'Odłożyłam bombę, kochani. Zabierzcie ją.',
 'Ratownik': 'Bomba leży! Niech ktoś ją podniesie!',
 'Kucharz': 'Odkładam bombę, za gorąca! Bierzcie ją.',
 'Górnik': 'Zostawiłem bombę, kamraci! Podnieście ją!',
 'Budowlaniec': 'Szefie, rzuciłem bombę! Ktoś ją weźmie.',
 'Elektryk': 'Odłączyłem się od bomby. Leży na ziemi.',
 'Rolnik': 'Rzuciłem bombę na ziemię. Ktoś ją zbierze.',
 'Listonosz': 'Przesyłka na ziemi! Odbierzcie bombę!',
 'Sędzia': 'Bomba odłożona do akt. Niech ją ktoś weźmie.',
 'Zakonnica': 'Odkładam bombę. Niech ją ktoś weźmie, Panie.',
 'Astronautka': 'Houston, bomba odłączona. Leży na ziemi.',
 'Klaun': 'Hi hi, rzuciłem bombę! Kto złapie?',
 'Kominiarz': 'Bomba na ziemi! Ktoś ją podnosi?',
 'Leśnik': 'Zostawiłem bombę na ściółce. Zabierzcie ją.',
 'Programista': 'Zrobiłem rollback. Bomba leży, ktoś ją weźmie.',
 'Thomas Blacksmither': 'No dobra, rzucam bombę. Niech ktoś inny dźwiga.',
 'Prostytutka': 'Rzuciłam bombę, skarbie. Niech ktoś ją weźmie.',
 'Święty Mikołaj': 'Ho ho ho, prezent na ziemi! Zabierzcie bombę.',
 'Piekarz': 'Odłożyłem bombę. Niech ktoś ją weźmie z pieca.',
 'Pszczelarz': 'Zostawiłem bombę. Podnieście ją ostrożnie.',
 'Malarz': 'Rzuciłem bombę na płótno ziemi. Weźcie ją.',
 'Karateka': 'Odkładam bombę. Niech ją ktoś podniesie.',
 'Tenisistka': 'Podaję bombę! Leży na ziemi, bierzcie.',
 'Michael Goat': 'Zespół, bomba leży. Ktoś ją przejmuje.',
 'Tede': 'Odkładam bombę, ziomki. Ktoś ją podnosi?',
 'Prince': 'Rzuciłem bombę! Ktoś ją weźmie, kebab czeka.',
 'Pezet': 'Odkładam bombę. Niech ktoś wreszcie ją weźmie.',
 'Stefan': 'Bomba leży. To nie błąd, tak miało być.',
 'Mechanik': 'Odłożyłem bombę na warsztat. Zabierzcie ją.',
 'Tomek': 'Odkładam bombę. Niech ktoś ją zdeployuje.',
 'Marek': 'Odkładam bombę. Niech ją ktoś zbada.',
 'Katarzyna': 'Odkładam bombę. Proszę, bez komentarza.',
 'Krzychu': 'Odkładam bombę, tylko jej nie kopcie, panie!',
 'Żona Krzycha': 'Odkładam bombę. Znów po was sprzątam.',
 'PeeDee': 'Odkładam bombę. Lądowanie zaliczone.',
 'Michał': 'Odkładam bombę. Niech ktoś ją weźmie, ja tego nie lubię.',
 'Prezydent': 'Odkładam bombę. Niech zajmie się nią ktoś zaufany.'
}

LOST = {
 'Papież': 'Odchodzę do Pana! Bomba leży, podnieście ją!',
 'Biskup': 'Zginąłem, bracia! Bomba leży na ziemi!',
 'Król': 'Król nie żyje! Bomba leży, podnieście ją!',
 'Królowa': 'Padłam! Bomba leży, nie zmarnujcie jej.',
 'Policjant': 'Padłem! Bomba leży, zabezpieczyć teren.',
 'Strażak': 'Padłem, brachu! Bomba leży, bierzcie ją!',
 'Żołnierz': 'Zginąłem! Bomba leży, ktoś ją bierze!',
 'Żul': 'Zginąłem, szefie. Bomba leży, bierzcie ją.',
 'Marynarz': 'Tonę! Bomba leży na ziemi, załoga!',
 'Pilot': 'Zostałem zestrzelony! Bomba leży.',
 'Lekarka': 'Pacjent nie żyje, to ja. Bomba leży.',
 'Pielęgniarka': 'Padłam, kochani! Bomba leży, podnieście ją!',
 'Ratownik': 'Oberwałem! Bomba leży, ratujcie ją!',
 'Kucharz': 'Przypaliłem się! Bomba leży, bierzcie ją!',
 'Górnik': 'Zasypało mnie, kamraci! Bomba leży!',
 'Budowlaniec': 'Szefie, zginąłem! Bomba leży na budowie!',
 'Elektryk': 'Prąd mnie trafił! Bomba leży, bierzcie ją!',
 'Rolnik': 'Padłem w polu! Bomba leży, zbierzcie ją!',
 'Listonosz': 'Nie dowiozłem! Bomba leży, odbierzcie przesyłkę!',
 'Sędzia': 'Wyrok wykonany na mnie! Bomba leży.',
 'Zakonnica': 'Zmiłuj się! Padłam, bomba leży!',
 'Astronautka': 'Houston, mamy problem! Bomba leży.',
 'Klaun': 'Hi hi, padłem! Bomba leży, kto łapie?',
 'Kominiarz': 'Spadłem z komina! Bomba leży, bierzcie ją!',
 'Leśnik': 'Padłem w lesie! Bomba leży na ściółce.',
 'Programista': 'Crash! Bomba leży, zróbcie restart.',
 'Thomas Blacksmither': 'No pięknie, zginąłem. Bomba leży, weźcie ją.',
 'Prostytutka': 'Padłam, skarbie! Bomba leży, bierzcie ją.',
 'Święty Mikołaj': 'Ho ho ho, padłem! Bomba leży, bierzcie ją!',
 'Piekarz': 'Wypadłem z pieca! Bomba leży, bierzcie ją!',
 'Pszczelarz': 'Użądlili mnie! Bomba leży, ostrożnie!',
 'Malarz': 'Moje dzieło skończone! Bomba leży.',
 'Karateka': 'Padłem w walce. Bomba leży, podnieście ją.',
 'Tenisistka': 'Piłka meczowa dla nich! Bomba leży!',
 'Michael Goat': 'Zespół, jestem martwy. Bomba leży, przejmijcie ją.',
 'Tede': 'Zginąłem, ziomki! Bomba leży, bierzcie ją!',
 'Prince': 'Padłem! Bomba leży, kebab później!',
 'Pezet': 'No to koniec. Bomba leży, weźcie ją.',
 'Stefan': 'Zginąłem, to nie błąd! Bomba leży.',
 'Mechanik': 'Silnik stanął! Bomba leży, bierzcie ją.',
 'Tomek': 'Zginąłem. Bomba leży, przejmijcie ją.',
 'Marek': 'Zginąłem. Bomba leży, bierzcie ją, panowie.',
 'Katarzyna': 'Zginęłam. Bomba leży, bierzcie ją, proszę.',
 'Krzychu': 'Padłem, panie, ale bomba leży, bierzcie!',
 'Żona Krzycha': 'Zginęłam przez was. Bomba leży, weźcie ją.',
 'PeeDee': 'Trafili mnie. Bomba leży, kto ją niesie?',
 'Michał': 'Zginąłem. Bomba leży, proszę ją podnieść.',
 'Prezydent': 'Zginąłem. Bomba leży, proszę ją zabezpieczyć.'
}


JOY = {
 'Papież': 'Cud! Zza grobu, a trafiłem! Alleluja!',
 'Biskup': 'Zza światów, a trafiony! Chwała na wysokości!',
 'Król': 'Nawet po śmierci królewska ręka nie chybia! Ha!',
 'Królowa': 'Zza grobu, a z klasą! Padnij mi do stóp, ha ha!',
 'Policjant': 'Trafiony po mojej śmierci! Ha, areszt wieczysty!',
 'Strażak': 'Hu ha! Zza grobu, a ugasiłem drania!',
 'Żołnierz': 'Zza grobu, a cel zniszczony! Hurra!',
 'Żul': 'Zza grobu, a trafiłem! Polej, kolego!',
 'Marynarz': 'Hej ho! Na dnie, a harpun trafił! Ha ha!',
 'Pilot': 'Zestrzelony, a zestrzeliłem! Cel zniszczony, tak jest!',
 'Lekarka': 'Zgon stwierdzony, i to nie mój! Brawo ja!',
 'Pielęgniarka': 'Zza grobu, kochani! Ale mu dołożyłam!',
 'Ratownik': 'Nie żyję, a trafiłem! Akcja ratunkowa odwołana, ha!',
 'Kucharz': 'Po śmierci, a smaczny kąsek! Wołam: dokładka!',
 'Górnik': 'Zasypało mnie, a ja wam jeszcze dołożyłem! Szczęść Boże!',
 'Budowlaniec': 'Szefie, zza grobu, a robota zrobiona! Ha ha!',
 'Elektryk': 'Zwarcie po śmierci! Prąd ich trafił, ha!',
 'Rolnik': 'Zza grobu, a plon zebrany! Ha ha ha!',
 'Listonosz': 'Dostarczone po mojej śmierci! Polecony, ha!',
 'Sędzia': 'Wyrok ogłoszony zza grobu! Winny, ha ha!',
 'Zakonnica': 'Zmiłuj się nad nim! Ale ja się cieszę, ha ha!',
 'Astronautka': 'Houston, trafiłam! Z tamtej strony kosmosu, ha!',
 'Klaun': 'Hi hi hi! Trafiłem po śmierci! To dopiero numer!',
 'Kominiarz': 'Szczęście! Zza grobu, prosto w sadzę, ha!',
 'Leśnik': 'Zza grobu, a trop doprowadził do celu! Ha!',
 'Programista': 'Zaliczone po crashu! Deploy zza grobu, ha ha!',
 'Thomas Blacksmither': 'Hah, no proszę. Zza grobu, a nadal skuteczny.',
 'Prostytutka': 'Zza grobu, skarbie, a trafiłam! Mmm, super!',
 'Święty Mikołaj': 'Ho ho ho! Prezent zza grobu doszedł do celu!',
 'Piekarz': 'Zza grobu, a chrupiące! Gorący numer, ha!',
 'Pszczelarz': 'Zza grobu, a użądliłem! Bzzz, ha ha!',
 'Malarz': 'Moje ostatnie dzieło! Mistrzowski pociągnięcie, ha ha!',
 'Karateka': 'Nawet po śmierci cios dotarł. Oss!',
 'Tenisistka': 'As serwisowy zza grobu! Gem, set i mecz!',
 'Michael Goat': 'Zespół, cel osiągnięty zza grobu. Wynik rewelacyjny!',
 'Tede': 'Zza grobu, ziomki, a trafiłem! Mocny numer!',
 'Prince': 'Zza grobu, a kebab w dłoni! Ale się trafiło!',
 'Pezet': 'Zza grobu, a trafione. Punkt dla mnie, ziomek.',
 'Stefan': 'Zza grobu, a trafiłem! To nie błąd, to talent!',
 'Mechanik': 'Zgasł mi silnik, ale ten też! Naprawa nie będzie potrzebna!',
 'Tomek': 'Zza grobu, a trafiłem! Pełna dostępność.',
 'Marek': 'Zza grobu, a trafiłem. Dowód zakończony.',
 'Katarzyna': 'Zza grobu, a trafiłam! Gotowy nagłówek.',
 'Krzychu': 'Zza grobu, a trafiłem! Kapelusz się przydał!',
 'Żona Krzycha': 'Zza grobu, a trafiłam. Porządek musi być.',
 'PeeDee': 'Zza grobu, a trafiłem. Taniec zwycięstwa!',
 'Michał': 'Zza grobu, a trafiłem. Poprawiłem cię.',
 'Prezydent': 'Zza grobu, a trafiłem. Historia lubi takie zwroty.'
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
    models, append = args()
    voices = {}
    check_names()
    assert list(SEE) == [c[0] for c in CHARS] == list(PICK) == list(THROW) == list(LOST) == list(JOY), 'kolejnosc postaci inna niz w okrzyki.py'
    blob, rows = old_blob('widze.bin', append), []
    base = len(blob)
    with tempfile.TemporaryDirectory() as tmp:
        for index, (name, model, pitch, tempo, fx, _) in enumerate(CHARS):
            if append and index < START_NEW and index not in REPLACE:
                continue
            row = []
            for text in (SEE[name], variant(name, 'A'), variant(name, 'B'), PICK[name], THROW[name], LOST[name], JOY[name]):
                assert all(ord(ch) < 384 for ch in text), text          # tyle znakow ma czcionka gry
                s = synth(model, pitch, tempo, fx, spoken(text), voices, models, tmp)
                assert 0.4 * RATE < len(s) < 7.0 * RATE, (name, text, len(s) / RATE)
                row.append((text, len(blob), len(s)))
                blob += adpcm(s)
            rows.append((name, row))
    if append:
        write_rows('widze.bin', 'widze.h', blob, base, rows, 'SEEBOMB[%d][SEE_KINDS]' % START_NEW, 'SEEBOMB[%d][SEE_KINDS]' % len(CHARS))
        print('dopisano postaci %d' % len(rows))
        return
    with open('widze.bin', 'wb') as f:
        f.write(blob)
    with open('widze.h', 'w', encoding='utf-8') as f:
        f.write('/* wygenerowane przez tools/widze.py - nie edytowac recznie */\n')
        f.write('enum { SEE_ANY, SEE_A, SEE_B, BMB_PICK, BMB_THROW, BMB_LOST, BMB_JOY, SEE_KINDS };\n')
        f.write('static const Taunt SEEBOMB[%d][SEE_KINDS] = {      /* at: bajt w widze.bin */\n' % len(rows))
        for name, row in rows:
            f.write(' { /* %s */\n' % name)
            for text, at, n in row:
                f.write('  { L"%s", %d, %d },\n' % (text, at, n))
            f.write(' },\n')
        f.write('};\n')
    print('widze: %d nagran, %.1f MB, najdluzsze %.2f s' % (len(rows) * 7, len(blob) / 1e6, max(n for _, r in rows for *_, n in r) / RATE))


if __name__ == '__main__':
    main()
