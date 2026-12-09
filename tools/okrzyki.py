#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Okrzyki bojowe: teksty, glosy i generator.

Uzycie:  python3 tools/okrzyki.py KATALOG_Z_MODELAMI      (w katalogu gry; tworzy okrzyki.h i okrzyki.bin)
Wymaga:  pip install piper-tts, ffmpeg oraz trzech modeli Piper (pl_PL: darkman, gosia, mc_speech),
         np. z https://github.com/k2-fsa/sherpa-onnx/releases/tag/tts-models
         (vits-piper-pl_PL-*-medium.tar.bz2, rozpakowane do KATALOG_Z_MODELAMI). Modeli nie ma w repozytorium.

Glosy sa syntetyczne (neuronowe). Modele powstaly z nagran lektorow udostepnionych na CC0 i dotrenowano je
z angielskiego glosu lessac. Nie nasladuja zadnych znanych osob.
"""
import os, re, subprocess, sys, tempfile, wave

RATE = 22050
D, M, G = 'darkman', 'mc_speech', 'gosia'

# efekty ffmpeg
FX = {
    '': '',
    'katedra': 'aecho=0.9:0.8:90|180:0.28|0.16',
    'sala': 'aecho=0.9:0.85:45|95:0.2|0.12',
    'radio': 'highpass=f=350,lowpass=f=4200',
    'megafon': 'highpass=f=450,lowpass=f=4800,aecho=0.9:0.8:60:0.15',
    'helm': 'lowpass=f=3600,aecho=0.9:0.9:9:0.35',
    'kopalnia': 'aecho=0.9:0.8:140|260:0.25|0.15',
    'las': 'aecho=0.9:0.8:220:0.15',
    'kask': 'lowpass=f=4200,aecho=0.9:0.9:6:0.3',
    'studio': 'bass=g=4',
    'bas': 'bass=g=6',
}

# (nazwa, glos, wysokosc: 1.0 = bez zmian, tempo: >1 wolniej, efekt, 10 okrzykow)
CHARS = [
 ('Papież', D, 0.88, 1.28, 'katedra', [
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
 ('Biskup', M, 0.90, 1.15, 'sala', [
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
 ('Król', D, 0.92, 1.05, 'sala', [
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
 ('Królowa', G, 0.95, 1.12, 'sala', [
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
 ('Policjant', M, 0.97, 0.95, 'megafon', [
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
 ('Strażak', D, 0.98, 0.90, 'kask', [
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
 ('Żołnierz', D, 0.93, 0.85, 'radio', [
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
 ('Żul', D, 0.90, 1.18, '', [
  'Szefie, masz złotówkę? A najlepiej dychę.',
  'Co się gapisz? Nie widziałeś przegranego?',
  'Pół litra i po sprawie, kolego.',
  'Ja to w życiu widziałem gorszych od ciebie.',
  'Kolego, polej, to ci wybaczę.',
  'Nie pękaj, wszystko jeszcze przed tobą. Dużo flaszek.',
  'Ja tu mieszkam, a ty tu giniesz.',
  'Za pięć złotych odpuszczę ci życie.',
  'Spokojnie, bracie, na ławce lepiej się dyskutuje.',
  'Wypiję za twoje zdrowie. Jak tylko ci je odbiorę.']),
 ('Kamil', M, 0.9, 0.9, '', [
  'Kurwa, kto to commitował w piątek wieczorem?!',
  'Ja pierdolę, strzelasz jak junior na produkcji.',
  'Wypierdalaj z mojego brancha!',
  'Działało, kurwa, wczoraj działało!',
  'Zaraz cię zrefaktoryzuję na płasko.',
  'Chuj ci w kompilator, leżysz.',
  'Null pointer, kurwa, jak w twoim łbie.',
  'Rollback, kurwa! Za późno, leżysz.',
  'Pierdolony legacy kod i pierdolony ty.',
  'Segfault w twoim łbie, gratuluję, kurwa.']),
 ('Pilot', D, 1.02, 1.05, 'radio', [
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
 ('Lekarka', G, 1.00, 1.00, '', [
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
 ('Pielęgniarka', G, 1.08, 0.92, '', [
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
 ('Ratownik', M, 1.04, 0.85, 'megafon', [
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
 ('Kucharz', M, 1.06, 0.90, '', [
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
 ('Górnik', D, 0.84, 1.10, 'kopalnia', [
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
 ('Budowlaniec', M, 0.86, 1.00, '', [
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
 ('Elektryk', M, 1.00, 0.95, '', [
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
 ('Rolnik', D, 0.90, 1.05, '', [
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
 ('Listonosz', M, 1.12, 0.88, '', [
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
 ('Sędzia', D, 0.94, 1.22, 'sala', [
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
 ('Zakonnica', G, 1.04, 1.12, 'katedra', [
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
 ('Astronautka', G, 0.98, 1.05, 'radio', [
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
 ('Klaun', M, 1.30, 0.90, '', [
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
 ('Kominiarz', D, 1.08, 0.92, '', [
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
 ('Leśnik', D, 0.96, 1.15, 'las', [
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
 ('Programista', M, 1.14, 0.85, '', [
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
 ('Thomas Blacksmither', D, 0.82, 1.12, 'sala', [
  'Kto ci pozwolił tu stać?',
  'Nie płacę ci za myślenie!',
  'Na twoje miejsce czeka dziesięciu.',
  'To miało być na wczoraj!',
  'Urlop? W tym kwartale? Śmieszne.',
  'Twoja premia właśnie przepadła.',
  'Ja tu jestem od mówienia, ty od roboty.',
  'Moje błędy to też twoja wina.',
  'Zostajesz po godzinach. Po wszystkich godzinach.',
  'Nie chcę powodów, chcę wyników!']),
 ('Prostytutka', G, 0.93, 1.05, '', [
  'Szybko skończyłeś, skarbie. Jak zwykle?',
  'Duże zapowiedzi, a sprzęt zawodzi.',
  'Płaci się z góry, misiu. Teraz leż.',
  'Chciałeś ostro? To masz ostro!',
  'Połóż się, kotku. Ja tu rządzę.',
  'Taki mały magazynek? Współczuję.',
  'Za takie fikołki liczę podwójnie.',
  'Gra wstępna nudna, ale finał mój.',
  'Nie stać cię nawet na pięć minut.',
  'Buziaczek i kulka na drogę.']),
 ('Święty Mikołaj', D, 0.84, 1.20, '', [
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
 ('Piekarz', M, 1.08, 0.97, '', [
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
 ('Pszczelarz', M, 1.02, 1.12, 'helm', [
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
 ('Malarz', D, 1.04, 1.08, '', [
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
 ('Karateka', M, 1.10, 0.80, 'sala', [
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
 ('Tenisistka', G, 1.12, 0.88, '', [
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
 ('Michael Goat', M, 1.04, 1.02, '', [
  'Świetna próba, następnym razem trafisz.',
  'Dostajesz podwyżkę. Za odwagę.',
  'Spokojnie, każdy się czasem myli.',
  'Naprawdę doceniam twój wysiłek.',
  'Po rundzie zapraszam na kawę.',
  'Idź na urlop, zasłużyłeś.',
  'Brawo za inicjatywę, teraz moja kolej.',
  'Moje drzwi są zawsze otwarte.',
  'Spokojnie, wezmę to na siebie.',
  'Premia dla całego zespołu!']),
 ('Tede', D, 0.95, 0.95, '', [
  'Zwarcie! I już po tobie.',
  'Wyłączyłem cię z automatyzacji.',
  'Zmierzyłem. Odporności zero.',
  'Ja czytam instrukcje. Ty chyba nie.',
  'Bezpiecznik ci wybiło, kolego.',
  'Tu restart nie pomoże.',
  'Prąd z dachu, a strzał z biodra.',
  'Pomidory bronią się lepiej niż ty.',
  'Warunek spełniony, więc leżysz.',
  'Spokojnie, sprawdziłem w dokumentacji.']),
 ('Prince', M, 1.07, 0.93, '', [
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
 ('Pezet', D, 1.06, 1.02, 'bas', [
  'Ha, ha! To był twój najlepszy strzał?',
  'Celujesz jak ja po firmowej wigilii.',
  'Masz plan, czy tylko sraczkę?',
  'Gorzej pachniesz niż kibel po kebabie.',
  'Szybko kończysz. W sypialni też?',
  'Świetna robota! Żartowałem, dramat.',
  'Masz minę, jakby w kiblu zabrakło papieru.',
  'Duża spluwa, a efekt malutki. Znam takich.',
  'Wpisz to sobie do rocznej oceny.',
  'Narobiłeś w gacie? Aż tu czuć.']),
 ('Stefan', D, 0.98, 1.06, '', [
  'Przetestowałem cię. Nie przeszedłeś.',
  'Pomodlę się za twoją celność.',
  'Nawet papież z papamobile celuje lepiej.',
  'Znalazłem w tobie błąd krytyczny.',
  'Najpierw test, potem kebab.',
  'Sprawdzę, czy ta ściana cię przepuści.',
  'Z Bogiem, tylko już nie w tej rundzie.',
  'Papież jest nieomylny, ty wręcz przeciwnie.',
  'Przeszedłem tę grę, ciebie też przejdę.',
  'Kebab na ostro, a ty na miękko.']),
 ('Mechanik', M, 0.94, 0.95, 'kask', [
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
 ('Tomek', D, 0.96, 1.08, '', [
  'Twój pod właśnie się zrestartował. Na zawsze.',
  'Zero przestojów. Ale nie dla ciebie.',
  'Wdrożyłem cię prosto na produkcję.',
  'Rollback nie istnieje, kolego.',
  'Skalujesz się tak, jak celujesz. W dół.',
  'Kubernetes cię zrestartował, nie ja.',
  'Moje córki mają lepszy ping niż ty.',
  'Monitoring pokazuje czerwone. To ty.',
  'Tata mówi: sesja zakończona.',
  'Alarm o trzeciej w nocy? To ty.']),
 ('Marek', M, 1.04, 1.15, '', [
  'Prawdopodobieństwo twojego zwycięstwa jest równe zeru.',
  'Kto zabił? Zawsze ten, kto przegrywa.',
  'Dowód jest prosty. Jesteś martwy.',
  'Elementarne, moi drodzy przegrani.',
  'Ten wynik jest oczywisty. Koniec dowodu.',
  'Morderca zawsze wraca na miejsce zbrodni.',
  'Twoja skuteczność zmierza do zera.',
  'Policzyłem. Nie masz szans.',
  'Zagadka rozwiązana. Sprawca to ja.',
  'Przypuszczam, że to już koniec, panowie.']),
 ('Katarzyna', G, 1.0, 1.05, '', [
  'Komunikat prasowy: właśnie przegrywasz.',
  'Tego nie opublikuję. Za duży wstyd.',
  'Mój golden celuje lepiej od ciebie.',
  'Bez glutenu, ale z mocnym uderzeniem.',
  'Reportaż z twojej porażki ukaże się jutro.',
  'Kampania przegranego właśnie wystartowała.',
  'Bez komentarza. A właściwie z komentarzem: pudło.',
  'Nagłówek jutra: gracz bez szans.',
  'Wywiadu udzielę po zwycięstwie.',
  'Poproszę piwo bezglutenowe. Za zwycięstwo.']),
 ('Krzychu', M, 0.97, 0.98, '', [
  'No jak nie, jak tak! Leżysz, panie!',
  'Co ty za pawiana tu świrujesz, panie?',
  'A zasadził ci ktoś laczkiem w kapelusz?',
  'Ty kanalio! O kurde-twarz, ale pudło!',
  'Moje ulubiene! Przeciwnik na ziemi!',
  'Nie obrażaj pan, dobre? Celuj lepiej!',
  'O, w kapelusz węża! Prosto w dziesiątkę!',
  'Helena, mam rundę!!! Mam wygraną!',
  'Pierdykniem, bo odwykniem! Bum, panie!',
  'Jan Sebastian Bach! Ale cię załatwiłem!']),
 ('Żona Krzycha', G, 0.94, 1.05, '', [
  'Kolejny strzał w próżnię. Zapisuję w tabelce.',
  'Biegam pięć kilometrów przed śniadaniem, ty ledwo dobiegasz do ściany.',
  'Jakie to oryginalne, znowu przegrywasz.',
  'Dzieci o ósmej w łóżku, a ty o ósmej na ziemi.',
  'Bałagan w głowie, bałagan na mapie.',
  'Mąż by się wstydził. A mój już się wstydzi.',
  'Powtarzam po raz setny. Trafiaj, a nie myśl.',
  'Mój mąż żartuje, ty strzelasz. Oboje beznadziejnie.',
  'Trening, plan, dyscyplina. Tego ci brakuje.',
  'Nie, nie masz racji. Nigdy nie masz racji.']),
 ('PeeDee', D, 1.04, 0.98, '', [
  'Z samolotu skaczę ostrożniej, niż ty celujesz.',
  'Taniec to precyzja, a tobie jej brak.',
  'Mam pozwolenie i dobry cel.',
  'Mój SUV ma więcej mocy niż ty.',
  'Nowinki techniczne? Ty jesteś przestarzały.',
  'Lądowanie perfekcyjne. W przeciwieństwie do ciebie.',
  'Raz, dwa, trzy, pudło. Znowu.',
  'Wytańczę cię z tej mapy.',
  'Okulary mam, więc widzę każdy twój błąd.',
  'Skok wykonany, cel trafiony.']),
 ('Michał', M, 1.02, 1.12, '', [
  'Nie poszłem, tylko poszedłem. A ty już nigdzie nie pójdziesz.',
  'Kurtkę się wkłada, a ciebie się odkłada. Do grobu.',
  'Nie napewno, tylko na pewno. Na pewno przegrałeś.',
  'Bynajmniej nie znaczy co najmniej. Ty bynajmniej nie wygrasz.',
  'Mogłem zostać w domu, ale chciałem zobaczyć, jak przegrywasz.',
  'Wolę ciszę. Dlatego cię uciszyłem.',
  'Jan Paweł Drugi by ci wybaczył. Ja jeszcze się zastanawiam.',
  'Nie lubię tłumów. Teraz jest o jednego mniej.',
  'Wszystko ułożone, każdy włos na miejscu. Ty już nie.',
  'W Wadowicach są kremówki, a u ciebie klapa.']),
 ('Prezydent', D, 0.97, 1.12, '', [
  'Historia oceni twoją celność. Surowo.',
  'Z przykrością, ale przegrywasz z dziedzictwem.',
  'Współpraca? Tutaj jej nie będzie.',
  'Konsekwencja zawsze wygrywa z pośpiechem.',
  'Znam wiele bitew. Twoją zapomnę.',
  'Patriotyzm to także trafianie w cel.',
  'Szczerze mówiąc, spodziewałem się więcej.',
  'Pragmatycznie rzecz biorąc, to koniec.',
  'Z dystansem do siebie. Ty go nie masz.',
  'Zapiszę to w kronikach. Małymi literami.']),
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


def synth(model, pitch, tempo, fx, text, voices, models, tmp):
    from piper_tts import PiperVoice, SynthesisConfig
    import numpy as np
    if model not in voices:
        found = [os.path.join(d, f) for d, _, fs in os.walk(models) for f in fs if f == 'pl_PL-%s-medium.onnx' % model]
        assert found, 'brak modelu ' + model
        voices[model] = PiperVoice.load(found[0])
    raw, out = os.path.join(tmp, 'a.wav'), os.path.join(tmp, 'b.raw')
    with wave.open(raw, 'wb') as w:      # tempo * pitch: przeprobkowanie nizej zmienia wysokosc bez znieksztalcen
        voices[model].synthesize_wav(text, w, syn_config=SynthesisConfig(length_scale=tempo * pitch))
    chain = ['asetrate=%d' % round(RATE * pitch), 'aresample=%d' % RATE,
             'silenceremove=start_periods=1:start_threshold=-45dB', 'highpass=f=70',
             'acompressor=threshold=-20dB:ratio=3:attack=5:release=120']
    if FX[fx]:
        chain += ['apad=pad_dur=0.25', FX[fx]]
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', raw, '-af', ','.join(chain), '-ac', '1', '-ar', str(RATE),
                    '-f', 's16le', out], check=True)
    x = np.fromfile(out, np.int16).astype(float)
    x = x[:np.nonzero(np.abs(x) > 250)[0][-1] + 1]
    rms = np.sqrt((x[np.abs(x) > 500] ** 2).mean())
    x = 29000 * np.tanh(x * (7000 / rms) / 29000)          # kazdy okrzyk rownie glosny
    return [int(v) for v in x]


START_NEW = 48          # postacie od tego numeru dopisuje tryb --dopisz; wczesniejsze nagrania zostaja bez zmian
REPLACE = {8: 'Marynarz'}   # numer -> stara nazwa: nowa postac (Kamil) wchodzi w miejsce starej; osierocone bajty usuwa tools/zageszczaj.py (wczesniej 44: Zona Krzycha -> Zul)


def args():
    """(katalog modeli, czy tryb dopisywania). Syntezator nie jest deterministyczny, wiec starych glosow nie generujemy drugi raz."""
    a = [x for x in sys.argv[1:] if x != '--dopisz']
    if len(a) != 1:
        sys.exit(__doc__)
    return a[0], '--dopisz' in sys.argv


def old_blob(binname, append):
    return bytearray(open(binname, 'rb').read()) if append else bytearray()


def write_rows(binname, hname, blob, base, rows, old_decl, new_decl, anchor=None):
    """dopisz nagrania nowych postaci na koniec pliku .bin; w .h podmien wiersze zastapionych postaci, a pozostale dopisz przed zamknieciem tablicy"""
    h = open(hname, encoding='utf-8').read()
    assert old_decl in h, 'juz dopisane?'
    h = h.replace(old_decl, new_decl, 1)
    text = ''
    for name, row in rows:
        block = ' { /* %s */\n' % name
        for t, at, n in row:
            block += '  { L"%s", %d, %d },\n' % (t.replace('"', '\\"'), at, n)
        block += ' },\n'
        old = [o for i, o in REPLACE.items() if CHARS[i][0] == name]
        if old:
            m = re.search(r' \{ /\* %s \*/\n.*?\n \},\n' % re.escape(old[0]), h, re.S)
            assert m, old[0]
            h = h[:m.start()] + block + h[m.end():]
        else:
            assert ('/* %s */' % name) not in h, 'juz dopisane?'
            text += block
    i = h.index(anchor) if anchor else h.rindex('};\n')
    h = h[:i] + text + h[i:]
    with open(binname, 'ab') as f:
        f.write(bytes(blob[base:]))
    with open(hname, 'w', encoding='utf-8') as f:
        f.write(h)


def check_names():
    src = open('postacie.h', encoding='utf-8').read()
    names = re.findall(r'^ \{ L"([^"]+)",\s+SK', src, re.M)
    assert names == [c[0] for c in CHARS], ('kolejnosc postaci inna niz w postacie.h', names)


def main():
    models, append = args()
    voices = {}
    check_names()
    blob, rows = old_blob('okrzyki.bin', append), []
    base = len(blob)
    with tempfile.TemporaryDirectory() as tmp:
        for index, (name, model, pitch, tempo, fx, lines) in enumerate(CHARS):
            if append and index < START_NEW and index not in REPLACE:
                continue
            assert len(lines) == 10 and len(set(lines)) == 10, name
            row = []
            for text in lines:
                assert all(ord(ch) < 384 for ch in text), text          # tyle znakow ma czcionka gry
                s = synth(model, pitch, tempo, fx, text, voices, models, tmp)
                assert 0.4 * RATE < len(s) < 7.0 * RATE, (name, text, len(s) / RATE)
                row.append((text, len(blob), len(s)))
                blob += adpcm(s)
            rows.append((name, row))
    if append:
        write_rows('okrzyki.bin', 'okrzyki.h', blob, base, rows, 'TAUNT[%d][TAUNTS]' % START_NEW, 'TAUNT[%d][TAUNTS]' % len(CHARS))
        print('dopisano postaci %d, okrzykow %d' % (len(rows), 10 * len(rows)))
        return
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
