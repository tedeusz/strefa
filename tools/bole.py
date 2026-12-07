#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Krzyki bolu po trafieniu przedmiotem: teksty i generator.

Uzycie:  python3 tools/bole.py KATALOG_Z_MODELAMI      (w katalogu gry; tworzy bole.h i bole.bin)
Wymaga tego samego co tools/okrzyki.py (piper-tts, ffmpeg, trzy modele pl_PL). Glosy i kolejnosc postaci
sa brane z okrzyki.py. Okrzykow bojowych ten skrypt nie rusza.
"""
import os, subprocess, sys, tempfile, wave

from okrzyki import CHARS, FX, RATE, START_NEW, REPLACE, adpcm, args, check_names, old_blob, write_rows

N = 5

# w kolejnosci postaci z okrzyki.py
BOLE = {
 'Papież': ['Ała! Moje święte kolano!', 'Auć! Trafiłeś w tiarę!', 'Ojej! O niebiosa!', 'Aaa! Moje stare kości!', 'Au! To woła o pokutę!'],
 'Biskup': ['Ała! Moja mitra!', 'Auć! Prosto w sutannę!', 'Ojej, mój pierścień!', 'Aaa! Wezwać proboszcza!', 'Au! Kurio, ratuj!'],
 'Król': ['Ała! Moja korona!', 'Auć! Obraza majestatu!', 'Aaa! Medyka dla króla!', 'Oj! Moje królewskie plecy!', 'Au! Za to loch!'],
 'Królowa': ['Ała! Moja fryzura!', 'Auć! Cóż za impertynencja!', 'Aaa! Moja suknia!', 'Ojej! Sole trzeźwiące!', 'Au! Moja tiara!'],
 'Policjant': ['Ała! Napaść na funkcjonariusza!', 'Auć! Prosto w odznakę!', 'Aaa! Wzywam posiłki!', 'Oj! To pójdzie do protokołu!', 'Au! Moja czapka!'],
 'Strażak': ['Ała! Pali mnie to!', 'Auć! Gorzej niż oparzenie!', 'Aaa! Wzywać karetkę!', 'Oj! Mój hełm!', 'Au! Alarm, boli!'],
 'Żołnierz': ['Ała! Oberwałem!', 'Auć! Sanitariusz!', 'Aaa! Ostrzał, kryć się!', 'Oj! Meldunek: boli!', 'Au! Prosto w żebra!'],
 'Żul': ['Ała! Za co, szefie?', 'Auć! A kto mi za to zapłaci?', 'Aaa! Moja flaszka!', 'Oj! Kto tu tak rzuca?', 'Au! Tylko nie w głowę, bo mi się wyłączy!'],
 'Marynarz': ['Ała! Na wszystkie sztormy!', 'Auć! Dostałem w maszt!', 'Aaa! Człowiek za burtą!', 'Oj! Moja żuchwa, kapitanie!', 'Au! Tonę!'],
 'Pilot': ['Ała! Zderzenie z obiektem!', 'Auć! Tracę wysokość!', 'Aaa! Mayday!', 'Oj! Awaryjne lądowanie!', 'Au! Uszkodzone skrzydło!'],
 'Lekarka': ['Ała! To chyba złamanie!', 'Auć! Wstrząśnienie mózgu!', 'Aaa! Lekarza! Zaraz, to ja.', 'Oj! Potrzebny rentgen!', 'Au! Moja kość ogonowa!'],
 'Pielęgniarka': ['Ała! Gorzej niż zastrzyk!', 'Auć! Siniak jak śliwka!', 'Aaa! Plaster, szybko!', 'Oj! Mój czepek!', 'Au! Tętno mi skacze!'],
 'Ratownik': ['Ała! Teraz mnie ratujcie!', 'Auć! Nosze, szybko!', 'Aaa! Uraz głowy!', 'Oj! Mój bark!', 'Au! Dzwońcie po karetkę!'],
 'Kucharz': ['Ała! Moje palce!', 'Auć! Jak wrzątkiem!', 'Aaa! Zrobiłeś ze mnie kotlet!', 'Oj! Moja czapka kucharska!', 'Au! Sos mi się warzy!'],
 'Górnik': ['Ała! Tąpnęło!', 'Auć! Zawał w krzyżu!', 'Aaa! Strop leci!', 'Oj! Moja lampka!', 'Au! Prosto w kask!'],
 'Budowlaniec': ['Ała! Cegła na łeb!', 'Auć! Gdzie mój kask!', 'Aaa! To nie jest po przepisach!', 'Oj! Moje krzyże!', 'Au! Majster, przerwa!'],
 'Elektryk': ['Ała! Kopnęło mnie!', 'Auć! Zwarcie w kolanie!', 'Aaa! Przebicie!', 'Oj! Wywaliło mi korki!', 'Au! Iskry przed oczami!'],
 'Rolnik': ['Ała! Jak krowa kopytem!', 'Auć! Moje plecy po żniwach!', 'Aaa! Rany boskie, mój krzyż!', 'Oj! Prosto w kalosz!', 'Au! Kto tak rzuca burakami!'],
 'Listonosz': ['Ała! To nie była przesyłka dla mnie!', 'Auć! Gorzej niż pies!', 'Aaa! Moja torba!', 'Oj! Polecony w czoło!', 'Au! Zwrot do nadawcy!'],
 'Sędzia': ['Ała! Obraza sądu!', 'Auć! Sprzeciw!', 'Aaa! Wnoszę o medyka!', 'Oj! Moja toga!', 'Au! To dowód rzeczowy!'],
 'Zakonnica': ['Ała! Siostro przełożona!', 'Auć! Mój welon!', 'Aaa! O niebiosa!', 'Ojej! Moje kolana!', 'Au! To nie po bożemu!'],
 'Astronautka': ['Ała! Rozszczelnienie!', 'Auć! Uderzył mnie meteoryt!', 'Aaa! Houston, boli!', 'Oj! Mój skafander!', 'Au! Tracę łączność!'],
 'Klaun': ['Ała! Mój nos!', 'Auć! To nie było śmieszne!', 'Aaa! Mamusiu!', 'Oj! Moje wielkie buty!', 'Au! Cyrk na kółkach!'],
 'Kominiarz': ['Ała! Spadłem jak z komina!', 'Auć! Mój cylinder!', 'Aaa! Koniec szczęścia!', 'Oj! Prosto w guzik!', 'Au! Sadza mi w oczach!'],
 'Leśnik': ['Ała! Gałąź w plecy!', 'Auć! Jak szyszką w oko!', 'Aaa! Dzik mnie staranował!', 'Oj! Mój pień kręgowy!', 'Au! Drzewo leci!'],
 'Programista': ['Ała! Błąd krytyczny!', 'Auć! Moje okulary!', 'Aaa! Nie zapisałem zmian!', 'Oj! Wywaliło mi system!', 'Au! Prosto w klawiaturę!'],
 'Thomas Blacksmither': ['Ała! Mój krawat!', 'Auć! Jestem w zarządzie!', 'Aaa! Kto za to odpowiada?', 'Oj! Garnitur szyty na miarę!', 'Au! Zwalniam cię!'],
 'Prostytutka': ['Ała! Szczypanie za dopłatą!', 'Auć! Łapy przy sobie!', 'Aaa! Porwałeś mi kabaretki!', 'Oj! Za ostro, tego nie ma w cenniku!', 'Au! W tyłek? Dopłacasz, misiu!'],
 'Święty Mikołaj': ['Ała! Mój brzuch!', 'Auć! Ho, ho, boli!', 'Aaa! Renifery, na pomoc!', 'Oj! Moja czapka!', 'Au! Za to dostaniesz rózgę!'],
 'Piekarz': ['Ała! Jak z pieca!', 'Auć! Zmiażdżyłeś mi bułki!', 'Aaa! Moje ciasto!', 'Oj! Prosto w mąkę!', 'Au! Twardsze niż wczorajszy chleb!'],
 'Pszczelarz': ['Ała! Gorzej niż żądło!', 'Auć! Cały rój na mnie!', 'Aaa! Moja siatka!', 'Oj! Rozlał się miód!', 'Au! Królowo, ratuj!'],
 'Malarz': ['Ała! Siniak w kolorze śliwki!', 'Auć! Moja paleta!', 'Aaa! Zniszczyłeś mi dzieło!', 'Oj! Prosto w pędzel!', 'Au! Widzę wszystkie kolory!'],
 'Karateka': ['Ała! Mój czarny pas!', 'Auć! Tego bloku nie znam!', 'Aaa! Mistrzu, boli!', 'Oj! Prosto w goleń!', 'Au! Nieczyste zagranie!'],
 'Tenisistka': ['Ała! Aut!', 'Auć! Mój nadgarstek!', 'Aaa! Sędzia, to faul!', 'Oj! Przerwa medyczna!', 'Au! Mój łokieć!'],
 'Michael Goat': ['Ała! Nic się nie stało!', 'Auć! Spokojnie, zespole!', 'Aaa! Dobry strzał, doceniam!', 'Oj! Przyda mi się wsparcie!', 'Au! Wyciągniemy z tego wnioski!'],
 'Tede': ['Ała! Kopnęło jak bez uziemienia!', 'Auć! Ostrożnie z miernikiem!', 'Aaa! To nie było zabezpieczone!', 'Oj! Przeciążenie!', 'Au! Spadek napięcia!'],
 'Prince': ['Ała! Mój kebab!', 'Auć! Sos czosnkowy wszędzie!', 'Aaa! Moja biała koszulka!', 'Oj! Prosto w żołądek!', 'Au! Ostry, bardzo ostry!'],
 'Pezet': ['Ała! Prosto w cztery litery!', 'Auć! Tylko nie w klejnoty!', 'Aaa! Chyba popuściłem!', 'Oj! Miała być praca biurowa!', 'Au! Zgłaszam to do kadr!'],
 'Stefan': ['Ała! Tego nie było w testach!', 'Auć! Da się powtórzyć, niestety!', 'Aaa! Mój kebab!', 'Oj! Różaniec mi się posypał!', 'Au! Zgłaszam usterkę!'],
 'Mechanik': ['Ała! Jak kluczem po palcach!', 'Auć! Strzeliło mi w zawieszeniu!', 'Aaa! Panie, tak nie wolno!', 'Oj! Urwało mi tłumik!', 'Au! Lewarek, szybko!'],
 'Tomek': ['Ała! Mój serwer!', 'Auć! Awaria bez failovera!', 'Aaa! Wywaliło cały klaster!', 'Oj! Córki mnie nie poznają!', 'Au! Alert, alert!'],
 'Marek': ['Ała! To wbrew rachunkowi!', 'Auć! Mój kryminał!', 'Aaa! Dowód nie wytrzymał!', 'Oj! Moja hipoteza!', 'Au! Sprzeczność!'],
 'Katarzyna': ['Ała! Mój golden by to zjadł!', 'Auć! Bez komentarza!', 'Aaa! Moja kampania!', 'Oj! Skandal medialny!', 'Au! Niech ktoś to nagra!'],
 'Krzychu': ['Helena, mam zawał!', 'O kurde-twarz, boli!', 'Ty kanalio, kto to rzucił?!', 'Co ty za pawiana świrujesz?!', 'Nie obrażaj pan, to boli!'],
 'Żona Krzycha': ['Ała! Zawsze przez ciebie!', 'Auć! Przed samym maratonem!', 'Aaa! Mój trening!', 'Oj! Przerwałeś mi interwały!', 'Au! Zapamiętam to sobie!'],
 'PeeDee': ['Ała! Twarde lądowanie!', 'Auć! Moje okulary!', 'Aaa! Spadochron się nie otworzył!', 'Oj! Prosto w kolano!', 'Au! Zgubiłem rytm!'],
 'Michał': ['Ała! Nie tak się to pisze!', 'Auć! Święty Janie Pawle, ratuj!', 'Aaa! Zostawcie mnie w spokoju!', 'Oj! Moja czerwona korekta!', 'Au! Proszę o ciszę!'],
 'Prezydent': ['Ała! Takie rzeczy nie przystoją!', 'Auć! Proszę o spokój!', 'Aaa! Ochrona, proszę!', 'Oj! Mój garnitur!', 'Au! To bardzo niegrzeczne!']
}


def glide(x, start=1.13, end=0.97):
    """Zjazd wysokosci w trakcie: poczatek krzyku wysoko, koniec nizej."""
    import numpy as np
    pos, out, n = 0.0, [], len(x)
    while pos < n - 1:
        u = min(1.0, pos / (0.6 * n))
        out.append(pos)
        pos += start + (end - start) * u
    return np.interp(np.array(out), np.arange(n), x)


def scream(model, pitch, tempo, fx, text, voices, models, tmp):
    from piper_tts import PiperVoice, SynthesisConfig
    import numpy as np
    if model not in voices:
        found = [os.path.join(d, f) for d, _, fs in os.walk(models) for f in fs if f == 'pl_PL-%s-medium.onnx' % model]
        assert found, 'brak modelu ' + model
        voices[model] = PiperVoice.load(found[0])
    raw, out = os.path.join(tmp, 'a.wav'), os.path.join(tmp, 'b.raw')
    p = pitch * 1.08                                     # krzyk: wyzej niz zwykla mowa
    with wave.open(raw, 'wb') as w:
        voices[model].synthesize_wav(text, w, syn_config=SynthesisConfig(length_scale=min(tempo, 1.05) * p * 0.92))
    chain = ['asetrate=%d' % round(RATE * p), 'aresample=%d' % RATE,
             'silenceremove=start_periods=1:start_threshold=-45dB', 'highpass=f=120', 'treble=g=5:f=2500',
             'acompressor=threshold=-24dB:ratio=4:attack=3:release=90']
    if FX[fx]:
        chain += ['apad=pad_dur=0.2', FX[fx]]
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', raw, '-af', ','.join(chain), '-ac', '1', '-ar', str(RATE),
                    '-f', 's16le', out], check=True)
    x = np.fromfile(out, np.int16).astype(float)
    x = x[:np.nonzero(np.abs(x) > 250)[0][-1] + 1]
    x = glide(x)
    rms = np.sqrt((x[np.abs(x) > 500] ** 2).mean())
    x = 30000 * np.tanh(x * (9500 / rms) / 30000)        # glosniej niz okrzyki bojowe
    return [int(v) for v in x]


def main():
    models, append = args()
    voices = {}
    check_names()
    assert [c[0] for c in CHARS] == list(BOLE), 'inna kolejnosc postaci'
    blob, rows = old_blob('bole.bin', append), []
    base = len(blob)
    with tempfile.TemporaryDirectory() as tmp:
        for index, (name, model, pitch, tempo, fx, _) in enumerate(CHARS):
            if append and index < START_NEW and index not in REPLACE:
                continue
            lines = BOLE[name]
            assert len(lines) == N and len(set(lines)) == N, name
            row = []
            for text in lines:
                assert all(ord(ch) < 384 for ch in text), text
                s = scream(model, pitch, tempo, fx, text, voices, models, tmp)
                assert 0.3 * RATE < len(s) < 4.5 * RATE, (name, text, len(s) / RATE)
                row.append((text, len(blob), len(s)))
                blob += adpcm(s)
            rows.append((name, row))
    if append:
        write_rows('bole.bin', 'bole.h', blob, base, rows, 'PAIN[%d][PAINS]' % START_NEW, 'PAIN[%d][PAINS]' % len(CHARS))
        print('dopisano postaci %d' % len(rows))
        return
    with open('bole.bin', 'wb') as f:
        f.write(blob)
    with open('bole.h', 'w', encoding='utf-8') as f:
        f.write('/* wygenerowane przez tools/bole.py - nie edytowac recznie */\n')
        f.write('#define PAINS %d\n' % N)
        f.write('static const Taunt PAIN[%d][PAINS] = {      /* at: bajt w bole.bin */\n' % len(rows))
        for name, row in rows:
            f.write(' { /* %s */\n' % name)
            for text, at, n in row:
                f.write('  { L"%s", %d, %d },\n' % (text.replace('"', '\\"'), at, n))
            f.write(' },\n')
        f.write('};\n')
    total = sum(n for _, row in rows for _, _, n in row) / RATE
    longest = max(n for _, row in rows for _, _, n in row) / RATE
    print('postaci %d, krzykow %d, %.0f s, najdluzszy %.1f s, %.1f MB' % (len(rows), N * len(rows), total, longest, len(blob) / 1e6))


if __name__ == '__main__':
    main()
