# Strefa 1.4

Prosta strzelanka 3D (FPS) na Windows 11: grasz w drużynie 5 na 5 z botami. Napisana w C, tylko na Win32 i OpenGL, bez zewnętrznych bibliotek.

![Podgląd gry](docs/podglad14.png)

## Nowości w 1.4

- Tryb z bombą: **Ciemni** podkładają ją na bombsite A albo B, **Jaśni** bronią i rozbrajają.
- Dwie drużyny po 5. Mecz do 13 wygranych rund, zmiana stron po 12, przy 12:12 remis.
- 34 postacie (17 ciemnych, 17 jasnych), w tym 9 nowych.
- 34 mapy (25 przebudowanych od zera i 9 nowych), każda z bombsite A i B.
- Na każdej mapie bomba jest innym przedmiotem i ma okienko z kodem **2137**. Jaśni mogą kupić zestaw do rozbrajania pasujący do mapy.
- Boty obu drużyn walczą, kupują broń, podkładają, bronią i rozbrajają.

![Bomby i zestawy](docs/bomby.png)

## Zasady rundy

| | |
|---|---|
| Przygotowanie | 10 s bez ruchu i strzelania |
| Czas rundy | 1:55 |
| Zakupy | w pobliżu własnego spawnu, w przygotowaniu i przez 20 s rundy |
| Podkładanie | 3,2 s, tylko na A lub B |
| Bomba | wybucha po 40 s |
| Rozbrajanie | 10 s, z zestawem 5 s |

**Jaśni wygrywają**, gdy minie czas, gdy rozbroją bombę albo gdy wyeliminują ciemnych przed podłożeniem.
**Ciemni wygrywają**, gdy bomba wybuchnie albo gdy wyeliminują wszystkich jasnych. Po podłożeniu śmierć wszystkich ciemnych nie kończy rundy: bombę trzeba jeszcze rozbroić.

Wybuch zadaje obrażenia malejące z odległością; kamizelka zmniejsza je o połowę, ściany nie chronią.

| Odległość | 0 m | 5 m | 10 m | 15 m | 20 m | 25 m | 30 m |
|---|---|---|---|---|---|---|---|
| Bez pancerza | 500 | 450 | 330 | 197 | 95 | 37 | 12 |
| Z pancerzem | 250 | 225 | 165 | 98 | 47 | 18 | 6 |

## Sterowanie

| Klawisz | Działanie |
|---|---|
| W A S D | ruch |
| Mysz | celowanie |
| Lewy przycisk myszy | strzał / cięcie nożem / daleki rzut granatem / podkładanie bomby |
| Prawy przycisk myszy | luneta / pchnięcie nożem / krótki rzut granatem |
| 1 / 2 / 3 / 4 / 5 | broń główna / pistolet / nóż / granaty / bomba |
| E (przytrzymaj) | podkładanie / rozbrajanie |
| G (z bombą w ręce) | upuszczenie bomby |
| Tab (przytrzymaj) | tabela wyników |
| F | oglądanie noża |
| Spacja | skok |
| Ctrl lub C | kucanie |
| Shift | cichy chód |
| R | przeładowanie |
| Q / kółko myszy | poprzednia / następna broń |
| F1 / F2 / F3 (w menu głównym) | poziom trudności |
| [ oraz ] | czułość myszy |
| Esc | pauza |
| F11 | pełny ekran |

Po śmierci obserwujesz kolegów (klik: następny) i wracasz w kolejnej rundzie.

## Zakupy i pieniądze

![Menu zakupów](docs/zakupy.png)

| Klawisz | Działanie |
|---|---|
| B | menu zakupów |
| O | od razu wyposażenie |
| , | magazynek do broni głównej |
| . | magazynek do pistoletu |
| F1 | autozakup |
| F2 | to samo co w poprzedniej rundzie |
| 0, B, Esc | zamknięcie menu |

Sklep zależy od strony.

| B, potem | Ciemni: 1, 2, 3… | Jaśni: 1, 2, 3… |
|---|---|---|
| 1 Pistolety | Glock, USP, P228, Desert Eagle, Dual Berettas | Glock, USP, P228, Desert Eagle, Five-SeveN |
| 2 Strzelby | M3, XM1014 | M3, XM1014 |
| 3 Pistolety maszynowe | MAC-10, MP5, UMP45, P90 | TMP, MP5, UMP45, P90 |
| 4 Karabiny | Galil, AK-47, Scout, SG552, AWP, G3SG1 | Famas, Scout, M4A1, AUG, SG550, AWP |
| 5 Karabin maszynowy | M249 | M249 |
| 6 / 7 | pełna amunicja: główna / pistolet | pełna amunicja: główna / pistolet |
| 8 Wyposażenie | Kamizelka, Kamizelka i hełm, błyskowy, HE, dymny | to samo oraz zestaw do rozbrajania ($400) |

Przykłady: `B 4 2` to AK-47 (ciemni), `B 4 3` to M4A1 (jaśni), `B 8 6` to zestaw (jaśni).

