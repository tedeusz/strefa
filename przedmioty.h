/* przedmioty.h - rzeczy do podnoszenia i rzucania (4 na kazda mape, pasuja do zawodu), ich modele,
 * oraz stan upadkow. Wlaczany po bomba.h; sama logika rzutow jest w rzuty.h. */

enum { O_BOOK, O_BOTTLE, O_CUP, O_HAMMER, O_WRENCH, O_KNIFE, O_AXE, O_BALL, O_BRICK, O_CAN, O_BUCKET, O_PAN, O_STICK, O_CLUB,
       O_SHOE, O_BOX, O_WHEEL, O_PLATE, O_CONE, O_FISH, O_BREAD, O_FRUIT, O_SAW, O_SHEARS, O_SLAB, O_POT, O_PLUSH, O_DUMBBELL,
       O_HELMET, O_CHAIN, O_LANTERN, O_STAR, O_SYRINGE, O_PILLOW, O_FORK, O_RACKET, O_TOPHAT,
       O_CROSS, O_KEY, O_SWORD, O_BROOM, O_UMBRELLA, O_SPOON, O_SHOVEL, O_PICKAXE, O_PEN, O_DRILL, O_HOOK, O_PADDLE,
       O_MUG, O_CROWN, O_MITRE, O_STETHO, O_NUNCHAKU, O_ROSARY, O_HEADPHONES, O_GAMEPAD, O_COUNT };   /* od O_CROSS: tylko bron reczna */

/* sharp: 0 tepe, 1 twarde krawedzie, 2 ostre, 3 bardzo ostre; dmg: obrazenia 1..99 wedlug tego, jak niebezpieczna to rzecz */
typedef struct { const wchar_t *name; int shape; RGB8 a, b; float kg; int sharp, dmg; } ItemDef;

