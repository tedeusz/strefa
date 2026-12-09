# -*- coding: utf-8 -*-
"""Generuje niszcz_dane.h: rodzaje zniszczalnych przedmiotow map (DESTDEF) i ich rozdzial na mapy (DESTMAP).
Uruchom: python3 tools/niszcz_dane.py > niszcz_dane.h   (z katalogu glownego repozytorium)"""
import sys

DEFS = []      # (id, tekst C)
def d(i, name, cry, shape, var, mount, snd, stump, fx, cols, dims, loot):
    a, b, c, pf, pd = cols
    w, h, dd, y0, pr = dims
    ln, ls, lsh, la, lb, lkg = loot
    DEFS.append((i, '{ L"%s", L"%s", %s, %d, %s, %s, %d, %s, 0x%06x, 0x%06x, 0x%06x, 0x%06x, 0x%06x, %.2ff, %.2ff, %.2ff, %.2ff, %.2ff, L"%s", %s, %d, 0x%06x, 0x%06x, %.1ff }'
                 % (name, cry, shape, var, mount, snd, stump, fx, a, b, c, pf, pd, w, h, dd, y0, pr, ln, ls, lsh, la, lb, lkg)))

SHARD = ('Odłamek szyby', 'O_SHARD', 2, 0xcfe9f5, 0xf2fbff, 0.4)
F, W, R = 'DM_FREE', 'DM_WALL', 'DM_DOOR'
G, WD, ST, PO, SP, ZP, CL, SO = 'DS_GLASS', 'DS_WOOD', 'DS_STONE', 'DS_POP', 'DS_SPLASH', 'DS_ZAP', 'DS_CLANG', 'DS_SOFT'
N0 = 0xffffff
# --- okna na scianie
d('WIN_WOOD', 'Szyba w oknie', 'DZIN!', 'SH_WINDOW', 0, W, G, 1, '0', (0x8a5a32, 0xbfe3f2, 0xd9c9a0, 0xdff2fb, 0), (1.2, 1.4, 0.14, 0.9, 0), SHARD)
d('WIN_WHITE', 'Okno z firanką', 'DZIN!', 'SH_WINDOW', 1, W, G, 1, '0', (0xf0f0ea, 0xc8e6f4, 0xd96a8a, 0xdff2fb, 0), (1.2, 1.4, 0.14, 0.9, 0), SHARD)
d('WIN_BARS', 'Okno z kratą', 'KLINK!', 'SH_WINDOW', 2, W, G, 1, '0', (0x6c7078, 0xbcd8e6, 0x44484e, 0xdff2fb, 0), (1.2, 1.4, 0.16, 0.9, 0), SHARD)
d('WIN_SHOP', 'Witryna sklepowa', 'TRZASK! PROMOCJA!', 'SH_WINDOW', 3, W, G, 1, '0', (0x3a3d44, 0xc9e6f2, 0xe03030, 0xdff2fb, 0), (1.4, 1.9, 0.14, 0.35, 0), SHARD)
d('PORTHOLE', 'Bulaj', 'DZYŃ!', 'SH_PORTHOLE', 0, W, G, 1, '0', (0xc89a3c, 0x9fd0e0, 0x5a4a2a, 0xdff2fb, 0), (0.9, 0.9, 0.16, 1.1, 0), ('Mosiężna obręcz bulaju', 'O_WHEEL', 1, 0xc89a3c, 0x8a6a2a, 3.0))
d('WIN_STAINED', 'Witraż', 'DZYYYŃ!', 'SH_STAINED', 0, W, G, 1, '0', (0x4a3a30, 0x3a7ad0, 0xe0b030, 0xe8d8a0, 0), (1.1, 2.0, 0.14, 0.9, 0), ('Kolorowy odłamek witrażu', 'O_SHARD', 2, 0xd04040, 0x3a7ad0, 0.4))
d('ROSE', 'Rozeta', 'DZYYYŃ!', 'SH_STAINED', 1, W, G, 1, '0', (0x4a3a30, 0xd04a4a, 0x3a7ad0, 0xe8d8a0, 0), (1.4, 1.4, 0.14, 1.2, 0), ('Kolorowy odłamek rozety', 'O_SHARD', 2, 0x3a7ad0, 0xe0b030, 0.4))
# --- drzwi w waskim przejsciu
d('DOOR_WOOD', 'Cienkie drzwi', 'TRZASK!', 'SH_DOOR', 0, R, WD, 1, '0', (0x7a4e2a, 0x9a6a3a, 0xd8b04a, 0xc8a070, 0), (2.0, 2.5, 0.12, 0, 0), ('Deska z drzwi', 'O_STICK', 1, 0x9a6a3a, 0x6a4a2a, 1.8))
d('DOOR_GLASS', 'Szklane drzwi', 'DZIN!', 'SH_DOOR', 1, R, G, 1, '0', (0x8a8e96, 0xbfe3f2, 0xd8d8d8, 0xdff2fb, 0), (2.0, 2.5, 0.12, 0, 0), SHARD)
d('WIN_PASS', 'Szyba w przejściu', 'DZIN!', 'SH_DOOR', 1, R, G, 1, '0', (0x6a7078, 0xbfe3f2, 0xd8d8d8, 0xdff2fb, 0), (2.0, 2.5, 0.12, 0, 0), SHARD)
d('DOOR_CELL', 'Drzwi celi', 'BRZDĘK!', 'SH_DOOR', 2, R, CL, 1, '0', (0x5a5f68, 0x7a808a, 0x2a2c30, 0x9a9ea6, 0), (2.0, 2.5, 0.12, 0, 0), ('Pręt kraty', 'O_STICK', 1, 0x7a808a, 0x5a5f68, 2.5))
d('DOOR_SHOJI', 'Drzwi shoji', 'SZUR-RACH!', 'SH_DOOR', 3, R, WD, 1, '0', (0x5a3a20, 0xf0ead0, 0x8a6a40, 0xf0ead0, 0), (2.0, 2.4, 0.10, 0, 0), ('Listwa shoji', 'O_STICK', 1, 0x5a3a20, 0xf0ead0, 1.0))
d('DOOR_TOILET', 'Toi-toi', 'KLAP!', 'SH_DOOR', 4, R, SO, 1, '0', (0x2a6ad0, 0x3a8af0, 0xe8e8e8, 0x3a8af0, 0), (2.0, 2.4, 0.12, 0, 0), ('Klapa od toi-toia', 'O_BOARD', 1, 0x3a8af0, 0x2a6ad0, 2.2))
d('DOOR_COLD', 'Drzwi chłodni', 'BANG!', 'SH_DOOR', 5, R, CL, 1, '0', (0xaab0b8, 0xdce2e8, 0x2a2c30, 0xdce2e8, 0), (2.0, 2.5, 0.14, 0, 0), ('Klamka chłodni', 'O_WRENCH', 1, 0xaab0b8, 0x2a2c30, 1.5))
d('DOOR_BARN', 'Wrota', 'TRZASK!', 'SH_DOOR', 6, R, WD, 1, '0', (0x6a3a20, 0x8a5a30, 0xc8c8c8, 0xc8a070, 0), (2.0, 2.6, 0.14, 0, 0), ('Belka z wrót', 'O_CLUB', 1, 0x8a5a30, 0x6a3a20, 4.0))
d('DOOR_AIR', 'Śluza', 'SSSYK-BUM!', 'SH_DOOR', 7, R, ZP, 1, '0', (0x8a919a, 0xc8d0d8, 0xe0a020, 0xc8d0d8, 0), (2.0, 2.5, 0.14, 0, 0), ('Zawór śluzy', 'O_WHEEL', 1, 0x8a919a, 0xe0a020, 3.5))
d('DOOR_HOSP', 'Drzwi oddziału', 'TRZASK!', 'SH_DOOR', 8, R, WD, 1, '0', (0xe8ecee, 0xc8d4d8, 0x5a8aa8, 0xe8ecee, 0), (2.0, 2.5, 0.12, 0, 0), ('Skrzydło z bulajem', 'O_BOARD', 1, 0xe8ecee, 0x5a8aa8, 2.2))
# --- wolnostojace
d('FOUNTAIN', 'Fontanna', 'CHLUP!', 'SH_FOUNTAIN', 0, F, SP, 1, 'DF_WATER', (0xb8b4aa, 0x66b8e8, 0xe0e8ee, 0x9ed2f5, 0x5aa8e0), (1.5, 1.8, 1.5, 0, 1.5), ('Kawał marmurowej muszli', 'O_BRICK', 1, 0xdcd8d0, 0xb8b4aa, 4.0))
d('FOUNTAIN2', 'Fontanna z amorkiem', 'CHLUP!', 'SH_FOUNTAIN', 1, F, SP, 1, 'DF_WATER', (0xcfc8b8, 0x66b8e8, 0xe8d8a0, 0x9ed2f5, 0x5aa8e0), (1.5, 1.8, 1.5, 0, 1.5), ('Skrzydło amorka', 'O_BRICK', 1, 0xe8e4dc, 0xcfc8b8, 3.5))
d('BALLOON', 'Przywiązany balonik', 'PUF!', 'SH_BALLOON', 0, F, PO, 0, 'DF_CONFETTI', (0x777777, 0xe03a3a, 0xf0f0f0, 0xe03a3a, 0), (0.5, 2.7, 0.5, 0, 0), ('Ciężarek od balonika', 'O_BALL', 0, 0x555555, 0x777777, 4.0))
d('BALLOONS', 'Wiązka baloników', 'PUF-PUF-PUF!', 'SH_BALLOON', 1, F, PO, 0, 'DF_CONFETTI', (0x777777, 0xe03a3a, 0x3a8ae0, 0xf0c030, 0), (0.6, 2.8, 0.6, 0, 0), ('Ciężarek od baloników', 'O_BALL', 0, 0x555555, 0x777777, 4.5))
d('VASE', 'Waza', 'ŁUP!', 'SH_VASE', 0, F, ST, 0, '0', (0x8a6a4a, 0x3a6fb0, 0xe8d8a0, 0xd8d0c0, 0), (0.8, 1.7, 0.8, 0, 0), ('Skorupa wazy', 'O_SHARD', 2, 0x3a6fb0, 0xe8d8a0, 0.6))
d('VASE_MING', 'Chińska waza', 'TO BYŁO WARTE FORTUNĘ!', 'SH_VASE', 1, F, ST, 0, '0', (0x6a3a24, 0xf2f4f8, 0x2a58b0, 0xe8ecf4, 0), (0.8, 1.7, 0.8, 0, 0), ('Skorupa wazy Ming', 'O_SHARD', 2, 0xf2f4f8, 0x2a58b0, 0.6))
d('BUST', 'Gipsowe popiersie', 'KRUSZ!', 'SH_BUST', 0, F, ST, 0, '0', (0x9a968c, 0xeeeae0, 0x6a6a68, 0xeeeae0, 0), (0.8, 1.8, 0.8, 0, 0), ('Gipsowy łeb', 'O_BALL', 0, 0xeeeae0, 0xd0ccc0, 3.0))
d('ANGEL', 'Gipsowy aniołek', 'KRUSZ!', 'SH_BUST', 1, F, ST, 0, '0', (0x9a968c, 0xf4f0e8, 0xd8b040, 0xf4f0e8, 0), (0.8, 1.7, 0.8, 0, 0), ('Skrzydło aniołka', 'O_SHARD', 1, 0xf4f0e8, 0xd0ccc0, 1.5))
d('SAINT', 'Figura świętego', 'TRZASK!', 'SH_BUST', 2, F, ST, 0, '0', (0x8a8678, 0xd8d0bc, 0x3a5aa0, 0xd8d0bc, 0), (0.8, 1.9, 0.8, 0, 0), ('Gipsowa dłoń', 'O_CLUB', 0, 0xd8d0bc, 0xb8b09c, 2.5))
d('ARMOR', 'Zbroja rycerska', 'BRZDĘK!', 'SH_ARMOR', 0, F, CL, 0, '0', (0x8a8f98, 0xb8bec8, 0xc03030, 0xc8ccd4, 0), (0.8, 2.1, 0.6, 0, 0), ('Hełm ze zbroi', 'O_HELMET', 1, 0xb8bec8, 0xc03030, 2.2))
d('CASE', 'Gablota z eksponatem', 'KLINK!', 'SH_CASE', 0, F, G, 1, '0', (0x5a4030, 0xc8e6f4, 0xd8b040, 0xdff2fb, 0), (0.9, 1.6, 0.9, 0, 0), SHARD)
d('CASE_RELIC', 'Relikwiarz', 'KLINK!', 'SH_CASE', 1, F, G, 1, '0', (0x5a4030, 0xc8e6f4, 0xe8c050, 0xdff2fb, 0), (0.9, 1.6, 0.9, 0, 0), ('Złoty promień relikwiarza', 'O_SHARD', 2, 0xe8c050, 0xc8e6f4, 0.8))
d('CASE_WALL', 'Szafka p.poż. z toporem', 'STŁUCZONO!', 'SH_CASE', 2, W, G, 1, '0', (0xc42a24, 0xcfe7f2, 0xc0c4c8, 0xdff2fb, 0), (0.7, 0.9, 0.2, 1.1, 0), ('Topór z szafki p.poż.', 'O_AXE', 3, 0xc0c4c8, 0xc42a24, 2.4))
d('BARREL', 'Beczka z winem', 'CHLUP!', 'SH_BARREL', 0, F, WD, 0, 'DF_WATER', (0x7a5230, 0x3a3a40, 0x8a1a2a, 0x8a1a2a, 0x7a1a2a), (0.9, 1.3, 0.9, 0, 1.0), ('Klepka beczki', 'O_STICK', 1, 0x7a5230, 0x3a3a40, 1.2))
d('BARREL_BEER', 'Beczka piwa', 'CHLUP!', 'SH_BARREL', 1, F, WD, 0, '0', (0x8a6a3a, 0x3a3a40, 0xd8a020, 0xf0d060, 0xd8a020), (0.9, 1.2, 0.9, 0, 1.0), ('Klepka beczki', 'O_STICK', 1, 0x8a6a3a, 0x3a3a40, 1.2))
d('BARREL_FUEL', 'Beczka po paliwie', 'BRZDĘK!', 'SH_BARREL', 2, F, CL, 0, '0', (0xc43a24, 0x9a2a1a, 0x222222, 0x444444, 0x222222), (0.8, 1.2, 0.8, 0, 0.9), ('Pokrywa beczki', 'O_PLATE', 1, 0xc43a24, 0x9a2a1a, 2.0))
d('BARREL_WATER', 'Beczka z wodą', 'CHLUP!', 'SH_BARREL', 3, F, WD, 0, 'DF_WATER', (0x7a5230, 0x3a5a8a, 0x66b8e8, 0x9ed2f5, 0x5aa8e0), (0.9, 1.2, 0.9, 0, 1.2), ('Klepka beczki', 'O_STICK', 1, 0x7a5230, 0x3a5a8a, 1.2))
d('MILK', 'Bańka na mleko', 'CHLUP!', 'SH_BARREL', 4, F, CL, 0, '0', (0xc8ccd0, 0x9a9ea6, 0xf8f8f0, 0xf8f8f0, 0xf8f8f0), (0.7, 1.1, 0.7, 0, 1.1), ('Pokrywa bańki', 'O_PLATE', 1, 0xc8ccd0, 0x9a9ea6, 1.5))
d('CRATES', 'Stos skrzynek', 'ŁUP!', 'SH_CRATES', 0, F, WD, 0, '0', (0x9a7040, 0xb88a50, 0x6a4a2a, 0xc8a070, 0), (1.2, 1.5, 1.2, 0, 0), ('Listwa z gwoździem', 'O_STICK', 2, 0xb88a50, 0x6a4a2a, 1.0))
d('CRATES_MIL', 'Skrzynie z amunicją', 'ŁUP!', 'SH_CRATES', 1, F, WD, 0, '0', (0x5a6040, 0x6a7248, 0xd8c050, 0x8a9060, 0), (1.2, 1.4, 1.2, 0, 0), ('Pokrywa skrzyni', 'O_BOARD', 1, 0x6a7248, 0x5a6040, 2.0))
d('PARCELS', 'Stos paczek', 'PAC!', 'SH_CRATES', 2, F, SO, 0, 'DF_CONFETTI', (0xb88a50, 0xc8a070, 0xe8e0c8, 0xe8e0c8, 0), (1.2, 1.4, 1.1, 0, 0), ('Paczka z cegłą w środku', 'O_BOX', 0, 0xc8a070, 0xe8e0c8, 5.0))
d('GIFTS', 'Stos prezentów', 'NIESPODZIANKA!', 'SH_CRATES', 3, F, SO, 0, 'DF_CONFETTI', (0xd03a3a, 0x3aa05a, 0xe8c040, 0xe8c040, 0), (1.2, 1.3, 1.1, 0, 0), ('Prezent z niespodzianką', 'O_BOX', 0, 0xd03a3a, 0xe8c040, 5.0))
d('VENDING', 'Automat z napojami', 'KLANG! Puszki!', 'SH_VENDING', 0, F, G, 0, '0', (0xc02a2a, 0xcfe7f2, 0xe8e8e8, 0xdff2fb, 0), (1.0, 1.9, 0.8, 0, 0), ('Zmiażdżona puszka', 'O_CAN', 2, 0xe8e8e8, 0xc02a2a, 0.6))
d('COFFEE', 'Automat z kawą', 'PSSSYK!', 'SH_VENDING', 1, F, G, 0, 'DF_SPARKS', (0x5a3a28, 0xcfe7f2, 0xe8e0d0, 0x6a4a30, 0), (1.0, 1.9, 0.8, 0, 0), ('Zbita szyba automatu', 'O_SHARD', 2, 0xcfe7f2, 0xf2fbff, 0.6))
d('FRIDGE', 'Lodówka z napojami', 'KLINK!', 'SH_VENDING', 2, F, G, 0, '0', (0xe8ecee, 0xcfe7f2, 0x3a8ad0, 0xdff2fb, 0), (0.9, 1.9, 0.8, 0, 0), ('Drzwi lodówki', 'O_BOARD', 1, 0xe8ecee, 0x3a8ad0, 3.0))
d('AQUARIUM', 'Akwarium', 'CHLUP! Rybki!', 'SH_AQUARIUM', 0, F, G, 1, 'DF_WATER', (0x2a2a30, 0x7ac4e8, 0xf08a30, 0x9ed2f5, 0x7ac4e8), (1.3, 1.2, 0.6, 0, 1.4), SHARD)
d('TANK', 'Zbiornik z hodowlą', 'CHLUP!', 'SH_AQUARIUM', 1, F, G, 1, 'DF_WATER', (0x606870, 0x7ad890, 0x2a8a3a, 0x9ae0a8, 0x7ad890), (1.3, 1.4, 0.8, 0, 1.4), SHARD)
d('PINATA', 'Piniata', 'SŁODKO!', 'SH_PINATA', 0, F, SO, 0, 'DF_CONFETTI', (0x8a6a3a, 0xe8508a, 0xf0d030, 0xe8508a, 0), (0.9, 2.3, 0.9, 0, 0), ('Kij do piniaty', 'O_CLUB', 0, 0x8a6a3a, 0xe8c050, 2.0))
d('HAY', 'Bela słomy', 'SZUR!', 'SH_HAY', 0, F, SO, 0, '0', (0xc8a850, 0xdcc068, 0x8a7030, 0xe6d080, 0), (1.4, 1.3, 1.0, 0, 0), ('Zapomniane widły', 'O_FORK', 3, 0x95989f, 0xa57d46, 1.6))
d('HIVE', 'Ul', 'BZZZ!', 'SH_HIVE', 0, F, WD, 0, 'DF_BEES', (0xe8e0c8, 0xe8c040, 0x8a5a2a, 0xe8c040, 0xe0a020), (0.9, 1.3, 0.9, 0, 0.7), ('Ramka z miodem', 'O_BOARD', 0, 0xe0a020, 0x8a5a2a, 2.0))
d('HIVE_WILD', 'Dziki ul', 'BZZZ!!!', 'SH_HIVE', 1, F, WD, 0, 'DF_BEES', (0x7a5230, 0xe8c040, 0x4a3220, 0xe8c040, 0xe0a020), (0.9, 1.5, 0.9, 0, 0.7), ('Kawał spróchniałego pnia', 'O_CLUB', 0, 0x7a5230, 0x4a3220, 3.0))
d('CAKE', 'Tort', 'PLAS!', 'SH_CAKE', 0, F, SO, 0, '0', (0xf4f0e8, 0xe86a9a, 0xd02030, 0xf4f0e8, 0xf4f0e8), (1.0, 1.4, 1.0, 0, 1.0), ('Zakalec', 'O_BRICK', 0, 0xc89a60, 0xf4f0e8, 3.0))
d('CAKE_CIRCUS', 'Tort cyrkowy', 'PLAS! W twarz!', 'SH_CAKE', 1, F, SO, 0, 'DF_CONFETTI', (0xf4f0e8, 0x3a8ae0, 0xf0d030, 0xf4f0e8, 0xf4f0e8), (1.0, 1.4, 1.0, 0, 1.0), ('Zakalec', 'O_BRICK', 0, 0xc89a60, 0xf4f0e8, 3.0))
d('SERVER', 'Szafa serwerowa', 'ZZZAP!', 'SH_SERVER', 0, F, ZP, 0, 'DF_SPARKS', (0x24262c, 0x34383f, 0x40e060, 0x888e96, 0), (0.9, 2.1, 0.9, 0, 0), ('Dysk twardy', 'O_HDD', 1, 0x888e96, 0x40e060, 1.0))
d('RACK_K8S', 'Rack z klastrem', 'ZZZAP! Pod padł!', 'SH_SERVER', 1, F, ZP, 0, 'DF_SPARKS', (0x24262c, 0x34383f, 0x40a0ff, 0x888e96, 0), (0.9, 2.1, 0.9, 0, 0), ('Dysk twardy', 'O_HDD', 1, 0x888e96, 0x40a0ff, 1.0))
d('MONITOR', 'Monitor', 'BZZT!', 'SH_MONITOR', 0, F, ZP, 0, 'DF_SPARKS', (0x30343a, 0x58c0e8, 0x888e96, 0x58c0e8, 0), (1.0, 1.3, 0.8, 0, 0), ('Rozbity ekran', 'O_PANEL', 2, 0x30343a, 0x58c0e8, 1.5))
d('TV', 'Telewizor kineskopowy', 'PUF-BZZT!', 'SH_MONITOR', 1, F, ZP, 0, 'DF_SPARKS', (0x5a4a3a, 0x58a8e8, 0x2a2a2e, 0x58a8e8, 0), (1.0, 1.4, 0.9, 0, 0), ('Szkło z kineskopu', 'O_SHARD', 2, 0xb8d8e8, 0x5a4a3a, 0.8))
d('COPIER', 'Ksero', 'KLAP-KLAP!', 'SH_COPIER', 0, F, ZP, 0, 'DF_SPARKS', (0xd8d8d0, 0x8a8e96, 0xf6f6f2, 0xf6f6f2, 0), (1.0, 1.2, 0.8, 0, 0), ('Ryza papieru', 'O_BOOK', 0, 0xf6f6f2, 0xd8d8d0, 3.0))
d('LAMP', 'Latarnia', 'PSTRYK!', 'SH_LAMP', 0, F, G, 0, '0', (0x2a2e34, 0xfff0b0, 0x44484e, 0xfff0b0, 0), (0.5, 3.0, 0.5, 0, 0), SHARD)
d('LAMP_PARK', 'Lampa parkowa', 'PSTRYK!', 'SH_LAMP', 1, F, G, 0, '0', (0x1e3a2a, 0xfff0b0, 0xc8a040, 0xfff0b0, 0), (0.5, 2.8, 0.5, 0, 0), SHARD)
d('LAMP_MINE', 'Lampa górnicza', 'DZYŃ-STUK!', 'SH_LAMP', 2, F, G, 0, 'DF_SPARKS', (0x7a5230, 0xffd060, 0x3a3a40, 0xffd060, 0), (0.6, 2.4, 0.6, 0, 0), ('Szklany klosz lampy', 'O_SHARD', 2, 0xffd060, 0xe8e0c0, 0.6))
d('LANTERN_SHIP', 'Latarnia okrętowa', 'DZYŃ!', 'SH_LAMP', 3, F, G, 0, '0', (0x6a4a2a, 0xffd060, 0x3a3a40, 0xffd060, 0), (0.6, 2.4, 0.6, 0, 0), SHARD)
d('SNOWMAN', 'Bałwan', 'PUFF!', 'SH_SNOWMAN', 0, F, SO, 0, 'DF_FLOUR', (0x303030, 0xf4f8fc, 0xe87820, 0xf4f8fc, 0), (1.0, 1.8, 1.0, 0, 0), ('Zamrożona marchewka', 'O_SHARD', 2, 0xe87820, 0xf4f8fc, 0.5))
d('SIGN_TRAIL', 'Drogowskaz', 'TRZASK!', 'SH_SIGN', 0, F, WD, 0, '0', (0x6a4a2a, 0xb88a50, 0xe8e0c0, 0xc8a070, 0), (1.0, 2.0, 0.4, 0, 0), ('Strzałka drogowskazu', 'O_BOARD', 2, 0xb88a50, 0x6a4a2a, 1.8))
d('BOARD_CHALK', 'Tablica kredowa', 'KRZYYYT!', 'SH_SIGN', 1, F, WD, 0, 'DF_FLOUR', (0x7a5230, 0x24402e, 0xf0f0f0, 0xf0f0f0, 0), (1.3, 1.8, 0.5, 0, 0), ('Listwa tablicy', 'O_STICK', 1, 0x7a5230, 0x24402e, 1.8))
d('SIGN_ROAD', 'Znak drogowy', 'BRZDĘK!', 'SH_SIGN', 2, F, CL, 0, '0', (0x8a8e96, 0xe8c030, 0x222226, 0xe8c030, 0), (0.7, 2.4, 0.3, 0, 0), ('Rogi znaku', 'O_STOP', 1, 0xe8c030, 0x8a8e96, 1.5))
d('BOARD_NOTICE', 'Tablica ogłoszeń', 'SZELEST!', 'SH_SIGN', 3, F, WD, 0, 'DF_CONFETTI', (0x7a5230, 0xc8985a, 0xf0f0e8, 0xf0f0e8, 0), (1.3, 1.8, 0.5, 0, 0), ('Pinezka wielkości palca', 'O_SHARD', 3, 0xd04040, 0xc8c8c8, 0.5))
d('BOARD_KANBAN', 'Tablica kanban', 'PAC! Zadania!', 'SH_SIGN', 4, F, WD, 0, 'DF_CONFETTI', (0x8a8e96, 0xf4f4f0, 0xf0d030, 0xf0d030, 0), (1.4, 1.8, 0.5, 0, 0), ('Marker do tablicy', 'O_PEN', 1, 0x2a2a30, 0xf0d030, 0.5))
d('BOARD_MENU', 'Tablica z menu', 'ŁUP! Kebab!', 'SH_SIGN', 5, F, WD, 0, '0', (0x3a2a20, 0x24262a, 0xf0e8c0, 0xf0e8c0, 0), (1.1, 1.7, 0.5, 0, 0), ('Listwa tablicy', 'O_STICK', 1, 0x3a2a20, 0x24262a, 1.5))
d('BOARD_FLIGHT', 'Tablica odlotów', 'BZZT! Opóźnienie!', 'SH_SIGN', 6, F, ZP, 0, 'DF_SPARKS', (0x2a2c30, 0x16181c, 0xe89030, 0x58c0e8, 0), (1.4, 1.9, 0.5, 0, 0), ('Szyba tablicy', 'O_SHARD', 2, 0x58c0e8, 0x2a2c30, 1.0))
d('MIRROR', 'Lustro', '7 LAT NIESZCZĘŚCIA!', 'SH_MIRROR', 0, F, G, 0, '0', (0x8a6a30, 0xc8e4f0, 0xd8b040, 0xdff2fb, 0), (0.9, 1.9, 0.4, 0, 0), SHARD)
d('MIRROR_FUN', 'Krzywe zwierciadło', 'DZIN! Prosto!', 'SH_MIRROR', 1, F, G, 0, 'DF_CONFETTI', (0x8a3a8a, 0xb8e0f0, 0xe8c030, 0xdff2fb, 0), (0.9, 1.9, 0.4, 0, 0), SHARD)
d('DISCO', 'Kula dyskotekowa', 'KLINK-KLINK!', 'SH_DISCO', 0, F, G, 0, 'DF_CONFETTI', (0x606068, 0xdadde6, 0xe060e0, 0xdadde6, 0), (0.9, 2.4, 0.9, 0, 0), ('Lustrzany odłamek kuli', 'O_SHARD', 2, 0xdadde6, 0xe060e0, 0.5))
d('NEON', 'Neon', 'PSTRYK!', 'SH_NEON', 0, W, ZP, 1, 'DF_SPARKS', (0x222228, 0xff40a0, 0x40e0ff, 0xff40a0, 0), (1.3, 0.8, 0.12, 1.7, 0), ('Szklana rura neonu', 'O_TUBE', 2, 0xff40a0, 0x40e0ff, 0.5))
d('SACK_FLOUR', 'Worki z mąką', 'PUFF!', 'SH_SACKS', 0, F, SO, 0, 'DF_FLOUR', (0xece4d0, 0xf6f2e8, 0x8a6a40, 0xf6f2e8, 0xf6f2e8), (1.1, 1.0, 0.9, 0, 1.1), ('Zbity worek mąki', 'O_SACK', 0, 0xece4d0, 0x8a6a40, 6.0))
d('SACK_CEMENT', 'Worki z cementem', 'PUFF!', 'SH_SACKS', 1, F, SO, 0, 'DF_FLOUR', (0x9a9a96, 0xb0b0ac, 0x3a5aa0, 0xb0b0ac, 0xb0b0ac), (1.1, 1.0, 0.9, 0, 1.1), ('Stwardniały worek cementu', 'O_SACK', 0, 0x9a9a96, 0x3a5aa0, 7.0))
d('SACK_COAL', 'Worki z węglem', 'PUFF!', 'SH_SACKS', 2, F, SO, 0, 'DF_FLOUR', (0x2a2a2e, 0x3a3a40, 0xc8b070, 0x3a3a40, 0x2a2a2e), (1.1, 1.0, 0.9, 0, 1.1), ('Bryła węgla', 'O_BRICK', 1, 0x2a2a2e, 0x3a3a40, 3.0))
d('SACK_PLASTER', 'Worki z gipsem', 'PUFF!', 'SH_SACKS', 3, F, SO, 0, 'DF_FLOUR', (0xd8d8d2, 0xe8e8e2, 0xc03030, 0xe8e8e2, 0xe8e8e2), (1.1, 1.0, 0.9, 0, 1.1), ('Zastygła bryła gipsu', 'O_BRICK', 1, 0xe8e8e2, 0xd8d8d2, 4.0))
d('BIN', 'Śmietnik', 'BRZDĘK!', 'SH_BIN', 0, F, CL, 0, '0', (0x3a6a4a, 0x2a2a30, 0x9a8a60, 0x9a8a60, 0), (1.0, 1.2, 0.8, 0, 0), ('Puszka z ostrą krawędzią', 'O_CAN', 2, 0xc8ccd0, 0x9a2a2a, 0.5))
d('TIRES', 'Stos opon', 'BOING!', 'SH_TIRES', 0, F, SO, 0, '0', (0x222226, 0x3a3a40, 0xb8b8c0, 0x3a3a40, 0), (1.0, 1.2, 1.0, 0, 0), ('Opona z felgą', 'O_WHEEL', 0, 0x222226, 0xb8b8c0, 6.0))
d('PAINT', 'Wiadra z farbą', 'CHLAST!', 'SH_PAINT', 0, F, SP, 0, 'DF_CONFETTI', (0xc8c8cc, 0xe83a8a, 0x3a8ae8, 0xe83a8a, 0xe83a8a), (1.0, 0.9, 1.0, 0, 1.3), ('Puszka po farbie', 'O_BUCKET', 1, 0xc8c8cc, 0xe83a8a, 2.0))
d('TARGET', 'Tarcza strzelnicza', 'W DZIESIĄTKĘ!', 'SH_TARGET', 0, F, WD, 0, '0', (0x8a6a3a, 0xf0f0e0, 0xd03030, 0xe0d0b0, 0), (1.0, 1.8, 0.4, 0, 0), ('Kołek z tarczy', 'O_STICK', 2, 0x8a6a3a, 0xd03030, 1.2))
d('DUMMY', 'Kukła treningowa', 'KRAKS!', 'SH_DUMMY', 0, F, WD, 0, '0', (0x8a6a3a, 0xc8a870, 0x6a4a2a, 0xc8a870, 0), (0.9, 1.9, 0.5, 0, 0), ('Ramię kukły', 'O_CLUB', 0, 0xc8a870, 0x8a6a3a, 3.0))
d('BOARDS', 'Deski do łamania', 'HAI-YA!', 'SH_BOARDS', 0, F, WD, 0, '0', (0x8a6a40, 0xe8c888, 0xd8b878, 0xe8c888, 0), (1.0, 1.4, 0.4, 0, 0), ('Deska', 'O_BOARD', 1, 0xe8c888, 0x8a6a40, 1.2))
d('SOLAR', 'Panel słoneczny', 'KRZZZ!', 'SH_SOLAR', 0, F, G, 0, 'DF_SPARKS', (0x8a8f98, 0x1a3a7a, 0xc8d4e0, 0x58a0e8, 0), (1.4, 1.5, 0.7, 0, 0), ('Szklana płyta panelu', 'O_PANEL', 2, 0x1a3a7a, 0xc8d4e0, 2.0))
d('CABINET', 'Szafa sterownicza', 'ZZZAP!', 'SH_CABINET', 0, F, ZP, 0, 'DF_SPARKS', (0x8a9098, 0x707880, 0xff5030, 0x888e96, 0), (1.0, 2.0, 0.6, 0, 0), ('Drzwiczki szafy', 'O_PANEL', 1, 0x8a9098, 0xff5030, 2.0))
d('CABINET_PV', 'Akumulator z falownikiem', 'ZZZAP! Iskry!', 'SH_CABINET', 1, F, ZP, 0, 'DF_SPARKS', (0x2a3a50, 0x3a5a80, 0x50e070, 0x888e96, 0), (1.0, 1.6, 0.6, 0, 0), ('Ogniwo akumulatora', 'O_BATTERY', 1, 0x3a5a80, 0x50e070, 3.0))
d('SHELF_JARS', 'Regał ze słoikami', 'TRZASK-DZIN!', 'SH_SHELF', 0, F, G, 0, '0', (0x7a5a38, 0xd8e8e8, 0xd08a20, 0xd8e8e8, 0xc87820), (1.2, 1.9, 0.5, 0, 1.1), ('Zbita szyjka słoika', 'O_BOTTLE', 2, 0xd8e8e8, 0xd08a20, 0.4))
d('SHELF_PLATES', 'Stos talerzy', 'BRZĘK!', 'SH_SHELF', 1, F, G, 0, '0', (0x8a8e96, 0xf4f4f0, 0x3a6ab0, 0xf4f4f0, 0), (1.0, 1.6, 0.6, 0, 0), ('Skorupa talerza', 'O_SHARD', 2, 0xf4f4f0, 0x3a6ab0, 0.5))
d('SHELF_MUGS', 'Piramida kufli', 'ZBITE KUFLE!', 'SH_SHELF', 2, F, G, 0, '0', (0x6a4a2a, 0xdde8e8, 0xd8a020, 0xf0d060, 0xd8a020), (1.0, 1.7, 0.8, 0, 1.1), ('Szyjka kufla', 'O_SHARD', 2, 0xdde8e8, 0xd8a020, 0.5))
d('SHELF_BOTTLES', 'Regał z butelkami', 'ZBITE BUTELKI!', 'SH_SHELF', 3, F, G, 0, '0', (0x6a4a2a, 0x2a6a3a, 0x8a1a2a, 0x2a6a3a, 0x7a1a2a), (1.2, 1.9, 0.5, 0, 1.1), ('Zbita butelka', 'O_BOTTLE', 2, 0x2a6a3a, 0x8a1a2a, 0.5))
d('MUSH', 'Gigantyczny muchomor', 'PUF!', 'SH_MUSH', 0, F, SO, 0, 'DF_FLOUR', (0xf0ead8, 0xd03030, 0xf8f8f0, 0xe8e0c0, 0), (1.2, 1.5, 1.2, 0, 0), ('Twardy trzon muchomora', 'O_CLUB', 0, 0xf0ead8, 0xd03030, 2.0))
d('LOGS', 'Stos kłód', 'TRZASK!', 'SH_LOGS', 0, F, WD, 0, '0', (0x7a5030, 0xc8a070, 0x4a3020, 0xc8a070, 0), (1.3, 1.0, 1.0, 0, 0), ('Kłoda', 'O_CLUB', 0, 0x7a5030, 0xc8a070, 6.0))
d('GLOBE', 'Globus', 'ŚWIAT SIĘ ROZPADA!', 'SH_GLOBE', 0, F, G, 0, '0', (0x7a5030, 0x3a78c0, 0x58a850, 0x9ac0e0, 0), (0.9, 1.4, 0.9, 0, 0), ('Półkula globusa', 'O_POT', 1, 0x3a78c0, 0x58a850, 1.5))
d('CLOCK', 'Zegar stojący', 'BONG!', 'SH_CLOCK', 0, F, WD, 0, '0', (0x5a3a24, 0xe8e0c8, 0xd8b040, 0xc8a070, 0), (0.8, 2.3, 0.5, 0, 0), ('Ciężarek zegara', 'O_BALL', 0, 0xd8b040, 0x8a6a2a, 5.0))
d('COOP', 'Gołębnik', 'FRRRU!', 'SH_COOP', 0, F, WD, 0, 'DF_FEATHERS', (0x8a6a4a, 0xb89a70, 0xe0e0e0, 0xf0f0f0, 0), (1.2, 1.8, 0.8, 0, 0), ('Deska z gołębnika', 'O_BOARD', 1, 0xb89a70, 0x8a6a4a, 1.2))
d('DISH', 'Antena satelitarna', 'BRZDĘK!', 'SH_DISH', 0, F, CL, 0, '0', (0x8a8e96, 0xe8ecf0, 0x2a2a30, 0xe8ecf0, 0), (1.0, 1.6, 0.7, 0, 0), ('Talerz anteny', 'O_PLATE', 1, 0xe8ecf0, 0x8a8e96, 2.0))
d('POT', 'Garnek zupy', 'CHLAPU!', 'SH_POT', 0, F, SP, 0, '0', (0x3a3a40, 0xc8ccd0, 0xe89030, 0xe89030, 0xe89030), (0.9, 1.2, 0.8, 0, 1.1), ('Pokrywka', 'O_PLATE', 1, 0xc8ccd0, 0x3a3a40, 1.0))
d('STALL', 'Stragan z kremówkami', 'PLUSK!', 'SH_STALL', 0, F, SO, 0, '0', (0x9a6a3a, 0xf8e8a8, 0xe05040, 0xf8e8a8, 0xf8e8a8), (1.4, 2.0, 0.9, 0, 1.1), ('Kremówka sprzed tygodnia', 'O_BRICK', 0, 0xf8e8a8, 0xc89a60, 1.5))
d('INSUL', 'Kolumna izolatorów', 'KLANK!', 'SH_INSUL', 0, F, ST, 0, '0', (0x8a8e96, 0xa86038, 0xd89060, 0xd89060, 0), (0.7, 2.0, 0.7, 0, 0), ('Dysk izolatora', 'O_PLATE', 1, 0xa86038, 0xd89060, 3.0))
d('CART', 'Wagonik z węglem', 'BRZĘK-STUK!', 'SH_CART', 0, F, CL, 0, 'DF_FLOUR', (0x5a4a3a, 0x2a2a30, 0x888c94, 0x3a3a40, 0), (1.3, 1.1, 0.9, 0, 0), ('Bryła węgla', 'O_BRICK', 1, 0x2a2a30, 0x3a3a40, 3.0))
d('WINDSH', 'Przednia szyba', 'TRZASK!', 'SH_WINDSH', 0, F, G, 0, '0', (0x2a2a2a, 0xcfe9f4, 0x444444, 0xdff2fb, 0), (1.3, 1.0, 0.6, 0, 0), SHARD)
d('HYDRANT', 'Hydrant', 'SZUUUU!', 'SH_HYDRANT', 0, F, SP, 0, 'DF_WATER', (0xc42a24, 0x8a8e96, 0xd8d8d8, 0x9ed2f5, 0x6ab0e8), (0.5, 1.0, 0.5, 0, 1.4), ('Kołpak hydrantu', 'O_HELMET', 1, 0xc42a24, 0x8a8e96, 3.0))
d('SCALES', 'Waga Temidy', 'ZABRZĘCZAŁO!', 'SH_SCALES', 0, F, CL, 0, '0', (0x7a7a72, 0xc8b050, 0x9a9a92, 0xc8b050, 0), (1.0, 2.0, 0.5, 0, 0), ('Szala wagi', 'O_PLATE', 1, 0xc8b050, 0x7a7a72, 1.5))
d('PLANT', 'Fikus w donicy', 'SZUR!', 'SH_PLANT', 0, F, ST, 0, '0', (0xb86a40, 0x2f7a3a, 0x4a3220, 0x4a3220, 0), (0.8, 1.7, 0.8, 0, 0), ('Donica', 'O_POT', 1, 0xb86a40, 0x4a3220, 4.0))
d('BENCH', 'Ławka', 'KRAKS!', 'SH_BENCH', 0, F, WD, 0, '0', (0x3a3a40, 0x9a6a3a, 0x6a4a2a, 0xc8a070, 0), (1.5, 0.9, 0.6, 0, 0), ('Deska z ławki', 'O_BOARD', 1, 0x9a6a3a, 0x6a4a2a, 2.0))
d('ORNAMENT', 'Gigantyczna bombka', 'DZYŃ!', 'SH_ORNAMENT', 0, F, G, 0, 'DF_CONFETTI', (0xd8b040, 0xd02a3a, 0xf0f0f0, 0xf08090, 0), (0.9, 1.6, 0.9, 0, 0), ('Odłamek bombki', 'O_SHARD', 2, 0xd02a3a, 0xf0f0f0, 0.4))
d('XTREE', 'Choinka', 'SZUR!', 'SH_XTREE', 0, F, WD, 0, 'DF_CONFETTI', (0x6a4a2a, 0x2a7a3a, 0xe8c040, 0x2a7a3a, 0), (1.4, 2.4, 1.4, 0, 0), ('Gwiazda z czubka', 'O_STAR', 3, 0xe8c040, 0xf0e090, 0.6))
d('CANDLES', 'Wielki świecznik', 'TRZASK!', 'SH_CANDLES', 0, F, CL, 0, 'DF_SPARKS', (0xc8a040, 0xf4efe0, 0xffb030, 0xf4efe0, 0), (0.8, 2.0, 0.8, 0, 0), ('Złoty świecznik', 'O_CANDELABRA', 1, 0xc8a040, 0xf4efe0, 2.0))
d('PIPES', 'Piszczałki organowe', 'PIIIISK!', 'SH_PIPES', 0, F, CL, 0, '0', (0x6a4a2a, 0xd8d8d0, 0xc8a040, 0xd8d8d0, 0), (1.3, 2.4, 0.6, 0, 0), ('Piszczałka', 'O_TUBE', 1, 0xd8d8d0, 0xc8a040, 1.5))

