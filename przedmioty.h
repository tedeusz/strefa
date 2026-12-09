/* przedmioty.h - rzeczy do podnoszenia i rzucania (4 na kazda mape, pasuja do zawodu), ich modele,
 * oraz stan upadkow. Wlaczany po bomba.h; sama logika rzutow jest w rzuty.h. */

enum { O_BOOK, O_BOTTLE, O_CUP, O_HAMMER, O_WRENCH, O_KNIFE, O_AXE, O_BALL, O_BRICK, O_CAN, O_BUCKET, O_PAN, O_STICK, O_CLUB,
       O_SHOE, O_BOX, O_WHEEL, O_PLATE, O_CONE, O_FISH, O_BREAD, O_FRUIT, O_SAW, O_SHEARS, O_SLAB, O_POT, O_PLUSH, O_DUMBBELL,
       O_HELMET, O_CHAIN, O_LANTERN, O_STAR, O_SYRINGE, O_PILLOW, O_FORK, O_RACKET, O_TOPHAT,
       O_CROSS, O_KEY, O_SWORD, O_BROOM, O_UMBRELLA, O_SPOON, O_SHOVEL, O_PICKAXE, O_PEN, O_DRILL, O_HOOK, O_PADDLE,
       O_MUG, O_CROWN, O_MITRE, O_STETHO, O_NUNCHAKU, O_ROSARY, O_HEADPHONES, O_GAMEPAD,
       O_CENSER, O_ASPERGIL, O_CANDELABRA, O_SCEPTRE, O_FAN, O_MIRROR, O_TORCH, O_TASER, O_STOP,
       O_STOCK, O_EXTING, O_NOZZLE, O_PROP, O_YOKE, O_DEFIB, O_BOARD, O_CYL, O_CLEAVER,
       O_TROWEL, O_LEVEL, O_SCREWD, O_METER, O_CHURN, O_SCALES, O_FLAG, O_TUBE, O_CHICKEN,
       O_CAKE, O_BINOC, O_KEYBOARD, O_LAPTOP, O_CABLE, O_SACK, O_BELL, O_WHISK, O_PEEL,
       O_SMOKER, O_ROLLER, O_MAILBAG, O_STAMP, O_REFLEX, O_OTOSCOPE, O_ROLLPIN, O_PLUNGER, O_SCOPE,
       O_WHOOPEE, O_GUILLOTINE, O_ANEMO, O_OILJUG, O_SOLDER, O_OSCILLO, O_PANEL, O_BATTERY, O_PLUG,
       O_BOA, O_HANDBAG, O_HDD, O_BAGUETTE, O_SHARD, O_COUNT };   /* modele w itemModel; jak lezy: itemRest, za co sie trzyma: handGrip */

/* sharp: 0 tepe, 1 twarde krawedzie, 2 ostre, 3 bardzo ostre; dmg: obrazenia 1..99 wedlug tego, jak niebezpieczna to rzecz */
typedef struct { const wchar_t *name; int shape; RGB8 a, b; float kg; int sharp, dmg; } ItemDef;

#define ITEM_KINDS 4
#define C(r, g, b) { r, g, b }
static const ItemDef ITEMS[NMAPS][ITEM_KINDS] = {
 /* 0 Bazylika */     { { L"Mszał", O_BOOK, C(130,30,35), C(220,190,80), 2.2f, 0, 18 }, { L"Świecznik", O_CANDELABRA, C(212,175,55), C(240,230,200), 1.8f, 1, 40 }, { L"Kielich", O_CUP, C(220,185,60), C(150,30,40), 0.8f, 1, 15 }, { L"Poduszka z fotela", O_PILLOW, C(160,30,40), C(220,190,80), 0.4f, 0, 1 } },
 /* 1 Katedra */      { { L"Pastorał", O_STICK, C(205,170,60), C(240,215,100), 1.6f, 1, 35 }, { L"Śpiewnik", O_BOOK, C(60,40,110), C(220,200,120), 0.8f, 0, 6 }, { L"Dzwonek", O_BELL, C(190,150,60), C(90,60,30), 0.9f, 1, 18 }, { L"Kropidło", O_ASPERGIL, C(120,80,45), C(200,200,205), 0.4f, 0, 5 } },
 /* 2 Zamek */        { { L"Berło", O_SCEPTRE, C(220,180,50), C(180,30,40), 1.4f, 1, 38 }, { L"Złoty puchar", O_CUP, C(240,200,60), C(40,90,180), 1.3f, 1, 28 }, { L"Jabłko królewskie", O_BALL, C(230,190,55), C(160,20,35), 2.2f, 1, 35 }, { L"Pieczone udko", O_CLUB, C(150,85,40), C(235,225,200), 0.5f, 0, 4 } },
 /* 3 Ogrody */       { { L"Sekator", O_SHEARS, C(170,175,182), C(200,40,40), 0.5f, 2, 48 }, { L"Doniczka", O_POT, C(180,92,55), C(60,140,60), 2.0f, 1, 40 }, { L"Filiżanka", O_CUP, C(240,240,246), C(60,90,190), 0.2f, 1, 8 }, { L"Poduszka", O_PILLOW, C(60,70,170), C(230,200,90), 0.3f, 0, 1 } },
 /* 4 Komisariat */   { { L"Pałka służbowa", O_STICK, C(28,28,32), C(70,70,76), 0.9f, 1, 45 }, { L"Segregator", O_BOOK, C(40,70,130), C(235,235,230), 1.6f, 0, 10 }, { L"Kajdanki", O_CHAIN, C(185,190,200), C(120,125,135), 0.4f, 1, 14 }, { L"Pączek", O_FRUIT, C(200,130,60), C(240,120,170), 0.1f, 0, 1 } },
 /* 5 Remiza */       { { L"Topór strażacki", O_AXE, C(200,35,35), C(150,105,60), 2.4f, 3, 95 }, { L"Gaśnica", O_EXTING, C(200,30,30), C(35,35,38), 5.5f, 1, 70 }, { L"Hełm strażacki", O_HELMET, C(220,40,35), C(235,210,60), 1.4f, 0, 22 }, { L"Zwinięty wąż", O_WHEEL, C(215,200,160), C(180,40,35), 4.5f, 0, 24 } },
 /* 6 Baza wojskowa */{ { L"Saperka", O_AXE, C(75,85,60), C(120,90,55), 1.2f, 2, 65 }, { L"Hełm", O_HELMET, C(85,95,60), C(60,68,45), 1.5f, 1, 28 }, { L"Menażka", O_CAN, C(110,120,90), C(70,76,60), 0.5f, 0, 8 }, { L"But wojskowy", O_SHOE, C(55,45,32), C(28,24,20), 0.9f, 0, 12 } },
 /* 7 Skwer */        { { L"Puszka po piwie", O_CAN, C(210,170,40), C(225,228,232), 0.3f, 0, 5 }, { L"Butelka po winie", O_BOTTLE, C(60,100,50), C(200,200,160), 0.5f, 2, 34 }, { L"Reklamówka z butelkami", O_SACK, C(230,230,236), C(200,60,60), 3.0f, 0, 40 }, { L"Skrzynka na butelki", O_BOX, C(224,170,40), C(214,160,36), 5.0f, 1, 74 } },
 /* 8 Rynek */       { { L"Kostka brukowa", O_BRICK, C(110,106,100), C(80,76,72), 2.5f, 1, 60 }, { L"Tulipan z butelki", O_BOTTLE, C(70,110,60), C(200,210,190), 0.4f, 3, 45 }, { L"Kij bejsbolowy", O_CLUB, C(160,120,80), C(60,40,30), 1.0f, 1, 55 }, { L"Łańcuch", O_CHAIN, C(120,122,128), C(80,82,88), 1.5f, 1, 40 } },
 /* 9 Lotnisko */     { { L"Walizka", O_BOX, C(110,60,35), C(215,175,60), 6.5f, 0, 42 }, { L"Klucz lotniczy", O_WRENCH, C(180,185,195), C(60,90,160), 1.5f, 1, 40 }, { L"Hełmofon", O_HELMET, C(60,62,70), C(30,32,36), 0.8f, 0, 10 }, { L"Kubek z kawą", O_CUP, C(240,240,240), C(100,60,30), 0.4f, 0, 16 } },
 /* 10 Szpital */     { { L"Skalpel", O_KNIFE, C(215,220,230), C(150,155,165), 0.1f, 3, 70 }, { L"Stetoskop", O_CHAIN, C(40,50,70), C(190,195,205), 0.3f, 0, 5 }, { L"Młotek neurologiczny", O_REFLEX, C(200,60,50), C(190,195,205), 0.2f, 1, 12 }, { L"Butla z tlenem", O_CYL, C(70,150,90), C(230,235,235), 7.0f, 0, 80 } },
 /* 11 Przychodnia */ { { L"Strzykawka", O_SYRINGE, C(230,240,245), C(220,60,60), 0.1f, 3, 45 }, { L"Basen szpitalny", O_PAN, C(215,225,230), C(170,185,195), 0.9f, 0, 10 }, { L"Butelka kroplówki", O_BOTTLE, C(200,225,240), C(60,110,190), 0.6f, 0, 12 }, { L"Nożyczki", O_SHEARS, C(200,205,215), C(120,125,135), 0.2f, 2, 42 } },
 /* 12 Wypadek */     { { L"Butla tlenowa", O_CYL, C(240,240,240), C(40,90,170), 5.0f, 0, 70 }, { L"Szyna usztywniająca", O_STICK, C(235,120,30), C(60,62,70), 0.8f, 0, 14 }, { L"Apteczka", O_BOX, C(205,35,35), C(240,240,240), 1.5f, 0, 12 }, { L"Pachołek", O_CONE, C(240,115,25), C(240,240,235), 1.8f, 0, 8 } },
 /* 13 Kuchnia */     { { L"Tasak", O_CLEAVER, C(200,205,215), C(60,40,28), 1.0f, 3, 90 }, { L"Patelnia żeliwna", O_PAN, C(45,45,50), C(30,30,34), 3.0f, 0, 55 }, { L"Wałek", O_ROLLPIN, C(205,165,105), C(150,110,65), 1.2f, 0, 30 }, { L"Główka kapusty", O_FRUIT, C(150,195,95), C(195,225,140), 1.6f, 0, 8 } },
 /* 14 Kopalnia */    { { L"Kilof", O_AXE, C(90,92,100), C(140,100,55), 3.5f, 3, 97 }, { L"Bryła węgla", O_BRICK, C(32,32,36), C(70,70,78), 2.5f, 1, 36 }, { L"Lampa górnicza", O_LANTERN, C(190,150,60), C(255,225,120), 2.0f, 1, 32 }, { L"Termos", O_BOTTLE, C(60,100,80), C(190,195,200), 0.8f, 0, 15 } },
 /* 15 Plac budowy */ { { L"Cegła", O_BRICK, C(175,75,50), C(130,55,40), 3.0f, 1, 55 }, { L"Młotek", O_HAMMER, C(150,105,60), C(90,92,100), 1.0f, 1, 52 }, { L"Kielnia", O_TROWEL, C(180,185,190), C(200,120,40), 0.5f, 2, 38 }, { L"Wiadro z gruzem", O_BUCKET, C(70,72,80), C(160,140,120), 7.5f, 1, 72 } },
 /* 16 Rozdzielnia */ { { L"Izolator ceramiczny", O_CONE, C(140,75,45), C(185,120,80), 3.0f, 1, 45 }, { L"Szczypce", O_SHEARS, C(120,125,135), C(235,190,30), 0.5f, 1, 18 }, { L"Szpula kabla", O_WHEEL, C(35,35,40), C(200,120,40), 4.0f, 0, 40 }, { L"Miernik", O_METER, C(235,195,30), C(110,170,120), 0.4f, 0, 8 } },
 /* 17 Gospodarstwo */{ { L"Widły", O_FORK, C(95,98,105), C(165,125,70), 2.2f, 3, 92 }, { L"Burak", O_FRUIT, C(130,35,70), C(90,150,60), 1.2f, 0, 12 }, { L"Bańka na mleko", O_CHURN, C(190,195,200), C(120,125,135), 4.0f, 0, 48 }, { L"Kalosz", O_SHOE, C(50,90,55), C(30,50,32), 0.8f, 0, 5 } },
 /* 18 Sortownia */   { { L"Paczka", O_BOX, C(180,135,85), C(235,215,170), 2.5f, 0, 18 }, { L"Datownik", O_STAMP, C(110,70,40), C(60,62,70), 0.6f, 0, 12 }, { L"Worek listów", O_PILLOW, C(70,90,140), C(235,235,225), 4.0f, 0, 20 }, { L"Nóż do listów", O_KNIFE, C(205,200,180), C(140,100,50), 0.1f, 2, 40 } },
 /* 19 Sąd */         { { L"Młotek sędziowski", O_HAMMER, C(120,70,35), C(110,62,30), 0.5f, 0, 18 }, { L"Kodeks karny", O_BOOK, C(110,25,30), C(225,195,90), 2.5f, 0, 25 }, { L"Karafka", O_BOTTLE, C(195,225,235), C(230,235,240), 1.3f, 1, 34 }, { L"Waga Temidy", O_SCALES, C(215,175,60), C(160,125,40), 3.0f, 1, 50 } },
 /* 20 Klasztor */    { { L"Linijka siostry", O_STICK, C(205,165,100), C(60,40,28), 0.1f, 1, 10 }, { L"Gruby brewiarz", O_BOOK, C(28,26,30), C(220,190,90), 1.5f, 0, 16 }, { L"Garnek zupy", O_BUCKET, C(120,125,135), C(200,140,60), 2.5f, 0, 45 }, { L"Gromnica", O_STICK, C(240,232,200), C(255,190,60), 0.5f, 0, 8 } },
 /* 21 Księżyc */     { { L"Skała księżycowa", O_BRICK, C(140,140,146), C(190,190,196), 3.0f, 1, 52 }, { L"Klucz próżniowy", O_WRENCH, C(215,218,225), C(235,120,30), 1.5f, 1, 38 }, { L"Tubka z obiadem", O_TUBE, C(200,205,215), C(60,100,200), 0.2f, 0, 2 }, { L"Hełm skafandra", O_HELMET, C(235,238,242), C(215,170,60), 3.0f, 0, 40 } },
 /* 22 Cyrk */        { { L"Tort", O_CAKE, C(245,230,200), C(230,60,110), 1.0f, 0, 2 }, { L"Maczuga żonglerska", O_CLUB, C(220,40,55), C(240,220,50), 0.4f, 0, 12 }, { L"Gumowa kaczka", O_PLUSH, C(250,210,40), C(240,120,30), 0.1f, 0, 1 }, { L"Młot cyrkowy", O_HAMMER, C(200,40,50), C(60,150,90), 5.5f, 0, 75 } },
 /* 23 Dachy */       { { L"Dachówka", O_SLAB, C(180,80,55), C(150,60,42), 2.0f, 2, 60 }, { L"Kula kominiarska", O_BALL, C(40,40,44), C(150,155,165), 4.0f, 1, 68 }, { L"Szczotka na linie", O_CLUB, C(35,32,30), C(150,110,60), 0.8f, 1, 15 }, { L"Cylinder", O_TOPHAT, C(24,24,28), C(200,40,40), 0.2f, 0, 1 } },
 /* 24 Las */         { { L"Siekiera", O_AXE, C(110,115,122), C(140,95,50), 2.0f, 3, 94 }, { L"Szyszka", O_CONE, C(130,90,50), C(165,120,70), 0.1f, 1, 3 }, { L"Pieniek", O_CAN, C(110,78,48), C(205,170,115), 6.0f, 0, 66 }, { L"Piła ręczna", O_SAW, C(175,180,188), C(200,100,40), 0.8f, 3, 84 } },
 /* 25 Serwerownia */ { { L"Klawiatura", O_KEYBOARD, C(40,42,48), C(150,155,165), 0.9f, 0, 10 }, { L"Dysk twardy", O_HDD, C(165,170,180), C(60,150,90), 0.6f, 1, 20 }, { L"Kubek z kawą", O_CUP, C(40,44,52), C(100,60,30), 0.4f, 0, 16 }, { L"Zasilacz serwerowy", O_BOX, C(150,155,165), C(35,35,40), 4.0f, 1, 44 } },
 /* 26 Kuźnia */      { { L"Młot kowalski", O_HAMMER, C(130,90,50), C(60,62,68), 4.5f, 1, 96 }, { L"Podkowa", O_CHAIN, C(90,92,100), C(140,142,150), 0.8f, 1, 38 }, { L"Rozżarzony pręt", O_STICK, C(90,60,50), C(255,120,30), 2.0f, 3, 90 }, { L"Kleszcze kowalskie", O_SHEARS, C(70,72,78), C(110,112,120), 1.5f, 1, 34 } },
 /* 27 Neony */       { { L"Szpilka", O_SHOE, C(220,30,80), C(30,25,30), 0.4f, 2, 44 }, { L"Flakon perfum", O_BOTTLE, C(230,150,200), C(220,185,60), 0.4f, 1, 18 }, { L"Torebka", O_HANDBAG, C(240,90,160), C(220,185,60), 1.0f, 0, 7 }, { L"Rurka z neonu", O_STICK, C(90,240,230), C(240,90,200), 0.3f, 2, 40 } },
 /* 28 Mikołaj */     { { L"Śnieżka z kamieniem", O_BALL, C(240,246,252), C(200,215,235), 0.8f, 1, 24 }, { L"Prezent", O_BOX, C(200,35,45), C(60,170,80), 2.0f, 0, 10 }, { L"Laska cukrowa", O_STICK, C(240,240,240), C(215,30,45), 0.3f, 0, 4 }, { L"Worek węgla", O_PILLOW, C(120,90,60), C(30,30,34), 6.0f, 0, 55 } },
 /* 29 Piekarnia */   { { L"Bochenek chleba", O_BREAD, C(185,120,55), C(230,185,110), 1.0f, 0, 5 }, { L"Wałek piekarski", O_ROLLPIN, C(215,175,115), C(150,110,65), 1.4f, 0, 32 }, { L"Nóż do chleba", O_KNIFE, C(200,205,212), C(120,75,40), 0.3f, 3, 74 }, { L"Worek mąki", O_PILLOW, C(235,228,210), C(190,150,100), 5.0f, 0, 28 } },
 /* 30 Pasieka */     { { L"Ramka z miodem", O_SLAB, C(200,150,60), C(245,190,40), 2.2f, 0, 14 }, { L"Słoik miodu", O_BOTTLE, C(235,170,30), C(230,230,220), 1.4f, 0, 32 }, { L"Podkurzacz", O_SMOKER, C(160,170,184), C(110,70,40), 0.9f, 0, 20 }, { L"Dłuto pasieczne", O_KNIFE, C(120,125,135), C(200,40,40), 0.4f, 2, 42 } },
 /* 31 Remont */      { { L"Puszka farby", O_BUCKET, C(185,190,200), C(40,120,210), 5.0f, 0, 55 }, { L"Wałek malarski", O_ROLLER, C(60,62,70), C(240,200,50), 0.4f, 0, 4 }, { L"Szpachelka", O_KNIFE, C(190,195,200), C(40,90,170), 0.2f, 2, 30 }, { L"Deska", O_STICK, C(190,150,95), C(160,120,75), 3.0f, 1, 48 } },
 /* 32 Dojo */        { { L"Nunczako", O_CHAIN, C(110,65,35), C(150,155,165), 0.7f, 1, 55 }, { L"Shuriken", O_STAR, C(150,155,165), C(60,62,70), 0.1f, 3, 62 }, { L"Bokken", O_STICK, C(140,90,45), C(40,30,24), 0.8f, 1, 50 }, { L"Deska do łamania", O_SLAB, C(215,180,125), C(185,145,95), 0.9f, 0, 18 } },
 /* 33 Korty */       { { L"Rakieta", O_RACKET, C(40,120,220), C(240,240,230), 0.35f, 0, 18 }, { L"Piłka tenisowa", O_BALL, C(200,235,50), C(245,245,240), 0.06f, 0, 3 }, { L"Puchar turniejowy", O_CUP, C(205,210,220), C(120,80,40), 2.5f, 1, 40 }, { L"Hantel", O_DUMBBELL, C(50,52,60), C(60,180,120), 4.0f, 0, 70 } },
 /* 34 Open space */  { { L"Laptop", O_LAPTOP, C(150,155,165), C(80,160,220), 2.0f, 1, 30 }, { L"Zszywacz", O_BRICK, C(200,40,45), C(150,155,165), 0.4f, 1, 12 }, { L"Monitor", O_SLAB, C(30,32,38), C(120,230,160), 5.0f, 1, 55 }, { L"Kaktus w doniczce", O_POT, C(185,100,60), C(70,130,70), 1.2f, 2, 36 } },
 /* 35 Elektrownia */ { { L"Moduł baterii", O_BATTERY, C(70,76,90), C(90,230,110), 8.0f, 1, 80 }, { L"Inteligentne gniazdko", O_PLUG, C(240,242,246), C(80,230,120), 0.1f, 0, 6 }, { L"Szpula przewodu solarnego", O_WHEEL, C(30,30,34), C(214,40,40), 3.0f, 0, 26 }, { L"Dorodny pomidor", O_FRUIT, C(212,44,34), C(240,90,60), 0.3f, 0, 3 } },
 /* 36 Kebab */       { { L"Nóż do kebaba", O_KNIFE, C(205,210,218), C(30,30,34), 0.4f, 3, 88 }, { L"Butelka sosu", O_BOTTLE, C(240,240,230), C(210,60,40), 0.7f, 0, 5 }, { L"Bułka", O_BREAD, C(215,160,85), C(245,205,130), 0.2f, 0, 1 }, { L"Butla gazowa", O_CYL, C(40,90,180), C(150,155,165), 8.0f, 0, 99 } },
 /* 37 Osiedle */     { { L"Puszka napoju", O_CAN, C(200,40,45), C(225,228,232), 0.35f, 0, 6 }, { L"Deskorolka", O_SLAB, C(45,45,52), C(230,120,40), 2.5f, 0, 42 }, { L"Puszka sprayu", O_BOTTLE, C(60,180,90), C(30,30,34), 0.4f, 0, 12 }, { L"Kostka brukowa", O_BRICK, C(135,132,128), C(105,102,100), 3.5f, 1, 76 } },
 /* 38 Zbrojownia */  { { L"Maczuga", O_CLUB, C(95,65,40), C(90,92,100), 3.5f, 2, 93 }, { L"Hełm rycerski", O_HELMET, C(165,170,182), C(190,40,40), 3.0f, 1, 45 }, { L"Sztylet", O_KNIFE, C(200,205,215), C(110,60,35), 0.4f, 3, 85 }, { L"Puchar rycerski", O_CUP, C(150,155,165), C(215,175,60), 0.9f, 1, 24 } },
 /* 39 Warsztat */    { { L"Klucz francuski", O_WRENCH, C(170,175,185), C(200,40,40), 1.4f, 1, 46 }, { L"Opona", O_WHEEL, C(32,32,35), C(150,155,165), 8.0f, 0, 38 }, { L"Śrubokręt", O_SCREWD, C(150,155,165), C(235,135,30), 0.15f, 2, 52 }, { L"Akumulator", O_BOX, C(35,38,45), C(235,60,40), 7.5f, 1, 72 } },
 /* 40 Klaster */     { { L"Patchcord", O_CABLE, C(60,120,220), C(30,30,34), 0.2f, 0, 8 }, { L"Dysk twardy", O_HDD, C(190,196,208), C(70,76,90), 0.7f, 1, 34 }, { L"Klucz imbusowy", O_WRENCH, C(150,155,165), C(40,40,46), 0.15f, 2, 44 }, { L"Zasilacz serwerowy", O_BATTERY, C(60,64,72), C(60,220,90), 3.5f, 1, 70 } },
 /* 41 Matematyka */  { { L"Kreda", O_PEN, C(240,240,236), C(240,240,236), 0.02f, 0, 3 }, { L"Ekierka", O_SLAB, C(120,200,230), C(200,230,245), 0.1f, 1, 14 }, { L"Podręcznik analizy", O_BOOK, C(40,70,130), C(236,228,200), 2.0f, 0, 36 }, { L"Cyrkiel", O_SCREWD, C(170,175,185), C(60,60,70), 0.1f, 2, 55 } },
 /* 42 Redakcja */    { { L"Notes reporterski", O_BOOK, C(240,230,150), C(40,40,46), 0.3f, 0, 5 }, { L"Dyktafon", O_SLAB, C(40,42,50), C(200,50,60), 0.2f, 0, 12 }, { L"Mikrofon z pałąkiem", O_STICK, C(30,30,34), C(200,50,60), 0.5f, 1, 38 }, { L"Kamera na ramię", O_BOX, C(38,40,46), C(80,140,220), 6.0f, 1, 82 } },
 /* 43 Pub */         { { L"Podkładka pod piwo", O_PLATE, C(214,176,104), C(240,230,200), 0.05f, 0, 4 }, { L"Kufel", O_MUG, C(190,140,40), C(245,240,225), 0.7f, 1, 28 }, { L"Butelka piwa", O_BOTTLE, C(70,120,60), C(220,180,60), 0.6f, 1, 42 }, { L"Mała kega", O_CYL, C(190,196,206), C(230,172,52), 9.0f, 0, 95 } },
 /* 44 Park */        { { L"Medal finishera", O_STAR, C(222,184,60), C(200,50,60), 0.1f, 0, 8 }, { L"Bidon", O_BOTTLE, C(60,180,230), C(240,240,236), 0.5f, 0, 9 }, { L"Trampek biegowy", O_SHOE, C(214,255,60), C(40,42,50), 0.4f, 0, 16 }, { L"Hantla", O_DUMBBELL, C(60,64,72), C(214,255,60), 4.0f, 0, 78 } },
 /* 45 Ladowisko */   { { L"Lornetka", O_BINOC, C(40,44,52), C(120,126,140), 0.8f, 0, 20 }, { L"Kask skoczka", O_HELMET, C(220,50,48), C(30,30,34), 1.0f, 0, 32 }, { L"Pakunek spadochronu", O_SACK, C(220,60,40), C(250,200,40), 6.0f, 0, 60 }, { L"Nóż do linek", O_KNIFE, C(200,205,215), C(220,50,48), 0.2f, 3, 80 } },
 /* 46 Wadowice */    { { L"Różaniec", O_ROSARY, C(80,45,30), C(190,196,208), 0.1f, 0, 3 }, { L"Kremówka", O_CAKE, C(240,220,150), C(250,245,230), 0.3f, 0, 6 }, { L"Lupa korektora", O_MIRROR, C(120,86,50), C(190,220,240), 0.4f, 1, 22 }, { L"Słownik ortograficzny", O_BOOK, C(40,60,120), C(222,184,60), 2.4f, 0, 40 } },
 /* 47 Palac */       { { L"Flaga na drzewcu", O_FLAG, C(240,240,236), C(200,40,50), 0.8f, 0, 18 }, { L"Pieczęć państwowa", O_STAMP, C(80,60,40), C(222,184,60), 0.8f, 0, 26 }, { L"Pióro wieczne", O_PEN, C(30,30,34), C(222,184,60), 0.05f, 2, 30 }, { L"Tom dziejów Polski", O_BOOK, C(110,25,30), C(222,184,60), 3.0f, 0, 46 } }
};
#undef C