#define ITEM_KINDS 4
#define C(r, g, b) { r, g, b }
static const ItemDef ITEMS[NMAPS][ITEM_KINDS] = {
 /* 0 Bazylika */     { { L"Mszał", O_BOOK, C(130,30,35), C(220,190,80), 2.2f, 0, 18 }, { L"Świecznik", O_CLUB, C(212,175,55), C(240,230,200), 1.8f, 1, 40 }, { L"Kielich", O_CUP, C(220,185,60), C(150,30,40), 0.8f, 1, 15 }, { L"Poduszka z fotela", O_PILLOW, C(160,30,40), C(220,190,80), 0.4f, 0, 1 } },
 /* 1 Katedra */      { { L"Pastorał", O_STICK, C(205,170,60), C(240,215,100), 1.6f, 1, 35 }, { L"Śpiewnik", O_BOOK, C(60,40,110), C(220,200,120), 0.8f, 0, 6 }, { L"Dzwonek", O_CUP, C(190,150,60), C(90,60,30), 0.9f, 1, 18 }, { L"Kropidło", O_CLUB, C(120,80,45), C(200,200,205), 0.4f, 0, 5 } },
 /* 2 Zamek */        { { L"Berło", O_CLUB, C(220,180,50), C(180,30,40), 1.4f, 1, 38 }, { L"Złoty puchar", O_CUP, C(240,200,60), C(40,90,180), 1.3f, 1, 28 }, { L"Jabłko królewskie", O_BALL, C(230,190,55), C(160,20,35), 2.2f, 1, 35 }, { L"Pieczone udko", O_CLUB, C(150,85,40), C(235,225,200), 0.5f, 0, 4 } },
 /* 3 Ogrody */       { { L"Sekator", O_SHEARS, C(170,175,182), C(200,40,40), 0.5f, 2, 48 }, { L"Doniczka", O_POT, C(180,92,55), C(60,140,60), 2.0f, 1, 40 }, { L"Filiżanka", O_CUP, C(240,240,246), C(60,90,190), 0.2f, 1, 8 }, { L"Poduszka", O_PILLOW, C(60,70,170), C(230,200,90), 0.3f, 0, 1 } },
 /* 4 Komisariat */   { { L"Pałka służbowa", O_STICK, C(28,28,32), C(70,70,76), 0.9f, 1, 45 }, { L"Segregator", O_BOOK, C(40,70,130), C(235,235,230), 1.6f, 0, 10 }, { L"Kajdanki", O_CHAIN, C(185,190,200), C(120,125,135), 0.4f, 1, 14 }, { L"Pączek", O_FRUIT, C(200,130,60), C(240,120,170), 0.1f, 0, 1 } },
 /* 5 Remiza */       { { L"Topór strażacki", O_AXE, C(200,35,35), C(150,105,60), 2.4f, 3, 95 }, { L"Gaśnica", O_CAN, C(200,30,30), C(35,35,38), 5.5f, 1, 70 }, { L"Hełm strażacki", O_HELMET, C(220,40,35), C(235,210,60), 1.4f, 0, 22 }, { L"Zwinięty wąż", O_WHEEL, C(215,200,160), C(180,40,35), 4.5f, 0, 24 } },
 /* 6 Baza wojskowa */{ { L"Saperka", O_AXE, C(75,85,60), C(120,90,55), 1.2f, 2, 65 }, { L"Hełm", O_HELMET, C(85,95,60), C(60,68,45), 1.5f, 1, 28 }, { L"Menażka", O_CAN, C(110,120,90), C(70,76,60), 0.5f, 0, 8 }, { L"But wojskowy", O_SHOE, C(55,45,32), C(28,24,20), 0.9f, 0, 12 } },
 /* 7 Rynek */        { { L"Blokada na koło", O_BOX, C(240,190,30), C(35,35,38), 5.0f, 1, 72 }, { L"Bloczek mandatów", O_BOOK, C(240,230,90), C(240,240,235), 0.2f, 0, 1 }, { L"Główka kapusty", O_FRUIT, C(130,185,90), C(180,215,130), 1.5f, 0, 8 }, { L"Odważnik", O_DUMBBELL, C(80,82,90), C(140,142,150), 5.0f, 0, 78 } },
 /* 8 Statek */       { { L"Bosak", O_FORK, C(150,155,165), C(125,85,50), 2.0f, 3, 82 }, { L"Butelka rumu", O_BOTTLE, C(110,60,25), C(225,205,150), 1.2f, 1, 35 }, { L"Świeża ryba", O_FISH, C(140,170,190), C(220,230,235), 1.0f, 0, 6 }, { L"Kula armatnia", O_BALL, C(45,46,52), C(80,82,90), 8.0f, 0, 92 } },
 /* 9 Lotnisko */     { { L"Walizka", O_BOX, C(110,60,35), C(215,175,60), 6.5f, 0, 42 }, { L"Klucz lotniczy", O_WRENCH, C(180,185,195), C(60,90,160), 1.5f, 1, 40 }, { L"Hełmofon", O_HELMET, C(60,62,70), C(30,32,36), 0.8f, 0, 10 }, { L"Kubek z kawą", O_CUP, C(240,240,240), C(100,60,30), 0.4f, 0, 16 } },
 /* 10 Szpital */     { { L"Skalpel", O_KNIFE, C(215,220,230), C(150,155,165), 0.1f, 3, 70 }, { L"Stetoskop", O_CHAIN, C(40,50,70), C(190,195,205), 0.3f, 0, 5 }, { L"Młotek neurologiczny", O_HAMMER, C(200,60,50), C(190,195,205), 0.2f, 1, 12 }, { L"Butla z tlenem", O_CAN, C(70,150,90), C(230,235,235), 7.0f, 0, 80 } },
 /* 11 Przychodnia */ { { L"Strzykawka", O_SYRINGE, C(230,240,245), C(220,60,60), 0.1f, 3, 45 }, { L"Basen szpitalny", O_PAN, C(215,225,230), C(170,185,195), 0.9f, 0, 10 }, { L"Butelka kroplówki", O_BOTTLE, C(200,225,240), C(60,110,190), 0.6f, 0, 12 }, { L"Nożyczki", O_SHEARS, C(200,205,215), C(120,125,135), 0.2f, 2, 42 } },
 /* 12 Wypadek */     { { L"Butla tlenowa", O_CAN, C(240,240,240), C(40,90,170), 5.0f, 0, 70 }, { L"Szyna usztywniająca", O_STICK, C(235,120,30), C(60,62,70), 0.8f, 0, 14 }, { L"Apteczka", O_BOX, C(205,35,35), C(240,240,240), 1.5f, 0, 12 }, { L"Pachołek", O_CONE, C(240,115,25), C(240,240,235), 1.8f, 0, 8 } },
 /* 13 Kuchnia */     { { L"Tasak", O_AXE, C(200,205,215), C(60,40,28), 1.0f, 3, 90 }, { L"Patelnia żeliwna", O_PAN, C(45,45,50), C(30,30,34), 3.0f, 0, 55 }, { L"Wałek", O_CLUB, C(205,165,105), C(150,110,65), 1.2f, 0, 30 }, { L"Główka kapusty", O_FRUIT, C(150,195,95), C(195,225,140), 1.6f, 0, 8 } },
 /* 14 Kopalnia */    { { L"Kilof", O_AXE, C(90,92,100), C(140,100,55), 3.5f, 3, 97 }, { L"Bryła węgla", O_BRICK, C(32,32,36), C(70,70,78), 2.5f, 1, 36 }, { L"Lampa górnicza", O_LANTERN, C(190,150,60), C(255,225,120), 2.0f, 1, 32 }, { L"Termos", O_BOTTLE, C(60,100,80), C(190,195,200), 0.8f, 0, 15 } },
 /* 15 Plac budowy */ { { L"Cegła", O_BRICK, C(175,75,50), C(130,55,40), 3.0f, 1, 55 }, { L"Młotek", O_HAMMER, C(150,105,60), C(90,92,100), 1.0f, 1, 52 }, { L"Kielnia", O_KNIFE, C(180,185,190), C(200,120,40), 0.5f, 2, 38 }, { L"Wiadro z gruzem", O_BUCKET, C(70,72,80), C(160,140,120), 7.5f, 1, 72 } },
 /* 16 Rozdzielnia */ { { L"Izolator ceramiczny", O_CONE, C(140,75,45), C(185,120,80), 3.0f, 1, 45 }, { L"Szczypce", O_SHEARS, C(120,125,135), C(235,190,30), 0.5f, 1, 18 }, { L"Szpula kabla", O_WHEEL, C(35,35,40), C(200,120,40), 4.0f, 0, 40 }, { L"Miernik", O_SLAB, C(235,195,30), C(110,170,120), 0.4f, 0, 8 } },
 /* 17 Gospodarstwo */{ { L"Widły", O_FORK, C(95,98,105), C(165,125,70), 2.2f, 3, 92 }, { L"Burak", O_FRUIT, C(130,35,70), C(90,150,60), 1.2f, 0, 12 }, { L"Bańka na mleko", O_CAN, C(190,195,200), C(120,125,135), 4.0f, 0, 48 }, { L"Kalosz", O_SHOE, C(50,90,55), C(30,50,32), 0.8f, 0, 5 } },
 /* 18 Sortownia */   { { L"Paczka", O_BOX, C(180,135,85), C(235,215,170), 2.5f, 0, 18 }, { L"Datownik", O_HAMMER, C(110,70,40), C(60,62,70), 0.6f, 0, 12 }, { L"Worek listów", O_PILLOW, C(70,90,140), C(235,235,225), 4.0f, 0, 20 }, { L"Nóż do listów", O_KNIFE, C(205,200,180), C(140,100,50), 0.1f, 2, 40 } },
 /* 19 Sąd */         { { L"Młotek sędziowski", O_HAMMER, C(120,70,35), C(110,62,30), 0.5f, 0, 18 }, { L"Kodeks karny", O_BOOK, C(110,25,30), C(225,195,90), 2.5f, 0, 25 }, { L"Karafka", O_BOTTLE, C(195,225,235), C(230,235,240), 1.3f, 1, 34 }, { L"Waga Temidy", O_DUMBBELL, C(215,175,60), C(160,125,40), 3.0f, 1, 50 } },
 /* 20 Klasztor */    { { L"Linijka siostry", O_STICK, C(205,165,100), C(60,40,28), 0.1f, 1, 10 }, { L"Gruby brewiarz", O_BOOK, C(28,26,30), C(220,190,90), 1.5f, 0, 16 }, { L"Garnek zupy", O_BUCKET, C(120,125,135), C(200,140,60), 2.5f, 0, 45 }, { L"Gromnica", O_STICK, C(240,232,200), C(255,190,60), 0.5f, 0, 8 } },
 /* 21 Księżyc */     { { L"Skała księżycowa", O_BRICK, C(140,140,146), C(190,190,196), 3.0f, 1, 52 }, { L"Klucz próżniowy", O_WRENCH, C(215,218,225), C(235,120,30), 1.5f, 1, 38 }, { L"Tubka z obiadem", O_CAN, C(200,205,215), C(60,100,200), 0.2f, 0, 2 }, { L"Hełm skafandra", O_HELMET, C(235,238,242), C(215,170,60), 3.0f, 0, 40 } },
 /* 22 Cyrk */        { { L"Tort", O_PLATE, C(245,230,200), C(230,60,110), 1.0f, 0, 2 }, { L"Maczuga żonglerska", O_CLUB, C(220,40,55), C(240,220,50), 0.4f, 0, 12 }, { L"Gumowa kaczka", O_PLUSH, C(250,210,40), C(240,120,30), 0.1f, 0, 1 }, { L"Młot cyrkowy", O_HAMMER, C(200,40,50), C(60,150,90), 5.5f, 0, 75 } },
 /* 23 Dachy */       { { L"Dachówka", O_SLAB, C(180,80,55), C(150,60,42), 2.0f, 2, 60 }, { L"Kula kominiarska", O_BALL, C(40,40,44), C(150,155,165), 4.0f, 1, 68 }, { L"Szczotka na linie", O_CLUB, C(35,32,30), C(150,110,60), 0.8f, 1, 15 }, { L"Cylinder", O_TOPHAT, C(24,24,28), C(200,40,40), 0.2f, 0, 1 } },
 /* 24 Las */         { { L"Siekiera", O_AXE, C(110,115,122), C(140,95,50), 2.0f, 3, 94 }, { L"Szyszka", O_CONE, C(130,90,50), C(165,120,70), 0.1f, 1, 3 }, { L"Pieniek", O_CAN, C(110,78,48), C(205,170,115), 6.0f, 0, 66 }, { L"Piła ręczna", O_SAW, C(175,180,188), C(200,100,40), 0.8f, 3, 84 } },
 /* 25 Serwerownia */ { { L"Klawiatura", O_SLAB, C(40,42,48), C(150,155,165), 0.9f, 0, 10 }, { L"Dysk twardy", O_BRICK, C(165,170,180), C(60,150,90), 0.6f, 1, 20 }, { L"Kubek z kawą", O_CUP, C(40,44,52), C(100,60,30), 0.4f, 0, 16 }, { L"Zasilacz serwerowy", O_BOX, C(150,155,165), C(35,35,40), 4.0f, 1, 44 } },
 /* 26 Kuźnia */      { { L"Młot kowalski", O_HAMMER, C(130,90,50), C(60,62,68), 4.5f, 1, 96 }, { L"Podkowa", O_CHAIN, C(90,92,100), C(140,142,150), 0.8f, 1, 38 }, { L"Rozżarzony pręt", O_STICK, C(90,60,50), C(255,120,30), 2.0f, 3, 90 }, { L"Kleszcze kowalskie", O_SHEARS, C(70,72,78), C(110,112,120), 1.5f, 1, 34 } },
 /* 27 Neony */       { { L"Szpilka", O_SHOE, C(220,30,80), C(30,25,30), 0.4f, 2, 44 }, { L"Flakon perfum", O_BOTTLE, C(230,150,200), C(220,185,60), 0.4f, 1, 18 }, { L"Torebka", O_BOX, C(240,90,160), C(220,185,60), 1.0f, 0, 7 }, { L"Rurka z neonu", O_STICK, C(90,240,230), C(240,90,200), 0.3f, 2, 40 } },
 /* 28 Mikołaj */     { { L"Śnieżka z kamieniem", O_BALL, C(240,246,252), C(200,215,235), 0.8f, 1, 24 }, { L"Prezent", O_BOX, C(200,35,45), C(60,170,80), 2.0f, 0, 10 }, { L"Laska cukrowa", O_STICK, C(240,240,240), C(215,30,45), 0.3f, 0, 4 }, { L"Worek węgla", O_PILLOW, C(120,90,60), C(30,30,34), 6.0f, 0, 55 } },
 /* 29 Piekarnia */   { { L"Bochenek chleba", O_BREAD, C(185,120,55), C(230,185,110), 1.0f, 0, 5 }, { L"Wałek piekarski", O_CLUB, C(215,175,115), C(150,110,65), 1.4f, 0, 32 }, { L"Nóż do chleba", O_KNIFE, C(200,205,212), C(120,75,40), 0.3f, 3, 74 }, { L"Worek mąki", O_PILLOW, C(235,228,210), C(190,150,100), 5.0f, 0, 28 } },
 /* 30 Pasieka */     { { L"Ramka z miodem", O_SLAB, C(200,150,60), C(245,190,40), 2.2f, 0, 14 }, { L"Słoik miodu", O_BOTTLE, C(235,170,30), C(230,230,220), 1.4f, 0, 32 }, { L"Podkurzacz", O_CAN, C(160,170,184), C(110,70,40), 0.9f, 0, 20 }, { L"Dłuto pasieczne", O_KNIFE, C(120,125,135), C(200,40,40), 0.4f, 2, 42 } },
 /* 31 Remont */      { { L"Puszka farby", O_BUCKET, C(185,190,200), C(40,120,210), 5.0f, 0, 55 }, { L"Wałek malarski", O_CLUB, C(60,62,70), C(240,200,50), 0.4f, 0, 4 }, { L"Szpachelka", O_KNIFE, C(190,195,200), C(40,90,170), 0.2f, 2, 30 }, { L"Deska", O_STICK, C(190,150,95), C(160,120,75), 3.0f, 1, 48 } },
 /* 32 Dojo */        { { L"Nunczako", O_CHAIN, C(110,65,35), C(150,155,165), 0.7f, 1, 55 }, { L"Shuriken", O_STAR, C(150,155,165), C(60,62,70), 0.1f, 3, 62 }, { L"Bokken", O_STICK, C(140,90,45), C(40,30,24), 0.8f, 1, 50 }, { L"Deska do łamania", O_SLAB, C(215,180,125), C(185,145,95), 0.9f, 0, 18 } },
 /* 33 Korty */       { { L"Rakieta", O_RACKET, C(40,120,220), C(240,240,230), 0.35f, 0, 18 }, { L"Piłka tenisowa", O_BALL, C(200,235,50), C(245,245,240), 0.06f, 0, 3 }, { L"Puchar turniejowy", O_CUP, C(205,210,220), C(120,80,40), 2.5f, 1, 40 }, { L"Hantel", O_DUMBBELL, C(50,52,60), C(60,180,120), 4.0f, 0, 70 } },
 /* 34 Open space */  { { L"Laptop", O_SLAB, C(150,155,165), C(80,160,220), 2.0f, 1, 30 }, { L"Zszywacz", O_BRICK, C(200,40,45), C(150,155,165), 0.4f, 1, 12 }, { L"Monitor", O_SLAB, C(30,32,38), C(120,230,160), 5.0f, 1, 55 }, { L"Kaktus w doniczce", O_POT, C(185,100,60), C(70,130,70), 1.2f, 2, 36 } },
 /* 35 Studio */      { { L"Mikrofon", O_CLUB, C(50,52,58), C(175,180,190), 0.4f, 0, 14 }, { L"Płyta winylowa", O_PLATE, C(22,22,26), C(30,100,225), 0.2f, 1, 12 }, { L"Głośnik", O_BOX, C(30,30,34), C(110,112,120), 6.0f, 0, 60 }, { L"Statyw", O_STICK, C(45,45,50), C(150,155,165), 2.2f, 1, 38 } },
 /* 36 Kebab */       { { L"Nóż do kebaba", O_KNIFE, C(205,210,218), C(30,30,34), 0.4f, 3, 88 }, { L"Butelka sosu", O_BOTTLE, C(240,240,230), C(210,60,40), 0.7f, 0, 5 }, { L"Bułka", O_BREAD, C(215,160,85), C(245,205,130), 0.2f, 0, 1 }, { L"Butla gazowa", O_CAN, C(40,90,180), C(150,155,165), 8.0f, 0, 99 } },
 /* 37 Osiedle */     { { L"Puszka napoju", O_CAN, C(200,40,45), C(225,228,232), 0.35f, 0, 6 }, { L"Deskorolka", O_SLAB, C(45,45,52), C(230,120,40), 2.5f, 0, 42 }, { L"Puszka sprayu", O_BOTTLE, C(60,180,90), C(30,30,34), 0.4f, 0, 12 }, { L"Kostka brukowa", O_BRICK, C(135,132,128), C(105,102,100), 3.5f, 1, 76 } },
 /* 38 Zbrojownia */  { { L"Maczuga", O_CLUB, C(95,65,40), C(90,92,100), 3.5f, 2, 93 }, { L"Hełm rycerski", O_HELMET, C(165,170,182), C(190,40,40), 3.0f, 1, 45 }, { L"Sztylet", O_KNIFE, C(200,205,215), C(110,60,35), 0.4f, 3, 85 }, { L"Puchar rycerski", O_CUP, C(150,155,165), C(215,175,60), 0.9f, 1, 24 } },
 /* 39 Warsztat */    { { L"Klucz francuski", O_WRENCH, C(170,175,185), C(200,40,40), 1.4f, 1, 46 }, { L"Opona", O_WHEEL, C(32,32,35), C(150,155,165), 8.0f, 0, 38 }, { L"Śrubokręt", O_KNIFE, C(150,155,165), C(235,135,30), 0.15f, 2, 52 }, { L"Akumulator", O_BOX, C(35,38,45), C(235,60,40), 7.5f, 1, 72 } }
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
    case O_BOOK:
        obox(0, 0, 0, 0.21f, 0.28f, 0.050f, paper);
        obox(0.004f, 0, 0.032f, 0.23f, 0.30f, 0.014f, a); obox(0.004f, 0, -0.032f, 0.23f, 0.30f, 0.014f, a);
        obox(-0.108f, 0, 0, 0.022f, 0.30f, 0.078f, a);
        obox(0.02f, 0.05f, 0.041f, 0.10f, 0.030f, 0.004f, b);
        if ((d >= &ITEMS[0][0] && d < &ITEMS[2][0]) || d == &ITEMS[20][1]) obox(0.02f, 0.025f, 0.041f, 0.028f, 0.13f, 0.004f, b);   /* ksiegi koscielne: krzyz */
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
    }
}

