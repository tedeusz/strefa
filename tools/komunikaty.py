#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Podziekowania za pomszczenie (3 na postac) i komunikaty o bombie glosem "z nieba".

Uzycie:  python3 tools/komunikaty.py KATALOG_Z_MODELAMI      (w katalogu gry; tworzy komunikaty.h i komunikaty.bin)
Wymaga tego samego co tools/okrzyki.py (piper-tts, ffmpeg, trzy modele pl_PL) oraz numpy i scipy.
Glosy i kolejnosc postaci sa brane z okrzyki.py. Pozostalych nagran ten skrypt nie rusza.
"""
import sys, tempfile

from okrzyki import CHARS, RATE, D, START_NEW, REPLACE, adpcm, args, check_names, old_blob, synth, write_rows

N = 3

DZIEKI = {
 'Papież': ['Bóg zapłać za pomoc, dziecko.', 'Błogosławię cię za tę przysługę.', 'Dzięki. Wspomnę cię w modlitwie.'],
 'Biskup': ['Bóg zapłać. Masz dyspensę od tacy.', 'Piękny uczynek, dziękuję.', 'Za tę pomoc należy ci się odpust.'],
 'Król': ['Korona dziękuje za wierną służbę!', 'Nadaję ci tytuł szlachecki. Dzięki!', 'Król nie zapomni tej pomocy.'],
 'Królowa': ['Doceniam. Dostaniesz order.', 'Jakie to szarmanckie, dziękuję.', 'Nasz dwór jest ci wdzięczny.'],
 'Policjant': ['Dzięki za wsparcie, patrol zamknięty.', 'Piękna interwencja, dzięki!', 'Wpiszę ci pochwałę do raportu.'],
 'Strażak': ['Dzięki, pożar ugaszony!', 'Dobra asekuracja, brachu.', 'Stawiam ci kawę w remizie.'],
 'Żołnierz': ['Dziękuję za wsparcie ogniowe!', 'Dobra robota, należy ci się przepustka.', 'Dzięki, kompania nie zapomni.'],
 'Żul': ['Dzięki, szefie, będzie za to flaszka.', 'Bóg zapłać, bracie, polecam się.', 'Dobry z ciebie człowiek, dzięki.'],
 'Kamil': ['Dzięki, kurwa, uratowałeś mi dupę!', 'Wielkie dzięki, stawiam piwo po deployu.', 'No kurwa, dzięki, ziomek.'],
 'Pilot': ['Dzięki za osłonę, bez odbioru.', 'Wzorowa asysta, dziękuję.', 'Masz u mnie miejsce w pierwszej klasie.'],
 'Lekarka': ['Dziękuję, zabieg dokończony.', 'Dzięki za asystę przy operacji.', 'Wypiszę ci za to zdrowy urlop.'],
 'Pielęgniarka': ['Dzięki za pomoc na dyżurze.', 'Jesteś na medal, dziękuję.', 'Za to dostaniesz zastrzyk bez bólu.'],
 'Ratownik': ['Dzięki, szybka pomoc!', 'Dobrze zabezpieczone, dziękuję.', 'Akcja udana, dzięki za wsparcie.'],
 'Kucharz': ['Dzięki, danie dokończone!', 'Porcja pierogów dla ciebie.', 'Dobrze doprawione, dziękuję.'],
 'Górnik': ['Bóg zapłać, kamracie!', 'Dzięki za podporę w szychcie.', 'Po fajrancie stawiam, dzięki.'],
 'Budowlaniec': ['Dzięki, szefie, robota skończona.', 'Dobrze dobite, dziękuję.', 'Po fajrancie stawiam oranżadę.'],
 'Elektryk': ['Dzięki, obwód zamknięty!', 'Dobrze uziemione, dziękuję.', 'Masz u mnie darmową instalację.'],
 'Rolnik': ['Dzięki za pomoc w żniwach!', 'Dostaniesz kosz jajek, dziękuję.', 'Porządnie wymłócone, dzięki.'],
 'Listonosz': ['Dzięki, przesyłka doręczona!', 'Wyślę ci kartkę z podziękowaniem.', 'Polecone podziękowania dla ciebie.'],
 'Sędzia': ['Sąd przyjmuje to z wdzięcznością.', 'Wyrok wykonany, dziękuję.', 'Dziękuję, świadek pomocny.'],
 'Zakonnica': ['Bóg zapłać za pomoc.', 'Dobry uczynek, dziękuję.', 'Odmówię za ciebie różaniec.'],
 'Astronautka': ['Dzięki, misja uratowana!', 'Świetna asysta, bez odbioru.', 'Przywiozę ci kamień z Księżyca.'],
 'Klaun': ['Dzięki! Brawa dla asystenta!', 'Hi hi, piękny numer w duecie.', 'Masz u mnie balonowego pieska.'],
 'Kominiarz': ['Dzięki, to dopiero szczęście!', 'Chwyć za mój guzik, zasługujesz.', 'Komin czysty, dziękuję.'],
 'Leśnik': ['Dzięki, bratnia duszo z lasu.', 'Dobrze wytropione, dziękuję.', 'Darz bór i dzięki za pomoc.'],
 'Programista': ['Dzięki, błąd naprawiony!', 'Świetny commit, dziękuję.', 'Daję ci gwiazdkę za pomoc.'],
 'Thomas Blacksmither': ['No. Chociaż raz ktoś coś zrobił.', 'Dobrze. Premii i tak nie będzie.', 'Dziękuję. Nie przyzwyczajaj się.'],
 'Prostytutka': ['Dzięki, tygrysie. Masz u mnie rabat.', 'Ładnie wszedłeś w akcję. Całus gratis.', 'We dwoje poszło szybciej, skarbie.'],
 'Święty Mikołaj': ['Ho ho, dzięki! Byłeś grzeczny.', 'Dopisuję cię do listy prezentów.', 'Renifery też ci dziękują.'],
 'Piekarz': ['Dzięki, świeża bułeczka dla ciebie!', 'Dobrze wyrobione, dziękuję.', 'Pączek na koszt piekarni.'],
 'Pszczelarz': ['Dzięki, pracowita pszczółko!', 'Słoik miodu się należy.', 'Dobrze użądlone, dziękuję.'],
 'Malarz': ['Dzięki, piękne wykończenie!', 'Namaluję ci za to portret.', 'Wspólne dzieło, dziękuję.'],
 'Karateka': ['Dziękuję, ukłon dla ciebie.', 'Godna pomoc, dzięki.', 'Mój sensei by cię pochwalił.'],
 'Tenisistka': ['Dzięki, świetny debel!', 'Piękna dobitka, dziękuję.', 'Gem dla naszej pary, dzięki.'],
 'Michael Goat': ['Dziękuję, świetna robota. Będzie podwyżka!', 'Super asekuracja, naprawdę doceniam.', 'Wiedziałem, że można na ciebie liczyć.'],
 'Tede': ['Dzięki! Dobrze nam się to spięło.', 'Dobra robota, zapisuję w logach.', 'Dzięki, stawiam pomidory z tunelu.'],
 'Prince': ['Dzięki! Kebab na mój koszt.', 'Sos gratis dla ciebie.', 'Dobrze zawinięte, dziękuję.'],
 'Pezet': ['Brawo, w końcu się do czegoś przydałeś.', 'Dzięki. Aż się wzruszyłem. Żartuję.', 'No proszę, jednak ktoś tu pracuje.'],
 'Stefan': ['Test koleżeństwa zdany, dzięki!', 'Zasługujesz na kebaba, dziękuję.', 'Dzięki, zgłaszam to jako funkcję.'],
 'Mechanik': ['Dzięki, naprawione!', 'Dobry z ciebie pomocnik, dzięki.', 'Przegląd gratis dla ciebie.'],
 'Tomek': ['Dzięki, incydent zamknięty.', 'Dobra robota, wpisuję pochwałę do systemu.', 'Dzięki, uptime uratowany.'],
 'Marek': ['Dziękuję, to było eleganckie rozwiązanie.', 'Dzięki, masz u mnie kryminał do pożyczenia.', 'Wdzięczność dodatnia, dziękuję.'],
 'Katarzyna': ['Dziękuję, wspomnę o tym w komunikacie.', 'Dzięki, piwo bezglutenowe po mojej stronie.', 'Za to dostaniesz wywiad.'],
 'Krzychu': ['Moje ulubiene! Dzięki, brachu!', 'No jak nie, jak tak, dzięki, panie!', 'Jan Sebastian Bach, dobry z ciebie człowiek!'],
 'Żona Krzycha': ['No, wreszcie coś zrobione porządnie. Dzięki.', 'Dziękuję. Postaraj się tak zawsze.', 'Dziękuję. Plus w dzienniczku, jak dla moich dzieci.'],
 'PeeDee': ['Dzięki, taniec zwycięstwa dla ciebie.', 'Wielkie dzięki, ląduję miękko.', 'Dzięki, kiedyś zabiorę cię na skok.'],
 'Michał': ['Dziękuję bardzo, naprawdę uprzejmie.', 'Dzięki. Bez błędów ortograficznych.', 'Wdzięczny jestem, pomogłeś mi bez słów.'],
 'Prezydent': ['Dziękuję, to godne pochwały.', 'Państwo docenia tę pomoc.', 'Dziękuję, to dobra współpraca.']
}

NIEBO = ['Bomba została podłożona.', 'Bomba została rozbrojona.']


def heaven(text, voices, models, tmp):
    """Glos "z nieba": niski i wolny, z podwojeniem, cichym chorem i dlugim poglosem."""
    import numpy as np
    from scipy.signal import fftconvolve, lfilter
    v = np.array(synth(D, 0.76, 1.30, '', text, voices, models, tmp), float)
    v = lfilter([0.5], [1, -0.5], v) * 0.6 + v * 0.7                       # wiecej dolu
    lead, tail = int(0.30 * RATE), int(1.1 * RATE)
    n = lead + len(v) + tail
    x = np.zeros(n)
    x[lead:lead + len(v)] += v
    d = int(0.028 * RATE)
    x[lead + d:lead + d + len(v)] += 0.45 * v                                # drugi "on" tuz obok
    t = np.arange(n) / RATE
    swell = np.clip(t / 0.5, 0, 1) * np.clip((n / RATE - t) / 0.9, 0, 1)
    choir = np.zeros(n)
    for hz in (130.8, 196.0, 261.6, 329.6, 392.0):                           # akord C-dur
        for det in (0.997, 1.0, 1.004):
            ph = 2 * np.pi * hz * det * t + 0.25 * np.sin(2 * np.pi * 5.1 * t + hz)
            choir += np.sin(ph) + 0.25 * np.sin(2 * ph)
    x += choir * swell * 190
    rng = np.random.default_rng(7)
    m = int(1.6 * RATE)
    ir = rng.standard_normal(m) * np.exp(-np.arange(m) / (0.42 * RATE))
    ir[:int(0.045 * RATE)] = 0
    ir /= np.sqrt((ir ** 2).sum())
    x = 0.85 * x + 0.42 * fftconvolve(x, ir)[:n]
    x *= np.clip((n - np.arange(n)) / (0.5 * RATE), 0, 1)
    rms = np.sqrt((x[np.abs(x) > 500] ** 2).mean())
    x = 29500 * np.tanh(x * (7600 / rms) / 29500)
    return [int(s) for s in x]


def main():
    models, append = args()
    voices = {}
    check_names()
    assert list(DZIEKI) == [c[0] for c in CHARS], 'kolejnosc postaci inna niz w okrzyki.py'
    blob, rows, sky = old_blob('komunikaty.bin', append), [], []
    base = len(blob)
    with tempfile.TemporaryDirectory() as tmp:
        for index, (name, model, pitch, tempo, fx, _) in enumerate(CHARS):
            if append and index < START_NEW and index not in REPLACE:
                continue
            lines = DZIEKI[name]
            assert len(lines) == N and len(set(lines)) == N, name
            row = []
            for text in lines:
                assert all(ord(ch) < 384 for ch in text), text          # tyle znakow ma czcionka gry
                s = synth(model, pitch, tempo, fx, text, voices, models, tmp)
                assert 0.4 * RATE < len(s) < 7.0 * RATE, (name, text, len(s) / RATE)
                row.append((text, len(blob), len(s)))
                blob += adpcm(s)
            rows.append((name, row))
        if not append:
            for text in NIEBO:
                s = heaven(text, voices, models, tmp)
                sky.append((text, len(blob), len(s)))
                blob += adpcm(s)
    if append:
        write_rows('komunikaty.bin', 'komunikaty.h', blob, base, rows, 'THANK[%d][THANKS]' % START_NEW, 'THANK[%d][THANKS]' % len(CHARS),
                   anchor='};\nenum { SKY_PLANTED')
        print('dopisano postaci %d' % len(rows))
        return
    with open('komunikaty.bin', 'wb') as f:
        f.write(blob)
    with open('komunikaty.h', 'w', encoding='utf-8') as f:
        f.write('/* wygenerowane przez tools/komunikaty.py - nie edytowac recznie */\n')
        f.write('#define THANKS %d\n' % N)
        f.write('static const Taunt THANK[%d][THANKS] = {      /* at: bajt w komunikaty.bin */\n' % len(rows))
        for name, row in rows:
            f.write(' { /* %s */\n' % name)
            for text, at, n in row:
                f.write('  { L"%s", %d, %d },\n' % (text, at, n))
            f.write(' },\n')
        f.write('};\n')
        f.write('enum { SKY_PLANTED, SKY_DEFUSED, SKY_COUNT };\n')
        f.write('static const Taunt SKY_LINE[SKY_COUNT] = {\n')
        for text, at, n in sky:
            f.write(' { L"%s", %d, %d },\n' % (text, at, n))
        f.write('};\n')
    print('podziekowania: %d, z nieba: %s s, razem %.1f MB'
          % (len(rows) * N, ', '.join('%.2f' % (n / RATE) for _, _, n in sky), len(blob) / 1e6))


if __name__ == '__main__':
    main()
