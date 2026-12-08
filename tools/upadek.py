#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Teksty po bolesnym upadku z wysokosci (3 na postac, kolejnosc jak w tools/okrzyki.py).
Uzycie: python3 tools/upadek.py upadek.h   (w katalogu gry). Tylko tekst: bez nagran glosowych."""
import re, sys

LINES = {
 'Papież': ['Ała! Nawet laska nie pomogła przy lądowaniu.', 'O święte kolana! To była pokuta za grzechy.', 'Dziecko, z takiej wysokości lata się tylko z aniołami.'],
 'Biskup': ['Ała! Moje biodro, a nie sutanna!', 'Matko Boska, ale to boli!', 'Pokuta była natychmiastowa. Ał!'],
 'Król': ['Ała! Poddani, podnieść mnie z podłogi!', 'Majestat doznał urazu kolan! Au!', 'Kto zbudował tę przepaść bez schodów?!'],
 'Królowa': ['Au! Moja szlachetna kostka!', 'Jak to boli! Wezwać nadwornego medyka!', 'Skakałam z tronu z niższej wysokości.'],
 'Policjant': ['Ała! To boli jak mandat do wypłaty.', 'Kolano, nie służbowe! Au!', 'Upadek zgłaszam jako wypadek przy pracy.'],
 'Strażak': ['Ała! Na tej wysokości jest drabina, nie skok!', 'Au! Moje biodro, a gaśnica cała.', 'Z płonącego piętra bolało mniej.'],
 'Żołnierz': ['Ała! Lądowanie było do poprawki.', 'Au, kolana! Skoki spadochronowe miały lepszy sprzęt.', 'Tak się nie ląduje, żołnierzu. Ał!'],
 'Żul': ['Ała, panie! Tak się nie spada na trzeźwo.', 'Au! Kolana, nie butelka!', 'Kto tu postawił podłogę tak nisko?'],
 'Marynarz': ['Ała! Pokład twardszy niż myślałem.', 'Au! Wolę upaść do wody.', 'Kurs na szpital, kapitanie! Ał!'],
 'Pilot': ['Ała! To było lądowanie awaryjne.', 'Au! Bez podwozia tak bywa.', 'Zgłaszam twarde lądowanie. Ał!'],
 'Lekarka': ['Ała! Diagnoza: stłuczone obie kostki.', 'Au! Jako lekarz polecam nie skakać stamtąd.', 'Zalecam lód i nigdy więcej takich skoków. Ał!'],
 'Pielęgniarka': ['Ała! Poproszę zastrzyk znieczulający.', 'Au! Kolana, nie odciski!', 'Z dyżuru wracam na noszach. Ał!'],
 'Ratownik': ['Ała! Pierwsza pomoc dla ratownika!', 'Au! Kolana, nie moja kategoria.', 'Uraz po skoku, kwalifikuję się sam. Ał!'],
 'Kucharz': ['Ała! Zmiażdżyłem sobie cały garnek na kolanach.', 'Au! Takie lądowanie to dopiero zakalec.', 'Ał! Boli jak oparzenie w sezonie.'],
 'Górnik': ['Ała! W szybie było miękciej.', 'Au! Takie zrywy to dopiero fedrunek!', 'Kolana jak po zawale chodnika. Ał!'],
 'Budowlaniec': ['Ała! Fundament poszedł w kolana.', 'Au! Kto to wylewał tak wysoko?', 'Norma wytrzymałości przekroczona. Ał!'],
 'Elektryk': ['Ała! To bolało mocniej niż 230 V.', 'Au! Zwarcie w kolanach!', 'Uziemienie było zbyt gwałtowne. Ał!'],
 'Rolnik': ['Ała! Z siana zeskakiwałem miękko.', 'Au! Moje stare kości, nie widły!', 'Ale boli, jak po żniwach! Ał!'],
 'Listonosz': ['Ała! Ten przesyłkowy skok był płatny.', 'Au! Poproszę potwierdzenie odbioru kolan.', 'Nie doręczono, bo upadłem. Ał!'],
 'Sędzia': ['Ała! Wnoszę o odszkodowanie za upadek.', 'Au! Sąd uznaje ból kolana za zasadny.', 'Postępowanie umorzone, boli bardzo. Ał!'],
 'Zakonnica': ['Ała! Przepraszam wszystkich świętych.', 'Au! Boże drogi, moje kolana!', 'To pokuta za grzechy. Ałaa!'],
 'Astronautka': ['Ała! Grawitacja jest brutalna.', 'Au! Bez nieważkości to boli!', 'Lądowanie przeprowadzone twardo. Ał!'],
 'Klaun': ['Ała! Śmieszne dopiero po chwili.', 'Au! Wielkie buty nie amortyzują.', 'Finał numeru, który nikogo nie bawi. Ał!'],
 'Kominiarz': ['Ała! Z dachów spadałem rzadziej.', 'Au! Sadza nie amortyzuje!', 'Szczęście, że kolana nie zapadły się do komina. Ał!'],
 'Leśnik': ['Ała! Z drzewa spadało się miękko.', 'Au! Kolana, nie szyszki!', 'Las nauczył mnie, że upadek boli. Ał!'],
 'Programista': ['Ała! Wyjątek NullPointer w kolanach.', 'Au! Zgłaszam bug: grawitacja nie powinna aż tak boleć.', 'Segmentation fault w stawie skokowym. Ał!'],
 'Thomas Blacksmither': ['Ała! Z takiej wysokości nie zrobię wyników.', 'Au! Wolałbym powody niż upadek.', 'Kolana to nie wskaźnik KPI. Ał!'],
 'Prostytutka': ['Au! Moje obcasy!', 'Ała! To nie była planowana pozycja.', 'Ał! Za taki upadek należy się dopłata.'],
 'Święty Mikołaj': ['Ho ho... au! Sanie nie mają tak twardego lądowania.', 'Ała! Moje renifery by tak nie upadły.', 'Au! Prezenty cało, kolana nie.'],
 'Piekarz': ['Ała! Tak się nie upada na zakalec.', 'Au! Rozwałkowało mi kolana.', 'Ał! Boli jak oparzenie w piecu.'],
 'Pszczelarz': ['Ała! Pszczoły by tak nie spadły.', 'Au! Kolana, nie plastry miodu!', 'Dobrze, że uli nie niosłem. Ał!'],
 'Malarz': ['Ała! To było mocne uderzenie koloru.', 'Au! Kolana w odcieniu fioletu.', 'Obraz upadku zapisany. Ał!'],
 'Karateka': ['Ała! Takiego kata nie znam.', 'Au! Kolana poddane próbie dojo.', 'Mistrz też boli z wysokości. Ał!'],
 'Tenisistka': ['Ała! Z kortu nie spadałam tak wysoko.', 'Au! Kolana, nie rakieta!', 'Piłka meczowa dla grawitacji. Ał!'],
 'Michael Goat': ['Ał! Głupi skok, mądra grawitacja.', 'Au! Kozie kopyta nie amortyzują.', 'Ale zabolało, nawet jak na kozła. Ał!'],
 'Tede': ['Ała! Z tego wersu nie wyjdę bez kolan.', 'Au! Zrzut z bitu na beton.', 'Ał! Boli mocniej niż sample.'],
 'Prince': ['Au! Fioletowy deszcz w kolanach.', 'Ała! Taniec nie przewidywał takiego finału.', 'Ał! Spadek formy i stawów.'],
 'Pezet': ['Ała! Z takiej wysokości tylko w tekście.', 'Au! Kolana na refrenie.', 'Ał! Zeszło z hukiem, a nie z flow.'],
 'Stefan': ['Ała, no! Nie tak to miało być.', 'Au! Moje kolana, moje życie.', 'Ał! Mówiłem, że wysoko.'],
 'Mechanik': ['Ała! Amortyzatory do wymiany.', 'Au! Wahacz w kolanie!', 'Ał! Geometria pękła.'],
 'Tomek': ['Ała! No normalnie jakby ktoś kopnął grawitację.', 'Au! Boli, że hej.', 'Ał! Nie polecam tego skoku.'],
 'Marek': ['Ała! No nie, kolana!', 'Au! Takie rzeczy tylko mnie się zdarzają.', 'Ał! Z tego będzie zwolnienie.'],
 'Katarzyna': ['Ała! To było zupełnie niepotrzebne.', 'Au! Moje kolana protestują!', 'Ał! Proszę o więcej schodów.'],
 'Krzychu': ['Ała! Ale mnie sponiewierało.', 'Au! Kolana jak po wesołym miasteczku.', 'Ał! Po takim skoku piwo smakuje lepiej.'],
 'Żona Krzycha': ['Ała! Mówiłam mu, żeby nie skakać!', 'Au! Kolana, nie jego pomysły!', 'Ał! Tego mężowi nie daruję.'],
 'PeeDee': ['Ała! Gruby bit w kolanach.', 'Au! Beton nie ma sample.', 'Ał! Upadek bez refrenu.'],
 'Michał': ['Ała! Nie "poleciałem", tylko "spadłem"!', 'Au! Wszystko przez ten skok, a nie "przez skok".', 'Ał! Jan Paweł II z góry patrzy i współczuje.'],
 'Prezydent': ['Ała! Dymisja grawitacji!', 'Au! Mój stołek jest niższy.', 'Ał! Wnoszę o śledztwo w sprawie tego upadku.'],
}

src = open('tools/okrzyki.py', encoding='utf-8').read()
NAMES = re.findall(r"^ \('([^']+)', (?:D|M|G),", src, re.M)
assert len(NAMES) == 48 and set(NAMES) == set(LINES), set(NAMES) ^ set(LINES)
out = ['/* wygenerowane przez tools/upadek.py - nie edytowac recznie */', '#define FALLTXT_N 3',
       'static const wchar_t *const FALLTXT[%d][FALLTXT_N] = {' % len(NAMES)]
for n in NAMES:
    assert len(LINES[n]) == 3, n
    out.append(' { /* %s */ %s },' % (n, ', '.join('L"%s"' % t.replace('"', '\\"') for t in LINES[n])))
out.append('};')
open(sys.argv[1], 'w', encoding='utf-8').write('\n'.join(out) + '\n')
print('upadek:', len(NAMES), 'postaci')
