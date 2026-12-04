# Strefa

Prosta strzelanka 3D (FPS) dla jednego gracza z botami, na Windows 11. Napisana w C, tylko na Win32 i OpenGL, bez zewnętrznych bibliotek.

![Podgląd gry](docs/podglad.png)

Film demonstracyjny (15 s): [docs/demo.mp4](docs/demo.mp4)

## Uruchomienie

1. Pobierz [Strefa.exe](Strefa.exe) (przycisk „Download raw file”).
2. Uruchom. Instalacja nie jest potrzebna.

Plik nie ma podpisu cyfrowego, więc Windows może pokazać ostrzeżenie „Windows ochronił ten komputer”.

## Sterowanie

| Klawisz | Działanie |
|---|---|
| W A S D | ruch |
| Mysz | celowanie |
| Lewy przycisk myszy | strzał |
| Spacja | skok |
| Ctrl lub C | kucanie |
| Shift | cichy chód |
| R | przeładowanie |
| 1 / 2 / Q / kółko myszy | zmiana broni |
| F1 / F2 / F3 (w menu) | poziom trudności |
| [ oraz ] | czułość myszy |
| Esc | pauza |
| F11 | pełny ekran |

## Zasady

Wyeliminuj wszystkich przeciwników, żeby wygrać rundę. Każda kolejna runda to jeden bot więcej (maksymalnie 12). Strzał w głowę zadaje czterokrotne obrażenia.

## Kompilacja

Potrzebny jest MinGW-w64. Na Linuksie (Ubuntu: `sudo apt install gcc-mingw-w64-x86-64`):

```sh
./build.sh
```

## Pliki

- `strefa.c` – cały kod gry
- `Strefa.exe` – gotowy program (64-bit)
- `build.sh` – kompilacja
- `docs/` – podgląd i film

## Ograniczenia

- Jedna mapa, brak gry sieciowej.
- Gra była testowana w wersji linuksowej tego samego kodu; plik `.exe` nie był automatycznie testowany na Windows.
- Film pochodzi z wersji testowej; podpisy i podświetlane klawisze są dodane tylko na filmie.