Ekonomia jak w CS: start $800, wygrana runda $3250 (wybuch lub rozbrojenie $3500), przegrane w serii od $1400 do $3400, podłożenie i rozbrojenie +$300, najwięcej $16000. Broń i pancerz zostają, jeśli przeżyjesz.

## Mapy, bomby i zestawy

| Mapa | Bomba | Zestaw |
|---|---|---|
| Bazylika | Relikwiarz | Młotek jubilerski |
| Katedra | Kadzielnica | Wiadro wody |
| Zamek królewski | Skrzynia ze skarbem | Łom |
| Ogrody pałacowe | Szkatułka z klejnotami | Wytrych |
| Komisariat | Pudełko pączków | Głodny pies |
| Remiza strażacka | Gaśnica | Klucz do zaworów |
| Baza wojskowa | Skrzynka amunicyjna | Wiadro wody |
| Rynek miejski | Blokada na koło | Szlifierka kątowa |
| Statek | Beczułka rumu | Kufel pirata |
| Lotnisko | Czarna skrzynka | Magnes neodymowy |
| Szpital | Walizka lekarska | Skalpel |
| Przychodnia | Autoklaw | Klucz nastawny |
| Wypadek na drodze | Defibrylator | Butelka wody |
| Kuchnia restauracji | Szybkowar | Wiadro z lodem |
| Kopalnia | Wiązka dynamitu | Nożyce do lontu |
| Plac budowy | Skrzynka narzędziowa | Łom |
| Rozdzielnia | Akumulator | Izolowane szczypce |
| Gospodarstwo | Bańka z mlekiem | Kot |
| Sortownia pocztowa | Paczka pocztowa | Nożyk do paczek |
| Sąd | Teczka z aktami | Niszczarka |
| Klasztor | Wielka księga | Świeca |
| Baza księżycowa | Kapsuła z próbkami | Przecinak laserowy |
| Cyrk | Pajac w pudełku | Szpilka |
| Dachy kamienic | Wiadro sadzy | Miotła |
| Las | Budka lęgowa | Piła |
| Serwerownia | Laptop | Kubek kawy |
| Kuźnia | Kowadło | Palnik acetylenowy |
| Dzielnica neonów | Torebka | Nożyczki |
| Wioska Mikołaja | Prezent | Rózga |
| Piekarnia | Bochenek chleba | Nóż do chleba |
| Pasieka | Ul | Podkurzacz |
| Kamienica w remoncie | Wiadro farby | Rozpuszczalnik |
| Dojo | Bęben taiko | Bambusowy miecz |
| Korty tenisowe | Torba tenisowa | Rakieta |

## Balans map

Każda mapa ma spawn ciemnych na dole, jasnych na górze, A po lewej, B po prawej i trzy drogi: długą A, środek z łącznikami i długą B. Generator sprawdza przy tym, że spawny się nie widzą, jaśni są na bombsite pierwsi i na każdy bombsite prowadzą dwa wejścia.

**Balans nie jest jeszcze wyrównany: w meczach botów ciemni wygrywają zdecydowanie częściej.**

| Pomiar (same boty, obie drużyny równie inteligentne) | Rundy wygrane przez ciemnych |
|---|---|
| 34 mapy × 30 rund, układ bazowy | 84% |
| 34 mapy × 30 rund, warianty map z tej wersji | 85% |
| tylko 2 pierwsze rundy meczu, 68 rund | 62% |
| próba kontrolna: wszyscy zawsze z tą samą bronią i pancerzem | ok. 64% |

- Modyfikacje układu (zwężone wejścia, zwężony środek, stanowiska obronne, warianty rozstawienia) **nie dały mierzalnej poprawy**. Wariant wybrany jako najlepszy z 24 prób dla każdej mapy wyglądał dobrze (ok. 73%), ale na nowych losowaniach ta różnica zniknęła: to był przypadek.
- Dużą część przewagi robi ekonomia: kto przegra początek, długo gra słabszą bronią, a jaśni mają droższą broń i dodatkowo płacą za zestaw.
- Boty ciemnych podkładały bombę w ok. 70% rund.
- Wyniki dotyczą botów. Z graczem i ludzką taktyką mogą być inne.

## Postacie

Wybór postaci to wybór drużyny.

- **Ciemni:** Biskup, Król, Królowa, Policjant, Strażak, Żołnierz, Strażniczka, Górnik, Elektryk, Rolnik, Listonosz, Sędzia, Zakonnica, Kominiarz, Leśnik, Programista, Thomas Blacksmither.
- **Jaśni:** Papież, Marynarz, Pilot, Lekarka, Pielęgniarka, Ratownik, Kucharz, Budowlaniec, Astronautka, Klaun, Prostytutka, Święty Mikołaj, Piekarz, Pszczelarz, Malarz, Karateka, Tenisistka.

Twarze i stroje są malowane w kodzie; to nie są portrety prawdziwych osób.

## Obrażenia

Z bliska: **bez pancerza / z pancerzem**. Z odległością obrażenia maleją. Kamizelka chroni tułów i brzuch, hełm głowę, nogi nie są chronione. Każdy ma 100 zdrowia. Przeciw swojej drużynie broń i granaty nie działają.

