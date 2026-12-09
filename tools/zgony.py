#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Odglosy smierci: pozegnania i zale (synteza mowy) oraz jek i wycie (synteza w kodzie).

Uzycie:  python3 tools/zgony.py KATALOG_Z_MODELAMI      (w katalogu gry; tworzy zgony.h i zgony.bin)
Wymaga tego samego co tools/okrzyki.py (piper-tts, ffmpeg, trzy modele pl_PL). Glosy i kolejnosc postaci
sa brane z okrzyki.py. Okrzykow ani krzykow bolu ten skrypt nie rusza.
"""
import os, subprocess, sys, tempfile, wave

from okrzyki import CHARS, FX, RATE, G, START_NEW, REPLACE, adpcm, args, check_names, old_blob, write_rows
from bole import glide

SAID = 4                                  # tyle zdan na postac; do tego jek i wycie
N = SAID + 2

ZGONY = {
 'Papież': ['Och... żegnajcie, owieczki.', 'Nie zdążyłem dokończyć kazania.', 'Pogaście świece... to koniec.', 'Ach... już słyszę dzwony.'],
 'Biskup': ['Och... pastorał mi wypada.', 'A taca jeszcze nie policzona.', 'Żegnaj, moja diecezjo.', 'Ach... nie doczekam odpustu.'],
 'Król': ['Och... kto weźmie moją koronę?', 'Żegnaj, moje królestwo.', 'A uczta stygnie beze mnie.', 'Tron... zostaje pusty.'],
 'Królowa': ['Och... w takiej sukni umierać.', 'Żegnaj, mój dworze.', 'Nikt mnie tak nie opłacze, jak należy.', 'A bal miał być w sobotę.'],
 'Policjant': ['Och... to był ostatni patrol.', 'Nie dokończyłem raportu.', 'Zostało mi tydzień do urlopu.', 'Melduję... koniec służby.'],
 'Strażak': ['Och... ogień zgasł.', 'Wąż... mi się wymyka.', 'Żegnaj, remizo.', 'Chłopaki, gaście beze mnie.'],
 'Żołnierz': ['Och... koniec warty.', 'Powiedzcie mamie, że się starałem.', 'Plutonie... idźcie beze mnie.', 'A przepustka była już podpisana.'],
 'Żul': ['Och... ławka... moja ławka.', 'Flaszka... jeszcze jeden łyk.', 'Powiedzcie ekipie spod sklepu, że poległem.', 'Och... a taki ciepły był ten wieczór.'],
 'Kamil': ['Kurwa... nie zdążyłem zrobić commita.', 'Ja pierdolę... kernel panic.', 'Wylogowuję się... na zawsze, kurwa.', 'Zróbcie za mnie code review... chuj z tym.'],
 'Pilot': ['Och... tracę obie turbiny.', 'To był mój ostatni lot.', 'Wieża... bez odbioru.', 'Żegnaj, błękitne niebo.'],
 'Lekarka': ['Och... brak tętna. To moje.', 'Czas zgonu... zapiszcie sami.', 'A miałam jeszcze obchód.', 'Tego już się nie zszyje.'],
 'Pielęgniarka': ['Och... koniec dyżuru.', 'Kto teraz rozniesie leki?', 'Kroplówka... skończona.', 'Żegnajcie, moi pacjenci.'],
 'Ratownik': ['Och... nie reanimujcie, nie warto.', 'Nie dojechałem na czas.', 'Wyłączcie syrenę.', 'Karetka... odjechała beze mnie.'],
 'Kucharz': ['Och... zupa wykipi.', 'Nie spróbuję już rosołu.', 'Zgaście gaz... proszę.', 'Żegnaj, moja patelnio.'],
 'Górnik': ['Och... lampka mi gaśnie.', 'Ostatnia szychta, bracia.', 'Nie wyjadę już na górę.', 'Żegnaj, kopalnio.'],
 'Budowlaniec': ['Och... a fajrant był blisko.', 'Ściana niedokończona.', 'Majster, ja już nie wstanę.', 'Kto mi teraz odbierze wypłatę?'],
 'Elektryk': ['Och... wyłączyli mi prąd.', 'Przepalił się bezpiecznik.', 'Obwód... przerwany.', 'Zgaście światło.'],
 'Rolnik': ['Och... a żniwa przede mną.', 'Kto teraz nakarmi krowy?', 'Żegnaj, moje pole.', 'Traktor zostaje sierotą.'],
 'Listonosz': ['Och... ostatnia paczka niedoręczona.', 'Adresat... odszedł.', 'Oddajcie listy na pocztę.', 'A miałem już tylko jedną ulicę.'],
 'Sędzia': ['Och... rozprawa zamknięta.', 'Wyrok zapadł... na mnie.', 'Nie będzie apelacji.', 'Sąd... udaje się na spoczynek.'],
 'Zakonnica': ['Och... siostry, zgaście świecę.', 'Żegnaj, klasztorze.', 'Nie zdążę na nieszpory.', 'Ach... cisza już na zawsze.'],
 'Astronautka': ['Och... kończy się tlen.', 'Ziemio... żegnaj.', 'Odpływam w ciemność.', 'Houston, to koniec misji.'],
 'Klaun': ['Och... koniec przedstawienia.', 'Nikt się już nie śmieje.', 'Zgaście reflektory.', 'Mój nos... przestał piszczeć.'],
 'Kominiarz': ['Och... szczęście się skończyło.', 'Ostatni komin w życiu.', 'Złapcie się za guzik za mnie.', 'Żegnajcie, dachy.'],
 'Leśnik': ['Och... wracam do ziemi.', 'Kto teraz dopilnuje lasu?', 'Padam jak stary dąb.', 'Żegnajcie, moje sarny.'],
 'Programista': ['Och... proces zakończony.', 'Nie zrobiłem kopii zapasowej.', 'Koniec pamięci.', 'A termin był na jutro.'],
 'Thomas Blacksmither': ['Och... kto teraz będzie krzyczał?', 'Tego nie było w budżecie.', 'Odwołajcie zebranie.', 'Mój gabinet... nie ruszać.'],
 'Prostytutka': ['Och... kto was teraz rozgrzeje?', 'Zgaście latarnię... dziś nieczynne.', 'Żegnajcie, chłopcy... będziecie tęsknić.', 'Taki finał... i to za darmo.'],
 'Święty Mikołaj': ['Och... kto rozwiezie prezenty?', 'Świąt w tym roku nie będzie.', 'Żegnajcie, renifery.', 'Ho, ho... żegnajcie, dzieci.'],
 'Piekarz': ['Och... chleb się przypali.', 'Ciasto już nie wyrośnie.', 'Piec gaśnie.', 'A o czwartej miałem wstać.'],
 'Pszczelarz': ['Och... kto zajmie się ulami?', 'Żegnajcie, pszczółki.', 'Miodobrania nie doczekam.', 'Cicho... jak w ulu zimą.'],
 'Malarz': ['Och... obraz niedokończony.', 'Wszystko szarzeje.', 'Docenią mnie dopiero teraz.', 'Pędzel... wypada.'],
 'Karateka': ['Och... to była ostatnia walka.', 'Wybacz, mistrzu.', 'Pas... przekażcie uczniom.', 'Nie wstanę z maty.'],
 'Tenisistka': ['Och... gem, set, mecz.', 'Nie odbiję już tej piłki.', 'A finał był tak blisko.', 'Schodzę z kortu... na zawsze.'],
 'Michael Goat': ['Och... poradzicie sobie, wierzę w was.', 'Podwyżki są już podpisane.', 'Dziękuję, to był świetny zespół.', 'Pamiętajcie o przerwach.'],
 'Tede': ['Och... bateria, zero procent.', 'Falownik... przeszedł w tryb awaryjny.', 'Kto teraz... podleje pomidory?', 'Brak zasilania... to koniec.'],
 'Prince': ['Och... a kebab niedojedzony.', 'Żegnaj, sosie czosnkowy.', 'Ostatni kęs był przede mną.', 'Koszulkę... oddajcie do pralni.'],
 'Pezet': ['Och... ten żart się nie udał.', 'Kto teraz będzie się z was śmiał?', 'Powiedzcie, że jestem w toalecie.', 'No i po premii.'],
 'Stefan': ['Och... test oblany.', 'Nie zapisałem gry.', 'Zjedzcie za mnie tego kebaba.', 'Idę sprawdzić, czy niebo działa.'],
 'Mechanik': ['Och... silnik stanął.', 'Tego już się nie naprawi.', 'Kluczyki... na haczyku.', 'Klient sam odbierze auto.'],
 'Tomek': ['Och... awaria bez żadnego failovera.', 'Córki... same sobie poradzą.', 'Klaster... przejmie beze mnie.', 'Ostatni deploy... na dziś.'],
 'Marek': ['Och... tak miał brzmieć dowód.', 'Nie doczytałem... ostatniego rozdziału.', 'Szkoda... piękna hipoteza.', 'Co należało udowodnić... ja.'],
 'Katarzyna': ['Och... ten reportaż dokończcie bez mnie.', 'Golden... zaopiekuj się domem.', 'Nagłówek jutra... koniec kampanii.', 'Bez glutenu... ale z bólem.'],
 'Krzychu': ['Helena... mam zawał... na dobre.', 'O kurde-twarz... to już koniec.', 'Pierdykniem... bo odwykniem... pyk.', 'Powiedzcie żonie... Jan Sebastian Bach...'],
 'Żona Krzycha': ['Och... Krzychu znowu zrobi z tego żart.', 'Dzieci... pilnować rozkładu dnia.', 'Biegnę... i już nie wrócę z tego biegu.', 'Powiedzcie mężowi... że miałam rację.'],
 'PeeDee': ['Och... spadochron się nie otworzył.', 'Moje buty... do tańca.', 'Pozwolenie... zostaje w szufladzie.', 'Ostatni... krok tańca.'],
 'Michał': ['Och... zostaw ostatnią poprawkę.', 'Janie Pawle... czekaj na mnie.', 'Nie lubię wychodzić... ale muszę.', 'Przecinek... zabrakło przecinka.'],
 'Prezydent': ['Och... niech historia mnie oceni.', 'Dbajcie... o dobro wspólne.', 'Żegnajcie... obywatele.', 'Kadencja... dobiegła końca.']
}

GROAN_TXT = ['Uuuch...', 'Ooooch...', 'Yyych...', 'Aaach...']
HOWL_TXT = ['Aaaaaa!', 'Aaaargh!', 'Auuuuu!', 'Nieeeee!']

# formanty samoglosek (Hz) dla glosu meskiego; zenski ma wyzsze o 17%
VOWEL = {'a': (730, 1100, 2450), 'o': (520, 880, 2400), 'u': (340, 760, 2300), 'e': (500, 1750, 2500), 'y': (380, 1500, 2400)}


def vocal(seconds, pitch_pts, vowels, amp_pts, scale, breath, rough, seed):
    """Glos bez slow: impulsy krtani przez trzy rezonatory. pitch_pts / amp_pts: [(0..1, wartosc)]."""
    import numpy as np
    n = int(seconds * RATE)
    u = np.linspace(0, 1, n)
    rng = np.random.default_rng(seed)
    f0 = np.interp(u, [p for p, _ in pitch_pts], [v for _, v in pitch_pts])
    wob = np.convolve(rng.standard_normal(n + 400), np.ones(400) / 400, 'valid')[:n] * 20     # drzenie glosu
    f0 = f0 * (1 + 0.035 * wob / max(1e-9, np.abs(wob).max()) + 0.02 * np.sin(2 * np.pi * 5.5 * u * seconds) * u)
    phase = np.cumsum(f0 / RATE)
    p = phase % 1.0
    pulse = np.where(p < 0.42, 0.5 * (1 - np.cos(np.pi * p / 0.42)), np.where(p < 0.58, np.cos(np.pi * (p - 0.42) / 0.32), 0.0))
    src = np.diff(pulse, prepend=0.0) * 12
    src *= 1 - rough * 0.5 * (np.floor(phase) % 2)                # co drugi impuls slabszy: chrypa z bolu
    src += breath * rng.standard_normal(n) * (0.4 + pulse)
    form = np.array([VOWEL[v] for v in vowels], float) * scale
    at = np.linspace(0, 1, len(vowels))
    out = np.zeros(n)
    for k, (bw, gain) in enumerate(((90, 1.0), (120, 0.55), (180, 0.28))):
        f = np.interp(u, at, form[:, k]) if len(vowels) > 1 else np.full(n, form[0, k])
        r = np.exp(-np.pi * bw / RATE)
        a1 = 2 * r * np.cos(2 * np.pi * f / RATE)
        a2 = -r * r
        y1 = y2 = 0.0
        b = (1 - r)
        y = np.empty(n)
        for i, (x, c) in enumerate(zip(src.tolist(), a1.tolist())):
            v = b * x + c * y1 + a2 * y2
            y2, y1 = y1, v
            y[i] = v
        out += gain * y
    out *= np.interp(u, [p for p, _ in amp_pts], [v for _, v in amp_pts])
    return out


def loud(x, target):
    import numpy as np
    rms = np.sqrt((x[np.abs(x) > 0.02 * np.abs(x).max()] ** 2).mean())
    x = 30000 * np.tanh(x * (target / rms) / 30000)
    return [int(v) for v in x]


def groan_howl(index, model, pitch):
    """Jek (krotszy, opadajacy) i wycie (dlugie, w gore i w dol); kazda postac ma troche inne."""
    import random
    r = random.Random(1000 + index)
    female = model == G
    f = (215.0 if female else 112.0) * pitch
    scale = 1.17 if female else 1.0
    gv = r.choice([('o', 'u'), ('a', 'o', 'u'), ('e', 'y'), ('o', 'o', 'u')])
    sec = r.uniform(0.9, 1.35)
    g = vocal(sec, [(0, f * 1.25), (0.2, f * r.uniform(1.30, 1.50)), (1, f * r.uniform(0.62, 0.75))], gv,
              [(0, 0), (0.07, 1), (0.55, 0.8), (1, 0)], scale, 0.10, r.uniform(0.2, 0.7), 2000 + index)
    hv = r.choice([('a',), ('a', 'a', 'o'), ('e', 'a'), ('a', 'o', 'u')])
    sec = r.uniform(1.4, 2.0)
    top = f * r.uniform(2.1, 2.7)
    h = vocal(sec, [(0, f * 1.4), (0.18, top), (0.5, top * r.uniform(0.86, 1.05)), (1, f * r.uniform(0.75, 1.0))], hv,
              [(0, 0), (0.05, 1), (0.6, 0.9), (1, 0)], scale, 0.07, r.uniform(0.1, 0.5), 3000 + index)
    txt = (GROAN_TXT[r.randrange(len(GROAN_TXT))], HOWL_TXT[r.randrange(len(HOWL_TXT))])
    return (txt[0], loud(g, 6800)), (txt[1], loud(h, 8200))


def farewell(model, pitch, tempo, fx, text, voices, models, tmp):
    """Zdanie na pozegnanie: wolniej, glos opada i gasnie."""
    from piper_tts import PiperVoice, SynthesisConfig
    import numpy as np
    if model not in voices:
        found = [os.path.join(d, f) for d, _, fs in os.walk(models) for f in fs if f == 'pl_PL-%s-medium.onnx' % model]
        assert found, 'brak modelu ' + model
        voices[model] = PiperVoice.load(found[0])
    raw, out = os.path.join(tmp, 'a.wav'), os.path.join(tmp, 'b.raw')
    p = pitch * 0.98
    with wave.open(raw, 'wb') as w:
        voices[model].synthesize_wav(text, w, syn_config=SynthesisConfig(length_scale=min(max(tempo, 1.0), 1.15) * p * 1.08))
    chain = ['asetrate=%d' % round(RATE * p), 'aresample=%d' % RATE,
             'silenceremove=start_periods=1:start_threshold=-45dB', 'highpass=f=70', 'tremolo=f=6:d=0.35',
             'acompressor=threshold=-20dB:ratio=3:attack=5:release=120']
    if FX[fx]:
        chain += ['apad=pad_dur=0.25', FX[fx]]
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', raw, '-af', ','.join(chain), '-ac', '1', '-ar', str(RATE),
                    '-f', 's16le', out], check=True)
    x = np.fromfile(out, np.int16).astype(float)
    x = x[:np.nonzero(np.abs(x) > 250)[0][-1] + 1]
    x = glide(x, 1.04, 0.88) if len(x) else x
    tail = int(len(x) * 0.35)
    x[-tail:] *= np.linspace(1.0, 0.35, tail)
    return loud(x, 7600)


def main():
    models, append = args()
    voices = {}
    check_names()
    assert [c[0] for c in CHARS] == list(ZGONY), 'inna kolejnosc postaci'
    blob, rows = old_blob('zgony.bin', append), []
    base = len(blob)
    with tempfile.TemporaryDirectory() as tmp:
        for index, (name, model, pitch, tempo, fx, _) in enumerate(CHARS):
            if append and index < START_NEW and index not in REPLACE:
                continue
            lines = ZGONY[name]
            assert len(lines) == SAID and len(set(lines)) == SAID, name
            sounds = []
            for text in lines:
                sounds.append((text, farewell(model, pitch, tempo, fx, text, voices, models, tmp)))
            sounds += groan_howl(index, model, pitch)
            row = []
            for text, s in sounds:
                assert all(ord(ch) < 384 for ch in text), text
                assert 0.45 * RATE < len(s) < 6.0 * RATE, (name, text, len(s) / RATE)
                row.append((text, len(blob), len(s)))
                blob += adpcm(s)
            rows.append((name, row))
    if append:
        write_rows('zgony.bin', 'zgony.h', blob, base, rows, 'DEATH[%d][DEATHS]' % START_NEW, 'DEATH[%d][DEATHS]' % len(CHARS))
        print('dopisano postaci %d' % len(rows))
        return
    with open('zgony.bin', 'wb') as f:
        f.write(blob)
    with open('zgony.h', 'w', encoding='utf-8') as f:
        f.write('/* wygenerowane przez tools/zgony.py - nie edytowac recznie */\n')
        f.write('#define DEATHS %d\n' % N)
        f.write('static const Taunt DEATH[%d][DEATHS] = {      /* at: bajt w zgony.bin; dwa ostatnie: jek i wycie */\n' % len(rows))
        for name, row in rows:
            f.write(' { /* %s */\n' % name)
            for text, at, n in row:
                f.write('  { L"%s", %d, %d },\n' % (text.replace('"', '\\"'), at, n))
            f.write(' },\n')
        f.write('};\n')
    total = sum(n for _, row in rows for _, _, n in row) / RATE
    longest = max(n for _, row in rows for _, _, n in row) / RATE
    print('postaci %d, nagran %d, %.0f s, najdluzsze %.1f s, %.1f MB' % (len(rows), N * len(rows), total, longest, len(blob) / 1e6))


if __name__ == '__main__':
    main()
