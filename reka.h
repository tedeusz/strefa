/* reka.h - bron reczna zawodu (zamiast noza): 5 przedmiotow na kazda z 48 postaci.
 * Co runde kazdy losuje jeden. Obrazenia to dawne obrazenia noza razy 0,8 ... 1,2 wedlug tego, jak
 * niebezpieczna jest rzecz (ostrosc i waga). W kazdym zawodzie jest po jednym przedmiocie z kazdym
 * mnoznikiem, wiec suma obrazen jest wszedzie taka sama. Wlaczany po przedmioty.h. */

#define HAND_KINDS 5
#define C(r, g, b) { r, g, b }
#define WOOD C(140, 95, 50)
#define STEEL C(190, 196, 208)
#define IRON C(90, 94, 104)
#define GOLD C(222, 184, 60)
#define BLACK C(30, 30, 34)
#define WHITE C(238, 238, 242)
#define RED C(200, 35, 40)
#define BLUE C(40, 90, 180)

/* { nazwa, ksztalt, kolor glowny, kolor dodatku, kg, ostrosc 0-3, 0 } */
static const ItemDef HAND[NCHAR][HAND_KINDS] = {
 /* 0 Papiez */ { { L"Ferula papieska", O_CROSS, GOLD, C(240,215,110), 1.9f, 1, 0 }, { L"Klucz św. Piotra", O_KEY, GOLD, C(190,190,200), 1.2f, 1, 0 }, { L"Kadzielnica", O_CENSER, C(205,170,60), C(110,90,60), 1.5f, 0, 0 }, { L"Mszał w okuciu", O_BOOK, C(150,25,35), GOLD, 2.6f, 0, 0 }, { L"Kropidło", O_ASPERGIL, WOOD, STEEL, 0.4f, 0, 0 } },
 /* 1 Biskup */ { { L"Pastorał biskupi", O_HOOK, C(205,170,60), C(240,215,110), 1.8f, 1, 0 }, { L"Krzyż biskupi", O_CROSS, GOLD, C(130,40,140), 0.6f, 1, 0 }, { L"Mitra", O_MITRE, C(120,35,120), GOLD, 0.3f, 0, 0 }, { L"Gruby brewiarz", O_BOOK, C(70,30,90), GOLD, 1.4f, 0, 0 }, { L"Świecznik katedralny", O_CANDELABRA, GOLD, C(240,232,200), 2.8f, 1, 0 } },
 /* 2 Krol */ { { L"Miecz koronacyjny", O_SWORD, STEEL, GOLD, 2.0f, 3, 0 }, { L"Berło", O_SCEPTRE, GOLD, RED, 1.4f, 1, 0 }, { L"Jabłko królewskie", O_BALL, GOLD, RED, 2.2f, 0, 0 }, { L"Korona", O_CROWN, GOLD, RED, 1.2f, 1, 0 }, { L"Pieczęć królewska", O_STAMP, C(130,30,30), GOLD, 0.8f, 0, 0 } },
 /* 3 Krolowa */ { { L"Wachlarz", O_FAN, C(190,50,120), GOLD, 0.2f, 0, 0 }, { L"Lusterko ręczne", O_MIRROR, GOLD, C(190,220,240), 0.6f, 1, 0 }, { L"Parasolka dworska", O_UMBRELLA, C(80,90,200), GOLD, 0.7f, 1, 0 }, { L"Berło królowej", O_SCEPTRE, GOLD, BLUE, 1.2f, 1, 0 }, { L"Szpila do włosów", O_KNIFE, STEEL, GOLD, 0.1f, 3, 0 } },
 /* 4 Policjant */ { { L"Pałka teleskopowa", O_STICK, BLACK, STEEL, 0.7f, 1, 0 }, { L"Latarka policyjna", O_TORCH, BLACK, C(250,230,140), 1.3f, 1, 0 }, { L"Kajdanki", O_CHAIN, STEEL, IRON, 0.4f, 0, 0 }, { L"Lizak do kontroli", O_STOP, RED, WHITE, 0.3f, 0, 0 }, { L"Paralizator", O_TASER, BLACK, C(240,200,40), 0.4f, 2, 0 } },
 /* 5 Strazak */ { { L"Topór strażacki", O_AXE, RED, C(150,105,60), 2.4f, 3, 0 }, { L"Łom ratowniczy", O_HOOK, IRON, RED, 4.5f, 2, 0 }, { L"Bosak strażacki", O_HOOK, RED, WOOD, 2.2f, 2, 0 }, { L"Prądownica", O_NOZZLE, C(200,160,70), RED, 1.5f, 0, 0 }, { L"Gaśnica ręczna", O_EXTING, RED, BLACK, 3.5f, 0, 0 } },
 /* 6 Zolnierz */ { { L"Bagnet", O_SWORD, STEEL, C(60,70,45), 0.5f, 3, 0 }, { L"Saperka", O_SHOVEL, C(75,85,60), WOOD, 1.2f, 2, 0 }, { L"Kolba karabinu", O_STOCK, WOOD, IRON, 2.0f, 1, 0 }, { L"Hełm bojowy", O_HELMET, C(85,95,60), C(60,68,45), 1.5f, 0, 0 }, { L"Menażka", O_CAN, C(110,120,90), C(70,76,60), 0.5f, 0, 0 } },
 /* 7 Zul */ { { L"Butelka po winie", O_BOTTLE, C(60,100,50), C(200,200,160), 0.5f, 2, 0 }, { L"Kij", O_STICK, WOOD, WOOD, 0.8f, 1, 0 }, { L"Reklamówka z puszkami", O_SACK, WHITE, RED, 1.5f, 0, 0 }, { L"Pół litra", O_BOTTLE, WHITE, RED, 0.9f, 1, 0 }, { L"Wczorajsza gazeta", O_BOOK, C(200,200,196), C(60,60,66), 0.3f, 0, 0 } },
 /* 8 Kamil */ { { L"Rozjebana klawiatura", O_KEYBOARD, C(30,30,34), C(200,50,40), 0.9f, 0, 0 }, { L"Laptop z bugami", O_LAPTOP, C(60,62,70), C(220,60,50), 2.2f, 1, 0 }, { L"Kubek zimnej kawy", O_MUG, C(30,30,34), C(90,55,30), 0.4f, 0, 0 }, { L"Puszka energetyka", O_CAN, C(30,180,60), C(20,20,24), 0.3f, 0, 0 }, { L"Kabel od ładowarki", O_CABLE, C(240,240,240), C(60,60,66), 0.2f, 0, 0 } },
 /* 9 Pilot */ { { L"Walizka pilota", O_BOX, BLACK, GOLD, 5.0f, 0, 0 }, { L"Łopata śmigła", O_PROP, C(60,62,70), C(240,200,40), 3.2f, 2, 0 }, { L"Młotek ratunkowy", O_HAMMER, C(240,120,30), STEEL, 0.4f, 2, 0 }, { L"Drążek sterowy", O_YOKE, BLACK, RED, 1.2f, 1, 0 }, { L"Pałka sygnałowa", O_STICK, C(250,130,30), WHITE, 0.3f, 0, 0 } },
 /* 10 Lekarka */ { { L"Skalpel", O_KNIFE, STEEL, IRON, 0.1f, 3, 0 }, { L"Młotek neurologiczny", O_REFLEX, STEEL, RED, 0.3f, 1, 0 }, { L"Stetoskop", O_STETHO, C(40,50,70), STEEL, 0.3f, 0, 0 }, { L"Piła chirurgiczna", O_SAW, STEEL, IRON, 0.6f, 3, 0 }, { L"Otoskop", O_OTOSCOPE, BLACK, STEEL, 0.2f, 0, 0 } },
 /* 11 Pielegniarka */ { { L"Strzykawka", O_SYRINGE, C(230,240,245), RED, 0.1f, 3, 0 }, { L"Nożyczki opatrunkowe", O_SHEARS, STEEL, IRON, 0.2f, 2, 0 }, { L"Basen szpitalny", O_PAN, C(215,225,230), C(170,185,195), 0.9f, 0, 0 }, { L"Stojak od kroplówki", O_STICK, STEEL, IRON, 3.0f, 1, 0 }, { L"Termometr", O_PEN, WHITE, RED, 0.05f, 0, 0 } },
 /* 12 Ratownik */ { { L"Nożyce ratownicze", O_SHEARS, STEEL, BLACK, 0.3f, 2, 0 }, { L"Butla tlenowa", O_CYL, WHITE, BLUE, 5.0f, 0, 0 }, { L"Łyżki defibrylatora", O_DEFIB, C(220,50,40), STEEL, 1.0f, 0, 0 }, { L"Szyna Kramera", O_STICK, C(235,120,30), IRON, 0.8f, 1, 0 }, { L"Deska ortopedyczna", O_BOARD, C(240,200,40), BLACK, 4.0f, 1, 0 } },
 /* 13 Kucharz */ { { L"Tasak", O_CLEAVER, STEEL, C(60,40,28), 1.0f, 3, 0 }, { L"Nóż szefa kuchni", O_SWORD, STEEL, BLACK, 0.3f, 3, 0 }, { L"Patelnia żeliwna", O_PAN, C(45,45,50), BLACK, 3.0f, 0, 0 }, { L"Wałek", O_ROLLPIN, C(205,165,105), C(150,110,65), 1.2f, 0, 0 }, { L"Chochla", O_SPOON, STEEL, IRON, 0.4f, 0, 0 } },
 /* 14 Gornik */ { { L"Kilof", O_PICKAXE, IRON, C(140,100,55), 3.5f, 3, 0 }, { L"Łopata górnicza", O_SHOVEL, IRON, WOOD, 2.5f, 2, 0 }, { L"Pyrlik", O_HAMMER, WOOD, IRON, 4.0f, 1, 0 }, { L"Lampa górnicza", O_LANTERN, C(190,150,60), C(255,225,120), 2.0f, 0, 0 }, { L"Świder ręczny", O_DRILL, IRON, C(240,200,40), 2.2f, 2, 0 } },
 /* 15 Budowlaniec */ { { L"Młotek ciesielski", O_HAMMER, C(150,105,60), IRON, 1.0f, 1, 0 }, { L"Kielnia", O_TROWEL, STEEL, C(200,120,40), 0.5f, 2, 0 }, { L"Łom", O_HOOK, C(190,40,35), IRON, 2.8f, 2, 0 }, { L"Poziomica", O_LEVEL, C(240,190,30), BLACK, 0.8f, 0, 0 }, { L"Łopata", O_SHOVEL, IRON, WOOD, 3.0f, 2, 0 } },
 /* 16 Elektryk */ { { L"Śrubokręt izolowany", O_SCREWD, STEEL, RED, 0.15f, 2, 0 }, { L"Szczypce boczne", O_SHEARS, IRON, C(240,190,30), 0.4f, 1, 0 }, { L"Miernik", O_METER, C(235,195,30), C(110,170,120), 0.4f, 0, 0 }, { L"Wiertarka udarowa", O_DRILL, BLUE, BLACK, 3.0f, 2, 0 }, { L"Szpula kabla", O_WHEEL, BLACK, C(200,120,40), 4.0f, 0, 0 } },
 /* 17 Rolnik */ { { L"Widły", O_FORK, IRON, WOOD, 2.2f, 3, 0 }, { L"Sierp", O_HOOK, STEEL, WOOD, 0.6f, 3, 0 }, { L"Motyka", O_PICKAXE, IRON, WOOD, 1.8f, 2, 0 }, { L"Grabie", O_BROOM, IRON, WOOD, 1.5f, 1, 0 }, { L"Bańka na mleko", O_CHURN, STEEL, IRON, 4.0f, 0, 0 } },
 /* 18 Listonosz */ { { L"Torba z listami", O_MAILBAG, C(100,65,35), GOLD, 3.5f, 0, 0 }, { L"Nóż do listów", O_KNIFE, C(205,200,180), C(140,100,50), 0.1f, 2, 0 }, { L"Datownik", O_STAMP, C(110,70,40), IRON, 0.6f, 0, 0 }, { L"Pompka rowerowa", O_STICK, BLACK, STEEL, 0.7f, 0, 0 }, { L"Parasol listonosza", O_UMBRELLA, C(30,50,110), C(240,200,50), 0.7f, 1, 0 } },
 /* 19 Sedzia */ { { L"Młotek sędziowski", O_HAMMER, C(120,70,35), C(110,62,30), 0.5f, 0, 0 }, { L"Kodeks karny", O_BOOK, C(110,25,30), C(225,195,90), 2.5f, 0, 0 }, { L"Łańcuch sędziowski", O_CHAIN, GOLD, C(130,40,140), 0.9f, 0, 0 }, { L"Waga Temidy", O_SCALES, GOLD, C(160,125,40), 3.0f, 1, 0 }, { L"Miecz Temidy", O_SWORD, STEEL, GOLD, 1.8f, 3, 0 } },
 /* 20 Zakonnica */ { { L"Linijka siostry", O_STICK, C(205,165,100), C(60,40,28), 0.1f, 1, 0 }, { L"Duży krucyfiks", O_CROSS, WOOD, GOLD, 1.2f, 1, 0 }, { L"Różaniec", O_ROSARY, C(80,45,30), STEEL, 0.2f, 0, 0 }, { L"Brewiarz", O_BOOK, BLACK, GOLD, 1.5f, 0, 0 }, { L"Chochla od zupy", O_SPOON, STEEL, IRON, 0.6f, 0, 0 } },
 /* 21 Astronautka */ { { L"Klucz próżniowy", O_WRENCH, STEEL, C(235,120,30), 1.5f, 1, 0 }, { L"Świder księżycowy", O_DRILL, WHITE, C(235,120,30), 2.5f, 2, 0 }, { L"Maszt z flagą", O_FLAG, WHITE, RED, 1.2f, 1, 0 }, { L"Młotek geologiczny", O_PICKAXE, IRON, BLUE, 1.0f, 2, 0 }, { L"Tubka z obiadem", O_TUBE, C(200,205,215), BLUE, 0.2f, 0, 0 } },
 /* 22 Klaun */ { { L"Młot z piszczałką", O_HAMMER, C(250,210,40), C(60,160,230), 0.5f, 0, 0 }, { L"Maczuga żonglerska", O_CLUB, RED, C(240,220,50), 0.4f, 0, 0 }, { L"Gumowy kurczak", O_CHICKEN, C(250,215,90), RED, 0.2f, 0, 0 }, { L"Tort", O_CAKE, C(245,230,200), C(230,60,110), 1.0f, 0, 0 }, { L"Młot cyrkowy", O_HAMMER, RED, C(60,150,90), 5.0f, 1, 0 } },
 /* 23 Kominiarz */ { { L"Szczotka kominiarska", O_BROOM, BLACK, C(150,110,60), 0.8f, 0, 0 }, { L"Kula na linie", O_BALL, C(40,40,44), STEEL, 4.0f, 1, 0 }, { L"Skrobak do sadzy", O_SHOVEL, IRON, WOOD, 0.8f, 2, 0 }, { L"Wycior", O_STICK, IRON, BLACK, 1.0f, 1, 0 }, { L"Cylinder", O_TOPHAT, BLACK, RED, 0.2f, 0, 0 } },
 /* 24 Lesnik */ { { L"Siekiera leśna", O_AXE, IRON, C(140,95,50), 2.0f, 3, 0 }, { L"Maczeta", O_SWORD, STEEL, BLACK, 0.7f, 3, 0 }, { L"Piła ogrodnicza", O_SAW, STEEL, C(200,100,40), 0.8f, 2, 0 }, { L"Lornetka", O_BINOC, C(50,70,45), BLACK, 0.9f, 0, 0 }, { L"Cechówka leśna", O_HAMMER, WOOD, C(190,40,35), 1.4f, 1, 0 } },
 /* 25 Programista */ { { L"Klawiatura", O_KEYBOARD, C(40,42,48), STEEL, 0.9f, 0, 0 }, { L"Laptop", O_LAPTOP, STEEL, C(80,160,220), 2.0f, 1, 0 }, { L"Kubek z kawą", O_MUG, C(40,44,52), C(100,60,30), 0.4f, 0, 0 }, { L"Dysk twardy", O_HDD, STEEL, C(60,150,90), 0.6f, 1, 0 }, { L"Kabel sieciowy", O_CABLE, BLUE, C(220,220,225), 0.2f, 0, 0 } },
 /* 26 Thomas Blacksmither */ { { L"Złote pióro", O_PEN, GOLD, BLACK, 0.1f, 2, 0 }, { L"Skórzana teczka", O_BOX, C(60,35,20), GOLD, 2.0f, 0, 0 }, { L"Statuetka prezesa", O_CUP, GOLD, BLACK, 3.0f, 1, 0 }, { L"Kij golfowy", O_HOOK, STEEL, BLACK, 0.5f, 1, 0 }, { L"Gruby regulamin", O_BOOK, C(150,18,30), WHITE, 2.5f, 0, 0 } },
 /* 27 Prostytutka */ { { L"Szpilka", O_SHOE, C(220,30,80), BLACK, 0.4f, 2, 0 }, { L"Torebka", O_HANDBAG, C(240,90,160), GOLD, 1.0f, 0, 0 }, { L"Flakon perfum", O_BOTTLE, C(230,150,200), GOLD, 0.4f, 0, 0 }, { L"Szminka", O_PEN, GOLD, RED, 0.05f, 0, 0 }, { L"Boa z piór", O_BOA, C(240,60,150), C(255,200,225), 0.2f, 0, 0 } },
 /* 28 Mikolaj */ { { L"Rózga", O_BROOM, C(150,110,60), RED, 0.4f, 1, 0 }, { L"Worek prezentów", O_SACK, C(170,35,35), GOLD, 4.0f, 0, 0 }, { L"Laska cukrowa", O_HOOK, WHITE, RED, 0.3f, 0, 0 }, { L"Dzwonek Mikołaja", O_BELL, GOLD, RED, 0.9f, 0, 0 }, { L"Pastorał Mikołaja", O_HOOK, GOLD, RED, 2.0f, 1, 0 } },
 /* 29 Piekarz */ { { L"Wałek piekarski", O_ROLLPIN, C(215,175,115), C(150,110,65), 1.4f, 0, 0 }, { L"Nóż do chleba", O_SWORD, STEEL, C(120,75,40), 0.3f, 3, 0 }, { L"Łopata piekarska", O_PEEL, C(205,165,105), WOOD, 1.5f, 1, 0 }, { L"Czerstwa bagietka", O_BAGUETTE, C(215,160,85), C(185,120,55), 0.4f, 0, 0 }, { L"Trzepaczka", O_WHISK, STEEL, RED, 0.2f, 0, 0 } },
 /* 30 Pszczelarz */ { { L"Dłuto pasieczne", O_KNIFE, IRON, RED, 0.4f, 2, 0 }, { L"Podkurzacz", O_SMOKER, STEEL, C(110,70,40), 0.9f, 0, 0 }, { L"Ramka z miodem", O_SLAB, C(200,150,60), C(245,190,40), 2.2f, 0, 0 }, { L"Widelec do miodu", O_FORK, STEEL, WOOD, 0.2f, 3, 0 }, { L"Szczotka od pszczół", O_BROOM, C(235,225,190), WOOD, 0.2f, 0, 0 } },
 /* 31 Malarz */ { { L"Pędzel ławkowiec", O_BROOM, C(225,215,180), WOOD, 0.4f, 0, 0 }, { L"Wałek malarski", O_ROLLER, BLUE, C(240,200,50), 0.5f, 0, 0 }, { L"Szpachelka", O_KNIFE, STEEL, BLUE, 0.2f, 2, 0 }, { L"Puszka farby", O_BUCKET, STEEL, BLUE, 5.0f, 0, 0 }, { L"Kij od wałka", O_STICK, C(240,200,50), IRON, 1.2f, 1, 0 } },
 /* 32 Karateka */ { { L"Katana", O_SWORD, STEEL, BLACK, 1.1f, 3, 0 }, { L"Nunczako", O_NUNCHAKU, C(110,65,35), STEEL, 0.7f, 1, 0 }, { L"Bokken", O_STICK, C(140,90,45), C(40,30,24), 0.9f, 1, 0 }, { L"Sai", O_FORK, STEEL, RED, 0.7f, 2, 0 }, { L"Tonfa", O_HOOK, WOOD, BLACK, 0.6f, 0, 0 } },
 /* 33 Tenisistka */ { { L"Rakieta", O_RACKET, BLUE, C(240,240,230), 0.35f, 0, 0 }, { L"Puchar turniejowy", O_CUP, STEEL, C(120,80,40), 2.5f, 1, 0 }, { L"Bidon", O_BOTTLE, C(60,180,120), WHITE, 0.7f, 0, 0 }, { L"Słupek od siatki", O_STICK, IRON, WHITE, 3.0f, 1, 0 }, { L"Korba od siatki", O_WRENCH, STEEL, C(60,180,120), 1.0f, 1, 0 } },
 /* 34 Michael Goat */ { { L"Kubek \"Super szef\"", O_MUG, WHITE, C(120,230,160), 0.4f, 0, 0 }, { L"Laptop służbowy", O_LAPTOP, IRON, C(120,230,160), 2.0f, 1, 0 }, { L"Teczka z podwyżkami", O_BOOK, C(40,120,80), GOLD, 0.8f, 0, 0 }, { L"Marker", O_PEN, C(60,180,90), BLACK, 0.05f, 0, 0 }, { L"Wskaźnik", O_STICK, STEEL, RED, 0.2f, 1, 0 } },
 /* 35 Tede */ { { L"Anemometr", O_ANEMO, C(52,60,74), C(240,180,40), 0.3f, 0, 0 }, { L"Bańka oleju", O_OILJUG, C(206,160,40), C(244,242,234), 1.2f, 0, 0 }, { L"Lutownica", O_SOLDER, BLUE, C(30,30,34), 0.35f, 2, 0 }, { L"Oscyloskop", O_OSCILLO, C(196,200,208), C(90,255,130), 2.6f, 1, 0 }, { L"Panel fotowoltaiczny", O_PANEL, C(26,44,120), C(200,204,214), 9.0f, 1, 0 } },
 /* 36 Prince */ { { L"Nóż do kebaba", O_SWORD, STEEL, BLACK, 0.6f, 3, 0 }, { L"Rożen", O_STICK, STEEL, C(150,70,40), 1.8f, 2, 0 }, { L"Butelka sosu", O_BOTTLE, WHITE, C(210,60,40), 0.7f, 0, 0 }, { L"Szczypce do mięsa", O_SHEARS, STEEL, BLACK, 0.3f, 1, 0 }, { L"Szufelka do frytek", O_SHOVEL, STEEL, BLACK, 0.5f, 1, 0 } },
 /* 37 Pezet */ { { L"Pierdząca poduszka", O_WHOOPEE, C(220,60,120), BLACK, 0.1f, 0, 0 }, { L"Przepychacz do kibla", O_PLUNGER, RED, WOOD, 0.7f, 0, 0 }, { L"Luneta snajperska", O_SCOPE, C(48,50,58), C(120,126,140), 0.9f, 1, 0 }, { L"Puchar 'Szef roku'", O_CUP, C(226,176,60), BLACK, 2.5f, 1, 0 }, { L"Gilotyna do papieru", O_GUILLOTINE, C(190,150,96), BLACK, 3.0f, 3, 0 } },
 /* 38 Stefan */ { { L"Packa na bugi", O_PADDLE, C(60,180,90), BLACK, 0.2f, 0, 0 }, { L"Telefon testowy", O_SLAB, BLACK, C(80,160,220), 0.2f, 0, 0 }, { L"Gamepad", O_GAMEPAD, C(40,42,48), RED, 0.35f, 0, 0 }, { L"Szpikulec od kebaba", O_KNIFE, STEEL, C(150,70,40), 0.3f, 3, 0 }, { L"Raport z błędami", O_BOOK, C(190,40,40), WHITE, 1.5f, 0, 0 } },
 /* 39 Mechanik */ { { L"Klucz francuski", O_WRENCH, STEEL, RED, 1.4f, 1, 0 }, { L"Śrubokręt płaski", O_SCREWD, STEEL, C(235,135,30), 0.15f, 2, 0 }, { L"Łyżka do opon", O_HOOK, IRON, STEEL, 1.6f, 1, 0 }, { L"Młotek blacharski", O_HAMMER, WOOD, IRON, 0.8f, 1, 0 }, { L"Lewarek", O_DUMBBELL, RED, IRON, 4.0f, 0, 0 } },
 /* 40 Tomek */ { { L"Patchcord", O_CABLE, C(60,120,220), BLACK, 0.2f, 0, 0 }, { L"Dysk twardy", O_HDD, STEEL, C(70,76,90), 0.7f, 1, 0 }, { L"Klucz imbusowy", O_WRENCH, STEEL, BLACK, 0.15f, 2, 0 }, { L"Laptop admina", O_LAPTOP, IRON, C(70,130,255), 2.0f, 1, 0 }, { L"Zasilacz serwerowy", O_BATTERY, C(60,64,72), C(60,220,90), 3.5f, 1, 0 } },
 /* 41 Marek */ { { L"Kryminał w twardej oprawie", O_BOOK, C(30,30,36), C(200,40,40), 0.7f, 0, 0 }, { L"Kreda", O_PEN, WHITE, WHITE, 0.03f, 0, 0 }, { L"Cyrkiel", O_SCREWD, STEEL, C(60,60,70), 0.1f, 2, 0 }, { L"Praca doktorska", O_BOOK, C(40,70,130), C(236,228,200), 3.2f, 0, 0 }, { L"Lupa detektywa", O_MIRROR, C(120,86,50), C(190,220,240), 0.4f, 1, 0 } },
 /* 42 Katarzyna */ { { L"Mikrofon reporterski", O_STICK, BLACK, C(200,50,60), 0.5f, 1, 0 }, { L"Smycz Goldena", O_CHAIN, C(150,100,50), STEEL, 0.3f, 0, 0 }, { L"Zbiór reportaży", O_BOOK, C(150,40,40), C(236,228,200), 1.2f, 0, 0 }, { L"Piwo bezglutenowe", O_BOTTLE, C(70,120,60), GOLD, 0.6f, 1, 0 }, { L"Piłka dla psa", O_BALL, C(210,230,60), WHITE, 0.15f, 0, 0 } },
 /* 43 Krzychu */ { { L"Kapelusz z żartami", O_TOPHAT, BLACK, RED, 0.3f, 0, 0 }, { L"Półlitrówka", O_BOTTLE, C(220,230,235), C(200,40,40), 0.9f, 1, 0 }, { L"Kubek z piwem", O_MUG, C(190,140,40), WHITE, 0.6f, 1, 0 }, { L"Raport z testów", O_BOOK, C(240,240,236), C(40,150,70), 1.0f, 0, 0 }, { L"Klawiatura", O_KEYBOARD, C(40,42,48), C(200,200,210), 1.1f, 0, 0 } },
 /* 44 Zona Krzycha */ { { L"Wałek do ciasta", O_ROLLPIN, C(215,175,115), C(150,110,65), 1.2f, 0, 0 }, { L"Miotła", O_BROOM, C(190,160,90), WOOD, 1.0f, 0, 0 }, { L"Patelnia teflonowa", O_PAN, C(40,40,46), BLACK, 2.0f, 1, 0 }, { L"Kapeć", O_SHOE, C(200,90,110), WHITE, 0.3f, 0, 0 }, { L"Lista obowiązków", O_SLAB, WHITE, C(214,255,60), 0.2f, 1, 0 } },
 /* 45 PeeDee */ { { L"Nóż do linek", O_KNIFE, STEEL, C(220,50,48), 0.2f, 3, 0 }, { L"Kask skoczka", O_HELMET, C(220,50,48), BLACK, 1.0f, 0, 0 }, { L"Lakierki taneczne", O_SHOE, BLACK, WHITE, 0.8f, 1, 0 }, { L"Kluczyk do SUV-a", O_KEY, BLACK, STEEL, 0.1f, 1, 0 }, { L"Pozwolenie na broń", O_SLAB, WHITE, C(60,90,160), 0.05f, 0, 0 } },
 /* 46 Michal */ { { L"Słownik ortograficzny", O_BOOK, C(40,60,120), GOLD, 2.4f, 0, 0 }, { L"Czerwony długopis", O_PEN, RED, BLACK, 0.02f, 1, 0 }, { L"Różaniec", O_ROSARY, C(80,45,30), STEEL, 0.1f, 0, 0 }, { L"Kremówka", O_CAKE, C(240,220,150), C(250,245,230), 0.3f, 0, 0 }, { L"Lupa korektora", O_MIRROR, C(120,86,50), C(190,220,240), 0.4f, 1, 0 } },
 /* 47 Prezydent */ { { L"Pieczęć państwowa", O_STAMP, C(80,60,40), GOLD, 0.8f, 0, 0 }, { L"Tom dziejów Polski", O_BOOK, C(110,25,30), GOLD, 3.0f, 0, 0 }, { L"Pióro wieczne", O_PEN, BLACK, GOLD, 0.05f, 2, 0 }, { L"Flaga na drzewcu", O_FLAG, WHITE, RED, 0.8f, 0, 0 }, { L"Replika szabli", O_SWORD, STEEL, GOLD, 1.2f, 3, 0 } }
};
#undef C
#undef WOOD
#undef STEEL
#undef IRON
#undef GOLD
#undef BLACK
#undef WHITE
#undef RED
#undef BLUE

/* jak niebezpieczna rzecz: ostrosc liczy sie podwojnie, waga do 4 kg */
static float handDanger(const ItemDef *d) { return d->sharp * 2.0f + (d->kg < 4.0f ? d->kg : 4.0f); }

/* miejsce przedmiotu w zawodzie: 0 najmniej niebezpieczny ... 4 najbardziej */
static int handRank(int ch, int kind)
{
    float me = handDanger(&HAND[ch][kind]);
    int k, r = 0;
    for (k = 0; k < HAND_KINDS; k++) {
        float other = handDanger(&HAND[ch][k]);
        if (other < me || (other == me && k < kind)) r++;
    }
    return r;
}

/* mnoznik obrazen dawnego noza: 0,8 / 0,9 / 1,0 / 1,1 / 1,2 */
static float handFactor(int ch, int kind) { return 0.8f + 0.1f * handRank(ch, kind); }
static int handPercent(int ch, int kind) { return (handRank(ch, kind) - 2) * 10; }

static int handKind[MAX_BOTS + 1];          /* ktory z pieciu przedmiotow ma w tej rundzie (indeks: id) */