static int itemDamage(const ItemDef *d) { return d->dmg; }

/* ------------------------------------------------------------ modele: srodek w (0,0,0), dlugosc ok. 0,35 m, dluga os = y */
static void obox(float x, float y, float z, float w, float h, float d, RGB8 c) { sbox(x, y, z, w, h, d, c); }
static void orod(float x0, float y0, float z0, float x1, float y1, float z1, float r0, float r1, RGB8 c) { tube(v3(x0, y0, z0), v3(x1, y1, z1), r0, r1, c, 10); }
static void oball(float x, float y, float z, float rx, float ry, float rz, RGB8 c) { ellipsoid(x, y, z, rx, ry, rz, c); }
static void oring(float y, float z, float r, float thick, int n, RGB8 c)      /* obrecz w plaszczyznie XY */
{
    int i;
    for (i = 0; i < n; i++) {
        float a = i * 2 * PI / n, e = (i + 1) * 2 * PI / n;
        orod(cosf(a) * r, y + sinf(a) * r, z, cosf(e) * r, y + sinf(e) * r, z, thick, thick, c);
    }
}

static void itemModel(const ItemDef *d)
{
    RGB8 a = d->a, b = d->b, paper = rgb(238, 232, 214);
    int i;
    switch (d->shape) {
    case O_BOOK:                                   /* oprawa, grzbiet ze zwiazami, widoczne kartki i zakladka */
        obox(0.016f, 0, 0, 0.205f, 0.272f, 0.052f, paper);
        for (i = -1; i <= 1; i++) obox(0.119f, 0, i * 0.015f, 0.002f, 0.272f, 0.003f, tint(paper, 0.7f));
        obox(-0.006f, 0, 0.034f, 0.212f, 0.296f, 0.014f, a); obox(-0.006f, 0, -0.034f, 0.212f, 0.296f, 0.014f, a);
        obox(-0.108f, 0, 0, 0.028f, 0.296f, 0.082f, tint(a, 0.75f));
        for (i = -1; i <= 1; i++) obox(-0.110f, i * 0.085f, 0, 0.034f, 0.016f, 0.088f, b);
        obox(0.040f, -0.165f, 0.006f, 0.018f, 0.075f, 0.004f, rgb(205, 40, 45));
        if (wcsstr(d->name, L"Msza") || wcsstr(d->name, L"rewiarz") || wcsstr(d->name, L"piewnik")) {    /* ksiegi koscielne: krzyz */
            obox(0.0f, 0.0f, 0.043f, 0.030f, 0.160f, 0.004f, b); obox(0.0f, 0.030f, 0.043f, 0.100f, 0.030f, 0.004f, b);
        } else {                                                                                          /* tytul w ramce */
            obox(0.0f, 0.060f, 0.043f, 0.130f, 0.064f, 0.003f, b); obox(0.0f, 0.060f, 0.046f, 0.108f, 0.044f, 0.002f, tint(a, 0.8f));
            obox(0.0f, 0.060f, 0.048f, 0.080f, 0.008f, 0.001f, b);
        }
        break;
    case O_BOTTLE:
        orod(0, -0.17f, 0, 0, 0.05f, 0, 0.065f, 0.065f, a);
        orod(0, 0.05f, 0, 0, 0.10f, 0, 0.065f, 0.026f, a);
        orod(0, 0.10f, 0, 0, 0.17f, 0, 0.026f, 0.024f, a);
        orod(0, 0.17f, 0, 0, 0.20f, 0, 0.030f, 0.030f, b);
        orod(0, -0.11f, 0, 0, -0.01f, 0, 0.067f, 0.067f, b);
        break;
    case O_CUP:
        orod(0, -0.12f, 0, 0, -0.10f, 0, 0.075f, 0.060f, a);
        orod(0, -0.10f, 0, 0, -0.02f, 0, 0.022f, 0.022f, a);
        orod(0, -0.02f, 0, 0, 0.12f, 0, 0.045f, 0.085f, a);
        orod(0, 0.12f, 0, 0, 0.124f, 0, 0.072f, 0.072f, b);
        orod(0, 0.035f, 0, 0, 0.060f, 0, 0.068f, 0.074f, b);
        break;
    case O_HAMMER:
        orod(0, -0.20f, 0, 0, 0.12f, 0, 0.022f, 0.022f, a);
        obox(0, 0.15f, 0, 0.19f, 0.085f, 0.085f, b);
        obox(0.10f, 0.15f, 0, 0.02f, 0.095f, 0.095f, tint(b, 1.4f));
        break;
    case O_WRENCH:
        obox(0, -0.01f, 0, 0.045f, 0.28f, 0.018f, a);
        obox(0, 0.15f, 0, 0.10f, 0.05f, 0.022f, a);
        obox(-0.038f, 0.19f, 0, 0.026f, 0.065f, 0.022f, a); obox(0.038f, 0.18f, 0, 0.026f, 0.045f, 0.022f, a);
        obox(0, -0.09f, 0, 0.052f, 0.11f, 0.024f, b);
        break;
    case O_KNIFE:
        obox(0, -0.09f, 0, 0.038f, 0.12f, 0.028f, b);
        obox(0, -0.025f, 0, 0.075f, 0.016f, 0.034f, tint(b, 0.7f));
        obox(0, 0.065f, 0, 0.046f, 0.17f, 0.008f, a);
        orod(0, 0.15f, 0, 0, 0.20f, 0, 0.022f, 0.002f, a);
        break;
    case O_AXE:
        orod(0, -0.23f, 0, 0, 0.19f, 0, 0.022f, 0.020f, b);
        obox(0.045f, 0.14f, 0, 0.11f, 0.075f, 0.032f, a);
        obox(0.115f, 0.14f, 0, 0.032f, 0.125f, 0.014f, tint(a, 1.35f));
        obox(-0.045f, 0.14f, 0, 0.05f, 0.045f, 0.028f, tint(a, 0.75f));
        break;
    case O_BALL:
        oball(0, 0, 0, 0.11f, 0.11f, 0.11f, a);
        oball(0, 0.095f, 0, 0.05f, 0.022f, 0.05f, b);
        oball(0.098f, 0, 0, 0.018f, 0.05f, 0.05f, b); oball(-0.098f, 0, 0, 0.018f, 0.05f, 0.05f, b);
        break;
    case O_BRICK:
        obox(0, 0, 0, 0.13f, 0.25f, 0.095f, a);
        obox(0, 0.055f, 0.050f, 0.055f, 0.055f, 0.006f, b); obox(0, -0.055f, 0.050f, 0.055f, 0.055f, 0.006f, b);
        break;
    case O_CAN:
        orod(0, -0.15f, 0, 0, 0.13f, 0, 0.085f, 0.085f, a);
        orod(0, -0.16f, 0, 0, -0.14f, 0, 0.09f, 0.09f, b); orod(0, 0.12f, 0, 0, 0.14f, 0, 0.09f, 0.09f, b);
        orod(0, 0.14f, 0, 0, 0.18f, 0, 0.030f, 0.022f, b);
        obox(0, 0, 0.086f, 0.08f, 0.09f, 0.006f, b);
        break;
    case O_TOPHAT:
        orod(0, -0.075f, 0, 0, -0.055f, 0, 0.150f, 0.150f, a);              /* rondo */
        orod(0, -0.055f, 0, 0, 0.130f, 0, 0.088f, 0.095f, a);               /* glowka */
        orod(0, -0.050f, 0, 0, -0.012f, 0, 0.092f, 0.093f, b);              /* wstazka */
        oball(0, 0.130f, 0, 0.093f, 0.006f, 0.093f, tint(a, 1.8f));
        break;
    case O_BUCKET:
        orod(0, -0.13f, 0, 0, 0.09f, 0, 0.085f, 0.115f, a);
        orod(0, 0.09f, 0, 0, 0.11f, 0, 0.122f, 0.122f, tint(a, 0.8f));
        orod(0, 0.11f, 0, 0, 0.115f, 0, 0.10f, 0.10f, b);
        orod(-0.115f, 0.09f, 0, -0.07f, 0.20f, 0, 0.008f, 0.008f, tint(a, 1.3f));
        orod(0.115f, 0.09f, 0, 0.07f, 0.20f, 0, 0.008f, 0.008f, tint(a, 1.3f));
        orod(-0.07f, 0.20f, 0, 0.07f, 0.20f, 0, 0.012f, 0.012f, b);
        break;
    case O_PAN:
        orod(0, 0.07f, -0.022f, 0, 0.07f, 0.022f, 0.11f, 0.13f, a);
        orod(0, 0.07f, 0.022f, 0, 0.07f, 0.025f, 0.11f, 0.11f, b);
        obox(0, -0.12f, 0, 0.036f, 0.17f, 0.024f, b);
        break;
    case O_STICK:
        orod(0, -0.28f, 0, 0, 0.28f, 0, 0.020f, 0.020f, a);
        orod(0, 0.20f, 0, 0, 0.29f, 0, 0.023f, 0.023f, b); orod(0, -0.29f, 0, 0, -0.23f, 0, 0.023f, 0.023f, b);
        break;
    case O_CLUB:
        orod(0, -0.21f, 0, 0, 0.02f, 0, 0.020f, 0.028f, a);
        orod(0, 0.02f, 0, 0, 0.15f, 0, 0.028f, 0.060f, a);
        oball(0, 0.16f, 0, 0.062f, 0.062f, 0.062f, b);
        orod(0, -0.22f, 0, 0, -0.19f, 0, 0.030f, 0.030f, b);
        break;
    case O_SHOE:
        oball(0.01f, -0.01f, 0, 0.13f, 0.055f, 0.062f, a);
        oball(-0.065f, 0.045f, 0, 0.062f, 0.085f, 0.058f, a);
        obox(0.012f, -0.065f, 0, 0.25f, 0.022f, 0.11f, b);
        obox(-0.09f, -0.095f, 0, d->sharp >= 2 ? 0.022f : 0.075f, d->sharp >= 2 ? 0.09f : 0.03f, d->sharp >= 2 ? 0.022f : 0.10f, b);
        break;
    case O_BOX:
        obox(0, 0, 0, 0.25f, 0.20f, 0.17f, a);
        obox(0, 0, 0, 0.045f, 0.205f, 0.175f, b);
        obox(0, 0.115f, 0, 0.09f, 0.016f, 0.030f, b);
        break;
    case O_WHEEL:
        oring(0, 0, 0.125f, 0.045f, 14, a);
        orod(0, 0, -0.030f, 0, 0, 0.030f, 0.055f, 0.055f, b);
        for (i = 0; i < 3; i++) orod(0, 0, 0, cosf(i * 2.094f) * 0.11f, sinf(i * 2.094f) * 0.11f, 0, 0.012f, 0.012f, b);
        break;
    case O_PLATE:
        orod(0, 0, -0.018f, 0, 0, 0.018f, 0.15f, 0.15f, a);
        orod(0, 0, 0.018f, 0, 0, 0.024f, 0.055f, 0.055f, b);
        oring(0, 0.02f, 0.115f, 0.010f, 14, b);
        break;
    case O_CONE:
        obox(0, -0.15f, 0, 0.18f, 0.025f, 0.18f, a);
        orod(0, -0.14f, 0, 0, 0.19f, 0, 0.075f, 0.014f, a);
        orod(0, -0.05f, 0, 0, 0.02f, 0, 0.059f, 0.046f, b);
        orod(0, 0.08f, 0, 0, 0.12f, 0, 0.036f, 0.029f, b);
        break;
    case O_FISH:
        oball(0, 0.02f, 0, 0.065f, 0.15f, 0.038f, a);
        oball(0, 0.02f, 0.014f, 0.045f, 0.12f, 0.030f, b);
        orod(0, -0.11f, 0, -0.07f, -0.20f, 0, 0.022f, 0.004f, a); orod(0, -0.11f, 0, 0.07f, -0.20f, 0, 0.022f, 0.004f, a);
        oball(0.025f, 0.11f, 0.034f, 0.012f, 0.012f, 0.008f, rgb(20, 20, 24));
        break;
    case O_BREAD:
        oball(0, 0, 0, 0.085f, 0.16f, 0.075f, a);
        for (i = -1; i <= 1; i++) orod(-0.045f, i * 0.07f - 0.02f, 0.070f, 0.045f, i * 0.07f + 0.02f, 0.070f, 0.010f, 0.010f, b);
        break;
    case O_FRUIT:
        oball(0, -0.01f, 0, 0.105f, 0.095f, 0.105f, a);
        oball(0.02f, 0.055f, 0.02f, 0.07f, 0.045f, 0.07f, b);
        orod(0, 0.07f, 0, 0.025f, 0.14f, 0, 0.010f, 0.006f, rgb(90, 120, 50));
        break;
    case O_SAW:
        obox(0, 0.06f, 0, 0.095f, 0.30f, 0.007f, a);
        for (i = 0; i < 8; i++) orod(0.047f, -0.07f + i * 0.036f, 0, 0.068f, -0.055f + i * 0.036f, 0, 0.010f, 0.001f, a);
        obox(0, -0.13f, 0, 0.12f, 0.085f, 0.030f, b);
        obox(0, -0.13f, 0.001f, 0.055f, 0.035f, 0.034f, tint(b, 0.4f));
        break;
    case O_SHEARS:
        orod(-0.05f, -0.07f, 0, 0.032f, 0.18f, 0, 0.014f, 0.004f, a);
        orod(0.05f, -0.07f, 0, -0.032f, 0.18f, 0, 0.014f, 0.004f, a);
        oring(-0.115f, 0, 0.001f, 0.001f, 3, a);
        orod(-0.05f, -0.07f, 0, -0.075f, -0.17f, 0, 0.018f, 0.018f, b);
        orod(0.05f, -0.07f, 0, 0.075f, -0.17f, 0, 0.018f, 0.018f, b);
        oball(0, 0.035f, 0.012f, 0.014f, 0.014f, 0.014f, tint(a, 0.6f));
        break;
    case O_SLAB:
        obox(0, 0, 0, 0.19f, 0.31f, 0.028f, a);
        obox(0, 0.012f, 0.016f, 0.15f, 0.24f, 0.005f, b);
        break;
    case O_POT:
        orod(0, -0.13f, 0, 0, 0.01f, 0, 0.060f, 0.088f, a);
        orod(0, 0.01f, 0, 0, 0.035f, 0, 0.098f, 0.098f, a);
        if (d->sharp >= 2) {                      /* kaktus */
            orod(0, 0.03f, 0, 0, 0.19f, 0, 0.045f, 0.040f, b);
            oball(0, 0.19f, 0, 0.040f, 0.030f, 0.040f, b);
            orod(0.04f, 0.09f, 0, 0.095f, 0.11f, 0, 0.020f, 0.020f, b); orod(0.095f, 0.11f, 0, 0.095f, 0.17f, 0, 0.020f, 0.018f, b);
        } else {
            oball(0, 0.10f, 0, 0.085f, 0.065f, 0.085f, b);
            oball(0.045f, 0.15f, 0.02f, 0.035f, 0.035f, 0.035f, rgb(230, 60, 90));
            oball(-0.040f, 0.13f, -0.03f, 0.030f, 0.030f, 0.030f, rgb(245, 200, 60));
        }
        break;
    case O_PLUSH:
        oball(0, -0.045f, 0, 0.10f, 0.082f, 0.085f, a);
        oball(0.015f, 0.065f, 0.01f, 0.065f, 0.062f, 0.062f, a);
        orod(0.07f, 0.055f, 0.01f, 0.125f, 0.045f, 0.01f, 0.028f, 0.012f, b);
        oball(0.045f, 0.085f, 0.060f, 0.010f, 0.012f, 0.008f, rgb(15, 15, 18));
        oball(-0.095f, -0.01f, 0, 0.040f, 0.030f, 0.030f, a);
        break;
    case O_DUMBBELL:
        orod(-0.15f, 0, 0, 0.15f, 0, 0, 0.018f, 0.018f, b);
        orod(-0.15f, 0, 0, -0.07f, 0, 0, 0.080f, 0.080f, a); orod(0.07f, 0, 0, 0.15f, 0, 0, 0.080f, 0.080f, a);
        break;
    case O_HELMET:
        oball(0, 0.02f, 0, 0.13f, 0.105f, 0.14f, a);
        orod(0, -0.035f, 0, 0, -0.015f, 0, 0.15f, 0.14f, tint(a, 0.8f));
        orod(0, 0.07f, -0.11f, 0, 0.155f, 0, 0.012f, 0.012f, b); orod(0, 0.155f, 0, 0, 0.07f, 0.11f, 0.012f, 0.012f, b);
        break;
    case O_CHAIN:
        oring(0.085f, 0, 0.060f, 0.014f, 10, a);
        oring(-0.085f, 0, 0.060f, 0.014f, 10, a);
        orod(0, 0.03f, 0, 0.018f, 0, 0, 0.012f, 0.012f, b); orod(0.018f, 0, 0, 0, -0.03f, 0, 0.012f, 0.012f, b);
        break;
    case O_LANTERN:
        orod(0, -0.13f, 0, 0, -0.09f, 0, 0.085f, 0.085f, a);
        orod(0, -0.09f, 0, 0, 0.07f, 0, 0.055f, 0.055f, b);
        orod(0, 0.07f, 0, 0, 0.12f, 0, 0.085f, 0.045f, a);
        for (i = 0; i < 4; i++) orod(cosf(i * 1.5708f) * 0.065f, -0.09f, sinf(i * 1.5708f) * 0.065f, cosf(i * 1.5708f) * 0.065f, 0.07f, sinf(i * 1.5708f) * 0.065f, 0.007f, 0.007f, a);
        oring(0.15f, 0, 0.045f, 0.007f, 8, a);
        break;
    case O_STAR:
        for (i = 0; i < 4; i++) orod(0, 0, 0, cosf(i * 1.5708f) * 0.14f, sinf(i * 1.5708f) * 0.14f, 0, 0.032f, 0.001f, a);
        orod(0, 0, -0.012f, 0, 0, 0.012f, 0.042f, 0.042f, b);
        break;
    case O_SYRINGE:
        orod(0, -0.07f, 0, 0, 0.09f, 0, 0.030f, 0.030f, a);
        orod(0, -0.06f, 0, 0, 0.02f, 0, 0.031f, 0.031f, b);
        orod(0, -0.15f, 0, 0, -0.07f, 0, 0.012f, 0.012f, tint(a, 0.8f));
        obox(0, -0.155f, 0, 0.07f, 0.014f, 0.03f, tint(a, 0.8f));
        orod(0, 0.09f, 0, 0, 0.19f, 0, 0.004f, 0.002f, rgb(170, 175, 185));
        break;
    case O_PILLOW:
        oball(0, 0, 0, 0.15f, 0.13f, 0.075f, a);
        oball(0, 0, 0.065f, 0.045f, 0.045f, 0.018f, b);
        for (i = 0; i < 4; i++) oball(i & 1 ? 0.12f : -0.12f, i & 2 ? 0.10f : -0.10f, 0, 0.040f, 0.040f, 0.030f, tint(a, 0.9f));
        break;
    case O_FORK:
        orod(0, -0.28f, 0, 0, 0.12f, 0, 0.018f, 0.018f, b);
        obox(0, 0.125f, 0, 0.14f, 0.022f, 0.022f, a);
        for (i = -1; i <= 1; i++) orod(i * 0.062f, 0.125f, 0, i * 0.062f, 0.28f, 0, 0.011f, 0.002f, a);
        break;
    case O_RACKET:
        oring(0.09f, 0, 0.10f, 0.014f, 14, a);
        for (i = -2; i <= 2; i++) {
            float x = i * 0.034f, h = sqrtf(0.0095f - x * x);
            orod(x, 0.09f - h, 0, x, 0.09f + h, 0, 0.002f, 0.002f, b);
            orod(-h, 0.09f + x, 0, h, 0.09f + x, 0, 0.002f, 0.002f, b);
        }
        orod(0, -0.20f, 0, 0, -0.01f, 0, 0.020f, 0.016f, tint(a, 0.55f));
        break;
    case O_CROSS:                                  /* krzyz na drzewcu */
        orod(0, -0.27f, 0, 0, 0.16f, 0, 0.018f, 0.018f, a);
        obox(0, 0.20f, 0, 0.032f, 0.18f, 0.028f, a); obox(0, 0.22f, 0, 0.14f, 0.032f, 0.028f, a);
        oball(0, 0.22f, 0.016f, 0.020f, 0.020f, 0.010f, b);
        oball(0, 0.30f, 0, 0.018f, 0.018f, 0.018f, b); oball(-0.075f, 0.22f, 0, 0.016f, 0.016f, 0.016f, b); oball(0.075f, 0.22f, 0, 0.016f, 0.016f, 0.016f, b);
        break;
    case O_KEY:
        orod(0, -0.07f, 0, 0, 0.20f, 0, 0.018f, 0.018f, a);
        oring(-0.14f, 0, 0.065f, 0.016f, 14, a);
        obox(0.045f, 0.18f, 0, 0.09f, 0.030f, 0.020f, a); obox(0.035f, 0.12f, 0, 0.07f, 0.028f, 0.020f, a);
        oball(0, -0.07f, 0, 0.030f, 0.018f, 0.030f, b);
        break;
    case O_SWORD:                                  /* dluga klinga z jelcem */
        orod(0, -0.17f, 0, 0, -0.06f, 0, 0.018f, 0.018f, b);
        oball(0, -0.175f, 0, 0.026f, 0.022f, 0.026f, tint(b, 1.2f));
        obox(0, -0.055f, 0, 0.11f, 0.018f, 0.034f, b);
        obox(0, 0.095f, 0, 0.038f, 0.29f, 0.008f, a);
        orod(0, 0.23f, 0, 0, 0.30f, 0, 0.019f, 0.001f, a);
        obox(0, 0.09f, 0.0046f, 0.008f, 0.26f, 0.001f, tint(a, 0.65f)); obox(0, 0.09f, -0.0046f, 0.008f, 0.26f, 0.001f, tint(a, 0.65f));
        break;
    case O_BROOM:                                  /* drzewce i wlosie (albo zeby) */
        orod(0, -0.27f, 0, 0, 0.14f, 0, 0.016f, 0.016f, b);
        obox(0, 0.15f, 0, 0.16f, 0.040f, 0.050f, tint(b, 0.7f));
        for (i = -4; i <= 4; i++) {
            orod(i * 0.018f, 0.17f, 0.012f, i * 0.024f, 0.27f, 0.016f, 0.008f, 0.003f, a);
            orod(i * 0.018f, 0.17f, -0.012f, i * 0.024f, 0.265f, -0.016f, 0.008f, 0.003f, tint(a, 0.8f));
        }
        break;
    case O_UMBRELLA:                               /* zlozony parasol z hakiem */
        orod(0, -0.22f, 0, 0, 0.28f, 0, 0.008f, 0.006f, rgb(150, 155, 165));
        orod(0, -0.09f, 0, 0, 0.02f, 0, 0.020f, 0.052f, a);
        orod(0, 0.02f, 0, 0, 0.23f, 0, 0.052f, 0.008f, a);
        orod(0, 0.00f, 0, 0, 0.03f, 0, 0.053f, 0.053f, b);
        orod(0, -0.22f, 0, 0.035f, -0.25f, 0, 0.016f, 0.016f, b); orod(0.035f, -0.25f, 0, 0.06f, -0.20f, 0, 0.016f, 0.014f, b);
        break;
    case O_SPOON:                                  /* chochla, trzepaczka, walek na drazku */
        orod(0, -0.24f, 0, 0, 0.12f, 0, 0.013f, 0.013f, b);
        oball(0, 0.17f, 0, 0.065f, 0.065f, 0.045f, a);
        oball(0, 0.17f, 0.030f, 0.048f, 0.048f, 0.020f, tint(a, 0.55f));
        orod(0, -0.24f, 0, 0, -0.12f, 0, 0.019f, 0.019f, b);
        break;
    case O_SHOVEL:
        orod(0, -0.23f, 0, 0, 0.09f, 0, 0.018f, 0.018f, b);
        orod(-0.05f, -0.26f, 0, 0.05f, -0.26f, 0, 0.016f, 0.016f, b);
        orod(0, -0.26f, 0, 0, -0.22f, 0, 0.018f, 0.018f, b);
        obox(0, 0.155f, 0, 0.12f, 0.14f, 0.014f, a);
        orod(0, 0.22f, 0, 0, 0.28f, 0, 0.055f, 0.006f, a);
        orod(0, 0.07f, 0, 0, 0.12f, 0, 0.022f, 0.030f, tint(a, 0.75f));
        break;
    case O_PICKAXE:
        orod(0, -0.24f, 0, 0, 0.19f, 0, 0.022f, 0.020f, b);
        obox(0, 0.17f, 0, 0.07f, 0.050f, 0.040f, a);
        orod(0.03f, 0.175f, 0, 0.17f, 0.12f, 0, 0.022f, 0.002f, a);
        orod(-0.03f, 0.175f, 0, -0.17f, 0.12f, 0, 0.022f, 0.002f, tint(a, 1.2f));
        break;
    case O_PEN:
        orod(0, -0.11f, 0, 0, 0.07f, 0, 0.020f, 0.020f, a);
        orod(0, 0.07f, 0, 0, 0.13f, 0, 0.018f, 0.002f, b);
        orod(0, -0.12f, 0, 0, -0.04f, 0, 0.022f, 0.022f, b);
        obox(0.022f, -0.07f, 0, 0.006f, 0.08f, 0.008f, tint(a, 1.4f));
        break;
    case O_DRILL:                                  /* chwyt w pionie, korpus skosnie do przodu */
        obox(0, -0.07f, 0, 0.045f, 0.14f, 0.045f, b);
        obox(0, -0.15f, 0, 0.080f, 0.045f, 0.075f, tint(b, 0.7f));           /* akumulator */
        orod(0.07f, 0.045f, 0.055f, -0.07f, 0.045f, -0.055f, 0.050f, 0.046f, a);
        orod(-0.07f, 0.045f, -0.055f, -0.105f, 0.045f, -0.083f, 0.028f, 0.020f, rgb(120, 124, 134));
        orod(-0.105f, 0.045f, -0.083f, -0.200f, 0.045f, -0.158f, 0.009f, 0.003f, rgb(200, 204, 212));
        break;
    case O_HOOK:                                   /* pret z zagietym koncem: pastoral, lom, bosak, sierp */
        orod(0, -0.27f, 0, 0, 0.17f, 0, 0.018f, 0.018f, a);
        orod(0, 0.17f, 0, 0.025f, 0.235f, 0, 0.018f, 0.018f, a); orod(0.025f, 0.235f, 0, 0.085f, 0.250f, 0, 0.018f, 0.016f, a);
        orod(0.085f, 0.250f, 0, 0.125f, 0.200f, 0, 0.016f, 0.012f, a); orod(0.125f, 0.200f, 0, 0.110f, 0.140f, 0, 0.012f, 0.003f, a);
        orod(0, -0.27f, 0, 0, -0.15f, 0, 0.022f, 0.022f, b);
        break;
    case O_PADDLE:                                 /* plaska tarcza na rekojesci: lizak, wioslo, lopata piekarska */
        orod(0, -0.24f, 0, 0, 0.05f, 0, 0.016f, 0.016f, tint(b, 0.8f));
        orod(0, 0.14f, -0.012f, 0, 0.14f, 0.012f, 0.100f, 0.100f, a);
        orod(0, 0.14f, 0.012f, 0, 0.14f, 0.016f, 0.062f, 0.062f, b);
        orod(0, 0.14f, -0.016f, 0, 0.14f, -0.012f, 0.062f, 0.062f, b);
        break;
    case O_MUG:                                    /* kubek z uchem */
        orod(0, -0.095f, 0, 0, 0.085f, 0, 0.070f, 0.072f, a);
        orod(0, 0.085f, 0, 0, 0.088f, 0, 0.058f, 0.058f, rgb(90, 55, 30));
        orod(0.068f, 0.045f, 0, 0.115f, 0.028f, 0, 0.013f, 0.013f, a); orod(0.115f, 0.028f, 0, 0.115f, -0.030f, 0, 0.013f, 0.013f, a);
        orod(0.115f, -0.030f, 0, 0.068f, -0.052f, 0, 0.013f, 0.013f, a);
        orod(0, -0.035f, 0, 0, 0.025f, 0, 0.073f, 0.073f, b);
        break;
    case O_CROWN:
        orod(0, -0.07f, 0, 0, 0.01f, 0, 0.100f, 0.108f, a);
        orod(0, 0.010f, 0, 0, 0.012f, 0, 0.088f, 0.088f, b);                  /* aksamit w srodku */
        for (i = 0; i < 8; i++) {
            float c = cosf(i * 0.7854f), s = sinf(i * 0.7854f);
            orod(c * 0.098f, 0.0f, s * 0.098f, c * 0.116f, 0.105f, s * 0.116f, 0.024f, 0.004f, a);
            oball(c * 0.116f, 0.11f, s * 0.116f, 0.014f, 0.014f, 0.014f, tint(a, 1.3f));
            oball(c * 0.106f, -0.030f, s * 0.106f, 0.014f, 0.018f, 0.014f, i & 1 ? b : rgb(40, 110, 200));
        }
        break;
    case O_MITRE:
        orod(0, -0.13f, 0, 0, 0.02f, 0, 0.085f, 0.100f, a);
        orod(0, 0.02f, 0, 0, 0.20f, 0, 0.100f, 0.004f, a);
        orod(0, -0.13f, 0, 0, -0.095f, 0, 0.088f, 0.093f, b);
        obox(0, -0.01f, 0.098f, 0.020f, 0.17f, 0.004f, b); obox(0, 0.015f, 0.100f, 0.075f, 0.020f, 0.004f, b);
        break;
    case O_STETHO:
        orod(-0.07f, 0.19f, 0, -0.075f, 0.08f, 0, 0.009f, 0.009f, b); orod(0.07f, 0.19f, 0, 0.075f, 0.08f, 0, 0.009f, 0.009f, b);
        oball(-0.062f, 0.20f, 0, 0.016f, 0.016f, 0.016f, a); oball(0.062f, 0.20f, 0, 0.016f, 0.016f, 0.016f, a);
        orod(-0.075f, 0.08f, 0, 0, 0.01f, 0, 0.013f, 0.013f, a); orod(0.075f, 0.08f, 0, 0, 0.01f, 0, 0.013f, 0.013f, a);
        orod(0, 0.01f, 0, 0, -0.13f, 0, 0.015f, 0.015f, a);
        orod(0, -0.17f, -0.012f, 0, -0.17f, 0.012f, 0.050f, 0.050f, b);
        orod(0, -0.17f, 0.012f, 0, -0.17f, 0.016f, 0.034f, 0.034f, rgb(235, 238, 244));
        break;
    case O_NUNCHAKU:
        orod(-0.05f, -0.22f, 0, -0.025f, 0.10f, 0, 0.022f, 0.019f, a);
        orod(0.13f, -0.14f, 0, 0.060f, 0.14f, 0, 0.022f, 0.019f, a);
        orod(-0.025f, 0.10f, 0, -0.005f, 0.17f, 0, 0.007f, 0.007f, b); orod(-0.005f, 0.17f, 0, 0.040f, 0.185f, 0, 0.007f, 0.007f, b);
        orod(0.040f, 0.185f, 0, 0.060f, 0.14f, 0, 0.007f, 0.007f, b);
        break;
    case O_ROSARY:
        for (i = 0; i < 20; i++) oball(cosf(i * 0.31416f) * 0.080f, 0.075f + sinf(i * 0.31416f) * 0.105f, 0, 0.014f, 0.014f, 0.014f, a);
        for (i = 1; i <= 3; i++) oball(0, -0.030f - i * 0.025f, 0, 0.012f, 0.012f, 0.012f, a);
        obox(0, -0.15f, 0, 0.016f, 0.085f, 0.012f, b); obox(0, -0.133f, 0, 0.055f, 0.016f, 0.012f, b);
        break;
    case O_HEADPHONES:
        for (i = 0; i < 8; i++) {
            float t0 = i * PI / 8, t1 = (i + 1) * PI / 8;
            orod(cosf(t0) * 0.11f, sinf(t0) * 0.14f, 0, cosf(t1) * 0.11f, sinf(t1) * 0.14f, 0, 0.016f, 0.016f, a);
        }
        for (i = -1; i <= 1; i += 2) {
            orod(i * 0.085f, -0.015f, 0, i * 0.140f, -0.015f, 0, 0.058f, 0.058f, a);
            orod(i * 0.140f, -0.015f, 0, i * 0.146f, -0.015f, 0, 0.034f, 0.034f, b);
        }
        break;
    case O_GAMEPAD:
        obox(0, 0.02f, 0, 0.21f, 0.10f, 0.045f, a);
        oball(-0.10f, -0.025f, 0, 0.045f, 0.080f, 0.032f, a); oball(0.10f, -0.025f, 0, 0.045f, 0.080f, 0.032f, a);
        obox(-0.065f, 0.025f, 0.026f, 0.050f, 0.016f, 0.008f, tint(a, 2.6f)); obox(-0.065f, 0.025f, 0.026f, 0.016f, 0.050f, 0.008f, tint(a, 2.6f));
        oball(0.065f, 0.048f, 0.026f, 0.011f, 0.011f, 0.007f, b); oball(0.065f, 0.002f, 0.026f, 0.011f, 0.011f, 0.007f, rgb(60, 200, 90));
        oball(0.042f, 0.025f, 0.026f, 0.011f, 0.011f, 0.007f, rgb(70, 140, 240)); oball(0.088f, 0.025f, 0.026f, 0.011f, 0.011f, 0.007f, rgb(245, 200, 60));
        break;
    case O_CENSER:                                 /* kadzielnica na lancuszkach, z dymem */
        oring(0.17f, 0, 0.025f, 0.006f, 8, a);
        for (i = -1; i <= 1; i++) orod(0, 0.145f, 0, i * 0.068f, -0.03f, i ? 0 : 0.068f, 0.004f, 0.004f, tint(a, 1.3f));
        oball(0, -0.09f, 0, 0.085f, 0.062f, 0.085f, a);
        orod(0, -0.07f, 0, 0, -0.05f, 0, 0.090f, 0.090f, tint(a, 0.7f));
        orod(0, -0.05f, 0, 0, 0.025f, 0, 0.070f, 0.018f, a); oball(0, 0.03f, 0, 0.016f, 0.016f, 0.016f, a);
        for (i = 0; i < 5; i++) oball(cosf(i * 1.2566f) * 0.083f, -0.095f, sinf(i * 1.2566f) * 0.083f, 0.014f, 0.014f, 0.014f, rgb(255, 130, 40));
        orod(0, -0.15f, 0, 0, -0.17f, 0, 0.030f, 0.055f, a);
        oball(0.07f, 0.04f, 0.04f, 0.030f, 0.030f, 0.030f, rgb(214, 214, 220)); oball(0.10f, 0.10f, 0.02f, 0.042f, 0.036f, 0.030f, rgb(196, 198, 206));
        break;
    case O_ASPERGIL:                               /* kropidlo: trzonek, dziurkowana kula, krople */
        orod(0, -0.20f, 0, 0, 0.09f, 0, 0.018f, 0.014f, a); orod(0, -0.22f, 0, 0, -0.19f, 0, 0.026f, 0.026f, b);
        oball(0, 0.14f, 0, 0.055f, 0.058f, 0.055f, b);
        for (i = 0; i < 6; i++) oball(cosf(i * 1.047f) * 0.050f, 0.14f + (i & 1 ? 0.025f : -0.02f), sinf(i * 1.047f) * 0.050f, 0.010f, 0.010f, 0.010f, rgb(40, 40, 46));
        for (i = 0; i < 5; i++) oball((i - 2) * 0.045f, 0.225f + (i & 1) * 0.035f, 0.02f, 0.010f, 0.016f, 0.010f, rgb(110, 180, 250));
        break;
    case O_CANDELABRA:                             /* swiecznik trojramienny z plomieniami */
        orod(0, -0.19f, 0, 0, -0.16f, 0, 0.085f, 0.040f, a); orod(0, -0.17f, 0, 0, 0.04f, 0, 0.018f, 0.018f, a);
        orod(-0.11f, 0.04f, 0, 0.11f, 0.04f, 0, 0.012f, 0.012f, a); oball(0, -0.05f, 0, 0.032f, 0.026f, 0.032f, a);
        for (i = -1; i <= 1; i++) {
            float x = i * 0.11f, top = i ? 0.14f : 0.18f;
            orod(x, 0.04f, 0, x, 0.07f, 0, 0.010f, 0.026f, a);
            orod(x, 0.07f, 0, x, top, 0, 0.016f, 0.016f, rgb(240, 234, 214));
            oball(x, top + 0.028f, 0, 0.016f, 0.030f, 0.016f, rgb(255, 170, 40)); oball(x, top + 0.020f, 0.012f, 0.008f, 0.014f, 0.008f, rgb(255, 240, 150));
        }
        break;
    case O_SCEPTRE:                                /* berlo: jablko z krzyzykiem na zdobionym drzewcu */
        orod(0, -0.22f, 0, 0, 0.13f, 0, 0.016f, 0.016f, a);
        for (i = 0; i < 3; i++) orod(0, -0.15f + i * 0.10f, 0, 0, -0.13f + i * 0.10f, 0, 0.027f, 0.027f, a);
        oball(0, 0.18f, 0, 0.055f, 0.055f, 0.055f, b); orod(0, 0.17f, 0, 0, 0.19f, 0, 0.060f, 0.060f, a);
        for (i = 0; i < 4; i++) orod(cosf(i * 1.5708f) * 0.02f, 0.12f, sinf(i * 1.5708f) * 0.02f, cosf(i * 1.5708f) * 0.062f, 0.165f, sinf(i * 1.5708f) * 0.062f, 0.008f, 0.006f, a);
        obox(0, 0.265f, 0, 0.012f, 0.060f, 0.012f, a); obox(0, 0.275f, 0, 0.042f, 0.012f, 0.012f, a);
        oball(0, -0.23f, 0, 0.026f, 0.020f, 0.026f, a);
        break;
    case O_FAN:                                    /* rozlozony wachlarz */
        for (i = 0; i < 9; i++) {
            float t = -1.1f + i * 0.275f;
            glPushMatrix(); glTranslatef(0, -0.12f, 0); glRotatef(-t * 57.3f, 0, 0, 1);
            obox(0, 0.185f, i * 0.0012f, 0.060f, 0.17f, 0.003f, i & 1 ? a : tint(a, 1.3f));
            orod(0, 0, 0.004f, 0, 0.27f, 0.006f, 0.005f, 0.003f, b);
            glPopMatrix();
        }
        oball(0, -0.12f, 0.008f, 0.018f, 0.018f, 0.012f, b); orod(0, -0.12f, 0, 0.01f, -0.20f, 0, 0.006f, 0.014f, rgb(220, 40, 60));
        break;
    case O_MIRROR:                                 /* reczne lusterko */
        orod(0, -0.20f, 0, 0, -0.02f, 0, 0.022f, 0.016f, a); oball(0, -0.20f, 0, 0.026f, 0.020f, 0.026f, a);
        oball(0, 0.09f, 0, 0.11f, 0.13f, 0.020f, a);
        oball(0, 0.09f, 0.014f, 0.085f, 0.105f, 0.012f, b);
        orod(-0.045f, 0.07f, 0.028f, 0.010f, 0.15f, 0.028f, 0.006f, 0.006f, rgb(255, 255, 255));
        oball(0, 0.225f, 0, 0.022f, 0.022f, 0.016f, a);
        break;
    case O_TORCH:                                  /* latarka ze snopem swiatla */
        orod(0, -0.17f, 0, 0, 0.05f, 0, 0.030f, 0.030f, a);
        orod(0, 0.05f, 0, 0, 0.12f, 0, 0.032f, 0.062f, a); orod(0, 0.12f, 0, 0, 0.14f, 0, 0.064f, 0.064f, tint(a, 1.8f));
        orod(0, 0.14f, 0, 0, 0.145f, 0, 0.050f, 0.050f, rgb(255, 250, 200));
        for (i = -2; i <= 2; i++) orod(i * 0.020f, 0.17f, 0, i * 0.062f, 0.27f, 0, 0.004f, 0.002f, rgb(255, 235, 130));
        obox(0, -0.03f, 0.031f, 0.018f, 0.040f, 0.008f, rgb(220, 50, 40));
        for (i = 0; i < 4; i++) orod(0, -0.16f + i * 0.022f, 0, 0, -0.15f + i * 0.022f, 0, 0.034f, 0.034f, tint(a, 2.2f));
        break;
    case O_TASER:                                  /* paralizator z iskra miedzy elektrodami */
        obox(0, -0.07f, 0, 0.075f, 0.16f, 0.05f, a); obox(0, 0.04f, 0, 0.11f, 0.075f, 0.055f, a);
        obox(0, 0.04f, 0.029f, 0.11f, 0.022f, 0.004f, b);
        obox(-0.04f, 0.10f, 0, 0.016f, 0.055f, 0.016f, rgb(200, 204, 214)); obox(0.04f, 0.10f, 0, 0.016f, 0.055f, 0.016f, rgb(200, 204, 214));
        orod(-0.04f, 0.125f, 0, -0.008f, 0.150f, 0, 0.005f, 0.005f, rgb(120, 220, 255)); orod(-0.008f, 0.150f, 0, 0.006f, 0.120f, 0, 0.005f, 0.005f, rgb(190, 245, 255));
        orod(0.006f, 0.120f, 0, 0.040f, 0.128f, 0, 0.005f, 0.005f, rgb(120, 220, 255));
        obox(0, -0.04f, 0.028f, 0.026f, 0.030f, 0.008f, rgb(220, 50, 40));
        break;
    case O_STOP:                                   /* lizak: czerwony krag, biale pole, czerwony napis-pasek */
        orod(0, -0.24f, 0, 0, 0.05f, 0, 0.016f, 0.016f, rgb(236, 236, 240));
        orod(0, -0.24f, 0, 0, -0.14f, 0, 0.020f, 0.020f, rgb(30, 30, 34));
        orod(0, 0.15f, -0.010f, 0, 0.15f, 0.010f, 0.115f, 0.115f, rgb(210, 34, 38));
        orod(0, 0.15f, 0.010f, 0, 0.15f, 0.014f, 0.092f, 0.092f, rgb(246, 246, 248));
        orod(0, 0.15f, 0.014f, 0, 0.15f, 0.017f, 0.066f, 0.066f, rgb(210, 34, 38));
        obox(0, 0.15f, 0.019f, 0.10f, 0.026f, 0.003f, rgb(250, 250, 250));
        break;
    case O_STOCK:                                  /* kolba karabinu */
        obox(0, -0.15f, 0, 0.048f, 0.10f, 0.034f, rgb(70, 74, 84));          /* komora */
        orod(0, -0.22f, 0, 0, -0.18f, 0, 0.016f, 0.016f, rgb(70, 74, 84));
        obox(0.012f, -0.04f, 0, 0.060f, 0.13f, 0.040f, a);
        obox(0.030f, 0.08f, 0, 0.095f, 0.14f, 0.044f, a); obox(0.045f, 0.18f, 0, 0.12f, 0.07f, 0.046f, a);
        obox(0.045f, 0.222f, 0, 0.128f, 0.020f, 0.050f, rgb(40, 40, 46));
        orod(-0.028f, -0.12f, 0, -0.055f, -0.07f, 0, 0.007f, 0.007f, b); orod(-0.055f, -0.07f, 0, -0.022f, -0.04f, 0, 0.007f, 0.007f, b);
        break;
    case O_EXTING:                                 /* gasnica: butla, zawor, dzwignia, waz */
        orod(0, -0.17f, 0, 0, 0.09f, 0, 0.075f, 0.075f, a); oball(0, 0.09f, 0, 0.075f, 0.040f, 0.075f, a);
        orod(0, 0.12f, 0, 0, 0.16f, 0, 0.028f, 0.028f, rgb(190, 194, 204));
        obox(0.02f, 0.18f, 0, 0.11f, 0.022f, 0.030f, b); obox(0.03f, 0.145f, 0, 0.09f, 0.016f, 0.026f, b);
        orod(-0.02f, 0.14f, 0, -0.10f, 0.12f, 0.02f, 0.014f, 0.014f, b); orod(-0.10f, 0.12f, 0.02f, -0.105f, -0.04f, 0.05f, 0.014f, 0.014f, b);
        orod(-0.105f, -0.04f, 0.05f, -0.11f, -0.11f, 0.07f, 0.016f, 0.028f, b);
        obox(0, -0.04f, 0.074f, 0.080f, 0.11f, 0.006f, rgb(242, 240, 232)); obox(0, -0.015f, 0.079f, 0.050f, 0.028f, 0.003f, a);
        oball(0.028f, 0.135f, 0.028f, 0.018f, 0.018f, 0.010f, rgb(250, 250, 250));
        break;
    case O_NOZZLE:                                 /* pradownica z wezem i strumieniem wody */
        orod(0, -0.17f, 0, 0, -0.10f, 0, 0.055f, 0.055f, b); orod(-0.05f, -0.22f, 0, 0, -0.17f, 0, 0.040f, 0.045f, rgb(220, 205, 165));
        orod(0, -0.10f, 0, 0, 0.09f, 0, 0.048f, 0.024f, a); orod(0, 0.09f, 0, 0, 0.12f, 0, 0.032f, 0.032f, b);
        orod(0.045f, -0.06f, 0, 0.10f, -0.03f, 0, 0.012f, 0.012f, b); orod(0.10f, -0.03f, 0, 0.095f, 0.04f, 0, 0.012f, 0.012f, b); orod(0.095f, 0.04f, 0, 0.03f, 0.05f, 0, 0.012f, 0.012f, b);
        for (i = -2; i <= 2; i++) orod(0, 0.13f, 0, i * 0.040f, 0.25f, 0, 0.010f, 0.004f, rgb(120, 190, 250));
        break;
    case O_PROP:                                   /* lopata smigla: piasta i skrecona lopata z zolta koncowka */
        orod(0, -0.20f, -0.03f, 0, -0.20f, 0.03f, 0.050f, 0.050f, rgb(180, 184, 196)); orod(0, -0.20f, 0.03f, 0, -0.20f, 0.07f, 0.030f, 0.004f, rgb(180, 184, 196));
        oball(0, -0.03f, 0, 0.040f, 0.16f, 0.012f, a); oball(0.012f, 0.11f, 0, 0.062f, 0.17f, 0.010f, a);
        oball(0.014f, 0.235f, 0.002f, 0.050f, 0.050f, 0.013f, b);
        break;
    case O_YOKE:                                   /* wolant samolotu */
        orod(0, -0.17f, 0, 0, 0.0f, 0, 0.024f, 0.024f, rgb(150, 154, 166));
        obox(0, 0.01f, 0, 0.16f, 0.055f, 0.045f, a);
        for (i = -1; i <= 1; i += 2) {
            orod(i * 0.08f, 0.01f, 0, i * 0.14f, 0.04f, 0, 0.022f, 0.022f, a);
            orod(i * 0.14f, 0.04f, 0, i * 0.135f, 0.17f, 0, 0.026f, 0.022f, a);
            oball(i * 0.13f, 0.18f, 0.01f, 0.016f, 0.016f, 0.016f, b);
        }
        orod(0, 0.01f, 0.022f, 0, 0.01f, 0.028f, 0.024f, 0.024f, rgb(215, 175, 60));
        break;
    case O_DEFIB:                                  /* dwie lyzki defibrylatora z kablami i blyskawica */
        for (i = -1; i <= 1; i += 2) {
            obox(i * 0.085f, -0.01f, 0, 0.11f, 0.14f, 0.035f, a); obox(i * 0.085f, -0.01f, 0.022f, 0.085f, 0.11f, 0.008f, b);
            orod(i * 0.085f - 0.04f, 0.095f, 0, i * 0.085f + 0.04f, 0.095f, 0, 0.018f, 0.018f, rgb(30, 30, 34));
            orod(i * 0.085f - 0.035f, 0.06f, 0, i * 0.085f - 0.035f, 0.095f, 0, 0.012f, 0.012f, a); orod(i * 0.085f + 0.035f, 0.06f, 0, i * 0.085f + 0.035f, 0.095f, 0, 0.012f, 0.012f, a);
            orod(i * 0.085f, -0.08f, 0, i * 0.02f, -0.18f, 0, 0.008f, 0.008f, rgb(40, 40, 46));
        }
        orod(0.02f, 0.21f, 0, -0.025f, 0.16f, 0, 0.010f, 0.010f, rgb(255, 215, 40)); orod(-0.025f, 0.16f, 0, 0.02f, 0.17f, 0, 0.010f, 0.010f, rgb(255, 215, 40));
        orod(0.02f, 0.17f, 0, -0.02f, 0.12f, 0, 0.010f, 0.003f, rgb(255, 215, 40));
        break;
    case O_BOARD:                                  /* deska ortopedyczna z uchwytami i pasami */
        obox(0, 0, 0, 0.16f, 0.50f, 0.026f, a); oball(0, 0.25f, 0, 0.08f, 0.045f, 0.013f, a); oball(0, -0.25f, 0, 0.08f, 0.045f, 0.013f, a);
        for (i = -2; i <= 2; i++) { obox(-0.052f, i * 0.095f, 0.015f, 0.022f, 0.055f, 0.003f, rgb(60, 52, 20)); obox(0.052f, i * 0.095f, 0.015f, 0.022f, 0.055f, 0.003f, rgb(60, 52, 20)); }
        for (i = -1; i <= 1; i++) { obox(0, i * 0.14f - 0.02f, 0.020f, 0.175f, 0.026f, 0.006f, b); obox(0, i * 0.14f - 0.02f, 0.025f, 0.034f, 0.034f, 0.006f, rgb(200, 40, 36)); }
        break;
    case O_CYL:                                    /* butla na gaz: smukla, kopulka, zawor z pokretlem i manometr */
        orod(0, -0.19f, 0, 0, 0.09f, 0, 0.062f, 0.062f, a); oball(0, 0.09f, 0, 0.062f, 0.050f, 0.062f, b);
        orod(0, -0.20f, 0, 0, -0.18f, 0, 0.066f, 0.066f, tint(a, 0.7f)); orod(0, 0.02f, 0, 0, 0.055f, 0, 0.064f, 0.064f, b);
        orod(0, 0.13f, 0, 0, 0.18f, 0, 0.018f, 0.018f, rgb(215, 175, 60)); orod(0, 0.19f, 0, 0, 0.205f, 0, 0.040f, 0.040f, rgb(30, 30, 34));
        orod(0.015f, 0.155f, 0, 0.060f, 0.155f, 0, 0.010f, 0.010f, rgb(215, 175, 60));
        orod(0.070f, 0.155f, -0.008f, 0.070f, 0.155f, 0.012f, 0.030f, 0.030f, rgb(190, 194, 204)); orod(0.070f, 0.155f, 0.012f, 0.070f, 0.155f, 0.015f, 0.022f, 0.022f, rgb(246, 246, 248));
        break;
    case O_CLEAVER:                                /* tasak: prostokatne ostrze z otworem */
        orod(0, -0.19f, 0, 0, -0.05f, 0, 0.024f, 0.022f, b);
        for (i = 0; i < 3; i++) oball(0, -0.165f + i * 0.04f, 0.022f, 0.008f, 0.008f, 0.004f, rgb(200, 204, 214));
        obox(0.040f, 0.07f, 0, 0.15f, 0.22f, 0.012f, a);
        obox(0.118f, 0.07f, 0, 0.008f, 0.22f, 0.006f, tint(a, 1.3f)); obox(0.040f, 0.178f, 0, 0.15f, 0.012f, 0.016f, tint(a, 0.7f));
        orod(0.075f, 0.14f, -0.008f, 0.075f, 0.14f, 0.008f, 0.016f, 0.016f, rgb(40, 40, 46));
        break;
    case O_TROWEL:                                 /* kielnia: trojkatna blacha i gieta szyjka */
        orod(0, -0.20f, 0, 0, -0.09f, 0, 0.024f, 0.026f, b);
        orod(0, -0.09f, 0, 0, -0.05f, 0.04f, 0.009f, 0.009f, rgb(110, 114, 124)); orod(0, -0.05f, 0.04f, 0, 0.0f, 0.01f, 0.009f, 0.009f, rgb(110, 114, 124));
        for (i = 0; i < 9; i++) obox(0, -0.01f + i * 0.026f, 0, 0.15f * (1 - i / 9.5f), 0.027f, 0.008f, a);
        oball(0.01f, 0.03f, 0.008f, 0.040f, 0.030f, 0.008f, rgb(150, 144, 136));
        break;
    case O_LEVEL:                                  /* poziomica z libellami */
        obox(0, 0, 0, 0.060f, 0.52f, 0.030f, a);
        obox(0, 0.255f, 0, 0.066f, 0.022f, 0.036f, b); obox(0, -0.255f, 0, 0.066f, 0.022f, 0.036f, b);
        for (i = -1; i <= 1; i++) {
            obox(0, i * 0.15f, 0.016f, 0.044f, 0.070f, 0.004f, rgb(40, 40, 46));
            orod(i ? -0.020f : 0, i * 0.15f - (i ? 0 : 0.026f), 0.022f, i ? 0.020f : 0, i * 0.15f + (i ? 0 : 0.026f), 0.022f, 0.010f, 0.010f, rgb(180, 240, 90));
            oball(0, i * 0.15f, 0.031f, 0.007f, 0.007f, 0.003f, rgb(240, 255, 220));
        }
        break;
    case O_SCREWD:                                 /* wkretak: gruba rekojesc w paski i cienki grot */
        orod(0, -0.18f, 0, 0, -0.02f, 0, 0.034f, 0.034f, b); oball(0, -0.18f, 0, 0.034f, 0.024f, 0.034f, b);
        orod(0, -0.13f, 0, 0, -0.11f, 0, 0.036f, 0.036f, rgb(240, 200, 40)); orod(0, -0.09f, 0, 0, -0.07f, 0, 0.036f, 0.036f, rgb(240, 200, 40));
        orod(0, -0.02f, 0, 0, 0.01f, 0, 0.034f, 0.016f, b);
        orod(0, 0.01f, 0, 0, 0.16f, 0, 0.009f, 0.009f, a); obox(0, 0.175f, 0, 0.020f, 0.034f, 0.006f, a);
        break;
    case O_METER:                                  /* multimetr: wyswietlacz, pokretlo, przewody z sondami */
        obox(0, 0.02f, 0, 0.17f, 0.24f, 0.050f, a);
        obox(0, 0.095f, 0.027f, 0.125f, 0.060f, 0.004f, b); obox(-0.02f, 0.095f, 0.031f, 0.012f, 0.032f, 0.002f, rgb(20, 40, 28)); obox(0.012f, 0.095f, 0.031f, 0.012f, 0.032f, 0.002f, rgb(20, 40, 28)); obox(0.044f, 0.095f, 0.031f, 0.012f, 0.032f, 0.002f, rgb(20, 40, 28));
        orod(0, 0.0f, 0.025f, 0, 0.0f, 0.040f, 0.040f, 0.040f, rgb(40, 40, 46)); obox(0, 0.018f, 0.042f, 0.008f, 0.032f, 0.003f, rgb(245, 245, 245));
        oball(-0.035f, -0.072f, 0.027f, 0.014f, 0.014f, 0.008f, rgb(20, 20, 24)); oball(0.035f, -0.072f, 0.027f, 0.014f, 0.014f, 0.008f, rgb(214, 40, 40));
        for (i = -1; i <= 1; i += 2) {
            RGB8 w = i < 0 ? rgb(24, 24, 28) : rgb(214, 40, 40);
            orod(i * 0.035f, -0.08f, 0.03f, i * 0.12f, -0.14f, 0.03f, 0.007f, 0.007f, w); orod(i * 0.12f, -0.14f, 0.03f, i * 0.13f, -0.02f, 0.03f, 0.007f, 0.007f, w);
            orod(i * 0.13f, -0.02f, 0.03f, i * 0.13f, 0.08f, 0.03f, 0.016f, 0.012f, w); orod(i * 0.13f, 0.08f, 0.03f, i * 0.13f, 0.14f, 0.03f, 0.004f, 0.002f, rgb(200, 204, 214));
        }
        break;
    case O_CHURN:                                  /* banka na mleko */
        orod(0, -0.18f, 0, 0, 0.05f, 0, 0.085f, 0.085f, a); orod(0, 0.05f, 0, 0, 0.11f, 0, 0.085f, 0.045f, a);
        orod(0, 0.11f, 0, 0, 0.16f, 0, 0.045f, 0.045f, a); orod(0, 0.16f, 0, 0, 0.19f, 0, 0.062f, 0.050f, b);
        orod(0, -0.18f, 0, 0, -0.16f, 0, 0.092f, 0.092f, b); orod(0, 0.03f, 0, 0, 0.05f, 0, 0.090f, 0.090f, b);
        for (i = -1; i <= 1; i += 2) { orod(i * 0.075f, 0.07f, 0, i * 0.11f, 0.11f, 0, 0.010f, 0.010f, b); orod(i * 0.11f, 0.11f, 0, i * 0.048f, 0.14f, 0, 0.010f, 0.010f, b); }
        break;
    case O_SCALES:                                 /* waga szalkowa */
        oring(0.19f, 0, 0.024f, 0.007f, 8, a); orod(0, -0.11f, 0, 0, 0.17f, 0, 0.012f, 0.012f, a);
        orod(-0.14f, 0.13f, 0, 0.14f, 0.13f, 0, 0.011f, 0.011f, a); oball(0, 0.13f, 0, 0.026f, 0.026f, 0.020f, b);
        for (i = -1; i <= 1; i += 2) {
            orod(i * 0.14f, 0.13f, 0, i * 0.14f - 0.055f, -0.005f, 0, 0.004f, 0.004f, b); orod(i * 0.14f, 0.13f, 0, i * 0.14f + 0.055f, -0.005f, 0, 0.004f, 0.004f, b);
            orod(i * 0.14f, -0.035f, 0, i * 0.14f, -0.005f, 0, 0.030f, 0.068f, a);
        }
        orod(0, -0.15f, 0, 0, -0.11f, 0, 0.065f, 0.020f, a);
        break;
    case O_FLAG:                                   /* maszt z powiewajaca flaga */
        orod(0, -0.27f, 0, 0, 0.27f, 0, 0.011f, 0.011f, a); oball(0, 0.28f, 0, 0.020f, 0.020f, 0.020f, rgb(215, 175, 60));
        for (i = 0; i < 6; i++) obox(0.028f + i * 0.036f, 0.17f + sinf(i * 1.2f) * 0.012f, sinf(i * 1.2f) * 0.018f, 0.038f, 0.15f, 0.005f, i & 1 ? tint(b, 0.82f) : b);
        obox(0.07f, 0.17f, 0.024f, 0.045f, 0.045f, 0.003f, rgb(245, 245, 245));
        break;
    case O_TUBE:                                   /* tubka jedzenia: splaszczony koniec i nakretka */
        orod(0, -0.09f, 0, 0, 0.08f, 0, 0.058f, 0.058f, a); obox(0, -0.115f, 0, 0.125f, 0.055f, 0.016f, a); obox(0, -0.15f, 0, 0.13f, 0.018f, 0.010f, tint(a, 0.7f));
        orod(0, 0.08f, 0, 0, 0.12f, 0, 0.058f, 0.022f, a); orod(0, 0.12f, 0, 0, 0.17f, 0, 0.026f, 0.026f, b);
        orod(0, -0.05f, 0, 0, 0.04f, 0, 0.060f, 0.060f, b); oball(0, -0.005f, 0.060f, 0.030f, 0.026f, 0.006f, rgb(235, 90, 50));
        break;
    case O_CHICKEN:                                /* gumowy kurczak: dluga szyja, dziob, grzebien, nogi */
        oball(0, -0.04f, 0, 0.070f, 0.105f, 0.060f, a); orod(0, 0.03f, 0, 0.015f, 0.15f, 0, 0.030f, 0.024f, a);
        oball(0.02f, 0.17f, 0, 0.044f, 0.040f, 0.038f, a);
        orod(0.055f, 0.165f, 0, 0.115f, 0.150f, 0, 0.020f, 0.003f, rgb(240, 140, 30));
        for (i = 0; i < 3; i++) oball(-0.002f + i * 0.020f, 0.215f - (i == 2) * 0.008f, 0, 0.013f, 0.020f, 0.010f, b);
        oball(0.052f, 0.135f, 0, 0.012f, 0.022f, 0.012f, b); oball(0.040f, 0.182f, 0.036f, 0.008f, 0.008f, 0.004f, rgb(15, 15, 18));
        for (i = -1; i <= 1; i += 2) {
            orod(i * 0.028f, -0.12f, 0, i * 0.036f, -0.21f, 0, 0.009f, 0.009f, rgb(240, 140, 30));
            orod(i * 0.036f, -0.21f, 0, i * 0.075f, -0.235f, 0, 0.008f, 0.004f, rgb(240, 140, 30)); orod(i * 0.036f, -0.21f, 0, i * 0.030f, -0.245f, 0, 0.008f, 0.004f, rgb(240, 140, 30));
        }
        oball(-0.065f, -0.02f, 0, 0.030f, 0.060f, 0.030f, tint(a, 0.88f));
        break;
    case O_CAKE:                                   /* tort pietrowy ze swieczkami */
        orod(0, -0.12f, 0, 0, -0.105f, 0, 0.16f, 0.16f, rgb(230, 232, 238));
        orod(0, -0.105f, 0, 0, -0.02f, 0, 0.13f, 0.13f, a); orod(0, -0.02f, 0, 0, 0.0f, 0, 0.136f, 0.136f, b);
        orod(0, 0.0f, 0, 0, 0.065f, 0, 0.085f, 0.085f, a); orod(0, 0.065f, 0, 0, 0.082f, 0, 0.090f, 0.090f, b);
        for (i = 0; i < 8; i++) oball(cosf(i * 0.7854f) * 0.134f, -0.03f, sinf(i * 0.7854f) * 0.134f, 0.016f, 0.026f, 0.016f, b);
        for (i = -1; i <= 1; i++) { orod(i * 0.040f, 0.08f, 0, i * 0.040f, 0.14f, 0, 0.007f, 0.007f, rgb(80, 150, 240)); oball(i * 0.040f, 0.158f, 0, 0.010f, 0.019f, 0.010f, rgb(255, 180, 40)); }
        oball(0.06f, 0.09f, 0.04f, 0.018f, 0.018f, 0.018f, rgb(210, 30, 40)); oball(-0.06f, 0.09f, 0.045f, 0.018f, 0.018f, 0.018f, rgb(210, 30, 40));
        break;
    case O_BINOC:                                  /* lornetka: dwa tubusy, mostek, soczewki, pasek */
        for (i = -1; i <= 1; i += 2) {
            orod(i * 0.070f, -0.10f, 0, i * 0.070f, 0.03f, 0, 0.060f, 0.050f, a); orod(i * 0.062f, 0.03f, 0, i * 0.052f, 0.13f, 0, 0.034f, 0.030f, a);
            orod(i * 0.052f, 0.13f, 0, i * 0.052f, 0.15f, 0, 0.038f, 0.038f, b); orod(i * 0.070f, -0.115f, 0, i * 0.070f, -0.10f, 0, 0.064f, 0.064f, b);
            orod(i * 0.070f, -0.119f, 0, i * 0.070f, -0.115f, 0, 0.046f, 0.046f, rgb(110, 180, 240));
            orod(i * 0.115f, 0.0f, 0, i * 0.09f, 0.20f, 0, 0.007f, 0.007f, rgb(120, 80, 40));
        }
        orod(-0.09f, 0.20f, 0, 0.09f, 0.20f, 0, 0.007f, 0.007f, rgb(120, 80, 40));
        obox(0, 0.02f, 0, 0.060f, 0.065f, 0.030f, b); orod(0, 0.05f, 0, 0, 0.08f, 0, 0.018f, 0.018f, rgb(190, 194, 204));
        break;
    case O_KEYBOARD: {                             /* klawiatura: rzedy jasnych klawiszy */
        int k;
        obox(0, 0, 0, 0.19f, 0.42f, 0.026f, a);
        for (i = 0; i < 11; i++) for (k = 0; k < 4; k++) obox(-0.058f + k * 0.038f, -0.170f + i * 0.034f, 0.017f, 0.029f, 0.026f, 0.008f, b);
        obox(0.074f, 0.0f, 0.017f, 0.022f, 0.15f, 0.008f, b);
        orod(0, 0.21f, 0, 0.04f, 0.27f, 0, 0.007f, 0.007f, a);
        break; }
    case O_LAPTOP:                                 /* otwarty laptop: ekran z oknem i podstawa z klawiatura */
        obox(0, 0.06f, -0.01f, 0.28f, 0.19f, 0.014f, a); obox(0, 0.06f, -0.002f, 0.25f, 0.16f, 0.004f, rgb(24, 28, 40));
        obox(-0.025f, 0.075f, 0.002f, 0.15f, 0.09f, 0.002f, b); obox(-0.025f, 0.117f, 0.004f, 0.15f, 0.014f, 0.002f, rgb(240, 244, 250));
        for (i = 0; i < 3; i++) obox(-0.055f, 0.092f - i * 0.020f, 0.005f, 0.07f, 0.007f, 0.001f, rgb(240, 244, 250));
        glPushMatrix(); glTranslatef(0, -0.040f, -0.01f); glRotatef(72, 1, 0, 0);
        obox(0, -0.085f, 0, 0.29f, 0.17f, 0.016f, a);
        for (i = 0; i < 4; i++) obox(0, -0.035f - i * 0.026f, 0.010f, 0.23f, 0.018f, 0.004f, rgb(40, 42, 50));
        obox(0, -0.145f, 0.010f, 0.08f, 0.032f, 0.003f, tint(a, 0.7f));
        glPopMatrix();
        break;
    case O_CABLE:                                  /* zwoj kabla z dwiema wtyczkami */
        for (i = 0; i < 3; i++) oring(-0.04f + i * 0.012f, i * 0.016f - 0.016f, 0.105f - i * 0.012f, 0.011f, 16, a);
        for (i = -1; i <= 1; i += 2) {
            orod(i * 0.07f, 0.02f, 0.02f, i * 0.085f, 0.13f, 0.02f, 0.011f, 0.011f, a);
            obox(i * 0.085f, 0.165f, 0.02f, 0.048f, 0.070f, 0.030f, b); obox(i * 0.085f, 0.207f, 0.02f, 0.036f, 0.016f, 0.022f, rgb(230, 190, 60));
        }
        break;
    case O_SACK:                                   /* worek z prezentami wystajacymi z gory */
        oball(0, -0.07f, 0, 0.13f, 0.115f, 0.10f, a); orod(0, -0.01f, 0, 0, 0.08f, 0, 0.095f, 0.050f, a);
        orod(0, 0.075f, 0, 0, 0.095f, 0, 0.056f, 0.056f, b); orod(0, 0.095f, 0, 0, 0.13f, 0, 0.055f, 0.085f, a);
        obox(-0.035f, 0.15f, 0.01f, 0.065f, 0.065f, 0.050f, rgb(60, 170, 80)); obox(-0.035f, 0.15f, 0.038f, 0.012f, 0.066f, 0.004f, b);
        glPushMatrix(); glTranslatef(0.04f, 0.16f, 0); glRotatef(-22, 0, 0, 1); obox(0, 0, 0, 0.055f, 0.085f, 0.045f, rgb(60, 110, 220)); obox(0, 0, 0.025f, 0.056f, 0.012f, 0.004f, b); glPopMatrix();
        break;
    case O_BELL:                                   /* dzwonek z drewniana raczka */
        orod(0, 0.06f, 0, 0, 0.17f, 0, 0.018f, 0.022f, rgb(130, 80, 40)); oball(0, 0.17f, 0, 0.028f, 0.024f, 0.028f, rgb(130, 80, 40));
        oball(0, 0.025f, 0, 0.060f, 0.050f, 0.060f, a); orod(0, -0.09f, 0, 0, 0.025f, 0, 0.115f, 0.060f, a);
        orod(0, -0.115f, 0, 0, -0.09f, 0, 0.130f, 0.118f, tint(a, 1.25f)); orod(0, -0.04f, 0, 0, -0.025f, 0, 0.094f, 0.088f, b);
        oball(0.02f, -0.135f, 0, 0.030f, 0.030f, 0.030f, tint(a, 0.6f));
        break;
    case O_WHISK:                                  /* trzepaczka: druciane petle */
        orod(0, -0.21f, 0, 0, -0.03f, 0, 0.022f, 0.020f, b);
        for (i = 0; i < 4; i++) {
            float c = cosf(i * 0.7854f), s = sinf(i * 0.7854f);
            int k;
            for (k = -1; k <= 1; k += 2) {
                orod(0, -0.03f, 0, k * c * 0.062f, 0.11f, k * s * 0.062f, 0.0045f, 0.0045f, a);
                orod(k * c * 0.062f, 0.11f, k * s * 0.062f, k * c * 0.045f, 0.17f, k * s * 0.045f, 0.0045f, 0.0045f, a);
                orod(k * c * 0.045f, 0.17f, k * s * 0.045f, 0, 0.20f, 0, 0.0045f, 0.0045f, a);
            }
        }
        break;
    case O_PEEL:                                   /* lopata piekarska z bochenkiem */
        orod(0, -0.29f, 0, 0, 0.04f, 0, 0.015f, 0.015f, b);
        obox(0, 0.15f, 0, 0.19f, 0.21f, 0.014f, a); obox(0, 0.045f, 0, 0.08f, 0.04f, 0.014f, a);
        oball(0, 0.16f, 0.034f, 0.070f, 0.075f, 0.036f, rgb(180, 112, 50));
        for (i = -1; i <= 1; i++) orod(-0.035f, 0.14f + i * 0.032f, 0.070f, 0.035f, 0.18f + i * 0.032f, 0.070f, 0.007f, 0.007f, rgb(235, 195, 120));
        break;
    case O_SMOKER:                                 /* podkurzacz: puszka, dziob z dymem, miech */
        orod(0, -0.17f, 0, 0, 0.05f, 0, 0.062f, 0.062f, a); orod(0, 0.05f, 0, 0.0f, 0.09f, 0, 0.064f, 0.040f, a);
        orod(0, 0.09f, 0, 0.08f, 0.16f, 0, 0.034f, 0.016f, a);
        obox(-0.105f, -0.07f, 0, 0.022f, 0.19f, 0.10f, b); obox(-0.068f, -0.07f, 0, 0.012f, 0.19f, 0.10f, b);
        obox(-0.086f, -0.07f, 0, 0.030f, 0.17f, 0.085f, rgb(60, 40, 28));
        for (i = 0; i < 3; i++) orod(0, -0.13f + i * 0.07f, 0, 0, -0.115f + i * 0.07f, 0, 0.066f, 0.066f, tint(a, 0.7f));
        oball(0.11f, 0.20f, 0, 0.030f, 0.028f, 0.028f, rgb(196, 196, 202)); oball(0.14f, 0.25f, 0, 0.042f, 0.038f, 0.034f, rgb(214, 214, 220));
        break;
    case O_ROLLER:                                 /* walek malarski na drucianym uchwycie */
        orod(0, -0.24f, 0, 0, -0.10f, 0, 0.022f, 0.020f, b);
        orod(0, -0.10f, 0, 0, 0.03f, 0, 0.008f, 0.008f, rgb(170, 175, 186)); orod(0, 0.03f, 0, 0.13f, 0.08f, 0, 0.008f, 0.008f, rgb(170, 175, 186));
        orod(0.13f, 0.08f, 0, 0.13f, 0.15f, 0, 0.008f, 0.008f, rgb(170, 175, 186)); orod(0.13f, 0.15f, 0, 0.10f, 0.15f, 0, 0.008f, 0.008f, rgb(170, 175, 186));
        orod(-0.12f, 0.15f, 0, 0.10f, 0.15f, 0, 0.055f, 0.055f, a);
        orod(-0.128f, 0.15f, 0, -0.12f, 0.15f, 0, 0.030f, 0.030f, rgb(236, 236, 240));
        oball(-0.05f, 0.09f, 0.01f, 0.016f, 0.026f, 0.016f, a);
        break;
    case O_MAILBAG:                                /* torba listonosza z listem i paskiem */
        obox(0, -0.05f, 0, 0.27f, 0.18f, 0.10f, a); obox(0, 0.01f, 0.052f, 0.275f, 0.075f, 0.012f, tint(a, 1.3f));
        obox(0, -0.028f, 0.062f, 0.040f, 0.032f, 0.008f, b);
        orod(-0.13f, 0.03f, 0, -0.06f, 0.17f, 0, 0.012f, 0.012f, tint(a, 0.7f)); orod(-0.06f, 0.17f, 0, 0.06f, 0.17f, 0, 0.012f, 0.012f, tint(a, 0.7f)); orod(0.06f, 0.17f, 0, 0.13f, 0.03f, 0, 0.012f, 0.012f, tint(a, 0.7f));
        glPushMatrix(); glTranslatef(0.05f, 0.075f, 0.0f); glRotatef(-18, 0, 0, 1);
        obox(0, 0, 0, 0.11f, 0.080f, 0.008f, rgb(244, 242, 234)); obox(0.032f, 0.018f, 0.006f, 0.022f, 0.022f, 0.003f, rgb(200, 50, 40));
        glPopMatrix();
        break;
    case O_STAMP:                                  /* pieczec: galka, trzonek, podstawa z czerwonym tuszem */
        oball(0, 0.12f, 0, 0.052f, 0.048f, 0.052f, a); orod(0, -0.02f, 0, 0, 0.09f, 0, 0.040f, 0.022f, a);
        orod(0, -0.07f, 0, 0, -0.02f, 0, 0.085f, 0.070f, a); orod(0, -0.095f, 0, 0, -0.07f, 0, 0.090f, 0.090f, b);
        orod(0, -0.110f, 0, 0, -0.095f, 0, 0.080f, 0.080f, rgb(190, 28, 36));
        break;
    case O_REFLEX:                                 /* mlotek neurologiczny: trojkatna gumowa glowka */
        orod(0, -0.21f, 0, 0, 0.12f, 0, 0.011f, 0.011f, a); orod(0, -0.21f, 0, 0, -0.08f, 0, 0.017f, 0.017f, a);
        orod(0, 0.15f, 0, -0.09f, 0.15f, 0, 0.040f, 0.032f, b); orod(0, 0.15f, 0, 0.11f, 0.15f, 0, 0.040f, 0.006f, b);
        orod(0, 0.12f, 0, 0, 0.18f, 0, 0.018f, 0.018f, a);
        break;
    case O_OTOSCOPE:                               /* otoskop: rekojesc, glowka z lejkiem i lampka */
        orod(0, -0.18f, 0, 0, 0.04f, 0, 0.032f, 0.032f, a); orod(0, -0.12f, 0, 0, -0.04f, 0, 0.035f, 0.035f, tint(a, 2.4f));
        orod(0, 0.04f, 0, 0, 0.08f, 0, 0.024f, 0.024f, b);
        oball(0, 0.11f, 0, 0.050f, 0.048f, 0.044f, a); orod(0, 0.11f, 0.03f, 0, 0.11f, 0.13f, 0.040f, 0.010f, tint(a, 1.6f));
        orod(0, 0.11f, -0.046f, 0, 0.11f, -0.040f, 0.032f, 0.032f, rgb(110, 180, 240)); oball(0, 0.11f, 0.135f, 0.012f, 0.012f, 0.008f, rgb(255, 240, 160));
        break;
    case O_ROLLPIN:                                /* walek do ciasta: gruby srodek i dwie raczki */
        orod(0, -0.12f, 0, 0, 0.12f, 0, 0.055f, 0.055f, a);
        orod(0, -0.14f, 0, 0, -0.12f, 0, 0.040f, 0.040f, b); orod(0, 0.12f, 0, 0, 0.14f, 0, 0.040f, 0.040f, b);
        orod(0, -0.23f, 0, 0, -0.14f, 0, 0.020f, 0.018f, b); orod(0, 0.14f, 0, 0, 0.23f, 0, 0.018f, 0.020f, b);
        oball(0, -0.23f, 0, 0.026f, 0.020f, 0.026f, b); oball(0, 0.23f, 0, 0.026f, 0.020f, 0.026f, b);
        break;
    case O_PLUNGER:                                /* przepychacz: drewniany kij i czerwony gumowy dzwon */
        orod(0, -0.24f, 0, 0, 0.10f, 0, 0.017f, 0.017f, b); oball(0, -0.24f, 0, 0.022f, 0.016f, 0.022f, b);
        orod(0, 0.09f, 0, 0, 0.13f, 0, 0.026f, 0.050f, a); orod(0, 0.13f, 0, 0, 0.18f, 0, 0.060f, 0.100f, a);
        orod(0, 0.18f, 0, 0, 0.22f, 0, 0.115f, 0.105f, a); orod(0, 0.22f, 0, 0, 0.226f, 0, 0.082f, 0.082f, tint(a, 0.4f));
        break;
    case O_SCOPE:                                  /* luneta snajperska z czerwonym krzyzem celownika */
        orod(0, -0.16f, 0, 0, -0.10f, 0, 0.050f, 0.050f, a); orod(0, -0.10f, 0, 0, -0.07f, 0, 0.050f, 0.030f, a);
        orod(0, -0.07f, 0, 0, 0.08f, 0, 0.030f, 0.030f, a); orod(0, 0.08f, 0, 0, 0.12f, 0, 0.030f, 0.062f, a); orod(0, 0.12f, 0, 0, 0.19f, 0, 0.062f, 0.062f, a);
        orod(0.025f, 0.0f, 0, 0.065f, 0.0f, 0, 0.022f, 0.022f, b); orod(0, 0.0f, 0.025f, 0, 0.0f, 0.065f, 0.022f, 0.022f, b);
        orod(0, 0.19f, 0, 0, 0.194f, 0, 0.048f, 0.048f, rgb(120, 190, 250));
        obox(0, 0.197f, 0, 0.096f, 0.002f, 0.007f, rgb(230, 30, 30)); obox(0, 0.197f, 0, 0.007f, 0.002f, 0.096f, rgb(230, 30, 30));
        for (i = -1; i <= 1; i += 2) obox(-0.040f, i * 0.045f, 0, 0.035f, 0.030f, 0.045f, b);
        break;
    case O_WHOOPEE:                                /* pierdzaca poduszka: plaski balon z ustnikiem */
        oball(0, 0.02f, 0, 0.13f, 0.13f, 0.042f, a); oring(0.02f, 0.0f, 0.128f, 0.008f, 18, tint(a, 0.75f));
        orod(0, -0.10f, 0, 0, -0.15f, 0, 0.034f, 0.018f, a); orod(0, -0.15f, 0, 0, -0.19f, 0, 0.018f, 0.032f, a);
        oball(-0.038f, 0.055f, 0.040f, 0.016f, 0.022f, 0.006f, b); oball(0.038f, 0.055f, 0.040f, 0.016f, 0.022f, 0.006f, b);
        orod(-0.055f, -0.005f, 0.043f, 0, -0.035f, 0.045f, 0.008f, 0.008f, b); orod(0, -0.035f, 0.045f, 0.055f, -0.005f, 0.043f, 0.008f, 0.008f, b);
        for (i = -1; i <= 1; i++) orod(i * 0.028f, -0.21f, 0, i * 0.075f, -0.26f, 0, 0.006f, 0.003f, rgb(190, 230, 90));
        break;
    case O_GUILLOTINE:                             /* gilotyna do papieru: podkladka i uniesione ostrze z raczka */
        obox(-0.01f, -0.02f, 0, 0.22f, 0.30f, 0.030f, a);
        for (i = -3; i <= 3; i++) obox(-0.01f, -0.02f + i * 0.038f, 0.016f, 0.20f, 0.003f, 0.002f, tint(a, 0.7f));
        obox(-0.045f, -0.05f, 0.020f, 0.10f, 0.15f, 0.004f, rgb(244, 242, 234));
        orod(0.105f, -0.16f, 0.03f, 0.135f, 0.17f, 0.075f, 0.016f, 0.013f, b);
        orod(0.092f, -0.14f, 0.03f, 0.112f, 0.13f, 0.062f, 0.006f, 0.006f, rgb(236, 240, 248));
        orod(0.135f, 0.17f, 0.075f, 0.140f, 0.24f, 0.085f, 0.028f, 0.028f, rgb(24, 24, 28));
        oball(0.105f, -0.16f, 0.03f, 0.030f, 0.030f, 0.030f, rgb(150, 154, 166));
        break;
    case O_ANEMO:                                  /* anemometr: wiatraczek w obreczy i wyswietlacz */
        obox(0, -0.09f, 0, 0.095f, 0.18f, 0.040f, a); obox(0, -0.06f, 0.022f, 0.070f, 0.055f, 0.004f, rgb(150, 210, 170));
        for (i = -1; i <= 1; i++) oball(i * 0.028f, -0.13f, 0.021f, 0.010f, 0.010f, 0.006f, i ? rgb(60, 62, 70) : rgb(214, 40, 40));
        orod(0, 0.0f, 0, 0, 0.035f, 0, 0.018f, 0.018f, a);
        oring(0.125f, 0, 0.095f, 0.017f, 18, a);
        for (i = 0; i < 6; i++) {
            glPushMatrix(); glTranslatef(0, 0.125f, 0); glRotatef(i * 60.0f, 0, 0, 1);
            glRotatef(30, 0, 1, 0); obox(0, 0.046f, 0, 0.030f, 0.068f, 0.004f, b); glPopMatrix();
        }
        oball(0, 0.125f, 0, 0.020f, 0.020f, 0.020f, rgb(40, 40, 46));
        break;
    case O_OILJUG:                                 /* bansk oleju z lejkiem i kropla */
        obox(0, -0.05f, 0, 0.16f, 0.22f, 0.085f, a); obox(-0.02f, 0.075f, 0, 0.11f, 0.040f, 0.075f, a);
        orod(-0.055f, 0.09f, 0, -0.045f, 0.15f, 0, 0.013f, 0.013f, a); orod(-0.045f, 0.15f, 0, 0.015f, 0.15f, 0, 0.013f, 0.013f, a); orod(0.015f, 0.15f, 0, 0.02f, 0.09f, 0, 0.013f, 0.013f, a);
        orod(0.05f, 0.07f, 0, 0.09f, 0.14f, 0, 0.022f, 0.016f, b); orod(0.09f, 0.14f, 0, 0.10f, 0.16f, 0, 0.024f, 0.024f, rgb(214, 40, 40));
        obox(0, -0.06f, 0.045f, 0.12f, 0.13f, 0.004f, b);
        oball(0, -0.075f, 0.050f, 0.026f, 0.026f, 0.004f, rgb(30, 24, 16)); orod(0, -0.06f, 0.050f, 0, -0.020f, 0.050f, 0.018f, 0.001f, rgb(30, 24, 16));
        break;
    case O_SOLDER:                                 /* lutownica z rozgrzanym grotem i drucikiem cyny */
        orod(0, -0.19f, 0, 0, -0.03f, 0, 0.030f, 0.030f, a); orod(0, -0.05f, 0, 0, -0.03f, 0, 0.042f, 0.042f, b);
        for (i = 0; i < 4; i++) orod(0, -0.15f + i * 0.024f, 0, 0, -0.14f + i * 0.024f, 0, 0.033f, 0.033f, b);
        orod(0, -0.03f, 0, 0, 0.12f, 0, 0.014f, 0.014f, rgb(180, 184, 196));
        orod(0, 0.12f, 0, 0, 0.17f, 0, 0.012f, 0.007f, rgb(190, 110, 50)); orod(0, 0.17f, 0, 0, 0.20f, 0, 0.007f, 0.002f, rgb(255, 120, 30));
        orod(0.012f, 0.20f, 0, 0.09f, 0.16f, 0, 0.004f, 0.004f, rgb(210, 214, 224));
        oball(-0.02f, 0.235f, 0, 0.018f, 0.022f, 0.016f, rgb(200, 200, 208));
        orod(0, -0.19f, 0, -0.07f, -0.24f, 0, 0.007f, 0.007f, rgb(30, 30, 34));
        break;
    case O_OSCILLO:                                /* oscyloskop z przebiegiem na ekranie i galkami */
        obox(0, 0, 0, 0.32f, 0.21f, 0.11f, a); obox(-0.045f, 0.005f, 0.057f, 0.20f, 0.16f, 0.004f, rgb(12, 34, 30));
        for (i = 0; i < 12; i++) {
            float x0 = -0.140f + i * 0.0158f, x1 = x0 + 0.0158f;
            orod(x0, 0.005f + sinf(i * 1.05f) * 0.052f, 0.062f, x1, 0.005f + sinf((i + 1) * 1.05f) * 0.052f, 0.062f, 0.005f, 0.005f, b);
        }
        for (i = 0; i < 3; i++) orod(0.108f, 0.060f - i * 0.058f, 0.055f, 0.108f, 0.060f - i * 0.058f, 0.075f, 0.021f, 0.018f, rgb(40, 42, 50));
        orod(-0.10f, 0.13f, 0, 0.10f, 0.13f, 0, 0.012f, 0.012f, rgb(40, 42, 50)); orod(-0.10f, 0.105f, 0, -0.10f, 0.13f, 0, 0.010f, 0.010f, rgb(40, 42, 50)); orod(0.10f, 0.105f, 0, 0.10f, 0.13f, 0, 0.010f, 0.010f, rgb(40, 42, 50));
        break;
    case O_PANEL: {                                /* panel fotowoltaiczny: rama i siatka ogniw */
        int k;
        obox(0, 0, 0, 0.27f, 0.41f, 0.022f, b);
        for (i = 0; i < 6; i++) for (k = 0; k < 4; k++) {
            obox(-0.0915f + k * 0.061f, -0.160f + i * 0.064f, 0.012f, 0.055f, 0.058f, 0.003f, a);
            obox(-0.0915f + k * 0.061f, -0.160f + i * 0.064f, 0.014f, 0.003f, 0.056f, 0.001f, tint(a, 2.2f));
        }
        break; }
    case O_BATTERY:                                /* modul baterii: obudowa, dwa bieguny, wskaznik naladowania */
        obox(0, -0.02f, 0, 0.30f, 0.20f, 0.14f, a);
        orod(-0.09f, 0.08f, 0, -0.09f, 0.115f, 0, 0.024f, 0.024f, rgb(214, 40, 40)); orod(0.09f, 0.08f, 0, 0.09f, 0.115f, 0, 0.024f, 0.024f, rgb(24, 24, 28));
        obox(0, -0.02f, 0.072f, 0.20f, 0.075f, 0.004f, rgb(24, 28, 34));
        for (i = 0; i < 4; i++) obox(-0.066f + i * 0.044f, -0.02f, 0.076f, 0.032f, 0.052f, 0.002f, i < 3 ? b : rgb(70, 74, 84));
        break;
    case O_PLUG:                                   /* inteligentne gniazdko z dioda */
        obox(0, 0, 0, 0.14f, 0.14f, 0.085f, a); orod(0, 0, 0.040f, 0, 0, 0.050f, 0.052f, 0.052f, tint(a, 0.86f));
        oball(-0.020f, 0, 0.052f, 0.009f, 0.009f, 0.004f, rgb(40, 42, 50)); oball(0.020f, 0, 0.052f, 0.009f, 0.009f, 0.004f, rgb(40, 42, 50));
        oball(0.050f, 0.050f, 0.044f, 0.010f, 0.010f, 0.005f, b);
        orod(-0.025f, 0, -0.04f, -0.025f, 0, -0.10f, 0.009f, 0.009f, rgb(180, 184, 196)); orod(0.025f, 0, -0.04f, 0.025f, 0, -0.10f, 0.009f, 0.009f, rgb(180, 184, 196));
        break;
    case O_HANDBAG:                                /* damska torebka: rozszerzany dol, klapka, zlota klamra i lancuszek */
        for (i = 0; i < 5; i++) obox(0, -0.10f + i * 0.032f, 0, 0.25f - i * 0.018f, 0.034f, 0.095f - i * 0.006f, a);
        obox(0, 0.030f, 0.040f, 0.19f, 0.070f, 0.016f, tint(a, 0.72f)); oball(0, -0.004f, 0.054f, 0.024f, 0.018f, 0.008f, b);
        for (i = 0; i <= 10; i++) { float t = i * PI / 10; oball(cosf(t) * 0.080f, 0.055f + sinf(t) * 0.100f, 0, 0.013f, 0.013f, 0.010f, b); }
        break;
    case O_HDD:                                    /* otwarty dysk: talerz i ramie z glowica */
        obox(0, 0, 0, 0.16f, 0.23f, 0.040f, rgb(70, 74, 84));
        orod(0, 0.030f, 0.020f, 0, 0.030f, 0.028f, 0.070f, 0.070f, a); orod(0, 0.030f, 0.028f, 0, 0.030f, 0.036f, 0.018f, 0.018f, rgb(60, 62, 70));
        orod(0.050f, -0.075f, 0.036f, 0.008f, 0.000f, 0.036f, 0.012f, 0.005f, rgb(215, 175, 60)); oball(0.050f, -0.075f, 0.036f, 0.018f, 0.018f, 0.008f, rgb(30, 30, 34));
        obox(-0.035f, -0.085f, 0.022f, 0.060f, 0.040f, 0.004f, b);
        break;
    case O_BAGUETTE:                               /* bagietka z ukosnymi nacieciami */
        orod(0, -0.23f, 0, 0, 0.23f, 0, 0.038f, 0.038f, a); oball(0, -0.23f, 0, 0.038f, 0.050f, 0.038f, a); oball(0, 0.23f, 0, 0.038f, 0.050f, 0.038f, a);
        for (i = -3; i <= 3; i++) orod(-0.022f, i * 0.064f - 0.018f, 0.036f, 0.022f, i * 0.064f + 0.018f, 0.036f, 0.009f, 0.009f, tint(a, 1.3f));
        break;
    case O_BOA:                                    /* boa z pior: puchata girlanda */
        for (i = 0; i < 22; i++) {
            float u = i / 21.0f, x = sinf(u * 2 * PI) * 0.085f, y = -0.22f + u * 0.44f;
            oball(x, y, 0, 0.040f, 0.032f, 0.034f, i & 1 ? a : tint(a, 1.25f));
            orod(x, y, 0, x + (i & 1 ? 0.055f : -0.055f), y + 0.018f, 0.012f, 0.012f, 0.001f, b);
        }
        break;
    case O_SHARD:                                  /* odlamek: gruba, nierowna ostra szczapa z drugim kolcem i poszarpana podstawa */
        orod(0, -0.17f, 0, 0.012f, 0.19f, 0.004f, 0.062f, 0.003f, a);
        orod(0.034f, -0.15f, 0.010f, -0.020f, 0.10f, 0.016f, 0.036f, 0.002f, b);
        orod(-0.040f, -0.15f, -0.008f, -0.062f, 0.02f, -0.014f, 0.026f, 0.002f, tint(a, 0.85f));
        obox(0.010f, -0.172f, 0.004f, 0.110f, 0.030f, 0.060f, tint(a, 0.7f));
        orod(0.004f, -0.10f, 0.050f, 0.012f, 0.14f, 0.030f, 0.008f, 0.002f, tint(b, 1.3f));
        break;
    }
}

