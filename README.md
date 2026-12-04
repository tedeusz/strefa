# Strefa 1.3

Prosta strzelanka 3D (FPS) dla jednego gracza z botami, na Windows 11. Napisana w C, tylko na Win32 i OpenGL, bez zewnętrznych bibliotek.

![Podgląd gry](docs/podglad.png)

## Nowości w 1.3

- 24 bronie palne i 3 granaty (zestaw z CS 1.6) oraz nóż.
- Menu zakupów ze skrótami jak w CS 1.6, pieniądze, kamizelka i hełm.
- Różne obrażenia za głowę, tułów, brzuch i nogi, wartości wzorowane na CS:GO.
- Granat HE, błyskowy i dymny, lunety, strzelby ładowane po jednym naboju.
- Poprawka: boty nie klinują się już przy przedmiotach.

![Menu zakupów](docs/zakupy.png)

## Zakupy

Zaczynasz z Glockiem i $800. Kupować można przez 90 sekund od startu rundy, w dowolnym miejscu mapy. Przez pierwsze 5 sekund nikt się nie rusza ani nie strzela.

| Klawisz | Działanie |
|---|---|
| B | menu zakupów |
| O | od razu wyposażenie |
| , | magazynek do broni głównej |
| . | magazynek do pistoletu |
| F1 | autozakup |
| F2 | to samo co w poprzedniej rundzie |
| TAB (w menu) | układ terrorystów / antyterrorystów |
| 0, B, Esc | zamknięcie menu |

Cyfry w menu (klawiatura główna lub numeryczna). Domyślny układ to terroryści.

| B, potem | Terroryści: 1, 2, 3… | Antyterroryści: 1, 2, 3… |
|---|---|---|
| 1 Pistolety | Glock, USP, P228, Desert Eagle, Dual Berettas | Glock, USP, P228, Desert Eagle, Five-SeveN |
| 2 Strzelby | M3, XM1014 | M3, XM1014 |
| 3 Pistolety maszynowe | MAC-10, MP5, UMP45, P90 | TMP, MP5, UMP45, P90 |
| 4 Karabiny | Galil, AK-47, Scout, SG552, AWP, G3SG1 | Famas, Scout, M4A1, AUG, SG550, AWP |
| 5 Karabin maszynowy | M249 | M249 |
| 6 / 7 | pełna amunicja: główna / pistolet | pełna amunicja: główna / pistolet |
| 8 Wyposażenie | Kamizelka, Kamizelka i hełm, błyskowy, HE, dymny | jak obok |

Przykłady: `B 4 2` to AK-47, `B TAB 4 3` to M4A1, `B 4 5` to AWP (układ terrorystów).

**Pieniądze:** $3250 za wygraną rundę, nagroda za trafienie zależy od broni (np. AWP $100, karabiny $300, pistolety maszynowe zwykle $600, strzelby $900, nóż $1500), najwięcej $16000. Broń, pancerz i granaty zostają na kolejną rundę. Po śmierci gra zaczyna się od nowa.

## Obrażenia

Z bliska: **bez pancerza / z pancerzem**. Z odległością obrażenia maleją. Kamizelka chroni tułów i brzuch, hełm głowę, nogi nie są chronione. Bot ma 100 zdrowia; od 3. rundy boty noszą kamizelki, od 5. także hełmy.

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

## Z wersji 1.2

- Wybór mapy: po wybraniu postaci pojawia się ekran z 25 planami i podglądem 3D. Domyślnie zaznaczona jest mapa pasująca do postaci.
- 25 map pod 25 zawodów, każda z własnym układem, teksturami podłogi i ścian, przedmiotami i niebem.
- Przedmioty są przeszkodami: dają osłonę, a na niższe można wskoczyć.

