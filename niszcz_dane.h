/* niszcz_dane.h - GENEROWANY przez tools/niszcz_dane.py, nie edytowac recznie. */

enum {
    DD_WIN_WOOD,
    DD_WIN_WHITE,
    DD_WIN_BARS,
    DD_WIN_SHOP,
    DD_PORTHOLE,
    DD_WIN_STAINED,
    DD_ROSE,
    DD_DOOR_WOOD,
    DD_DOOR_GLASS,
    DD_WIN_PASS,
    DD_DOOR_CELL,
    DD_DOOR_SHOJI,
    DD_DOOR_TOILET,
    DD_DOOR_COLD,
    DD_DOOR_BARN,
    DD_DOOR_AIR,
    DD_DOOR_HOSP,
    DD_FOUNTAIN,
    DD_FOUNTAIN2,
    DD_BALLOON,
    DD_BALLOONS,
    DD_VASE,
    DD_VASE_MING,
    DD_BUST,
    DD_ANGEL,
    DD_SAINT,
    DD_ARMOR,
    DD_CASE,
    DD_CASE_RELIC,
    DD_CASE_WALL,
    DD_BARREL,
    DD_BARREL_BEER,
    DD_BARREL_FUEL,
    DD_BARREL_WATER,
    DD_MILK,
    DD_CRATES,
    DD_CRATES_MIL,
    DD_PARCELS,
    DD_GIFTS,
    DD_VENDING,
    DD_COFFEE,
    DD_FRIDGE,
    DD_AQUARIUM,
    DD_TANK,
    DD_PINATA,
    DD_HAY,
    DD_HIVE,
    DD_HIVE_WILD,
    DD_CAKE,
    DD_CAKE_CIRCUS,
    DD_SERVER,
    DD_RACK_K8S,
    DD_MONITOR,
    DD_TV,
    DD_COPIER,
    DD_LAMP,
    DD_LAMP_PARK,
    DD_LAMP_MINE,
    DD_LANTERN_SHIP,
    DD_SNOWMAN,
    DD_SIGN_TRAIL,
    DD_BOARD_CHALK,
    DD_SIGN_ROAD,
    DD_BOARD_NOTICE,
    DD_BOARD_KANBAN,
    DD_BOARD_MENU,
    DD_BOARD_FLIGHT,
    DD_MIRROR,
    DD_MIRROR_FUN,
    DD_DISCO,
    DD_NEON,
    DD_SACK_FLOUR,
    DD_SACK_CEMENT,
    DD_SACK_COAL,
    DD_SACK_PLASTER,
    DD_BIN,
    DD_TIRES,
    DD_PAINT,
    DD_TARGET,
    DD_DUMMY,
    DD_BOARDS,
    DD_SOLAR,
    DD_CABINET,
    DD_CABINET_PV,
    DD_SHELF_JARS,
    DD_SHELF_PLATES,
    DD_SHELF_MUGS,
    DD_SHELF_BOTTLES,
    DD_MUSH,
    DD_LOGS,
    DD_GLOBE,
    DD_CLOCK,
    DD_COOP,
    DD_DISH,
    DD_POT,
    DD_STALL,
    DD_INSUL,
    DD_CART,
    DD_WINDSH,
    DD_HYDRANT,
    DD_SCALES,
    DD_PLANT,
    DD_BENCH,
    DD_ORNAMENT,
    DD_XTREE,
    DD_CANDLES,
    DD_PIPES,
    DD_TRAMP,
    DD_COUNT
};