| Broń | Cena | Głowa | Tułów | Brzuch | Nogi |
|---|---|---|---|---|---|
| Glock-18 | $200 | 120 / 56 | 30 / 14 | 37 / 17 | 22 |
| USP .45 | $200 | 140 / 70 | 35 / 17 | 43 / 22 | 26 |
| P228 | $300 | 152 / 97 | 38 / 24 | 47 / 30 | 28 |
| Desert Eagle | $700 | 252 / 234 | 63 / 58 | 78 / 73 | 47 |
| Five-SeveN | $500 | 128 / 116 | 32 / 29 | 40 / 36 | 24 |
| Dual Berettas | $400 | 160 / 100 | 40 / 25 | 50 / 31 | 30 |
| M3 Super 90 (×9 śrutów) | $1050 | 104 / 52 | 26 / 13 | 32 / 16 | 19 |
| XM1014 (×6 śrutów) | $2000 | 80 / 64 | 20 / 16 | 25 / 20 | 15 |
| MAC-10 | $1050 | 116 / 66 | 29 / 16 | 36 / 20 | 21 |
| TMP | $1250 | 104 / 62 | 26 / 15 | 32 / 19 | 19 |
| MP5 Navy | $1500 | 112 / 70 | 28 / 17 | 35 / 21 | 21 |
| UMP45 | $1200 | 140 / 91 | 35 / 22 | 43 / 28 | 26 |
| P90 | $2000 | 104 / 71 | 26 / 17 | 32 / 22 | 19 |
| Galil | $1800 | 120 / 93 | 30 / 23 | 37 / 29 | 22 |
| Famas | $2050 | 120 / 84 | 30 / 21 | 37 / 26 | 22 |
| Scout | $1700 | 352 / 299 | 88 / 74 | 110 / 93 | 66 |
| AK-47 | $2700 | 144 / 111 | 36 / 27 | 45 / 34 | 27 |
| M4A1 | $3100 | 132 / 92 | 33 / 23 | 41 / 28 | 24 |
| SG552 | $3000 | 120 / 114 | 30 / 28 | 37 / 35 | 22 |
| AUG | $3400 | 112 / 100 | 28 / 25 | 35 / 31 | 21 |
| AWP | $4750 | 460 / 448 | 115 / 112 | 143 / 140 | 86 |
| G3SG1 | $5000 | 320 / 264 | 80 / 66 | 100 / 82 | 60 |
| SG550 | $5000 | 320 / 264 | 80 / 66 | 100 / 82 | 60 |
| M249 | $4200 | 140 / 112 | 35 / 28 | 43 / 35 | 26 |

## Uruchomienie

1. Pobierz [Strefa.exe](Strefa.exe) (przycisk „Download raw file”).
2. Uruchom. Instalacja nie jest potrzebna.

Plik nie ma podpisu cyfrowego, więc Windows może pokazać ostrzeżenie „Windows ochronił ten komputer”.

Film demonstracyjny z wersji 1.0 (stary tryb): [docs/demo.mp4](docs/demo.mp4)

## Kompilacja

Potrzebny jest MinGW-w64. Na Linuksie (Ubuntu: `sudo apt install gcc-mingw-w64-x86-64`):

```sh
./build.sh
```

## Pliki

- `strefa.c` – rozgrywka gracza, grafika, dźwięk
- `tryb.h` – mecz, rundy, bomba, ekonomia
- `boty.h` – sztuczna inteligencja (ta sama dla obu drużyn, różnią się tylko zadania)
- `bomba.h` – modele bomb, zestawów i okienka z kodem
- `hud.h` – menu i informacje na ekranie
- `postacie.h` – 34 postacie: tekstury i modele
- `bron.h` – AK-47, Glock, nóż motylkowy
- `arsenal.h` – parametry broni, obrażenia, układ sklepu, modele
- `walka.h` – zakupy i granaty
- `mapy.h` – układy 34 map
- `swiat.h` – tekstury map, przedmioty, niebo i otoczenie
- `Strefa.exe` – gotowy program (64-bit)
- `build.sh` – kompilacja
- `tools/mapgen.py` – generator `mapy.h` (`python3 tools/mapgen.py mapy.h`)
- `docs/` – obrazki i film

## Ograniczenia

- Brak gry sieciowej.
- Boty nie rzucają granatów.
- Klawisz G upuszcza tylko bombę.
- Drużyny są stałe w obrębie połowy; po zmianie stron wybierasz postać z drugiej drużyny.
- Żeby podłożyć bombę, trzeba ją najpierw wziąć do ręki (5), stanąć na A lub B i trzymać lewy przycisk albo E.
- Balans był mierzony meczami samych botów. Z ludźmi może wyglądać inaczej.
- Obrażenia, ceny i szybkostrzelność pochodzą z odpowiedników w CS:GO. Czasy przeładowania, rozrzut i ceny amunicji są przybliżone.
- Gra była testowana w wersji linuksowej tego samego kodu; plik `.exe` nie był automatycznie testowany na Windows.
