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

## Co jest zrobione (2.0, etap 1: silnik)

- Cień słońca: mapa głębi 4096², PCF z obrotem próbek, przesunięcie wzdłuż normalnej, przyciąganie do teksela (bez migotania), obszar ±38 m wokół gracza.
- Oświetlenie: kierunek i barwa słońca zależne od mapy, niebo i odbicie od ziemi (półsferyczne), GGX (chropowatość/metaliczność), mgła w kolorze nieba, mapy z sufitem oświetlone „lampą” z góry (tymczasowo).
- Obraz: HDR RGBA16F, SSAO (12 próbek), bloom w dwóch rozdzielczościach, ACES, lekkie nasycenie, winieta, FXAA.
- Test w środowisku bez karty (Mesa/xvfb): `shim/r2t.c` renderuje cztery mapy klasycznie i w 2.0. Na prawdziwej karcie Windows nie uruchamiane (patrz ryzyka).

## Serwer i wersje

Serwer jest niezależny od wersji grafiki: gra toczy się tak samo w 1.x i 2.x, różni się tylko sposób rysowania. Protokół ma własny stały numer (`PROTO` w `serwer/serwer.c`), klient nie wysyła ani wersji gry, ani informacji o grafice, więc w jednym pokoju mogą grać razem gracze 1.x i 2.x (także Android). Zasada dla kodu: **nic w `r2.h` i `twarz.h` nie wpływa na stan gry** (kolizje, trafienia w głowę, boty, sieć liczą się z logiki i wymiarów brył, nie z siatki, którą rysuje 2.0).

## Co jest zrobione (2.0, etap 2: twarze)

- `twarz.h`: głowa 2.0 budowana raz na postać (lista wyświetlania). Ta sama bryła i wymiary co w 1.x (czapki, trafienia, portrety pasują), ale rzeźbiona: brwi, oczodoły, grzbiet i skrzydełka nosa, kości policzkowe, wargi z rowkiem, broda, fałdy nosowo-wargowe, powieki z brzegiem. Proporcje zależą od postaci (płeć, wiek, sylwetka, losowa zmienność z numeru postaci). Gładkie normalne i tanie zaciemnienie we wgłębieniach.
- Oczy: osobne kule z twardówką, tęczówką z włókienkami, źrenicą i rogówką (odbicie nieba i słońca); otwór oka z ostrymi kącikami jest częścią siatki, a linia rzęs i brwi z pojedynczych włosów są na teksturze dopasowanej do tego otworu.
- Skóra (shader, rodzaj materiału 2): mikrorzeźba porów, rozpraszanie pod powierzchnią (czerwień na granicy cienia), dwa połyski z mocniejszym na nosie, czole i ustach, meszek na brzegach.
- Włosy i zarost (rodzaj 3): osobna powłoka nad skórą z maską linii włosów, brzeg wycinany w shaderze z dokładnością do piksela, pasma i połysk Kajiya-Kay w dwóch warstwach.
- Okulary: obwódki (torus), mostek i zauszniki jako geometria, nie malunek.
- Portrety w HUD (listy graczy, lista zabójstw, miniatura) idą tym samym shaderem w trybie portretowym (`r2PortraitBegin/End` w `r2.h`: światło studyjne w układzie kamery, bez cienia i mgły, tonemapping w shaderze, bo rysuje się już po obrazie końcowym). Listy wyświetlania portretów są osobne dla 1.x i 2.0 (przełączanie F9).

## Co jest zrobione (2.2, glowy z MakeHuman)

- tools/glowy/mkhead.py (Blender jako modul bpy + MPFB2) generuje dla kazdej z 40 postaci glowe .glb; tools/pakuj_glowy.py pakuje je do glowy.bin, wbudowanego w exe (.incbin).
- twarz.h: tzMhTry(id) wczytuje glowe (gltfLoad), wypieka ja w uklad glowy gry (gltfBakeHead), koloruje wierzcholki (zaciemnienie we wglebieniach, wargi, brzegi powiek), a wlosy, brwi i zarost tworzy jako powloki z maski na podzielonej siatce skory. Gdy glowy brak, dziala stara glowa proceduralna.
- Paczki zasobow MakeHuman (brwi, rzesy, tekstury skory) byly nieosiagalne, dlatego te elementy daje nasz shader.