static const DestDef DESTDEF[DD_COUNT] = {
    [DD_WIN_WOOD] = { L"Szyba w oknie", L"DZIN!", SH_WINDOW, 0, DM_WALL, DS_GLASS, 1, 0, 0x8a5a32, 0xbfe3f2, 0xd9c9a0, 0xdff2fb, 0x000000, 1.20f, 1.40f, 0.14f, 0.90f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_WIN_WHITE] = { L"Okno z firanką", L"DZIN!", SH_WINDOW, 1, DM_WALL, DS_GLASS, 1, 0, 0xf0f0ea, 0xc8e6f4, 0xd96a8a, 0xdff2fb, 0x000000, 1.20f, 1.40f, 0.14f, 0.90f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_WIN_BARS] = { L"Okno z kratą", L"KLINK!", SH_WINDOW, 2, DM_WALL, DS_GLASS, 1, 0, 0x6c7078, 0xbcd8e6, 0x44484e, 0xdff2fb, 0x000000, 1.20f, 1.40f, 0.16f, 0.90f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_WIN_SHOP] = { L"Witryna sklepowa", L"TRZASK! PROMOCJA!", SH_WINDOW, 3, DM_WALL, DS_GLASS, 1, 0, 0x3a3d44, 0xc9e6f2, 0xe03030, 0xdff2fb, 0x000000, 1.40f, 1.90f, 0.14f, 0.35f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_PORTHOLE] = { L"Bulaj", L"DZYŃ!", SH_PORTHOLE, 0, DM_WALL, DS_GLASS, 1, 0, 0xc89a3c, 0x9fd0e0, 0x5a4a2a, 0xdff2fb, 0x000000, 0.90f, 0.90f, 0.16f, 1.10f, 0.00f, L"Mosiężna obręcz bulaju", O_WHEEL, 1, 0xc89a3c, 0x8a6a2a, 3.0f },
    [DD_WIN_STAINED] = { L"Witraż", L"DZYYYŃ!", SH_STAINED, 0, DM_WALL, DS_GLASS, 1, 0, 0x4a3a30, 0x3a7ad0, 0xe0b030, 0xe8d8a0, 0x000000, 1.10f, 2.00f, 0.14f, 0.90f, 0.00f, L"Kolorowy odłamek witrażu", O_SHARD, 2, 0xd04040, 0x3a7ad0, 0.4f },
    [DD_ROSE] = { L"Rozeta", L"DZYYYŃ!", SH_STAINED, 1, DM_WALL, DS_GLASS, 1, 0, 0x4a3a30, 0xd04a4a, 0x3a7ad0, 0xe8d8a0, 0x000000, 1.40f, 1.40f, 0.14f, 1.20f, 0.00f, L"Kolorowy odłamek rozety", O_SHARD, 2, 0x3a7ad0, 0xe0b030, 0.4f },
    [DD_DOOR_WOOD] = { L"Cienkie drzwi", L"TRZASK!", SH_DOOR, 0, DM_DOOR, DS_WOOD, 1, 0, 0x7a4e2a, 0x9a6a3a, 0xd8b04a, 0xc8a070, 0x000000, 2.00f, 2.50f, 0.12f, 0.00f, 0.00f, L"Deska z drzwi", O_STICK, 1, 0x9a6a3a, 0x6a4a2a, 1.8f },
    [DD_DOOR_GLASS] = { L"Szklane drzwi", L"DZIN!", SH_DOOR, 1, DM_DOOR, DS_GLASS, 1, 0, 0x8a8e96, 0xbfe3f2, 0xd8d8d8, 0xdff2fb, 0x000000, 2.00f, 2.50f, 0.12f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_WIN_PASS] = { L"Szyba w przejściu", L"DZIN!", SH_DOOR, 1, DM_DOOR, DS_GLASS, 1, 0, 0x6a7078, 0xbfe3f2, 0xd8d8d8, 0xdff2fb, 0x000000, 2.00f, 2.50f, 0.12f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_DOOR_CELL] = { L"Drzwi celi", L"BRZDĘK!", SH_DOOR, 2, DM_DOOR, DS_CLANG, 1, 0, 0x5a5f68, 0x7a808a, 0x2a2c30, 0x9a9ea6, 0x000000, 2.00f, 2.50f, 0.12f, 0.00f, 0.00f, L"Pręt kraty", O_STICK, 1, 0x7a808a, 0x5a5f68, 2.5f },
    [DD_DOOR_SHOJI] = { L"Drzwi shoji", L"SZUR-RACH!", SH_DOOR, 3, DM_DOOR, DS_WOOD, 1, 0, 0x5a3a20, 0xf0ead0, 0x8a6a40, 0xf0ead0, 0x000000, 2.00f, 2.40f, 0.10f, 0.00f, 0.00f, L"Listwa shoji", O_STICK, 1, 0x5a3a20, 0xf0ead0, 1.0f },
    [DD_DOOR_TOILET] = { L"Toi-toi", L"KLAP!", SH_DOOR, 4, DM_DOOR, DS_SOFT, 1, 0, 0x2a6ad0, 0x3a8af0, 0xe8e8e8, 0x3a8af0, 0x000000, 2.00f, 2.40f, 0.12f, 0.00f, 0.00f, L"Klapa od toi-toia", O_BOARD, 1, 0x3a8af0, 0x2a6ad0, 2.2f },
    [DD_DOOR_COLD] = { L"Drzwi chłodni", L"BANG!", SH_DOOR, 5, DM_DOOR, DS_CLANG, 1, 0, 0xaab0b8, 0xdce2e8, 0x2a2c30, 0xdce2e8, 0x000000, 2.00f, 2.50f, 0.14f, 0.00f, 0.00f, L"Klamka chłodni", O_WRENCH, 1, 0xaab0b8, 0x2a2c30, 1.5f },
    [DD_DOOR_BARN] = { L"Wrota", L"TRZASK!", SH_DOOR, 6, DM_DOOR, DS_WOOD, 1, 0, 0x6a3a20, 0x8a5a30, 0xc8c8c8, 0xc8a070, 0x000000, 2.00f, 2.60f, 0.14f, 0.00f, 0.00f, L"Belka z wrót", O_CLUB, 1, 0x8a5a30, 0x6a3a20, 4.0f },
    [DD_DOOR_AIR] = { L"Śluza", L"SSSYK-BUM!", SH_DOOR, 7, DM_DOOR, DS_ZAP, 1, 0, 0x8a919a, 0xc8d0d8, 0xe0a020, 0xc8d0d8, 0x000000, 2.00f, 2.50f, 0.14f, 0.00f, 0.00f, L"Zawór śluzy", O_WHEEL, 1, 0x8a919a, 0xe0a020, 3.5f },
    [DD_DOOR_HOSP] = { L"Drzwi oddziału", L"TRZASK!", SH_DOOR, 8, DM_DOOR, DS_WOOD, 1, 0, 0xe8ecee, 0xc8d4d8, 0x5a8aa8, 0xe8ecee, 0x000000, 2.00f, 2.50f, 0.12f, 0.00f, 0.00f, L"Skrzydło z bulajem", O_BOARD, 1, 0xe8ecee, 0x5a8aa8, 2.2f },
    [DD_FOUNTAIN] = { L"Fontanna", L"CHLUP!", SH_FOUNTAIN, 0, DM_FREE, DS_SPLASH, 1, DF_WATER, 0xb8b4aa, 0x66b8e8, 0xe0e8ee, 0x9ed2f5, 0x5aa8e0, 1.50f, 1.80f, 1.50f, 0.00f, 1.50f, L"Kawał marmurowej muszli", O_BRICK, 1, 0xdcd8d0, 0xb8b4aa, 4.0f },
    [DD_FOUNTAIN2] = { L"Fontanna z amorkiem", L"CHLUP!", SH_FOUNTAIN, 1, DM_FREE, DS_SPLASH, 1, DF_WATER, 0xcfc8b8, 0x66b8e8, 0xe8d8a0, 0x9ed2f5, 0x5aa8e0, 1.50f, 1.80f, 1.50f, 0.00f, 1.50f, L"Skrzydło amorka", O_BRICK, 1, 0xe8e4dc, 0xcfc8b8, 3.5f },
    [DD_BALLOON] = { L"Przywiązany balonik", L"PUF!", SH_BALLOON, 0, DM_FREE, DS_POP, 0, DF_CONFETTI, 0x777777, 0xe03a3a, 0xf0f0f0, 0xe03a3a, 0x000000, 0.50f, 2.70f, 0.50f, 0.00f, 0.00f, L"Ciężarek od balonika", O_BALL, 0, 0x555555, 0x777777, 4.0f },
    [DD_BALLOONS] = { L"Wiązka baloników", L"PUF-PUF-PUF!", SH_BALLOON, 1, DM_FREE, DS_POP, 0, DF_CONFETTI, 0x777777, 0xe03a3a, 0x3a8ae0, 0xf0c030, 0x000000, 0.60f, 2.80f, 0.60f, 0.00f, 0.00f, L"Ciężarek od baloników", O_BALL, 0, 0x555555, 0x777777, 4.5f },
    [DD_VASE] = { L"Waza", L"ŁUP!", SH_VASE, 0, DM_FREE, DS_STONE, 0, 0, 0x8a6a4a, 0x3a6fb0, 0xe8d8a0, 0xd8d0c0, 0x000000, 0.80f, 1.70f, 0.80f, 0.00f, 0.00f, L"Skorupa wazy", O_SHARD, 2, 0x3a6fb0, 0xe8d8a0, 0.6f },
    [DD_VASE_MING] = { L"Chińska waza", L"TO BYŁO WARTE FORTUNĘ!", SH_VASE, 1, DM_FREE, DS_STONE, 0, 0, 0x6a3a24, 0xf2f4f8, 0x2a58b0, 0xe8ecf4, 0x000000, 0.80f, 1.70f, 0.80f, 0.00f, 0.00f, L"Skorupa wazy Ming", O_SHARD, 2, 0xf2f4f8, 0x2a58b0, 0.6f },
    [DD_BUST] = { L"Gipsowe popiersie", L"KRUSZ!", SH_BUST, 0, DM_FREE, DS_STONE, 0, 0, 0x9a968c, 0xeeeae0, 0x6a6a68, 0xeeeae0, 0x000000, 0.80f, 1.80f, 0.80f, 0.00f, 0.00f, L"Gipsowy łeb", O_BALL, 0, 0xeeeae0, 0xd0ccc0, 3.0f },
    [DD_ANGEL] = { L"Gipsowy aniołek", L"KRUSZ!", SH_BUST, 1, DM_FREE, DS_STONE, 0, 0, 0x9a968c, 0xf4f0e8, 0xd8b040, 0xf4f0e8, 0x000000, 0.80f, 1.70f, 0.80f, 0.00f, 0.00f, L"Skrzydło aniołka", O_SHARD, 1, 0xf4f0e8, 0xd0ccc0, 1.5f },
    [DD_SAINT] = { L"Figura świętego", L"TRZASK!", SH_BUST, 2, DM_FREE, DS_STONE, 0, 0, 0x8a8678, 0xd8d0bc, 0x3a5aa0, 0xd8d0bc, 0x000000, 0.80f, 1.90f, 0.80f, 0.00f, 0.00f, L"Gipsowa dłoń", O_CLUB, 0, 0xd8d0bc, 0xb8b09c, 2.5f },
    [DD_ARMOR] = { L"Zbroja rycerska", L"BRZDĘK!", SH_ARMOR, 0, DM_FREE, DS_CLANG, 0, 0, 0x8a8f98, 0xb8bec8, 0xc03030, 0xc8ccd4, 0x000000, 0.80f, 2.10f, 0.60f, 0.00f, 0.00f, L"Hełm ze zbroi", O_HELMET, 1, 0xb8bec8, 0xc03030, 2.2f },
    [DD_CASE] = { L"Gablota z eksponatem", L"KLINK!", SH_CASE, 0, DM_FREE, DS_GLASS, 1, 0, 0x5a4030, 0xc8e6f4, 0xd8b040, 0xdff2fb, 0x000000, 0.90f, 1.60f, 0.90f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_CASE_RELIC] = { L"Relikwiarz", L"KLINK!", SH_CASE, 1, DM_FREE, DS_GLASS, 1, 0, 0x5a4030, 0xc8e6f4, 0xe8c050, 0xdff2fb, 0x000000, 0.90f, 1.60f, 0.90f, 0.00f, 0.00f, L"Złoty promień relikwiarza", O_SHARD, 2, 0xe8c050, 0xc8e6f4, 0.8f },
    [DD_CASE_WALL] = { L"Szafka p.poż. z toporem", L"STŁUCZONO!", SH_CASE, 2, DM_WALL, DS_GLASS, 1, 0, 0xc42a24, 0xcfe7f2, 0xc0c4c8, 0xdff2fb, 0x000000, 0.70f, 0.90f, 0.20f, 1.10f, 0.00f, L"Topór z szafki p.poż.", O_AXE, 3, 0xc0c4c8, 0xc42a24, 2.4f },
    [DD_BARREL] = { L"Beczka z winem", L"CHLUP!", SH_BARREL, 0, DM_FREE, DS_WOOD, 0, DF_WATER, 0x7a5230, 0x3a3a40, 0x8a1a2a, 0x8a1a2a, 0x7a1a2a, 0.90f, 1.30f, 0.90f, 0.00f, 1.00f, L"Klepka beczki", O_STICK, 1, 0x7a5230, 0x3a3a40, 1.2f },
    [DD_BARREL_BEER] = { L"Beczka piwa", L"CHLUP!", SH_BARREL, 1, DM_FREE, DS_WOOD, 0, 0, 0x8a6a3a, 0x3a3a40, 0xd8a020, 0xf0d060, 0xd8a020, 0.90f, 1.20f, 0.90f, 0.00f, 1.00f, L"Klepka beczki", O_STICK, 1, 0x8a6a3a, 0x3a3a40, 1.2f },
    [DD_BARREL_FUEL] = { L"Beczka po paliwie", L"BRZDĘK!", SH_BARREL, 2, DM_FREE, DS_CLANG, 0, 0, 0xc43a24, 0x9a2a1a, 0x222222, 0x444444, 0x222222, 0.80f, 1.20f, 0.80f, 0.00f, 0.90f, L"Pokrywa beczki", O_PLATE, 1, 0xc43a24, 0x9a2a1a, 2.0f },
    [DD_BARREL_WATER] = { L"Beczka z wodą", L"CHLUP!", SH_BARREL, 3, DM_FREE, DS_WOOD, 0, DF_WATER, 0x7a5230, 0x3a5a8a, 0x66b8e8, 0x9ed2f5, 0x5aa8e0, 0.90f, 1.20f, 0.90f, 0.00f, 1.20f, L"Klepka beczki", O_STICK, 1, 0x7a5230, 0x3a5a8a, 1.2f },
    [DD_MILK] = { L"Bańka na mleko", L"CHLUP!", SH_BARREL, 4, DM_FREE, DS_CLANG, 0, 0, 0xc8ccd0, 0x9a9ea6, 0xf8f8f0, 0xf8f8f0, 0xf8f8f0, 0.70f, 1.10f, 0.70f, 0.00f, 1.10f, L"Pokrywa bańki", O_PLATE, 1, 0xc8ccd0, 0x9a9ea6, 1.5f },
    [DD_CRATES] = { L"Stos skrzynek", L"ŁUP!", SH_CRATES, 0, DM_FREE, DS_WOOD, 0, 0, 0x9a7040, 0xb88a50, 0x6a4a2a, 0xc8a070, 0x000000, 1.20f, 1.50f, 1.20f, 0.00f, 0.00f, L"Listwa z gwoździem", O_STICK, 2, 0xb88a50, 0x6a4a2a, 1.0f },
    [DD_CRATES_MIL] = { L"Skrzynie z amunicją", L"ŁUP!", SH_CRATES, 1, DM_FREE, DS_WOOD, 0, 0, 0x5a6040, 0x6a7248, 0xd8c050, 0x8a9060, 0x000000, 1.20f, 1.40f, 1.20f, 0.00f, 0.00f, L"Pokrywa skrzyni", O_BOARD, 1, 0x6a7248, 0x5a6040, 2.0f },
    [DD_PARCELS] = { L"Stos paczek", L"PAC!", SH_CRATES, 2, DM_FREE, DS_SOFT, 0, DF_CONFETTI, 0xb88a50, 0xc8a070, 0xe8e0c8, 0xe8e0c8, 0x000000, 1.20f, 1.40f, 1.10f, 0.00f, 0.00f, L"Paczka z cegłą w środku", O_BOX, 0, 0xc8a070, 0xe8e0c8, 5.0f },
    [DD_GIFTS] = { L"Stos prezentów", L"NIESPODZIANKA!", SH_CRATES, 3, DM_FREE, DS_SOFT, 0, DF_CONFETTI, 0xd03a3a, 0x3aa05a, 0xe8c040, 0xe8c040, 0x000000, 1.20f, 1.30f, 1.10f, 0.00f, 0.00f, L"Prezent z niespodzianką", O_BOX, 0, 0xd03a3a, 0xe8c040, 5.0f },
    [DD_VENDING] = { L"Automat z napojami", L"KLANG! Puszki!", SH_VENDING, 0, DM_FREE, DS_GLASS, 0, 0, 0xc02a2a, 0xcfe7f2, 0xe8e8e8, 0xdff2fb, 0x000000, 1.00f, 1.90f, 0.80f, 0.00f, 0.00f, L"Zmiażdżona puszka", O_CAN, 2, 0xe8e8e8, 0xc02a2a, 0.6f },
    [DD_COFFEE] = { L"Automat z kawą", L"PSSSYK!", SH_VENDING, 1, DM_FREE, DS_GLASS, 0, DF_SPARKS, 0x5a3a28, 0xcfe7f2, 0xe8e0d0, 0x6a4a30, 0x000000, 1.00f, 1.90f, 0.80f, 0.00f, 0.00f, L"Zbita szyba automatu", O_SHARD, 2, 0xcfe7f2, 0xf2fbff, 0.6f },
    [DD_FRIDGE] = { L"Lodówka z napojami", L"KLINK!", SH_VENDING, 2, DM_FREE, DS_GLASS, 0, 0, 0xe8ecee, 0xcfe7f2, 0x3a8ad0, 0xdff2fb, 0x000000, 0.90f, 1.90f, 0.80f, 0.00f, 0.00f, L"Drzwi lodówki", O_BOARD, 1, 0xe8ecee, 0x3a8ad0, 3.0f },
    [DD_AQUARIUM] = { L"Akwarium", L"CHLUP! Rybki!", SH_AQUARIUM, 0, DM_FREE, DS_GLASS, 1, DF_WATER, 0x2a2a30, 0x7ac4e8, 0xf08a30, 0x9ed2f5, 0x7ac4e8, 1.30f, 1.20f, 0.60f, 0.00f, 1.40f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_TANK] = { L"Zbiornik z hodowlą", L"CHLUP!", SH_AQUARIUM, 1, DM_FREE, DS_GLASS, 1, DF_WATER, 0x606870, 0x7ad890, 0x2a8a3a, 0x9ae0a8, 0x7ad890, 1.30f, 1.40f, 0.80f, 0.00f, 1.40f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_PINATA] = { L"Piniata", L"SŁODKO!", SH_PINATA, 0, DM_FREE, DS_SOFT, 0, DF_CONFETTI, 0x8a6a3a, 0xe8508a, 0xf0d030, 0xe8508a, 0x000000, 0.90f, 2.30f, 0.90f, 0.00f, 0.00f, L"Kij do piniaty", O_CLUB, 0, 0x8a6a3a, 0xe8c050, 2.0f },
    [DD_HAY] = { L"Bela słomy", L"SZUR!", SH_HAY, 0, DM_FREE, DS_SOFT, 0, 0, 0xc8a850, 0xdcc068, 0x8a7030, 0xe6d080, 0x000000, 1.40f, 1.30f, 1.00f, 0.00f, 0.00f, L"Zapomniane widły", O_FORK, 3, 0x95989f, 0xa57d46, 1.6f },
    [DD_HIVE] = { L"Ul", L"BZZZ!", SH_HIVE, 0, DM_FREE, DS_WOOD, 0, DF_BEES, 0xe8e0c8, 0xe8c040, 0x8a5a2a, 0xe8c040, 0xe0a020, 0.90f, 1.30f, 0.90f, 0.00f, 0.70f, L"Ramka z miodem", O_BOARD, 0, 0xe0a020, 0x8a5a2a, 2.0f },
    [DD_HIVE_WILD] = { L"Dziki ul", L"BZZZ!!!", SH_HIVE, 1, DM_FREE, DS_WOOD, 0, DF_BEES, 0x7a5230, 0xe8c040, 0x4a3220, 0xe8c040, 0xe0a020, 0.90f, 1.50f, 0.90f, 0.00f, 0.70f, L"Kawał spróchniałego pnia", O_CLUB, 0, 0x7a5230, 0x4a3220, 3.0f },
    [DD_CAKE] = { L"Tort", L"PLAS!", SH_CAKE, 0, DM_FREE, DS_SOFT, 0, 0, 0xf4f0e8, 0xe86a9a, 0xd02030, 0xf4f0e8, 0xf4f0e8, 1.00f, 1.40f, 1.00f, 0.00f, 1.00f, L"Zakalec", O_BRICK, 0, 0xc89a60, 0xf4f0e8, 3.0f },
    [DD_CAKE_CIRCUS] = { L"Tort cyrkowy", L"PLAS! W twarz!", SH_CAKE, 1, DM_FREE, DS_SOFT, 0, DF_CONFETTI, 0xf4f0e8, 0x3a8ae0, 0xf0d030, 0xf4f0e8, 0xf4f0e8, 1.00f, 1.40f, 1.00f, 0.00f, 1.00f, L"Zakalec", O_BRICK, 0, 0xc89a60, 0xf4f0e8, 3.0f },
    [DD_SERVER] = { L"Szafa serwerowa", L"ZZZAP!", SH_SERVER, 0, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0x24262c, 0x34383f, 0x40e060, 0x888e96, 0x000000, 0.90f, 2.10f, 0.90f, 0.00f, 0.00f, L"Dysk twardy", O_HDD, 1, 0x888e96, 0x40e060, 1.0f },
    [DD_RACK_K8S] = { L"Rack z klastrem", L"ZZZAP! Pod padł!", SH_SERVER, 1, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0x24262c, 0x34383f, 0x40a0ff, 0x888e96, 0x000000, 0.90f, 2.10f, 0.90f, 0.00f, 0.00f, L"Dysk twardy", O_HDD, 1, 0x888e96, 0x40a0ff, 1.0f },
    [DD_MONITOR] = { L"Monitor", L"BZZT!", SH_MONITOR, 0, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0x30343a, 0x58c0e8, 0x888e96, 0x58c0e8, 0x000000, 1.00f, 1.30f, 0.80f, 0.00f, 0.00f, L"Rozbity ekran", O_PANEL, 2, 0x30343a, 0x58c0e8, 1.5f },
    [DD_TV] = { L"Telewizor kineskopowy", L"PUF-BZZT!", SH_MONITOR, 1, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0x5a4a3a, 0x58a8e8, 0x2a2a2e, 0x58a8e8, 0x000000, 1.00f, 1.40f, 0.90f, 0.00f, 0.00f, L"Szkło z kineskopu", O_SHARD, 2, 0xb8d8e8, 0x5a4a3a, 0.8f },
    [DD_COPIER] = { L"Ksero", L"KLAP-KLAP!", SH_COPIER, 0, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0xd8d8d0, 0x8a8e96, 0xf6f6f2, 0xf6f6f2, 0x000000, 1.00f, 1.20f, 0.80f, 0.00f, 0.00f, L"Ryza papieru", O_BOOK, 0, 0xf6f6f2, 0xd8d8d0, 3.0f },
    [DD_LAMP] = { L"Latarnia", L"PSTRYK!", SH_LAMP, 0, DM_FREE, DS_GLASS, 0, 0, 0x2a2e34, 0xfff0b0, 0x44484e, 0xfff0b0, 0x000000, 0.50f, 3.00f, 0.50f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_LAMP_PARK] = { L"Lampa parkowa", L"PSTRYK!", SH_LAMP, 1, DM_FREE, DS_GLASS, 0, 0, 0x1e3a2a, 0xfff0b0, 0xc8a040, 0xfff0b0, 0x000000, 0.50f, 2.80f, 0.50f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_LAMP_MINE] = { L"Lampa górnicza", L"DZYŃ-STUK!", SH_LAMP, 2, DM_FREE, DS_GLASS, 0, DF_SPARKS, 0x7a5230, 0xffd060, 0x3a3a40, 0xffd060, 0x000000, 0.60f, 2.40f, 0.60f, 0.00f, 0.00f, L"Szklany klosz lampy", O_SHARD, 2, 0xffd060, 0xe8e0c0, 0.6f },
    [DD_LANTERN_SHIP] = { L"Latarnia okrętowa", L"DZYŃ!", SH_LAMP, 3, DM_FREE, DS_GLASS, 0, 0, 0x6a4a2a, 0xffd060, 0x3a3a40, 0xffd060, 0x000000, 0.60f, 2.40f, 0.60f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_SNOWMAN] = { L"Bałwan", L"PUFF!", SH_SNOWMAN, 0, DM_FREE, DS_SOFT, 0, DF_FLOUR, 0x303030, 0xf4f8fc, 0xe87820, 0xf4f8fc, 0x000000, 1.00f, 1.80f, 1.00f, 0.00f, 0.00f, L"Zamrożona marchewka", O_SHARD, 2, 0xe87820, 0xf4f8fc, 0.5f },
    [DD_SIGN_TRAIL] = { L"Drogowskaz", L"TRZASK!", SH_SIGN, 0, DM_FREE, DS_WOOD, 0, 0, 0x6a4a2a, 0xb88a50, 0xe8e0c0, 0xc8a070, 0x000000, 1.00f, 2.00f, 0.40f, 0.00f, 0.00f, L"Strzałka drogowskazu", O_BOARD, 2, 0xb88a50, 0x6a4a2a, 1.8f },
    [DD_BOARD_CHALK] = { L"Tablica kredowa", L"KRZYYYT!", SH_SIGN, 1, DM_FREE, DS_WOOD, 0, DF_FLOUR, 0x7a5230, 0x24402e, 0xf0f0f0, 0xf0f0f0, 0x000000, 1.30f, 1.80f, 0.50f, 0.00f, 0.00f, L"Listwa tablicy", O_STICK, 1, 0x7a5230, 0x24402e, 1.8f },
    [DD_SIGN_ROAD] = { L"Znak drogowy", L"BRZDĘK!", SH_SIGN, 2, DM_FREE, DS_CLANG, 0, 0, 0x8a8e96, 0xe8c030, 0x222226, 0xe8c030, 0x000000, 0.70f, 2.40f, 0.30f, 0.00f, 0.00f, L"Rogi znaku", O_STOP, 1, 0xe8c030, 0x8a8e96, 1.5f },
    [DD_BOARD_NOTICE] = { L"Tablica ogłoszeń", L"SZELEST!", SH_SIGN, 3, DM_FREE, DS_WOOD, 0, DF_CONFETTI, 0x7a5230, 0xc8985a, 0xf0f0e8, 0xf0f0e8, 0x000000, 1.30f, 1.80f, 0.50f, 0.00f, 0.00f, L"Pinezka wielkości palca", O_SHARD, 3, 0xd04040, 0xc8c8c8, 0.5f },
    [DD_BOARD_KANBAN] = { L"Tablica kanban", L"PAC! Zadania!", SH_SIGN, 4, DM_FREE, DS_WOOD, 0, DF_CONFETTI, 0x8a8e96, 0xf4f4f0, 0xf0d030, 0xf0d030, 0x000000, 1.40f, 1.80f, 0.50f, 0.00f, 0.00f, L"Marker do tablicy", O_PEN, 1, 0x2a2a30, 0xf0d030, 0.5f },
    [DD_BOARD_MENU] = { L"Tablica z menu", L"ŁUP! Kebab!", SH_SIGN, 5, DM_FREE, DS_WOOD, 0, 0, 0x3a2a20, 0x24262a, 0xf0e8c0, 0xf0e8c0, 0x000000, 1.10f, 1.70f, 0.50f, 0.00f, 0.00f, L"Listwa tablicy", O_STICK, 1, 0x3a2a20, 0x24262a, 1.5f },
    [DD_BOARD_FLIGHT] = { L"Tablica odlotów", L"BZZT! Opóźnienie!", SH_SIGN, 6, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0x2a2c30, 0x16181c, 0xe89030, 0x58c0e8, 0x000000, 1.40f, 1.90f, 0.50f, 0.00f, 0.00f, L"Szyba tablicy", O_SHARD, 2, 0x58c0e8, 0x2a2c30, 1.0f },
    [DD_MIRROR] = { L"Lustro", L"7 LAT NIESZCZĘŚCIA!", SH_MIRROR, 0, DM_FREE, DS_GLASS, 0, 0, 0x8a6a30, 0xc8e4f0, 0xd8b040, 0xdff2fb, 0x000000, 0.90f, 1.90f, 0.40f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_MIRROR_FUN] = { L"Krzywe zwierciadło", L"DZIN! Prosto!", SH_MIRROR, 1, DM_FREE, DS_GLASS, 0, DF_CONFETTI, 0x8a3a8a, 0xb8e0f0, 0xe8c030, 0xdff2fb, 0x000000, 0.90f, 1.90f, 0.40f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_DISCO] = { L"Kula dyskotekowa", L"KLINK-KLINK!", SH_DISCO, 0, DM_FREE, DS_GLASS, 0, DF_CONFETTI, 0x606068, 0xdadde6, 0xe060e0, 0xdadde6, 0x000000, 0.90f, 2.40f, 0.90f, 0.00f, 0.00f, L"Lustrzany odłamek kuli", O_SHARD, 2, 0xdadde6, 0xe060e0, 0.5f },
    [DD_NEON] = { L"Neon", L"PSTRYK!", SH_NEON, 0, DM_WALL, DS_ZAP, 1, DF_SPARKS, 0x222228, 0xff40a0, 0x40e0ff, 0xff40a0, 0x000000, 1.30f, 0.80f, 0.12f, 1.70f, 0.00f, L"Szklana rura neonu", O_TUBE, 2, 0xff40a0, 0x40e0ff, 0.5f },
    [DD_SACK_FLOUR] = { L"Worki z mąką", L"PUFF!", SH_SACKS, 0, DM_FREE, DS_SOFT, 0, DF_FLOUR, 0xece4d0, 0xf6f2e8, 0x8a6a40, 0xf6f2e8, 0xf6f2e8, 1.10f, 1.00f, 0.90f, 0.00f, 1.10f, L"Zbity worek mąki", O_SACK, 0, 0xece4d0, 0x8a6a40, 6.0f },
    [DD_SACK_CEMENT] = { L"Worki z cementem", L"PUFF!", SH_SACKS, 1, DM_FREE, DS_SOFT, 0, DF_FLOUR, 0x9a9a96, 0xb0b0ac, 0x3a5aa0, 0xb0b0ac, 0xb0b0ac, 1.10f, 1.00f, 0.90f, 0.00f, 1.10f, L"Stwardniały worek cementu", O_SACK, 0, 0x9a9a96, 0x3a5aa0, 7.0f },
    [DD_SACK_COAL] = { L"Worki z węglem", L"PUFF!", SH_SACKS, 2, DM_FREE, DS_SOFT, 0, DF_FLOUR, 0x2a2a2e, 0x3a3a40, 0xc8b070, 0x3a3a40, 0x2a2a2e, 1.10f, 1.00f, 0.90f, 0.00f, 1.10f, L"Bryła węgla", O_BRICK, 1, 0x2a2a2e, 0x3a3a40, 3.0f },
    [DD_SACK_PLASTER] = { L"Worki z gipsem", L"PUFF!", SH_SACKS, 3, DM_FREE, DS_SOFT, 0, DF_FLOUR, 0xd8d8d2, 0xe8e8e2, 0xc03030, 0xe8e8e2, 0xe8e8e2, 1.10f, 1.00f, 0.90f, 0.00f, 1.10f, L"Zastygła bryła gipsu", O_BRICK, 1, 0xe8e8e2, 0xd8d8d2, 4.0f },
    [DD_BIN] = { L"Śmietnik", L"BRZDĘK!", SH_BIN, 0, DM_FREE, DS_CLANG, 0, 0, 0x3a6a4a, 0x2a2a30, 0x9a8a60, 0x9a8a60, 0x000000, 1.00f, 1.20f, 0.80f, 0.00f, 0.00f, L"Puszka z ostrą krawędzią", O_CAN, 2, 0xc8ccd0, 0x9a2a2a, 0.5f },
    [DD_TIRES] = { L"Stos opon", L"BOING!", SH_TIRES, 0, DM_FREE, DS_SOFT, 0, 0, 0x222226, 0x3a3a40, 0xb8b8c0, 0x3a3a40, 0x000000, 1.00f, 1.20f, 1.00f, 0.00f, 0.00f, L"Opona z felgą", O_WHEEL, 0, 0x222226, 0xb8b8c0, 6.0f },
    [DD_PAINT] = { L"Wiadra z farbą", L"CHLAST!", SH_PAINT, 0, DM_FREE, DS_SPLASH, 0, DF_CONFETTI, 0xc8c8cc, 0xe83a8a, 0x3a8ae8, 0xe83a8a, 0xe83a8a, 1.00f, 0.90f, 1.00f, 0.00f, 1.30f, L"Puszka po farbie", O_BUCKET, 1, 0xc8c8cc, 0xe83a8a, 2.0f },
    [DD_TARGET] = { L"Tarcza strzelnicza", L"W DZIESIĄTKĘ!", SH_TARGET, 0, DM_FREE, DS_WOOD, 0, 0, 0x8a6a3a, 0xf0f0e0, 0xd03030, 0xe0d0b0, 0x000000, 1.00f, 1.80f, 0.40f, 0.00f, 0.00f, L"Kołek z tarczy", O_STICK, 2, 0x8a6a3a, 0xd03030, 1.2f },
    [DD_DUMMY] = { L"Kukła treningowa", L"KRAKS!", SH_DUMMY, 0, DM_FREE, DS_WOOD, 0, 0, 0x8a6a3a, 0xc8a870, 0x6a4a2a, 0xc8a870, 0x000000, 0.90f, 1.90f, 0.50f, 0.00f, 0.00f, L"Ramię kukły", O_CLUB, 0, 0xc8a870, 0x8a6a3a, 3.0f },
    [DD_BOARDS] = { L"Deski do łamania", L"HAI-YA!", SH_BOARDS, 0, DM_FREE, DS_WOOD, 0, 0, 0x8a6a40, 0xe8c888, 0xd8b878, 0xe8c888, 0x000000, 1.00f, 1.40f, 0.40f, 0.00f, 0.00f, L"Deska", O_BOARD, 1, 0xe8c888, 0x8a6a40, 1.2f },
    [DD_TRAMP] = { L"Trampolina z siatką", L"TRZASK! SIATKA!", SH_TRAMP, 0, DM_FREE, DS_SOFT, 1, 0, 0x2a2e38, 0x30343e, 0x58708c, 0xe0e0e0, 0x000000, 3.00f, 3.30f, 3.00f, 0.00f, 0.00f, L"Pręt ze słupka", O_SHARD, 2, 0x2a2e38, 0x30343e, 1.5f },
    [DD_SOLAR] = { L"Panel słoneczny", L"KRZZZ!", SH_SOLAR, 0, DM_FREE, DS_GLASS, 0, DF_SPARKS, 0x8a8f98, 0x1a3a7a, 0xc8d4e0, 0x58a0e8, 0x000000, 1.40f, 1.50f, 0.70f, 0.00f, 0.00f, L"Szklana płyta panelu", O_PANEL, 2, 0x1a3a7a, 0xc8d4e0, 2.0f },
    [DD_CABINET] = { L"Szafa sterownicza", L"ZZZAP!", SH_CABINET, 0, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0x8a9098, 0x707880, 0xff5030, 0x888e96, 0x000000, 1.00f, 2.00f, 0.60f, 0.00f, 0.00f, L"Drzwiczki szafy", O_PANEL, 1, 0x8a9098, 0xff5030, 2.0f },
    [DD_CABINET_PV] = { L"Akumulator z falownikiem", L"ZZZAP! Iskry!", SH_CABINET, 1, DM_FREE, DS_ZAP, 0, DF_SPARKS, 0x2a3a50, 0x3a5a80, 0x50e070, 0x888e96, 0x000000, 1.00f, 1.60f, 0.60f, 0.00f, 0.00f, L"Ogniwo akumulatora", O_BATTERY, 1, 0x3a5a80, 0x50e070, 3.0f },
    [DD_SHELF_JARS] = { L"Regał ze słoikami", L"TRZASK-DZIN!", SH_SHELF, 0, DM_FREE, DS_GLASS, 0, 0, 0x7a5a38, 0xd8e8e8, 0xd08a20, 0xd8e8e8, 0xc87820, 1.20f, 1.90f, 0.50f, 0.00f, 1.10f, L"Zbita szyjka słoika", O_BOTTLE, 2, 0xd8e8e8, 0xd08a20, 0.4f },
    [DD_SHELF_PLATES] = { L"Stos talerzy", L"BRZĘK!", SH_SHELF, 1, DM_FREE, DS_GLASS, 0, 0, 0x8a8e96, 0xf4f4f0, 0x3a6ab0, 0xf4f4f0, 0x000000, 1.00f, 1.60f, 0.60f, 0.00f, 0.00f, L"Skorupa talerza", O_SHARD, 2, 0xf4f4f0, 0x3a6ab0, 0.5f },
    [DD_SHELF_MUGS] = { L"Piramida kufli", L"ZBITE KUFLE!", SH_SHELF, 2, DM_FREE, DS_GLASS, 0, 0, 0x6a4a2a, 0xdde8e8, 0xd8a020, 0xf0d060, 0xd8a020, 1.00f, 1.70f, 0.80f, 0.00f, 1.10f, L"Szyjka kufla", O_SHARD, 2, 0xdde8e8, 0xd8a020, 0.5f },
    [DD_SHELF_BOTTLES] = { L"Regał z butelkami", L"ZBITE BUTELKI!", SH_SHELF, 3, DM_FREE, DS_GLASS, 0, 0, 0x6a4a2a, 0x2a6a3a, 0x8a1a2a, 0x2a6a3a, 0x7a1a2a, 1.20f, 1.90f, 0.50f, 0.00f, 1.10f, L"Zbita butelka", O_BOTTLE, 2, 0x2a6a3a, 0x8a1a2a, 0.5f },
    [DD_MUSH] = { L"Gigantyczny muchomor", L"PUF!", SH_MUSH, 0, DM_FREE, DS_SOFT, 0, DF_FLOUR, 0xf0ead8, 0xd03030, 0xf8f8f0, 0xe8e0c0, 0x000000, 1.20f, 1.50f, 1.20f, 0.00f, 0.00f, L"Twardy trzon muchomora", O_CLUB, 0, 0xf0ead8, 0xd03030, 2.0f },
    [DD_LOGS] = { L"Stos kłód", L"TRZASK!", SH_LOGS, 0, DM_FREE, DS_WOOD, 0, 0, 0x7a5030, 0xc8a070, 0x4a3020, 0xc8a070, 0x000000, 1.30f, 1.00f, 1.00f, 0.00f, 0.00f, L"Kłoda", O_CLUB, 0, 0x7a5030, 0xc8a070, 6.0f },
    [DD_GLOBE] = { L"Globus", L"ŚWIAT SIĘ ROZPADA!", SH_GLOBE, 0, DM_FREE, DS_GLASS, 0, 0, 0x7a5030, 0x3a78c0, 0x58a850, 0x9ac0e0, 0x000000, 0.90f, 1.40f, 0.90f, 0.00f, 0.00f, L"Półkula globusa", O_POT, 1, 0x3a78c0, 0x58a850, 1.5f },
    [DD_CLOCK] = { L"Zegar stojący", L"BONG!", SH_CLOCK, 0, DM_FREE, DS_WOOD, 0, 0, 0x5a3a24, 0xe8e0c8, 0xd8b040, 0xc8a070, 0x000000, 0.80f, 2.30f, 0.50f, 0.00f, 0.00f, L"Ciężarek zegara", O_BALL, 0, 0xd8b040, 0x8a6a2a, 5.0f },
    [DD_COOP] = { L"Gołębnik", L"FRRRU!", SH_COOP, 0, DM_FREE, DS_WOOD, 0, DF_FEATHERS, 0x8a6a4a, 0xb89a70, 0xe0e0e0, 0xf0f0f0, 0x000000, 1.20f, 1.80f, 0.80f, 0.00f, 0.00f, L"Deska z gołębnika", O_BOARD, 1, 0xb89a70, 0x8a6a4a, 1.2f },
    [DD_DISH] = { L"Antena satelitarna", L"BRZDĘK!", SH_DISH, 0, DM_FREE, DS_CLANG, 0, 0, 0x8a8e96, 0xe8ecf0, 0x2a2a30, 0xe8ecf0, 0x000000, 1.00f, 1.60f, 0.70f, 0.00f, 0.00f, L"Talerz anteny", O_PLATE, 1, 0xe8ecf0, 0x8a8e96, 2.0f },
    [DD_POT] = { L"Garnek zupy", L"CHLAPU!", SH_POT, 0, DM_FREE, DS_SPLASH, 0, 0, 0x3a3a40, 0xc8ccd0, 0xe89030, 0xe89030, 0xe89030, 0.90f, 1.20f, 0.80f, 0.00f, 1.10f, L"Pokrywka", O_PLATE, 1, 0xc8ccd0, 0x3a3a40, 1.0f },
    [DD_STALL] = { L"Stragan z kremówkami", L"PLUSK!", SH_STALL, 0, DM_FREE, DS_SOFT, 0, 0, 0x9a6a3a, 0xf8e8a8, 0xe05040, 0xf8e8a8, 0xf8e8a8, 1.40f, 2.00f, 0.90f, 0.00f, 1.10f, L"Kremówka sprzed tygodnia", O_BRICK, 0, 0xf8e8a8, 0xc89a60, 1.5f },
    [DD_INSUL] = { L"Kolumna izolatorów", L"KLANK!", SH_INSUL, 0, DM_FREE, DS_STONE, 0, 0, 0x8a8e96, 0xa86038, 0xd89060, 0xd89060, 0x000000, 0.70f, 2.00f, 0.70f, 0.00f, 0.00f, L"Dysk izolatora", O_PLATE, 1, 0xa86038, 0xd89060, 3.0f },
    [DD_CART] = { L"Wagonik z węglem", L"BRZĘK-STUK!", SH_CART, 0, DM_FREE, DS_CLANG, 0, DF_FLOUR, 0x5a4a3a, 0x2a2a30, 0x888c94, 0x3a3a40, 0x000000, 1.30f, 1.10f, 0.90f, 0.00f, 0.00f, L"Bryła węgla", O_BRICK, 1, 0x2a2a30, 0x3a3a40, 3.0f },
    [DD_WINDSH] = { L"Przednia szyba", L"TRZASK!", SH_WINDSH, 0, DM_FREE, DS_GLASS, 0, 0, 0x2a2a2a, 0xcfe9f4, 0x444444, 0xdff2fb, 0x000000, 1.30f, 1.00f, 0.60f, 0.00f, 0.00f, L"Odłamek szyby", O_SHARD, 2, 0xcfe9f5, 0xf2fbff, 0.4f },
    [DD_HYDRANT] = { L"Hydrant", L"SZUUUU!", SH_HYDRANT, 0, DM_FREE, DS_SPLASH, 0, DF_WATER, 0xc42a24, 0x8a8e96, 0xd8d8d8, 0x9ed2f5, 0x6ab0e8, 0.50f, 1.00f, 0.50f, 0.00f, 1.40f, L"Kołpak hydrantu", O_HELMET, 1, 0xc42a24, 0x8a8e96, 3.0f },
    [DD_SCALES] = { L"Waga Temidy", L"ZABRZĘCZAŁO!", SH_SCALES, 0, DM_FREE, DS_CLANG, 0, 0, 0x7a7a72, 0xc8b050, 0x9a9a92, 0xc8b050, 0x000000, 1.00f, 2.00f, 0.50f, 0.00f, 0.00f, L"Szala wagi", O_PLATE, 1, 0xc8b050, 0x7a7a72, 1.5f },
    [DD_PLANT] = { L"Fikus w donicy", L"SZUR!", SH_PLANT, 0, DM_FREE, DS_STONE, 0, 0, 0xb86a40, 0x2f7a3a, 0x4a3220, 0x4a3220, 0x000000, 0.80f, 1.70f, 0.80f, 0.00f, 0.00f, L"Donica", O_POT, 1, 0xb86a40, 0x4a3220, 4.0f },
    [DD_BENCH] = { L"Ławka", L"KRAKS!", SH_BENCH, 0, DM_FREE, DS_WOOD, 0, 0, 0x3a3a40, 0x9a6a3a, 0x6a4a2a, 0xc8a070, 0x000000, 1.50f, 0.90f, 0.60f, 0.00f, 0.00f, L"Deska z ławki", O_BOARD, 1, 0x9a6a3a, 0x6a4a2a, 2.0f },
    [DD_ORNAMENT] = { L"Gigantyczna bombka", L"DZYŃ!", SH_ORNAMENT, 0, DM_FREE, DS_GLASS, 0, DF_CONFETTI, 0xd8b040, 0xd02a3a, 0xf0f0f0, 0xf08090, 0x000000, 0.90f, 1.60f, 0.90f, 0.00f, 0.00f, L"Odłamek bombki", O_SHARD, 2, 0xd02a3a, 0xf0f0f0, 0.4f },
    [DD_XTREE] = { L"Choinka", L"SZUR!", SH_XTREE, 0, DM_FREE, DS_WOOD, 0, DF_CONFETTI, 0x6a4a2a, 0x2a7a3a, 0xe8c040, 0x2a7a3a, 0x000000, 1.40f, 2.40f, 1.40f, 0.00f, 0.00f, L"Gwiazda z czubka", O_STAR, 3, 0xe8c040, 0xf0e090, 0.6f },
    [DD_CANDLES] = { L"Wielki świecznik", L"TRZASK!", SH_CANDLES, 0, DM_FREE, DS_CLANG, 0, DF_SPARKS, 0xc8a040, 0xf4efe0, 0xffb030, 0xf4efe0, 0x000000, 0.80f, 2.00f, 0.80f, 0.00f, 0.00f, L"Złoty świecznik", O_CANDELABRA, 1, 0xc8a040, 0xf4efe0, 2.0f },
    [DD_PIPES] = { L"Piszczałki organowe", L"PIIIISK!", SH_PIPES, 0, DM_FREE, DS_CLANG, 0, 0, 0x6a4a2a, 0xd8d8d0, 0xc8a040, 0xd8d8d0, 0x000000, 1.30f, 2.40f, 0.60f, 0.00f, 0.00f, L"Piszczałka", O_TUBE, 1, 0xd8d8d0, 0xc8a040, 1.5f },
};