MAPS = [
 # 5 wybranych + rezerwowy wolnostojacy (gdy brak miejsca na drzwi czy okno)
 ('WIN_STAINED', 'CANDLES', 'CASE_RELIC', 'DOOR_WOOD', 'SAINT', 'VASE'),             # 0 Bazylika
 ('ROSE', 'PIPES', 'ANGEL', 'DOOR_WOOD', 'CASE_RELIC', 'CANDLES'),                    # 1 Katedra
 ('ARMOR', 'VASE_MING', 'BARREL', 'WIN_WOOD', 'DOOR_WOOD', 'CASE'),                   # 2 Zamek
 ('FOUNTAIN', 'BUST', 'BALLOONS', 'WIN_WOOD', 'PLANT', 'BENCH'),                      # 3 Ogrody
 ('DOOR_CELL', 'WIN_BARS', 'COFFEE', 'BOARD_NOTICE', 'MONITOR', 'BIN'),               # 4 Komisariat
 ('HYDRANT', 'CASE_WALL', 'BARREL_WATER', 'DOOR_WOOD', 'TIRES', 'BIN'),               # 5 Remiza
 ('CRATES_MIL', 'TARGET', 'DISH', 'BARREL_FUEL', 'DOOR_WOOD', 'TIRES'),               # 6 Baza wojskowa
 ('BALLOON', 'WIN_SHOP', 'LAMP', 'VENDING', 'BENCH', 'BIN'),                          # 7 Skwer
 ('WIN_BARS', 'NEON', 'BIN', 'BARREL_FUEL', 'TIRES', 'WINDSH'),                      # 8 Rynek w Brudnowie
 ('WIN_SHOP', 'BOARD_FLIGHT', 'COFFEE', 'PARCELS', 'DOOR_GLASS', 'VENDING'),          # 9 Lotnisko
 ('DOOR_HOSP', 'MONITOR', 'WIN_WHITE', 'FRIDGE', 'PLANT', 'BENCH'),                   # 10 Szpital
 ('AQUARIUM', 'WIN_WHITE', 'DOOR_WOOD', 'PLANT', 'MIRROR', 'COFFEE'),                 # 11 Przychodnia
 ('WINDSH', 'LAMP', 'HYDRANT', 'TIRES', 'SIGN_ROAD', 'BIN'),                          # 12 Wypadek
 ('POT', 'SHELF_PLATES', 'DOOR_COLD', 'FRIDGE', 'SACK_FLOUR', 'BIN'),                 # 13 Kuchnia
 ('LAMP_MINE', 'LOGS', 'CART', 'SIGN_ROAD', 'DOOR_WOOD', 'CRATES'),                   # 14 Kopalnia
 ('DOOR_TOILET', 'SACK_CEMENT', 'PAINT', 'WIN_WOOD', 'CRATES', 'TIRES'),              # 15 Plac budowy
 ('INSUL', 'CABINET', 'LAMP', 'WIN_BARS', 'DOOR_COLD', 'CABINET_PV'),                 # 16 Rozdzielnia
 ('HAY', 'MILK', 'DOOR_BARN', 'COOP', 'WIN_WOOD', 'LOGS'),                            # 17 Gospodarstwo
 ('PARCELS', 'DOOR_GLASS', 'WIN_BARS', 'BIN', 'SCALES', 'CRATES'),                    # 18 Sortownia
 ('SCALES', 'CASE', 'DOOR_WOOD', 'CLOCK', 'BUST', 'VASE'),                            # 19 Sad
 ('WIN_STAINED', 'DOOR_WOOD', 'BARREL_BEER', 'SHELF_JARS', 'SAINT', 'CANDLES'),       # 20 Klasztor
 ('DOOR_AIR', 'TANK', 'CABINET', 'PORTHOLE', 'DISH', 'MONITOR'),                      # 21 Baza ksiezycowa
 ('BALLOONS', 'PINATA', 'MIRROR_FUN', 'CAKE_CIRCUS', 'GIFTS', 'BALLOON'),             # 22 Cyrk
 ('COOP', 'DISH', 'WIN_WOOD', 'PLANT', 'DOOR_WOOD', 'SOLAR'),                         # 23 Dachy
 ('MUSH', 'HIVE_WILD', 'SIGN_TRAIL', 'LOGS', 'BENCH', 'BARREL_WATER'),                # 24 Las
 ('SERVER', 'DOOR_GLASS', 'MONITOR', 'CABINET', 'COFFEE', 'COPIER'),                  # 25 Serwerownia
 ('BARREL_WATER', 'SACK_COAL', 'WIN_WOOD', 'DOOR_BARN', 'ARMOR', 'CART'),             # 26 Kuznia
 ('NEON', 'DISCO', 'VENDING', 'WIN_SHOP', 'DOOR_GLASS', 'BIN'),                       # 27 Neony
 ('SNOWMAN', 'ORNAMENT', 'XTREE', 'GIFTS', 'DOOR_WOOD', 'LAMP_PARK'),                 # 28 Mikolaj
 ('CAKE', 'SACK_FLOUR', 'WIN_SHOP', 'DOOR_WOOD', 'CRATES', 'POT'),                    # 29 Piekarnia
 ('HIVE', 'HIVE_WILD', 'SHELF_JARS', 'WIN_WOOD', 'DOOR_WOOD', 'BARREL_WATER'),        # 30 Pasieka
 ('PAINT', 'SACK_PLASTER', 'WIN_WOOD', 'DOOR_WOOD', 'MIRROR', 'CRATES'),              # 31 Remont
 ('DOOR_SHOJI', 'DUMMY', 'BOARDS', 'VASE', 'TARGET', 'PLANT'),                        # 32 Dojo
 ('BENCH', 'LAMP', 'VENDING', 'WIN_WOOD', 'BALLOON', 'BIN'),                          # 33 Korty
 ('MONITOR', 'BOARD_KANBAN', 'COFFEE', 'PLANT', 'DOOR_GLASS', 'COPIER'),              # 34 Open space
 ('SOLAR', 'CABINET_PV', 'CABINET', 'DOOR_COLD', 'WIN_WOOD', 'BARREL_WATER'),         # 35 Elektrownia
 ('BOARD_MENU', 'FRIDGE', 'WIN_SHOP', 'DOOR_GLASS', 'BIN', 'CRATES'),                 # 36 Kebab
 ('DISH', 'BIN', 'WIN_WHITE', 'DOOR_GLASS', 'BALLOON', 'BENCH'),                      # 37 Osiedle
 ('ARMOR', 'CASE', 'CRATES_MIL', 'TARGET', 'DOOR_CELL', 'BARREL_FUEL'),               # 38 Zbrojownia
 ('TIRES', 'BARREL_FUEL', 'WIN_WOOD', 'LAMP_MINE', 'DOOR_BARN', 'PAINT'),             # 39 Warsztat
 ('RACK_K8S', 'MONITOR', 'DOOR_COLD', 'CABINET', 'SERVER', 'COFFEE'),                 # 40 Kubernetes
 ('BOARD_CHALK', 'GLOBE', 'CASE', 'DOOR_WOOD', 'CLOCK', 'BUST'),                      # 41 Katedra matematyki
 ('DOOR_GLASS', 'COPIER', 'MONITOR', 'PARCELS', 'COFFEE', 'PLANT'),                   # 42 Redakcja
 ('BARREL_BEER', 'SHELF_MUGS', 'WIN_SHOP', 'NEON', 'DOOR_WOOD', 'BENCH'),             # 43 Pub
 ('FOUNTAIN2', 'BENCH', 'LAMP_PARK', 'BALLOON', 'SIGN_TRAIL', 'BIN'),                 # 44 Park
 ('BALLOONS', 'CRATES', 'WIN_WOOD', 'DOOR_BARN', 'TIRES', 'BARREL_FUEL'),             # 45 Ladowisko
 ('STALL', 'FOUNTAIN', 'WIN_WOOD', 'LAMP_PARK', 'BALLOON', 'BENCH'),                  # 46 Wadowice
 ('VASE_MING', 'CLOCK', 'DOOR_WOOD', 'MIRROR', 'BUST', 'PLANT'),                      # 47 Palac
]
ids = [x[0] for x in DEFS]
assert len(set(ids)) == len(ids), 'powtorzony id'
for m in MAPS:
    assert len(m) == 6
    for k in m: assert k in ids, k
assert len(MAPS) == 48

out = ['/* niszcz_dane.h - GENEROWANY przez tools/niszcz_dane.py, nie edytowac recznie. */', '']
out.append('enum {')
for i in ids: out.append('    DD_%s,' % i)
out.append('    DD_COUNT\n};')
out.append('')
out.append('static const DestDef DESTDEF[DD_COUNT] = {')
for i, t in DEFS: out.append('    [DD_%s] = %s,' % (i, t))
out.append('};')
out.append('')
out.append('static const unsigned char DESTMAP[48][6] = {')
for k, m in enumerate(MAPS): out.append('    { %s },   /* %d */' % (', '.join('DD_' + x for x in m), k))
out.append('};')
sys.stdout.write('\n'.join(out) + '\n')