/* jak przedmiot lezy na ziemi: obrot wokol x (podluzne na boku, plaskie na plask) i wysokosc srodka */
static void itemRest(const ItemDef *d, float *tilt, float *height)
{
    *tilt = 0;
    switch (d->shape) {
    case O_HAMMER: case O_WRENCH: case O_KNIFE: case O_AXE: case O_STICK: case O_CLUB: case O_SHEARS: case O_SYRINGE:
    case O_FORK: case O_SAW: case O_RACKET: case O_PAN: case O_FISH: case O_BREAD: case O_CROSS: case O_KEY: case O_SWORD:
    case O_BROOM: case O_UMBRELLA: case O_SPOON: case O_SHOVEL: case O_PICKAXE: case O_PEN: case O_DRILL: case O_HOOK: case O_PADDLE: case O_NUNCHAKU:
    case O_SHARD: case O_ASPERGIL: case O_SCEPTRE: case O_MIRROR: case O_FAN: case O_TORCH: case O_STOP: case O_STOCK: case O_NOZZLE: case O_PROP: case O_CLEAVER: case O_TROWEL: case O_LEVEL: case O_SCREWD: case O_FLAG: case O_WHISK: case O_PEEL: case O_ROLLER: case O_REFLEX: case O_OTOSCOPE: case O_ROLLPIN: case O_SOLDER: case O_ANEMO: case O_SCOPE: case O_BAGUETTE: *tilt = 90; *height = 0.05f; break;
    case O_BOOK: case O_SLAB: case O_PLATE: case O_STAR: case O_WHEEL: case O_CHAIN: case O_PILLOW:
    case O_BOARD: case O_KEYBOARD: case O_PANEL: case O_GUILLOTINE: case O_CABLE: case O_WHOOPEE: case O_DEFIB: case O_METER: case O_BOA: case O_HDD: *tilt = -90; *height = 0.05f; break;
    case O_BRICK: *tilt = 90; *height = 0.06f; break;
    case O_BALL: case O_DUMBBELL: case O_HELMET: case O_SHOE: case O_PLUSH: *height = 0.10f; break;
    case O_BOTTLE: *height = 0.17f; break;
    case O_CUP: *height = 0.12f; break;
    case O_TOPHAT: *height = 0.08f; break;
    case O_BUCKET: case O_POT: case O_LANTERN: *height = 0.13f; break;
    case O_EXTING: case O_CYL: case O_CHURN: case O_CANDELABRA: case O_PLUNGER: *height = 0.18f; break;
    case O_CENSER: case O_BELL: case O_SACK: case O_SCALES: case O_STAMP: case O_CAKE: case O_BINOC: case O_BATTERY: *height = 0.13f; break;
    case O_OILJUG: case O_OSCILLO: case O_PLUG: case O_LAPTOP: *height = 0.10f; break;
    default: *height = 0.16f; break;
    }
}

