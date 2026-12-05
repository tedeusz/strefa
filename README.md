# Strefa 1.6

Prosta strzelanka 3D (FPS) na Windows 11: grasz w drużynie 5 na 5 z botami. Napisana w C, tylko na Win32 i OpenGL, bez zewnętrznych bibliotek.

![Podgląd gry](docs/podglad14.png)

## Nowości w 1.6

- **Okrzyki bojowe:** każda z 40 postaci ma 10 własnych docinków pasujących do zawodu, po polsku, z napisem na ekranie. Odzywa się tylko żywa postać (gdy zginie w pół zdania, milknie): czasem sama z siebie, czasem po eliminacji przeciwnika.
- Głosy są **syntetyczne** (neuronowy syntezator [Piper](https://github.com/OHF-Voice/piper1-gpl), użyty tylko do przygotowania nagrań). Bazują na trzech polskich modelach: darkman, mc_speech i gosia; postacie różnią się wysokością, tempem i efektem. Nie naśladują żadnych znanych osób.
- **Muzyka w tle**, inna na każdej mapie, z odgłosami otoczenia.
- **Własny odgłos strzału** dla każdej z 24 broni palnych (wygenerowany w kodzie, nie z nagrań).
- **Kroki** kolegów i przeciwników: inne podłoże i pogłos na każdej mapie. Cichy chód (Shift) i kucanie są niesłyszalne; **skok i lądowanie słychać zawsze**. Boty słyszą to na tych samych zasadach (do 12 m, za ścianą do 8 m).
- Ta sama zasada (ciszej z odległością, za ścianą o 33% słabiej) dotyczy wszystkich dźwięków od postaci: kroków, okrzyków, strzałów i klikania kodu bomby. Strzał niesie do ok. 70 m, reszta do ok. 26 m. Napis okrzyku pojawia się tylko wtedy, gdy go słychać.
- Luneta pod prawym przyciskiem myszy ma nowy wygląd: podziałka, obręcz i opis powiększenia.
- Podłożona bomba ma diodę na antence, która błyska razem z pikaniem: wolno na początku, coraz szybciej przed wybuchem, z czerwoną poświatą widoczną z okolicy. Po rozbrojeniu świeci na zielono.
- F5 włącza i wyłącza muzykę, F6 okrzyki.

## Nowości w 1.5

- 6 nowych postaci: **Michael Goat**, **Pezet**, **Mechanik** (Ciemni) oraz **Tede**, **Prince**, **Stefan** (Jaśni). Razem 40, po 20 na stronę.
- 6 nowych map z własną bombą i zestawem: Open space, Studio nagrań, Bar z kebabem, Osiedle, Zbrojownia, Warsztat samochodowy. Razem 40.
- Spawn Jaśnych przesunięty dalej od obu bombsite'ów (średnio z ok. 8 m na ok. 20 m).
- Ciemni lepiej pilnują bomby: stają z widokiem na nią, reagują na rozbrajanie i nie zastygają, gdy bomba leży. Czasem chwilę czekają, bo rozbrajający może tylko udawać (fake).
- Granat leci dopiero po puszczeniu przycisku myszy.
- Czerwony celownik na przeciwniku, znak zakazu na swoim.
- Ogień do swoich: pełne obrażenia, za zabicie swojego -1 frag.
- Boty strzelają celniej, szybciej reagują i strzelają seriami z broni automatycznej (na każdym poziomie trudności).
- Zestaw do rozbrajania (przedmiot z danej mapy) widać na plecach niosącego i na miniaturce Twojej postaci.
- Po podłożeniu Jaśni odbijają bombsite razem, pod presją czasu pchają się do bomby i rzadziej przerywają rozbrajanie.
- Boty omijają się nawzajem, wychodzą z zaklinowania i częściej zmieniają pozycje.
- Boty słyszą bieganie (kucanie i cichy chód z Shiftem są ciche), przekazują swoim, gdzie widzą wroga, i szybciej ruszają się na boki w walce.
- Boty obu drużyn czasem chowają się za osłoną (przy przeładowaniu albo po mocnym trafieniu) i szybciej strzelają, gdy stoją i pilnują kąta.
- Część Jaśnych w każdej rundzie trzyma kąt przy osłonie z widokiem na jedno wejście i nie biegnie za hałasem.

![Nowe postacie](docs/postacie15.png)

## Bomby i zestawy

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
| Lewy przycisk myszy | strzał / cięcie nożem / daleki rzut granatem (po puszczeniu) / podkładanie bomby |
| Prawy przycisk myszy | luneta (Scout, AWP, G3SG1, SG550: dwa powiększenia; SG552, AUG: jedno) / pchnięcie nożem / krótki rzut granatem (po puszczeniu) |
| 1 / 2 / 3 / 4 / 5 | broń główna / pistolet / nóż / granaty / bomba |
| E (przytrzymaj) | podkładanie / rozbrajanie |
| G (z bombą w ręce) | upuszczenie bomby |
| Tab (przytrzymaj) | tabela wyników |
| F | oglądanie noża |
| Spacja | skok |
| Ctrl lub C | kucanie |
| Shift | cichy chód (bez odgłosu kroków) |
| R | przeładowanie |
| Q / kółko myszy | poprzednia / następna broń |
| F1 / F2 / F3 (w menu głównym) | poziom trudności |
| [ oraz ] | czułość myszy |
| Esc | pauza |
| F11 | pełny ekran |
| F5 | muzyka włączona / wyłączona |
| F6 | okrzyki włączone / wyłączone |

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
| Open space | Ekspres do kawy | Odkamieniacz |
| Studio nagrań | Konsola mikserska | Nożyce do kabli |
| Bar z kebabem | Rożen z kebabem | Nóż do kebaba |
| Osiedle | Boombox | Młotek |
| Zbrojownia | Hełm rycerski | Otwieracz do konserw |
| Warsztat samochodowy | Opona | Wielki gwóźdź |

## Balans map

Każda mapa ma spawn ciemnych na dole, jasnych na górze, A po lewej, B po prawej i trzy drogi: długą A, środek z łącznikami i długą B. Generator sprawdza przy tym, że spawny się nie widzą, jaśni są na bombsite pierwsi i na każdy bombsite prowadzą dwa wejścia. Od 1.5 jaśni startują dalej od bombsite'ów.

**Balans nie jest jeszcze wyrównany: w meczach botów ciemni wygrywają częściej.**

Dalszy spawn jasnych (same boty, 34 mapy × 30 rund, przed pozostałymi zmianami z 1.5):

| Losowanie | Ciemni wygrywają: spawn z 1.4 | spawn z 1.5 |
|---|---|---|
| pierwsze | 86% | 84% |
| drugie | 84% | 81% |

- Odwrotny wariant (ciemni dalej) dał 83% i 84%.
- Po zmianach w zachowaniu botów zrobiony był tylko krótki test (40 map × 3 rundy): ciemni 62% przed i 65% po. To za mała próba, żeby wyciągać wnioski, i nie da się jej porównać z tabelą wyżej (to same początkowe rundy).
- Po wzmocnieniu botów ten sam krótki test dał 65% przed i 66% po: bez wyraźnej zmiany.
- W 1.4 modyfikacje układu map nie dały mierzalnej poprawy, a dużą część przewagi robiła ekonomia.
- Wyniki dotyczą botów. Z graczem i ludzką taktyką mogą być inne.

## Postacie

Wybór postaci to wybór drużyny.

- **Ciemni:** Biskup, Król, Królowa, Policjant, Strażak, Żołnierz, Strażniczka, Górnik, Elektryk, Rolnik, Listonosz, Sędzia, Zakonnica, Kominiarz, Leśnik, Programista, Thomas Blacksmither, Michael Goat, Pezet, Mechanik.
- **Jaśni:** Papież, Marynarz, Pilot, Lekarka, Pielęgniarka, Ratownik, Kucharz, Budowlaniec, Astronautka, Klaun, Prostytutka, Święty Mikołaj, Piekarz, Pszczelarz, Malarz, Karateka, Tenisistka, Tede, Prince, Stefan.

Postacie to uproszczone, rysunkowe figurki malowane w kodzie, nie ze zdjęć. Wzrost i budowa różnią się tylko wyglądem: pole trafień jest u wszystkich takie samo.

## Obrażenia

Z bliska: **bez pancerza / z pancerzem**. Z odległością obrażenia maleją. Kamizelka chroni tułów i brzuch, hełm głowę, nogi nie są chronione. Każdy ma 100 zdrowia. Ogień do swoich jest włączony: broń, nóż i granaty ranią kolegów tak samo jak przeciwników, a za zabicie swojego odejmowany jest frag (i nie ma za to pieniędzy). Gdy celujesz w przeciwnika, celownik robi się czerwony; gdy w swojego, zamiast celownika pojawia się znak zakazu. Boty nie strzelają, gdy kolega stoi im na linii strzału.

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

- `strefa.c` – rozgrywka gracza, grafika, mikser dźwięku
- `dzwieki.h` – odgłosy strzałów
- `kroki.h` – kroki, skok i lądowanie
- `muzyka.h` – muzyka map
- `glosy.h` – kto i kiedy krzyczy
- `okrzyki.h`, `okrzyki.bin` – teksty i nagrania okrzyków (wbudowane w exe)
- `tryb.h` – mecz, rundy, bomba, ekonomia
- `boty.h` – sztuczna inteligencja (ta sama dla obu drużyn, różnią się tylko zadania)
- `bomba.h` – modele bomb, zestawów i okienka z kodem
- `hud.h` – menu i informacje na ekranie
- `postacie.h` – 40 postaci: tekstury i modele
- `bron.h` – AK-47, Glock, nóż motylkowy
- `arsenal.h` – parametry broni, obrażenia, układ sklepu, modele
- `walka.h` – zakupy i granaty
- `mapy.h` – układy 40 map
- `swiat.h` – tekstury map, przedmioty, niebo i otoczenie
- `Strefa.exe` – gotowy program (64-bit)
- `build.sh` – kompilacja
- `tools/mapgen.py` – generator `mapy.h` (`python3 tools/mapgen.py mapy.h`)
- `tools/okrzyki.py` – generator okrzyków (`python3 tools/okrzyki.py KATALOG_Z_MODELAMI`, wymaga piper-tts, ffmpeg i modeli głosów, których nie ma w repozytorium)
- `docs/` – obrazki i film

## Głosy: źródła

Modele głosów Piper `pl_PL` [darkman i gosia](https://github.com/OHF-Voice/voice-datasets) oraz [mc_speech](https://www.kaggle.com/datasets/czyzi0/the-mc-speech-dataset). Ich karty podają dla nagrań licencję CC0 oraz dotrenowanie z angielskiego głosu `lessac`. Dane `lessac` mają osobne warunki, więc przed wykorzystaniem komercyjnym trzeba to sprawdzić.

## Ograniczenia

- Brak gry sieciowej.
- Boty nie rzucają granatów i nie skaczą.
- Dźwięk jest mono: słychać, jak daleko ktoś jest, ale nie z której strony.
- Klawisz G upuszcza tylko bombę.
- Drużyny są stałe w obrębie połowy; po zmianie stron wybierasz postać z drugiej drużyny.
- Żeby podłożyć bombę, trzeba ją najpierw wziąć do ręki (5), stanąć na A lub B i trzymać lewy przycisk albo E.
- Balans był mierzony meczami samych botów. Z ludźmi może wyglądać inaczej.
- Obrażenia, ceny i szybkostrzelność pochodzą z odpowiedników w CS:GO. Czasy przeładowania, rozrzut i ceny amunicji są przybliżone.
- Gra była testowana w wersji linuksowej tego samego kodu; plik `.exe` nie był automatycznie testowany na Windows.
