# Strefa 1.2

Prosta strzelanka 3D (FPS) dla jednego gracza z botami, na Windows 11. Napisana w C, tylko na Win32 i OpenGL, bez zewnętrznych bibliotek.

![Podgląd gry](docs/podglad.png)

## Nowości w 1.2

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
| Lewy przycisk myszy | strzał / cięcie nożem |
| Prawy przycisk myszy | pchnięcie nożem |
| F | oglądanie noża |
| Spacja | skok |
| Ctrl lub C | kucanie |
| Shift | cichy chód |
| R | przeładowanie |
| 1 / 2 / 3 | AK-47 / Glock / nóż |
| Q / kółko myszy | poprzednia / następna broń |
| F1 / F2 / F3 (w menu) | poziom trudności |
| [ oraz ] | czułość myszy |
| Esc | pauza |
| F11 | pełny ekran |

## Zasady

Wyeliminuj wszystkich przeciwników, żeby wygrać rundę. Każda kolejna runda to jeden bot więcej (maksymalnie 12). Strzał w głowę zadaje czterokrotne obrażenia. Pchnięcie nożem w plecy zabija od razu.

## Kompilacja

Potrzebny jest MinGW-w64. Na Linuksie (Ubuntu: `sudo apt install gcc-mingw-w64-x86-64`):

```sh
./build.sh
```

## Pliki

- `strefa.c` – rozgrywka, grafika, dźwięk
- `postacie.h` – 25 postaci: tekstury i modele
- `bron.h` – AK-47, Glock, nóż motylkowy
- `mapy.h` – układy 25 map
- `swiat.h` – tekstury map, przedmioty, niebo i otoczenie
- `Strefa.exe` – gotowy program (64-bit)
- `build.sh` – kompilacja
- `tools/mapgen.py` – generator `mapy.h` (`python3 tools/mapgen.py mapy.h`)
- `docs/` – podgląd i film

## Ograniczenia

- Brak gry sieciowej.
- Gra była testowana w wersji linuksowej tego samego kodu; plik `.exe` nie był automatycznie testowany na Windows.
- Film i podgląd pochodzą z wersji testowej; podpisy i podświetlane klawisze są dodane tylko na filmie.