/* ------------------------------------------------------------ stan: lezace, lecace, w rekach, upadki */
#define MAX_ITEMS 28
#define ITEMS_PER_ROUND 14
#define W_THROWN (-2)               /* "bron" w tabeli zabojstw: rzucony przedmiot */

typedef struct { int on, kind; V3 p; float yaw; } GroundItem;
typedef struct { int live, kind, from, hot, bounces, dhit; V3 p, v, safe; float spin, age; } ThrownItem;

enum { FALL_BACK, FALL_FACE, FALL_LEFT, FALL_RIGHT, FALL_SPIN, FALL_KNEES, FALL_FLIP, FALL_COUNT };
#define FALL_T 0.55f                /* tyle trwa upadek */
#define RISE_T 0.85f                /* i tyle wstawanie */
typedef struct { float t, dur, yaw; int kind, corpse; V3 slide; float rise; } Stun;  /* dur > 0: lezy lub wstaje, nie moze walczyc */

/* walka wrecz (obsluga w wrecz.h) */
enum { ML_NONE, ML_SHOVE, ML_LUNGE, ML_KICK, ML_ITEM };      /* ML_ITEM: bot bije bronia reczna */
typedef struct {
    int act, victim, done;          /* co robi; komu; czy cios juz padl */
    float t, cool, pause;           /* czas akcji; przerwa przed nastepna; bot: odstep miedzy decyzjami */
} Melee;

