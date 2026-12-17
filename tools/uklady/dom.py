# Dom 2.14 - dom jednorodzinny z ogrodem wg katalogowego projektu (dwie kondygnacje, schody, garaz, ogrod), skala ok. 2,8 razy wieksza.
# Zadnych danych osobowych: to typowy dom z katalogu, wnetrza i ogrod sa dowolnie umeblowane. Siatka 2 m: x na wschod, z na poludnie.
# Ulica na poludniu (start Ciemnych), siatkowy plot z furtka i brama wjazdowa, trawnik, dom: z lewej drzwi wejsciowe pod tarasem,
# z prawej garaz. Parter: przedpokoj (lazienka po lewej, gabinet po prawej), salon z kuchnia, klatka schodowa, kotlownia.
# Pietro: korytarz (start Jasnych), trzy sypialnie, dwie lazienki, taras nad wejsciem i balkony od ogrodu (skok 3 m).
# Podjazd po wschodniej stronie, na jego koncu auto (bombsite B), salon to bombsite A.
from ukladlib import *

S_V = 2.78                 # skala domu w pionie = w poziomie (9,36 m projektu -> 26 m w grze)
YR = lambda r: 0.5 + S_V * r                   # wysokosc z projektu (od +-0,00) -> gra (podloga parteru 0,5)
HF, DK = 0.5, 9.25         # podloga parteru i pietra: +3,15 z projektu w skali domu
LND = 6.75                 # prosty spocznik schodow (nad przedsionkiem bocznym, z oknem tarasowym i balkonem na wschod)
WT = 1.3                   # grubosc murow zewnetrznych: 44-50 cm z projektu w skali gry (ok. 2,7x)

# ---- plansza: '#' mur, '.' wolne; budujemy z prostokatow
SX = 14                    # przesuniecie domu na wschod: dzialka (rownoleglobok) jest szersza po zachodniej stronie domu
SXM = 2.0 * SX             # to samo w metrach
# ---- dzialka 1:1 wg mapki (rownoleglobok): front 26,50, tyl 26,44, boki 89,11 (zach.) i 89,93 (wsch.); dom prosto do ulicy,
# garaz 5,00 m od granicy frontowej, NW rog 8,05 m od zachodniej, SE rog garazu 4,10 m od wschodniej (odleglosci prostopadle do bokow).
# Nachylenie bokow wynika z tych liczb (front 26,5 m). Uklad liczony w starej ramce (wiersz 54 = plot frontowy), na koncu przesuwany o (DX, SZ).
import math as _m
import math
K_ = S_V
ZF = 96.0 + 5.00 * K_                                   # granica frontowa (lico garazu z = 96 + 5,00 m)
def _front(t): return 26.0 + 12.15 * K_ * _m.sqrt(1 + t * t) + 36.0 * t - 26.5 * K_
_lo, _hi = 0.0, 1.0
for _i in range(60):
    _mid = (_lo + _hi) / 2
    if _front(_mid) > 0: _hi = _mid
    else: _lo = _mid