## Co jest zrobione (2.1, modele glTF)

Decyzja: zostajemy przy własnym silniku w czystym C (jeden plik, jeden exe, wspólny kod z 1.x), a twarze i animacje biorą gotowe zasoby przez glTF, zamiast przechodzić na zewnętrzny silnik (Filament, bgfx, Godot) i przepisywać grę.

- `gltf.h` (tylko R2_BUILD): `gltfLoad` czyta `.glb` z pamięci (cgltf + stb_image, tylko PNG i JPEG), `gltfClip` znajduje klip po nazwie, `gltfPose(model, klip, czas)` ustawia pozę (z zapętleniem; interpolacja liniowa, schodkowa i sześcienna), `gltfDraw` liczy skinning na CPU i rysuje trybem natychmiastowym jak reszta gry, `gltfMeasure` podaje wysokość do skalowania. Rodzaj materiału silnika (skóra, włosy, oko) dobierany z nazwy materiału w pliku, więc modele z MakeHuman trafią na właściwy shader.
- Układ: glTF patrzy w +Z, gra w -Z przy yaw 0, więc wołający obraca model o 180 stopni wokół Y.
- Zasoby: MakeHuman (eksport w CC0, także komercyjnie), animacje Mixamo (do użycia w grze, bez redystrybucji samych plików). Biblioteki w `ext/` z licencjami.
- Test: model Khronos CesiumMan (szkielet, 57 kanałów animacji, tekstura) rysuje się w grze z cieniem, SSAO i mgłą. Wczytywanie nie zmienia jeszcze wyglądu postaci w grze.

## Plan (kolejność ustalona z Tede)

1. ~~Twarze~~ (etap 2, zrobione w pierwszej wersji). Dalej: tekstury twarzy 512 i 1024, nozdrza i łzawniki, zęby i wnętrze ust, uszy z małżowiną, mimika.
2. **Materiały**: chropowatość i metaliczność per obiekt (broń, metal, kafelki, drewno), mapy normalnych generowane procedurą (cegła, kostka, deski), wilgotne i błyszczące podłogi, odbicia w ekranie (SSR) na gładkich podłogach; ubrania (tkaniny, skóra, metal guzików).
3. **Animacja szkieletowa**: siatki ciała zamiast brył, szkielet ze skinningiem, blendowanie ruchów, IK stóp i celowania, dynamika drugorzędna (ubranie, włosy, ekwipunek), mimika (blendshape'y, usta zsynchronizowane z głosem postaci).
4. **Na końcu: lifting map i światło**: tabela pór dnia i barw (świt, południe, zachód, noc), lampy punktowe z cieniem dla map wnętrzowych, emisja okien i lamp, bloom od źródeł światła, mapy normalnych i detale powierzchni, efekty (dym, ogień, promienie światła).
5. **Zasoby zewnętrzne**: loader glTF jest gotowy (2.1.0). Dalej: twarze i ciała z MakeHuman w glTF podpięte do postaci, animacje szkieletowe z bibliotek.

## Ryzyka i uwagi

- r2.h używa GLSL 1.30 w profilu zgodności (wbudowane `gl_ModelViewMatrix` itd.), co działa w sterownikach NVIDIA, AMD i Intel na Windows 10/11, ale **nie było uruchamiane na prawdziwej karcie**. Jeśli coś pójdzie źle, F9 wraca do grafiki klasycznej, a w razie błędu kompilacji shaderów gra od razu rysuje klasycznie.
- Szacunek kosztu: cień dubluje rysowanie świata; przy kartach zintegrowanych można zmniejszyć mapę cienia (`R2_SHADOW`) albo wyłączyć SSAO.