typedef struct {
    int held;                       /* rodzaj trzymanego przedmiotu albo -1 */
    float pick, wind, cool, seen;   /* schyla sie; bierze zamach; przerwa; jak dlugo widzi cel */
    V3 aim;
    int keen, want;                 /* bot: czy w tej rundzie zbiera rzeczy; po ktora idzie (-1) */
    float wantT;
} Hands;

static GroundItem ground[MAX_ITEMS];

/* bron i granaty na ziemi (obsluga w lupy.h) */
#define MAX_DROPS 48
#define DROP_FLY 0.40f
#define DROP_KIT 1000        /* zestaw do rozbrajania: lezy jak bron, bierze go tylko Jasny bez zestawu */
typedef struct { int on, w, mag, res, from, armed; V3 a, p; float t, yaw; } Drop;
static Drop drops[MAX_DROPS];
static ThrownItem thrown[MAX_ITEMS];
static Stun stun[MAX_BOTS + 1];
static Melee melee[MAX_BOTS + 1];
static Hands hands[MAX_BOTS + 1];
static int itemOut, itemArm, fallLast = -1;      /* gracz: ma przedmiot w dloniach; zamach (1 mocny, 2 lekki) */
static float pickT, tossT, noteT;                /* animacje podniesienia i rzutu; okienko ze statystykami przedmiotu */
static int noteTook;                             /* okienko po podniesieniu (1) czy po wyjeciu z kieszeni (0) */
static const wchar_t *thrownName = L"";
static const ItemDef *thrownDef;                  /* co rzucono (do rysunku na liscie zabojstw); NULL przy ciosie */