LEAN_T = (_lo + _hi) / 2; COSL = 1 / _m.sqrt(1 + LEAN_T ** 2)
XW = lambda z: 42.0 - 8.05 * K_ / COSL + LEAN_T * (60.0 - z)          # granica zachodnia (x od z), boki biegna na wschod ku tylowi
XE = lambda z: 68.0 + 4.10 * K_ / COSL + LEAN_T * (96.0 - z)          # granica wschodnia
ZBW, ZBE = ZF - 89.11 * COSL * K_, ZF - 89.93 * COSL * K_           # tylne narozniki (bok * cos)
XBW, XBE = XW(ZBW), XE(ZBE)
ZB = lambda x: ZBW + (ZBE - ZBW) * (x - XBW) / (XBE - XBW)           # granica tylna (przedluzona na cala szerokosc: plot sasiadow)
FZL = 109.0                                                           # linia plotu frontowego (srodek wiersza 54)
ULICA_M, DROGA_M = 8.0, 6.0                                           # ulica przed plotem i droga za tylna brama (szerokosci przyjete)
INSIDE = lambda c, r: XW(2 * r + 1) < 2 * c + 1 < XE(2 * r + 1) and ZB(2 * c + 1) < 2 * r + 1 < ZF
_rows_back = [int((ZB(2 * c + 1)) // 2) for c in range(int(XBW // 2), int(XBE // 2) + 1)]
RB_MIN = min(_rows_back)                                              # najdalej wysuniety wiersz tylnego plotu
ZLO = RB_MIN - int(round(DROGA_M * K_ / 2)) - 1                       # pierwszy wiersz (mur graniczny) w starej ramce
ZHI = 55 + int(round(ULICA_M * K_ / 2)) + 1                           # za ostatnim wierszem (mur graniczny ulicy)
XLO = int(XW(FZL) // 2) - 4                                           # pas sasiada (3 pola) i mur graniczny
XHI = int(XE(ZBE) // 2) + 5
SZ, DX = -ZLO, -XLO
W_, H_ = XHI - XLO, ZHI - ZLO
_H, _D, _R = H, D, R
_sh = lambda r: (r[0] + SX, r[1], r[2] + SX, r[3])
H = lambda r, h: _H(_sh(r), h)
D = lambda r, h: _D(_sh(r), h)
R = lambda r, h0, h1, d: _R(_sh(r), h0, h1, d)
class _Row:
    def __init__(s_, r): s_.r = r
    def __getitem__(s_, x): return s_.r[x + DX]
    def __setitem__(s_, x, v): s_.r[x + DX] = v
class _Cv:
    def __init__(s_): s_.rows = [['#'] * W_ for _ in range(H_)]
    def __getitem__(s_, z): return _Row(s_.rows[z + SZ])
cv = _Cv()
INB = lambda x, z: XLO <= x < XHI and ZLO <= z < ZHI
def dig(x0, z0, x1, z1):                 # wspolrzedne domu (jak w projekcie), przesuniete o SX
    for z in range(z0, z1 + 1):
        for x in range(x0 + SX, x1 + SX + 1): cv[z][x] = '.'
def wall(x0, z0, x1, z1):
    for z in range(z0, z1 + 1):
        for x in range(x0 + SX, x1 + SX + 1): cv[z][x] = '#'
# obrys domu wg planow: 13 x 16 pol = 9,35 x 11,50 m (projekt 9,36 x 11,36; kolumny 7..19, wiersze 29..44); garaz i wejscie wystaja pod plyta do wiersza 47
FOOT = lambda x, z: (7 <= x - SX <= 19 and 29 <= z <= 44) or (12 <= x - SX <= 19 and 45 <= z <= 47) or (x - SX == 20 and 37 <= z <= 38)   # z wykuszem klatki na wschodzie
# tylna brama 4 m: od zachodniego naroznika tylko ok. 1 m zwyklego panelu, potem brama; naprzeciw niej garaz (budynek gospodarczy)
GC0 = int(_m.ceil((XBW + 0.5 * K_) / 2))                              # 6 pol (4,32 m), skrzydla 2 x 2,0 m; od naroznika ok. 0,5 m panelu
# budynek gospodarczy (garaz) 5,80 x 6,00 m: 3,10 m od granicy zachodniej, 5,00 m od tylnej; w grze wyrownany do pol 8 x 8 (5,76 x 5,76 m),
# sciany 0,29 m zajmuja pola obwodu, brama garazowa od polnocy (naprzeciw tylnej bramy), drzwi i okno od poludnia
SHW, SHD = 16.0, 16.0
SH_Z0 = 2.0 * round((ZB(2.0 * GC0 + 6.0) + 5.00 * K_) / 2.0)
SH_X0 = 2.0 * round((XW(SH_Z0) + 3.10 * K_ / COSL) / 2.0) - 2.0           # o pole (ok. 0,7 m) blizej zachodu - naprzeciw bramy
GCOLS = range(GC0, GC0 + 6)
GR = int(ZB(2 * GC0 + 6) // 2)                                        # wiersz tylnego plotu w miejscu bramy
def INS(c, r):
    """pole w obrebie dzialki (z plotem)"""
    if not (XW(2 * r + 1) < 2 * c + 1 < XE(2 * r + 1)) or r > 54: return False
    if c in GCOLS: return r >= GR
    return ZB(2 * c + 1) < 2 * r + 1
ROADC = lambda c, r: r < GR if c in GCOLS else 2 * r + 1 < ZB(2 * c + 1)
FRONT_GATE = {(13 + SX, 54), } | {(x + SX, 54) for x in range(14, 20)}   # furtka (pole 13) i brama 4 m (14-19)
BACK_GATE = {(c, GR) for c in GCOLS}
def _fb(c): return min((r for r in range(-90, 55) if INS(c, r)), default=None)
WKC = max(c for c in range(GC0 + 8, 120) if _fb(c) is not None and _fb(c + 1) == _fb(c) and all(INS(c + i, _fb(c) + j) for i in (-1, 0, 1) for j in (1, 2)))
WKR = _fb(WKC)                                                                # furtka w plocie tylnym przy narozniku pln.-wsch. (na wschod od tunelu)
BACK_GATE = BACK_GATE | {(WKC, WKR)}
FENCE = []
for _z in range(ZLO, ZHI):
    for _x in range(XLO, XHI):
        if _z in (ZLO, ZHI - 1) or _x in (XLO, XHI - 1): continue          # mur graniczny planszy
        if _z >= 55: cv[_z][_x] = '.'; continue                            # ulica
        if INS(_x, _z):
            if FOOT(_x, _z): continue
            cv[_z][_x] = '.'
            if (_x, _z) in FRONT_GATE or (_x, _z) in BACK_GATE: continue
            if any(not INS(_x + dx, _z + dz) for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1))): FENCE.append((_x, _z))
            continue
        cv[_z][_x] = '.'
        if ROADC(_x, _z): continue                                          # droga za tylna brama
        if _z == 54 or ROADC(_x, _z - 1): FENCE.append((_x, _z))            # ploty sasiadow (pas sasiada zamkniety)
_FS = set(FENCE)
_INT = {}
for _z in range(ZLO, 55):
    _cs = [c for c in range(XLO, XHI) if INS(c, _z) and (c, _z) not in _FS]
    if _cs: _INT[_z] = (_cs[0], _cs[-1])
XL = lambda z: _INT[z][0] if z in _INT else int(XW(2 * z + 1) // 2) + 1     # pierwsze i ostatnie wolne pole dzialki w wierszu
XR = lambda z: _INT[z][1] if z in _INT else int(XE(2 * z + 1) // 2) - 1

# wnetrze: jeden wielki pokoj, przegrody dzialowe sa dekoracjami (osobno na parterze i pietrze, nizej); tylko obwod to mur
dig(8, 30, 18, 43)
dig(11, 29, 12, 29); dig(15, 29, 15, 29)      # tylem: drzwi tarasowe salonu (parter, x 2,42-4,22) i dwa wyjscia z sypialni na balkony (pietro)
dig(7, 34, 7, 35)                                                # drzwi tarasowe salonu od zachodu (z 3,06-4,86)
dig(19, 37, 19, 38); dig(20, 37, 20, 37)                         # wykusz klatki (z 4,78-6,92): przedsionek pod spocznikiem, drzwi boczne i tarasowe w scianie wykusza (kol. 20)
dig(12, 44, 13, 44)                                              # front: wejscie (parter) i podwojne drzwi na balkon (pietro)
dig(12, 45, 13, 47)                                              # ganek pod plyta
dig(14, 44, 19, 47)                                              # garaz: pod plyta, sciany boczne to dekoracje (sa tylko do wysokosci plyty)
GAPS = [(13, 54, 13, 54, 'x', 'PF'), (14, 54, 19, 54, 'x', 'PW'),             # furtka (bez zmian) naprzeciw drzwi wejsciowych i brama 4 m tuz na prawo: skrzydlo zach. 2/3, wsch. 1/3
        (GC0 - SX, GR, GC0 + 5 - SX, GR, 'x', 'PN'), (WKC - SX, WKR, WKC - SX, WKR, 'x', 'PFN'),
        (int(SH_X0 // 2) + 2 - SX, int(SH_Z0 // 2), int(SH_X0 // 2) + 5 - SX, int(SH_Z0 // 2), 'x', 'S'),   # brama garazowa (segmentowa, jak w domu) naprzeciw tylnej bramy
        (int(SH_X0 // 2) + 7 - SX, int(SH_Z0 // 2) + 6, int(SH_X0 // 2) + 7 - SX, int(SH_Z0 // 2) + 6, 'z', 'D')]   # drzwi garazu w scianie wschodniej (blizej poludnia)   # tylna furtka jak frontowa, zamknieta na starcie                          # tylna brama panelowa 4 m (dwa rowne skrzydla), za nia droga i spawn Jasnych

def rects():
    """prostokaty wolnych pol (pasy w wierszach)"""
    out = []
    for z in range(ZLO, ZHI):
        x = XLO
        while x < XHI:
            if cv[z][x] == '.':
                x1 = x
                while x1 + 1 < XHI and cv[z][x1 + 1] == '.': x1 += 1
                out.append((x, z, x1, z))
                x = x1 + 1
            else: x += 1
    return out

# ---- wysokosci
lv = [
    H((7, 29, 19, 44), HF),                          # parter (razem z murami: od tego zalezy wysokosc murow)
    H((12, 45, 13, 46), HF), H((12, 47, 13, 47), 0.25),   # ganek pod plyta i schodek
    H((14, 40, 19, 48), 0.25), H((18, 39, 18, 39), 0.25),   # garaz o jeden schodek nizej (od wiersza 40 do podjazdu), drzwi z przedsionka
    H((8, 27, 16, 28), 0.25),                        # taras z tylu domu
    H((18, 37, 20, 38), 0.25),                       # przedsionek boczny pod spocznikiem na poziomie garazu (-0.38 w projekcie)
    H((21, 37, 21, 37), 0.25),                       # stopien przed drzwiami bocznymi
    H((6, 34, 6, 35), 0.25),
    R((14, 15, 16, 16), 0.0, 4.25, '-x'), R((12, 17, 13, 19), 0.0, 4.25, '-z'), D((6, 15, 13, 16), 4.25),   # domek zabaw: schody od wschodu, otwarta wieza (12-13), mostek (10-11), domek (6-8) z drzwiami w kol. 9                         # stopien przed drzwiami tarasowymi od zachodu
    # schody wg projektu: bieg 1 (13 stopni, ok. 3 m) na wschod w poludniowej polowie klatki (wiersz 38, kol. 14-17), prosty spocznik przy wykuszu
    # (kol. 18-19, nad przedsionkiem), bieg 2 (4 stopnie, ok. 1 m) na zachod w polnocnej polowie (wiersz 37, kol. 16-17), dalej podloga pietra
    R((14, 38, 17, 38), HF, LND, '+x'), R((16, 37, 17, 37), LND, DK, '-x'),
    D((8, 30, 18, 36), DK), D((8, 37, 13, 43), DK), D((14, 37, 15, 37), DK), D((18, 37, 19, 38), LND), D((20, 37, 20, 37), LND), D((14, 39, 18, 43), DK),   # pietro, z otworem nad biegiem 1 (kol. 14-17, wiersz 38)
    D((11, 29, 11, 29), DK), D((10, 27, 12, 28), DK),   # balkon sypialni zachodniej (nad drzwiami tarasowymi)
    D((15, 29, 15, 29), DK), D((14, 27, 16, 28), DK),   # balkon sypialni wschodniej
    D((21, 36, 22, 38), LND),                         # balkon przed oknem tarasowym spocznika (jak polnocne)
    D((12, 44, 13, 44), DK), D((12, 45, 18, 47), DK), D((15, 44, 18, 44), DK),   # plyta: daszek nad wejsciem, balkon sypialni i strop garazu
]
DOORS = [(7, 34, 7, 35, 'z', 'DT'), (11, 29, 12, 29, 'x', 'DT'), (20, 37, 20, 37, 'z', 'D'), (13, 44, 13, 44, 'x', 'D'),
         (14, 33, 14, 33, 'z', 'D'), (14, 42, 14, 42, 'z', 'D'), (12, 42, 12, 42, 'z', 'D'),
         (18, 39, 18, 39, 'x', 'D'), (18, 36, 18, 36, 'x', 'D'), (15, 47, 18, 47, 'x', 'S'),
         # pietro (U): 2/07 (drzwi w wierszu 35) i 2/08 (w wierszu 36, przy wyjsciu ze schodow) od korytarza, WC, lazienka, garderoba z sypialni, sypialnia 2/03; wyjscia na balkony
         (12, 35, 12, 35, 'x', 'U'), (15, 36, 15, 36, 'x', 'U'), (11, 36, 11, 36, 'z', 'U'), (11, 38, 11, 38, 'z', 'U'),
         (11, 43, 11, 43, 'z', 'U'), (13, 39, 13, 39, 'x', 'U'),
         (11, 29, 11, 29, 'x', 'UT'), (15, 29, 15, 29, 'x', 'UT'), (12, 44, 13, 44, 'x', 'UT'), (20, 37, 20, 37, 'z', 'UT'), (9, 15, 9, 16, 'z', 'U')] + GAPS
DOORS = [d[:5] + ((d[5] + 'HI') if d[5][0] not in 'GP' else d[5],) for d in DOORS]   # wysokie drzwi (skala domu); w domu nadproze grubosci muru (I)
WINDOWS = []                                         # trampolina jest dekoracja 'T' (stala, z kolizja), nie rozbijalna                             # trampolina z siatka (100 HP); okna elewacji sa tylko wizualne

# ---- przedmioty ('litera' = rodzaj z motywu, male = obrocony): (x, z, litera, obrot)
P = []
_OCC = set()
def _cellsof(x, z, k, t):
    w, d = {'I': (7, 3), 'L': (2, 2), 'A': (2, 1), 'B': (2, 1)}.get(k, (1, 1))
    if t: w, d = d, w
    return [(x + i, z + j) for i in range(w) for j in range(d)]
def putn(x, z, k, t=0):                           # wspolrzedne bezwzgledne (po przesunieciu); pola zajete/zablokowane pomija
    cs = _cellsof(x, z, k, t)
    if any(c in _OCC or c in NOPROP or not INB(*c) or cv[c[1]][c[0]] != '.' for c in cs): return False
    _OCC.update(cs); P.append((x, z, k, t)); return True
def put(x, z, k, t=0): return putn(x + SX, z, k, t)
def norect(x0, z0, x1, z1):                       # pola bez przedmiotow (layout bezwzgl., m): budynki, brama, palety
    for c in range(int(x0 // 2), int(x1 // 2) + 1):
        for r in range(int(z0 // 2), int(z1 // 2) + 1): NOPROP.add((c, r))
NOPROP = set()
POOLZ = 26.0                                                                  # basen: 0,5 m od wschodniego plotu (miedzy miskantami a plotem)
POOLX = XE(POOLZ) - 2.0 * K_ - 0.5 * K_ - 1.0 - 2.0 * K_                  # 2 m dalej na zachod od plotu (wg uzytkownika)
norect(POOLX - 2.1 * K_, POOLZ - 2.1 * K_, POOLX + 2.1 * K_, POOLZ + 2.1 * K_)
SP1, SP2 = (70.3, 105.6), (51.0, 106.2)                                       # swierki przy plocie frontowym (wsp. bezwzgl.)
norect(SP1[0] - 1.5, SP1[1] - 1.5, SP1[0] + 1.5, SP1[1] + 1.5); norect(SP2[0] - 2.0, SP2[1] - 2.0, SP2[0] + 2.0, SP2[1] + 2.5)
TRAMP = (23, 10)                                                              # trampolina z siatka: za domkiem zabaw (na polnoc od niego)
norect(2 * TRAMP[0] - 3.0, 2 * TRAMP[1] - 3.0, 2 * TRAMP[0] + 5.0, 2 * TRAMP[1] + 5.0)
# ---- tyl dzialki (wymiary realne): budynek gospodarczy, brama tylna z lampa, palety z kostka, betoniarka, konstrukcja PV
GX0, GX1 = 2.0 * GC0, 2.0 * (GC0 + 6)                                       # brama tylna (bezwzgl.)
GZ = 2.0 * GR + 1.0
# uklad tylu dzialki wg zdjec (wsp. bezwzgl. starej ramki): sciezka srodkiem dzialki (rownolegle do plotu wsch.), linia miskantow w polowie dlugosci,
# skrzynie z truskawkami, dwa domki na narzedzia, tunel foliowy z pomidorami przy plocie pln. (wschodnia czesc), duza sosna, palety kostki azurowej,
# betoniarka, dwa rzedy paneli PV, latarnia uliczna za brama
PATHX = lambda z: (XW(z) + XE(z)) / 2                                         # os sciezki
PATH_Z0, PATH_Z1 = GZ + 1.5, 15.0
TUN_X0, TUN_X1, TUN_Z0, TUN_Z1 = 128.4, 128.4 + 4.0 * K_, -125.6, -125.6 + 2.5 * K_   # tunel foliowy 4 x 2,5 m (furtka na wschod od niego widoczna)
PINE = (121.2, -122.0)
PAVS = ((119.6 - 2.0 * K_, -117.6), (123.2 - 2.0 * K_, -117.6))                # 2 m dalej na zachod
MIXP = (121.0 - 2.0 * K_, -110.5)
PVX, PVRZ = SH_X0 + SHW / 2, (SH_Z0 + SHD + 1.6 * K_, SH_Z0 + SHD + 3.4 * K_)   # PV przed garazem (od poludnia)
LAMP = (2.0 * GC0 - 6.0, 2.0 * GR + 1.0 - 4.2)                               # latarnia na drodze, na zachod od bramy
LINE_Z = -9.0                                                                 # linia miskantow: od plotu wsch. (z = -9) prostopadle do niego, do sciezki
BEDS = [(PATHX(_z) + _dx, _z) for _z in (-30.0, -35.0, -40.0, -45.0) for _dx in (7.2, 16.7)]
SHEDS = [(PATHX(-60.0) + _dx, -60.0) for _dx in (8.0, 15.2)]
HEAP = (PATHX(-50.0) + 11.5, -50.5)                                          # kopiec miskantow obok sciezki
RPINE = (PATHX(-24.0) - 6.0, -24.0)                                          # mala sosna na srodku, przy linii miskantow i skrzyniach
norect(SH_X0 - 1, SH_Z0 - 4, SH_X0 + SHW + 1, SH_Z0 + SHD + 4)               # garaz z wjazdem i wejsciem
norect(GX0 - 1, GZ - 1, GX1 + 1, GZ + 3.0 * K_)                              # przejazd za brama
norect(TUN_X0 - 1.5, TUN_Z0 - 1.5, 2.0 * WKC + 3.0, TUN_Z1 + 1.5)            # tunel i dojscie od furtki (bez miskantow)
norect(PINE[0] - 2.5, PINE[1] - 2.5, PINE[0] + 2.5, PINE[1] + 2.5)
norect(117.0 - 2.0 * K_, -120.0, 125.8 - 2.0 * K_, -115.5); norect(MIXP[0] - 2.5, MIXP[1] - 2.5, MIXP[0] + 2.5, MIXP[1] + 2.5)
norect(PVX - 6.5, PVRZ[0] - 3.0, PVX + 6.5, PVRZ[1] + 3.0)
for _bx, _bz in BEDS: norect(_bx - 4.6, _bz - 2.5, _bx + 4.6, _bz + 2.5)
for _sx, _sz in SHEDS: norect(_sx - 3.8, _sz - 4.5, _sx + 3.8, _sz + 4.5)
# altana ogrodowa 3 x 5 m (dluzsza krawedz wschod-zachod), 3 m od plotu zachodniego, na wysokosci linii miskantow (jej przedluzenie na zachod)
ALT_W, ALT_D = 5.0 * K_, 3.0 * K_                                             # 3 x 5 m (wg uzytkownika: przejscie miedzy altana a sosna)
def _alt_z(x): return LINE_Z - LEAN_T * (XE(LINE_Z) - 1.0 - x)          # linia miskantow biegnie od plotu wsch. lekko skosem (jak boki dzialki)
_az = LINE_Z
for _i in range(6):
    ALT_X0 = XW(_az) + 3.0 * K_; _az = _alt_z(ALT_X0 + ALT_W / 2)
_az += 3.0 * K_                                                               # 3 m na poludnie od linii miskantow (wg uzytkownika)
ALT_X0 = XW(_az) + 3.5 * K_; ALT_C = (ALT_X0 + ALT_W / 2, _az)                  # 3,5 m od plotu: przejscia z obu stron (od plotu i od sosny) po ok. 2,2 m
norect(XW(ALT_C[1]) - 2.0, ALT_C[1] - ALT_D / 2 - 2.5 * K_, ALT_X0 + ALT_W + 3.0, ALT_C[1] + ALT_D / 2 + 2.5 * K_)   # bez miskantow przy plocie obok altany (przejscie)
norect(HEAP[0] - 3.5, HEAP[1] - 3.0, HEAP[0] + 3.5, HEAP[1] + 3.0); norect(RPINE[0] - 3.0, RPINE[1] - 3.0, RPINE[0] + 3.0, RPINE[1] + 3.0)
# polna sciezka (bez trawy) wg szkicu: od Vectry przez pergole, prosto na polnoc miedzy placem zabaw a basenem, miedzy mala sosna a koncem
# linii miskantow, dalej prosto wzdluz skrzyn, za linia domkow narzedziowych lagodnym lukiem do tylnej furtki (pln.-wsch.)
FIELD_PTS = [(78.5, 62.8), (75.0, 62.6), (71.5, 60.5), (71.6, 56.0), (74.5, 42.0), (78.8, 26.0), (82.0, 6.0), (85.6, -22.0),
             (PATHX(-45.0), -45.0), (PATHX(-64.0), -66.0), (108.0, -84.0), (126.0, -101.0), (142.0, -113.0), (149.0, -119.5), (2.0 * WKC + 1.0, -124.6)]
def _crs(pts, step=0.8):
    """gladka krzywa (Catmull-Rom) przez punkty, probki co ok. step"""
    out = []
    P = [pts[0]] + pts + [pts[-1]]
    for i in range(1, len(P) - 2):
        p0, p1, p2, p3 = P[i - 1], P[i], P[i + 1], P[i + 2]
        n = max(2, int(math.hypot(p2[0] - p1[0], p2[1] - p1[1]) / step))
        for k in range(n):
            t = k / n; t2, t3 = t * t, t * t * t
            out.append(tuple(0.5 * ((2 * p1[j]) + (-p0[j] + p2[j]) * t + (2 * p0[j] - 5 * p1[j] + 4 * p2[j] - p3[j]) * t2 + (-p0[j] + 3 * p1[j] - 3 * p2[j] + p3[j]) * t3) for j in (0, 1)))
    out.append(pts[-1])
    return out
FIELD = _crs(FIELD_PTS)
CARX, CARZ = 38, 31                                                          # pola 38-40 x 31-37 (tuz za linia sciany polnocnej)
assert putn(CARX, CARZ, 'I', 1), 'Vectra nie stoi'                           # auto przed sciezka: sciezka zaczyna sie przy nim (2.14.26-29 zgubila auto)
for _fx, _fz in FIELD: norect(_fx - 1.8, _fz - 1.8, _fx + 1.8, _fz + 1.8)          # sciezka bez przedmiotow
# ogrodzenie: pola K (kolizja) na granicach dzialki i plotach sasiadow; panele 2,5 m rysuja dekoracje 'F' (nizej)
for _c, _r in FENCE: _OCC.add((_c, _r)); P.append((_c, _r, 'K', 0))          # zawsze (takze przy bramie, mimo NOPROP)
# przejscie po prawej stronie domu: zarosniete miskantami przy plocie, czarna Vectra (4,8 x 1,8 m) przy plocie z miskantow, przodem na polnoc
for z in range(24, 47):
    for x in range(40, XR(z) + 1): putn(x, z, 'S')
# ogrod: basen z pojemnikiem, domek na palach, huśtawka, stol piknikowy
putn(int(POOLX // 2) - 1, int(POOLZ // 2) - 1, 'L'); putn(int((POOLX - 2.0 * K_) // 2) - 1, int(POOLZ // 2) - 3, 'Y'); put(7, 17, 'A'); put(8, 19, 'B')
put(3, 18, 'H'); put(21, 17, 'H'); put(25, 3, 'H'); put(9, 6, 'H'); put(14, 2, 'H'); put(19, 2, 'H')
for _hz in range(RB_MIN + 8, -2, 9):                                         # drzewa w glebi dzialki
    putn(XL(_hz) + 3, _hz, 'H')
    putn(XR(_hz) - (4 if abs(2 * (_hz + 4) + 1 - LINE_Z) < 6 else 3), _hz + 4, 'H')   # sosna przy linii miskantow: o pole dalej od plotu (przejscie wzdluz plotu)
LPINE = next(((2 * q[0] + 1.0, 2 * q[1] + 1.0) for q in P if q[2] == 'H' and abs(2 * q[1] + 1 - LINE_Z) < 6), None)
# miskanty wzdluz plotow (zachod, wschod, tyl), hortensje przy domu, krzewy
for z in range(26, 52, 3): putn(XL(z) + 1, z, 'S')
_u, _nl = 0.0, math.hypot(1.0, LEAN_T)                                        # linia miskantow prostopadle do plotu wsch., od plotu do sciezki (konczy sie 1,2 m przed nia)
LWALL = []                                                                    # linia miskantow jako gesta sciana (jak plot z miskantow przy Vectrze, wg uzytkownika 10.12);
_lx0 = LPINE[0] + 0.5 if LPINE else XE(LINE_Z) - 2.0 * K_                    # przy plocie wsch. przejscie: sciana zaczyna sie za sosna, miedzy sosna a plotem wolne
while True:
    _lx, _lz = XE(LINE_Z) - 1.0 - _u / _nl, LINE_Z - LEAN_T * _u / _nl
    if _lx < PATHX(_lz) + 1.2 * K_: break
    if _lx <= _lx0: LWALL.append((_lx, _lz)); norect(_lx - 1.0, _lz - 1.0, _lx + 1.0, _lz + 1.0)
    _u += 0.5
norect(_lx0, LINE_Z - 3.0, XE(LINE_Z) + 1.0, LINE_Z + 4.0)                     # przejscie przy plocie bez kep
for z in range(RB_MIN + 4, 24, 2):
    putn(XL(z), z, 'S')
    if z > -4: putn(XR(z), z, 'S')                                            # przy plocie wsch. za linia miskantow - bez miskantow (wg uzytkownika)
for x in range(XLO, XHI, 2):                                                 # wzdluz tylnego plotu
    _r = min((r for r in range(ZLO, 55) if (x, r) in _FS and INS(x, r)), default=None)
    if _r is not None and x not in GCOLS and XL(_r + 1) + 2 <= x <= XR(_r + 1) - 2: putn(x, _r + 1, 'S')
for x in (-8, -4, 0, 4, 8, 12): put(x, 53, 'S')
# zachodnia czesc ogrodu: miskanty (trawy) z dwiema sciezkami - przy samym domu (x 19-20) i srodkowa (rownolegla do plotu),
# obie prowadza na tyl w okolice domku zabaw (bombsite B)
for _z in range(17, 51):                 # linia traw od domku zabaw az do frontu; przejscie w poprzek na wysokosci sciany polnocnej domu (wiersz 30)
    for _x in range(XL(_z), 19):
        if _x in (XL(_z) + 5, XL(_z) + 6): continue
        if _z == 29 and _x > XL(_z) + 6: continue
        if _x in (17, 18) and _z in (20, 21): continue             # stol piknikowy
        if _x == 18 and 29 <= _z <= 44: continue                   # pod daszkiem zachodnim (slupy w tej kolumnie) bez traw
        putn(_x, _z, 'S')
put(8, 46, 'U'); put(12, 50, 'G'); put(10, 50, 'G'); put(16, 50, 'G'); put(7, 48, 'H')
# salon i kuchnia

# ---- dekoracje bez siatki (m): dach, kominy, meble pietra, detale elewacji
DECO = []
def box(x, z, w, d, y, h, col, fl=0):
    DECO.append(('B', x + SXM, y, z, w, h, d, col, fl, (0, 0, 0)))
def human_scale(i0):
    """wyposazenie zapisane w wysokosciach czlowieka -> w pionie skala domu (S_V), od podlogi, na ktorej stoi;
    to, co wisi od sufitu parteru, nadal konczy sie na suficie"""
    for i in range(i0, len(DECO)):
        e = list(DECO[i])
        k, y, h = e[0], e[2], e[5]
        if k not in 'BCO' or (k != 'O' and h >= 6.0): continue
        bot = y - h if k == 'O' else y
        hx, hz = e[1] - SXM, e[3]
        if bot >= DK - 0.05: base, ceil = DK, None
        elif 34.0 <= hx <= 42.0 and 74.0 <= hz <= 78.0 and bot >= LND - 0.05: base, ceil = LND, None
        elif bot < HF - 0.1: base, ceil = (0.25 if bot >= 0.2 else 0.0), DK
        else: base, ceil = HF, DK
        top = y + h
        if k == 'O': e[2] = base + (y - base) * S_V; e[4], e[5], e[6] = e[4] * S_V, h * S_V, e[6] * S_V   # elipsoida zachowuje proporcje (kokardy, rybki)
        else:
            e[2] = base + (y - base) * S_V
            e[5] = (ceil - e[2]) if (ceil and top >= ceil - 0.05) else h * S_V
        DECO[i] = tuple(e)
def shift(i0, dx, dz):                                    # przesun dekoracje od indeksu i0 (meble przy murach)
    for i in range(i0, len(DECO)):
        e = list(DECO[i]); e[1] += dx; e[3] += dz; DECO[i] = tuple(e)
def cyl(x, z, r, y, h, col):
    DECO.append(('C', x + SXM, y, z, r, h, r, col, 0, (0, 0, 0)))
def ball(x, y, z, r, col):
    DECO.append(('O', x + SXM, y, z, r, r, r, col, 0, (0, 0, 0)))
ROOFC = (40, 33, 30)                                 # dach: kolor Tobago - czarno-brazowy, bardzo bliski czarnemu
def gable(x, z, w, d, y, h, along_x=0, col=ROOFC):
    DECO.append(('G', x + SXM, y, z, w, h, d, col, 2 if along_x else 0, (246, 242, 234)))
C2 = lambda c: c * 2.0
def vscale(i0, f):
    """dekoracje od indeksu i0 (ogrod, zapisane w metrach czlowieka): wysokosci razy f (od gruntu)"""
    for i in range(i0, len(DECO)):
        e = DECO[i]; DECO[i] = (e[0], e[1], e[2] * f, e[3], e[4], e[5] * f) + tuple(e[6:])
def scale_about(i0, ax, az, f):
    """dekoracje od i0: cale w skali f wokol punktu (ax, az) na gruncie (wsp. bezwzgl.)"""
    for i in range(i0, len(DECO)):
        e = DECO[i]; DECO[i] = (e[0], ax + (e[1] - ax) * f, e[2] * f, az + (e[3] - az) * f, e[4] * f, e[5] * f, e[6] * f) + tuple(e[7:])
# poddasze wg projektu: sciana kolankowa (okap +3,65 przy podlodze +3,15) i kalenica +8,43 - w pionie skala ok. 1,08 jak parter
EAVE = YR(3.65)                                # okap (+3,65), sciana kolankowa ok. 1,4 m nad podloga pietra
KNEE = EAVE - DK
RISE = YR(8.43) - EAVE                         # od okapu do kalenicy (+8,43)
HU = 13.2                                      # pol rozpietosci dachu (x 13,8 - 40,2)
RU = lambda x: EAVE - 0.22 + (HU - min(HU, abs(x - 27.0))) * RISE / HU     # spod polaci nad x (wsp. domu)
TOWER = YR(6.03)                               # plaski dach wykusza klatki (+6,03)
UNDER_ROOF = lambda x0, x1, z0, z1: x0 >= 13.7 and x1 <= 40.3 and z0 >= 57.7 and z1 <= 90.3
def roof_pieces(u0, u1, ybot, ytop, face):
    """kawalki muru pod dachem: lica W/E koncza sie na okapie, szczyty N/S schodkami co 0,5 m tuz pod polacia"""
    if face in 'WE': return [(u0, u1, min(ytop, EAVE + 0.15))]
    out, u = [], u0
    while u < u1 - 1e-6:
        v = min(u1, u + 0.2)                                   # krok 0,2 m: przy spadku ok. 45 st. schodek miesci sie w grubosci polaci (0,22)
        out.append((u, v, min(ytop, max(RU(u), RU(v)))))
        u = v
    return out
# dach dwuspadowy z kalenica polnoc-poludnie nad calym domem (x 14-40, z 60-90), maly kominy
# dach w trzech odcinkach: nad wykuszem klatki (z 72,7-78) polac wschodnia ucieta od x 36 - wykusz przebija dach
DECO.append(('G', 27.0 + SXM, EAVE, (57.8 + 72.7) / 2, 26.4, RISE, 72.7 - 57.8, ROOFC, 16, (246, 242, 234)))
DECO.append(('G', 27.0 + SXM, EAVE, (72.7 + 78.0) / 2, 26.4, RISE, 78.0 - 72.7, ROOFC, 8 | 16 | 32, (42, 242, 234)))
DECO.append(('G', 27.0 + SXM, EAVE, (78.0 + 90.2) / 2, 26.4, RISE, 90.2 - 78.0, ROOFC, 8, (246, 242, 234)))
# daszek zachodni wg projektu: przedluzenie dachu nad pasem wzdluz sciany zachodniej (ok. 2 m od muru, okap +2,81) na dwoch murowanych slupach
# polac jednospadowa ('G' z ucieta polacia wschodnia: 32 + dlugosc ciecia w c[3] * 0,1 m), schowana pod okapem glownego dachu
_LT_X, _LT_Y, _LT_HU = 14.0, YR(3.18), 4.5                             # przy murze +3,18, okap +2,81 (elewacje, model rzeczywisty); pol "rozpietosci" bez okapu 1,3
_LT_LOW = YR(2.81) + 1.3 * (_LT_Y - YR(2.81)) / (_LT_HU + 1.3)         # wysokosc na krawedzi bez okapu
DECO.append(('G', _LT_X + SXM, _LT_LOW, 74.0, 2 * _LT_HU, _LT_Y - _LT_LOW, 32.4, ROOFC, 8 | 16 | 32, (int(_LT_HU / S_V * 10) + 1, 236, 230)))
_LT_BY = _LT_Y - (_LT_Y - _LT_LOW) / _LT_HU * (_LT_X - 9.6) - 0.3       # spod polaci nad belka
box(9.6, 74.0, 0.6, 32.4, _LT_BY - 0.6, 0.6, (62, 64, 70))              # belka pod okapem daszka (antracyt jak obrobki)
box(11.8, 58.0, 4.4, 0.35, _LT_BY + 0.3, 0.3, (62, 64, 70)); box(11.8, 90.0, 4.4, 0.35, _LT_BY + 0.6, 0.3, (62, 64, 70))   # belki od muru do slupow
for _pz in (58.6, 89.4):                                               # murowane slupy (szara cegla) na rogach daszka, z kolizja
    box(9.6, _pz, 1.05, 1.05, 0.0, _LT_BY - 0.6, (172, 172, 176), 1)
    for _k in range(1, int((_LT_BY - 0.6) / 0.5)): box(9.6, _pz, 1.07, 1.07, _k * 0.5, 0.04, (132, 132, 138))   # spoiny
    box(9.6, _pz, 1.25, 1.25, _LT_BY - 0.75, 0.15, (150, 150, 156))
box(29.0, 72.0, 2.8, 2.8, RU(30.4), EAVE + RISE + 1.2 - RU(30.4), (112, 110, 108)); box(29.0, 72.0, 3.3, 3.3, EAVE + RISE + 1.2, 0.35, (60, 58, 60))   # komin wschodni (projekt: x 4,8-5,4 m, z 3,8-4,8 m)
box(23.5, 76.0, 2.4, 2.4, RU(22.3), EAVE + RISE + 1.0 - RU(22.3), (236, 234, 228)); box(23.5, 76.0, 2.9, 2.9, EAVE + RISE + 1.0, 0.35, (60, 58, 60))   # komin zachodni, tynkowany (projekt: x 2,8-3,4 m, z ok. 7-8 m)
# ---- elewacje: biala elewacja z antracytowym cokolem (nakladki bez kolizji, przylegle do murow), okna, drzwi, brama, panele PV
def _cells(r): return [(x, z) for z in range(r[1], r[3] + 1) for x in range(r[0], r[2] + 1)]
_hv = {}
for _op in lv:
    if _op[0] == 'H':
        for c in _cells(_op[1]): _hv.setdefault(c, [0, 0, 0, 0])[:3] = [int(round(_op[2] / 0.25)), 0, 0]
    elif _op[0] == 'D':
        for c in _cells(_op[1]): _hv.setdefault(c, [0, 0, 0, 0])[3] = int(round(_op[2] / 0.25))
    else:
        _, r, h0, h1, d = _op
        along = 0 if d in ('+x', '-x') else 1
        n = r[along + 2] - r[along] + 1
        u0, u1 = int(round(h0 / 0.25)), int(round(h1 / 0.25))
        for c in _cells(r):
            i = (c[0] if along == 0 else c[1]) - r[along]
            if d in ('-x', '-z'): i = n - 1 - i
            a_, b_ = u0 + (u1 - u0) * i // n, u0 + (u1 - u0) * (i + 1) // n
            _hv.setdefault(c, [0, 0, 0, 0])[:3] = [min(a_, b_), 1 if u1 > u0 else 2, abs(b_ - a_)]
def wall_top(x, z):
    """wysokosc muru w polu (jak w buildMap): klasyczne 6,8 m plus najwyzsza podloga/pomost w sasiedztwie 3x3"""
    base = 0.0
    for dz in (-1, 0, 1):
        for dx in (-1, 0, 1):
            cx, cz = x + dx, z + dz
            if not INB(cx, cz) or cv[cz][cx] == '#': continue
            h, rp, rs, dk = _hv.get((cx, cz), [0, 0, 0, 0])
            t = (h + (rs if rp else 0)) * 0.25
            base = max(base, t, dk * 0.25)
    return 6.8 + base
PLASTER, PLINTH, FRAME, GLASS = (246, 246, 244), (26, 26, 28), (52, 56, 62), (112, 158, 190)   # elewacja biala, cokol czarny
def lbox(face, plane, u, v0, dv, du, y, dy, col, fl=0):
    """pudelko przy scianie: face S/N/E/W (strona swiata, na ktora patrzy elewacja), plane - plaszczyzna sciany (m),
    u - srodek wzdluz sciany, v0 - odsuniecie od sciany, dv - grubosc, du - szerokosc, y - dol, dy - wysokosc"""
    o = v0 + dv / 2
    if face == 'S': box(u, plane + o, du, dv, y, dy, col, fl)
    elif face == 'N': box(u, plane - o, du, dv, y, dy, col, fl)
    elif face == 'E': box(plane + o, u, dv, du, y, dy, col, fl)
    else: box(plane - o, u, dv, du, y, dy, col, fl)
def window(face, plane, u, y0, w, h, panes=2, sill=True):
    t = 0.14
    lbox(face, plane, u, 0.06, 0.04, w, y0, h, GLASS)
    lbox(face, plane, u - w / 2 - t / 2, 0.06, 0.16, t, y0 - t, h + 2 * t, FRAME); lbox(face, plane, u + w / 2 + t / 2, 0.06, 0.16, t, y0 - t, h + 2 * t, FRAME)
    lbox(face, plane, u, 0.06, 0.16, w, y0 - t, t, FRAME); lbox(face, plane, u, 0.06, 0.16, w, y0 + h, t, FRAME)
    for k in range(1, panes): lbox(face, plane, u - w / 2 + w * k / panes, 0.06, 0.14, 0.10, y0, h, FRAME)
    if sill: lbox(face, plane, u, 0.06, 0.34, w + 0.7, y0 - t - 0.12, 0.12, (238, 236, 230))
# prawdziwe okno: pole muru w otworze staje sie wolne, pod parapetem i nad nadprozem pelny mur (tynk), z boku otworu murek,
# szyba przezroczysta (flaga 4, rysowana osobno) przy licu zewnetrznym, ramy z obu stron i parapet wewnetrzny - okno widac z pokoju
WIN_DONE = set()
WIN_CELLS = {}                                             # pola murow z oknami: wysokosc stropu nad nimi
def cell_deck(x, z):
    """strop/podloga pietra nad polem muru (x bezwzgl.): z sasiada we wnetrzu (najpierw 4 kierunki, potem po skosie)"""
    for ring in (((1, 0), (-1, 0), (0, 1), (0, -1)), ((1, 1), (1, -1), (-1, 1), (-1, -1))):
        best = 0.0
        for dx, dz in ring:
            nx, nz = x + dx, z + dz
            if FOOT(nx, nz) and cv[nz][nx] == '.': best = max(best, _hv.get((nx, nz), [0, 0, 0, 0])[3] * 0.25)
        if best > 0: return best
    return 0.0
OPP = {'W': 'E', 'E': 'W', 'N': 'S', 'S': 'N'}
def hole_window(face, plane, a, b, y0, y1, panes=2):
    TOP = 99.0                                                  # do okapu (W/E) albo pod polac (szczyty N/S)
    if face in 'WE':
        line = int(plane // 2) if face == 'W' else int(plane // 2) - 1
    else:
        line = int(plane // 2) if face == 'N' else int(plane // 2) - 1
    sgn = 1.0 if face in 'WN' else -1.0                       # kierunek do wnetrza
    inner = plane + sgn * WT                                   # lico wewnetrzne muru (mur WT, reszta pola to wnetrze)
    mid = plane + sgn * WT / 2
    def fill(u0, u1, yb, yt, dk=0.0):
        if u1 - u0 < 0.02 or yt - yb < 0.02: return
        if yt >= TOP - 0.01 and (UNDER_ROOF(plane, plane, u0, u1) if face in 'WE' else UNDER_ROOF(u0, u1, plane, plane)):
            for a_, b_, t_ in roof_pieces(u0, u1, yb, yt, face):
                if t_ > yb + 0.02: fill(a_, b_, yb, t_ - 0.001, dk)
            return
        if yb < dk - 0.05 < yt - 0.05: fill(u0, u1, yb, dk); fill(u0, u1, dk, yt); return     # osobno ponizej i powyzej stropu: blokuje oba poziomy
        if face in 'WE': box(mid, (u0 + u1) / 2, WT, u1 - u0, yb, yt - yb, PLC, 1)
        else: box((u0 + u1) / 2, mid, u1 - u0, WT, yb, yt - yb, PLC, 1)
    for c in range(int(a // 2), int((b - 1e-6) // 2) + 1):
        cx, cz = (line, c) if face in 'WE' else (c, line)
        cv[cz][cx + SX] = '.'
        c0, c1 = c * 2.0, c * 2.0 + 2.0
        dk = cell_deck(cx + SX, cz)
        WIN_CELLS[(cx + SX, cz)] = dk
        if (cx, cz, face) not in WIN_DONE:
            fill(c0, c1, 0.0, y0, dk); fill(c0, c1, y1, TOP, dk)
            if face in 'WE': lbox(face, plane, (c0 + c1) / 2, 0.0, 0.12, 2.0, 0.0, min(0.9, y0), PLINTH)
            else: lbox(face, plane, (c0 + c1) / 2, 0.0, 0.12, 2.0, 0.0, min(0.9, y0), PLINTH)
        WIN_DONE.add((cx, cz, face))
        fill(c0, max(c0, min(c1, a)), y0, y1, dk); fill(min(c1, max(c0, b)), c1, y0, y1, dk)
    gp = plane + sgn * 0.12                                   # szyba tuz za licem zewnetrznym
    if face in 'WE': box(gp, (a + b) / 2, 0.06, b - a, y0, y1 - y0, GLASS, 4)      # szyba: rozbijalna (25 HP), kolizje daje pudelko celu w grze
    else: box((a + b) / 2, gp, b - a, 0.06, y0, y1 - y0, GLASS, 4)
    t, w, u = 0.12, b - a, (a + b) / 2
    for f_, pl in ((face, plane), (OPP[face], inner)):
        lbox(f_, pl, a + t / 2, 0.0, 0.12, t, y0, y1 - y0, FRAME); lbox(f_, pl, b - t / 2, 0.0, 0.12, t, y0, y1 - y0, FRAME)
        lbox(f_, pl, u, 0.0, 0.12, w, y0, t, FRAME); lbox(f_, pl, u, 0.0, 0.12, w, y1 - t, t, FRAME)
        for k in range(1, panes): lbox(f_, pl, a + w * k / panes, 0.0, 0.1, 0.1, y0, y1 - y0, FRAME)
    lbox(OPP[face], inner, u, 0.0, 0.3, w + 0.3, y0 - 0.08, 0.08, (238, 236, 230))     # parapet wewnetrzny
def doorframe(face, plane, u, y, h, w=2.2):
    lbox(face, plane, u - w / 2, 0.0, 0.2, 0.2, y, h + 0.2, FRAME); lbox(face, plane, u + w / 2, 0.0, 0.2, 0.2, y, h + 0.2, FRAME)
    lbox(face, plane, u, 0.0, 0.2, w + 0.2, y + h, 0.2, FRAME)
# ---- przegrody dzialowe wg planow (dekoracje z kolizja; osobno parter i pietro, bo uklady sie roznia). Wsp. w polach domu; grubosc 1,2 m.
T_, PLC = 1.2, (238, 236, 230)
TB = 0.9                                                   # sciana na linii miedzy polami: nie blokuje zadnego z nich (naloz < 0.5)
def _runs(cells):
    out = []
    for c in sorted(cells):
        if out and out[-1][1] == c - 1: out[-1][1] = c
        else: out.append([c, c])
    return out
def ptn(axis, fixed, a, b, skip, y, h, col=PLC):
    """przegroda: axis 'x' w wierszu `fixed` od kolumny a do b, axis 'z' w kolumnie `fixed` od wiersza a do b; skip - pola z drzwiami"""
    for u0, u1 in _runs([c for c in range(a, b + 1) if c not in skip]):
        if axis == 'x': box((u0 + u1 + 1) * 1.0, fixed * 2 + 1.0, (u1 - u0 + 1) * 2.0, T_, y, h, col, 1)
        else: box(fixed * 2 + 1.0, (u0 + u1 + 1) * 1.0, T_, (u1 - u0 + 1) * 2.0, y, h, col, 1)
PG = lambda axis, fixed, a, b, skip=(): ptn(axis, fixed, a, b, skip, HF, DK - HF)           # parter: od podlogi do stropu
PU = lambda axis, fixed, a, b, skip=(): ptn(axis, fixed, a, b, skip, DK, 30.0)              # pietro: od podlogi pod polac (przyciete w knee_and_caps)
# parter wg planu (wiersze wg osi: F=29/30, E ok. 34, D=36/37, C=39, B=44): salon z jadalnia i aneksem kuchennym (8-13 x 30-39),
# gabinet 1/07 (15-18 x 30-33, drzwi z salonu w 14,33), kotlownia 1/08 (15-18 x 35-36, drzwi z przedsionka), klatka (14-17 x 37-38),
# przedsionek pod spocznikiem (18-19 x 37-38: drzwi do garazu, do kotlowni i boczne), garaz (15-19 x 40-47), wiatrolap i komunikacja (13 x 40-43)
PG('z', 14, 30, 37, (33,)); PG('x', 34, 15, 18); PG('x', 40, 8, 13, (13,)); PG('x', 39, 14, 18, (18,)); PG('z', 14, 40, 43, (42,)); PG('z', 12, 41, 43, (42,))
box(33.0, 73.8, 6.0, 0.4, HF, DK - HF, PLC, 1); box(35.8, 73.5, 0.4, 1.0, HF, DK - HF, PLC, 1)   # kotlownia od strony schodow, drzwi do przedsionka w polu 18,36 (nadproze nie wchodzi na spocznik)
box(31.0, 75.0, 2.0, 2.0, HF, DK - HF, PLC, 1)                 # schowek pod biegiem 2 (pelny, kolizja: nikt tam nie wchodzi)
# garaz: sciany boczne pod plyta (tylko do jej wysokosci), wiersze 44-47
box(29.0, 92.0, T_, 8.0, 0.25, DK - 0.25, PLC, 1); box(40 - WT / 2, 92.0, WT, 8.0, 0.25, DK - 0.25, PLC, 1)
box(29.8, 95.0, 0.42, 2.0, 0.25, DK - 0.25, PLC, 1); box(38.35, 95.0, 0.72, 2.0, 0.25, DK - 0.25, PLC, 1)   # wegary bramy garazowej: domkniecie szczelin miedzy brama a scianami
# pietro wg planu: 2/07 (8-12 x 30-34) i 2/08 (14-18 x 30-35), korytarz 2/02 (12-13 x 36-38), WC 2/06 (8-10 x 36-37), lazienka 2/05 (8-10 x 38-41),
# garderoba 2/04 (8-10 x 42-43, wejscie z sypialni), sypialnia 2/03 (12-18 x 40-43), otwor schodow (14-17 x 38) z polscianka
PU('z', 13, 30, 35); PU('x', 35, 8, 12, (12,)); PU('x', 36, 13, 18, (15,)); PU('z', 11, 36, 43, (36, 38, 43)); PU('x', 39, 12, 18, (13,))
box(19.3, 75.4, 6.6, 0.4, DK, 6.8, PLC, 1); box(19.3, 84.0, 6.6, TB, DK, 6.8, PLC, 1)            # WC (z 4,32-5,65) / lazienka / garderoba
box(34.0, 90 - WT / 2, 12.0, WT, DK, 6.8, PLC, 1); box(40 - WT / 2, 88.35, WT, 0.7, DK, EAVE + 0.15 - DK, PLC, 1)   # sciana frontu sypialni nad garazem (kolumny 14-19, wiersz 44) i domkniecie naroznika pld.-wsch. pietra
# zaslepki parteru w polach otwartych na pietrze (wyjscie na balkon 2/08 od polnocy i podwojne drzwi frontu): pelny kawalek sciany do stropu parteru
for _cx, _cz, _o in ((15, 29, 1), (12, 44, -1)): box(_cx * 2 + 1.0, _cz * 2 + 1.0 + _o * (WT / 2 - 1.0), 2.0, WT, HF, DK - HF, PLC, 1)
ARCH = (246, 244, 240)
# pergola (bialy luk z kratownica) na linii sciany polnocnej domu, miedzy sciana a autem; obok fotel rattanowy i plot z miskantow do plotu dzialki
_i0 = len(DECO)
PZ = 58.3
PX0, PX1 = 40.9, 46.0                                                            # pergola wieksza: przejscie ok. 1,75 m, wys. ok. 2,45 m (w m czlowieka x 2,1)
for _ax in (PX0, PX1):
    box(_ax, PZ, 0.16, 0.16, 0.0, 2.9, ARCH); box(_ax, PZ + 0.5, 0.16, 0.16, 0.0, 2.9, ARCH)
    box(_ax, PZ + 0.25, 0.05, 0.6, 0.3, 2.5, ARCH)
    for _k in range(7): box(_ax, PZ + 0.25, 0.07, 0.6, 0.4 + _k * 0.36, 0.05, ARCH)
    for _k in range(3): box(_ax, PZ + 0.07 + _k * 0.18, 0.06, 0.05, 0.3, 2.5, ARCH)
for _dz in (0.0, 0.5): box((PX0 + PX1) / 2, PZ + _dz, PX1 - PX0 + 0.6, 0.12, 2.9, 0.14, ARCH)
for _k in range(9): box(PX0 + _k * (PX1 - PX0) / 8, PZ + 0.25, 0.07, 0.8, 3.04, 0.07, ARCH)
box((PX0 + PX1) / 2, PZ + 0.25, 0.5, 0.3, 2.72, 0.18, (58, 60, 64)); box((PX0 + PX1) / 2, PZ + 0.1, 0.4, 0.05, 2.62, 0.12, (230, 228, 210))   # lampa na belce
vscale(_i0, 2.3)                                                                 # pergola: realne ok. 2,4 m
# fotel rattanowy (czarna plecionka): od strony ogrodu, przy narozniku domu, z boku przejscia (nie blokuje pergoli)
_i0 = len(DECO)
FZ = 56.6
for _lx in (40.8, 41.4):
    for _lz in (FZ - 0.3, FZ + 0.3): box(_lx, _lz, 0.04, 0.04, 0.0, 0.42, (24, 24, 26))
box(41.1, FZ, 0.85, 0.75, 0.38, 0.08, (30, 30, 34)); box(40.7, FZ, 0.1, 0.8, 0.45, 0.55, (30, 30, 34))
for _k in range(4): box(40.66, FZ, 0.03, 0.8, 0.5 + _k * 0.13, 0.03, (70, 70, 76))
scale_about(_i0, 40.0 + SXM, FZ, K_)                                            # fotel w skali realnej (ok. 0,85 x 0,75 m)
shift(_i0, -3.3, 0.0)                                                            # za naroznikiem domu (x < 40), przejscie pergoli wolne
# plot z miskantow: gesta sciana traw od pergoli do plotu dzialki (z kolizja), wiechy na gorze; po zachodniej stronie luku nizsze kepy
_i0 = len(DECO)
MISC, MISCD, PLUME = (196, 168, 116), (164, 134, 86), (236, 230, 214)
_xe = (XR(30) - SX) * 2.0 + 1.0
for _x0, _x1 in ((40.05, PX0 - 0.15), (PX1 + 0.2, _xe)):                             # miedzy domem a luku i od luku do plotu dzialki
    box((_x0 + _x1) / 2, PZ + 0.25, _x1 - _x0, 0.8, 0.0, 2.4, MISC, 1)
    _x = _x0 + 0.2
    while _x < _x1:
        for _b in range(3):                                                          # zdzbla z wiechami nad sciana traw
            _bz = PZ + 0.25 + (_b - 1) * 0.3; _bh = 2.5 + ((int(_x * 7) + _b * 3) % 6) * 0.12
            box(_x + (_b - 1) * 0.1, _bz, 0.06, 0.06, 0.0, _bh, MISCD if _b % 2 else MISC)
            box(_x + (_b - 1) * 0.1, _bz, 0.1, 0.18, _bh, 0.45, PLUME)
        _x += 0.5
vscale(_i0, 3.4)                                                                 # miskant olbrzymi: sciana ok. 3 m, wiechy do ok. 3,7 m
# linia miskantow w ogrodzie: ta sama gesta sciana (schodki co 1 j. wzdluz skosnej linii), kolizja - nic nie widac i kule nie przechodza
_i0 = len(DECO)
(_ax, _az), (_bx, _bz) = LWALL[0], LWALL[-1]
DECO.append(('M', (_ax + _bx) / 2, 0.0, (_az + _bz) / 2, _bx - _ax, 2.4, _bz - _az, MISC, 0, MISCD))   # sciana wzdluz skosnej linii (gruba ok. 0,55 m)
for _k, (_lx, _lz) in enumerate(LWALL):
    if _k % 2 == 0: box(_lx - SXM, _lz, 1.05, 1.75, 0.0, 2.4, MISC, 1 | 64)                   # kolizja (niewidoczne schodki wzdluz sciany)
    for _b in range(3):
        _bz = _lz + (_b - 1) * 0.45; _bh = 2.5 + ((int(_lx * 7) + _b * 3) % 6) * 0.12
        box(_lx - SXM + (_b - 1) * 0.12, _bz, 0.07, 0.07, 0.0, _bh, MISCD if _b % 2 else MISC)
        box(_lx - SXM + (_b - 1) * 0.12, _bz, 0.12, 0.2, _bh, 0.45, PLUME)
vscale(_i0, 3.4)
# ogrod: trampolina, huśtawka, zjezdzalnia domku, basen z drabinka
# domek zabaw (wg zdjec): schody na wieze z dachem (otwarta, balustrada), dalej mostek i domek z otwieranymi drzwiami i oknami po bokach,
# do ktorych mozna strzelac; zjezdzalnia z mostka, huśtawka obok. Poziom pomostu 2,5 m: rampa-schody (komorki 6..9), wieza 10-11, mostek 12-13, drzwi 14, domek 15-16 (wsp. domu, wiersz 15)
_i0 = len(DECO)
WOOD, ROOF, PINK, GREEN = (246, 244, 240), (96, 98, 104), (230, 96, 150), (44, 150, 112)
CAB, CABD, DH_ = (236, 214, 224), (204, 168, 188), 3.0                    # pomost 4,2 (1,5 m realnie): pod domkiem przejdzie postac w kucaniu (potrzeba >= 1,45 m)
ZC = 31.0                                                                       # srodek wiersza 15 (oś z)
# schody od wschodu (kol. 14-16, x 28-34): rozowe stopnie na bialych policzkach, porecze
for _k in range(10):
    _x = 33.7 - _k * 0.6
    box(_x, ZC, 0.5, 1.7, (34.0 - _x) / 6.0 * DH_ - 0.06, 0.07, PINK)
for _zs in (-0.92, 0.92):
    for _k in range(12):
        _x = 33.75 - _k * 0.5; _y = (34.0 - _x) / 6.0 * DH_
        box(_x, ZC + _zs, 0.5, 0.1, _y - 0.2, 0.26, WOOD)                                    # policzek
        box(_x, ZC + _zs * 1.06, 0.5, 0.08, _y + 0.95, 0.08, WOOD)                           # porecz
    box(33.9, ZC + _zs * 1.06, 0.1, 0.1, 0.0, 1.05, WOOD); box(28.2, ZC + _zs * 1.06, 0.1, 0.1, DH_, 1.0, WOOD)
# otwarta wieza (x 24-28): podest, 4 slupy do dachu, balustrada z deskami od polnocy i poludnia, dach dwuspadowy z rozowym ozdobnikiem, piaskownica pod spodem
box(26.0, ZC, 4.0, 2.0, DH_ - 0.2, 0.2, WOOD)
for _px in (24.2, 27.8):
    for _pz in (ZC - 0.9, ZC + 0.9): box(_px, _pz, 0.26, 0.26, 0.0, DH_ + 2.8, WOOD)
for _sz in (ZC - 0.95, ZC + 0.95):
    # od poludnia balustrada ma przerwe na zjezdzalnie (x 25,1-26,9: pod postac ok. 0,65 m), do ktorej wchodzi sie po niej jak po pochylni
    _rs = ((24.3, 27.7),) if _sz < ZC else ((24.3, 25.1), (26.9, 27.7))
    _ts = ((24.2, 27.8),) if _sz < ZC else ((24.2, 25.1), (26.9, 27.8))
    for _a, _b in _rs: box((_a + _b) / 2, _sz, _b - _a, 0.14, DH_, 1.1, WOOD, 1)
    for _a, _b in _ts: box((_a + _b) / 2, _sz, _b - _a, 0.16, DH_ + 1.1, 0.08, WOOD)
    for _k in range(5):
        if _sz > ZC and _k == 2: continue
        box(24.8 + _k * 0.6, _sz + (0.1 if _sz > ZC else -0.1), 0.12, 0.04, DH_ + 0.1, 0.9, (236, 232, 228))
box(26.0, ZC, 4.4, 3.0, DH_ + 2.8, 0.15, (232, 232, 236), 1); gable(26.0, ZC, 4.4, 3.2, DH_ + 2.95, 0.9, 1, (226, 228, 232)); DECO[-1] = DECO[-1][:8] + (2 | 8 | 16,) + DECO[-1][9:]
box(26.0 + 2.2, ZC, 0.12, 0.5, DH_ + 3.2, 0.7, PINK); box(26.0 - 2.2, ZC, 0.12, 0.5, DH_ + 3.2, 0.7, PINK)
for _sz in (ZC - 0.95, ZC + 0.95): box(26.0, _sz, 3.6, 0.12, 0.0, 0.35, PINK)               # piaskownica pod wieza (rozowe deski)
for _sx in (24.2, 27.8): box(_sx, ZC, 0.12, 1.8, 0.0, 0.35, PINK)
box(26.0, ZC, 3.4, 1.7, 0.0, 0.12, (232, 214, 170))
_ih0 = len(DECO)
# domek (x 16-23, na koncu przesuniety o 4 m na zachod: x 12-19, miejsce na mostek): podloga na slupach, sciany z oknami od poludnia i polnocy (mozna przez nie strzelac), okienko od zachodu, drzwi do wiezy (kol. 11), dach
box(19.5, ZC, 7.0, 2.0, DH_ - 0.2, 0.2, WOOD)
for _px in (16.2, 19.5, 22.8):
    for _pz in (ZC - 0.9, ZC + 0.9): box(_px, _pz, 0.24, 0.24, 0.0, DH_ - 0.2, WOOD)
for _sz, _sg in ((ZC - 0.95, -1), (ZC + 0.95, 1)):
    box(17.25, _sz, 2.5, 0.2, DH_, 2.4, CAB, 1); box(21.75, _sz, 2.5, 0.2, DH_, 2.4, CAB, 1)
    box(19.5, _sz, 2.0, 0.2, DH_, 0.9, CAB, 1); box(19.5, _sz, 2.0, 0.2, DH_ + 1.9, 0.5, CAB, 1)       # otwor okna 2,0 x 1,0
    for _wy in (DH_ + 0.9, DH_ + 1.86): box(19.5, _sz + _sg * 0.12, 2.1, 0.06, _wy, 0.06, PINK)
    for _jx in (18.47, 20.53): box(_jx, _sz + _sg * 0.12, 0.06, 0.06, DH_ + 0.9, 1.0, PINK)
    box(19.5, _sz + _sg * 0.12, 0.05, 0.05, DH_ + 0.9, 1.0, PINK); box(19.5, _sz + _sg * 0.12, 2.0, 0.05, DH_ + 1.38, 0.05, PINK)   # szprosy
box(16.1, ZC, 0.2, 2.0, DH_, 2.4, CAB, 1)                                          # sciana zachodnia z okienkiem (dekoracja)
box(15.97, ZC, 0.05, 0.8, DH_ + 1.0, 0.8, (150, 190, 220)); box(15.95, ZC, 0.06, 0.9, DH_ + 1.4, 0.05, PINK); box(15.95, ZC, 0.06, 0.05, DH_ + 1.0, 0.8, PINK)
for _ly in (0.5, 1.0, 1.5, 2.0):                                                  # fakturowane deski - tylko na zewnatrz scian (nie przez wnetrze)
    for _sz in (ZC - 1.07, ZC + 1.07):
        for _x0, _x1 in ((16.1, 18.45), (20.55, 22.9)) if 0.8 < _ly < 2.0 else ((16.1, 22.9),): box((_x0 + _x1) / 2, _sz, _x1 - _x0, 0.03, DH_ + _ly, 0.03, CABD)
box(19.5, ZC, 6.9, 1.9, DH_ + 2.38, 0.06, (255, 238, 244), 1)                     # sufit domku (z kolizja: glowa nie wchodzi w dach)
gable(19.5, ZC, 7.3, 2.9, DH_ + 2.4, 1.1, 1, (214, 216, 222)); DECO[-1] = DECO[-1][:8] + (2 | 8 | 16,) + DECO[-1][9:]; box(15.7, ZC, 0.12, 0.5, DH_ + 3.1, 0.6, PINK)   # bez wysuniecia nad mostek (8|16)
shift(_ih0, -4.1, 0.0)                                                          # domek na zachod: miedzy nim a wieza mostek (jak we wzorcu)
# mostek (x 20-24) miedzy drzwiami domku a otwarta wieza: podloga z desek, balustrady z tralkami po obu stronach, bez dachu
box(22.0, ZC, 4.2, 2.0, DH_ - 0.2, 0.2, WOOD)
for _k in range(7): box(20.3 + _k * 0.6, ZC, 0.5, 1.9, DH_ - 0.01, 0.02, (232, 228, 220))                 # szczeliny miedzy deskami
for _sz in (ZC - 0.95, ZC + 0.95):
    box(22.0, _sz, 4.0, 0.12, DH_ + 1.0, 0.1, WOOD, 1)                                           # porecz
    box(22.0, _sz, 4.0, 0.08, DH_ + 0.05, 0.1, WOOD)                                             # listwa dolna
    for _k in range(9): box(20.2 + _k * 0.45, _sz, 0.08, 0.08, DH_, 1.0, (236, 232, 228), 1)        # tralki (kule przelatuja miedzy nimi)
    for _px in (20.1, 23.9): box(_px, _sz, 0.16, 0.16, DH_, 1.15, WOOD, 1)
def _ph_fix(i0):
    """domek zabaw powiekszony: wszystko nad pomostem 1,75 x wyzej (wnetrze ok. 2,1 m - postac sie miesci), domek i wieza dwa razy glebsze (2 wiersze)"""
    up = lambda v: v if v <= DH_ + 1e-6 else DH_ + (v - DH_) * 1.75
    for i in range(i0, len(DECO)):
        e = DECO[i]; y0, y1 = up(e[2]), up(e[2] + e[5]); z, d = e[3], e[6]
        if abs(z - ZC) <= 1.1: z, d = ZC2 + (z - ZC) * 2.0, d * 2.0 if d > 1.0 else d
        elif z > ZC: z = z + 2.0
        DECO[i] = (e[0], e[1], y0, z, e[4], y1 - y0, d) + tuple(e[7:])
ZC2 = 32.0                                                                       # granica wierszy 15 i 16
_ph_fix(_i0)
# zjezdzalnia z otwartej wiezy na poludnie (zielona): gladka rynna z burtami, krotki wjazd, pochylnia, wyplaszczenie przy ziemi (po powiekszeniu domku)
DECO.append(('Z', 26.0 + SXM, DH_, ZC2 + 1.95, 1.0, DH_ - 0.3, 5.6, GREEN, 0, (0, 0, 0)))
box(26.0, ZC2 + 1.95 + 5.0, 0.12, 0.12, 0.0, 0.28, (210, 210, 206)); box(26.0, ZC2 + 1.95 + 3.0, 0.1, 0.1, 0.0, 1.0, (210, 210, 206))   # podporki
vscale(_i0, 1.4)                                                                 # domek zabaw: pomost ok. 1,26 m (realnie), wnetrze domku ok. 2,1 m
# wejscie po zjezdzalni jak po pochylni (R w lv, wiersze 17-19): srodkiem 1,8 m, po bokach niewidoczne sciany (6 odcinkow, wyzej przy wiezy)
for _k in range(6):
    _zc = 34.5 + _k; _wt = 4.25 * (1.0 - _k / 6.0) + 1.3
    box(24.55, _zc, 1.1, 1.0, 0.0, _wt, (0, 0, 0), 1 | 64)
    box(27.45, _zc, 1.1, 1.0, 0.0, _wt, (0, 0, 0), 1 | 64)
# hustawki od polnocy: belka z wiezy na polnoc do ramy A, fotelik i deska (rozowe)
_i0 = len(DECO)
SWW = (242, 240, 236)
box(26.0, 25.75, 0.22, 8.5, 3.0, 0.22, SWW)
for _k in range(8):
    for _sg in (-1, 1): box(26.0 + _sg * (1.4 - _k * 0.17), 21.6, 0.18, 0.18, _k * 0.38, 0.42, SWW)
box(26.0, 21.6, 2.0, 0.14, 1.0, 0.12, SWW)
for _wz, _baby in ((24.3, 0), (27.6, 1)):
    for _rx in (-0.3, 0.3): box(26.0 + _rx, _wz, 0.03, 0.03, 0.75, 2.25, (150, 150, 156))
    box(26.0, _wz, 0.75, 0.42 if not _baby else 0.6, 0.62, 0.1 if not _baby else 0.3, PINK)
    if _baby: box(26.0, _wz + 0.25, 0.75, 0.08, 0.72, 0.45, PINK)
vscale(_i0, 2.0)                                                                 # hustawki: belka ok. 2,2 m
box(8.0, 42.0, 4.4, 3.6, 0.0, 2.1, WOOD)                                           # stol piknikowy ok. 1,6 x 1,3 x 0,75 m (ławki w prop A)
cyl(POOLX - SXM, POOLZ, 2.0 * K_, 0.0, 1.2 * K_, (60, 130, 200)); cyl(POOLX - SXM, POOLZ, 1.93 * K_, 0.05, 1.15 * K_, (140, 200, 240))   # basen stelazowy sr. ok. 4 m, wys. 1,2 m, prawie przy plocie wsch.
def solid_disc(xa, z, r, h):
    """niewidoczna kolizja okraglego obiektu: trzy prostokaty wpisane w kolo (flaga 64 = tylko kolizja)"""
    for _w, _d in ((1.414, 1.414), (1.84, 0.78), (0.78, 1.84)):
        DECO.append(('B', xa, 0.0, z, r * _w, h, r * _d, (0, 0, 0), 1 | 64, (0, 0, 0)))
solid_disc(POOLX, POOLZ, 2.0 * K_, 1.1 * K_)                                    # basen blokuje ruch
# trampolina z siatka ochronna (sr. 3,05 m, mata 0,62 m, siatka do 2,45 m), wejscie od poludnia (od placu zabaw); z membrany skok 2 x wyzszy
_tx, _tz, _tr = 2.0 * TRAMP[0] + 1.0, 2.0 * TRAMP[1] + 1.0, 1.52 * K_
DECO.append(('T', _tx, 0.62 * K_, _tz, _tr, 2.45 * K_, _tr, (40, 104, 196), 0, (0, 0, 0)))
for _k in range(24):                                                            # siatka: kolizja dookola poza wejsciem (kat 90 st. = poludnie)
    _a = math.radians(7.5 + 15.0 * _k)
    if abs(math.degrees(_a) - 90.0) < 10.0: continue
    DECO.append(('B', _tx + math.cos(_a) * (_tr + 0.1), 0.0, _tz + math.sin(_a) * (_tr + 0.1), 0.35 * K_, 2.45 * K_, 0.35 * K_, (0, 0, 0), 1 | 64, (0, 0, 0)))
solid_disc(_tx, _tz, _tr - 0.15 * K_, 0.62 * K_)                                # mata (stoi sie na niej)
# wnetrza: okap i lampy nad wyspa, zyrandol, telewizor, monitor, kociol z zasobnikiem, zabawki
# polna droga (dwie koleiny) od furtki wjazdowej wzdluz domu po prawej, przed samochodem: zakreca (jak na zdjeciach)
import math
DIRT, RUT, GRASSM = (118, 88, 62), (84, 62, 44), (96, 118, 70)
def _bez(p0, p1, p2, p3, t):
    u = 1 - t
    return tuple(u ** 3 * a + 3 * u * u * t * b + 3 * u * t * t * c + t ** 3 * d for a, b, c, d in zip(p0, p1, p2, p3))
_road = [_bez((30.0, 108.0), (31.0, 101.0), (43.9, 101.0), (44.4, 94.0), _k / 14.0) for _k in range(14)]
_road += [(44.4, 94.0 - _k) for _k in range(0, 14)]                                  # prosto wzdluz sciany garazu i wykusza
_road += [_bez((44.4, 80.0), (44.4, 75.5), (46.0, 77.5), (46.0, 72.5), _k / 12.0) for _k in range(13)]   # zakret w prawo do auta
for _i, (_rx, _rz) in enumerate(_road):
    _nx, _nz = _road[min(_i + 1, len(_road) - 1)]; _px, _pz = _road[max(_i - 1, 0)]
    _dx, _dz = _nx - _px, _nz - _pz; _l = max(math.hypot(_dx, _dz), 1e-3); _ox, _oz = -_dz / _l, _dx / _l      # w bok od osi drogi
    box(_rx, _rz, 1.9 * K_, 1.9 * K_, 0.0, 0.03, DIRT)                              # droga ok. 1,9 m, koleiny co ok. 1,5 m
    for _s in (-0.75 * K_, 0.75 * K_): box(_rx + _ox * _s, _rz + _oz * _s, 0.35 * K_, 0.35 * K_, 0.03, 0.02, RUT)
    box(_rx, _rz, 0.5 * K_, 0.5 * K_, 0.03, 0.015, GRASSM)
# ---- elewacje wg projektu: drewniane okladziny, okna dachowe (po trzy na kazdej polaci), pergola z tylu, lustro i obrazy na gorze
WOODC, WOODD, GOLD = (200, 148, 86), (150, 104, 64), (222, 176, 70)
def wood(face, plane, u, w, y0, h, col=WOODC):
    lbox(face, plane, u, 0.0, 0.1, w, y0, h, col)
    for _k in range(1, int(h / 0.45)): lbox(face, plane, u, 0.08, 0.03, w, y0 + _k * 0.45, 0.04, tuple(int(c * 0.72) for c in col))
def roof_window(side, zc, w=1.3):
    surf = lambda s: EAVE + RISE - s * RISE / HU
    for _i in range(5):                                       # szyba okna dachowego z 5 pasow (schodki wzdluz polaci): jedna szyba do rozbicia (4 + 128: kolejny pas tej samej, 32: szyba dachowa - malo przezroczysta, pod nia polac)
        s = 5.6 + _i * 0.3
        box(27.0 + side * s, zc, 0.30, w, surf(s) - 0.1, 0.2, (116, 164, 208), 4 | 32 | (128 if _i else 0))
    for s in (5.45, 7.25):
        box(27.0 + side * s, zc, 0.22, w + 0.3, surf(s) - 0.12, 0.26, (60, 64, 72))
    for dz in (-w / 2 - 0.08, w / 2 + 0.08): box(27.0 + side * 6.4, zc + dz, 2.1, 0.14, surf(6.4) - 0.14, 0.26, (60, 64, 72))
# ---------------------------------------------------------------- elewacje zgodne z ukladem pomieszczen (platy: W x=14, E x=40, N z=58, S z=90; garaz z=96)
WHT = (246, 246, 244)
GL2 = (190, 215, 230)
def rail(x0, z0, x1, z1, y=DK, h=1.0 * S_V):                         # szklana balustrada (pelna kolizja nie jest potrzebna: balkon ma tylko 1 m)
    cx, cz, w, d = (x0 + x1) / 2, (z0 + z1) / 2, max(abs(x1 - x0), 0.1), max(abs(z1 - z0), 0.1)
    box(cx, cz, w, d, y + 0.1, h - 0.1, GL2, 16 | (1 if min(w, d) < 0.2 and max(w, d) > 0.2 else 0)); box(cx, cz, w + 0.04, d + 0.04, y + h, 0.08, FRAME)   # 16: polprzezroczysta szyba
    for _ex, _ez in ((x0, z0), (x1, z1)): box(_ex, _ez, 0.12, 0.12, y, h + 0.08, FRAME)                                   # slupki na koncach
# --- polnoc (tyl, z = 58): drzwi tarasowe salonu (pod balkonami; bez drewnianej pergoli - nie bylo jej w projekcie), dwa wyjscia z sypialni na balkony ze szklanymi balustradami, okna pietra
doorframe('N', 58.0, 24.0, 0.5, 5.8, 4.0)
for _u in (23.0, 31.0): doorframe('N', 58.0, _u, DK, 5.8)
for _x0, _x1 in ((20.0, 26.0), (28.0, 34.0)):
    rail(_x0, 54.0, _x1, 54.0); rail(_x0, 54.0, _x0, 58.0); rail(_x1, 54.0, _x1, 58.0)
# --- zachod (x = 14)
hole_window('W', 14.0, 62.0, 66.0, YR(1.00), YR(2.30), 2)                                          # salon (z 0,72-2,22)
doorframe('W', 14.0, 70.0, 0.5, 5.8, 4.0); # podwojne drzwi tarasowe salonu
hole_window('W', 14.0, 75.4, 79.2, YR(1.00), YR(2.30), 2)                                          # kuchnia nad zlewem (z 5,70-7,20)
hole_window('W', 14.0, 83.2, 90.0, YR(1.70), YR(2.30), 3)                                   # okno narozne lazienki (wokol rogu)
# --- poludnie (front, z = 90)
hole_window('S', 90.0, 14.0, 19.8, YR(1.70), YR(2.30), 3)                                   # okno narozne: ciagnie sie od zachodniej sciany
doorframe('S', 90.0, 27.0, 0.5, 5.8)
box(28.6, 90.25, 0.3, 0.2, 2.9, 0.35, (230, 226, 210))                           # kinkiet przy wejsciu
doorframe('S', 90.0, 26.0, DK, 5.8, 4.0)                                           # podwojne drzwi balkonowe sypialni (otwieralne) nad wejsciem
rail(24.0, 96.0, 38.0, 96.0); rail(24.0, 90.0, 24.0, 96.0); rail(38.0, 90.0, 38.0, 96.0)      # balkon sypialni na plycie nad garazem i wejsciem
box(31.0, 96.15, 18.0 * 0.0 + 15.0, 0.25, DK - 0.35, 0.35, (232, 230, 224))        # krawedz plyty (daszek) od frontu
box(25.0, 93.0, 0.25, 6.3, DK - 0.35, 0.35, (232, 230, 224))
box(29.0, 96.25, 0.3, 0.2, 2.9, 0.35, (230, 226, 210))   # garaz: drewno przy bramie, lampa
for _px in (24.2, 24.2): box(_px, 95.8, 0.3, 0.3, 0.0, DK - 0.3, (240, 238, 232))   # slup pod plyta (naroznik ganku)
# --- wschod (x = 40): kotlownia, drzwi boczne, klatka schodowa (okno z balustrada), okno garazu, panele PV
hole_window('E', 40.0, 58.0, 62.4, YR(1.00), YR(2.30), 2); hole_window('N', 58.0, 34.2, 40.0, YR(1.00), YR(2.30), 3)   # okno narozne gabinetu Z1
doorframe('E', 42.0, 75.0, 0.25, 5.8); box(42 - WT / 2, 75.0, WT, 2.0, LND + 5.8, TOWER - LND - 5.8, PLASTER)   # drzwi boczne w wykuszu (przedsionek pod spocznikiem)
box(42.5, 75.0, 1.0, 2.6, 6.15, 0.1, (52, 56, 62))                                         # daszek nad drzwiami bocznymi
box(41.0, 72.0 + (2.0 - WT) + WT / 2, 2.0, WT, 0.0, TOWER, PLC, 1)                                 # polnocna sciana wykusza (przy drzwiach)
lbox('N', 72.7, 41.0, 0.0, 0.06, 2.0, 0.0, TOWER, PLASTER); lbox('N', 72.7, 41.0, 0.0, 0.12, 2.0, 0.0, 0.9, PLINTH)
for _a, _b, _t in roof_pieces(36.0, 40.0, 0, 99, 'N'):                             # wykusz ponad dachem: sciany od polaci do plaskiego dachu (wnetrze otwarte nad spocznikiem)
    for _wz in (72.85, 77.85): box((_a + _b) / 2, _wz, _b - _a, 0.3, _t - 0.25, TOWER - _t + 0.25, PLASTER)
box(36.15, 75.35, 0.3, 5.3, RU(36.0) - 0.25, TOWER - RU(36.0) + 0.25, PLASTER)
box(41.0, 77.85, 2.0, 0.3, EAVE, TOWER - EAVE, PLASTER)
DECO.append(('G', 39.15 + SXM, TOWER, 75.35, 6.3, 0.01, 5.3, (52, 56, 62), 0, (236, 234, 228)))   # plaski dach wykusza (sufit nad spocznikiem, ogranicza nadproze drzwi)
box(39.15, 75.35, 6.5, 5.5, TOWER, 0.15, (52, 56, 62))   # wykusz klatki ponad dachem: plaski dach z attyka (wyzszy daszek nad oknem spocznika)
doorframe('E', 42.0, 75.0, LND, 5.8, 2.0)                                                            # drzwi tarasowe spocznika 100/210 (otwierane E, szyba 50 HP)
rail(46.0, 72.0, 46.0, 78.0, LND); rail(42.0, 72.0, 46.0, 72.0, LND); rail(42.0, 78.0, 46.0, 78.0, LND)   # balkon spocznika ze szklana balustrada
hole_window('E', 40.0, 84.2, 87.8, YR(0.82), YR(1.72), 2)                                # okno garazu (z 9,0-10,8) (wg zdjecia: obok kolumny paneli)
# panele PV na wschodniej scianie garazu (wg zdjecia): kolumna 3 paneli poziomo, jeden nad drugim, na stelazu z nozkami, miedzy oknem a naroznikiem
PVZ, PVW, PVH = 93.8, 4.2, 2.75                                                     # kolumna przy narozniku frontowym, poza okapem dachu (z > 91,5)
for _k in range(3):
    _py = 0.6 + _k * (PVH + 0.08)
    lbox('E', 40.0, PVZ, 0.18, 0.08, PVW, _py, PVH, (20, 24, 34)); lbox('E', 40.0, PVZ, 0.26, 0.01, PVW - 0.1, _py + PVH / 2, 0.03, (44, 50, 64))
    lbox('E', 40.0, PVZ, 0.18, 0.09, PVW + 0.06, _py - 0.04, 0.04, (40, 44, 52))
for _q in (-PVW / 2 + 0.2, PVW / 2 - 0.2): lbox('E', 40.0, PVZ + _q, 0.1, 0.12, 0.08, 0.0, 0.6 + 3 * (PVH + 0.08), (40, 44, 52))
# okna dachowe (po trzy na polac) i lustro z obrazami w korytarzu pietra
for _z in (63.6, 82.4, 85.6): roof_window(1, _z)                     # wg projektu: 2/08 i dwa nad sypialnia 2/03
for _z in (65.7, 79.3, 86.0): roof_window(-1, _z)                    # 2/07, lazienka 2/05, garderoba 2/04
_HS1 = len(DECO)
lbox('S', 73.6, 28.9, 0.0, 0.06, 1.9, DK + 0.45, 2.3, GOLD); lbox('S', 73.6, 28.9, 0.06, 0.02, 1.6, DK + 0.58, 2.04, (196, 212, 224))      # lustro w zlotej ramie
lbox('E', 23.6, 77.0, 0.0, 0.05, 1.3, DK + 1.1, 1.5, GOLD); lbox('E', 23.6, 77.0, 0.05, 0.02, 1.0, DK + 1.25, 1.2, (150, 120, 170))
lbox('E', 23.6, 82.0, 0.0, 0.05, 1.3, DK + 1.1, 1.5, GOLD); lbox('E', 23.6, 82.0, 0.05, 0.02, 1.0, DK + 1.25, 1.2, (70, 110, 150))
# korytarz i klatka na pietrze: polscianka przy otworze schodowym (biala z zlotym raczekiem), otwarta bramka dla kota, okno z zaluzja i drapak
box(30.0, 76.0, 4.0, 0.14, DK, 0.95, WHT, 1); box(30.0, 76.0, 4.1, 0.18, DK + 0.95, 0.05, GOLD)              # nad otworem (bieg 1) od podestu przy wyjsciu
box(34.0, 76.0, 4.0, 0.14, LND, (DK - LND) / S_V + 0.95, WHT, 1); box(34.0, 76.0, 4.1, 0.18, DK + 0.95, 0.05, GOLD)    # wzdluz biegu 2 (miedzy biegami)
box(28.0, 77.0, 0.14, 2.0, DK, 0.95, WHT, 1); box(28.0, 77.0, 0.18, 2.2, DK + 0.95, 0.05, GOLD)              # od korytarza
cyl(37.9, 77.3, 0.1, LND, 1.9, (206, 184, 140))                                     # drapak dla kota na spoczniku przy oknie tarasowym
for _k, _py in enumerate((0.55, 1.15, 1.75)): box(37.9, 77.3, 0.7, 0.7, LND + _py, 0.1, (150, 120, 100))
box(37.9, 77.3, 0.55, 0.55, LND + 1.25, 0.45, (200, 176, 140))
for _nz in (77.0, 77.4): box(39.6, _nz, 0.18, 0.18, LND, 0.5, (170, 40, 40)); ball(39.6, LND + 0.62, _nz, 0.1, (232, 200, 170))   # dziadki do orzechow
human_scale(_HS1)

# ---------------------------------------------------------------- wnetrza wg planow i panoramy (parter)
import math
MARB, MARBV, SOFA, SOFA2, GOLD2 = (238, 236, 232), (170, 172, 182), (200, 170, 172), (184, 152, 156), (196, 150, 56)   # kanapy: welur pudrowy roz (wg zdjecia)
PINKB, GREYC, DARK = (230, 96, 150), (240, 238, 232), (26, 26, 30)
_HS0 = len(DECO)                                            # od tego miejsca wyposazenie w wysokosciach czlowieka (skalowane na koncu)
FL = HF
def vein(x, z, w, d, y, k=0): box(x, z, w, d, y, 0.004, MARBV)
# -- kuchnia wg zdjec (wiersze 38-39, x 16-28): ciag szafek wzdluz sciany zachodniej od naroznika do drzwi tarasowych (zlew pod oknem,
#    na polnoc od okna kolumna otwartych polek i wysoka szafka gorna, ekspres i czajnik na koncu blatu), w narozniku skret na sciane poludniowa;
#    na poludniowej: szafki dolne z gornymi, wysoka zabudowa (lodowka), wieza z mikrofala i piekarnikiem, przy wejsciu z przedpokoju kolumna z obrazkami
_m = len(DECO)
box(16.8, 76.4, 1.6, 7.2, FL, 0.85, WHT, 1); box(16.85, 76.4, 1.7, 7.2, FL + 0.85, 0.05, MARB)              # ciag zachodni (z 72,8-80)
for _dy in (0.3, 0.55): box(17.62, 76.4, 0.03, 6.8, FL + _dy, 0.03, (200, 200, 198))
cyl(16.9, 77.5, 0.5, FL + 0.9, 0.025, (236, 220, 176)); cyl(16.9, 77.5, 0.38, FL + 0.915, 0.012, (214, 196, 150))        # okragly zlew pod oknem (lekko na polnoc od srodka okna)
box(16.2, 77.5, 0.06, 0.06, FL + 0.9, 0.5, GOLD); box(16.4, 77.5, 0.4, 0.06, FL + 1.34, 0.06, GOLD); box(16.6, 77.5, 0.05, 0.05, FL + 0.95, 0.2, GOLD)   # zloty kran
box(16.55, 73.4, 0.45, 0.55, FL + 0.9, 0.7, (236, 236, 238)); box(16.8, 73.4, 0.04, 0.45, FL + 1.2, 0.3, (60, 64, 72)); box(16.85, 73.4, 0.35, 0.5, FL + 0.9, 0.06, (210, 210, 214))   # ekspres do kawy na koncu blatu
cyl(16.6, 74.4, 0.17, FL + 0.9, 0.32, (24, 24, 28))                                                                      # czajnik
box(15.98, 74.65, 0.04, 3.7, FL + 1.0, 0.9, (196, 212, 224)); box(15.98, 79.75, 0.04, 0.5, FL + 1.0, 0.9, (196, 212, 224))   # lustrzane plytki (poza oknem)
box(16.45, 76.0, 0.9, 0.8, FL + 1.45, 1.1, WHT)                                                                          # kolumna otwartych polek tuz przy oknie
for _j in range(5): box(16.92, 76.0, 0.02, 0.6, FL + 1.52 + _j * 0.21, 0.16, (40, 40, 46))
box(16.45, 74.2, 0.9, 2.8, FL + 1.45, 1.1, WHT)                                                                          # wysoka szafka gorna (biala, bez uchwytow)
box(16.92, 74.2, 0.02, 0.03, FL + 1.5, 1.0, (214, 214, 212))
shift(_m, -(2 - WT), 0)
box(17.7, 79.55, 5.4, 1.7, FL, 0.85, WHT, 1); box(17.7, 79.5, 5.5, 1.8, FL + 0.85, 0.05, MARB)                       # ciag poludniowy od naroznika
for _dy in (0.3, 0.55): box(17.7, 78.69, 5.0, 0.03, FL + _dy, 0.03, (200, 200, 198))
vein(17.0, 79.9, 1.8, 0.03, FL + 0.9); vein(19.0, 79.6, 0.04, 0.9, FL + 0.9)
box(17.7, 80.38, 5.4, 0.04, FL + 1.0, 0.9, (196, 212, 224))                                                            # lustrzana plytka nad blatem
box(17.7, 80.05, 5.4, 0.7, FL + 1.95, 0.9, WHT)                                                                         # szafki gorne (dwie pary drzwi)
for _ux in (16.3, 17.7, 19.1): box(_ux, 79.68, 0.02, 0.02, FL + 1.97, 0.86, (214, 214, 212))
# wysoka zabudowa od kolumny z obrazkami (od lewej patrzac z kuchni): 1. lodowka z zamrazarka (dzielony bialy front: gora lodowka, dol zamrazarka),
# 2. spizarka, 3. wieza z mikrofala nad piekarnikiem; nad slupkami zabudowa do sufitu laczy sie z kolumna
box(23.2, 79.55, 2.4, 1.7, FL, 2.5, WHT, 1)                                                                             # lodowka z zamrazarka i spizarka (biale fronty, polysk)
box(23.2, 78.69, 0.02, 0.02, FL + 0.05, 2.4, (214, 214, 212)); box(23.2, 78.69, 2.3, 0.02, FL + 0.85, 0.02, (214, 214, 212))   # podzial frontow (lodowka / zamrazarka)
box(21.2, 79.6, 1.6, 1.6, FL, 2.5, WHT, 1)                                                                              # wieza: mikrofala nad piekarnikiem (3. slupek)
lbox('N', 78.8, 21.2, 0.0, 0.07, 1.4, FL + 1.25, 0.6, (232, 232, 236)); lbox('N', 78.8, 21.0, 0.07, 0.015, 0.8, FL + 1.3, 0.5, (28, 30, 38)); lbox('N', 78.8, 21.65, 0.07, 0.015, 0.3, FL + 1.3, 0.5, (60, 64, 72))
lbox('N', 78.8, 21.2, 0.0, 0.07, 1.4, FL + 0.45, 0.75, (232, 232, 236)); lbox('N', 78.8, 21.2, 0.07, 0.015, 1.1, FL + 0.55, 0.5, (22, 22, 28)); lbox('N', 78.8, 21.2, 0.085, 0.04, 1.2, FL + 1.1, 0.04, (190, 192, 196))
for _k, _c in enumerate(((236, 230, 220), (200, 196, 186))): lbox('N', 78.8, 20.95 + _k * 0.35, 0.1, 0.02, 0.28, FL + 0.6, 0.55, _c)   # sciereczki na drzwiach piekarnika
box(22.4, 79.55, 4.0, 1.7, FL + 2.5, DK - FL - 2.5, WHT, 1)                                                           # zabudowa nad slupkami do sufitu, polaczona z kolumna
box(25.2, 79.3, 1.6, 1.4, FL, DK - FL, (246, 246, 244), 1)                                                           # kolumna przy wejsciu z przedpokoju
# obrazki na kolumnie (od strony kuchni): u gory serce z rozowego pomponu na kolazu z dwiema gumkami i spinkami, nizej rysunek dziewczynki
FRM = (250, 250, 250)
lbox('N', 78.6, 25.2, 0.0, 0.04, 0.95, FL + 1.55, 0.62, FRM); lbox('N', 78.6, 25.2, 0.04, 0.01, 0.8, FL + 1.61, 0.5, (238, 236, 230))
for _k, (_ux, _uw, _c) in enumerate(((24.95, 0.12, (90, 170, 170)), (25.1, 0.1, (200, 200, 196)), (25.45, 0.12, (60, 130, 190)), (25.6, 0.08, (220, 90, 90)))):
    lbox('N', 78.6, _ux, 0.05, 0.005, _uw, FL + 1.63, 0.42, _c)                                                              # kolaz w tle
for _hy, _row in enumerate(("0110110", "1111111", "1111111", "0111110", "0011100", "0001000")):    # serce z pomponu (piksele)
    for _hx, _ch in enumerate(_row):
        if _ch == '1': lbox('N', 78.6, 24.98 + _hx * 0.075, 0.056, 0.02, 0.075, FL + 2.0 - _hy * 0.06, 0.06, (240, 60, 140))
lbox('N', 78.6, 25.22, 0.078, 0.005, 0.09, FL + 1.86, 0.06, (252, 252, 252))                                             # biale serduszko
for _gy in (1.68, 2.04): lbox('N', 78.6, 25.2, 0.07, 0.005, 0.8, FL + _gy, 0.012, (24, 24, 26))                         # czarne gumki
for _cx in (24.95, 25.4): ball(_cx, FL + 2.18, 78.55, 0.05, (110, 200, 180)); ball(_cx + 0.12, FL + 2.18, 78.55, 0.04, (120, 190, 220))   # spinki na ramce
lbox('N', 78.6, 25.2, 0.0, 0.04, 0.95, FL + 0.82, 0.62, FRM); lbox('N', 78.6, 25.2, 0.04, 0.01, 0.8, FL + 0.88, 0.5, (250, 250, 248))
lbox('N', 78.6, 25.2, 0.05, 0.005, 0.3, FL + 1.12, 0.2, (246, 214, 80)); lbox('N', 78.6, 25.2, 0.055, 0.005, 0.16, FL + 1.15, 0.13, (246, 222, 200))   # wlosy, buzia
lbox('N', 78.6, 25.2, 0.05, 0.005, 0.32, FL + 0.9, 0.18, (240, 120, 170))                                               # rozowa sukienka
for _hx in (24.95, 25.45): lbox('N', 78.6, _hx, 0.055, 0.005, 0.07, FL + 1.25, 0.06, (236, 90, 140))                    # serduszka
for _bx in (25.12, 25.28): ball(_bx, FL + 1.47, 78.55, 0.04, (110, 200, 180))
lbox('N', 78.6, 25.65, 0.0, 0.02, 0.22, FL + 1.0, 0.09, (250, 250, 250)); lbox('N', 78.6, 25.6, 0.02, 0.005, 0.07, FL + 1.02, 0.05, (232, 232, 232)); lbox('N', 78.6, 25.71, 0.02, 0.005, 0.07, FL + 1.02, 0.05, (232, 232, 232))   # wlacznik podwojny
_m = len(DECO)
lbox('E', 16.0, 78.0, 0.05, 0.07, 2.8, YR(2.30) - 0.95, 0.9, (244, 242, 236))                                                       # biala zaluzja przy zachodnim oknie
for _k in range(7): lbox('E', 16.0, 78.0, 0.12, 0.015, 2.8, YR(2.30) - 0.9 + _k * 0.115, 0.02, (206, 202, 190))
shift(_m, -(2 - WT), 0)
# -- wyspa (polwysep, wiersz 37) z plyta indukcyjna i zlotym okapem; wolne przejscie z salonu przy zachodniej scianie
box(22.0, 75.0, 5.2, 1.7, FL, 0.9, WHT, 1); box(22.0, 75.15, 5.5, 2.2, FL + 0.9, 0.06, MARB)
box(24.65, 75.15, 0.1, 2.2, FL, 0.96, MARB)
for _dx in (-1.6, 0.0, 1.6): lbox('N', 74.15, 22.0 + _dx, 0.0, 0.03, 0.03, FL + 0.1, 0.8, (198, 198, 196))
vein(20.6, 75.4, 0.04, 1.6, FL + 0.96); vein(23.0, 75.2, 0.04, 1.8, FL + 0.96); vein(22.0, 75.8, 2.0, 0.03, FL + 0.96)
box(22.0, 74.9, 2.6, 1.1, FL + 0.96, 0.02, DARK)
for _hx in (21.2, 22.8):
    for _hz in (74.6, 75.2): cyl(_hx, _hz, 0.22, FL + 0.98, 0.006, (92, 94, 104))
cyl(22.0, 74.9, 0.40, 2.75, 0.55, GOLD); cyl(22.0, 74.9, 0.40, 3.2, 0.3, GOLD2); cyl(22.0, 74.9, 0.65, 2.45, 0.3, GOLD); cyl(22.0, 74.9, 0.14, 3.5, DK - 3.5, GOLD)   # rura okapu do sufitu        # zloty okap-walec
for _k, _px in enumerate((19.9, 20.5, 21.1)): _py = 2.0 + 0.15 * (_k % 2); cyl(_px, 75.0 + (0.3 if _k % 2 else -0.1), 0.01, _py + 0.42, DK - _py - 0.42, (24, 24, 26)); cyl(_px, 75.0 + (0.3 if _k % 2 else -0.1), 0.09, _py, 0.42, GOLD)   # trzy zlote lampy-tuby nad wyspa (jak na zdjeciu)
# -- jadalnia: bialy stol z krzeslami przy drzwiach tarasowych (zachod) i zyrandol
box(21.5, 71.0, 1.5, 3.4, FL + 0.7, 0.08, (242, 240, 236), 1)
for _lx in (20.9, 22.1):
    for _lz in (69.5, 72.5): box(_lx, _lz, 0.14, 0.14, FL, 0.7, WHT)
def chair(x, z, f):
    box(x, z, 0.55, 0.55, FL + 0.42, 0.1, GREYC)
    for _dx, _dz in ((-0.24, -0.24), (0.24, -0.24), (-0.24, 0.24), (0.24, 0.24)): box(x + _dx, z + _dz, 0.06, 0.06, FL, 0.42, (208, 204, 196))
    if f in 'NS':
        bz = z + (0.24 if f == 'N' else -0.24); box(x, bz, 0.55, 0.08, FL + 0.52, 0.62, (236, 234, 228)); box(x, bz + (0.045 if f == 'N' else -0.045), 0.4, 0.015, FL + 0.9, 0.04, GOLD)
    else:
        bx_ = x + (0.24 if f == 'W' else -0.24); box(bx_, z, 0.08, 0.55, FL + 0.52, 0.62, (236, 234, 228)); box(bx_ + (0.045 if f == 'W' else -0.045), z, 0.015, 0.4, FL + 0.9, 0.04, GOLD)
for _cz in (70.0, 72.0): chair(20.2, _cz, 'E'); chair(22.8, _cz, 'W')
chair(21.5, 68.7, 'S'); chair(21.5, 73.3, 'N')
# -- salon: kanapa narozna w polnocno-zachodnim rogu, TV na komodzie przy scianie wschodniej, choinka, akwarium, lodowka, zaslony
_m = len(DECO)
box(17.05, 65.1, 1.9, 5.9, FL, 0.5, SOFA, 1); box(16.35, 65.1, 0.5, 5.9, FL + 0.5, 0.55, SOFA2)                    # dluzsze ramie przy scianie zachodniej
box(19.6, 63.05, 3.2, 1.9, FL, 0.5, SOFA, 1); box(19.6, 62.35, 3.2, 0.5, FL + 0.5, 0.55, SOFA2)                    # krotsze ramie przy polnocnej
for _z in (63.6, 65.2, 66.8): box(17.45, _z, 1.1, 1.5, FL + 0.5, 0.18, (194, 162, 166))                              # poduchy siedziska
for _x in (19.0, 20.6): box(_x, 63.45, 1.5, 1.1, FL + 0.5, 0.18, (194, 162, 166))
ball(17.5, FL + 1.0, 63.3, 0.2, (150, 24, 40)); ball(17.5, FL + 1.0, 67.0, 0.2, (240, 196, 196)); ball(21.0, FL + 0.95, 63.4, 0.18, (232, 30, 110)); ball(17.5, FL + 0.95, 65.2, 0.17, (232, 30, 110))   # poduszki: bordowa, rozowa z czerwonym pasem, malinowe
for _k in range(9): ball(16.2, FL + 0.82, 62.6 + _k * 0.65, 0.025, (168, 136, 140))                                     # pikowanie (guziki) oparcia
for _k in range(5): ball(18.2 + _k * 0.65, FL + 0.82, 62.2, 0.025, (168, 136, 140))
shift(_m, -(2 - WT), -(2 - WT))
box(20.6, 66.3, 1.2, 1.0, FL, 0.45, MARB); box(20.6, 66.3, 1.3, 1.1, FL + 0.45, 0.04, GOLD)                              # stolik kawowy (bez kolizji)
box(19.6, 68.3, 1.2, 1.2, FL, 0.45, SOFA2)                                                                              # pufa
_m = len(DECO)
# choinka wg zdjecia: biala, kokardy czerwone i rozowe, duza kokarda z rozowego tiulu na czubku, bombki szampanskie, laski cukrowe, dziadki do orzechow
TX, TZ, TW = 23.0, 63.0, (250, 250, 252)
box(TX, TZ, 1.0, 1.0, FL, 2.2, TW, 1)                                                                                      # pien (kolizja)
for _y0, _h, _r0, _r1 in ((0.12, 0.6, 1.8, 1.2), (0.5, 0.55, 1.55, 0.95), (0.88, 0.5, 1.28, 0.7), (1.22, 0.45, 0.98, 0.45), (1.52, 0.42, 0.68, 0.18), (1.82, 0.38, 0.38, 0.02)):
    DECO.append(('C', TX + SXM, FL + _y0, TZ, _r0, _h, _r1, TW, 0, (0, 0, 0)))
TR = lambda hh: 1.8 * (1.0 - hh / 2.25) + 0.12                                                                            # promien choinki na wysokosci hh (m nad podloga)
for _i in range(38):                                                                                                      # kokardy: dwie petle, wezel, dwa konce
    _hh = 0.25 + (_i * 0.618 % 1.0) * 1.7; _a = _i * 2.39996; _r = TR(_hh)
    _cx, _cz, _tx, _tz = TX + math.cos(_a) * _r, TZ + math.sin(_a) * _r, -math.sin(_a), math.cos(_a)
    _c = (204, 20, 56) if _i % 2 else (240, 128, 196)
    for _sg in (-1, 1): DECO.append(('O', _cx + _tx * 0.17 * _sg + SXM, FL + _hh + 0.02, _cz + _tz * 0.17 * _sg, 0.07, 0.05, 0.07, _c, 0, (0, 0, 0)))
    ball(_cx, FL + _hh, _cz, 0.025, _c)
    for _sg in (-1, 1): box(_cx + _tx * 0.07 * _sg, _cz + _tz * 0.07 * _sg, 0.05, 0.05, FL + _hh - 0.13, 0.12, _c)
for _i in range(16):                                                                                                      # bombki (szampanskie, przezroczyste z zlotem)
    _hh = 0.2 + (_i * 0.381 % 1.0) * 1.6; _a = _i * 1.7 + 0.6; _r = TR(_hh) + 0.05
    ball(TX + math.cos(_a) * _r, FL + _hh, TZ + math.sin(_a) * _r, 0.045, (236, 214, 170) if _i % 2 else (246, 236, 214))
for _i in range(12):                                                                                                      # laski cukrowe (biale z czerwonym)
    _hh = 0.3 + (_i * 0.53 % 1.0) * 1.4; _a = _i * 2.9 + 1.1; _r = TR(_hh) + 0.03; _x, _z = TX + math.cos(_a) * _r, TZ + math.sin(_a) * _r
    box(_x, _z, 0.04, 0.04, FL + _hh - 0.12, 0.12, (250, 250, 250)); box(_x, _z, 0.045, 0.045, FL + _hh - 0.07, 0.025, (214, 30, 40)); box(_x + 0.05, _z, 0.1, 0.04, FL + _hh, 0.02, (214, 30, 40))
for _i in range(9):                                                                                                       # dziadki do orzechow (rozowo-biale)
    _hh = 0.35 + (_i * 0.71 % 1.0) * 1.2; _a = _i * 2.2 + 0.3; _r = TR(_hh) + 0.03; _x, _z = TX + math.cos(_a) * _r, TZ + math.sin(_a) * _r
    box(_x, _z, 0.07, 0.07, FL + _hh - 0.12, 0.08, (240, 180, 200)); box(_x, _z, 0.06, 0.06, FL + _hh - 0.04, 0.04, (250, 236, 230)); box(_x, _z, 0.06, 0.06, FL + _hh, 0.03, (60, 40, 50))
# duza kokarda z rozowego tiulu na czubku z dlugimi koncami
TUL = (236, 96, 176)
for _sg in (-1, 1):
    DECO.append(('O', TX + _sg * 0.75 + SXM, FL + 2.12, TZ, 0.26, 0.17, 0.11, TUL, 0, (0, 0, 0)))
    for _k in range(6): box(TX + _sg * (0.3 + _k * 0.18), TZ + 0.1, 0.12, 0.08, FL + 2.0 - _k * 0.13, 0.14, TUL)
ball(TX, FL + 2.1, TZ, 0.08, (220, 60, 150))
shift(_m, -1.6, -(2 - WT))                                                                              # choinka miedzy kanapa a drzwiami tarasowymi (x 2,42-4,22)
box(28.3, 63.6, 0.1, 2.0, 2.45, 1.15, (16, 16, 20))                                                                   # TV na scianie wschodniej salonu
box(28.05, 63.6, 0.7, 1.8, FL, 0.8, WHT, 1); box(28.05, 63.6, 0.6, 1.6, FL + 0.8, 0.9, (110, 186, 210)); box(28.05, 63.6, 0.6, 1.6, FL + 0.8, 0.12, (216, 196, 150))   # akwarium pod TV
for _k, _pz in enumerate((63.1, 63.6, 64.1)): box(28.1, _pz, 0.15, 0.2, FL + 0.92, 0.3 + _k * 0.1, (40, 140, 70))
ball(28.0, FL + 1.1, 63.3, 0.18, (70, 70, 76)); box(28.05, 63.6, 0.7, 1.7, FL + 1.72, 0.06, (238, 238, 242))
for _fx, _fz, _fy in ((27.9, 63.1, 1.45), (28.1, 63.9, 1.65), (28.0, 63.5, 1.9)): DECO.append(('O', _fx + SXM, FL + _fy, _fz, 0.09, 0.05, 0.03, (226, 170, 50), 0, (0, 0, 0)))
# lodowka jest w zabudowie kuchennej (sciana poludniowa kuchni)
                 # zaslony przy drzwiach tarasowych (poludniowa strona i polnocny rog)
# zyrandole glamour (krysztalowe kaskady na zlotej ramie): okragly nad kanapa narozna, prostokatny w tym samym stylu nad stolem
CRYS, CRYS2 = (226, 236, 246), (246, 250, 255)
def strands(pts, y_top, lens):
    for (_sx, _sz), _ln in zip(pts, lens):
        box(_sx, _sz, 0.022, 0.022, y_top - _ln, _ln, CRYS); ball(_sx, y_top - _ln - 0.025, _sz, 0.03, CRYS2)
def chand_round(x, z, y=2.62):
    cyl(x, z, 0.035, y + 0.05, 3.25 - y - 0.05, GOLD); cyl(x, z, 0.14, 3.08, 0.17, GOLD)  # trzon i rozeta pod sufitem (wysokosc czlowieka, docina sie do sufitu)
    cyl(x, z, 0.55, y, 0.05, GOLD); cyl(x, z, 0.5, y - 0.01, 0.02, CRYS2)               # rama (zloty dysk) i jasny spod
    for _r, _n, _l in ((0.5, 26, 0.30), (0.36, 18, 0.42), (0.22, 12, 0.55), (0.08, 5, 0.66)):     # kaskada: im blizej srodka, tym dluzsze
        strands([(x + math.cos(_k * 2 * math.pi / _n + _r) * _r, z + math.sin(_k * 2 * math.pi / _n + _r) * _r) for _k in range(_n)], y, [_l] * _n)
    ball(x, y - 0.22, z, 0.12, (255, 242, 214))                                         # zarowki w srodku kaskady
def chand_rect(x, z, w, d, y=2.62):
    box(x, z, w + 0.1, d + 0.1, y, 0.05, GOLD); box(x, z, w, d, y - 0.01, 0.02, CRYS2)
    for _hz in (z - d * 0.35, z + d * 0.35): cyl(x, _hz, 0.02, y + 0.05, 3.25 - y - 0.05, GOLD); cyl(x, _hz, 0.09, 3.08, 0.17, GOLD)
    for _ring, _l in ((0.0, 0.30), (0.13, 0.42), (0.26, 0.55)):                          # pierscienie prostokatne do srodka, coraz dluzsze krysztaly
        _w, _d = w / 2 - _ring, d / 2 - _ring
        if _w <= 0.05 or _d <= 0.05: continue
        _pts = [(x + _u * 2 * _w / 7 - _w, z - _d) for _u in range(8)] + [(x + _u * 2 * _w / 7 - _w, z + _d) for _u in range(8)]
        _pts += [(x - _w, z + _v * 2 * _d / 14 - _d) for _v in range(1, 14)] + [(x + _w, z + _v * 2 * _d / 14 - _d) for _v in range(1, 14)]
        strands(_pts, y, [_l] * len(_pts))
    for _lz in (z - d * 0.25, z, z + d * 0.25): ball(x, y - 0.22, _lz, 0.08, (255, 242, 214))
chand_round(19.0, 65.0)                                                                    # nad kanapa narozna (zamiast zlotej kuli)
chand_rect(21.5, 71.0, 0.8, 2.4)                                                           # nad stolem w jadalni
# -- przedpokoj (x 24-28, z 82-88): lawka i wieszak; lazienka z WC (x 16-22, z 82-88): umywalka i toaleta
box(28.0, 86.9, 0.5, 2.0, FL, 0.5, (150, 112, 80)); box(28.3, 86.9, 0.1, 2.0, FL + 1.5, 0.08, (60, 60, 64))
# lazienka 1/02 (x 15.3-24.4, z 81.6-88.7; drzwi od wschodu, wiersz 42): umywalka na szafce po lewej na scianie z drzwiami, na wprost WC w zabudowie
# z polka przez cala sciane, po prawej (pln.) prysznic walk-in
box(23.95, 87.6, 0.9, 1.9, FL, 0.8, WHT, 1); box(23.95, 87.6, 0.95, 2.0, FL + 0.8, 0.05, MARB)                 # szafka z blatem
for _dz in (-0.48, 0.48): box(23.49, 87.6 + _dz, 0.02, 0.9, FL + 0.08, 0.66, (226, 226, 224))
cyl(23.95, 87.6, 0.3, FL + 0.85, 0.13, (250, 250, 252)); cyl(23.95, 87.6, 0.24, FL + 0.97, 0.02, (214, 216, 222))   # umywalka nablatowa
box(24.3, 87.6, 0.06, 0.06, FL + 0.85, 0.32, GOLD); box(24.18, 87.6, 0.25, 0.05, FL + 1.15, 0.05, GOLD)            # zloty kran
lbox('W', 24.4, 87.6, 0.0, 0.04, 1.4, FL + 1.25, 1.0, GOLD); lbox('W', 24.4, 87.6, 0.04, 0.02, 1.25, FL + 1.32, 0.86, (196, 212, 224))   # lustro
box(15.55, 85.15, 0.5, 7.1, FL, 1.15, WHT, 1)                                                                 # zabudowa stelaza WC na calej scianie na wprost
box(15.6, 85.15, 0.65, 7.1, FL + 1.15, 0.05, MARB)                                                             # polka przez cala sciane
box(16.1, 85.6, 0.62, 0.42, FL + 0.3, 0.12, WHT); box(16.2, 85.6, 0.45, 0.38, FL + 0.42, 0.04, (238, 238, 240))   # WC podwieszane
box(15.83, 85.6, 0.02, 0.28, FL + 0.85, 0.18, GOLD)                                                            # przycisk spluczki
for _pz, _pc in ((83.0, (214, 170, 76)), (84.0, (240, 238, 232)), (86.8, (170, 200, 210)), (87.6, PINKB)): box(15.6, _pz, 0.25, 0.25, FL + 1.2, 0.3, _pc)   # drobiazgi na polce
box(21.3, 82.45, 6.2, 1.7, FL, 0.03, MARB); box(21.3, 82.45, 3.0, 0.06, FL + 0.03, 0.005, DARK)                # prysznic walk-in przy prawej scianie: posadzka, odplyw liniowy
box(21.3, 83.32, 6.2, 0.03, FL, 2.1, (200, 222, 232)); box(21.3, 83.32, 6.2, 0.05, FL + 2.1, 0.04, GOLD)      # stala szyba od wejscia do kabiny az do sciany z drzwiami      # stala szyba
box(24.33, 82.45, 0.05, 0.05, FL + 0.9, 1.45, GOLD); box(24.0, 82.45, 0.7, 0.04, FL + 2.33, 0.04, GOLD); cyl(23.65, 82.45, 0.28, FL + 2.28, 0.03, GOLD)   # zlota deszczownica na scianie z drzwiami
box(24.36, 82.45, 0.04, 0.2, FL + 1.1, 0.2, GOLD)                                                            # bateria
# -- kotlownia (x 30-38, z 62-70): kociol z zasobnikiem
cyl(32.0, 73.4, 0.85, FL, 2.4, (222, 226, 232)); cyl(32.0, 73.4, 0.87, FL + 2.38, 0.06, (190, 194, 200))   # zasobnik ciepłej wody
# kociol gazowy kondensacyjny wiszacy na scianie wschodniej: obudowa, panel z wyswietlaczem, rury pod spodem, przewod spalinowy do stropu
WHB, GRY = (246, 246, 248), (150, 154, 160)
box(38.35, 73.6, 0.5, 0.62, FL + 1.15, 0.85, WHB, 1); box(38.08, 73.6, 0.04, 0.5, FL + 1.2, 0.18, (60, 64, 72))
box(38.07, 73.48, 0.02, 0.14, FL + 1.26, 0.07, (120, 200, 230)); box(38.07, 73.72, 0.02, 0.06, FL + 1.27, 0.05, (230, 90, 70))
for _k, _pc in enumerate(((184, 120, 70), (184, 120, 70), GRY, (220, 220, 222))): cyl(38.35, 73.4 + _k * 0.13, 0.025, FL + 0.35, 0.8, _pc)
box(38.35, 73.6, 0.5, 0.62, FL + 0.32, 0.04, GRY)
cyl(38.35, 73.6, 0.07, FL + 2.0, DK - FL - 2.0, (210, 212, 216)); cyl(38.35, 73.6, 0.09, FL + 2.0, 0.08, GRY)
# rekuperator (centrala wentylacyjna) na scianie pln.: obudowa, pokrywa, 4 kanaly do stropu (2 izolowane, 2 ocynk), syfon
box(35.0, 72.0, 1.3, 0.62, FL + 1.3, 0.75, (232, 234, 236), 1); lbox('S', 71.6, 35.0, 0.62, 0.02, 1.2, FL + 1.35, 0.65, (214, 216, 220))
box(35.0, 72.33, 0.4, 0.02, FL + 1.85, 0.12, (70, 74, 82)); box(35.45, 72.33, 0.06, 0.02, FL + 1.9, 0.06, (90, 200, 110))
for _k, _dx in enumerate((-0.45, -0.15, 0.15, 0.45)): cyl(35.0 + _dx, 72.0, 0.1, FL + 2.05, DK - FL - 2.05, (60, 62, 66) if _k in (0, 3) else (196, 200, 206))
cyl(35.4, 72.15, 0.02, FL + 0.6, 0.7, (240, 240, 240))
# -- gabinet 1/07 (x 30-38, z 62-70): biurko z krzeslem
DSK = (246, 246, 244)                                                                                                    # biurko narozne (biale) przy scianie zachodniej i polnocnej
box(30.15, 62.9, 1.0, 3.8, FL + 0.7, 0.05, DSK, 1); box(31.9, 61.15, 2.5, 1.0, FL + 0.7, 0.05, DSK, 1)
for _bx, _bz, _bw, _bd in ((30.15, 64.75, 1.0, 0.06), (33.1, 61.15, 0.06, 1.0), (30.15, 61.6, 1.0, 0.06)): box(_bx, _bz, _bw, _bd, FL, 0.7, DSK)
box(29.75, 62.4, 0.08, 1.2, FL + 0.95, 0.65, (24, 24, 28)); box(30.0, 62.4, 0.3, 0.5, FL + 0.75, 0.2, (40, 40, 44)); box(30.4, 64.3, 0.5, 0.25, FL, 0.6, (34, 34, 38))   # monitor w rogu, podstawka, komputer
chair(31.3, 62.9, 'E')
SOFB, SOFC = (200, 170, 172), (186, 154, 158)                                                                  # kanapa pikowana (chesterfield) pod oknem na scianie wschodniej
box(37.95, 65.0, 1.5, 4.6, FL, 0.5, SOFB, 1); box(37.85, 65.0, 1.2, 4.0, FL + 0.5, 0.15, SOFC)
box(38.5, 65.0, 0.4, 4.6, FL + 0.5, 0.55, SOFB)
for _sz in (62.85, 67.15): box(37.95, _sz, 1.5, 0.35, FL + 0.5, 0.35, SOFB); cyl(37.95, _sz, 0.2, FL + 0.82, 0.08, SOFB)
for _k in range(8): ball(38.3, FL + 0.85, 63.2 + _k * 0.52, 0.03, (168, 136, 140))
# -- garaz (x 30-38, z 82-96): polka wzdluz sciany wschodniej, rowery
box(38.2, 86.0, 0.9, 3.0, FL - 0.25, 1.8, (186, 188, 192), 1); box(31.0, 94.0, 0.9, 0.9, FL - 0.25, 0.6, (186, 188, 192))

# ---------------------------------------------------------------- pietro
def bed(x, z, w, d, hs=-1):
    """lozko tapicerowane (welur pudrowy roz jak kanapy): rama, biala posciel, poduszki, wysoki pikowany zaglowek od strony hs (-1: polnoc, 1: poludnie)"""
    VEL, VEL2 = (200, 170, 172), (184, 152, 156)
    box(x, z, w, d, DK, 0.35, VEL, 1); box(x, z, w * 0.94, d * 0.9, DK + 0.35, 0.2, (244, 242, 244))
    for _px in (-0.25, 0.25): box(x + _px * w, z + hs * d * 0.36, w * 0.4, d * 0.14, DK + 0.55, 0.12, (250, 246, 248))
    box(x, z + hs * (d / 2 - 0.12), w + 0.1, 0.24, DK, 1.15, VEL2, 1)
    for _k in range(7): ball(x - w * 0.42 + _k * w * 0.14, DK + 0.85, z + hs * (d / 2 - 0.25), 0.02, (168, 136, 140))
bed(19.4, 66.0, 3.2, 4.0); box(18.1, 70.0, 1.0, 3.6, DK, 1.7, (246, 246, 244), 1)            # sypialnia 2/07: lozko, szafa
bed(34.5, 66.0, 3.2, 4.0); box(35.9, 70.0, 1.0, 3.6, DK, 1.7, (246, 246, 244), 1)            # sypialnia 2/08
bed(35.0, 85.0, 2.8, 4.4, 1); box(30.4, 80.7, 2.8, 1.0, DK, 2.6, (246, 246, 244), 1)            # sypialnia rodzicow
box(31.5, 88.1, 1.6, 0.5, DK, 0.6, (246, 246, 244), 1)                                         # kufer (bialy)
box(19.6, 83.0, 4.0, 1.4, DK, 0.6, (248, 248, 250), 1); box(18.1, 78.2, 1.0, 1.6, DK, 0.85, (248, 248, 250), 1)   # lazienka pietra: wanna, umywalka
box(18.1, 74.8, 0.9, 0.7, DK, 0.45, (248, 248, 250), 1)                                       # WC pietra
for _bx, _bz in ((18.1, 87.6), (19.1, 88.0), (20.3, 87.6)): box(_bx, _bz, 0.9, 0.8, DK, 0.7, (186, 150, 108), 1)   # kartony w garderobie
box(18.0, 85.5, 0.6, 3.0, DK, 1.7, (246, 246, 244), 1)                                         # regal w garderobie (bialy)

human_scale(_HS0)
def _mz(z, x, up):
    """wyposazenie ustawione wg starego ukladu wierszy (2.14.45: sciana pln. w wierszu 30) -> nowy uklad (sciana pln. w wierszu 29, wiersze wg osi projektu)"""
    if not up:
        if x < 28.0: return z - 2.0 if z <= 62.0 else (60.0 + (z - 62.0) * 20.0 / 18.0 if z < 80.0 else z)     # salon, jadalnia, kuchnia o rzad dluzsze
        return z - 2.0 if z <= 82.0 else (80.0 + (z - 82.0) * 8.0 / 6.0 if z < 88.0 else z)                    # gabinet, kotlownia, klatka o rzad na polnoc, garaz o rzad dluzszy
    if x < 27.0: return z - 2.0 if z <= 74.0 else (72.0 + (z - 74.0) * 2.0 if z < 76.0 else z)                 # 2/07 na polnoc, WC 2/06 dwa rzedy
    if z <= 62.0: return z - 2.0
    if z <= 72.0: return 60.0 + (z - 62.0) * 1.2                                                               # 2/08 o rzad dluzszy
    return z - 2.0 if 76.0 < z <= 80.0 else z
for _i in range(_HS0, len(DECO)):
    _e = list(DECO[_i]); _hx = _e[1] - SXM; _up = (_e[2] - (_e[5] if _e[0] == 'O' else 0.0)) >= DK - 0.3
    if not (13.0 <= _hx <= 42.0 and 56.0 <= _e[3] <= 97.0): continue
    if _e[0] == 'B' and abs(_e[6]) > 6.0:
        _a, _b = _mz(_e[3] - _e[6] / 2, _hx, _up), _mz(_e[3] + _e[6] / 2, _hx, _up); _e[3], _e[6] = (_a + _b) / 2, _b - _a
    else: _e[3] = _mz(_e[3], _hx, _up)
    DECO[_i] = tuple(_e)
# furtka (cale pole 13 = 0,72 m): slupki na krawedziach pola (nie zwezaja przejscia), wysokosc jak panel z cokolem
for _px in (26.0 + 0.05, 28.0 - 0.05): box(_px, 109.0, 0.10, 0.10, 0.0, (0.25 + 1.53 + 0.1) * K_, (40, 44, 50), 1)

# brama frontowa 4 m (pola 14-19 = 4,32 m): slupki po bokach skrzydel (2/3 + 1/3)
_GPOST = (0.25 + 1.53 + 0.1) * K_
for _px in (28.0 + 0.22, 40.0 - 0.22): box(_px, 109.0, 0.44, 0.1 * K_, 0.0, _GPOST, (40, 44, 50))
# ---- pojemniki na odpady (240 l: 0,58 x 0,73 x 1,07 m) rzedem przy wschodnim plocie, tuz za brama wjazdowa: 3 brazowe, 2 czarne, zolty, zielony
for _i, _c in enumerate(((126, 66, 46), (126, 66, 46), (126, 66, 46), (46, 48, 52), (46, 48, 52), (232, 194, 40), (52, 120, 66))):   # kolory wg zdjecia (brazowe przy bramie)
    _bz = 109.0 - 0.12 * K_ - 0.29 * K_ - _i * 0.64 * K_                           # od plotu frontowego na polnoc
    _bx = XE(_bz) - 0.95 * K_ - SXM                                               # 0,6 m od plotu
    box(_bx, _bz, 0.73 * K_, 0.58 * K_, 0.05 * K_, 0.95 * K_, _c, 1)                    # korpus
    box(_bx, _bz, 0.78 * K_, 0.62 * K_, 1.0 * K_, 0.06 * K_, tuple(int(c * 0.78) for c in _c))   # pokrywa
    box(_bx - 0.38 * K_, _bz, 0.04 * K_, 0.4 * K_, 0.9 * K_, 0.05 * K_, tuple(min(255, int(c * 1.15)) for c in _c))   # uchwyt od strony przejscia
    for _wz in (-0.22, 0.22): box(_bx + 0.3 * K_, _bz + _wz * K_, 0.1 * K_, 0.06 * K_, 0.0, 0.2 * K_, (24, 24, 26))   # kolka

# ---- przy plocie frontowym: roslina pnaca na panelu na wschod od bramy, zolta skrzynka gazowa w linii tego panelu, swierki
R_ = lambda v: v * K_
abox = lambda xa, z, w, d, y, h, col, fl=0: box(xa - SXM, z, w, d, y, h, col, fl)
def aell(xa, y, z, rx, ry, rz, col): DECO.append(('O', xa, y, z, rx, ry, rz, col, 0, (0, 0, 0)))
def acone(xa, z, r0, r1, y, h, col, fl=0): DECO.append(('C', xa, y, z, r0, h, r1, col, fl, (0, 0, 0)))
_x0p, _x1p = 40.0 + SXM + 0.3, XE(FZL) - 0.4                                     # panel od slupka bramy do naroznika
GASX = 72.2
abox(GASX, FZL, R_(0.6), R_(0.32), 0.0, R_(0.78), (236, 196, 30), 1)                      # skrzynka gazowa (zolta)
abox(GASX, FZL, R_(0.64), R_(0.36), R_(0.78), R_(0.05), (210, 170, 24)); abox(GASX, FZL + R_(0.165), R_(0.5), 0.05, R_(0.1), R_(0.6), (220, 180, 26))
abox(GASX + R_(0.18), FZL + R_(0.17), R_(0.05), 0.06, R_(0.4), R_(0.05), (60, 60, 64))      # zamek
_k = 0
_xx = _x0p
while _xx < _x1p:
    for _j in range(5):
        _yy = R_(0.35 + _j * 0.34)
        if abs(_xx - GASX) < R_(0.45) and _yy < R_(1.0): continue
        _r = R_(0.17 + ((_k * 7) % 5) * 0.025); _k += 1
        aell(_xx, _yy, FZL + R_(0.06) * (1 if _k % 2 else -1), _r, _r * 0.85, R_(0.12), ((44, 96, 50), (58, 116, 58), (36, 84, 44))[_k % 3])
    _xx += R_(0.3)
def spruce(xa, z, H):
    """swierk (choinka) H m: pien z kolizja, stozkowe pietra igliwia"""
    abox(xa, z, R_(0.12), R_(0.12), 0.0, R_(0.6), (92, 66, 46), 1)
    for _t in range(5):
        _y = R_(0.25 + _t * (H - 0.3) / 5.6); _rb = R_(0.42 * H * (1 - _t / 5.5))
        acone(xa, z, _rb, _rb * 0.18, _y, R_((H - 0.3) / 3.2), ((40, 84, 52), (34, 76, 46))[_t % 2])
spruce(SP1[0], SP1[1], 2.6)                                                        # za roslina pnaca, przy koszach
spruce(SP2[0], SP2[1], 2.4)                                                        # z lewej strony furtki (od ogrodu), przy plocie

# ---- tyl dzialki (wymiary realne, m * K_; wsp. bezwzgl. starej ramki) wg zdjec
BLK, CON = (28, 30, 34), (176, 176, 172)
_gx0, _gx1, _gz = GX0 - SXM, GX1 - SXM, GZ
for _px in (_gx0 + 0.22, _gx1 - 0.22): box(_px, _gz, 0.44, R_(0.1), 0.0, _GPOST, (40, 44, 50))      # slupki bramy tylnej (bez kolizji - boty sie nie klinuja)
# latarnia uliczna za plotem, na zachod od bramy (wysoki slup z wysiegnikiem)
abox(LAMP[0], LAMP[1], R_(0.16), R_(0.16), 0.0, R_(6.2), (200, 202, 206), 1)
for _k in range(6): abox(LAMP[0] + R_(0.12 * _k), LAMP[1], R_(0.14), R_(0.08), R_(6.2 + 0.06 * _k - 0.012 * _k * _k), R_(0.08), (200, 202, 206))
aell(LAMP[0] + R_(0.78), R_(6.15), LAMP[1], R_(0.2), R_(0.1), R_(0.14), (90, 92, 96)); aell(LAMP[0] + R_(0.8), R_(6.08), LAMP[1], R_(0.14), R_(0.06), R_(0.1), (255, 246, 210))
# tylna furtka: slupki jak z przodu
_wx0 = 2.0 * WKC; _wz = 2.0 * WKR + 1.0
for _px in (_wx0 + 0.05, _wx0 + 2.0 - 0.05): abox(_px, _wz, 0.10, 0.10, 0.0, _GPOST, (40, 44, 50), 1)
# dwie pelne palety kostki brukowej azurowej (foliowane, niebiesko-biala tasma bez napisow) i kilka luzem
for _px, _pz in PAVS:
    abox(_px, _pz, R_(1.2), R_(1.0), 0.0, R_(0.14), (180, 150, 104), 1)
    abox(_px, _pz, R_(1.16), R_(0.96), R_(0.14), R_(0.9), (150, 150, 148), 1)
    for _i in range(4):
        for _j in range(3): abox(_px + R_(-0.42 + _i * 0.28), _pz + R_(-0.3 + _j * 0.3), R_(0.12), R_(0.12), R_(1.035), R_(0.02), (70, 70, 72))   # otwory ażurowe na wierzchu
    abox(_px, _pz, R_(1.19), R_(0.99), R_(0.82), R_(0.12), (36, 92, 190)); abox(_px, _pz, R_(1.195), R_(0.995), R_(0.86), R_(0.025), (240, 242, 246))
    abox(_px, _pz, R_(1.18), R_(0.98), R_(0.14), R_(0.68), (220, 226, 232))                     # folia (jasna)
for _i, (_ox, _oz) in enumerate(((-0.6, 1.0), (-0.1, 1.15), (0.5, 1.05))):
    abox(PAVS[0][0] + R_(_ox), PAVS[0][1] + R_(_oz), R_(0.6), R_(0.4), 0.0, R_(0.08), (150, 150, 148))
    for _k in range(3): abox(PAVS[0][0] + R_(_ox - 0.18 + _k * 0.18), PAVS[0][1] + R_(_oz), R_(0.1), R_(0.1), R_(0.08), R_(0.005), (70, 70, 72))
# betoniarka (realistyczna): rama A z kolami, beben gruszka z wiencem, silnik z boku, kolo obrotu; obok czarne wiadro
_mx, _mz, ORG = MIXP[0], MIXP[1], (238, 132, 96)
for _sg in (-1, 1):
    abox(_mx + _sg * R_(0.32), _mz + R_(0.15), R_(0.05), R_(0.05), R_(0.2), R_(0.75), ORG, 1)
    abox(_mx + _sg * R_(0.32), _mz - R_(0.35), R_(0.05), R_(0.05), 0.0, R_(0.95), ORG)
    aell(_mx + _sg * R_(0.4), R_(0.16), _mz + R_(0.25), R_(0.04), R_(0.16), R_(0.16), (30, 30, 32))      # kola
abox(_mx, _mz + R_(0.25), R_(0.8), R_(0.04), R_(0.14), R_(0.04), ORG); abox(_mx, _mz - R_(0.05), R_(0.7), R_(0.06), R_(0.92), R_(0.06), ORG)
acone(_mx, _mz, R_(0.18), R_(0.4), R_(0.75), R_(0.25), ORG); aell(_mx, R_(1.08), _mz, R_(0.4), R_(0.22), R_(0.4), ORG)
acone(_mx, _mz, R_(0.38), R_(0.2), R_(1.15), R_(0.28), ORG); acone(_mx, _mz, R_(0.17), R_(0.15), R_(1.43), R_(0.05), (40, 40, 44))
acone(_mx, _mz, R_(0.42), R_(0.42), R_(1.02), R_(0.05), (200, 110, 80))                            # wieniec zebaty
abox(_mx - R_(0.36), _mz - R_(0.05), R_(0.14), R_(0.34), R_(0.7), R_(0.42), (54, 56, 60), 1)      # silnik
abox(_mx - R_(0.44), _mz - R_(0.05), R_(0.02), R_(0.2), R_(0.84), R_(0.12), (200, 202, 206))
aell(_mx + R_(0.42), R_(0.95), _mz, R_(0.02), R_(0.14), R_(0.14), ORG)                              # kolo obrotu bebna
acone(_mx + R_(0.15), _mz + R_(0.45), R_(0.13), R_(0.17), 0.0, R_(0.28), (24, 24, 26)); acone(_mx + R_(0.15), _mz + R_(0.45), R_(0.15), R_(0.15), R_(0.2), R_(0.02), (170, 172, 170))
# dwa rzedy paneli PV po 3 na uchwytach na ziemi (aluminiowe trojkaty na paletach), pochylone ok. 30 st. na poludnie
PVC, PVF = (22, 30, 52), (190, 194, 200)
for _z in PVRZ:
    abox(PVX, _z + R_(0.5), R_(3.6), R_(1.0), 0.0, R_(0.12), (170, 140, 98))                         # palety pod stelazem
    for _i in range(3):
        _cx = PVX + R_(-1.16 + 1.16 * _i)
        for _q in range(6): abox(_cx, _z + R_(0.25 * _q), R_(1.12), R_(0.25), R_(0.3 + 0.145 * (5 - _q)), R_(0.04), PVC)
        abox(_cx, _z + R_(0.75), R_(1.13), R_(1.5), R_(0.3 + 0.145 * 2.5) - R_(0.01), R_(0.005), (60, 70, 96))
    for _i in range(4):
        _ux = PVX + R_(-1.74 + 1.16 * _i)
        abox(_ux, _z, R_(0.04), R_(0.04), 0.0, R_(1.05), PVF, 1); abox(_ux, _z + R_(1.45), R_(0.04), R_(0.04), 0.0, R_(0.35), PVF)
        abox(_ux, _z + R_(0.72), R_(0.04), R_(1.5), R_(0.12), R_(0.04), PVF)
        for _q in range(5): abox(_ux, _z + R_(0.15 + 0.3 * _q), R_(0.04), R_(0.3), R_(0.32 + 0.145 * (4.5 - _q * 1.2)), R_(0.04), PVF)
# duza sosna przy plocie polnocnym (na kopcu ziemi), miedzy brama a tunelem
_sx, _sz = PINE
aell(_sx, 0.0, _sz, R_(2.2), R_(0.5), R_(1.8), (112, 86, 62))
abox(_sx, _sz, R_(0.34), R_(0.34), 0.0, R_(3.4), (110, 76, 52), 1)
for _cx, _cy, _cz, _rx, _ry, _col in ((0, 2.4, 0, 2.3, 1.2, (44, 88, 54)), (-0.9, 3.4, 0.4, 1.7, 1.0, (40, 82, 50)), (0.8, 3.6, -0.3, 1.6, 1.0, (48, 94, 56)),
                                      (0.1, 4.6, 0.1, 1.5, 0.9, (52, 98, 56)), (-0.3, 5.5, -0.2, 1.1, 0.7, (150, 132, 62)), (0.5, 5.3, 0.4, 0.9, 0.6, (176, 140, 56)), (1.6, 2.6, 0.6, 1.0, 0.7, (40, 84, 50))):
    aell(_sx + R_(_cx), R_(_cy), _sz + R_(_cz), R_(_rx), R_(_ry), R_(_rx * 0.9), _col)
# tunel foliowy z pomidorami (6 x 2,5 m, wys. ok. 2 m): luk z pasow folii, sciany boczne z kolizja (zajmuja pola), wejscie od wschodu otwarte
FOIL, HOOP = (70, 150, 110), (200, 204, 200)
_tc, _hw, _th = (TUN_Z0 + TUN_Z1) / 2, (TUN_Z1 - TUN_Z0) / 2, R_(2.0)
_xm, _L = (TUN_X0 + TUN_X1) / 2, TUN_X1 - TUN_X0
_seg = 10
for _i in range(_seg):
    _a0, _a1 = -_hw + _i * 2 * _hw / _seg, -_hw + (_i + 1) * 2 * _hw / _seg
    _y0, _y1 = (_th * math.sqrt(max(0.0, 1 - (_a / _hw) ** 2)) for _a in (_a0, _a1))
    _lo, _hi = min(_y0, _y1), max(_y0, _y1)
    _wall = _i in (0, _seg - 1)
    if _wall: _lo = 0.0                                                                   # dolne sciany (z kolizja)
    _zc = _tc + (_a0 + _a1) / 2
    abox(_xm, _zc, _L, _a1 - _a0 + (0.6 - (_a1 - _a0) if _wall else 0.0), _lo, max(_hi - _lo, 0.12), FOIL, (1 if _wall else 0) | 16)
    abox(TUN_X0 + 0.3, _zc, 0.6, _a1 - _a0, 0.0 if _wall else _lo * 0.0, _hi if _i else _hi, FOIL, (1 if _wall else 0) | 16)   # sciana zachodnia (zamknieta)
    if abs((_a0 + _a1) / 2) > 0.5 * K_ or _lo > R_(1.9): abox(TUN_X1 - 0.3, _zc, 0.6, _a1 - _a0, _lo if abs((_a0 + _a1) / 2) <= 0.5 * K_ else 0.0, _hi - (_lo if abs((_a0 + _a1) / 2) <= 0.5 * K_ else 0.0), FOIL, 16)   # sciana wsch. z wejsciem (bez kolizji)
    for _hx in range(5): abox(TUN_X0 + 0.6 + _hx * (_L - 1.2) / 4, _zc, 0.12, _a1 - _a0, _hi - 0.06, 0.1, HOOP)   # luki stelaza
abox(TUN_X1 - 0.3, _tc, R_(1.0), 0.1, R_(1.85), R_(0.08), HOOP)                                  # nadproze wejscia
for _row in (-1, 1):                                                                         # dwa rzedy krzakow pomidorow na palikach
    for _k in range(8):
        _px, _pz = TUN_X0 + 1.6 + _k * (_L - 3.2) / 7, _tc + _row * R_(0.72)
        abox(_px, _pz, 0.06, 0.06, 0.0, R_(1.5), (150, 124, 84))
        for _j, (_yy, _rr) in enumerate(((0.45, 0.28), (0.85, 0.26), (1.2, 0.2))): aell(_px + R_(0.03 * _j), R_(_yy), _pz, R_(_rr), R_(_rr * 0.8), R_(_rr * 0.9), ((48, 112, 48), (58, 126, 54), (42, 100, 44))[_j])
        for _j in range(4): aell(_px + R_(0.16 * (1 if _j % 2 else -1)), R_(0.4 + 0.22 * _j), _pz + R_(0.12 * (1 if _j < 2 else -1)), R_(0.05), R_(0.05), R_(0.05), (214, 40, 36) if _j != 2 else (236, 120, 40))
# altana: niska scianka dookola (kucajacy schowany, stojacy wystaje i strzela - wysokosc wg postaci, nie skali domu),
# wejscie od zachodu (od plotu: z domku i z domu go nie widac), slupy w rogach i w polowie dluzszych bokow, dach dwuspadowy z dachowka jak na domu (od gory tez oslania)
_ax0, _ax1 = ALT_X0, ALT_X0 + ALT_W
_az0, _az1 = ALT_C[1] - ALT_D / 2, ALT_C[1] + ALT_D / 2
_AW, _AT, _AH = (232, 226, 214), R_(0.12), R_(1.40)                          # scianka: jasne drewno, grubosc, wysokosc 1,40 m (kucajacy 1,25 m schowany, oczy stojacego 1,65 m nad nia)
_ROOF_Y = R_(2.25); _GAP = R_(1.5)
_AWOOD = (150, 112, 74)
abox((_ax0 + _ax1) / 2, _az0 + _AT / 2, ALT_W, _AT, 0.0, _AH, _AW, 1)                                  # pld.
abox((_ax0 + _ax1) / 2, _az1 - _AT / 2, ALT_W, _AT, 0.0, _AH, _AW, 1)                                  # pln.
abox(_ax1 - _AT / 2, ALT_C[1], _AT, ALT_D, 0.0, _AH, _AW, 1)                                           # wsch. (od strony sosny i ogrodu)
_ew = (ALT_D - _GAP) / 2                                                                                # zach. (od plotu, oslonieta): dwa kawalki i wejscie
abox(_ax0 + _AT / 2, _az0 + _ew / 2, _AT, _ew, 0.0, _AH, _AW, 1); abox(_ax0 + _AT / 2, _az1 - _ew / 2, _AT, _ew, 0.0, _AH, _AW, 1)
_NB = R_(0.5)                                                                                         # niewidoczny pas kolizji 0,5 m wzdluz scianek: boty omijaja altane i wchodza wejsciem
for _cx, _cz, _w, _d in (((_ax0 + _ax1) / 2, _az0 + _AT / 2, ALT_W, _NB), ((_ax0 + _ax1) / 2, _az1 - _AT / 2, ALT_W, _NB), (_ax1 - _AT / 2, ALT_C[1], _NB, ALT_D),
                         (_ax0 + _AT / 2, _az0 + _ew / 2, _NB, _ew), (_ax0 + _AT / 2, _az1 - _ew / 2, _NB, _ew)):
    abox(_cx, _cz, _w, _d, 0.0, _AH, (0, 0, 0), 1 | 64)
for _x0, _z0, _w, _d in ((_ax0, _az0, ALT_W, _AT), (_ax0, _az1 - _AT, ALT_W, _AT), (_ax1 - _AT, _az0, _AT, ALT_D)):
    abox(_x0 + _w / 2, _z0 + _d / 2, _w + R_(0.04), _d + R_(0.04), _AH, R_(0.04), _AWOOD)                            # parapet
for _px in (_ax0 + R_(0.07), (_ax0 + _ax1) / 2, _ax1 - R_(0.07)):
    for _pz in (_az0 + R_(0.07), _az1 - R_(0.07)):
        abox(_px, _pz, R_(0.14), R_(0.14), 0.0, _ROOF_Y, _AWOOD, 1)                                              # slupy
abox((_ax0 + _ax1) / 2, _az0 + R_(0.07), ALT_W, R_(0.12), _ROOF_Y - R_(0.15), R_(0.15), _AWOOD); abox((_ax0 + _ax1) / 2, _az1 - R_(0.07), ALT_W, R_(0.12), _ROOF_Y - R_(0.15), R_(0.15), _AWOOD)   # oczepy
abox(_ax0 + R_(0.07), ALT_C[1], R_(0.12), ALT_D, _ROOF_Y - R_(0.15), R_(0.15), _AWOOD); abox(_ax1 - R_(0.07), ALT_C[1], R_(0.12), ALT_D, _ROOF_Y - R_(0.15), R_(0.15), _AWOOD)
_ARISE = R_(0.9)
gable((_ax0 + _ax1) / 2 - SXM, ALT_C[1], ALT_W, ALT_D, _ROOF_Y, _ARISE, 1)                               # dach dwuspadowy z ta sama dachowka co dom (kalenica wschod-zachod)
for _i in range(8):                                                                                     # pod dachowka: deskowanie (zatrzymuje kule i wzrok z gory, od spodu jasny sufit)
    _u0, _u1 = ALT_D / 2 * _i / 8, ALT_D / 2 * (_i + 1) / 8
    _yt = _ROOF_Y + _ARISE * (1 - _u1 / (ALT_D / 2)) - R_(0.03)
    for _sg in (-1, 1):
        abox((_ax0 + _ax1) / 2, ALT_C[1] + _sg * (_u0 + _u1) / 2, ALT_W, _u1 - _u0 + R_(0.02), _yt - R_(0.05), R_(0.05), (246, 242, 234))
abox(_ax0 + ALT_W * 0.5, _az1 - R_(0.45), R_(1.6), R_(0.4), 0.0, R_(0.45), _AWOOD)                     # lawka pod sciana pld. (bez kolizji, wnetrze zostaje wolne)
# dwa domki na narzedzia (zielone, foliowe, zamkniete) i skrzynie podwyzszane z truskawkami
for _hx, _hz in SHEDS:
    abox(_hx, _hz, R_(2.0), R_(2.5), 0.0, R_(1.25), (54, 120, 90), 1)
    for _i in range(6):
        _a = -1.0 + (_i + 0.5) / 3.0; _y = 1.25 + 0.75 * math.sqrt(max(0.0, 1 - _a * _a))
        abox(_hx - R_(1.0) + R_(2.0) * (_i + 0.5) / 6, _hz, R_(2.0) / 6 + 0.02, R_(2.5), R_(1.25), R_(_y - 1.25), (60, 130, 96))
    abox(_hx, _hz + R_(1.26), R_(0.9), 0.06, R_(0.1), R_(1.5), (44, 100, 74)); abox(_hx, _hz + R_(1.27), 0.04, 0.06, R_(0.1), R_(1.5), (210, 210, 206))   # wejscie z zamkiem
for _bx, _bz in BEDS:
    abox(_bx, _bz, R_(2.5), R_(1.0), 0.0, R_(0.4), (150, 110, 70), 1); abox(_bx, _bz, R_(2.4), R_(0.9), R_(0.4), 0.04, (84, 60, 42))
    for _i in range(6):
        for _j in (-1, 1):
            _px, _pz = _bx + R_(-1.0 + _i * 0.4), _bz + R_(0.22 * _j)
            aell(_px, R_(0.46), _pz, R_(0.13), R_(0.07), R_(0.12), (54, 122, 52))
            for _f, (_ox, _oz) in enumerate(((0.06, 0.07), (-0.07, 0.04), (0.02, -0.08))): aell(_px + R_(_ox), R_(0.42), _pz + R_(_oz), R_(0.035), R_(0.042), R_(0.035), (226, 30, 40) if _f != 2 else (240, 70, 60))   # owoce
# polna sciezka (ziemia, bez trawy, szer. ok. 1 m) od Vectry przez pergole do tylnej furtki; trawy ozdobne po bokach na srodku dzialki;
# kopiec scietych miskantow z paletami, mala sosna
for _fx, _fz in FIELD: abox(_fx, _fz, R_(1.0), R_(1.0), 0.0, 0.07, (126, 102, 74))   # nad trawnikiem (trawa na 0,012 m)
for _i in range(6, len(FIELD) - 6, 11):
    _fx, _fz = FIELD[_i]; _nx, _nz = FIELD[_i + 1]
    _l = max(math.hypot(_nx - _fx, _nz - _fz), 1e-3); _ox, _oz = -(_nz - _fz) / _l, (_nx - _fx) / _l
    if not (-90.0 < _fz < 20.0): continue
    for _sg in (-1, 1):
        if (_i + _sg) % 3 == 0: continue
        _px, _pz = _fx + _ox * _sg * R_(1.3), _fz + _oz * _sg * R_(1.3)
        if any(abs(_px - _bx) < R_(1.8) and abs(_pz - _bz) < R_(1.1) for _bx, _bz in BEDS) or math.hypot(_px - RPINE[0], _pz - RPINE[1]) < R_(1.6): continue
        aell(_px, R_(0.35), _pz, R_(0.4), R_(0.5), R_(0.4), (184, 160, 110))
        for _j in range(4): aell(_px + R_(0.15 * (_j - 1.5)), R_(0.95 + 0.08 * (_j % 2)), _pz + R_(0.1 * (1 if _j % 2 else -1)), R_(0.05), R_(0.16), R_(0.05), (232, 222, 200))
aell(HEAP[0], 0.0, HEAP[1], R_(2.2), R_(0.9), R_(1.6), (176, 150, 104))
for _i, (_ox, _oz) in enumerate(((-2.6, 1.4), (-1.2, 1.9), (0.4, 2.1))):
    abox(HEAP[0] + R_(_ox), HEAP[1] + R_(_oz), R_(1.2), R_(0.8), 0.0, R_(0.14), (160, 126, 84))
    for _k in range(5): abox(HEAP[0] + R_(_ox - 0.48 + _k * 0.24), HEAP[1] + R_(_oz), R_(0.1), R_(0.8), R_(0.14), R_(0.02), (176, 140, 96))
abox(RPINE[0], RPINE[1], R_(0.2), R_(0.2), 0.0, R_(0.6), (100, 74, 52), 1)
solid_disc(RPINE[0], RPINE[1], R_(1.05), R_(2.1))                                 # gesta sosna: nie da sie w nia wejsc; igliwie (bryla) zatrzymuje wzrok i kule - mozna sie za nia schowac
aell(RPINE[0], R_(1.2), RPINE[1], R_(1.3), R_(1.1), R_(1.2), (40, 86, 54)); aell(RPINE[0] + R_(0.3), R_(1.8), RPINE[1] - R_(0.2), R_(0.9), R_(0.7), R_(0.8), (46, 94, 58))
# garaz (budynek gospodarczy): sciany na polach obwodu (z kolizja), otwory: brama garazowa od pln. (pola 5-8), drzwi od pld. (pole 6), okno od pld. (pola 2-3)
GW, SHH, SHC = 0.8, R_(2.4), (232, 226, 214)
_c0, _r0 = int(SH_X0 // 2), int(SH_Z0 // 2)
def shwall(axis, fixed, a, b, holes=()):
    """sciana garazu wzdluz osi (x: stale z, z: stale x) przez pola a..b, z pominieciem pol w holes"""
    for c in range(a, b + 1):
        if c in holes: continue
        if axis == 'x': abox(2.0 * c + 1.0, fixed, 2.0, GW, 0.0, SHH, SHC, 1)
        else: abox(fixed, 2.0 * c + 1.0, GW, 2.0, 0.0, SHH, SHC, 1)
shwall('x', SH_Z0 + GW / 2, _c0, _c0 + 7, holes=(_c0 + 2, _c0 + 3, _c0 + 4, _c0 + 5))      # polnocna z brama
shwall('x', SH_Z0 + SHD - GW / 2, _c0, _c0 + 7)                                             # poludniowa pelna
_ew = SH_X0 + SHW - GW / 2                                                                  # sciana wschodnia: okno blizej polnocy (wiersze 1-2), drzwi blizej poludnia (wiersz 6)
shwall('z', SH_X0 + GW / 2, _r0, _r0 + 7); shwall('z', _ew, _r0, _r0 + 7, holes=(_r0 + 1, _r0 + 2, _r0 + 6))
for _rr in (_r0 + 1, _r0 + 2):                                                             # okno: podmurowka, nadproze, szyba (rozbijalna)
    abox(_ew, 2.0 * _rr + 1.0, GW, 2.0, 0.0, R_(1.0), SHC, 1); abox(_ew, 2.0 * _rr + 1.0, GW, 2.0, R_(1.9), SHH - R_(1.9), SHC, 1)
abox(_ew, 2.0 * (_r0 + 2), 0.1, 4.0, R_(1.0), R_(0.9), (150, 190, 220), 4)
abox(_ew, 2.0 * (_r0 + 2), GW + 0.1, 4.2, R_(1.0) - 0.08, 0.08, (60, 64, 72)); abox(_ew, 2.0 * (_r0 + 2), GW + 0.1, 0.1, R_(1.0), R_(0.9), (60, 64, 72))
abox(_ew, 2.0 * (_r0 + 6) + 1.0, GW, 2.0, R_(2.1), SHH - R_(2.1), SHC)                   # nadproze drzwi (bez kolizji)
abox(2.0 * (_c0 + 2) + 4.0, SH_Z0 + GW / 2, 8.0, GW, R_(2.15), SHH - R_(2.15), SHC)   # nadproze bramy
gable(SH_X0 + SHW / 2 - SXM, SH_Z0 + SHD / 2, SHW + R_(0.4), SHD + R_(0.4), SHH, R_(1.1), 1, ROOF)
abox(SH_X0 + SHW / 2, SH_Z0 + SHD / 2, SHW - 2 * GW, SHD - 2 * GW, 0.0, 0.1, (150, 150, 146))   # posadzka betonowa
# warsztat przy scianie zachodniej: stol warsztatowy (stalowy, ciemny blat), imadlo, tablica z narzedziami, polka z pudlami
_wx = SH_X0 + GW + R_(0.32)
_wz0, _wz1 = SH_Z0 + GW + R_(0.4), SH_Z0 + SHD - GW - R_(0.6)
abox(_wx, (_wz0 + _wz1) / 2, R_(0.62), _wz1 - _wz0, R_(0.86), R_(0.05), (54, 56, 60), 1)
for _lz in (_wz0 + 0.3, _wz1 - 0.3): abox(_wx, _lz, R_(0.55), 0.12, 0.0, R_(0.86), (110, 112, 118))
abox(_wx, (_wz0 + _wz1) / 2, R_(0.55), _wz1 - _wz0 - 0.6, R_(0.18), R_(0.03), (110, 112, 118))
abox(_wx + R_(0.12), _wz0 + R_(0.5), R_(0.18), R_(0.14), R_(0.91), R_(0.12), (40, 90, 160)); abox(_wx + R_(0.2), _wz0 + R_(0.5), R_(0.06), R_(0.2), R_(0.96), R_(0.03), (180, 182, 186))   # imadlo
abox(SH_X0 + GW + 0.03, (_wz0 + _wz1) / 2, 0.04, _wz1 - _wz0, R_(1.05), R_(0.9), (206, 206, 200))      # perforowana tablica
_tx = SH_X0 + GW + 0.1
for _k, (_dz, _y, _h, _d, _c) in enumerate(((0.3, 1.5, 0.3, 0.04, (150, 110, 70)), (0.32, 1.75, 0.04, 0.12, (60, 60, 64)), (0.7, 1.35, 0.25, 0.03, (200, 30, 30)),
                                             (0.85, 1.35, 0.25, 0.03, (230, 190, 30)), (1.0, 1.35, 0.25, 0.03, (40, 120, 200)), (1.3, 1.25, 0.5, 0.25, (190, 192, 196)),
                                             (1.3, 1.65, 0.14, 0.06, (20, 20, 22)), (1.7, 1.4, 0.22, 0.05, (170, 172, 178)), (1.85, 1.4, 0.18, 0.04, (170, 172, 178)),
                                             (2.0, 1.4, 0.14, 0.03, (170, 172, 178)), (2.35, 1.3, 0.22, 0.16, (230, 120, 20)), (2.35, 1.52, 0.1, 0.06, (40, 40, 44)))):
    abox(_tx, _wz0 + R_(_dz), 0.12, R_(_d), R_(_y), R_(_h), _c)                                         # mlotek, pila, srubokrety, klucze, wiertarka
abox(SH_X0 + GW + R_(0.15), (_wz0 + _wz1) / 2, R_(0.3), _wz1 - _wz0, R_(2.05), R_(0.03), (190, 192, 196))   # polka
for _k in range(4): abox(SH_X0 + GW + R_(0.15), _wz0 + R_(0.35 + _k * 0.6), R_(0.28), R_(0.4), R_(2.08), R_(0.25), ((60, 110, 180), (200, 60, 40), (90, 90, 96), (230, 190, 40))[_k])
# Fiat 500 (mietowy) we wschodniej czesci garazu na wprost bramy, przodem do bramy (pln.): 3,57 x 1,63 x 1,49 m
MINT, CHR, GLS, TYR = (156, 214, 196), (208, 212, 216), (40, 52, 62), (22, 22, 24)
_fx, _fz = SH_X0 + 2.0 * 6 - R_(0.15) - R_(0.88), SH_Z0 + SHD / 2                 # na wprost bramy (pola 2-5), przy jej wschodniej krawedzi z ok. 15 cm zapasu - musial wjechac
for _sx in (-1, 1):
    for _sz in (-1, 1):
        aell(_fx + _sx * R_(0.7), R_(0.29), _fz + _sz * R_(1.15), R_(0.09), R_(0.29), R_(0.29), TYR); aell(_fx + _sx * R_(0.74), R_(0.29), _fz + _sz * R_(1.15), R_(0.05), R_(0.17), R_(0.17), CHR)
abox(_fx, _fz, R_(1.56), R_(3.0), R_(0.22), R_(0.5), MINT, 1)                                    # nadwozie
aell(_fx, R_(0.55), _fz - R_(1.45), R_(0.78), R_(0.33), R_(0.32), MINT); aell(_fx, R_(0.55), _fz + R_(1.45), R_(0.78), R_(0.33), R_(0.28), MINT)   # zaokraglony przod i tyl
aell(_fx, R_(0.72), _fz - R_(1.05), R_(0.76), R_(0.16), R_(0.6), MINT)                           # maska
aell(_fx, R_(1.06), _fz + R_(0.25), R_(0.72), R_(0.43), R_(1.15), GLS)                           # szyby
abox(_fx, _fz + R_(0.3), R_(1.3), R_(1.45), R_(1.36), R_(0.12), MINT)                           # dach
for _sx in (-1, 1):
    aell(_fx + _sx * R_(0.52), R_(0.72), _fz - R_(1.62), R_(0.11), R_(0.11), R_(0.05), CHR); aell(_fx + _sx * R_(0.52), R_(0.72), _fz - R_(1.65), R_(0.08), R_(0.08), R_(0.03), (248, 248, 236))   # okragle reflektory
    aell(_fx + _sx * R_(0.55), R_(0.82), _fz + R_(1.66), R_(0.07), R_(0.1), R_(0.03), (200, 24, 30))            # lampy tylne
    aell(_fx + _sx * R_(0.82), R_(0.95), _fz - R_(0.45), R_(0.06), R_(0.05), R_(0.1), MINT)                    # lusterka
abox(_fx, _fz - R_(1.72), R_(1.4), R_(0.08), R_(0.25), R_(0.14), CHR); abox(_fx, _fz + R_(1.72), R_(1.4), R_(0.08), R_(0.25), R_(0.14), CHR)   # zderzaki
abox(_fx, _fz - R_(1.7), R_(0.5), R_(0.04), R_(0.55), R_(0.03), CHR); aell(_fx, R_(0.6), _fz - R_(1.73), R_(0.05), R_(0.05), R_(0.02), (200, 30, 40))   # wasy i znaczek


# ---- nawierzchnie: ulica (asfalt) przed plotem i polna droga za tylna brama
box((2.0 * XLO + 2.0 * XHI) / 2 - SXM, (110.0 + 2.0 * (ZHI - 1)) / 2, 2.0 * (XHI - XLO - 2), 2.0 * (ZHI - 56), 0.0, 0.02, (88, 90, 94))
for _c in range(XLO + 1, XHI - 1):
    _r1 = max([r for r in range(ZLO, 55) if ROADC(_c, r)], default=ZLO)
    box(2.0 * _c + 1.0 - SXM, (2.0 * (ZLO + 1) + 2.0 * (_r1 + 1)) / 2, 2.02, 2.0 * (_r1 - ZLO), 0.0, 0.02, (122, 100, 74))
# furtka tuz obok szerokiej bramy: boty ida brama, nie pchaja sie przez furtke (gracz moze); pas, w ktorym lezy otwarte zachodnie skrzydlo bramy, tez omijaja
for _c, _r in [(13 + SX, 54)] + [(14 + SX, _r) for _r in range(50, 54)]:
    DECO.append(('N', 2.0 * _c + 1.0, 0.0, 2.0 * _r + 1.0, 0.1, 0.1, 0.1, (0, 0, 0), 0, (0, 0, 0)))
DECO.append(('W', SH_X0 - 3.0, 0.0, SH_Z0 + SHD + 3.0, 0.1, 0.1, 0.1, (0, 0, 0), 0, (0, 0, 0)))   # punkt objazdu: 1-2 Jasnych idzie na lewo (na zachod od garazu)
DECO.append(('Q', 2.0 * WKC + 1.0, 0.0, 2.0 * (WKR - 2) + 1.0, 0.1, 0.1, 0.1, (0, 0, 0), 0, (0, 0, 0)))   # znacznik: jeden losowy Jasny startuje przed tylna furtka (droga)
# ---- ogrodzenie panelowe: panele 2,5 m na cokole (linie granic jak na mapce; skrajne panele krotsze), slupek na poczatku kazdego panelu
PANEL, PH = 2.5 * K_, 1.53 * K_
def fence_line(p0, p1, from_end=False):
    """panele od p0 do p1 (wsp. bezwzgl.); od poczatku pelne panele, ostatni krotszy (from_end: krotszy na poczatku)"""
    (x0, z0), (x1, z1) = p0, p1
    L = math.hypot(x1 - x0, z1 - z0)
    if L < 0.05: return
    n = int(L / PANEL - 1e-6) + 1
    cuts = [min(L, i * PANEL) for i in range(n)] + [L]
    if from_end: cuts = [0.0] + [L - c for c in reversed(cuts[1:-1])] + [L]
    ux, uz = (x1 - x0) / L, (z1 - z0) / L
    for a, b in zip(cuts, cuts[1:]):
        if b - a < 0.02: continue
        DECO.append(('F', x0 + ux * (a + b) / 2, 0.0, z0 + uz * (a + b) / 2, ux * (b - a), PH, uz * (b - a), (58, 64, 70), 0, (0, 0, 0)))
    DECO.append(('B', x1, 0.0, z1, R_(0.06), (0.25 + 1.53 + 0.08) * K_, R_(0.06), (40, 44, 50), 0, (0, 0, 0)))   # slupek koncowy
_FW, _FE = (XW(FZL), FZL), (XE(FZL), FZL)
_BW, _BE = (XBW, ZBW), (XBE, ZBE)
fence_line(_FW, _BW); fence_line(_FE, _BE)                                                  # boki dzialki od frontu
fence_line(_FW, (26.25 - 0.06 - 0.2 + SXM, FZL)); fence_line(_FE, (40.0 - 0.44 + SXM, FZL))      # front: do furtki i od bramy (krotsze przy furtce/bramie)
fence_line(_BW, (GX0 + 0.44, ZB(GX0))); fence_line(_BE, (2.0 * WKC + 2.2, ZB(2.0 * WKC + 2.2))); fence_line((2.0 * WKC - 0.2, ZB(2.0 * WKC - 0.2)), (GX1 - 0.44, ZB(GX1)), True)   # tylna furtka szersza o 20%   # tyl: do bramy i tylnej furtki
fence_line((2.0 * XLO + 2.0, FZL), _FW, True); fence_line((2.0 * XHI - 2.0, FZL), _FE, True)   # ploty sasiadow od ulicy
fence_line((2.0 * XLO + 2.0, ZB(2.0 * XLO + 2.0)), _BW, True); fence_line((2.0 * XHI - 2.0, ZB(2.0 * XHI - 2.0)), _BE, True)   # i od drogi z tylu

def close_gaps():
    """domkniecie szczelin: konce scian dzialowych i skrzydel drzwi dochodza do najblizszej sciany/muru (szczeliny do 0,7 m)"""
    parts = []
    for e in DECO:
        k, x, y, z, w, h, d, col, fl = e[:9]
        if k != 'B' or not (fl & 1) or col != PLC: continue
        lvl = 0 if y < DK - 0.5 else 1
        if abs(h - (DK - y)) > 0.3 and abs(h - 6.8) > 0.3: continue
        parts.append((x - w / 2, x + w / 2, z - d / 2, z + d / 2, lvl, y, h))
    doors = []
    for x0, z0, x1, z1, ax, kind in DOORS:
        if kind[0] in 'GPS': continue
        lvl = 1 if 'U' in kind else 0
        X0, X1, Z0, Z1 = (x0 + SX) * 2.0, (x1 + SX + 1) * 2.0, z0 * 2.0, (z1 + 1) * 2.0
        if ax == 'x': doors.append(('x', (Z0 + Z1) / 2, X0, X1, lvl))
        else: doors.append(('z', (X0 + X1) / 2, Z0, Z1, lvl))
    def solid(px, pz, lvl, skip):
        c, r = int(px // 2), int(pz // 2)
        if INB(c, r) and cv[r][c] == '#': return True
        for q in WALLS:
            if q[0] - 0.01 <= px <= q[1] + 0.01 and q[2] - 0.01 <= pz <= q[3] + 0.01: return True
        for q in parts:
            if q is skip or q[4] != lvl: continue
            if q[0] - 0.01 <= px <= q[1] + 0.01 and q[2] - 0.01 <= pz <= q[3] + 0.01: return True
        return False
    ends = []
    for q in parts:
        x0, x1, z0, z1, lvl, y, h = q
        if x1 - x0 >= z1 - z0: ends += [('x', (z0 + z1) / 2, x0, -1, lvl, y, h, z1 - z0, q), ('x', (z0 + z1) / 2, x1, 1, lvl, y, h, z1 - z0, q)]
        else: ends += [('z', (x0 + x1) / 2, z0, -1, lvl, y, h, x1 - x0, q), ('z', (x0 + x1) / 2, z1, 1, lvl, y, h, x1 - x0, q)]
    for ax, line, a, b, lvl in doors:
        y, h = (HF, DK - HF) if lvl == 0 else (DK, 6.8)
        ends += [(ax, line, a, -1, lvl, y, h, T_, None), (ax, line, b, 1, lvl, y, h, T_, None)]
    n = 0
    for ax, line, e, dr, lvl, y, h, th, q in ends:
        hit = None
        for i in range(1, 15):
            dd = i * 0.05
            px, pz = (e + dr * dd, line) if ax == 'x' else (line, e + dr * dd)
            if solid(px, pz, lvl, q): hit = dd; break
        if hit is None or hit < 0.08: continue
        u0, u1 = sorted((e, e + dr * hit))
        if ax == 'x': DECO.append(('B', (u0 + u1) / 2, y, line, u1 - u0 + 0.04, h, th, PLC, 1, (0, 0, 0)))
        else: DECO.append(('B', line, y, (u0 + u1) / 2, th, h, u1 - u0 + 0.04, PLC, 1, (0, 0, 0)))
        n += 1
    return n
WALLS = []
NGAPS = close_gaps()

def facade():
    """tynk i cokol na licach murow obrysu (po wycieciu okien: otwory nie dostaja okladziny)"""
    _faces = {}
    for z in range(25, 50):
        for x in range(SX + 5, SX + 23):
            if cv[z][x] != '#' or not FOOT(x, z): continue
            top = wall_top(x, z)
            for face, dx, dz in (('S', 0, 1), ('N', 0, -1), ('E', 1, 0), ('W', -1, 0)):
                nx, nz = x + dx, z + dz
                if INB(nx, nz) and not FOOT(nx, nz) and cv[nz][nx] == '.':
                    if face in 'SN': _faces.setdefault((face, 2 * (z + 1) if face == 'S' else 2 * z, top), []).append(x - SX)
                    else: _faces.setdefault((face, 2 * (x - SX + 1) if face == 'E' else 2 * (x - SX), top), []).append(z)
    for (face, plane, top), ps in sorted(_faces.items()):
        ps.sort()
        i = 0
        while i < len(ps):
            j = i
            while j + 1 < len(ps) and ps[j + 1] == ps[j] + 1 and j + 1 - i < 3: j += 1      # odcinki do 3 pol: pelne pudelka nie znikaja z widoku
            u0, u1 = ps[i] * 2.0, (ps[j] + 1) * 2.0
            if (UNDER_ROOF(plane, plane, u0, u1) if face in 'WE' else UNDER_ROOF(u0, u1, plane, plane)): top = min(top, EAVE)
            if face in 'WE' and 72.0 <= u0 and u1 <= 78.0 and plane > 40.5: top = TOWER
            lbox(face, plane, (u0 + u1) / 2, 0, 0.06, u1 - u0, 0, top, PLASTER)
            lbox(face, plane, (u0 + u1) / 2, 0, 0.12, u1 - u0, 0, 0.9, PLINTH)
            i = j + 1
def knee_and_caps():
    """pietro: zabudowa pod skosami przy scianach kolankowych (kolizja do linii 1,8 m) i sciany dzialowe przyciete pod polacie"""
    out = []
    for e in DECO:
        if e[0] == 'B' and e[8] & 1 and e[7] == PLC and e[2] >= DK - 0.1:
            x0, x1 = e[1] - SXM - e[4] / 2, e[1] - SXM + e[4] / 2
            z0, z1 = e[3] - e[6] / 2, e[3] + e[6] / 2
            if UNDER_ROOF(x0, x1, z0, z1) and not (x0 >= 35.9 and 72.6 <= z0 and z1 <= 78.1):
                u = x0
                while u < x1 - 1e-6:
                    v = min(x1, u + 0.2); t = max(RU(u), RU(v)) if e[5] >= 6.0 else min(e[2] + e[5], max(RU(u), RU(v)))   # pelne sciany pietra siegaja polaci
                    if t > e[2] + 0.05: out.append(('B', (u + v) / 2 + SXM, e[2], e[3], v - u, t - e[2], e[6]) + tuple(e[7:]))
                    u = v
                continue
        out.append(e)
    DECO[:] = out
knee_and_caps()
facade()
def thin_walls():
    """mury obrysu grubosci WT (zamiast pelnego pola 2 m): pole muru staje sie wolne, od strony zewnetrznej pas muru WT,
    osobno ponizej i powyzej stropu (blokuje oba poziomy), nad wewnetrznym pasem strop/podloga pietra jak w sasiednim pokoju"""
    cells = []
    for z in range(25, 50):
        for x in range(SX + 5, SX + 23):
            if cv[z][x] != '#' or not FOOT(x, z): continue
            outs = [(dx, dz) for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1))
                    if INB(x + dx, z + dz) and not FOOT(x + dx, z + dz) and cv[z + dz][x + dx] == '.']
            if outs: cells.append((x, z, outs, wall_top(x, z), cell_deck(x, z)))
    for x, z, outs, top, dk in cells:
        cv[z][x] = '.'
        X0, Z0 = x * 2.0 - SXM, z * 2.0
        for dx, dz in outs:
            if dx: x0 = X0 + (2.0 - WT if dx > 0 else 0.0); r = (x0, x0 + WT, Z0, Z0 + 2.0)
            else: z0 = Z0 + (2.0 - WT if dz > 0 else 0.0); r = (X0, X0 + 2.0, z0, z0 + WT)
            WALLS.append((r[0] + SXM, r[1] + SXM, r[2], r[3]))
            face = 'E' if dx > 0 else 'W' if dx < 0 else 'S' if dz > 0 else 'N'
            if x - SX == 20: pieces = [(r[0], r[1], TOWER)]                       # wykusz klatki: do plaskiego dachu
            elif UNDER_ROOF(r[0], r[1], r[2], r[3]):
                pieces = roof_pieces(r[0], r[1], 0, 99.0, face) if face in 'NS' else [(r[0], r[1], min(top, EAVE + 0.15))]
            else: pieces = [(r[0], r[1], top)]
            if 0 < dk < min(p_[2] for p_ in pieces):                 # ponizej stropu jeden blok, powyzej schodki pod polac
                box((r[0] + r[1]) / 2, (r[2] + r[3]) / 2, r[1] - r[0], r[3] - r[2], 0.0, dk, PLC, 1); y_lo = dk
            else: y_lo = 0.0
            for pa, pb, ptop in pieces:
                for yb, yt in (((y_lo, ptop),) if y_lo > 0 else (((0.0, dk), (dk, ptop)) if 0 < dk < ptop else ((0.0, ptop),))):
                    if face in 'NS': box((pa + pb) / 2, (r[2] + r[3]) / 2, pb - pa, r[3] - r[2], yb, yt - yb, PLC, 1)
                    else: box((r[0] + r[1]) / 2, (r[2] + r[3]) / 2, r[1] - r[0], r[3] - r[2], yb, yt - yb, PLC, 1)
        if dk > 0: lv.append(D((x - SX, z, x - SX, z), dk))
    for (x, z), dk in WIN_CELLS.items():
        if dk > 0 and not any(o[0] == 'D' and o[1][0] <= x <= o[1][2] and o[1][1] <= z <= o[1][3] for o in lv): lv.append(D((x - SX, z, x - SX, z), dk))
    return len(cells)
NTHIN = thin_walls()
def fill_over(u0, u1, plane0, plane1, face, y0):
    """mur nad otworem drzwi parteru (pietro bez drzwi w tym polu): grubosci WT od strony zewnetrznej jak sasiednie mury, z kolizja"""
    if face in 'NW': plane1 = plane0 + WT
    else: plane0 = plane1 - WT
    for a_, b_, t_ in roof_pieces(u0, u1, y0, 99.0, face):
        if t_ > y0 + 0.05:
            if face in 'NS': box((a_ + b_) / 2, (plane0 + plane1) / 2, b_ - a_, plane1 - plane0, y0, t_ - y0, PLC, 1)
            else: box((plane0 + plane1) / 2, (a_ + b_) / 2, plane1 - plane0, b_ - a_, y0, t_ - y0, PLC, 1)
fill_over(24.0, 26.0, 58.0, 60.0, 'N', HF + 6.8)                                   # nad drzwiami tarasowymi pln. (kol. 12, bez drzwi na pietrze)
fill_over(68.0, 72.0, 14.0, 16.0, 'W', HF + 6.8)                                   # nad drzwiami tarasowymi zach.
for _u0 in (22.0, 30.0): fill_over(_u0, _u0 + 2.0, 58.0, 60.0, 'N', DK + 6.8)      # nad drzwiami balkonowymi pln.
fill_over(24.0, 28.0, 88.0, 90.0, 'S', DK + 6.8)                                   # nad drzwiami balkonowymi pld.
NGAPS += close_gaps()

def _shift(L):
    """stara ramka (wiersz 54 = plot frontowy, mogace byc ujemne wiersze/kolumny) -> plansza od (0, 0)"""
    rc = lambda r: (r[0] + DX, r[1] + SZ, r[2] + DX, r[3] + SZ)
    pt = lambda p: (p[0] + DX, p[1] + SZ) + tuple(p[2:])
    L['dig'] = [rc(r) for r in L['dig']]
    for k in 'tjab': L[k] = rc(L[k])
    L['lv'] = [(o[0], rc(o[1])) + tuple(o[2:]) for o in L['lv']]
    L['doors'] = [rc(d[:4]) + tuple(d[4:]) for d in L['doors']]
    L['windows'] = [pt(w) for w in L['windows']]
    for k in 'AB': L[k] = [(pt(w), pt(e)) for w, e in L[k]]
    L['mid'] = pt(L['mid'])
    L['props'][:] = [pt(q) for q in L['props']]                                  # w miejscu (eksport modelu pamieta linie zrodla)
    L['deco'][:] = [(e[0], e[1] + 2.0 * DX, e[2], e[3] + 2.0 * SZ) + tuple(e[4:]) for e in L['deco']]
    return L
JROW = max(ZLO + 2, GR - 4)
LAYOUT = _shift(U(name='Dom', w=W_, h=H_, real=S_V,
  t=_sh((15, 60, 19, 60)),   # start Ciemnych naprzeciw bramy (furtka - pole 13 - tylko dla najblizszego)
  j=(GC0 + 1, JROW, GC0 + 5, JROW), a=_sh((8, 30, 14, 39)), b=(19, 14, 31, 20), au=0, bu=0, jk=0, slack=120,   # Jasni startuja za tylna brama (1:1, ok. 90 m od ulicy): przewage Ciemnych wyrowna balans (odlozony)
 
  dig=rects(), wall=[], lv=lv, ladders=[], doors=[_sh(d[:4]) + tuple(d[4:]) for d in DOORS], windows=WINDOWS,
  A=[((13 + SX, 42), (10 + SX, 33)), ((13 + SX, 41), (9 + SX, 35))], B=[((19, 40), (19, 20)), ((XL(34) + 5, 34), (20, 17))], mid=(13 + SX, 41),
  props=P, deco=DECO, slots={'CAR': (7, 3)},
  closed={(x + DX, z + SZ) for z in range(ZLO, 55) for x in range(XLO, XHI) if not INS(x, z) and not ROADC(x, z)} |
         {(x + SX + DX, z + SZ) for x in (10, 11) for z in (15, 16)}))      # mostek domku zabaw: boty nie wchodza na domek (wieza i domek zajete sufitem), gracz tak

