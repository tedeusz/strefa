# Strefa 2.0

Prosta strzelanka 3D (FPS) na Windows 11: grasz w drużynie 5 na 5 z botami. Napisana w C, tylko na Win32 i OpenGL, bez zewnętrznych bibliotek.

Jest też [wersja na Androida](#android) ze sterowaniem dotykowym (2.14.37).

![Podgląd gry](docs/podglad14.png)

## Nowości w 2.14.46

- **Rezydencja, dom zgodny z projektem:** dom ma głębokość 11,5 m (projekt 11,36 m, wcześniej było 10,8 m), a ściany działowe stoją na osiach z rzutów. Salon z jadalnią i aneksem kuchennym ma ok. 7,5 m głębokości (projekt 7,3 m), gabinet 3,3 m (projekt 3,25 m), kotłownia leży między gabinetem a klatką, a garaż zaczyna się od osi C. Na piętrze pokoje 2/07 i 2/08 są o rząd dłuższe, WC 2/06 ma 1,4 m, łazienka 2/05 2,9 m, garderoba 2/04 jest wejściem z sypialni.
- **Schody jak w projekcie:** bieg 1 (13 stopni, ok. 2,9 m) na wschód, prosty spocznik w wykuszu nad przedsionkiem, bieg 2 (4 stopnie, ok. 1,4 m) na zachód prosto do korytarza i drzwi 2/08. Kotłownia ma drzwi z przedsionka, a nadproże nie wchodzi już na spocznik.
- **Okna i drzwi na miejscach z projektu:** drzwi tarasowe salonu od północy (x 2,42–4,22, pod balkonem 2/07), okna salonu i kuchni od zachodu, okno narożne gabinetu, okno garażu, wykusz, okna połaciowe i komin wschodni.
- **Łączenia ścian:** nadproża drzwi mają grubość muru zamiast całego pola (nie wystają ze ścian), mur nad drzwiami tarasowymi ma grubość ściany zewnętrznej i kolizję. Meble przeniesione do nowego układu, choinka nie zasłania drzwi tarasowych.
- Model mapy i model rzeczywisty w paczkach z sufiksem 2.14.46. APK bez zmian (2.14.40).

## Nowości w 2.14.45

- **Rezydencja, bombsite A na cały salon:** prostokąt podkładania bomby obejmuje teraz cały salon z jadalnią i aneksem kuchennym (wcześniej tylko jego fragment). Bez zmian w zachowaniu botów. Model rzeczywisty bez zmian, model mapy uzupełniony (paczka z sufiksem 2.14.45). APK bez zmian (2.14.40).

## Nowości w 2.14.44

- **Rezydencja, bombsite B na placu zabaw:** prostokąt podkładania obejmuje teraz cały domek zabaw (schody, wieżę, mostek, domek i zjeżdżalnię) z zapasem ok. 0,5–0,9 m z każdej strony. Bombę można też podłożyć na górze: na wieży, mostku i w zamykanym domku.
- **Wejście po zjeżdżalni:** po zielonej zjeżdżalni można wejść na wieżę jak po pochylni. Zjeżdżalnia ma te same wymiary, a w balustradzie wieży od południa jest przerwa ok. 0,65 m (na szerokość postaci).
- **Domek zabaw wyżej:** pomost (wieża, mostek, domek) jest na ok. 1,5 m zamiast 1,26 m, więc pod domkiem przechodzi się w kucaniu. Na stojąco nadal się nie da.
- Boty nie wchodzą na pomosty, więc bomby podłożonej na górze nie rozbroją (to może zrobić tylko gracz).
- Model rzeczywisty bez zmian, model mapy uzupełniony (paczka z sufiksem 2.14.44). APK bez zmian (2.14.40).

## Nowości w 2.14.43

- **Rezydencja, tylna furtka znów przechodnia:** od 2.14.41 kolizja płotu wystawała kawałek za koniec ostatniego panelu i zwężała furtkę tak, że nie dało się przez nią przejść (ani graczowi, ani botom). Teraz kończy się dokładnie na końcu panelu.
- **Obie furtki szersze o 20%** (z ok. 0,72 do ok. 0,86 m): skrzydło i otwór w płocie. Boty przechodzą tylną furtką; przednią nadal omijają, bo obok jest szeroka brama.
- Model rzeczywisty bez zmian, model mapy uzupełniony (paczka z sufiksem 2.14.43). APK bez zmian (2.14.40).

## Nowości w 2.14.42

- **Rezydencja, furtka i brama od ulicy:** furtka leży tuż obok szerokiej bramy, więc boty przechodzą zawsze bramą, nawet gdy furtkę mają bliżej. Wcześniej pchały się przez furtkę i blokowały się nawzajem. Gracz nadal może przejść furtką.
- Boty nie wchodzą w pas, w którym leży otwarte zachodnie skrzydło bramy, więc go omijają i nie wracają do furtki.
- Model rzeczywisty bez zmian, model mapy uzupełniony (paczka z sufiksem 2.14.42). APK bez zmian (2.14.40).

## Nowości w 2.14.41

- **Rezydencja, płot wzdłuż granic działki:** kolizja płotu panelowego leży teraz dokładnie na linii paneli. Wcześniej na skośnych bokach działki był to schodek z kratek, który wystawał do ogrodu nawet o 0,8 m i niewidzialnie spychał idącego wzdłuż płotu w bok. Teraz idzie się prosto przy samej siatce.
- **Rezydencja, linia miskantów:** przy płocie wschodnim przejście między płotem a sosną (sosna o pole dalej od płotu), a reszta linii aż do ścieżki to gęsta ściana miskantów jak przy Vectrze (ok. 3 m z wiechami). Nic przez nią nie widać, kule i boty nie przechodzą.
- **Boty nie stają w miejscu:** bot zepchnięty na pole poza siatką drogi (latarnia, mebel, róg) uznawał, że już doszedł, i stał nawet kilkanaście sekund. Stanowisko przy osłonie mogło też wypaść w zamkniętej części mapy (mostek domku zabaw), do której nie ma drogi. Teraz bot najpierw schodzi na wolne pole, a stanowiska wybiera tylko tam, dokąd dojdzie. W 30 rundach botów na Rezydencji zaklinowań ponad 5 s było 17, teraz 1.
- **Leżąca bomba:** po bombę idzie jeden wyznaczony Ciemny (najbliższy po drodze, nie w linii prostej) i nie zmienia się co chwilę. Wcześniej „najbliższy” przeskakiwał między botami i ostatni żywy potrafił w ogóle nie przyjść. Bomba upuszczona tam, gdzie boty nie dojdą (np. mostek domku zabaw), spada na najbliższe osiągalne miejsce. W teście z bombą na mostku i jednym żywym Ciemnym: dawniej 0 z 6 podniesień, teraz 6 z 6. Tak samo rozbraja jeden wyznaczony Jasny.
- **Rozstawienie przy bombie:** po podłożeniu i przy leżącej bombie każdy bot pilnuje czegoś innego (bomby z bliska, jednego albo drugiego wejścia na bombsite, bomby z daleka) i nie bierze miejsca obok kolegi. Bot, którego miejsce zajął ktoś inny, staje obok, zamiast go okrążać. Przepychanie się Ciemnych przy podłożonej bombie spadło w teście z 203 do ok. 45, rundy z dwoma botami bliżej niż 1,5 m z 13 do 1-2 na 24.
- **Ciemni różnymi drogami:** obejście (bezpieczniejsze albo z flanki) liczone jest do wejścia na bombsite, gdy punkt drogi leży tuż przy starcie (Rezydencja), więc boty nie wracają na wspólną ścieżkę. Obejście musi przybliżać do celu (bez spacerów wzdłuż ulicy). Częściej wybierają obejście (Ciemni ok. 75%, nosiciel ok. 55%, Jaśni ok. 65%), flanka może być dłuższa. Na Rezydencji Ciemni idą zachodnim pasem, przez dom i podjazdem od wschodu; wspólnych pól na drogach dwóch Ciemnych jest ok. 13-16% zamiast 21-24%.
- Model rzeczywisty i model mapy uzupełnione (paczki z sufiksem 2.14.41). APK bez zmian (2.14.40). Balans Jasnych i Ciemnych na Rezydencji nadal odłożony: w testach botów Jaśni wygrywają ok. 85-90% rund.

## Nowości w 2.14.40

- **Rezydencja, domek zabaw jak wzorzec:** od zachodu zamknięty domek, potem mostek z balustradami (poręcz, tralki), dopiero dalej otwarta wieża z dachem i schody od wschodu. Wcześniej domek i wieża prawie na siebie nachodziły. Dachy nie wysuwają się nad mostek.
- **Zjeżdżalnia:** zamiast zielonych schodków gładka rynna z burtami: krótki wjazd na wieży, pochylnia i wypłaszczenie przy ziemi.
- **Fiat 500 w garażu** stoi na wprost bramy, przy jej wschodniej krawędzi z ok. 15 cm zapasu (musiał wjechać).
- Model rzeczywisty i model mapy uzupełnione (paczki z sufiksem 2.14.40). APK bez zmian (2.14.37).

## Nowości w 2.14.39

- **Boty widzą tylko to, co naprawdę widać:** na Rezydencji wzrok i kule botów liczyły się dotąd z uproszczonych pudełek kolizji, bo szczegółowa bryła mapy nie mieściła się w pamięci. Przez to boty widziały i strzelały przez dachy domków na narzędzia, korony drzew i sosnę, a nie widziały przez prześwity między pudełkami. Teraz liczą się z tego samego kształtu, który jest narysowany. W teście 800 losowych par punktów boty widzą przez przeszkodę już tylko w ok. 4% przypadków, głównie przez rzadkie kępy miskantów, przez które częściowo widać też na ekranie. Przez siatkę ogrodzenia widać i strzela się, jak naprawdę.
- **Boty rozchodzą się po mapie:** część botów w każdej rundzie idzie dłuższą, bezpieczniejszą drogą (z dala od wroga) albo flanką dla zaskoczenia, a koledzy nie biorą tej samej drogi. Jaśni losują też taktykę rundy: zwykły podział, mocniej jeden bombsite albo 1-2 boty wychodzą do przodu na zasadzkę i potem wracają. Na Rezydencji średni odstęp między Jasnymi po 15 s wzrósł z ok. 8 do ok. 17-18 m, a liczba odwiedzanych miejsc o połowę. Dotyczy wszystkich map.
- **Rezydencja, altana ogrodowa:** 3 x 5 m, ok. 3,5 m od płotu zachodniego, 3 m na południe od linii miskantów, dach kryty tą samą dachówką co dom. Dookoła ścianka 1,40 m: kucając jesteś schowany ze wszystkich stron (także przed kulami), wstając wystajesz i możesz strzelać. Wejście od zachodu, przejścia z obu stron (od płotu i od sosny).
- **Rezydencja, sosny na środku ogrodu:** gruby pień (ok. 1 m), za którym schowa się postać; kule i wzrok nie przechodzą przez pień ani igliwie. Mała gęsta sosna przy linii miskantów ma kolizję, nie da się w nią wejść.
- Model rzeczywisty i model mapy Rezydencji uzupełnione (paczki z sufiksem 2.14.39). APK bez zmian (2.14.37).

## Nowości w 2.14.38

- **Poprawka grafiki (Windows):** smuga lecącego pocisku na części kart (np. GeForce GTX 960) rysowała się jako gruby czarny pas przez cały ekran. Linia nie ma powierzchni, więc shader oświetlenia liczył dla niej błędną normalną (NaN), a rozmycie poświaty rozlewało ten jeden zły piksel w czarny prostokąt. Teraz smuga świeci sama, bez oświetlenia, shader nie liczy normalnej z linii, a poświata pomija błędne piksele. Reszta obrazu bez zmian. Android nie miał tego błędu (nie używa shaderów), więc APK zostaje 2.14.37.

## Nowości w 2.14.37

- **Android:** przyciski trybu miały zamienione podpisy względem klawiszy (lewy podpisany „szybki” włączał klasyczny), a gra na telefonie startowała w trybie szybkim zamiast klasycznego. Teraz jak w Windows: lewy przycisk „TRYB KLASYCZNY” (klawisz 1), prawy „TRYB SZYBKI” (klawisz 2), po uruchomieniu wybrany jest tryb klasyczny i poziom normalny, a podświetlenie pokazuje faktycznie wybrany tryb. Pozostałe ustawienia domyślne (poziom trudności, muzyka, okrzyki, radar, postać, mapa) były już takie same. Plik: `Strefa-2.14.37.apk`, ten sam podpis, instaluje się na poprzedniej.

## Nowości w 2.14.36

- **Android znów na bieżąco:** aplikacja zbudowana z tego samego kodu co Windows, czyli z Rezydencją, nowymi postaciami (w tym Kamilem), mapą Rynek w Brudnowie, niszczonymi oknami i drzwiami, które pchają to, co stoi na drodze. Na telefonie jest klasyczny obraz (bez shaderów silnika 2.0), sterowanie dotykowe bez zmian. Plik: `Strefa-2.14.36.apk`, podpisany tym samym stałym kluczem co 1.8, więc instaluje się na 1.8 bez odinstalowywania.
- Poprawki kompilacji wspólnego kodu pod Androida (profiler, klawisze F7/F8, lewy Alt, większa liczba list wyświetlania na portrety i miniatury). Windows bez zmian w grze.
- Test na emulatorze Androida (x86) przeszedł: gra startuje, ruch, obrót, strzał i przyciski głośności działają, zero błędów OpenGL. Na prawdziwym telefonie jeszcze nie sprawdzone, a mapy 2.x są duże, więc płynność na słabszych telefonach może być gorsza.

## Nowości w 2.14.35

- Otwierane drzwi, furtki i bramy pchają to, co stoi na drodze skrzydła, tak jak prawdziwe drzwi: postacie, broń na ziemi, przedmioty i zwłoki przesuwają się po łuku przed skrzydłem, a przyciśnięte do ściany zsuwają się po skrzydle poza jego koniec. Gdy jest za ciasno, postać przechodzi na najbliższe wolne miejsce; skrzydło czeka najwyżej 1,5 s.

## Nowości w 2.14.34

- Rezydencja: strefa zakupów Jasnych obejmuje też drugi start przed tylną furtką (na wschodzie, promień 7 m jak przy głównym starcie).

## Nowości w 2.14.33

- Kamil zawsze ogolony (bez zarostu).

## Nowości w 2.14.32

- Rezydencja: dach w kolorze Tobago – czarno-brązowy, bardzo bliski czarnemu (także obróbki i kalenica).

## Nowości w 2.14.31

Gra tylko dla dorosłych: nowa postać mówi wulgarnie (bez cenzury).

- Marynarz zastąpiony nową postacią: **Kamil**, programista praktyk (postać fikcyjna). Szary T-shirt, dżinsy i groźne spojrzenie (od 2.14.33 ogolony). W HUD wali w klawiaturę, a gdy na ekranie wyskakuje czerwony błąd, wali pięścią w laptopa. Gada wulgarnie, po polsku i bez cenzury, głównie wściekły na kod: okrzyki, ból, upadki, zgony, podziękowania i komunikaty o bombie mają nowe nagrania (synteza mowy). W walce wręcz używa klawiatury, laptopa, kubka zimnej kawy, puszki energetyka i kabla od ładowarki.
- Mapa Kamila zamiast Statku: **Rynek w Brudnowie**, szemrana okolica małej, brudnej mieściny (bruk, obskurne kamienice, kontenery na śmieci, wraki aut, latarnie). Bomba: torba w kratę z bazaru, zestaw do rozbrajania: nóż sprężynowy. Do rozwalenia: okno z kratą, neon lombardu, śmietnik, beczka po paliwie, stos opon, przednia szyba. Przedmioty: kostka brukowa, tulipan z butelki, kij bejsbolowy, łańcuch. Muzyka: posępna, z odgłosami ulicy.
- Rezydencja: elewacja biała bez żółtych ozdobników (ściany i nadproża bez złotych żyłek), cokół czarny, dach z blachodachówki w kolorze grafitowym (w 2.14.32 poprawiony na Tobago). Daszek zachodni na wysokości z elewacji projektu (okap +2,81, przy murze +3,18).

## Nowości w 2.14.30

- Naprawione miganie w grafice 2.0 pełnej (F9 1/4): w klatkach bez nowej mapy cienia rysowały się uproszczone głowy i stary model broni. Teraz każda klatka wygląda tak samo.
- Drzwi, furtki, bramy i brama garażowa zawsze dają się zamknąć: kto stoi na drodze skrzydła, sam odsuwa się płynnie (na drugą stronę przejścia albo poza zasięg skrzydła, w ostateczności na najbliższe wolne miejsce), skrzydło czeka na niego najwyżej 1,5 s. Broń na ziemi, przedmioty i zwłoki skrzydło przesuwa. Samoczynne zamykanie po botach bez zmian.
- Rezydencja:
  - Przywrócona Opel Vectra przy płocie z miskantów (od 2.14.26 nie stała, bo ścieżka zajmowała jej pola).
  - Zamiast złotej kuli żyrandol glamour: okrągły (kryształowa kaskada na złotej ramie) nad kanapą narożną, nad stołem prostokątny w tym samym stylu.

## Nowości w 2.14.29

- Dym naprawdę zasłania: w grafice 2.0 przez chmurę nie widać już konturów przedmiotów ani postaci (gęstość liczona na każdym pikselu, także od środka chmury i dla obiektów w samym dymie). Kontury z cieniowania SSAO nie przebijają przez dym. W środku chmury szara zasłona na cały ekran, broń zostaje widoczna.
- Boty rzadziej używają dymu taktycznego (pod podkładanie bomby i na snajpera): każdy bot decyduje raz na rundę, z szansą 25%.
- Wydajność: mapa cienia rysowana co drugą klatkę (cienie postaci spóźniają się o 1 klatkę, niewidoczne), położenia uniformów shaderów zapamiętywane.
- Rezydencja:
  - Wszystkie okna rozbijalne, także 6 okien dachowych (każde jako jedna szyba).
  - Daszek zachodni wg projektu: przedłużenie dachu ok. 2 m wzdłuż ściany zachodniej, okap ok. +2,30, dwa murowane słupy na rogach i belka; pod daszkiem bez traw.
  - Kuchnia: od kolumny z obrazkami kolejno lodówka z zamrażarką (biały dzielony front), spiżarka, słupek z mikrofalą nad piekarnikiem; nad słupkami zabudowa do sufitu połączona z kolumną.

## Nowości w 2.14.28

- Boty współpracują dymem: ciemny z bombą (albo kolega obok niego) pod ostrzałem przy strefie rzuca dymny między siebie a strzelającego i podkłada bombę w dymie. Ciemni częściej kupują dymne.
- Boty odcinają widok snajperowi: gdy strzela do nich ktoś z karabinem snajperskim z daleka, rzucają dym w połowie drogi.
- Luneta: po strzale z AWP/Scouta wraca do wybranego stopnia przybliżenia (także 2. stopnia), a nie do widoku bez lunety. Prawy przycisk w trakcie przeładowania zamka zmienia stopień, do którego luneta wróci. Zmiana broni nadal resetuje lunetę.

## Nowości w 2.14.27

Rezydencja (pozostałe mapy bez zmian):

- Słupki bram (tylnej i frontowej) bez kolizji – skrzydła bramy i tak zamykają przejście, a boty nie klinują się już na słupku. Start Jasnych przesunięty o pole na wschód, na środek bramy.
- Jaśni dzielą się na starcie: 1–2 losowe boty idą najpierw na lewo (zachodnią stroną garażu), reszta najkrótszą drogą, jeden startuje przed tylną furtką.

## Nowości w 2.14.26

Rezydencja (pozostałe mapy bez zmian):

- Polna ścieżka (ziemia bez trawy, ok. 1 m) przez środek działki wg szkicu: od Vectry przez pergolę, na północ między placem zabaw a basenem, między małą sosną a końcem linii miskantów, prosto wzdłuż skrzyń z truskawkami, za domkami narzędziowymi łagodnym łukiem do tylnej furtki. Nie przechodzi przez żadne przedmioty.
- Garaż z tyłu: okno i drzwi przeniesione na ścianę wschodnią (okno bliżej północy, drzwi bliżej południa).

## Nowości w 2.14.25

Rezydencja (pozostałe mapy bez zmian):

- Tylna brama jeszcze bliżej zachodniego narożnika (ok. 0,5 m panelu), garaż ok. 0,7 m na zachód – brama garażowa naprzeciw tylnej bramy.
- Start Jasnych na drodze dokładnie za bramą, latarnia odsunięta od bramy – boty nie pchają się już na słupek. Dokładnie jeden losowy Jasny (bot albo gracz) startuje przed tylną furtką przy wschodnim narożniku.
- Okno garażu da się rozbić (był za mały limit obiektów do zniszczenia na mapie – podniesiony z 40 do 64).
- Palety kostki ażurowej i betoniarka 2 m dalej na zachód.

## Nowości w 2.14.24

Rezydencja (pozostałe mapy bez zmian):

- Tylna brama i latarnia przesunięte mocno na zachód: od zachodniego narożnika tylko ok. 1 m zwykłego panelu, potem brama – naprzeciw garażu. Start Jasnych na drodze za bramą.
- Budynek gospodarczy to garaż do wejścia: od północy segmentowa brama garażowa (zamknięta na starcie, jak w domu) naprzeciw tylnej bramy, od południa prawdziwe drzwi i okno (do rozbicia). W środku przy ścianie zachodniej warsztat (stół z imadłem, tablica z narzędziami, półka), przy wschodniej miętowy Fiat 500.
- Dwa rzędy paneli PV stoją przed garażem, od jego południowej strony.
- Mała sosna na środku, przy linii miskantów i skrzyniach z truskawkami; na krzaczkach truskawek są owoce.

## Nowości w 2.14.23

Rezydencja (pozostałe mapy bez zmian):

- Tunel foliowy skrócony do 4 m i przesunięty na zachód, duża sosna też trochę na zachód – tylna furtka jest widoczna z ogrodu.
- Usunięte miskanty przy płocie wschodnim za linią miskantów (w tylnej części działki).

## Nowości w 2.14.22

Rezydencja (pozostałe mapy bez zmian):

- Basen blokuje ruch i stoi 2 m dalej na zachód od płotu.
- Trampolina nie jest już obiektem do zniszczenia (po zestrzeleniu zostawała sama mata bez siatki): ma stałą siatkę ochronną, blokuje ruch, a wejście w siatce jest od południa, od placu zabaw. Na macie da się stanąć, a skok z membrany jest dwa razy wyższy.

## Nowości w 2.14.21

Rezydencja (pozostałe mapy bez zmian):

- Kuchnia wg zdjęć: ciąg szafek wzdłuż ściany zachodniej od narożnika do drzwi tarasowych (zlew pod oknem, na północ od okna kolumna otwartych półek i wysoka szafka górna, ekspres i czajnik na końcu blatu), na południowej: szafki z górnymi, wysoka zabudowa z lodówką, wieża z mikrofalą nad piekarnikiem i kolumna przy wejściu z przedpokoju. Lodówka przeniesiona z salonu do zabudowy.
- Na kolumnie obrazki jak na zdjęciu: serce z różowego pomponu na kolażu z gumkami i spinkami, rysunek dziewczynki, pod spodem włącznik.
- Nad wyspą trzy złote lampy-tuby zamiast dwóch dużych kul.
- W domu nie ma mebli drewnopodobnych: biurko (teraz narożne, przy ścianie zachodniej i północnej gabinetu), szafy, kufer, regał w garderobie i krzesła są białe.

## Nowości w 2.14.20

Rezydencja (pozostałe mapy bez zmian):

- Start Ciemnych przesunięty na wschód, naprzeciw bramy wjazdowej – boty nie kłębią się już przy furtce, do furtki ma najbliżej najwyżej jeden.
- Furtka była zwężona przez słupki stojące wewnątrz przejścia; słupki są teraz na krawędziach, przejście ma całą szerokość.
- Bramy i furtki (przód i tył) mają wysokość panelu z cokołem (ok. 1,78 m), równo z płotem; słupki też.

## Nowości w 2.14.19

Rezydencja (pozostałe mapy bez zmian):

- Tył działki wg zdjęć: ścieżka środkiem działki (równolegle do płotu wschodniego) z trawami ozdobnymi, linia miskantów w połowie długości działki (od płotu wschodniego do ścieżki), skrzynie podwyższane z truskawkami, dwa zielone domki na narzędzia, tunel foliowy 6 x 2,5 m z pomidorami przy płocie północnym (wejście od wschodu), obok tylna furtka (zamknięta na starcie, E), duża sosna na kopcu, dwie palety kostki ażurowej, betoniarka (realistyczna), dwa rzędy po 3 panele PV na stelażach, latarnia uliczna za bramą.
- Przy płocie frontowym: roślina pnąca na panelu na wschód od bramy, żółta skrzynka gazowa w tym panelu, świerk przy koszach i drugi z lewej strony furtki (nie blokuje przejścia). Kosze w kolorach jak na zdjęciu, przesunięte do płotu frontowego.
- Pergola większa (przejście ok. 1,8 m, wys. ok. 2,4 m); fotel stoi z boku i nie blokuje przejścia.
- Auto w proporcjach Vectry C (4,6 x 1,8 x 1,46 m) z relingami i boxem dachowym.
- Domek zabaw powiększony: wnętrze ok. 2,1 m, dwa razy głębszy; sufit i dach wieży blokują głowę. Usunięte fioletowe deski przechodzące przez wnętrze domku.
- Usunięta drewniana pergola przy drzwiach tarasowych salonu (nie ma jej w projekcie).
- Kanapy i łóżka w pudrowym różowym welurze jak na zdjęciu (pikowane, łóżka z wysokim zagłówkiem); w salonie biała choinka z czerwonymi i różowymi kokardami, dużą kokardą z różowego tiulu, bombkami, laskami cukrowymi i dziadkami do orzechów.

## Nowości w 2.14.18

Rezydencja (pozostałe mapy bez zmian):

- Usunięte żółte, „drewniane” listwy na krawędziach balkonów, pomostu domku zabaw i stopni – w mapie realnej miały 2 m i wystawały poza balkony.
- Balkony mają szklane balustrady (ok. 1 m, półprzezroczyste) dokładnie na krawędziach płyt, z ciemnym pochwytem i słupkami na końcach.
- Basen (śr. ok. 4 m, wys. 1,2 m) przesunięty na wschód, prawie do płotu.
- Trampolina stoi za domkiem zabaw i ma pełną siatkę ochronną: gęste oczka, słupki w piance, miękka osłona sprężyn, zamek wejścia, mata.
- Start Ciemnych cofnięty na ulicy o ok. 3 m od płotu (bramy nie otwierały się już przy starcie).

## Nowości w 2.14.17

Rezydencja w skali 1:1 – etap 3: działka i ogród (pozostałe mapy bez zmian):

- Działka w prawdziwych wymiarach z mapki: front 26,50 m, boki 89,11 i 89,93 m, tył 26,44 m, boki odchylone o ok. 18,5° (wynika z odległości domu: 5,00 m od frontu, 8,05 m od zachodu, 4,10 m od wschodu). Mapa ma teraz ok. 62 x 101 m.
- Ulica przed płotem ok. 8 m, a za tylnym płotem polna droga ok. 6 m; za płotami bocznymi ogrody sąsiadów (niedostępne).
- Płot panelowy w panelach po 2,5 m (wys. ok. 1,5 m na cokole, skrajne panele krótsze) wzdłuż całej granicy – panele już nie nachodzą na siebie.
- Brama wjazdowa 4 m: skrzydło zachodnie 2/3, wschodnie 1/3; furtka bez zmian. Bramy mają wysokość płotu.
- Tylna brama panelowa 4 m przy budynku gospodarczym, zamknięta na starcie, otwierana E (do ogrodu); Jaśni startują na drodze za nią.
- Budynek gospodarczy 5,80 x 6,00 m, 3,10 m od zachodniej i 5,00 m od tylnej granicy.
- Miskant olbrzymi naturalnej wysokości (3–4 m z wiechami), także ściana miskantów przy pergoli.
- Ogród w prawdziwych wymiarach: auto 4,8 x 1,8 m, pojemniki 240 l, basen 305 x 76 cm, pergola ok. 2,2 m, fotel, stół, huśtawki, domek zabaw z pomostem ok. 1,3 m, palety, betoniarka, konstrukcja PV, droga dojazdowa ok. 1,9 m.
- Jaśni mają teraz dużo dalej do bombsite'ów (ok. 90 m działki) – balans do zrobienia osobno.

## Nowości w 2.14.16

Rezydencja w skali 1:1 – etap 1 z 3 (pozostałe mapy bez zmian):

- Mapa realna: silnik wczytuje układ Rezydencji zmniejszony do prawdziwych metrów (1/2,78). Pole siatki ma 0,72 m, dom ma wymiary z projektu (parter 3,15 m do stropu, kalenica +8,43), a ludzie, broń, skok, upadki, zasięgi, granaty i dźwięki działają w zwykłych metrach jak na innych mapach.
- Postać na tej mapie ma realną szerokość (0,5 m), bo drzwi mają ok. 0,72 m.
- Wyposażenie domu (kuchnia, łazienki, salon, sypialnie, kotłownia, spocznik) ma już prawdziwe wysokości; szerokości części drobnych przedmiotów i ogród dojdą w etapach 2 i 3.
- Silnik: rozmiar pola mapy i jednostka wysokości nie są już stałe, tylko ustawiane przy wczytaniu mapy; generator map sprawdza przejścia i widoczność progami w skali mapy.

## Nowości w 2.14.15

- Rezydencja w jednej skali: dom jest w pionie tak samo powiększony jak w poziomie (ok. 2,8 x projekt), więc ma proporcje z projektu – parter ok. 8,8 m, poddasze ze ścianą kolankową ok. 1,4 m i kalenicą ok. 24 m, wykusz klatki do ok. 17 m. Okna i drzwi mają wysokości z projektu w tej samej skali (drzwi ok. 5,8 m), schody i spocznik odpowiednio wyżej. Meble zostają w skali gracza.
- Ściany szczytowe i działowe poddasza dochodzą do połaci drobnymi schodkami (nie przebijają już dachu), domknięta szczelina w narożniku piętra przy tarasie.
- Kotłownia: wiszący kocioł gazowy z wyświetlaczem, rurami i przewodem spalinowym, rekuperator z czterema kanałami do stropu, zasobnik c.w.u.
- Panele PV przesunięte bliżej narożnika garażu, poza okap dachu.
- Grafika 2.0: broń i przedmioty w ręce nie są już „prześwitujące” (SSAO liczyło cień ze świata za bronią).
- Silnik: drzwi mogą być wysokie (flaga H w układzie mapy).

## Nowości w 2.14.14

- Rezydencja – poddasze wg projektu: ściana kolankowa ok. 0,55 m, jasne skośne sufity pod połaciami, kalenica ok. 5,7 m nad podłogą piętra (wcześniej proste ściany 6,8 m). Pod skosami zabudowa (nie da się wejść tam, gdzie jest niżej niż 1,8 m), meble piętra przestawione spod skosów. Wykusz klatki przebija dach: nad spocznikiem wysoki szyb z płaskim dachem.
- Silnik: nadproża drzwi kończą się pod połacią dachu (nie przebijają go), wysokość skrzydła liczona od progu; dach dwuspadowy można dzielić na odcinki i przycinać jedną połać.

## Nowości w 2.14.13

Tylko mapa Rezydencja (reszta bez zmian):

- Domknięte szczeliny po obu stronach bramy garażowej (przez nie było widać i dało się przejść na zewnątrz). Nowe narzędzie `tools/szczeliny_dom.py` sprawdza na siatce 2 cm, czy z zewnątrz da się zajrzeć do któregoś pokoju – teraz wszystkie pomieszczenia są szczelne.

## Nowości w 2.14.12

- Dym jest gęsty: przez granat dymny już nic nie widać (szybciej gęstnieje, więcej i większych kłębów).
- Wydajność: kolizje i promienie (ruch, wzrok botów, strzały) korzystają z siatki planszy zamiast sprawdzać wszystkie bryły – w teście z botami ok. 3,5 razy mniej obliczeń na tę samą rozgrywkę.
- Rezydencja – wschodnia elewacja wg zdjęć i projektu:
  - wysunięty wykusz klatki, wyższy od okapu, z płaskim dachem nad oknem spocznika; w nim drzwi boczne z daszkiem i nad nimi drzwi tarasowe spocznika z balkonem;
  - spocznik wyżej (przedsionek na poziomie garażu), drzwi boczne mają normalną wysokość;
  - panele PV jak na zdjęciu: trzy poziomo jeden nad drugim, na stelażu, między narożnikiem a oknem garażu; okno garażu węższe;
  - usunięty element wiszący w powietrzu nad panelami.

## Nowości w 2.14.11

Mapa Rezydencja i dwie drobne zmiany w silniku (reszta bez zmian):

- Furtka szersza o 50% (1,5 m), boty już się w niej nie klinują. Brama i furtka są zamknięte na starcie rundy – trzeba je otworzyć (E), boty otwierają same.
- Usunięte żywopłoty w zachodnim ogrodzie. Pas miskantów ciągnie się teraz aż do domku zabaw, z przejściem w poprzek na wysokości północnej ściany domu.
- Nowy domek zabaw (jak zestaw z drewna): od zachodu domek z oknami od południa i północy (można przez nie strzelać), drzwi do otwartej wieży z dachem, schody z różowymi stopniami od wschodu, piaskownica, zjeżdżalnia, huśtawki od północy.
- Sosny (wszystkie mapy): pień dochodzi do korony, bez przerwy.

## Nowości w 2.14.10

Tylko mapa Rezydencja (reszta bez zmian):

- Pergola: usunięte kępy traw pod łukiem (dało się w nie strzelać, a nie blokowały ruchu); fotel rattanowy stoi przed pergolą od strony podjazdu; między domem a pergolą też ściana miskantów.
- Start Ciemnych na ulicy, naprzeciw bramy i furtki.
- Spocznik: bez rolety.
- Łazienka na parterze: szyba prysznica walk-in ciągnie się aż do ściany z drzwiami, na niej złota deszczownica z baterią.
- Gabinet: pikowana kanapa pod oknem na ścianie wschodniej.
- Wydajność: mniej geometrii w miskantach; promienie (wzrok botów, strzały, ruch) najpierw tanio odrzucają bryły spoza swojej drogi.

## Nowości w 2.14.9

Tylko mapa Rezydencja (reszta bez zmian):

- Wszystkie okna da się rozbić: stałe mają 25 HP, otwierane (drzwi tarasowe i balkonowe) 50 HP.
- Mury zewnętrzne mają grubość ok. 1,3 m (44–50 cm z projektu w skali gry) zamiast 2 m. Meble przy murach przesunięte do nowego lica.
- Łazienka na parterze: umywalka na szafce z lustrem po lewej przy drzwiach, WC podwieszane w zabudowie z półką przez całą ścianę na wprost, prysznic walk-in ze stałą szybą po prawej.
- Schody: prosty spocznik nad przedsionkiem bocznym, w nim drzwi tarasowe (otwierane E, szyba 50 HP) na nowy balkon ze szklaną balustradą, jak od północy. Ze spocznika nie ma przejścia do kotłowni – drzwi do niej są w przedsionku pod spocznikiem.
- Na spoczniku: roleta, drapak dla kota i dziadki do orzechów.
- Usunięta zasłona przy zachodnich drzwiach tarasowych salonu (dało się przez nią przechodzić).
- Podjazd: kręta polna droga z koleinami – od bramy skosem do narożnika garażu, wzdłuż wschodniej ściany i zakrętem w prawo do auta.
- Na linii północnej ściany domu: biała pergola z kratownicą i lampą, obok czarny fotel rattanowy, a od pergoli do płotu ściana miskantów (nie da się przez nią przejść).
- Silnik: rozbita szyba okna znika razem z kolizją i wraca w kolejnej rundzie.

## Nowości w 2.14.8

Tylko mapa Rezydencja (reszta bez zmian):

- Okna parteru są prawdziwymi otworami w murze z przezroczystą szybą, ramami z obu stron i parapetem wewnętrznym. Widać je z pomieszczeń: łazienka (narożne), salon, kuchnia, gabinet (narożne), garaż, okno klatki schodowej.
- Okna narożne łazienki i gabinetu schodzą się w narożniku bez słupka.
- Domknięte szczeliny w ścianach działowych przy stykach ścian i przy drzwiach.
- Kuchnia w kształcie L: blat ze zlewem pod oknem zachodnim i zabudowa przy ścianie południowej z piekarnikiem i mikrofalą; wyspa z przejściem od strony okna.
- Salon: telewizor na ścianie, akwarium pod nim, na prawo drzwi do gabinetu.
- Gabinet: biurko z komputerem przy ścianie z drzwiami, na lewo od wejścia.
- Silnik: szyby okien rysowane półprzezroczyście (bez cieni).

## Nowości w 2.14.7

Tylko mapa Rezydencja (reszta bez zmian) - poprawki po porównaniu mapy z projektem (rzuty, przekrój, elewacje, zestawienie stolarki):

- Usunięte okna, których nie ma w projekcie: okna ścienne na piętrze od zachodu, wschodu i frontu (piętro ma tylko okna połaciowe i drzwi balkonowe) oraz okno WC od frontu.
- Okno narożne gabinetu (Z1): część północna i wschodnia schodzą się w narożniku.
- Elewacja biała, tynkowana zamiast okładzin drewnianych (poprawki „x tynk” w projekcie, zgodnie ze zdjęciami).
- Panele fotowoltaiczne: 3 pionowe na wschodniej ścianie garażu przy froncie (wcześniej na piętrze).
- Kominy w miejscach z elewacji: wschodni i zachodni (tynkowany).

## Nowości w 2.14.6

Tylko mapa Rezydencja (reszta bez zmian):

- Parter wg rzutu: z drzwi wejściowych wchodzi się prosto do salonu i od progu widać północne drzwi tarasowe (strefa B). Po lewej zaraz za wejściem łazienka, po prawej drzwi do garażu. Kuchnia jako aneks z wyspą po lewej (zachód), kanapa narożna przy ścianie zachodniej i północnej, choinka przy kanapie. Usunięta spiżarnia, która zasłaniała przejście.
- Garaż: od bramy garażowej na wprost po prawej drzwi do kotłowni, a dalej po prawej drzwi na zewnątrz (bez schodów).
- Schody zaczynają się w salonie po prawej od wejścia: bieg na wschód, spocznik, bieg na zachód.
- Piętro przebudowane wg projektu: za schodami po prawej pierwszy pokój, dalej lustro i drugi pokój, na wprost łazienka, po lewej sypialnia z podwójnymi drzwiami tarasowymi na daszek.
- Daszek nad wejściem i strop garażu to jedna równa płyta; bryła garażu bez zmian.
- Płot od ulicy: wszystkie panele stoją prosto w jednej linii (wcześniej co drugi był obrócony i zostawiał dziury). Zniknęły białe bloki muru nad płotem.
- Furtka (1 m) naprzeciw drzwi wejściowych i tuż obok brama dwuskrzydłowa (4 m). Obie panelowe, tej samej wysokości co płot, otwierane i zamykane klawiszem E.

## Nowości w 2.14.5

Tylko mapa Rezydencja (reszta bez zmian):

- Dom przebudowany wg obu rzutów: parter (salon z jadalnią, kuchnia z wyspą, przedpokój, łazienka, kotłownia, garaż) i piętro (sypialnie, korytarz, WC, łazienka, garderoba, sypialnia rodziców) z prawdziwymi ścianami działowymi; schody biegną na wschód.
- Elewacje dopasowane do układu: okno narożne z przodu po lewej, podwójne okno-drzwi balkonowe sypialni, daszek nad wejściem połączony ze stropem garażu (balkon na płycie), zgodne okna i drzwi na wszystkich ścianach, drzwi tarasowe salonu podwójne, otwieralne i rozbijalne (50 HP) od zachodu i od północy.
- Przy płocie prawego przejścia za bramą stoją kosze: 3 brązowe, 2 czarne, żółty i zielony.
- Błąd w silniku (dotyczy map z dekoracjami, np. Rezydencji): kule przelatywały przez ściany działowe, meble i żywopłoty, bo ich bryły do strzałów były zapisywane w złym miejscu. Teraz zatrzymują je tak jak widać.
- Żywopłoty w ogrodzie przerywają długie linie strzału wzdłuż zachodniej ściany domu. Zmieniony układ stref bomb i tras Ciemnych; w testach botów Ciemni wygrywają ok. 1 rundy na 5 — to jeszcze do dostrojenia.

## Nowości w 2.14.4

Tylko mapa Rezydencja (reszta bez zmian):

- Naprawiony bot Jasnych, który stał na starcie i nie ruszał się (betoniarka stała na jego polu) — bomba nie wybucha już bez próby rozbrojenia. Tylna brama i start Jasnych są teraz po lewej stronie ogrodu.
- Płot od ulicy: ładny płot panelowy (siatka spawana na cokole i słupkach) zamiast prostopadłych prętów; brama z ramą.
- Drzwi tarasowe salonu (zachód i północ) są podwójne, otwieralne i rozbijalne (50 HP).
- Salon i kuchnia: narożna kanapa, choinka, wyspa z płytą indukcyjną i złotym okapem, akwarium, ekspres, stół z krzesłami, telewizor, szafki z piekarnikiem i mikrofalą, zlew z kranem; piętro: balustrada schodów, okno z żaluzją, drapak, kartony.
- Łuk-pergola nad przejściem ma słupy i lampę; polna droga zakręca.
- Domek dla dzieci: schody w górę na otwartą wieżę z dachem, mostek i domek z otwieranymi drzwiami oraz okienkami strzelniczymi po obu stronach; zjeżdżalnia i huśtawka.

## Nowości w 2.14.3

- Rezydencja: elewacje wg projektu (drewniane okładziny, okna dachowe na połaciach, pergola nad drzwiami tarasowymi), korytarz na górze z dużym lustrem w złotej ramie i obrazami, białe drzwi ze złotymi klamkami.
- Wydajność: lżejszy miskant (mniej wierzchołków, uproszczone kępy wewnątrz), plan mapy w wyborze map zapisany w listach — koniec przycinania.

## Nowości w 2.14.2

Tylko mapa Rezydencja (reszta bez zmian): działka wg mapy geodezyjnej (równoległobok), dom stoi prosto do ulicy; trawnik zamiast marmuru w ogrodzie; zachodnia część ogrodu to miskanty z dwiema ścieżkami (przy domu i środkowa); przejście po prawej stronie domu z polną drogą, czarnym Oplem Vectrą C GTS (blokuje połowę przejścia) i kubłami przy miskantach; Jasni startują w ogrodzie przy tylnej bramie (palety z kostką, betoniarka, konstrukcja PV, słup, domek gospodarczy); bombsite B przy domku zabaw, A w salonie; trampolina z siatką ochronną (100 HP, da się rozbić); brama garażowa sekcyjna otwiera się do góry; drzwi tarasowe i drzwi na piętrze są otwieralne.

## Nowości w 2.14.1

- Rezydencja: wierna elewacja domu (front: drzwi i okno łazienki na dole, duże okno sypialni na górze; okna po bokach i z tyłu na właściwych miejscach), garaż z zamkniętą bramą i oknem, kotłownia bez okna
- Działka lekko przekrzywiona i zwężona ku tyłowi, basen po wschodniej stronie, domek zabaw na palach zamiast wieży obserwacyjnej
- Płot z równych paneli

## Nowości w 2.14.0

- **Rezydencja przebudowana od nowa:** dom ma znów **dwie kondygnacje ze schodami**. Wchodzisz drzwiami od frontu: po lewej łazienka, wprost salon z otwartą kuchnią, po prawej gabinet z komputerem, dalej schody, a za nimi korytarz, **trzy sypialnie i dwie łazienki** na górze. Wszędzie marmur i złote akcenty.
- **Dom widać z ulicy jak dom:** dwuspadowy dach z ciemną dachówką, dwa kominy na kalenicy, biała elewacja z antracytowym cokołem, taras nad wejściem, antracytowe drzwi z lampą i schodkami, garaż z bramą segmentową, panele fotowoltaiczne na ścianie od strony garażu.
- **Ogród i ogrodzenie:** siatka na niskim cokole z furtką i bramą wjazdową, miskanty wzdłuż płotu, świerki i sosny karłowe, hortensje, altana, stół piknikowy, domek na palach ze zjeżdżalnią, huśtawka, trampolina, basen stelażowy, samochód na podjeździe i rząd pojemników na odpady.
- **Jasni startują na korytarzu na piętrze**, ciemni na ulicy przed posesją (bliżej furtki niż dawniej). Bombsite A to salon, B to koniec podjazdu z samochodem.
- Nowy mechanizm dekoracji map (dachy, kominy, meble nieprzypięte do siatki 2 m), stałe pozycje przedmiotów w układzie zamiast losowych oraz dwa razy więcej rodzajów przedmiotów na mapę (24).

## Nowości w 2.13.0

- **Nowa mapa „Rezydencja”** (zastępuje mapę zawodnika Tede): dom jednorodzinny z ogrodem, dwie kondygnacje, w skali kilkukrotnie większej niż w życiu. Wnętrza i podłogi w **stylu glamour: marmur** (też w łazience), złote listwy.
- **Ciemni** startują na ulicy przed posesją (furtka i brama wjazdowa), **jasni** na tyłach ogrodu przy tylnej bramie, wśród palet z kostką.
- **Bombsite A** to salon z kuchnią (drzwi wejściowe, garaż ze schodami, drzwi tarasowe od ogrodu), **B** to koniec podjazdu z samochodem. Poddasze jest nad klatką i garażem, a z balkonowych drzwi sypialni można zeskoczyć do ogrodu (3 m, 25 HP). Szyby do rozbicia (10 HP): narożnik salonu i okno klatki schodowej.
- W ogrodzie: domek na palach z drabiną, basen, pergola, trawy ozdobne. Układ jest typowy dla domu z katalogu i nie zawiera żadnych danych osobowych ani wyposażenia technicznego.
- Mapy mogą mieć do 8 par drzwi (było 4) i do 4 szyb z układu (zniszczalnych przedmiotów może być teraz 10).

## Nowości w 2.12.0

- **Nuke przebudowana wg schematów CS2:** bombsite A i B leżą jeden nad drugim w tej samej hali. Cały teren (Outside, Main, Lobby, korytarze, CT i T) jest plateau, hala A to pomost 6 m nad halą B, więc **B ma sufit dwa razy wyższy niż dawniej (6 m)**.
- **Wejścia na A** (poziom górny): Main od dworu, w południowej ścianie obok niego Vent (drabina w dół do tuneli), pojedyncze drzwi i trzy wejścia z Quad (kurnik); od zachodu Lobby (Hut), od wschodu Heaven i CT. Gzyms Nest przy zachodniej ścianie, z którego zeskakuje się na A (25 HP).
- **Wejścia na B** (dół): rampa z Rafters od północy (Bottom Ramp), od wschodu **szyba do rozbicia (10 HP)** i korytarz Secret z drzwiami podwójnymi i schodami, od zachodu Decon (schody w dół i drzwi podwójne), pojedyncze drzwi z tuneli Venta na końcu.
- Boty pod bombą na innym piętrze nie uważają już, że są przy niej (rozbrajanie i krycie liczą wysokość), dzięki czemu rotują A↔B po stacku bombsite'ów.
- **Losowanie zniszczalnych przedmiotów jest dużo szybsze** na dużych mapach (kilka minut → ułamek sekundy), a mapy mogą mieć do 72 pól szerokości.

## Nowości w 2.11.0

- **Nuke, hala B:** nad dolną częścią B nie ma już pomostu A, więc sufit B jest znacznie wyższy (pod pomostem było 3 m). Wejście na B od wschodu to znowu **schody wejściowe** (rampa w dół wzdłuż wschodniej ściany), z korytarza nad A.
- **Szyba do rozbicia (10 HP)** w wąskim przejściu przy B, po lewej od pojedynczych drzwi: po rozbiciu to przejście. Układ map może teraz sam wskazywać takie stałe szyby (pole `windows` w układzie).
- Na końcu korytarza przy B (z prawej) są **dwoje pojedynczych drzwi**, a podwójne drzwi prowadzą do Phoenixa.

## Nowości w 2.10.1

- **Boty już nie blokują się na drabinie Venta** przy rotacji A na B (i B na A). Przyczyną było wygładzanie ruchu botów, które w tej samej klatce cofało bota z drabiny na pozycję sprzed klatki: schodzący bot zostawał u góry, a wspinający się spadał z podestu i zaczynał od nowa. Dotyczyło to wszystkich drabin w grze (też Mirage, Vertigo, Overpass). Sprawdzone w teście: trzech jasnych botów z A dochodzi na B i rozbraja bombę, i w drugą stronę.

## Nowości w 2.10.0

- **Nuke zbudowana od nowa** (pięć map na tym układzie): z dworu (Outside) wchodzi się do **Main**, który prowadzi pod górę do **Quad**, a stąd jednymi pojedynczymi drzwiami na **A** (pomost 3 m nad B). **A i B są zamknięte w budynku**, mają tylko wejścia. Zaraz po prawej za drzwiami na A jest **Vent** z drabiną w dół do tunelu, który wychodzi na korytarz przy B: z jednej strony podwójne drzwi do **Phoenixa**, z drugiej dwoje pojedynczych drzwi na bombsite B. **Phoenix** prowadzi z dworu prosto korytarzami w budynku na B, **Secret** wchodzi na B od wschodu. Z lewej strony Quad korytarze (Rafters) schodzą rampą na korytarz przy B, a dalej, nad A, jest drabina na **Nest** (gzyms 6 m), z którego można zeskoczyć na A. Nazwy miejscówek jak w CS (Outside, Main, Quad, Vent, Phoenix, Secret, Nest). Okno do rozbijania przy podwójnych drzwiach jeszcze nie jest zrobione.
- **Obrażenia od upadku:** zwykły skok i zeskok ze skrzyń czy schodów nie bolą; od ok. 2,3 m zaczyna się ból, z Nesta (3 m) jest to **25 HP**, wyżej więcej (4 m ok. 60 HP, ponad 5 m zabija), niżej proporcjonalnie mniej. Po bolesnym upadku jest odgłos uderzenia, jęk i **tekst niezadowolenia właściwy dla postaci** (np. papież, żul, strażak; trzy warianty na postać, plik `upadek.h` z `tools/upadek.py`). W liście zabójstw wpis „upadek” w szarym wierszu.
- **Cienie i światło przy obracaniu się:** winowajcą było ciemnienie rogów (SSAO): normalne były odwracane według złego warunku, więc ściany widziane pod kątem (przy skrajach ekranu) dostawały ciemne plamy i pionowe paski, zmieniające się przy każdym obrocie. Teraz normalna zawsze patrzy w stronę kamery; poprawiłem też margines błędu głębi.
- **Postać stojąca w dymie jest niewidoczna** (widać tylko to, co wystaje poza chmurę); znacznik nad głową kolegi zostaje, ale tylko gdy go widać, nie przez ścianę.

## Nowości w 2.9.5

- **Tryb klasyczny jest domyślny i pierwszy:** w menu „1 - tryb klasyczny”, „2 - tryb szybki” (klawisze 1 i 2 oraz kliknięcie jak dotąd); po uruchomieniu gra startuje w klasycznym.
- **Koniec z widzeniem kolegów przez ściany:** trójkąt nad głową kolegi, ikona bomby u nosiciela i ikona zestawu były rysowane na wierzchu, przez mury. Teraz zasłaniają je mury i przeszkody jak resztę świata, więc widać je tylko, gdy widać kolegę.
- **Drzwi na Nuke i Overpass:** na Nuke drzwi Squeaky zasłaniały tylko 2 z 4 pól przesmyku, obok zostawała otwarta szczelina (korytarz Hut): dostał własne drzwi, więc przesmyk jest zamknięty w całości. Na Overpass drzwi łącznika stały na skrzyżowaniu z korytarzem bocznym; przesunięte na prosty odcinek. Wszystkie pozostałe drzwi sprawdzone: nie mają obok otwartych szczelin.

## Nowości w 2.9.4

- **Dym znowu szary:** w grafice 2.0 chmurka dymu (i inne chmurki: wybuchy, płomienie przy bombie) wychodziła prawie czarna, bo tekstura miała tylko przezroczystość, a shader mnoży kolor przez teksturę. Teraz tekstura ma kolor, a dym jest średnio szary jak w CS (w grafice 2.0 jaśniej skorygowany, żeby po tonemappingu wyglądał tak samo jak w klasycznej).
- **Czytelna lista zabójstw:** wiersz ma tło w kolorze drużyny zabijającego (Jaśni niebieskie, Ciemni pomarańczowe), grubą belkę z lewej w tym samym kolorze i grubą ramkę wokół obu portretów w kolorach ich drużyn. Zabicie bez zabójcy (wybuch bomby, samobójstwo) ma szare tło.
- **Szyderca po twojej śmierci znika po 3 s:** każde trafienie szydzącego (np. przez twoich kolegów w trwającej walce) wcześniej liczyło okienko od nowa, więc mogło trwać bez końca, aż do kliknięcia. Teraz okienko trwa najwyżej 3 s od twojej śmierci; tylko gdy szyderca zginie, zostaje chwila na jego upadek (najwyżej 4,5 s łącznie).

## Nowości w 2.9.3

- **Radar domyślnie „wokół gracza”, okrągły jak w CS:** twój kierunek jest zawsze u góry, widać też stożek patrzenia. Zasięg jest około dwa razy większy niż wcześniej (22 pola, czyli ok. 44 m od ciebie w każdą stronę, wcześniej ok. 28 m w kwadracie). F7 nadal przełącza na całą mapę (stały radar, jak dotąd).
- **Co jest poza zasięgiem radaru, widać przy jego brzegu:** bombsity (litera A lub B w ramce ze strzałką w ich stronę), koledzy (niebieskie kropki ze strzałką), widoczni przeciwnicy (czerwone) i bomba (pomarańczowa strzałka przy symbolu bomby).
- **Walka na radarze:** bot, który strzela (swój albo widoczny przeciwnik), dostaje pulsującą pomarańczową ramkę, która gaśnie po ok. 2 s. Jeśli jest poza zasięgiem, ramka jest przy brzegu radaru, w kierunku walki.

## Nowości w 2.9.2

- **Bomba podniesiona przy bombsite jest tam podkładana:** wcześniej każdy bot, który podniósł bombę, zaczynał trasę natarcia od początku (punkt przejścia przy spawnie), więc z bombą odchodził daleko od bombsite, a potem wracał. Teraz bot, który podnosi bombę przy bombsite (do 22 m od niego), zostaje na nim: na samym bombsite podkłada od razu, w pobliżu idzie na stanowisko na bombsite. Koledzy, którzy osłaniali leżącą bombę przy bombsite, też zostają go pilnować zamiast wracać na trasę. Test na wszystkich mapach klasycznych (po jednym scenariuszu na bombsite, nosiciel zginął na bombsite, przeciwnicy daleko): bomba podłożona w 90 z 96 przypadków, bez odejść dalej niż 14 m (przed poprawką: 53 podłożenia i 85 odejść).
- **Odbite przedmioty i ciała nadal ranią:** rzucony przedmiot albo ciało rani także po odbiciu od ściany, podłogi albo rekwizytu, dopóki leci dość szybko (przedmiot ponad 3,5 m/s, ciało ponad 3 m/s); obrażenia po odbiciu są mniejsze (75%). Rekwizyt rozbija się raz na rzut, po odbiciu lecący przedmiot może jeszcze kogoś trafić. Nikogo nie rani tylko ten, kto rzucał.

## Nowości w 2.9.1

- **Poprawka znikającego świata (błąd z 2.9.0):** na Windows ściany, podłoga i podgląd mapy w menu znikały po pierwszej klatce z tekstem, a pokazywały się tylko na chwilę po przełączeniu F9 lub w pauzie; ślady po kulach wisiały wtedy „w powietrzu”. Przyczyna: listy kafelków świata były wywoływane zbiorczo (`glCallLists`), a to dodaje przesunięcie list ustawiane przez rysowanie tekstu. Teraz każda lista jest wywoływana osobno. Test z celowo ustawionym przesunięciem list nie wykazuje różnic w obrazie.

## Nowości w 2.9.0

- **Wyższe ściany i wirtualny sufit, jak w CS:** ściany map klasycznych są od razu wyższe (zamknięte budynki: wysokość wnętrza + 1,6 m, czyli 4,8–6,0 m; mapy na zewnątrz: 6,8 m), a nad nimi jest niewidzialny sufit dla rzutów: w mapach otwartych 9 m wyżej niż ściany, tak że w otwartym niebie granat i przedmiot wciąż mają dokąd lecieć, ale nie uciekają z mapy. Mapy tematyczne (nie klasyczne) bez zmian.
- **Przedmioty już nie giną i nie przelatują przez ściany:** mniejsze kroki ruchu przy szybkim locie (nie więcej niż ok. 4 cm), ściany sięgają dla przedmiotów aż do sufitu (nie da się wylądować na ich szczycie), przedmiot spoczywający na krawędzi muru zsuwa się, a przedmiot, który znalazłby się w ścianie, wraca do ostatniego bezpiecznego miejsca; wymuszone położenie szuka wolnego pola w promieniu do 40 m. Przetestowane na 1440 losowych rzutach: 0 poza mapą, 0 w ścianie, 0 na szczycie muru.
- **Profiler pod F8:** nakładka pokazuje średnią i maksimum z ostatniej sekundy: klatki na sekundę, czas klatki, liczbę klatek ponad 20/33/50 ms, czasy faz (wejście, gracz, boty, runda, efekty, dźwięk, rysowanie z podziałem na cień/scenę/obróbkę/HUD, swap, uśpienie) i czas karty graficznej (zapytania GPU, jeśli karta je udostępnia), a także, ile kafelków świata jest w kadrze. Co 5 s dopisuje wiersz do `strefa-profil.txt` obok gry (z nazwą karty i ustawieniami), żeby można było wysłać pomiar.
- **Mniej skoków w logice botów:** wybór stanowiska z osłoną robił naraz kilkaset kosztownych testów widoczności; teraz test wykonuje tylko kandydat, który wygrałby ocenę (średnio 6 testów zamiast ok. 200–450 na wywołanie), wynik bez zmian. Mierzone na 24 mapach: średni koszt logiki ok. 1,4 ms na klatkę.
- **Świat rysowany tylko tam, gdzie patrzysz:** mapa jest dzielona na kafelki 16 × 16 m (osobne listy ścian, terenu i rekwizytów); w kadrze rysuje się średnio ok. 40% kafelków, a cień słońca tylko kafelki w objętości światła. Odrzucane są też boty, przedmioty, rzucone rzeczy, niszczone rekwizyty, odłamki i cząstki poza kadrem i poza objętością cienia. Zapas w obwiedniach sprawia, że nic nie znika na brzegu ekranu: obraz z odrzucaniem i bez niego porównany piksel w piksel na ponad 500 widokach (oba tryby map, z cieniem i bez, z botami i przedmiotami w kadrze): bez różnic poza pojedynczymi pikselami szumu karty programowej. Obwiednie kafelków sprawdzone dokładnie (tryb sprzężenia zwrotnego OpenGL) na wszystkich mapach: 0 błędów. Nie ma przeszukiwania widoczności za ścianami (PVS, zapytania okluzji): to ryzykowne i pominięte.
- **Postacie, przedmioty i rekwizyty z list zamiast z pojedynczych wierzchołków:** elipsoidy, rury i pudełka, które co klatkę mają te same parametry, zapisują się w listach wyświetlania przy drugim użyciu. Wywołania wierzchołków na klatkę (9 botów): postacie ok. 48,6 tys. → 14,8 tys., przedmioty na ziemi 10,9 tys. → 0, niszczone rekwizyty 8,7 tys. → 0,85 tys.; obraz ten sam. Na Androidzie bez zmian (osobna powłoka OpenGL).

Pomiary czasu karty graficznej i prawdziwych klatek na sekundę trzeba zrobić na Twoim komputerze: nakładka F8 i plik `strefa-profil.txt` są po to. Pomiary w środowisku testowym (karta programowa) pokazują tylko względne zmiany po stronie procesora.

### Plan na następną wersję (mapy)

- Zamknięte budynki z sufitem w części przejść i pomieszczeń map klasycznych, tak jak w CS (np. domek na Inferno przy respie i przy bombsite A, pokoje przy B i pałac przy A na Mirage, szczur na Dust II, jaskinia na Ancient, bombsite'y na Nuke wewnątrz budynku z wejściami).
- Informacja, z jakiej mapy CS jest wzorowany układ: w opisie mapy i w czasie gry.
- Symboliczne opisy miejscówek (callouty jak w CS) z informacją, gdzie aktualnie jesteś.

## Nowości w 2.8.2

- **Krótszy rzut przedmiotami i granatami:** referencyjny zasięg (mocny, średni i słaby rzut) jest o 33% mniejszy niż w 2.8.1, czyli w przybliżeniu taki jak przed wydłużeniem o połowę. Zmierzone na równym torze (pierwsze lądowanie): granat mocno 26,9 → 17,7 m, średnio 14,9 → 9,9 m, słabo 4,6 → 3,1 m; przedmioty podobnie (mocno ok. 24–25 → 16–17 m, średnio ok. 14 → 9,5 m, słabo 5,3 → 3,6 m). Bonusy za bieg i skok działają tak jak wcześniej. Rzut ciałami bez zmian. Boty rzucają przedmiotami wolniej (łuk trwa dłużej), ale nadal w upatrzony punkt.

## Nowości w 2.8.1

- **Radar: bomba jako symbol w prawdziwym miejscu.** Zamiast napisu „C4” przesuniętego obok znacznika radar pokazuje symbol bomby (kula z lontem i iskrą) dokładnie tam, gdzie jest nosiciel, leży bomba albo jest podłożona. Ty niosąc bombę widzisz symbol na własnej pozycji (strzałka kierunku zostaje). Falujące ramki i miganie podłożonej bomby bez zmian.

## Nowości w 2.8.0

- **Drabiny** (tryb klasyczny) tam, gdzie mają je mapy z CS: Mirage (Ladder Room, 2 drabiny na wspólną półkę), Nuke (drabina z korytarza do B na półkę nad rampą A), Overpass (górne i dolne tunele, fontanna), Vertigo (dolna półka z windy i Top Ladder nad A). Układy to moje przybliżenie z opisów miejsc, nie kopia plików gry, więc położenie jest orientacyjne. Na pozostałych mapach z CS drabin nie znalazłem.
- **Fizyka drabiny jak w CS:** wchodzisz, idąc na drabinę (W); z góry patrzysz w dół i idziesz w jej stronę. W górę idziesz, gdy patrzysz prosto lub w górę, w dół, gdy patrzysz w dół; spacja albo lewy Alt odskakuje. Nie podkładasz bomby ani nie rozbrajasz, a broń jest opuszczona.
- **Kara celności na drabinie:** rozrzut jak w skoku (80% skoku), także z lunetą.
- **Animacje:** widok kołysze się przy wspinaniu, a postacie (boty) pokazują wspinaczkę (ręce i nogi naprzemiennie, twarzą do drabiny); szczeble stukają i bot to słyszy, jeśli nie skradasz się (Shift).
- **Boty używają drabin:** są zwykłym połączeniem siatki ścieżek, więc same podchodzą, wspinają się i schodzą (podczas wspinaczki nie strzelają).
- **Uchylone bramy** jak w CS, można przejść bokiem przez szczelinę (ok. 1,7 m): Dust II (Long Doors, Mid Doors, B Doors), Anubis (Mid Doors, brama B), Ancient (drzwi B). Skrzydła są prawdziwymi przeszkodami dla ruchu, strzałów i wzroku.
- **Drzwi otwierane klawiszem E** z animacją (skrzydło obraca się wokół zawiasu, skrzyp zawiasów, głuchy stuk przy zamknięciu): Nuke (Squeaky i podwójne drzwi do B), Overpass (drzwi łącznika), Inferno (drzwi apartamentów i biblioteki; miejsca orientacyjne). Skrzydła odchylają się od otwierającego, nie zamkniesz drzwi, gdy ktoś stoi w drzwiach albo na drodze skrzydła. Boty otwierają drzwi same, a potem je zamykają; drzwi otwarte przez ciebie zostają otwarte. Co rundę drzwi są zamknięte.
- Boty przechodzą przez uchylone bramy środkiem szczeliny i nie ścinają zakrętów nad urwiskiem (wcześniej mogły zawisnąć na krawędzi półki).
- W grze sieciowej drzwi i bram nie ma (serwer ich nie zna), drabiny działają.
- Generator map (`tools/mapgen.py`) dostał pola `ladders` i `doors` w układach (`tools/uklady`), z odbiciem lustrzanym i sprawdzaniem poprawności; nowe pola `MapDef`: `lad`, `door`.

## Nowości w 2.7.2

- **Dwa radary jak w CS, klawisz F7:** „cała mapa” (stały, północ u góry, widać całą planszę) albo „wokół gracza” (obracany, twój kierunek zawsze u góry, powiększony wycinek okolicy; bomba poza wycinkiem jest przypięta przy brzegu radaru). Napis na ekranie mówi, który jest włączony. Od 2.9.3 domyślnie „wokół gracza”.
- **Koniec z widzeniem bomby przez mury.** Znika słup światła i strzałka z 2.7.1 (od orientacji jest radar). Zamiast tego bomba ma małą żarówkę na antence: **prawdziwe światło punktowe o ograniczonym zasięgu** (leżąca: bursztynowe, 9 m; podłożona: czerwone, 12 m, mocno błyska z każdym piknięciem). Oświetla podłogę i ściany, więc widać jej poświatę za rogiem, ale tylko tam, dokąd dociera po prostej: mury i skrzynie ją zasłaniają, a plan zasłaniania liczy się promieniami co klatkę po kawałku (silnik 2.0). Sama żarówka też jest zasłaniana przez ściany.

## Nowości w 2.7.1

- **Bomba dużo lepiej widoczna.** Na radarze leżąca lub podłożona bomba ma duży pomarańczowy znacznik „C4” z falującymi ramkami, a nosiciel z własnej drużyny pulsującą obwódkę wokół kropki; własna bomba też pulsuje. W terenie upuszczona bomba (dla ciemnych) i podłożona (dla wszystkich) dostaje słup pomarańczowego światła widoczny przez mury i z daleka, koło na podłodze i obracającą się ikonę bomby nad miejscem. Pod wynikiem pojawia się strzałka kierunku i odległość („BOMBA leży, 23 m”).

## Nowości w 2.7.0

- **Nowe modele wszystkich broni palnych i granatów** (27 modeli, razem ok. 90 tys. trójkątów), zrobione w Blenderze zamiast z prostopadłościanów: profile rzeczywistych konstrukcji, fazowane krawędzie, szyny, lunety z soczewkami, hamulce wylotowe, żeberka, kolby, chwyty, magazynki, materiały (stal, polimer, drewno, mosiądz). Pistolety, pistolety maszynowe, strzelby, karabiny, snajperki, M249 i trzy granaty (z zawleczką i łyżką).
- Ruchome części dalej działają: magazynek spada przy przeładowaniu, zamek i rączka przeładowania cofają się, pompka strzelby chodzi, magazynek P90 jest na górze.
- Modele widać w ręku, na ziemi i w rękach botów (silnik 2.0). W trybach bez shaderów zostają stare modele.
- **Lufa celuje w celownik**: w widoku z pierwszej osoby oś lufy przecina oś patrzenia, więc linia lufy na ekranie przechodzi przez krzyżyk (wcześniej broń patrzyła w dół, pod celownik).
- **Skok także na lewym Alt** (jak spacja).
- Modele powstają w `tools/modele` (`python3 tools/modele/zbuduj.py`, wymaga `pip install bpy`), wynik `bron3d.glb` jest w repozytorium i wbudowany w exe.

## Nowości w 2.6.1

- **Żona Krzycha**: nowe teksty i głosy (okrzyki, krzyki bólu, podziękowania, zgony, teksty o bombie). Sprzątanie jest teraz jednym z wątków obok biegania i treningów, planu dnia dzieci, docinków do męża i sarkazmu, a nie głównym tematem.

## Nowości w 2.6.0

- **Waga postaci**: każda postać ma stałą wagę (przy podniesieniu ciała widać ją w podpowiedzi, np. „E - podnieś ciało: Strażak (102 kg)”). Podstawa to dane NFZ o BMI dorosłych Polaków (mężczyźni 28,2, kobiety 26,9, czyli ok. 89 i 73 kg). Fizyczni mężczyźni (policjant, strażak, górnik, budowlaniec, Mikołaj...) są w górnej części rozkładu (ok. 96-108 kg), umysłowi mężczyźni (papież, pilot, programista, prezydent) i wszystkie kobiety w dolnej (kobiety ok. 58-69 kg, umysłowi ok. 75-85 kg), a zawód niejednoznaczny (król, klaun, żul i postacie bez zawodu) w środku (ok. 86-91 kg). Waga jest losowana raz, ze stałego ziarna.
- **Rzut ciałem zależy od wagi**: im cięższe, tym większe obrażenia i krótszy zasięg. Obrażenia od 40 (najlżejsza) do 120 (najcięższa), plus losowe ±8, więc ciężkie ciało (ok. 100-110) może zabrać cały pasek zdrowia gracza. Zasięg najlżejszych jak dotąd (14,5 / 9,1 / 3,9 m mocny / średni / słaby), najcięższych ok. 0,6 tego (np. 8-9 / 5,5 / 2,5 m). Dotyczy też uderzenia w zniszczalne elementy map.
- **Przedmioty i granaty lecą o 50% dalej** (przedmioty: mocny rzut ok. 18 → 27 m, średni 11 → 17 m, słaby 5 → 7,5 m; granaty tak samo +50%). Ciała według wagi.
- **Rzut w ruchu**: składowa ruchu w kierunku rzutu zmienia zasięg (dotyczy przedmiotów, granatów i ciał). Bieg do przodu +25%, chód proporcjonalnie mniej (ok. +11%), bieg do tyłu -25%, ruch bokiem bez zmiany; niesienie ciała spowalnia, więc i bonus jest mniejszy.
- **Jump throw**: rzut w powietrzu (po skoku) +50% zasięgu przedmiotu lub granatu; ze skokiem w biegu dodaje się też ruch (bieg do przodu +75%, do tyłu +25%). Ciała nie da się rzucić ze skoku (nie skaczesz, gdy je niesiesz), działa tylko ruch.

## Nowości w 2.5.0

- **Zniszczalne elementy map**: na każdej z 48 map (w trybie szybkim i klasycznym) stoi 5 stałych, tematycznych przedmiotów, których nie da się podnieść, tylko rozwalić: szyba w oknie, witraż, cienkie drzwi w wąskim przejściu, fontanna, przywiązany balonik, waza, zbroja, beczka, automat z napojami, akwarium, piniata, ul, tort, serwer, lampa, bałwan i około 90 innych (Bazylika: witraż, świecznik, relikwiarz, drzwi, figura świętego; Rynek w Brudnowie: okno z kratą, neon lombardu, śmietnik, beczka po paliwie, stos opon, przednia szyba; Wadowice: stragan, fontanna, okno, lampa, balonik).
- Każdy ma losowo od 1 do 200 HP (losowane co rundę). Dostają od kul gracza i botów (pistolet, strzelba, snajperka...), noża, granatów, bomby i rzuconych przedmiotów i ciał (50-100 obrażeń). Uszkodzony pęka (rysy, odpryski), po zniszczeniu zostają okruchy, kałuża (fontanna, akwarium, beczka), chmura kurzu, konfetti, pierze, iskry, pszczoły i okrzyk na ekranie. Rozbite okno, drzwi i szafki zostawiają ramę, resztę zastępują śmieci.
- **33% szans, że ze zniszczonego przedmiotu wypadnie niebezpieczny odłamek** (kawał szkła, drzazga, odłamek ceramiki...), do podniesienia i rzucenia, od 50 do 100 obrażeń przy trafieniu. W pozostałych 67% leżą tylko śmieci, których nie da się podnieść.
- **Uczciwe rozmieszczenie**: przedmioty stoją co najmniej 7 kroków od obu spawnów, dwie pary lustrzane (jedna blisko Ciemnych, druga blisko Jasnych, tyle samo kroków w odbiciu) i jeden pośrodku. Drzwi i przedmioty wolnostojące blokują pole, ale tylko tam, gdzie mapa zostaje spójna (po zniszczeniu przejście się otwiera, nawigacja botów odnawia się).
- W grze sieciowej zniszczalnych przedmiotów nie ma (serwer ich nie zna), jak reszty łupów. Nowe dźwięki: brzęk szkła, trzask, puk balonu, plusk, iskrzenie i dzwon.

## Nowości w 2.4.0

- **Podnoszenie martwych ciał** (wzór: GTA). Przy poległym (bocie) pojawia się „E - podnieś ciało: imię”. E: gracz się schyla, ciało wędruje z ziemi na wyciągnięte ręce (kamera lekko opada), potem leży w poprzek przed tobą, z twoimi rękami pod spodem. Gdy obok leży też broń albo przedmiot, E bierze to, co bliżej. W trakcie niesienia: chód o 38% wolniejszy, bez skoku, strzelania i zmiany broni (klawisze broni przypominają, co robić).
- **G kładzie ciało** blisko, przed sobą (ląduje na plecach i nie zadaje obrażeń; przed ścianą krócej).
- **Rzut jak granat**: lewy przycisk mocno, prawy słabo, oba średnio, zamach (ciało idzie nad głowę), rzut po puszczeniu. Prędkości jak granatu, ale każdy poziom leci o połowę bliżej (zmierzone: 14,5 / 9,1 / 3,9 m, granat 29 / 18 / 6,7 m).
- **Lot według praw fizyki**: grawitacja, koziołkowanie i obrót wokół własnej osi, odbicia od ścian (tracą około 60% prędkości), podłogi, sufitu i skrzyń, kurz przy uderzeniu. Na końcu ciało opada, układa się na plecach albo twarzą w dół i leży jak każdy poległy (można je znowu podnieść).
- **Trafienie ciałem**: każdy, swój albo przeciwnik, dostaje od 50 do 100 obrażeń (losowo), zostaje ogłuszony i przewrócony tak samo jak po innym rzucanym przedmiocie, a po zabiciu ofiara trafia na listę zabójstw jako „Ciało”. Rzucający się nie trafia.
- Przewrócony albo zabity gracz upuszcza niesione ciało pod nogi. Nowa runda ustawia wszystkich od nowa. W grze sieciowej ciał się nie podnosi (jak reszty łupów).

## Nowości w 2.3.4

- Krzychu mówi „Moje ulubiene” (świadomie bez „o”, jak w oryginalnym powiedzonku), w trzech miejscach: okrzyk po trafieniu, podziękowanie i tekst przy podnoszeniu bomby. Przegenerowane tylko nagrania Krzycha.

## Nowości w 2.3.3

- **Krzychu** dostał nowe teksty w kontekście akcji (okrzyki po trafieniu, krzyki bólu, podziękowania, pożegnania, teksty o bombie): swobodnie zmienione, powszechnie znane polskie powiedzonka typu „No jak nie, jak tak”, „Co ty za pawiana świrujesz”, „Helena, mam zawał”, „Pierdykniem, bo odwykniem”, „Jan Sebastian Bach”. **Michał** ma mniej poprawek językowych (zostały te najbardziej złośliwe), a resztę okrzyków dostał z innych cech: introwertyk, który woli ciszę i nie lubi tłumów, wielbiciel Jana Pawła II i Wadowic, ułożony do ostatniego włosa. Zmieniły się tylko nagrania Krzycha i Michała, głosy pozostałych postaci zostały takie same.

## Nowości w 2.3.2

- **Domyślnie zawsze najwyższa jakość grafiki** zaraz po uruchomieniu, także na kartach zintegrowanych (wcześniej Intel, Radeon Graphics i Vega startowały bez cieni). Jakość zmniejszasz klawiszem F9.

## Nowości w 2.3.1

- **F9 pokazuje tryb grafiki na ekranie** (w grze i w menu, przez 3 s): numer w cyklu i nazwa, np. „Grafika (F9) 2/4: 2.0 bez cieni i SSAO”. Kolejność: 1 pełna, 2 bez cieni i SSAO, 3 prosta (75% rozdzielczości), 4 klasyczna (stare głowy i oświetlenie), potem znów 1. W trybie klasycznym u dołu ekranu stale widać małą etykietę. Gdy karta nie obsługuje grafiki 2.0, F9 teraz o tym informuje.

## Nowości w 2.3.0

- **8 nowych postaci i jedna wymiana** (razem 48, po 24 na stronę). Każda ma pełny zestaw: wygląd i strój, głowę MakeHuman, 5 przedmiotów do walki, gest w miniaturze, 10 okrzyków, 5 krzyków bólu, 3 podziękowania, pożegnania i teksty o bombie (własnym głosem), własną mapę w obu trybach, bombę z zestawem do rozbrajania, 4 przedmioty na mapie, muzykę i odgłos kroków:
  - **Tomek** (Ciemni): administrator, DevOps i Kubernetes, córki, sprzęt komputerowy; bluza z kołem sterowym klastra. Wygląd jest ogólny, nie odtwarza żadnej prawdziwej osoby.
  - **Marek** (Jaśni): doktor informatyki, kryminały i matematyka, szczupły, ciemny blond; kamizelka z sigmą.
  - **Katarzyna** (Jaśni): marketing i media, reportaż i golden retriever, bez glutenu; żakiet z identyfikatorem prasowym.
  - **Krzychu** (Ciemni): blondyn, tester aplikacji, ciągle z żartem i z piwem; koszulka z biedronką-bugiem. Żarty są własne, bez cytatów z serialu.
  - **Żona Krzycha** (Jaśni): wymagająca i sarkastyczna, dzieci jak w zegarku, biega (treningi, interwały, maraton), ceni plan i dyscyplinę, docina mężowi i jego żartom, alergia na bałagan to tylko jedna z cech; kurtka do biegania z numerem startowym.
  - **PeeDee** (Ciemni): spadochroniarz i tancerz, pozwolenie na broń, nowinki techniczne i SUV, okulary, szczupły.
  - **Michał** (Ciemni): ułożony introwertyk bez zarostu, nie lubi wychodzić z domu, poprawia cudze błędy językowe (jego okrzyki to poprawki typu „nie poszłem, tylko poszedłem”, „nie napewno, tylko na pewno”, „ubrać można dziecko, kurtkę się wkłada”), wielbiciel Jana Pawła II. **Grając Michałem, widzisz na radarze złote krzyżyki w miejscach kultu** (ołtarze, figury, konfesjonały, kapliczki, świece, organy) na każdej mapie.
  - **Prezydent** (Jaśni): spokojny, w klasycznym garniturze, z wykształcenia historyk; okrzyki z subtelną ironią i odwołaniami do historii.
  - **Żul** zastępuje Strażniczkę (miejsce w drużynie Ciemnych zostaje): typowy dres i czapka, typowe teksty o dychach, flaszkach i ławce, nowa mapa „Skwer pod sklepem” zamiast Rynku miejskiego.
- **8 nowych map** (razem 48): Klaster Kubernetesa, Katedra matematyki, Redakcja, Pub po wdrożeniu, Park biegowy, Lądowisko skoczków, Wadowice (rynek papieski), Pałac Prezydencki, a w miejsce Rynku miejskiego Skwer pod sklepem. Nowe rekwizyty: koło sterowe, tablica, kamera na statywie, spadochron, kapliczka, kontener na śmieci. Pozostałe mapy i ich geometrie klasyczne są bez zmian.
- Nowe nagrania są dopisywane do istniejących paczek (`python3 tools/okrzyki.py --dopisz KATALOG_MODELI`, tak samo bole, komunikaty, zgony, widze), więc dotychczasowe głosy zostają takie same; `tools/zageszczaj.py` usuwa osierocone nagrania po wymianie postaci.
- Ekran wyboru postaci ma 6 rzędów zamiast 5.

## Nowości w 2.2.2

- Jaśniejsze cienie w grafice 2.0: mocniejsze światło z nieba i odbite od ziemi, delikatne światło wypełniające od strony przeciwnej do słońca, słabsze SSAO i winieta. Zacienione ściany i podłoga nie są już prawie czarne, a różnica między słońcem a cieniem nadal widoczna.

## Nowości w 2.2.1

- **Jakość grafiki pod F9:** pełna (cień słońca, SSAO, bloom) → bez cieni i SSAO → prosta (też bez bloomu, obraz w 75% rozdzielczości) → klasyczna. Po pierwszym uruchomieniu (na każdej karcie) gra startuje w pełnej jakości; zmniejszasz ją klawiszem F9.
- Nowe głowy MakeHuman także w oknie kamery śmierci, więc starej twarzy nie widać już nigdzie w grafice 2.0.

## Nowości w 2.2.0

- Twarze postaci z modeli MakeHuman (licencja CC0): prawdziwa anatomia głowy, czyli nos z nozdrzami, wargi, powieki, uszy. Wszystkie postacie mają własną głowę (od 2.3.0 jest ich 48) (tools/glowy), spakowaną do exe (glowy.bin).
- Skóra, oczy, brwi, włosy i zarost nadal z naszych shaderów i powłok, makijaż (klaun, cienie) na teksturze; okulary jako geometria.
- Loader glTF czyta kolory wierzchołków (COLOR_0).

## Nowości w 2.1.0

**Modele glTF w silniku 2.0.** Silnik umie teraz wczytać gotowy model w formacie glTF 2.0 (`.glb`): siatki, tekstury, szkielet ze skinningiem i animacje (chód, bieg, ruchy z bibliotek animacji). Jest to fundament pod realistyczne twarze i postacie z gotowych, licencjonowanych zasobów (MakeHuman, animacje szkieletowe), obok własnych głów 2.0. Samo wczytywanie nie zmienia rozgrywki ani wyglądu postaci w grze: kolejne wersje podepną modele do postaci. Nowe biblioteki w katalogu `ext/`: cgltf (MIT) i stb_image (domena publiczna). Szczegóły w [docs/silnik-2.md](docs/silnik-2.md).

## Nowości w 2.0.2

**Portrety z głowami 2.0.** Okienka z postaciami w listach graczy, na liście zabójstw i miniatura gracza rysują się teraz tą samą głową co w świecie (rzeźbiona twarz, oczy, włosy), ze stałym światłem studyjnym. **Okulary są prawdziwą geometrią** (obwódki, mostek, zauszniki) zamiast namalowanych kresek, a powieki są nieco niższe, żeby oczy nie wyglądały na przestraszone.

## Nowości w 2.0.1

**Twarze 2.0.** Postacie w świecie mają nowe głowy: rzeźbiony nos, usta, brwi, powieki i kości policzkowe (inne proporcje u każdej postaci), oczy z tęczówką, źrenicą i połyskiem rogówki, skórę z porami i rozpraszaniem światła oraz włosy i zarost jako osobną warstwę z pasmami i połyskiem. Wymiary głowy i trafienia bez zmian, więc rozgrywka jest identyczna jak w 1.x. **Serwer jest niezależny od wersji grafiki**: w jednym pokoju mogą grać razem gracze 1.x i 2.x. Portrety w interfejsie na razie rysują się po staremu. Plan dalszych etapów (materiały, animacje szkieletowe, na końcu mapy i światło): [docs/silnik-2.md](docs/silnik-2.md).

## Nowości w 2.0

**Silnik graficzny 2.0 (etap 1).** Ta sama gra, ale obraz liczony shaderami: cień słońca, oświetlenie zależne od mapy (słońce, niebo, odbicie od ziemi, mgła), HDR, SSAO, bloom, tonemapping filmowy i FXAA. Klawisz **F9** przełącza w locie jakość grafiki 2.0 (pełna, bez cieni, prosta) i klasyczną; gdy karta graficzna nie obsłuży shaderów, gra sama zostaje przy klasycznej. 2.0 zawiera całą rozgrywkę 1.x, bo kod gry jest wspólny (zmiana rozgrywki w 1.x trafia do 2.0 przy kolejnym scaleniu, bez przepisywania). Opis budowy, wersjonowania i planu kolejnych etapów (światło per mapa, materiały, siatki postaci z realistycznymi twarzami, animacje szkieletowe): [docs/silnik-2.md](docs/silnik-2.md). Android bez zmian.

## Nowości w 1.17

**Trafienie z broni palnej rusza tobą.** Celownik lekko schodzi i obraz chwilę drży. Kierunek wynika z tego, skąd naprawdę padł strzał: z prawej pcha w lewo, z lewej w prawo, z przodu odchyla głowę w górę, z tyłu w dół (plus odrobina przypadku). Siła zależy od obrażeń broni (pistolet około 1°, mocne karabiny do 2,4°), więc da się dalej celować, ale trafiony traci pewność ręki.

**Granat HE: znacznie mocniejsze szarpnięcie** (do kilku stopni i długie drżenie obrazu). Gdy obrażenia wybuchu przekroczą 1/3 maksymalnych obrażeń granatu (ok. 3 m od środka), włącza się **ogłuszenie**: przewrócenie bez dodatkowych obrażeń, tak jak po uderzeniu przedmiotem (napis, losowy czas leżenia, w tym czasie można oberwać). Dotyczy też botów. W czasie ogłuszenia **dźwięk jest stłumiony** (dolnoprzepust i ściszenie) i wraca płynnie, aż do wstania plus jeszcze chwilę, tym dłuższą, im mocniejszy był wybuch.

**Większa lista zabójstw i listy graczy (×1,5, Windows).** Ikony i czcionka lewego panelu (swoi, ze szczegółami) i prawego (przeciwnicy) oraz oznaczenia „kto kogo zabił” są o połowę większe, żeby dało się je ogarniać wzrokiem w trakcie gry. Lista zabójstw pokazuje do 4 ostatnich wpisów. Panele schodzą poniżej nazwy mapy pod radarem (wcześniej na dużych mapach nachodziła na pierwszy wiersz). Wersja na Androida bez zmian rozmiaru.

## Nowości w 1.16

**Lista zabójstw jak w CS.** Najnowsze wpisy są na dole (starsze wyżej). Zamiast imion rysunki: głowa zabójcy, broń (albo rzucony przedmiot, trzymany przedmiot przy ciosie, gwiazda wybuchu przy bombie), czerwony znak tarczy przy strzale w głowę i głowa ofiary z krwią. Kolorowy pasek pod głową pokazuje drużynę, asystent to „+” i mniejsza głowa, wpisy z twoim udziałem mają czerwoną ramkę.

**Układ stron A/B jak w oryginałach (z perspektywy Ciemnych).** Inferno, Dust II, Cobblestone, Cache i Anubis mają B po lewej, A po prawej (cała geometria odbita w poziomie, więc trasy zostały przy swoich bombsite'ach); Mirage, Overpass i Ancient mają A po lewej, B po prawej; Nuke ma A nad B. Vertigo i Santorini bez zmian (brak pewnych źródeł). Inferno nie ma już ślepego zaułka przy drodze ze środka na B.

**Szyderca po twojej śmierci dostaje.** Gdy w trakcie okienka z postacią, która cię zabiła, cokolwiek ją trafi, radosna poza (gest, taniec, „pa, pa”) płynnie przechodzi w uderzenie w konkretną część ciała: głowa odskakuje, tułów składa się wpół, ranna ręka zwisa, a druga łapie się za ranę, nogi uginają się, wybuch unosi. Źródło nie ma znaczenia: twój rzucony przedmiot, kolega z drużyny, granat, wybuch bomby. Miejsce trafienia bierze się z rany zapisanej na ciele (ta sama, którą widać w grze). Jeśli to zgon, następuje upadek (do tyłu, na twarz, na bok, na kolana, salto przy wybuchu), a kamera odsuwa się i pokazuje całe ciało. Czas okienka liczy się od nowa w chwili trafienia, więc cała zmiana animacji trwa tyle, ile normalnie całe okienko. Gdy trafiony przeżył, wraca do swojej pozy. W nagłówku widać, kto i czym trafił, a pod postacią obrażenia i część ciała.

**Przedmioty rzucone przed śmiercią dalej zadają obrażenia** (rzucony przedmiot albo granat w locie), a zabicie nimi po własnej śmierci daje **super radość**: złoty baner „ZZA GROBU!” z nazwą ofiary i przedmiotem, tekst w klimacie twojej postaci (40 nowych nagrań, po jednym na postać, własnym głosem, bez radia) oraz normalny frag i nagroda.

## Nowości w 1.15

**Nowe układy 11 map klasycznych: wąsko, z drzwiami i schodami.** Poprzednie układy miały za szerokie przejścia i za dużo długich prostych, przez co nie czuło się charakteru map. Przepisałem wszystkie 11 geometrii od zera według opisów miejsc, tras, schodów, drzwi i klasycznych pozycji AWP oraz smoków (które przejścia da się w całości zasłonić dymem). Mapy mają teraz 50 × 58–64 pól po 2 m (100 m na 116–128 m), korytarze po 2–4 pola (4–8 m), drzwi, zakręty i garby schodów (rampa w górę, płaski odcinek, rampa w dół) zamiast szerokich placów. Mierzone na układach: pola w szerokich przejściach (≥ 10 m) z ok. 80% spadły do 40–50%, wąskie (≤ 6 m) wzrosły z kilku do 43–60%, długie proste (≥ 36 m) z ok. 80% do 36–70% (zostały tam, gdzie są w oryginałach: Long A, Cobblestone, Overpass, Vertigo). Nuke znów ma A na piętrze nad B (rampy z Hut i Squeaky oraz od strony CT, B pod spodem od Radia, Maina i Secretu); Vertigo ma piętro +3 m z trzema długimi rampami; Ancient obwarzanek. Wszystko przechodzi te same sprawdzenia co wcześniej (osiągalność, Jaśni szybciej na oba bombsite'y, spawny się nie widzą, wolny środek bombsite'u). To nadal przybliżenie według opisów, nie kopia map Valve (pliki map nie były używane). Narzędzie do podglądu i pomiarów: `python3 tools/podglad.py all`.

**Wskaźnik „mam bombę” (jak w CS).** Gdy niesiesz bombę, w HUD jest ikona C4 z pulsującą ramką i podpisem „BOMBA”, a w rundzie z napisem „podłóż: 5”; na radarze twój znacznik ma pulsującą pomarańczową obwódkę.

**Okrzyki o bombie, każda postać po swojemu (240 nowych nagrań).** Postać mówi, gdy podnosi leżącą bombę, gdy ją wyrzuca (G) i gdy ginie z bombą: po okrzyku śmierci dodaje, że bomba leży, żeby koledzy wiedzieli, gdzie jej szukać.

**Okrzyki bomby jako radio.** „Widzę bombę” i pozostałe okrzyki o bombie słyszy cała drużyna tak samo głośno, niezależnie od odległości i ścian, głosem postaci lekko przepuszczonym przez filtr radiowy (pasmo telefoniczne, delikatne przesterowanie, szum i trzask nadawania). Przeciwnik ich nie słyszy.

**Kamera po śmierci sama wybiera kolegę.** Po twojej śmierci kamera idzie za tym, kto jest teraz najbardziej w grze: podkłada albo rozbraja bombę, walczy, a w drugiej kolejności za kimś, kto zaraz zawalczy (wróg w polu ostrzału albo tuż za rogiem i kolega idzie w jego stronę), więc przełącza się zanim padnie pierwszy strzał. Min. 2,5 s przy jednej osobie, żeby kamera nie skakała. Kliknięcie (dotknięcie) przełącza ręcznie na następnego i wyłącza automat; po ostatnim koledze kolejne kliknięcie wraca do automatu. W HUD widać „Kamera automatyczna: Imię - walczy”.

## Nowości w 1.14

**Gra sieciowa (etap 1).** W menu klawisz **N**. Można utworzyć grę (kod hosta, F2) albo dołączyć do cudzej (adres serwera + kod zaproszenia). Poczekalnia z podziałem na drużyny Ciemni i Jaśni (do 10 na stronę), wybór mapy i trybu przez gospodarza, potem deathmatch drużynowy do 50 fragmentów albo 10 minut. Ogień przyjazny działa jak w grze offline (zabicie swojego to −1 fragment). Tabela wyników pod Tab z pingiem.

**Serwer** (`serwer/`, czysty C) jest osobnym programem: słucha tylko na `127.0.0.1` za Apache (wss, twój certyfikat TLS), liczy trafienia, obrażenia i odrodzenia, sprawdza ruch graczy tym samym kodem kolizji co gra (`kolizje.h`) i ma limity połączeń, blokadę po złych kodach i testy (`serwer/testy`). Instrukcja uruchomienia, konfiguracja Apache, kontener/systemd i izolacja od reszty domu: [docs/serwer.md](docs/serwer.md). W repozytorium nie ma żadnej domeny ani kodów.

**Wołanie o bombie (Jaśni: boty i gracz).** Gdy Jasny (bot albo grający człowiek, automatycznie) zobaczy nosiciela bomby albo leżącą bombę, woła „widzę bombę” swoim głosem (40 postaci, każda w swoim stylu). Gdy bomba jest tuż przy bombsite lub na prostej drodze do niego i ma do niego mniej niż połowę drogi od spawnu Ciemnych, głos dodaje „na A” albo „na B”, a boty rotują właśnie na ten bombsite (także pilnujący drugiego). Limit 30 sekund liczy się dla całej drużyny naraz, więc nikt tego nie powtarza w kółko. Leżącą bombę ogłasza się tylko raz, do czasu aż ktoś ją podniesie i upuści; niesioną przy każdym zobaczeniu, ale nie częściej niż co 30 s. Po okrzyku wolni Jasni boty (poza pilnującymi bombsite'u) rotują na bombsite najbliższy bombie; kto akurat walczy lub pomaga koledze, zmienia miejsce dopiero po walce, żeby nie dać się zabić w plecy. Od 1.15 okrzyk idzie przez radio (słyszy go cała drużyna tak samo).

**Przebieg meczu pod Tab (jak w CS:GO).** Pod tabelą wyników jest oś rund: dwa rzędy (Jaśni, Ciemni), a w rzędzie zwycięzcy ikona sposobu wygrania: wybuch bomby, rozbrojenie, eliminacja albo koniec czasu. Pod spodem ikona MVP każdej rundy (popiersie postaci w ramce w kolorze drużyny). Widać przerwę między połowami, trwającą rundę, ile rund rozegrano i zostało oraz ile wygranych brakuje każdej stronie. Ten sam przebieg jest na ekranie końca meczu.

**Obserwowanie po śmierci:** widok nie przeskakuje już do następnego gracza w trakcie jego ostatnich słów, tylko czeka, aż skończy się jego głos śmierci (nie dłużej niż 9 s).

**Ograniczenia:** w sieci nie ma jeszcze bomby i rund ani botów wypełniających puste miejsca; Android bez trybu sieciowego; połączenie wss przez WinHTTP nie było jeszcze sprawdzone na prawdziwym Windowsie.

**Podpis programu.** `tools/podpisz.sh` podpisuje exe lokalnie, certyfikatem *podpisywania kodu* (Authenticode, plik .pfx). Zwykły certyfikat TLS (np. z No-IP do domeny) do tego się nie nadaje i ostrzeżenia Windows 11 nie usunie. Klucz prywatny zostaje u właściciela.

## Nowości w 1.13.1

**Tryb klasyczny ma duże mapy o układach z prawdziwych map CS.** Siatka map nie jest już stała: tryb szybki zostaje 32 × 38 pól, a mapy klasyczne mają od 56 × 64 do 60 × 70 pól po 2 m, czyli 112–120 m na 128–140 m (od 1.15: 50 × 58–64). Radar, miniatury w menu, kamera menu, niebo i otoczenie skalują się do rozmiaru mapy.

Układy 1.13 (20 uproszczonych, zrobionych z pamięci) zastąpiło 11 nowych, rozpisanych od zera według topologii map: Mirage, Dust II, Inferno, Nuke, Cobblestone, Santorini (de_santorini, w CS2 Thera), Cache, Vertigo, Ancient, Anubis i Overpass. Trzymają się układu dróg tych map: skąd idzie się na A i na B, długie i krótkie wejścia, tunele, środek z oknem lub drzwiami, rampy i schody, wysokości, dwa piętra w Nuke (A nad B), obwarzanek w Ancient, most nad kanałem w Anubis, spawny i wejścia na bombsite'y. Każdy układ przechodzi sprawdzenie: wszystko osiągalne, Jaśni dochodzą na oba bombsite'y szybciej niż Ciemni, spawny się nie widzą.

**To przybliżenie, nie kopia.** Nie miałem plików ani radarów tych map, tylko opisy miejsc i tras, więc współrzędne, kąty i proporcje ustawiłem sam na siatce 2 m. Układ dróg i wysokości są wzorowane na oryginałach, ale metry się nie zgadzają, a część szczegółów (nazwane skrzynki, kąty ścian, ukośne korytarze) jest uproszczona do prostokątów. Strona lewa/prawa może być odbita względem radaru. Nic z gier Valve nie zostało skopiowane.

Każda z 40 map postaci (poza Rezydencją, która ma własny układ Dom) dostała losowo jedną z tych geometrii (losowanie jest stałe, ziarno 2137, każdy układ ma 3–4 mapy). Wygląd, motyw i przedmioty mapy zostają jej własne, zmienia się tylko geometria:

| Geometria | Mapy |
|---|---|
| Mirage | Przychodnia, Dachy kamienic, Serwerownia, Korty tenisowe |
| Dust II | Rynek w Brudnowie, Wypadek na drodze, Kopalnia, Plac budowy |
| Inferno | Bazylika, Rozdzielnia, Open space, Zbrojownia |
| Nuke | Ogrody pałacowe, Rynek miejski, Sąd |
| Cobblestone | Cyrk, Piekarnia, Pasieka, Dojo |
| Santorini | Komisariat, Sortownia pocztowa, Klasztor, Osiedle |
| Cache | Baza wojskowa, Gospodarstwo, Dzielnica neonów, Bar z kebabem |
| Vertigo | Zamek królewski, Kuchnia restauracji, Kuźnia |
| Ancient | Remiza strażacka, Lotnisko, Warsztat samochodowy |
| Anubis | Katedra, Las, Kamienica w remoncie |
| Overpass | Szpital, Baza księżycowa, Wioska Mikołaja |
| Dom | Rezydencja |

## Nowości w 1.13

**Dwa tryby gry**, wybierane w menu klawiszem 1 lub 2 (albo myszą):

- **Tryb szybki** – dotychczasowe 40 płaskich map, bez zmian.
- **Tryb klasyczny** – 40 map z piętrami, w wyglądzie map poszczególnych postaci. Układy dróg: w 1.13 własne, uproszczone wersje 20 popularnych map z CS, od 1.13.1 duże mapy o 11 geometriach wzorowanych na prawdziwych (patrz wyżej).

**Silnik ma teraz poziomy:** schody, podwyższenia, pomosty, mosty i dwa piętra jedno nad drugim (w układzie Nuke bombsite A jest nad B). Strzały, wzrok, granaty, dym, przedmioty, upuszczona broń i boty uwzględniają wysokość, a stropy zatrzymują kule. Na radarze wyżej położone miejsca są jaśniejsze, a pomosty niebieskie. Przy wyborze mapy widać, na jakim układzie się wzoruje.

## Nowości w 1.12.1

**Przedmioty do walki wręcz da się rozpoznać.** Ponad 60 rzeczy dostało własne modele zamiast tego samego kształtu w innym kolorze: kadzielnica, kropidło, berło, wachlarz, latarka, lizak, gaśnica, defibrylator, tasak, kielnia, miernik, waga, tort, gumowy kurczak, klawiatura, laptop i inne. Księgi mają grzbiet, kartki i zakładkę. Obrażenia liczą się jak dotąd.

- **Pezet** ma nowy zestaw: pierdząca poduszka, przepychacz do kibla, luneta snajperska, puchar „Szef roku” i gilotyna do papieru.
- **Tede** to teraz domowy majsterkowicz-elektryk: nowy strój i gest, nowe kwestie, anemometr, bańka oleju, lutownica, oscyloskop i panel fotowoltaiczny. Zamiast studia nagrań ma mapę **Domowa elektrownia** (ten sam układ) z falownikiem do podłożenia i szczypcami izolowanymi do rozbrajania.
- **Prostytutka** ma strój roboczy (gorset, spódniczka mini, kabaretki, kozaki na platformie, futerko), nowe, bardziej rubaszne kwestie i boa z piór zamiast parasolki.

## Nowości w 1.12

**Widać, skąd dostałeś.** Przy celowniku pojawia się czerwony łuk z grotem po stronie, z której przyszło obrażenie — jak w CS.

- Góra łuku to przód, dół to plecy, boki to lewo i prawo.
- Łuk obraca się razem z Tobą: obróć się tak, żeby grot był u góry, i patrzysz w miejsce, z którego strzelano (flick).
- Pokazuje miejsce, z którego padł cios. Nie śledzi przeciwnika, który potem odszedł.
- Kilku napastników naraz to kilka łuków (do 4). Mocniejsze trafienie to grubszy łuk. Znika po niecałych 2 s.
- Działa dla kul, granatów, rzucanych przedmiotów, ciosów i wybuchu bomby, także gdy trafi Cię ktoś ze swoich.
- Czerwony błysk całego ekranu jest teraz słabszy, żeby łuk było dobrze widać.

## Nowości w 1.11

**Dźwięk przestrzenny — graj w słuchawkach.** Gra miksuje teraz w stereo i słychać, skąd dochodzą kroki, strzały, okrzyki, krzyki bólu i śmierci, ciosy, przeładowania, rzuty, granaty, kody przy bombie, pikanie i wybuch.

- **Lewo i prawo:** do dalszego ucha dźwięk dociera chwilę później, ciszej i bez wysokich tonów.
- **Przód i tył:** to, co przed Tobą, brzmi jaśniej; to, co za plecami, głucho. To trudniej rozróżnić niż strony — lekki ruch myszą od razu rozstrzyga, bo kierunek zmienia się na bieżąco.
- **Za ścianą:** jak dotąd o 33% ciszej, a teraz także przytłumione.
- **Z daleka:** ciszej i z mniejszą ilością wysokich tonów.
- Własne kroki i strzały, muzyka, głos z nieba, podziękowania i dźwięki interfejsu brzmią po równo w obu uszach.
- Wybuch granatu, błysk, syk dymu i odbicia nie są już słyszane tak samo z każdego miejsca: cichną z odległością.

Dźwięk jest przygotowany pod słuchawki. W Windows wyłącz dodatkowe efekty przestrzenne (np. Windows Sonic), żeby nie nakładały się na te z gry. Nie jest to pełny pomiar głowy (HRTF), a wysokość źródła (wyżej, niżej) nie jest oddawana.

Poza dźwiękiem:

- **Podziękowanie za pomstę** czeka, aż ucichną inne głosy, melodie i strzały (najwcześniej po 1,2 s). Pod koniec rundy melodia po rundzie rusza dopiero po nim. Gdy cisza nie nadejdzie przez 12 s, zostaje sam napis.
- **Przedmioty do rzucania** nigdy nie leżą jeden na drugim. Gdy coś trzymasz i podnosisz inny przedmiot, stary odkładasz za siebie, a nie w miejsce podniesionego.
- **Zestaw do rozbrajania** (niebieski krąg) ma krąg tylko dla Jasnego, który może go wziąć. Pozostałym E mówi, co to jest i dlaczego nie można.

## Nowości w 1.10.1

- **Asysty jak w CS:** przy zabójstwie widać „zabójca + asystent”. Asystę ma ten, kto zadał ofierze co najmniej 41 obrażeń, a gdy nikt taki nie był — ten, kto ją oślepił.
- **Podziękowanie za pomstę:** gdy przeciwnik Cię zabije, a w ciągu 5 s ktoś z Twojej drużyny załatwi właśnie jego i należy Ci się za to asysta, dziękujesz koledze głosem w stylu swojego zawodu. Słyszy to tylko Twoja drużyna. Boty robią tak samo.
- **Głos z nieba:** „Bomba została podłożona” i „Bomba została rozbrojona” niskim głosem z pogłosem. Słyszą wszyscy, także przy wyłączonych okrzykach (F6).
- **Ostatnie 10 sekund** (gdy grasz po Ciemnej stronie i bomby jeszcze nie podłożono): muzyka przyspiesza, dochodzi narastające bicie serca, tykanie i werbel, a na zero uderzenie. F5 wyłącza to razem z muzyką.
- **Punkt meczowy:** gdy któraś drużyna jest o jedną rundę od wygranej, w pierwszej sekundzie nowej rundy słychać mocny akcent w stylu mapy.
- **Lista wypowiedzi:** zdania postaci nie nadpisują się, tylko układają w listę do 7 linii (po 12 s), z imieniem w kolorze drużyny.

## Nowości w 1.10

- **Broń zawodowa zamiast noża motylkowego:** każda postać ma 5 przedmiotów typowych dla swojego zawodu (np. Król: miecz koronacyjny, Kucharz: tasak, Sędzia: młotek). Na początku każdej rundy każdy losuje jeden; nazwa pojawia się w komunikacie o rundzie.
- **Obrażenia:** takie jak dawnego noża (cięcie 40, mocny cios 65, w plecy 90 i 180) razy −20%, −10%, 0, +10% albo +20%, zależnie od ostrości i wagi przedmiotu. W każdym zawodzie jest po jednym przedmiocie z każdym mnożnikiem, więc żaden zawód nie ma przewagi.
- **Atak barkiem:** atakujący ląduje tuż przy trafionym, leży o jedną trzecią krócej niż on i od razu może go kopać (wcześniej wstawał za daleko).
- **Wyjęcie przedmiotu (6)** pokazuje jego statystyki, tak jak przy podniesieniu.
- Przedmiot widać w dłoni i u botów przy biodrze. Bot, który przeładowuje i ma wroga tuż przed sobą, uderza swoim przedmiotem. W tabeli zabójstw jest jego nazwa.
- **Klawisz 4:** po granatach, jako ostatni, wybiera przedmiot do rzucania (klawisz 6 działa jak dotąd).
- **Przedmioty do rzucania na mapie:** najwyżej 14 na rundę (przeniesione w rękach z poprzedniej rundy też się liczą), w losowych miejscach, innych niż przed chwilą, i nie odnawiają się w trakcie rundy. Leżą parami: tyle samo drogi od startu Jasnych i Ciemnych.

## Nowości w 1.9

- **Celność w ruchu jak w CS:** w biegu i w skoku kule rozlatują się mocno (karabiny i AWP najbardziej, pistolety i SMG mniej), przy cichym chodzie umiarkowanie. Poniżej ok. 34% prędkości biegu i w kucki strzela się jak stojąc; po puszczeniu klawiszy celność wraca po ok. 0,2 s, po skoku chwilę dłużej. Boty mają podobną karę. Celownik się nie zmienia.
- **Walka wręcz pod E:** popchnięcie (przy kimś w zasięgu ręki), atak barkiem (w biegu na kogoś, do ok. 3,4 m; atakujący też upada i wstaje), kopanie leżącego (najwyżej raz na sekundę). Każdy cios zadaje 10–20 obrażeń, a uderzenie o ścianę lub inną przeszkodę dokłada kolejne 10–20. Działa na przeciwników i swoich, pancerz nie chroni.
- **Listy drużyn:** po lewej Twoja drużyna (twarz, imię, zdrowie, kamizelka i hełm, broń, granaty, zestaw, bomba, przedmiot), po prawej przeciwnicy (tylko żyje / nie żyje). Przy każdym buźki tych, których załatwił w tej rundzie (czerwone tło: swój). Na razie tylko w wersji na Windows.
- **Rany w miejscu trafienia:** widać je na ciele tam, gdzie weszła kula, nóż, przedmiot, odłamek czy cios (uderzenia tępe jako siniaki, kula przechodząca na wylot także z drugiej strony). Im większe obrażenia, tym większa rana. Twarz krwawi jak na miniaturce.
- **Postacie:** Thomas Blacksmither jako despotyczny członek zarządu, Pezet jako szyderczy kierownik, Stefan jako tester od żartów o papieżu i kebaba, Michael Goat jako wspierający szef od podwyżek. Nowe okrzyki, krzyki bólu, pożegnania i gesty.

## Poprawki w 1.8.3

- **Płynne ruchy botów:** rozpędzają się i hamują, obracają się łagodnie (w walce szybko, strzelają dopiero po obróceniu), idą prosto zamiast zygzakiem po siatce i dłużej trzymają jeden kąt.
- **Nawyki z CS:** w walce stają i strzelają seriami, a między seriami robią krok w bok (z bliska z pistoletem, SMG i strzelbą ruszają się więcej). Na odgłos podchodzą po cichu. Gdy przeciwnik zniknie za rogiem, chwilę celują w to miejsce.
- **Rotacja obrońców:** gdy na ich bombsite jest cicho, a na drugim słychać walkę i widać przeciwników na radarze, przechodzą tam.
- **Dymy:** obrońcy kupują granat dymny i zasłaniają nim wejście. Przed dymem bot w ok. 33% przypadków ryzykuje przejście, a poza tym czeka albo (atakujący) szuka innej drogi.
- **Pomoc koledze:** wolny bot blisko strzelaniny zwykle idzie pomóc (ok. 2 na 3 razy), a czasem się chowa. Pilnujący bomby zostają.
- **Rzuty jak w CS** (przedmioty i granaty, po puszczeniu): lewy przycisk – mocny, ok. 2× dalej niż dotąd; prawy – słaby; oba naraz – średni. Boty rzucają przedmiotami z odległości do 20 m.
- **Przedmiot do rzucania** zostaje na następną rundę, jeśli przeżyjesz (znika po zmianie stron i w nowym meczu).
- **Sufit blokuje:** na zamkniętych mapach nie da się wyskoczyć ponad niego, a granaty i przedmioty się od niego odbijają.

## Poprawki w 1.8.2

- **Strzały przy przeszkodach:** kula zatrzymuje się tylko na tym, co naprawdę narysowane. Można strzelać pod blatem, między kratami, nad maską auta, obok kolumny. Boty też tak celują i strzelają. Chodzenie i rzucanie przedmiotami liczy przeszkody po staremu.
- **Nowe wyglądy:** Thomas Blacksmither (czarna broda, ciemny garnitur, krwisty krawat) i Pezet (krótkie ciemne włosy, krótka broda i wąsy, czarna koszulka z karabinem snajperskim w celowniku).

## Poprawki w 1.8.1

- **Płynna kamera po śmierci:** obraz za plecami kolegi obraca się łagodnie (bez skoków razem z botem), trzyma się z dala od ścian i nie wchodzi w postacie. Gdy oglądany padnie, widok zostaje przy nim 1 s i dopiero przechodzi dalej (klik: od razu).
- **Zestaw do rozbrajania wypada** po śmierci i leży w okolicy ciała. Podnosi go tylko Jasny, który nie ma własnego (sam, przechodząc po nim, albo pod E).

## Nowości w 1.8

- **Wyrzucanie broni (G):** broń (albo jeden granat) trzymana w ręce leci lekko do przodu, z amunicją, jaką miała. Noża nie da się wyrzucić. Można ją od razu podnieść pod E.
- **Podnoszenie broni:** gdy w danym miejscu nic nie masz (karabin albo pistolet), wystarczy na broń nadepnąć. Pod E bierzesz leżącą broń zawsze; jeśli miejsce jest zajęte, Twoja stara leci do przodu. Własna wyrzucona broń nie wraca sama, dopóki się od niej nie odsuniesz.
- **Łup po poległym:** zostaje jedna najmocniejsza broń (karabin, a gdy go nie ma, pistolet), granaty z kieszeni i przedmiot do rzucania. Leżą osobno wokół ciała. Boty bez karabinu też go podnoszą. Leżąca broń znika z początkiem rundy.
- **Oglądanie broni** przeniesione z G na **H**.
- **Obrażenia od przedmiotów: 1–99.** Każdy ze 160 przedmiotów ma własną wartość, oszacowaną ręcznie według tego, jak jest niebezpieczny (poduszka 1, butla gazowa 99). Leżenie po trafieniu trwa dłużej po mocniejszym uderzeniu.
- **Pochwała za trafienie:** gdy trafisz przeciwnika przedmiotem, słychać fanfarę z brawami (większą przy nokaucie albo od 60 obrażeń), a nad celownikiem na ok. 2 s pojawia się małe okienko z przedmiotem i liczbą obrażeń. Za trafienie kolegi nie ma pochwały.
- **Kto Cię załatwił:** po śmierci z czyjejś ręki przez 3 s widzisz na środku ekranu tę postać, jak z Ciebie szydzi (cztery różne gesty), z nazwą i bronią.

## Nowości w 1.7

- **Przedmioty zawodu na mapie:** każda z 40 map ma 4 swoje rzeczy (np. w lesie siekiera, szyszka, pieniek i piła; w bazylice mszał, świecznik, kielich i poduszka). W każdej rundzie 14 sztuk leży w losowych miejscach.
- **Podnoszenie** pod E: sięgnięcie ręką i okienko z obracającym się przedmiotem, nazwą i siłą trafienia.
- **Rzucanie:** trzymaj i puść lewy przycisk (daleko) albo prawy (lekko). Przedmiot leci łukiem i po upadku można go znów podnieść.
- **Trafienie** zabiera 1–20 zdrowia: `1 + 2 × waga w kg + 4,5 × ostrość (0–3)`, najwyżej 20. Kamizelka nie pomaga. Trafiony kolega też obrywa.
- **Upadek:** każde trafienie przewraca. Siedem rodzajów (na plecy, na twarz, na lewy i prawy bok, piruet, na kolana, salto), losowanych. Potem postać wstaje; razem trwa to ok. 1,8–3,5 s. W tym czasie nie może się ruszać, strzelać, podkładać ani rozbrajać, ale można ją ranić.
- **Boty** obu drużyn też zbierają przedmioty i rzucają nimi w przeciwników.
- **Krzyk bólu:** trafiona przedmiotem postać (jeśli przeżyje) krzyczy coś ze swojego zawodu, z napisem na ekranie. Każda z 40 postaci ma 5 krzyków, losowanych bez powtórki pod rząd. Słychać je jak okrzyki: ciszej z odległością i za ścianą. F6 wyłącza także je. Głosy syntetyczne (Piper, te same trzy modele co okrzyki).
- **Odgłosy śmierci:** gdy zdrowie spada do zera (z dowolnej przyczyny), postać żegna się albo żałuje czegoś ze swojego zawodu, jęczy lub wyje z bólu. Każda ma 4 zdania, jęk i wycie, losowane bez powtórki pod rząd. Jęk i wycie są wygenerowane w kodzie, w wysokości głosu postaci. Zasady słyszalności i F6 jak przy krzykach; własną śmierć słychać zawsze w pełni. Naraz brzmi najwyżej 6 takich głosów.
- **Muzyka startu rundy:** gra przez całe 10 s odliczania, w tonacji i brzmieniu muzyki mapy, narasta, a w chwili startu daje mocny akcent (talerz, kocioł, akord).
- **Melodie po rundzie:** po wygranej jedna z 10 wesołych (m.in. marsz weselny, „Sto lat”, „Oda do radości”, kankan), po przegranej jedna z 10 smutnych (m.in. marsz żałobny, „Taps”, „Greensleeves”, smutny puzon), losowane bez powtórki pod rząd. Gdy Twoja drużyna wygra, a Ty jesteś MVP rundy, gra własny „Hymn mistrza”. Nazwę melodii widać pod wynikiem rundy. Użyte cudze melodie są z domeny publicznej, aranżacje powstają w kodzie. F5 wyłącza je razem z muzyką.
- **Znaczniki nad kolegami:** nad niosącym bombę (Ciemni) wisi bomba z danej mapy, nad Jasnym z zestawem do rozbrajania wisi ten zestaw, nad pozostałymi zielony trójkąt. Widać je przez mury, tylko dla własnej drużyny.
- **Napisy:** to, co ktoś powiedział, zostaje na ekranie jeszcze 5 s po ucichnięciu głosu. Nowy napis zastępuje stary od razu.
- **Cztery poziomy trudności:** dziecko (F1, bardzo łatwy), łatwy (F2), normalny (F3, domyślny; dawny łatwy) i trudny (F4; dawny normalny). Dawnego trudnego już nie ma. Poziom działa tak samo na boty obu drużyn.
- **Okrzyk na żądanie (E):** gdy nie ma czego podnieść ani rozbrajać czy podkładać, E wywołuje okrzyk Twojej postaci (jeden z jej 10, z napisem). Naraz brzmi tylko jeden, a po jego zakończeniu jest 5 s przerwy (odliczanie widać na ekranie); przerwany okrzyk też ją uruchamia. Twoja postać nie odzywa się już sama, boty krzyczą losowo jak dotąd.
- **Oglądanie broni (G), jak w CS:** ruch zależy od broni. Glock: oba boki i uchylenie zamka; USP, P228, Five-SeveN, MP5, TMP, UMP45, M4A1, Famas, G3SG1, SG550: sprawdzenie magazynka; Desert Eagle i MAC-10: młynki; Beretty: obroty obu; strzelby: spód i pompka; AK-47 i Galil: oba boki i suwadło; AWP i Scout: luneta i zamek; SG552 i AUG: rzut oka przez lunetę; P90 i M249: własne ruchy; granaty: podrzut; nóż: jak pod F. Strzał, przeładowanie, luneta lub zmiana broni przerywają oglądanie.

## Nowości w 1.6

- **Okrzyki bojowe:** każda z 40 postaci ma 10 własnych docinków pasujących do zawodu, po polsku, z napisem na ekranie. Odzywa się tylko żywa postać (gdy zginie w pół zdania, milknie): czasem sama z siebie, czasem po eliminacji przeciwnika (od 1.7 dotyczy to tylko botów, swoją postacią krzyczysz pod E).
- Głosy są **syntetyczne** (neuronowy syntezator [Piper](https://github.com/OHF-Voice/piper1-gpl), użyty tylko do przygotowania nagrań). Bazują na trzech polskich modelach: darkman, mc_speech i gosia; postacie różnią się wysokością, tempem i efektem. Nie naśladują żadnych znanych osób.
- **Muzyka w tle**, inna na każdej mapie, z odgłosami otoczenia.
- **Własny odgłos strzału** dla każdej z 24 broni palnych (wygenerowany w kodzie, nie z nagrań).
- **Odrzut jak w CS:** każdy karabin i pistolet maszynowy ma stały wzór serii (np. AK-47: w górę, w lewo, mocno w prawo i znów w lewo). Kule lecą nad celownikiem, a widok podnosi się o połowę tej drogi; ściągaj mysz w przeciwną stronę. Po puszczeniu spustu celownik sam wraca. Pistolety, strzelby i snajperki podskakują po każdym strzale.
- **Crouch jump jak w CS:** skocz i w locie wciśnij Ctrl (albo C). Nogi się podkurczają i wskoczysz na przedmioty do ok. 1,45 m (sam skok: do 1,15 m). Skok z pełnych kucek nic nie daje. Wysokość skoku jest taka sama przy każdym odświeżaniu ekranu.
- **Żywa miniatura:** każda z 40 postaci ma gest swojego zawodu (papież błogosławi, kowal kuje, programista pisze na laptopie).
- **Poziomy zranienia na miniaturze:** 76–100 zdrowia bez zmian; 51–75 lekko ranny (zadrapania, wolniejszy gest, grymas); 26–50 ranny (krew, dłoń na barku, ciężki oddech); 1–25 ciężko ranny (dużo krwi, podbite oko, chwieje się, pulsująca ramka). Każde trafienie szarpie postacią.
- **Ślady po kulach** na ścianach, podłodze, suficie i przedmiotach, także po pudłach botów. Znikają na początku rundy.
- **Tabela wyników (Tab)** ze statystykami jak w CS2, posortowana po obrażeniach.
- **Zakupy pod cyframi jak w CS:GO**, bez kupowania amunicji.
- **Odgłos rozpoczęcia rozbrajania** (słychać każde podejście, także udawane).
- **Kroki** kolegów i przeciwników: inne podłoże i pogłos na każdej mapie. Cichy chód (Shift) i kucanie są niesłyszalne; **skok i lądowanie słychać zawsze**. Boty słyszą to na tych samych zasadach (do 12 m, za ścianą do 8 m).
- Ta sama zasada (ciszej z odległością, za ścianą o 33% słabiej) dotyczy wszystkich dźwięków od postaci: kroków, okrzyków, strzałów, rozbrajania i klikania kodu bomby. Zasięgi wzorowane na CS: kroki i pozostałe odgłosy do ok. 21 m (ok. 1100 jednostek CS), strzały słychać na całej mapie. Napis okrzyku pojawia się tylko wtedy, gdy go słychać.
- Luneta pod prawym przyciskiem myszy ma nowy wygląd: podziałka, obręcz i opis powiększenia.
- Podłożona bomba ma diodę na antence, która błyska razem z pikaniem: wolno na początku, coraz szybciej przed wybuchem, z czerwoną poświatą widoczną z okolicy. Po rozbrojeniu świeci na zielono.
- F5 włącza i wyłącza muzykę, F6 okrzyki.

![Miniatura: zdrowy, lekko ranny, ranny, ciężko ranny](docs/miniatury.png)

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
| Lewy przycisk myszy | strzał / szybki cios bronią zawodową / daleki rzut granatem (po puszczeniu) / podkładanie bomby |
| Prawy przycisk myszy | luneta (Scout, AWP, G3SG1, SG550: dwa powiększenia; SG552, AUG: jedno) / mocny cios bronią zawodową / krótki rzut granatem (po puszczeniu) |
| 1 / 2 / 3 / 4 / 5 | broń główna / pistolet / broń zawodowa / granaty, a na końcu przedmiot do rzucania / bomba |
| E (przytrzymaj) | podkładanie / rozbrajanie |
| G (z bombą w ręce) | upuszczenie bomby |
| G (z bronią albo granatem w ręce) | wyrzucenie do przodu |
| E (przy broni lub przedmiocie) | podniesienie albo zamiana na leżący |
| E (przy innej postaci) | popchnięcie; w biegu w jej stronę atak barkiem; leżącego kopniak. Patrząc w dół na leżący przedmiot: podniesienie |
| E (gdy nie ma nikogo ani czego podnieść) | okrzyk Twojej postaci, potem 5 s przerwy |
| H | oglądanie broni |
| Lewy / prawy / oba (z przedmiotem lub granatem) | rzut mocny / słaby / średni (po puszczeniu) |
| G (z przedmiotem w ręce) | odłożenie przedmiotu |
| 6 | wyjęcie przedmiotu z kieszeni (1–5, Q i kółko go chowają) |
| Tab (przytrzymaj) | tabela wyników |
| F | oglądanie broni zawodowej |
| Spacja lub lewy Alt | skok (Ctrl wciśnięty w locie: wyżej) |
| Ctrl lub C | kucanie |
| Shift | cichy chód (bez odgłosu kroków) |
| R | przeładowanie |
| Q / kółko myszy | poprzednia / następna broń |
| F1 / F2 / F3 / F4 (w menu głównym) | poziom trudności: dziecko / łatwy / normalny (domyślny) / trudny |
| [ oraz ] | czułość myszy (od 4 do 80, domyślnie 4) |
| Esc | pauza |
| F11 | pełny ekran |
| F5 | muzyka włączona / wyłączona |
| F6 | okrzyki, krzyki bólu i odgłosy śmierci włączone / wyłączone |

Po śmierci obserwujesz kolegów (klik: następny) i wracasz w kolejnej rundzie.

## Tabela wyników (Tab)

Kolumny jak w CS2: pieniądze (tylko własna drużyna), K (zabicia), D (zgony), A (asysty: 41+ obrażeń w ofiarę lub jej oślepienie), HS% (zabicia w głowę), DMG (obrażenia), ADR (obrażenia na rundę), UD (obrażenia granatami), EF (oślepieni przeciwnicy), MVP. W każdej drużynie na górze jest ten, kto zadał najwięcej obrażeń (potem decydują zabicia i zgony).

## Zakupy i pieniądze

![Menu zakupów](docs/zakupy.png)

| Klawisz | Działanie |
|---|---|
| B | menu zakupów |
| F3 | autozakup |
| F4 | to samo co w poprzedniej rundzie |
| 0, B, Esc | zamknięcie menu |

Cyfry są takie jak w CS:GO: `B`, numer grupy, numer pozycji. Sklep zależy od strony. Kreska to miejsce broni, której w grze nie ma.

| B, potem | Ciemni: 1, 2, 3… | Jaśni: 1, 2, 3… |
|---|---|---|
| 1 Pistolety | Glock, Dual Berettas, P228, –, Desert Eagle | USP, Dual Berettas, P228, Five-SeveN, Desert Eagle |
| 2 Ciężka broń | M3, XM1014, –, M249 | M3, XM1014, –, M249 |
| 3 Pistolety maszynowe | MAC-10, MP5, UMP45, P90 | TMP, MP5, UMP45, P90 |
| 4 Karabiny | Galil, AK-47, Scout, SG552, AWP, G3SG1 | Famas, M4A1, Scout, AUG, AWP, SG550 |
| 5 Wyposażenie | Kamizelka, Kamizelka i hełm | Kamizelka, Kamizelka i hełm, –, zestaw do rozbrajania ($400) |
| 6 Granaty | –, –, błyskowy, HE, dymny | –, –, błyskowy, HE, dymny |

Przykłady: `B 4 2` to AK-47 lub M4A1, `B 4 5` to AWP, `B 5 2` to kamizelka z hełmem, `B 5 4` to zestaw (jaśni).

Amunicji się nie kupuje: nowa broń ma komplet, a na początku każdej rundy zapas się uzupełnia.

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
| Rynek w Brudnowie | Torba w kratę z bazaru | Nóż sprężynowy |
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
| Rezydencja | Falownik | Szczypce izolowane |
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

- **Ciemni:** Biskup, Król, Królowa, Policjant, Strażak, Żołnierz, Żul, Górnik, Elektryk, Rolnik, Listonosz, Sędzia, Zakonnica, Kominiarz, Leśnik, Programista, Thomas Blacksmither, Michael Goat, Pezet, Mechanik.
- **Jaśni:** Papież, Kamil, Pilot, Lekarka, Pielęgniarka, Ratownik, Kucharz, Budowlaniec, Astronautka, Klaun, Prostytutka, Święty Mikołaj, Piekarz, Pszczelarz, Malarz, Karateka, Tenisistka, Tede, Prince, Stefan.

Postacie to uproszczone, rysunkowe figurki malowane w kodzie, nie ze zdjęć. Wzrost i budowa różnią się tylko wyglądem: pole trafień jest u wszystkich takie samo.

## Obrażenia

Z bliska: **bez pancerza / z pancerzem**. Z odległością obrażenia maleją. Kamizelka chroni tułów i brzuch, hełm głowę, nogi nie są chronione. Każdy ma 100 zdrowia. Ogień do swoich jest włączony: broń, przedmioty i granaty ranią kolegów tak samo jak przeciwników, a za zabicie swojego odejmowany jest frag (i nie ma za to pieniędzy). Gdy celujesz w przeciwnika, celownik robi się czerwony; gdy w swojego, zamiast celownika pojawia się znak zakazu. Boty nie strzelają, gdy kolega stoi im na linii strzału.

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

1. Pobierz [Strefa-1.13.1.exe](Strefa-1.13.1.exe) (przycisk „Download raw file”).
2. Uruchom. Instalacja nie jest potrzebna.

Plik nie ma podpisu cyfrowego, więc Windows może pokazać ostrzeżenie „Windows ochronił ten komputer”.

Film demonstracyjny z wersji 1.0 (stary tryb): [docs/demo.mp4](docs/demo.mp4)

## Android

Wiodąca jest wersja na Windows; wersja na Androida powstaje z tego samego kodu i jest odświeżana tylko na żądanie, więc może być starsza.

**Instalacja:** pobierz na telefonie [Strefa-2.14.37.apk](https://github.com/tedeusz/strefa/raw/main/Strefa-2.14.37.apk), otwórz plik i zezwól na instalację z tego źródła. Android lub Play Protect może ostrzec, bo to aplikacja spoza sklepu. Od 1.8 plik jest podpisany stałym kluczem (podpis robię lokalnie, bo sekret na GitHubie go nie ma), więc kolejne wersje z tym samym podpisem instalują się na poprzedniej. **Jeśli masz 1.7 lub starszą, raz ją odinstaluj** (miała klucz jednorazowy). Wymaga Androida 7.0 lub nowszego (procesor ARM), gra w poziomie.

**Sterowanie:**

| Na ekranie | Działanie |
|---|---|
| lewy kciuk (gałka pojawia się pod palcem) | ruch; lekkie wychylenie to cichy chód |
| przeciąganie prawym kciukiem | celowanie (także po przycisku OGIEŃ) |
| OGIEŃ (prawy duży i lewy mały) | strzał; granat leci po puszczeniu |
| LUNETA / MOCNO / LEKKO | prawy przycisk myszy |
| przycisk Głośność+ / Głośność− telefonu | w grze: lewy / prawy przycisk myszy (ogień / luneta, mocne cięcie, lekki rzut); w menu i na pauzie zwykła regulacja dźwięku |
| KRZYK / PODNIEŚ | klawisz E: okrzyk albo podniesienie przedmiotu |
| OGLĄDAJ / ODŁÓŻ / UPUŚĆ | oglądanie broni, odłożenie przedmiotu, upuszczenie bomby |
| WYRZUĆ | wyrzucenie trzymanej broni albo granatu do przodu |
| Przedmiot (pasek na dole) | klawisz 6: wyjęcie przedmiotu; OGIEŃ rzuca mocno, LEKKO lekko |
| SKOK, KUCNIJ | kucnij działa jak przełącznik; dotknięte w locie daje wyższy skok |
| pasek na dole | broń główna, pistolet, nóż, granaty, bomba |
| PODŁÓŻ, ROZBRÓJ (przytrzymaj) | pojawiają się na miejscu |
| SKLEP | zakupy: dotknij grupę, potem przedmiot |
| TABELA, II, „wstecz” w telefonie | wyniki, pauza (tam też czułość celowania, muzyka, okrzyki) |

Sprawdzona na emulatorze (procesor x86), także przyciski głośności; przeze mnie jeszcze nie na prawdziwym telefonie.

**Budowanie:** GitHub Actions ([android.yml](.github/workflows/android.yml)) rusza tylko po wypchnięciu gałęzi `android` (`git push origin HEAD:android`). Buduje APK, klika grę na emulatorze i zapisuje plik, zrzuty i logi na gałęzi `android-build`. Lokalnie: `sh android/buduj.sh` (Android SDK i NDK).

## Kompilacja

Potrzebny jest MinGW-w64. Na Linuksie (Ubuntu: `sudo apt install gcc-mingw-w64-x86-64`):

```sh
./build.sh
```

## Pliki

- `strefa.c` – rozgrywka gracza, grafika, mikser dźwięku
- `winfont.h` – napisy czcionką systemu Windows
- `dzwieki.h` – odgłosy strzałów
- `kroki.h` – kroki, skok i lądowanie
- `muzyka.h` – muzyka map
- `fanfary.h` – muzyka startu rundy i melodie po rundzie
- `przestrzen.h` – dźwięk przestrzenny: z której strony słychać
- `glosy.h` – kto i kiedy mówi, lista wypowiedzi
- `komunikaty.h`, `komunikaty.bin` – podziękowania postaci i głos z nieba (wbudowane w exe)
- `napiecie.h` – ostatnie 10 sekund i akcent na punkt meczowy
- `okrzyki.h`, `okrzyki.bin` – teksty i nagrania okrzyków (wbudowane w exe)
- `bole.h`, `bole.bin` – teksty i nagrania krzyków bólu (wbudowane w exe)
- `zgony.h`, `zgony.bin` – napisy i nagrania odgłosów śmierci (wbudowane w exe)
- `tryb.h` – mecz, rundy, bomba, ekonomia
- `przedmioty.h` – przedmioty map: lista, obrażenia, kształty, upadki
- `rzuty.h` – podnoszenie, rzuty, trafienia i przewracanie
- `lupy.h` – broń i granaty na ziemi: wyrzucanie, podnoszenie, łup po poległym
- `boty.h` – sztuczna inteligencja (ta sama dla obu drużyn, różnią się tylko zadania)
- `bomba.h` – modele bomb, zestawów i okienka z kodem
- `hud.h` – menu i informacje na ekranie
- `postacie.h` – 48 postaci: tekstury i modele
- `bron.h` – AK-47, Glock, ruchy broni zawodowej
- `reka.h` – broń zawodowa: 5 przedmiotów na postać i mnożniki obrażeń
- `arsenal.h` – parametry broni, obrażenia, układ sklepu, modele
- `walka.h` – zakupy i granaty
- `odrzut.h` – wzory odrzutu
- `ogladanie.h` – ruchy oglądania broni
- `slady.h` – ślady po kulach
- `miniatura.h` – gesty i stany zranienia na miniaturze
- `rany.h` – rany w miejscu trafienia
- `wrecz.h` – popchnięcie, atak barkiem i kopniak
- `listy.h` – listy drużyn z boku ekranu
- `wyniki.h` – statystyki meczu
- `mapy.h` – układy map obu trybów
- `poziomy.h` – wysokości: chodzenie po schodach i pomostach, strzały przez piętra, ścieżki botów
- `swiat.h` – tekstury map, przedmioty, niebo i otoczenie, kafelki świata do odrzucania poza kadrem
- `profil.h` – profiler pod F8 i plik `strefa-profil.txt`
- `Strefa-1.13.1.exe` – gotowy program (64-bit)
- `WERSJA` – numer wersji, trafia do nazw plików exe i APK
- `build.sh` – kompilacja
- `Strefa-2.14.37.apk` – gotowa aplikacja na Androida
- `android/` – wszystko tylko dla Androida: dotyk (`dotyk.h`), zamiennik OpenGL (`glshim.h`), dźwięk, czcionka (DejaVu, [licencja](android/CZCIONKA-LICENCJA.txt)), start programu, budowanie i test
- `tools/czcionka.py` – atlas czcionki dla Androida
- `tools/mapgen.py` – generator `mapy.h` (`python3 tools/mapgen.py mapy.h`)
- `tools/klasyk.py`, `tools/klasykgen.py`, `tools/ukladlib.py`, `tools/uklady/` – układy trybu klasycznego (po jednym pliku na geometrię), losowy przydział do map i sprawdzanie
- `tools/okrzyki.py` – generator okrzyków (`python3 tools/okrzyki.py KATALOG_Z_MODELAMI`, wymaga piper-tts, ffmpeg i modeli głosów, których nie ma w repozytorium)
- `tools/bole.py` – generator krzyków bólu (te same wymagania co `okrzyki.py`)
- `tools/zgony.py` – generator odgłosów śmierci (te same wymagania co `okrzyki.py`)
- `tools/komunikaty.py` – generator podziękowań i głosu z nieba (te same wymagania co `okrzyki.py`)
- `docs/` – obrazki i film

## Głosy: źródła

Modele głosów Piper `pl_PL` [darkman i gosia](https://github.com/OHF-Voice/voice-datasets) oraz [mc_speech](https://www.kaggle.com/datasets/czyzi0/the-mc-speech-dataset). Ich karty podają dla nagrań licencję CC0 oraz dotrenowanie z angielskiego głosu `lessac`. Dane `lessac` mają osobne warunki, więc przed wykorzystaniem komercyjnym trzeba to sprawdzić.

## Ograniczenia

- Brak gry sieciowej.
- Z granatów boty rzucają tylko dymne (obrońcy), i nie skaczą.
- Odrzut z wzorami ma tylko gracz; celność botów liczona jest po staremu. Wzory są przybliżeniem kształtów z CS, nie kopią danych gry.
- Za ścianą dźwięk jest cichszy, ale nie zmienia barwy (w CS jest też przytłumiony).
- Statystyki należą do miejsca w drużynie: po zmianie stron przechodzą na nową postać na tym miejscu.
- Dźwięk jest mono: słychać, jak daleko ktoś jest, ale nie z której strony.
- Naraz można mieć jeden przedmiot do rzucania.
- Boty kupują tylko granat dymny (obrońcy). Boty nie wyrzucają broni.
- Drużyny są stałe w obrębie połowy; po zmianie stron wybierasz postać z drugiej drużyny.
- Żeby podłożyć bombę, trzeba ją najpierw wziąć do ręki (5), stanąć na A lub B i trzymać lewy przycisk albo E.
- Balans był mierzony meczami samych botów. Z ludźmi może wyglądać inaczej.
- Obrażenia, ceny i szybkostrzelność pochodzą z odpowiedników w CS:GO. Czasy przeładowania i rozrzut są przybliżone.
- Gra była testowana w wersji linuksowej tego samego kodu; plik `.exe` nie był automatycznie testowany na Windows.