#define PRAISE_TIME 2.2f
static float praiseT;                                     /* okienko pochwaly po celnym rzucie */
static int praiseKind, praiseKill;

#define PICK_ANIM 0.45f
#define TOSS_ANIM 0.30f

/* rzeczy z rozbitych przedmiotow mapy (niszcz.h): numer >= SHARD0, definicja powstaje przy zniszczeniu (obrazenia 50-100) */
#define SHARD0 100
#define MAX_SHARDS 24
static ItemDef shardDef[MAX_SHARDS];
static const ItemDef *itemDef(int kind) { return kind >= SHARD0 ? &shardDef[(kind - SHARD0) % MAX_SHARDS] : &ITEMS[curMap][kind]; }

static int stunned(int id) { return stun[id].dur > 0; }

/* ile lezy: 0 stoi, 1 plasko na ziemi */
/* ile trwa wstawanie (atakujacy barkiem zrywa sie szybciej) */
static float riseT(const Stun *s) { return s->rise > 0 ? s->rise : RISE_T; }

static float lieness(int id)
{
    const Stun *s = &stun[id];
    float u;
    if (s->corpse) return 1;
    if (s->dur <= 0) return 0;
    if (s->t < FALL_T) { u = s->t / FALL_T; return u * u; }
    if (s->t > s->dur - riseT(s)) { u = clampf((s->dur - s->t) / riseT(s), 0, 1); return u * u * (3 - 2 * u); }
    return 1;
}
static int rising(int id) { return stunned(id) && stun[id].t > stun[id].dur - riseT(&stun[id]); }

