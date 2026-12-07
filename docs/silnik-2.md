# Silnik graficzny 2.0

Cel: wszystkie opcje 1.x, ale z ładnym, realistycznym obrazem. Zasada dla obu linii: **jedna gra, jeden kod rozgrywki, dwa sposoby rysowania**. Dzięki temu rozwój 1.x i 2.x kosztuje tyle co jeden.

## Jak to jest zbudowane

- Cała gra (logika, boty, dźwięk, HUD, sieć, mapy) jest wspólna i nie wie, którym silnikiem jest rysowana.
- Rysowanie sceny 3D jest w dwóch funkcjach `scenePass(pass)` i `sceneWeapon()` w `strefa.c`; klasycznie wołają je po kolei, silnik 2.0 woła je kilka razy (cień, obraz główny, broń).
- `r2.h` (Windows, tylko gdy kompilacja ma `-DSTREFA_R2`) podmienia to, co karta robi z poleceniami `glBegin`/listami wyświetlania: shadery, cień słońca, HDR, SSAO, bloom, tonemapping ACES, FXAA. HUD rysuje się po końcowym obrazie bez zmian.
- Materiał przechodzi przez stan `glMaterial` (zapisuje się też w listach wyświetlania): `shininess` to włączona tekstura (obsługują to `glEnable/glDisable(GL_TEXTURE_2D)` przez `r2En/r2Dis`), `emission.r` to „bez oświetlenia”, `specular.r` to 1 − chropowatość, `specular.g` to metaliczność (`r2Mat(rough, metal, unlit)`).
- Normalne powierzchni liczy shader z pochodnych położenia (ścianki płaskie), więc nie trzeba było dotykać kodu rysującego mapy.
- Gdy karta nie obsłuży shaderów (stary sterownik), `r2Init()` zwraca 0 i gra rysuje klasycznie. **F9** przełącza w locie 2.0 ↔ klasyczna.

## Wersje i budowanie

- `./build.sh` buduje wersję z pliku `WERSJA`: 1.x bez `-DSTREFA_R2` (grafika klasyczna, jak dotąd), 2.x i wyższe z silnikiem 2.0. Wszystko poza `r2.h` i kilkoma wywołaniami w `strefa.c` jest identyczne.
- Android: bez zmian (nie używa `r2.h`). Silnik 2.0 na Androidzie to osobny etap, tylko na życzenie.
- Rozwój: zmiany rozgrywki robimy na gałęzi 1.x i regularnie scalamy do gałęzi 2.0 (`git merge`); konflikty są rzadkie, bo silnik 2.0 jest w osobnym pliku. Nowe efekty wizualne w 1.x dopisuje się raz (zwykłe `glBegin`), a w 2.0 dostają światło i cień automatycznie; jeśli coś ma świecić albo być błyszczące, dodaje się jedno wywołanie `r2Mat`.
- Reguła „wyższa wersja zawiera wszystko, co niższa” jest zachowana: 2.x ma całą rozgrywkę 1.x.

## Co jest zrobione (2.0, etap 1)

- Cień słońca: mapa głębi 4096², PCF z obrotem próbek, przesunięcie wzdłuż normalnej, przyciąganie do teksela (bez migotania), obszar ±38 m wokół gracza.
- Oświetlenie: kierunek i barwa słońca zależne od mapy, niebo i odbicie od ziemi (półsferyczne), GGX (chropowatość/metaliczność), mgła w kolorze nieba, mapy z sufitem oświetlone „lampą” z góry (tymczasowo).
- Obraz: HDR RGBA16F, SSAO (12 próbek), bloom w dwóch rozdzielczościach, ACES, lekkie nasycenie, winieta, FXAA.
- Test w środowisku bez karty (Mesa/xvfb): `shim/r2t.c` renderuje cztery mapy klasycznie i w 2.0. Na prawdziwej karcie Windows nie uruchamiane (patrz ryzyka).

## Plan (kolejne etapy, w kolejności opłacalności)

1. **Światło per mapa**: tabela pór dnia i barw (świt, południe, zachód, noc), lampy punktowe z cieniem dla map wnętrzowych (kuchnia, serwerownia…), emisja okien i lamp, bloom od źródeł światła.
2. **Materiały**: chropowatość i metaliczność per obiekt (broń, metal, kafelki, drewno), mapy normalnych generowane procedurą (cegła, kostka, deski), wilgotne i błyszczące podłogi, odbicia w ekranie (SSR) na gładkich podłogach.
3. **Postacie**: siatki zamiast brył. Gładkie normalne, szkielet z skinningiem, głowa parametryczna (rzeźbiona z wielu elips łączonych gładko, parametry per postać: nos, szczęka, brwi, policzki), skóra z cieniowaniem rozpraszającym pod powierzchnią, pory, zarost, oczy z rogówką i tęczówką, włosy kartami. Cel: twarze jak prawdziwych ludzi, nie zabawki.
4. **Animacja**: szkielet z blendowaniem ruchów, IK stóp i celowania, dynamika drugorzędna (ubranie, włosy, ekwipunek), mimika (blendshape'y, synchronizacja ust z głosem postaci).
5. **Efekty**: dym i ogień wolumetryczny, światło przez dym (god rays), rozbłyski jako światło dynamiczne, ślady po kulach z głębią, pogoda i kurz.
6. **Zasoby zewnętrzne (opcjonalnie)**: wczytywanie modeli glTF i tekstur (cgltf i stb_image, same nagłówki w C, licencje domena publiczna/MIT), jeśli zdecydujemy się na gotowe, licencjonowane głowy i ciała zamiast generowanych.

## Ryzyka i uwagi

- r2.h używa GLSL 1.30 w profilu zgodności (wbudowane `gl_ModelViewMatrix` itd.), co działa w sterownikach NVIDIA, AMD i Intel na Windows 10/11, ale **nie było uruchamiane na prawdziwej karcie**. Jeśli coś pójdzie źle, F9 wraca do grafiki klasycznej, a w razie błędu kompilacji shaderów gra od razu rysuje klasycznie.
- Szacunek kosztu: cień dubluje rysowanie świata; przy kartach zintegrowanych można zmniejszyć mapę cienia (`R2_SHADOW`) albo wyłączyć SSAO.