static const unsigned char DESTMAP[48][6] = {
    { DD_WIN_STAINED, DD_CANDLES, DD_CASE_RELIC, DD_DOOR_WOOD, DD_SAINT, DD_VASE },   /* 0 */
    { DD_ROSE, DD_PIPES, DD_ANGEL, DD_DOOR_WOOD, DD_CASE_RELIC, DD_CANDLES },   /* 1 */
    { DD_ARMOR, DD_VASE_MING, DD_BARREL, DD_WIN_WOOD, DD_DOOR_WOOD, DD_CASE },   /* 2 */
    { DD_FOUNTAIN, DD_BUST, DD_BALLOONS, DD_WIN_WOOD, DD_PLANT, DD_BENCH },   /* 3 */
    { DD_DOOR_CELL, DD_WIN_BARS, DD_COFFEE, DD_BOARD_NOTICE, DD_MONITOR, DD_BIN },   /* 4 */
    { DD_HYDRANT, DD_CASE_WALL, DD_BARREL_WATER, DD_DOOR_WOOD, DD_TIRES, DD_BIN },   /* 5 */
    { DD_CRATES_MIL, DD_TARGET, DD_DISH, DD_BARREL_FUEL, DD_DOOR_WOOD, DD_TIRES },   /* 6 */
    { DD_BALLOON, DD_WIN_SHOP, DD_LAMP, DD_VENDING, DD_BENCH, DD_BIN },   /* 7 */
    { DD_PORTHOLE, DD_BARREL, DD_CRATES, DD_LANTERN_SHIP, DD_DOOR_AIR, DD_BARREL_WATER },   /* 8 */
    { DD_WIN_SHOP, DD_BOARD_FLIGHT, DD_COFFEE, DD_PARCELS, DD_DOOR_GLASS, DD_VENDING },   /* 9 */
    { DD_DOOR_HOSP, DD_MONITOR, DD_WIN_WHITE, DD_FRIDGE, DD_PLANT, DD_BENCH },   /* 10 */
    { DD_AQUARIUM, DD_WIN_WHITE, DD_DOOR_WOOD, DD_PLANT, DD_MIRROR, DD_COFFEE },   /* 11 */
    { DD_WINDSH, DD_LAMP, DD_HYDRANT, DD_TIRES, DD_SIGN_ROAD, DD_BIN },   /* 12 */
    { DD_POT, DD_SHELF_PLATES, DD_DOOR_COLD, DD_FRIDGE, DD_SACK_FLOUR, DD_BIN },   /* 13 */
    { DD_LAMP_MINE, DD_LOGS, DD_CART, DD_SIGN_ROAD, DD_DOOR_WOOD, DD_CRATES },   /* 14 */
    { DD_DOOR_TOILET, DD_SACK_CEMENT, DD_PAINT, DD_WIN_WOOD, DD_CRATES, DD_TIRES },   /* 15 */
    { DD_INSUL, DD_CABINET, DD_LAMP, DD_WIN_BARS, DD_DOOR_COLD, DD_CABINET_PV },   /* 16 */
    { DD_HAY, DD_MILK, DD_DOOR_BARN, DD_COOP, DD_WIN_WOOD, DD_LOGS },   /* 17 */
    { DD_PARCELS, DD_DOOR_GLASS, DD_WIN_BARS, DD_BIN, DD_SCALES, DD_CRATES },   /* 18 */
    { DD_SCALES, DD_CASE, DD_DOOR_WOOD, DD_CLOCK, DD_BUST, DD_VASE },   /* 19 */
    { DD_WIN_STAINED, DD_DOOR_WOOD, DD_BARREL_BEER, DD_SHELF_JARS, DD_SAINT, DD_CANDLES },   /* 20 */
    { DD_DOOR_AIR, DD_TANK, DD_CABINET, DD_PORTHOLE, DD_DISH, DD_MONITOR },   /* 21 */
    { DD_BALLOONS, DD_PINATA, DD_MIRROR_FUN, DD_CAKE_CIRCUS, DD_GIFTS, DD_BALLOON },   /* 22 */
    { DD_COOP, DD_DISH, DD_WIN_WOOD, DD_PLANT, DD_DOOR_WOOD, DD_SOLAR },   /* 23 */
    { DD_MUSH, DD_HIVE_WILD, DD_SIGN_TRAIL, DD_LOGS, DD_BENCH, DD_BARREL_WATER },   /* 24 */
    { DD_SERVER, DD_DOOR_GLASS, DD_MONITOR, DD_CABINET, DD_COFFEE, DD_COPIER },   /* 25 */
    { DD_BARREL_WATER, DD_SACK_COAL, DD_WIN_WOOD, DD_DOOR_BARN, DD_ARMOR, DD_CART },   /* 26 */
    { DD_NEON, DD_DISCO, DD_VENDING, DD_WIN_SHOP, DD_DOOR_GLASS, DD_BIN },   /* 27 */
    { DD_SNOWMAN, DD_ORNAMENT, DD_XTREE, DD_GIFTS, DD_DOOR_WOOD, DD_LAMP_PARK },   /* 28 */
    { DD_CAKE, DD_SACK_FLOUR, DD_WIN_SHOP, DD_DOOR_WOOD, DD_CRATES, DD_POT },   /* 29 */
    { DD_HIVE, DD_HIVE_WILD, DD_SHELF_JARS, DD_WIN_WOOD, DD_DOOR_WOOD, DD_BARREL_WATER },   /* 30 */
    { DD_PAINT, DD_SACK_PLASTER, DD_WIN_WOOD, DD_DOOR_WOOD, DD_MIRROR, DD_CRATES },   /* 31 */
    { DD_DOOR_SHOJI, DD_DUMMY, DD_BOARDS, DD_VASE, DD_TARGET, DD_PLANT },   /* 32 */
    { DD_BENCH, DD_LAMP, DD_VENDING, DD_WIN_WOOD, DD_BALLOON, DD_BIN },   /* 33 */
    { DD_MONITOR, DD_BOARD_KANBAN, DD_COFFEE, DD_PLANT, DD_DOOR_GLASS, DD_COPIER },   /* 34 */
    { DD_SOLAR, DD_TV, DD_MIRROR, DD_DOOR_GLASS, DD_WIN_WHITE, DD_VASE },   /* 35 */
    { DD_BOARD_MENU, DD_FRIDGE, DD_WIN_SHOP, DD_DOOR_GLASS, DD_BIN, DD_CRATES },   /* 36 */
    { DD_DISH, DD_BIN, DD_WIN_WHITE, DD_DOOR_GLASS, DD_BALLOON, DD_BENCH },   /* 37 */
    { DD_ARMOR, DD_CASE, DD_CRATES_MIL, DD_TARGET, DD_DOOR_CELL, DD_BARREL_FUEL },   /* 38 */
    { DD_TIRES, DD_BARREL_FUEL, DD_WIN_WOOD, DD_LAMP_MINE, DD_DOOR_BARN, DD_PAINT },   /* 39 */
    { DD_RACK_K8S, DD_MONITOR, DD_DOOR_COLD, DD_CABINET, DD_SERVER, DD_COFFEE },   /* 40 */
    { DD_BOARD_CHALK, DD_GLOBE, DD_CASE, DD_DOOR_WOOD, DD_CLOCK, DD_BUST },   /* 41 */
    { DD_DOOR_GLASS, DD_COPIER, DD_MONITOR, DD_PARCELS, DD_COFFEE, DD_PLANT },   /* 42 */
    { DD_BARREL_BEER, DD_SHELF_MUGS, DD_WIN_SHOP, DD_NEON, DD_DOOR_WOOD, DD_BENCH },   /* 43 */
    { DD_FOUNTAIN2, DD_BENCH, DD_LAMP_PARK, DD_BALLOON, DD_SIGN_TRAIL, DD_BIN },   /* 44 */
    { DD_BALLOONS, DD_CRATES, DD_WIN_WOOD, DD_DOOR_BARN, DD_TIRES, DD_BARREL_FUEL },   /* 45 */
    { DD_STALL, DD_FOUNTAIN, DD_WIN_WOOD, DD_LAMP_PARK, DD_BALLOON, DD_BENCH },   /* 46 */
    { DD_VASE_MING, DD_CLOCK, DD_DOOR_WOOD, DD_MIRROR, DD_BUST, DD_PLANT },   /* 47 */
};