/* w ktora strone od stop lezy cialo */
static V3 fallDir(int kind, float facing)
{
    V3 f = v3(sinf(facing), 0, -cosf(facing)), r = v3(cosf(facing), 0, sinf(facing));
    if (kind == FALL_FACE || kind == FALL_KNEES) return f;
    if (kind == FALL_LEFT) return mul(r, -1);
    if (kind == FALL_RIGHT) return r;
    return mul(f, -1);
}

static void itemToGround(int kind, V3 p)
{
    int i, slot = -1;
    for (i = 0; i < MAX_ITEMS; i++) if (!ground[i].on) { slot = i; break; }
    if (slot < 0) slot = rand() % MAX_ITEMS;
    ground[slot].on = 1;
    ground[slot].kind = kind;
    ground[slot].p = p;
    ground[slot].yaw = frand() * 360;
}

/* przeksztalcenie ciala przy upadku; k 0..1, up = wstawanie */
static void fallPose(int kind, float k, int up)
{
    if (up) {                                       /* wstaje przez przykucniecie */
        glTranslatef(0, -0.28f * sinf(k * PI), 0);
        if (kind == FALL_SPIN || kind == FALL_FLIP) kind = FALL_BACK;
        if (kind == FALL_KNEES) kind = FALL_FACE;
    }
    switch (kind) {
    case FALL_BACK: glTranslatef(0, 0.17f * k, 0); glRotatef(90 * k, 1, 0, 0); break;
    case FALL_FACE: glTranslatef(0, 0.17f * k, 0); glRotatef(-90 * k, 1, 0, 0); break;
    case FALL_LEFT: glTranslatef(0, 0.30f * k, 0); glRotatef(90 * k, 0, 0, 1); break;
    case FALL_RIGHT: glTranslatef(0, 0.30f * k, 0); glRotatef(-90 * k, 0, 0, 1); break;
    case FALL_SPIN: glTranslatef(0, 0.17f * k, 0); glRotatef(90 * k, 1, 0, 0); glRotatef(360 * k, 0, 1, 0); break;
    case FALL_KNEES: {                              /* najpierw na kolana, potem na twarz */
        float a = clampf(k * 1.8f, 0, 1), b = clampf(k * 2.2f - 1.2f, 0, 1);
        glTranslatef(0, -0.45f * a * (1 - b) + 0.17f * b, 0);
        glRotatef(-12 * a * (1 - b) - 90 * b, 1, 0, 0);
        break;
    }
    case FALL_FLIP:                                 /* salto w tyl */
        glTranslatef(0, sinf(k * PI) * 0.85f + 0.95f - 0.78f * k, 0.95f * k);
        glRotatef(450 * k, 1, 0, 0);
        glTranslatef(0, -0.95f, 0);
        break;
    }
}