/* jak przedmiot lezy na ziemi: obrot wokol x (podluzne na boku, plaskie na plask) i wysokosc srodka */
static void itemRest(const ItemDef *d, float *tilt, float *height)
{
    *tilt = 0;
    switch (d->shape) {
    case O_HAMMER: case O_WRENCH: case O_KNIFE: case O_AXE: case O_STICK: case O_CLUB: case O_SHEARS: case O_SYRINGE:
    case O_FORK: case O_SAW: case O_RACKET: case O_PAN: case O_FISH: case O_BREAD: case O_CROSS: case O_KEY: case O_SWORD:
    case O_BROOM: case O_UMBRELLA: case O_SPOON: case O_SHOVEL: case O_PICKAXE: case O_PEN: case O_DRILL: case O_HOOK: case O_PADDLE: case O_NUNCHAKU: *tilt = 90; *height = 0.05f; break;
    case O_BOOK: case O_SLAB: case O_PLATE: case O_STAR: case O_WHEEL: case O_CHAIN: case O_PILLOW: *tilt = -90; *height = 0.05f; break;
    case O_BRICK: *tilt = 90; *height = 0.06f; break;
    case O_BALL: case O_DUMBBELL: case O_HELMET: case O_SHOE: case O_PLUSH: *height = 0.10f; break;
    case O_BOTTLE: *height = 0.17f; break;
    case O_CUP: *height = 0.12f; break;
    case O_TOPHAT: *height = 0.08f; break;
    case O_BUCKET: case O_POT: case O_LANTERN: *height = 0.13f; break;
    default: *height = 0.16f; break;
    }
}

/* ------------------------------------------------------------ stan: lezace, lecace, w rekach, upadki */
#define MAX_ITEMS 28
#define ITEMS_PER_ROUND 14
#define W_THROWN (-2)               /* "bron" w tabeli zabojstw: rzucony przedmiot */

typedef struct { int on, kind; V3 p; float yaw; } GroundItem;
typedef struct { int live, kind, from, hot; V3 p, v; float spin, age; } ThrownItem;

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

#define PRAISE_TIME 2.2f
static float praiseT;                                     /* okienko pochwaly po celnym rzucie */
static int praiseKind, praiseKill;

#define PICK_ANIM 0.45f
#define TOSS_ANIM 0.30f

static const ItemDef *itemDef(int kind) { return &ITEMS[curMap][kind]; }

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