| | | | | |
|---|---|---|---|---|
| Bazylika | Katedra | Zamek królewski | Ogrody pałacowe | Komisariat |
| Remiza strażacka | Baza wojskowa | Rynek miejski | Statek | Lotnisko |
| Szpital | Przychodnia | Wypadek na drodze | Kuchnia restauracji | Kopalnia |
| Plac budowy | Rozdzielnia | Gospodarstwo | Sortownia pocztowa | Sąd |
| Klasztor | Baza księżycowa | Cyrk | Dachy kamienic | Las |

## Z wersji 1.1

- 25 postaci do wyboru, boty bez powtórek, teksturowane AK-47 i Glock, nóż motylkowy ze sprężystą fizyką.
- Twarze i stroje malowane w kodzie. Postacie są fikcyjne i nie przedstawiają prawdziwych osób.

Film demonstracyjny z wersji 1.0: [docs/demo.mp4](docs/demo.mp4)

## Uruchomienie

1. Pobierz [Strefa.exe](Strefa.exe) (przycisk „Download raw file”).
2. Uruchom. Instalacja nie jest potrzebna.

Plik nie ma podpisu cyfrowego, więc Windows może pokazać ostrzeżenie „Windows ochronił ten komputer”.

## Sterowanie

| Klawisz | Działanie |
|---|---|
| W A S D | ruch |
| Mysz | celowanie |
| Lewy przycisk myszy | strzał / cięcie nożem / daleki rzut granatem |
| Prawy przycisk myszy | luneta / pchnięcie nożem / krótki rzut granatem |
| F | oglądanie noża |
| Spacja | skok |
| Ctrl lub C | kucanie |
| Shift | cichy chód |
| R | przeładowanie |
| 1 / 2 / 3 / 4 | broń główna / pistolet / nóż / granaty |
| Q / kółko myszy | poprzednia / następna broń |
| B, O, `,` `.`, F1, F2 | zakupy (wyżej) |
| F1 / F2 / F3 (w menu głównym) | poziom trudności |
| [ oraz ] | czułość myszy |
| Esc | pauza |
| F11 | pełny ekran |

## Zasady

Wyeliminuj wszystkich przeciwników, żeby wygrać rundę. Każda kolejna runda to jeden bot więcej (maksymalnie 12). Strzał w głowę zadaje czterokrotne obrażenia (hełm je zmniejsza). Pchnięcie nożem w plecy zabija od razu.

## Kompilacja

Potrzebny jest MinGW-w64. Na Linuksie (Ubuntu: `sudo apt install gcc-mingw-w64-x86-64`):

```sh
./build.sh
```

## Pliki

- `strefa.c` – rozgrywka, grafika, dźwięk
- `postacie.h` – 25 postaci: tekstury i modele
- `bron.h` – AK-47, Glock, nóż motylkowy
- `arsenal.h` – parametry wszystkich broni, obrażenia, układ menu, modele
- `walka.h` – zakupy i granaty
- `mapy.h` – układy 25 map
- `swiat.h` – tekstury map, przedmioty, niebo i otoczenie
- `Strefa.exe` – gotowy program (64-bit)
- `build.sh` – kompilacja
- `tools/mapgen.py` – generator `mapy.h` (`python3 tools/mapgen.py mapy.h`)
- `docs/` – podgląd i film

## Ograniczenia

- Brak gry sieciowej.
- Boty nie kupują broni i nie rzucają granatów; strzelają z jednego typu broni.
- Pominięte z CS 1.6: zestaw do rozbrajania, noktowizor, tarcza, nakręcanie tłumika i tryb serii.
- Obrażenia, ceny i szybkostrzelność pochodzą z odpowiedników w CS:GO (np. M3 → Nova, TMP → MP9, Scout → SSG 08). Czasy przeładowania, rozrzut i ceny amunicji są przybliżone.
- Gra była testowana w wersji linuksowej tego samego kodu; plik `.exe` nie był automatycznie testowany na Windows.
- Film i podgląd pochodzą z wersji testowej; podpisy i podświetlane klawisze są dodane tylko na filmie.
