#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Okrzyki bojowe: teksty, glosy i generator.

Uzycie:  python3 tools/okrzyki.py            (w katalogu gry; tworzy okrzyki.h i okrzyki.bin)
Wymaga:  espeak-ng i ffmpeg.

Glosy sa wymyslone i w calosci syntetyczne: nie nasladuja zadnej prawdziwej osoby.
Kolejnosc postaci musi byc taka jak CHARS w postacie.h.
"""
import os, re, struct, subprocess, sys, tempfile

RATE = 16000

# efekty ffmpeg
FX = {
    '': '',
    'katedra': 'aecho=0.8:0.75:90|180|310:0.45|0.3|0.2',
    'sala': 'aecho=0.8:0.8:45|95:0.35|0.22',
    'radio': 'highpass=f=500,lowpass=f=3200,acrusher=bits=8:mix=0.4',
    'megafon': 'highpass=f=700,lowpass=f=3800,volume=2.2,alimiter=limit=0.9,aecho=0.8:0.6:60:0.2',
    'helm': 'lowpass=f=2600,aecho=0.8:0.9:8|14:0.55|0.4',
    'kopalnia': 'lowpass=f=4000,aecho=0.8:0.8:140|260:0.4|0.25',
    'las': 'aecho=0.8:0.6:220:0.22',
    'kask': 'lowpass=f=3000,aecho=0.8:0.8:5|9:0.4|0.3',
    'cyrk': 'vibrato=f=9:d=0.6',
    'drzenie': 'tremolo=f=6:d=0.35',
    'studio': 'bass=g=7,acompressor=ratio=4,aecho=0.8:0.5:25:0.2',
    'bas': 'bass=g=9,lowpass=f=5000',
    'kosmos': 'highpass=f=350,lowpass=f=3400,aecho=0.8:0.7:35|70:0.4|0.25',
}

# (nazwa, glos espeak, wysokosc 0-99, tempo slow/min, przerwa miedzy slowami, efekt, 10 okrzykow)
CHARS = [
 ('Papież', 'grandpa', 22, 112, 5, 'katedra', [
  'Dziecko, tobie nawet modlitwa nie pomoże.',
  'Przyszedłeś po rozgrzeszenie? Za późno.',
  'Strzelasz tak, że to wymaga cudu.',
  'Odpuszczam ci wiele, ale nie tę celność.',
  'Klękaj, bo i tak zaraz upadniesz.',
  'Twój anioł stróż poszedł na urlop.',
  'Pobłogosławię cię ołowiem, synu.',
  'Taka gra to już ciężki grzech.',
  'Zapiszę cię w księdze przegranych.',
  'Idź w pokoju. Najlepiej do domu.']),
 ('Biskup', 'm7', 28, 135, 2, 'sala', [
  'Przyszła wizytacja, a ty nieprzygotowany!',
  'Moim pastorałem celniej bym trafił.',
  'Za pokutę przegrasz tę rundę.',
  'Owieczko zbłąkana, tędy po lanie.',
  'Na tacę dajesz tyle, ile masz celności.',
  'Z takim okiem to tylko na chór.',
  'Udzielam ci dyspensy od wygrywania.',
  'Marny z ciebie ministrant, jeszcze gorszy strzelec.',
  'Dzwony już biją, i to na ciebie.',
  'Kazanie będzie krótkie: leżysz.']),
 ('Król', 'm3', 30, 138, 2, 'sala', [
  'Klękaj przed koroną, pachołku!',
  'Do lochu z takim strzelcem!',
  'Mój błazen walczy lepiej od ciebie.',
  'Nawet koń królewski cię przechytrzy.',
  'Skazuję cię na przegraną.',
  'Chłopie, wracaj orać pole!',
  'Twoja armia to ty i twój strach.',
  'Nie jesteś godzien mojej amunicji.',
  'Zamek mój, bomba moja, runda moja!',
  'Straż! Wynieść te zwłoki.']),
 ('Królowa', 'f3', 55, 140, 2, 'sala', [
  'Ściąć mu głowę! Zresztą i tak pusta.',
  'Cóż za brak manier i celności.',
  'Nie życzę sobie takich przeciwników.',
  'Kto cię wpuścił na mój dwór?',
  'Moje dwórki strzelają lepiej.',
  'Jesteś nudny jak audiencja w poniedziałek.',
  'Ukłoń się, zanim padniesz.',
  'Ten strój i ta gra. Skandal!',
  'Mój pudel ma więcej sprytu.',
  'Audiencja skończona, żegnam.']),
 ('Policjant', 'm1', 42, 165, 1, 'megafon', [
  'Stój, bo strzelam! I tak strzelam.',
  'Dokumenty! I naukę celowania!',
  'Mandat za żenującą grę.',
  'Ręce do góry, talent zostaw, i tak go nie masz.',
  'Poproszę prawo jazdy na tę broń.',
  'Jesteś aresztowany za pudłowanie.',
  'Dmuchaj w alkomat, bo tak nie da się celować.',
  'Rozejść się, tu nie ma czego oglądać. Zwłaszcza ciebie.',
  'Pałką bym trafił lepiej niż ty.',
  'Spiszę cię i zaraz skreślę.']),
 ('Strażak', 'm4', 40, 170, 1, 'kask', [
  'Pali się! To twoja kariera.',
  'Ugaszę cię jak niedopałek.',
  'Nawet drabina cię nie uratuje.',
  'Gorąco ci? Dopiero zaczynam.',
  'Syrena wyje, bo grasz jak łamaga.',
  'Kot z drzewa walczy dzielniej.',
  'Spaliłeś się, zanim zacząłeś.',
  'Woda, piana i twoje łzy.',
  'Ewakuuj się, póki możesz!',
  'Z ciebie żaden ogień, sam dym.']),
 ('Żołnierz', 'm2', 35, 180, 1, 'radio', [
  'Baczność, ofermo!',
  'W moim plutonie obierałbyś ziemniaki.',
  'Padnij! Sam albo ci pomogę.',
  'Cel namierzony. Cel żałosny.',
  'Rekrut w pierwszy dzień strzela lepiej.',
  'Meldujcie: wróg płacze.',
  'Sto pompek za takie pudło!',
  'Maskowanie słabe, strach widać z daleka.',
  'Odmaszerować do przegranych!',
  'To nie poligon, to twoja klęska.']),
 ('Strażniczka', 'f2', 40, 160, 1, '', [
  'Do celi, i to biegiem!',
  'Spacerniak skończony, kochaniutki.',
  'Nie wyjdziesz stąd za dobre sprawowanie.',
  'Mam klucze, a ty masz pecha.',
  'Widzę cię na każdej kamerze.',
  'Kombinujesz? Marnie ci idzie.',
  'Cisza nocna! Kładź się.',
  'Przeszukanie wykazało brak talentu.',
  'Taki ucieknier to dla mnie nuda.',
  'Dożywocie na ostatnim miejscu.']),
 ('Marynarz', 'm5', 48, 175, 1, '', [
  'Za burtę, szczurze lądowy!',
  'Idziesz na dno jak kotwica.',
  'Masz chorobę morską czy tak już celujesz?',
  'Nakarmię tobą rekiny, choć pewnie wyplują.',
  'Ahoj, ofiaro!',
  'Nie odróżniasz rufy od własnego tyłu.',
  'Szoruj pokład, nie strzelaj.',
  'Twój okręt właśnie tonie.',
  'Mewa ma lepsze oko od ciebie.',
  'Cała naprzód, po twoją klęskę!']),
 ('Pilot', 'm1', 38, 150, 2, 'radio', [
  'Tu kapitan: za chwilę upadniesz.',
  'Zapnij pasy, będzie bolało.',
  'Wieża, mam tu zgubę zamiast przeciwnika.',
  'Twoja gra nie ma prawa wystartować.',
  'Lądujesz twardo i bez podwozia.',
  'Turbulencje? Nie, to ręce ci się trzęsą.',
  'Twój lot właśnie odwołano.',
  'Bez autopilota nawet nie trafisz w niebo.',
  'Mayday, mayday, wróg się rozpłakał.',
  'Dziękujemy za wybranie przegranej.']),
 ('Lekarka', 'f1', 50, 160, 1, '', [
  'Diagnoza: ostry brak celności.',
  'Zapisuję ci długie leżenie.',
  'To będzie bolało tylko ciebie.',
  'Następny pacjent do kostnicy!',
  'Na taką głupotę nie ma recepty.',
  'Masz drżenie rąk i zanik refleksu.',
  'Rokowania fatalne.',
  'Proszę się nie ruszać, celuję.',
  'Zwolnienie z wygrywania wystawione.',
  'Tu już nic nie poradzę, i nie chcę.']),
 ('Pielęgniarka', 'f4', 62, 172, 1, '', [
  'Będzie tylko małe ukłucie.',
  'Zastrzyk z ołowiu, odwróć się.',
  'Pan to już chyba po dyżurze mózgu.',
  'Basen podać, czy dasz radę sam uciec?',
  'Temperatura rośnie, bo się wstydzisz.',
  'Kolejka do porażki, numerek jeden.',
  'Proszę nie krzyczeć, to dopiero początek.',
  'Kroplówka ci nie pomoże na takie pudła.',
  'Cichutko, pacjent zaraz zaśnie.',
  'Odwiedziny skończone!']),
 ('Ratownik', 'm6', 50, 180, 0, 'megafon', [
  'Nie reanimuję takich graczy.',
  'Karetka już jedzie, po ciebie.',
  'Brak pulsu w twojej taktyce.',
  'Uciskam spust, nie klatkę.',
  'Leż, tak ci lepiej wychodzi.',
  'Defibrylator nie obudzi twojego refleksu.',
  'Stan ofiary: żałosny.',
  'Trzymaj się! Albo nie, i tak padniesz.',
  'Pierwsza pomoc? Najpierw druga seria.',
  'Sygnał włączony, zejdź z drogi.']),
 ('Kucharz', 'm3', 55, 175, 1, '', [
  'Posiekam cię jak natkę pietruszki!',
  'Surowy, niedoprawiony i bez smaku.',
  'Wypad z mojej kuchni!',
  'Z ciebie to nawet na bulion za mało.',
  'Przypaliłeś tę akcję na węgiel.',
  'Sanepid by cię zamknął za taką grę.',
  'Dziś w menu: twoja porażka.',
  'Strzelasz jak kluska.',
  'Dosolę ci ołowiem.',
  'Zmywak, i to w tej chwili!']),
 ('Górnik', 'croak', 25, 150, 2, 'kopalnia', [
  'Zakopię cię na tysiąc metrów!',
  'Fedruję takich jak ty od rana.',
  'Ciemno ci? To już na zawsze.',
  'Twój talent to sama hałda.',
  'Szczęść Boże, i do widzenia.',
  'Kilofem bym celniej trafił.',
  'Zjeżdżaj na dół, i to bez windy.',
  'Tąpnęło? Nie, to ty upadłeś.',
  'Miękki jesteś jak węgiel brunatny.',
  'Szychta skończona, chłopie.']),
 ('Budowlaniec', 'm4', 33, 158, 2, '', [
  'Panie, kto panu tak to spartaczył?',
  'Zaleję cię betonem razem z fundamentem.',
  'Krzywo stoisz, krzywo strzelasz.',
  'Cegła ma więcej rozumu.',
  'Fajrant dla ciebie, i to na stałe.',
  'Bez kasku na taką głupotę nie wchodź.',
  'Ta akcja to samowola budowlana.',
  'Poziomicy ci trzeba, i to do głowy.',
  'Rozbiórka rozpoczęta.',
  'Majster mówi: zjeżdżaj.']),
 ('Elektryk', 'm2', 52, 192, 0, 'drzenie', [
  'Zaraz cię uziemię!',
  'Masz zwarcie między uszami.',
  'Napięcie rośnie, a ty już mokry.',
  'Wywaliło ci korki, geniuszu?',
  'Bez prądu i bez sensu ta twoja gra.',
  'Dotknij fazy, będzie ciekawiej.',
  'Twoja taktyka to goły przewód.',
  'Różnicówka cię nie uratuje.',
  'Słaby styk masz z rzeczywistością.',
  'Odłączam cię od zasilania!']),
 ('Rolnik', 'm5', 30, 150, 2, '', [
  'Precz z mojego pola!',
  'Wymłócę cię jak snopek.',
  'Kury ze śmiechu przestały się nieść.',
  'Z ciebie to tylko nawóz.',
  'Krowa celniej macha ogonem.',
  'Żniwa się zaczęły, kłosku.',
  'Strach na wróble ma więcej odwagi.',
  'Widłami cię przerzucę na gnojownik.',
  'Miastowy, wracaj do bloków!',
  'Zaorane i posiane.']),
 ('Listonosz', 'm6', 58, 180, 0, '', [
  'Polecony do ciebie, odbierz kulkę!',
  'Awizo zostawiam na twoim nagrobku.',
  'Przesyłka priorytetowa: porażka.',
  'Pies z trójki gryzie lepiej, niż strzelasz.',
  'Zły adres, tu się nie wygrywa.',
  'Twój talent zaginął na poczcie.',
  'Podpisz tu, że przegrałeś.',
  'Zwrot do nadawcy!',
  'Doręczone prosto w czoło.',
  'Poczekasz w kolejce do respawnu.']),
 ('Sędzia', 'm7', 36, 128, 3, 'sala', [
  'Winny! Wyjątkowo słabej gry.',
  'Wyrok: leżeć do końca rundy.',
  'Sprzeciw oddalony, ciebie też zaraz oddalę.',
  'Dowody wskazują, że nie umiesz celować.',
  'Apelacji nie przewiduję.',
  'Cisza na sali, bo przegrany jęczy.',
  'Skazany na wieczne pudłowanie.',
  'Twoja obrona nie ma obrońcy.',
  'Młotek w dół, ty też.',
  'Rozprawa zakończona.']),
 ('Zakonnica', 'f2', 58, 150, 2, 'katedra', [
  'Linijką po łapach za takie strzelanie!',
  'Do kąta, i to na klęczkach.',
  'Wstyd, mój drogi, wstyd.',
  'Pomodlę się za twoją celność, długo to potrwa.',
  'Taki duży, a taki nieporadny.',
  'Za pyskowanie będzie dodatkowa seria.',
  'W moim klasztorze nie ma miejsca dla gamoni.',
  'Nieszpory będą bez ciebie.',
  'Grzeczniej padaj!',
  'Śluby milczenia ci zalecam.']),
 ('Astronautka', 'f1', 56, 152, 2, 'kosmos', [
  'Houston, widzę zero inteligencji.',
  'Wystrzelę cię na orbitę.',
  'W próżni nikt nie usłyszy twojego płaczu.',
  'Lewitujesz po tej mapie bez celu.',
  'Nawet sonda znalazłaby tu więcej życia.',
  'Czarna dziura to twoja taktyka.',
  'Odliczam: trzy, dwa, już leżysz.',
  'Mały krok dla mnie, duży upadek dla ciebie.',
  'Brak ci tlenu w mózgu.',
  'Koniec misji, kosmiczny śmieciu.']),
 ('Klaun', 'm6', 85, 185, 0, 'cyrk', [
  'Ha ha, i to ma być przeciwnik?',
  'Konkurujesz ze mną o śmieszność? Wygrywasz!',
  'Mam dla ciebie balonik i kulkę.',
  'Trąbka, nos i twoja porażka.',
  'Tort w twarz to przy tym pieszczota.',
  'Cyrk przyjechał, a ty już w nim występujesz.',
  'Uśmiechnij się, zaraz znikasz!',
  'Taki numer, a nikt nie klaszcze.',
  'Potknąłeś się o własny talent?',
  'Przedstawienie skończone, hi hi.']),
 ('Kominiarz', 'm4', 45, 168, 1, '', [
  'Złap się za guzik, nic ci nie pomoże.',
  'Dziś przynoszę ci pecha.',
  'Przeczyszczę tobą komin.',
  'Sadza ma więcej klasy od ciebie.',
  'Widzę z dachu, jak się chowasz.',
  'Czarno widzę twoją przyszłość.',
  'Zatkany jesteś jak stary przewód.',
  'Spadłeś niżej niż popiół.',
  'Szczotą po głowie i do widzenia.',
  'Wylecisz przez komin!']),
 ('Leśnik', 'm5', 36, 142, 3, 'las', [
  'Dzik myśli szybciej od ciebie.',
  'Zetnę cię jak suchą gałąź.',
  'W lesie się nie hałasuje, ofermo.',
  'Wyznaczyłem cię do wycinki.',
  'Zgubiłeś się? Tu cię nikt nie znajdzie.',
  'Pień ma więcej refleksu.',
  'Kornik zrobi więcej szkody niż ty.',
  'Sezon na takich właśnie się zaczął.',
  'Śpij w mchu, miastowy.',
  'Drzewa się z ciebie śmieją.']),
 ('Programista', 'm1', 62, 190, 0, '', [
  'Jesteś bugiem, a ja jestem poprawką.',
  'Błąd czterysta cztery: celność nie znaleziona.',
  'Usuwam cię bez kopii zapasowej.',
  'Twój kod i twoja gra się nie kompilują.',
  'Masz lagi w myśleniu.',
  'U mnie działa, u ciebie leży.',
  'Zrób sobie restart, najlepiej życia w grze.',
  'Skrypt napisałby się z ciebie ze śmiechu.',
  'Przepełnienie bufora porażek!',
  'Commit: wyrzucono przeciwnika.']),
 ('Thomas Blacksmither', 'm3', 24, 145, 2, 'sala', [
  'Przekuję cię na podkowę!',
  'Między młotem a kowadłem, kolego.',
  'Miękki jak rozgrzane żelazo.',
  'Zahartuję cię, aż pękniesz.',
  'Taki złom to tylko na przetop.',
  'Mój miech ma więcej płuc niż ty.',
  'Kuję żelazo, póki ty leżysz.',
  'Tępy jak nieostrzony nóż.',
  'Iskry lecą, a z ciebie nic.',
  'Do pieca z tobą!']),
 ('Prostytutka', 'f5', 52, 160, 1, '', [
  'Nie stać cię nawet na wygraną.',
  'Skarbie, ty to masz pecha do wszystkiego.',
  'Takich nudziarzy to ja omijam.',
  'Słabiutko, misiaczku, słabiutko.',
  'Czas minął, żegnamy.',
  'Z takim celem to idź lepiej spać.',
  'Szybko skończyłeś tę rundę.',
  'Płacz sobie, ja nie pocieszam.',
  'Nie dzwoń więcej, przegrywie.',
  'Buziaczek i kulka na drogę.']),
 ('Święty Mikołaj', 'm3', 32, 132, 3, '', [
  'Ho ho ho, byłeś niegrzeczny!',
  'Dostaniesz rózgę i serię.',
  'Skreślam cię z listy prezentów.',
  'Renifer celuje lepiej kopytem.',
  'Pod choinkę dostaniesz porażkę.',
  'Elfy robią zabawki groźniejsze od ciebie.',
  'Wesołych świąt, pechowcu!',
  'Wrzucę cię do worka z reklamacjami.',
  'Komin za ciasny, głowa za pusta.',
  'W tym roku bez prezentu.']),
 ('Piekarz', 'm5', 52, 165, 1, '', [
  'Zagniotę cię jak ciasto!',
  'Zakalec, nie przeciwnik.',
  'Wstaję o trzeciej, żeby cię rozwałkować.',
  'Czerstwy jak chleb z zeszłego tygodnia.',
  'Do pieca, bułeczko!',
  'Mąka w oczy i po tobie.',
  'Wyrosłeś, ale nie dojrzałeś.',
  'Pączek stawiałby większy opór.',
  'Pokroję cię na kromki.',
  'Świeża porcja porażki, jeszcze ciepła.']),
 ('Pszczelarz', 'm1', 55, 145, 3, 'helm', [
  'Użądlę cię, aż spuchniesz.',
  'Trutniu jeden!',
  'Moje pszczoły mają lepszy cel.',
  'Miodu nie będzie, będzie ołów.',
  'Bzyczysz dużo, a nic nie robisz.',
  'Z twojej taktyki nawet wosku nie ma.',
  'Rój już po ciebie leci.',
  'Podkurzę cię i zaśniesz.',
  'W ulu za takie lenistwo wyrzucają.',
  'Słodko nie będzie!']),
 ('Malarz', 'm6', 42, 155, 2, '', [
  'Przemaluję cię na przegranego.',
  'Dwie warstwy i cię nie widać.',
  'Bazgrzesz, nie strzelasz.',
  'Blady jesteś jak grunt na ścianie.',
  'Zrobię z ciebie abstrakcję.',
  'Wałkiem bym trafił celniej.',
  'Kolor porażki pasuje ci idealnie.',
  'Szpachlą zbierać cię będą.',
  'Świeżo malowane, nie opieraj się, padnij.',
  'Arcydzieło nieudolności.']),
 ('Karateka', 'm2', 60, 195, 0, 'sala', [
  'Kija! Leżysz!',
  'Biały pas i to jeszcze pożyczony.',
  'Mój sensei by się za ciebie wstydził.',
  'Kopnę cię w taktykę.',
  'Zero skupienia, zero szans.',
  'Ukłoń się mistrzowi!',
  'Deska stawia większy opór.',
  'Twoja garda to zaproszenie.',
  'Koniec treningu, worku.',
  'Mata czeka na ciebie.']),
 ('Tenisistka', 'f4', 52, 180, 1, '', [
  'As serwisowy, nawet nie drgnąłeś.',
  'Gem, set i po tobie!',
  'Aut, jak cała twoja gra.',
  'Podawaj piłki, nie strzelaj.',
  'Podwójny błąd: przyszedłeś i zostałeś.',
  'Nie dobiegniesz, nie masz kondycji.',
  'Do zera, kochanie.',
  'Sędzia liniowy widział lepiej niż ty.',
  'Rakietą cię odbiję do szatni.',
  'Mecz skończony, uściśnij siatkę.']),
 ('Michael Goat', 'm1', 70, 170, 1, '', [
  'Odrzucam twój pull request i ciebie.',
  'To nie błąd, to funkcja: leżysz.',
  'Twój sprint właśnie się skończył.',
  'Masz dług techniczny w mózgu.',
  'Eskaluję cię do kosza.',
  'Na daily powiesz, że przegrałeś.',
  'Wdrożyłem cię na podłogę.',
  'Nie masz testów i nie masz szans.',
  'Zamykam zgłoszenie: przeciwnik nieudany.',
  'Zjadłem twoją obronę jak koza trawę.']),
 ('Tede', 'm3', 38, 165, 1, 'studio', [
  'Słyszysz mnie? To ostatnie, co słyszysz.',
  'Próba mikrofonu: raz, dwa, leżysz.',
  'Wyciszam cię na dobre.',
  'Fałszujesz nawet jak uciekasz.',
  'Ten występ nadaje się do kosza.',
  'Podgłośnij sobie, bo przegrywasz.',
  'Patrz mi w oczy i płacz.',
  'Sto kilo spokoju, a tobie ręce się trzęsą.',
  'Nagrane, tego już nie cofniesz.',
  'Cisza w studiu, przegrany wychodzi.']),
 ('Prince', 'm2', 56, 175, 1, '', [
  'Na cienkim czy w bułce chcesz oberwać?',
  'Sos ostry, a ty łagodny jak mleko.',
  'Zawinę cię jak rollo.',
  'Mięso z rożna ma więcej życia.',
  'Dopłać za porażkę z serem.',
  'Szefie, tu jeden do posiekania!',
  'Surówki mniej, ołowiu więcej.',
  'Ty nawet frytek nie dowieziesz.',
  'Na wynos czy na miejscu padasz?',
  'Zamknięte dla takich cieniasów.']),
 ('Pezet', 'm4', 56, 158, 2, 'bas', [
  'Z naszego osiedla wracasz na tarczy.',
  'Ej, ty tu nie mieszkasz.',
  'Z góry widać, że nic nie umiesz.',
  'Po klatce uciekaj, i tak cię znajdę.',
  'Słaby jesteś jak winda w bloku.',
  'Trzepak ma więcej charakteru.',
  'Sąsiedzi już się śmieją z okien.',
  'Wróć, jak się nauczysz.',
  'Domofon dzwoni, to twoja porażka.',
  'Na ławce rezerwowych jest miejsce.']),
 ('Stefan', 'm7', 26, 122, 4, 'helm', [
  'Na krucjatę przeciw nieudacznikom!',
  'Mój naramiennik przeżyje więcej niż ty.',
  'Klękaj przed krzyżem i przed przegraną.',
  'Giermkiem byś nie został.',
  'Twoja zbroja to sam strach.',
  'Anathema na twoją celność!',
  'Rycerz z ciebie jak z koziej trąby.',
  'Ogłaszam bullę: leżysz.',
  'Do lochów z tym łamagą!',
  'Amen, i po zawodniku.']),
 ('Mechanik', 'm5', 42, 170, 1, 'kask', [
  'Panie, tu się nic nie da zrobić.',
  'Rozbiorę cię na części.',
  'Silnik ci przerywa między uszami.',
  'Przegląd niezaliczony!',
  'Złom, prosto na szrot.',
  'Klucz trzynastka i po tobie.',
  'Zatarłeś się, mistrzu.',
  'Masz luzy w celowniku.',
  'Kto to panu tak naprawiał, szwagier?',
  'Faktura za porażkę będzie wysoka.']),
]

STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97,
        107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796,
        876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428,
        4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350,
        22385, 24623, 27086, 29794, 32767]
INDEX = [-1, -1, -1, -1, 2, 4, 6, 8]


def adpcm(samples):
    """IMA ADPCM, 4 bity na probke, mlodsza polowka bajtu pierwsza."""
    pred, idx, out, nib = 0, 0, bytearray(), None
    for s in samples:
        step = STEP[idx]
        diff = s - pred
        code = 0
        if diff < 0:
            code, diff = 8, -diff
        delta = step >> 3
        for bit, part in ((4, step), (2, step >> 1), (1, step >> 2)):
            if diff >= part:
                code |= bit
                diff -= part
                delta += part
        pred = max(-32768, min(32767, pred - delta if code & 8 else pred + delta))
        idx = max(0, min(88, idx + INDEX[code & 7]))
        if nib is None:
            nib = code
        else:
            out.append(nib | (code << 4))
            nib = None
    if nib is not None:
        out.append(nib)
    return bytes(out)


def synth(text, voice, pitch, speed, gap, fx, tmp):
    raw, out = os.path.join(tmp, 'a.wav'), os.path.join(tmp, 'b.raw')
    subprocess.run(['espeak-ng', '-v', 'pl+' + voice, '-p', str(pitch), '-s', str(speed), '-g', str(gap),
                    '-a', '150', '-w', raw, text], check=True)
    chain = ['silenceremove=start_periods=1:start_threshold=-45dB']
    if FX[fx]:
        chain += ['apad=pad_dur=0.25', FX[fx]]
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', raw, '-af', ','.join(chain), '-ac', '1', '-ar', str(RATE),
                    '-f', 's16le', out], check=True)
    data = open(out, 'rb').read()
    s = list(struct.unpack('<%dh' % (len(data) // 2), data[:len(data) // 2 * 2]))
    while s and abs(s[-1]) < 250:
        s.pop()
    peak = max(1, max(abs(v) for v in s))
    return [int(v * 27000 / peak) for v in s]


def check_names():
    src = open('postacie.h', encoding='utf-8').read()
    names = re.findall(r'^ \{ L"([^"]+)",\s+SK', src, re.M)
    assert names == [c[0] for c in CHARS], ('kolejnosc postaci inna niz w postacie.h', names)


def main():
    check_names()
    blob, rows = bytearray(), []
    with tempfile.TemporaryDirectory() as tmp:
        for name, voice, pitch, speed, gap, fx, lines in CHARS:
            assert len(lines) == 10 and len(set(lines)) == 10, name
            row = []
            for text in lines:
                assert all(ord(ch) < 384 for ch in text), text          # tyle znakow ma czcionka gry
                s = synth(text, voice, pitch, speed, gap, fx, tmp)
                assert 0.4 * RATE < len(s) < 5.5 * RATE, (name, text, len(s) / RATE)
                row.append((text, len(blob), len(s)))
                blob += adpcm(s)
            rows.append((name, row))
    with open('okrzyki.bin', 'wb') as f:
        f.write(blob)
    with open('okrzyki.h', 'w', encoding='utf-8') as f:
        f.write('/* wygenerowane przez tools/okrzyki.py - nie edytowac recznie */\n')
        f.write('#define TAUNT_RATE %d\n#define TAUNTS 10\n' % RATE)
        f.write('typedef struct { const wchar_t *text; int at, n; } Taunt;     /* at: bajt w okrzyki.bin, n: probek */\n')
        f.write('static const Taunt TAUNT[%d][TAUNTS] = {\n' % len(rows))
        for name, row in rows:
            f.write(' { /* %s */\n' % name)
            for text, at, n in row:
                f.write('  { L"%s", %d, %d },\n' % (text.replace('"', '\\"'), at, n))
            f.write(' },\n')
        f.write('};\n')
    total = sum(n for _, row in rows for _, _, n in row) / RATE
    print('postaci %d, okrzykow %d, %.0f s mowy, %.1f MB' % (len(rows), 10 * len(rows), total, len(blob) / 1e6))


if __name__ == '__main__':
    main()
