# Dom 2.14 - dom jednorodzinny z ogrodem wg katalogowego projektu (dwie kondygnacje, schody, garaz, ogrod), skala ok. 2,8 razy wieksza.
# Zadnych danych osobowych: to typowy dom z katalogu, wnetrza i ogrod sa dowolnie umeblowane. Siatka 2 m: x na wschod, z na poludnie.
# Ulica na poludniu (start Ciemnych), siatkowy plot z furtka i brama wjazdowa, trawnik, dom: z lewej drzwi wejsciowe pod tarasem,
# z prawej garaz. Parter: przedpokoj (lazienka po lewej, gabinet po prawej), salon z kuchnia, klatka schodowa, kotlownia.
# Pietro: korytarz (start Jasnych), trzy sypialnie, dwie lazienki, taras nad wejsciem i balkony od ogrodu (skok 3 m).
# Podjazd po wschodniej stronie, na jego koncu auto (bombsite B), salon to bombsite A.
from ukladlib import *

HF, DK = 0.5, 3.5          # podloga parteru i pietra (m)

# ---- plansza: '#' mur, '.' wolne; budujemy z prostokatow
SX = 14                    # przesuniecie domu na wschod: dzialka (rownoleglobok) jest szersza po zachodniej stronie domu
SXM = 2.0 * SX             # to samo w metrach
W_, H_ = 58, 60
_H, _D, _R = H, D, R
_sh = lambda r: (r[0] + SX, r[1], r[2] + SX, r[3])
H = lambda r, h: _H(_sh(r), h)
D = lambda r, h: _D(_sh(r), h)
R = lambda r, h0, h1, d: _R(_sh(r), h0, h1, d)
cv = [['#'] * W_ for _ in range(H_)]
def dig(x0, z0, x1, z1):                 # wspolrzedne domu (jak w projekcie), przesuniete o SX
    for z in range(z0, z1 + 1):
        for x in range(x0 + SX, x1 + SX + 1): cv[z][x] = '.'
def wall(x0, z0, x1, z1):
    for z in range(z0, z1 + 1):
        for x in range(x0 + SX, x1 + SX + 1): cv[z][x] = '#'
FOOT = lambda x, z: (7 <= x - SX <= 17 and 24 <= z <= 44) or (17 <= x - SX <= 21 and 24 <= z <= 49)
# dzialka wg mapy geodezyjnej: rownoleglobok o nachyleniu ok. 15 stopni (granice biegna na wschod ku tylowi), dom stoi prosto do ulicy;
# szerokosc od frontu 37 pol (26,5 m w oryginale), ulica z przodu
LEAN = 0.27
XL = lambda z: int(round(2.3 + LEAN * (54 - z)))
XR = lambda z: XL(z) + 37

# dom: wnetrza parteru (wspolrzedne projektu; dig() przesuwa je o SX)
dig(8, 25, 11, 32); dig(13, 25, 16, 32)             # salon, jadalnia z kuchnia
dig(12, 27, 12, 28); dig(12, 31, 12, 31)            # przejscia w scianie dzialowej
dig(8, 34, 17, 34)                                  # korytarz (na pietrze) i przejscie na parterze
dig(9, 33, 9, 33); dig(14, 33, 14, 33)              # wejscia z korytarza do salonu i jadalni
dig(9, 35, 9, 35); dig(12, 35, 12, 35); dig(15, 35, 15, 35)
dig(8, 36, 9, 43); dig(11, 36, 13, 43); dig(15, 36, 16, 43)    # lazienka, przedpokoj, gabinet
dig(10, 41, 10, 41); dig(14, 40, 14, 40)            # drzwi do lazienki i gabinetu
dig(13, 44, 13, 44)                                 # drzwi wejsciowe (okna frontu sa tylko wizualne)
dig(8, 24, 8, 24); dig(15, 24, 15, 24); dig(10, 24, 11, 24)   # wyjscia na balkony (pietro), drzwi tarasowe
dig(18, 25, 20, 30); dig(19, 31, 19, 31)            # kotlownia i jej drzwi
dig(18, 32, 20, 39); dig(19, 40, 19, 40)            # klatka schodowa, drzwi do garazu
dig(18, 41, 20, 48)                                 # garaz (brama sekcyjna jest zamknieta)
dig(21, 33, 21, 33)                                 # drzwi boczne do klatki (kotlownia bez okna)
dig(18, 49, 20, 49)                                 # brama garazowa sekcyjna (unosi sie do gory)
dig(7, 28, 7, 29)                                   # drzwi tarasowe od zachodu (salon)
dig(17, 34, 17, 34)                                 # przejscie do klatki
dig(10, 45, 16, 47)                                 # ganek ze schodkami (juz w trawniku, dla porzadku)
for _z in range(1, 55):                  # dzialka bez obrysu domu
    for _x in range(XL(_z), XR(_z) + 1):
        if not FOOT(_x, _z): cv[_z][_x] = '.'
for _z in range(55, 59):                 # ulica
    for _x in range(1, W_ - 1): cv[_z][_x] = '.'
GAPS = [(13, 54, 14, 54, 'x', 'G'), (19, 54, 20, 54, 'x', 'G'), (21, 54, 22, 54, 'x', 'G')]

def rects():
    """prostokaty wolnych pol (pasy w wierszach)"""
    out = []
    for z in range(H_):
        x = 0
        while x < W_:
            if cv[z][x] == '.':
                x1 = x
                while x1 + 1 < W_ and cv[z][x1 + 1] == '.': x1 += 1
                out.append((x, z, x1, z))
                x = x1 + 1
            else: x += 1
    return out

# ---- wysokosci
def cells_of(*rs):
    return [r for r in rs]
lv = [
    H((7, 24, 17, 44), HF),                          # parter
    H((10, 45, 16, 46), HF), H((10, 47, 16, 47), 0.25),    # ganek i schodek
    H((17, 41, 21, 49), 0.25),                       # garaz nizej o jeden schodek
    H((7, 22, 21, 23), 0.25),                        # patio z tylu
    H((22, 33, 22, 33), 0.25),                       # stopien przed drzwiami bocznymi
    H((6, 28, 6, 29), 0.25),                         # stopien przed drzwiami tarasowymi salonu od zachodu
    H((18, 35, 18, 39), 0.75),                       # pas przy schodach (obejscie na dol)
    H((18, 25, 21, 40), HF),                         # kotlownia i klatka na poziomie parteru
    R((19, 35, 20, 39), HF, DK, '-z'),               # schody na pietro
    D((8, 25, 16, 43), DK),                          # pietro nad lewa czescia domu
    D((17, 34, 17, 34), DK), D((18, 32, 20, 34), DK),   # korytarz do klatki i podest
    D((8, 24, 8, 24), DK), D((8, 22, 9, 23), DK),       # balkon sypialni zachodniej
    D((15, 24, 15, 24), DK), D((14, 22, 16, 23), DK),   # balkon sypialni wschodniej
        D((12, 33, 12, 33), 0),
    R((6, 15, 9, 15), 0.0, 2.5, '+x'), D((10, 15, 16, 15), 2.5),   # domek zabaw: schody, wieza, mostek, domek
    D((13, 44, 13, 44), DK), D((12, 45, 14, 46), DK),   # balkon nad wejsciem (drzwi tarasowe sypialni, szklana balustrada)
]
# korytarz: komorki w scianach dzialowych bez przejsc nie sa wolne, wiec pomost nad nimi nic nie zmienia
DOORS = [(13, 44, 13, 44, 'x', 'D'), (10, 24, 11, 24, 'x', 'DT'), (21, 33, 21, 33, 'z', 'D'), (10, 41, 10, 41, 'z', 'D'),
         (14, 40, 14, 40, 'z', 'D'), (19, 31, 19, 31, 'x', 'D'), (19, 40, 19, 40, 'x', 'D'),
         (18, 49, 20, 49, 'x', 'S'), (7, 28, 7, 29, 'z', 'DT'),                       # brama garazowa i drzwi tarasowe salonu
         # pietro (U): sypialnie, lazienka, garderoba, balkony; to samo pole ma osobno drzwi na parterze (D)
         (9, 33, 9, 33, 'x', 'D'), (14, 33, 14, 33, 'x', 'D'), (9, 35, 9, 35, 'x', 'D'), (12, 35, 12, 35, 'x', 'D'), (15, 35, 15, 35, 'x', 'D'),
         (9, 33, 9, 33, 'x', 'U'), (14, 33, 14, 33, 'x', 'U'), (9, 35, 9, 35, 'x', 'U'), (12, 35, 12, 35, 'x', 'U'), (15, 35, 15, 35, 'x', 'U'),
         (8, 24, 8, 24, 'x', 'UT'), (15, 24, 15, 24, 'x', 'UT'), (13, 44, 13, 44, 'x', 'UT'), (14, 15, 14, 15, 'z', 'U')] + GAPS
WINDOWS = [(26, 17, 1)]                             # trampolina z siatka (100 HP); okna elewacji sa tylko wizualne

# ---- przedmioty ('litera' = rodzaj z motywu, male = obrocony): (x, z, litera, obrot)
P = []
def put(x, z, k, t=0): P.append((x + SX, z, k, t))
def putn(x, z, k, t=0): P.append((x, z, k, t))     # wspolrzedne bezwzgledne (po przesunieciu)
# ogrodzenie od ulicy: siatka na cokole (BARS), z przerwami na furtke i brame
for x in range(XL(54) - SX + 1, XR(54) - SX):
    if x in (13, 14, 19, 20, 21, 22): continue
    put(x, 54, 'K')
# przejscie po prawej stronie domu (x 36-39): zarosniete miskantami przy plocie, smietniki przed nimi, czarna Vectra zaparkowana obok domu
for z in range(24, 47):
    for x in range(40, XR(z) + 1):
        if x == 40 and 26 <= z < 40 and z % 2 == 0: putn(x, z, 'R')
        else: putn(x, z, 'S')
putn(38, 26, 'I', 1)                                   # Opel Vectra C GTS (3 x 2 pola), stoi wzdluz przejscia przy tylnej czesci domu, zajmuje prawa polowe
# auto na koncu podjazdu, pergola
# ogrod: basen z pojemnikiem, domek na palach, huśtawka, stol piknikowy
put(19, 12, 'L'); put(22, 10, 'Y'); put(7, 17, 'A'); put(8, 19, 'B')
put(3, 18, 'H'); put(21, 17, 'H'); put(25, 3, 'H'); put(9, 6, 'H'); put(14, 2, 'H'); put(19, 2, 'H')
# palety z kostka przy furtce z tylu
# miskanty wzdluz plotow, hortensje przy domu, krzewy
for z in range(26, 52, 3): putn(XL(z) + 1, z, 'S')
for z in range(5, 24, 3): putn(XL(z) + 1, z, 'S'); putn(XR(z) - 1, z, 'S')
for x in range(XL(1) + 6, XR(1) - 1, 3): putn(x, 1, 'S')
for x in (-8, -4, 0, 4, 8, 12): put(x, 53, 'S')
# zachodnia czesc ogrodu: miskanty (trawy) z dwiema sciezkami - przy samym domu (x 19-20) i srodkowa (rownolegla do plotu),
# obie prowadza na tyl w okolice domku zabaw (bombsite B)
_occ = {(p[0], p[1]) for p in P}
for _z in range(24, 51):
    for _x in range(XL(_z), 19):
        if _x in (XL(_z) + 5, XL(_z) + 6) or (_x, _z) in _occ: continue
        putn(_x, _z, 'S')
put(9, 46, 'U'); put(16, 46, 'U'); put(12, 50, 'G'); put(10, 50, 'G'); put(16, 50, 'G'); put(7, 48, 'H')
# salon i kuchnia
put(16, 29, 'D')                                         # lodowka; reszta wyposazenia salonu i kuchni to pelne dekoracje (nizej)
# przedpokoj, gabinet, lazienka
put(11, 38, 'P'); put(13, 37, 'X'); put(11, 37, 'W')
put(15, 37, 'F'); put(16, 39, 'n', 1) if False else put(16, 39, 'N', 1)
put(8, 37, 'L')
# kotlownia, garaz
put(18, 26, 'O', 1); put(18, 42, 'O', 1); put(20, 45, 'F', 1); put(18, 47, 'G')

# ---- dekoracje bez siatki (m): dach, kominy, meble pietra, detale elewacji
DECO = []
def box(x, z, w, d, y, h, col, fl=0):
    DECO.append(('B', x + SXM, y, z, w, h, d, col, fl, (0, 0, 0)))
def cyl(x, z, r, y, h, col):
    DECO.append(('C', x + SXM, y, z, r, h, r, col, 0, (0, 0, 0)))
def ball(x, y, z, r, col):
    DECO.append(('O', x + SXM, y, z, r, r, r, col, 0, (0, 0, 0)))
def gable(x, z, w, d, y, h, along_x=0, col=(62, 54, 56)):
    DECO.append(('G', x + SXM, y, z, w, h, d, col, 2 if along_x else 0, (246, 242, 234)))
C2 = lambda c: c * 2.0
EAVE = 6.8 + DK
# dach glowny, wykusz klatki, kotlownia
gable(25.0, 69.0, 22.0, 42.0, EAVE, 8.0)
gable(40.0, 72.0, 8.0, 20.0, EAVE, 4.5, 1)
gable(40.0, 56.0, 8.0, 16.0, 7.3, 2.6)
# komin duzy i maly na kalenicy
box(25.0, 68.6, 2.8, 2.8, EAVE + 5.5, 5.0, (112, 110, 108)); box(25.0, 68.6, 3.3, 3.3, EAVE + 10.3, 0.35, (60, 58, 60))
box(25.0, 75.7, 1.5, 1.5, EAVE + 6.0, 3.2, (150, 148, 144)); cyl(25.0, 75.7, 0.35, EAVE + 9.1, 1.4, (190, 192, 196))
# plaski dach garazu z attyka
box(39.0, 95.0, 10.4, 10.4, 6.9, 0.35, (60, 62, 68)); box(39.0, 95.0, 9.6, 9.6, 7.2, 0.15, (234, 232, 226))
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
            if not (0 <= cx < W_ and 0 <= cz < H_) or cv[cz][cx] == '#': continue
            h, rp, rs, dk = _hv.get((cx, cz), [0, 0, 0, 0])
            t = (h + (rs if rp else 0)) * 0.25
            base = max(base, t, dk * 0.25)
    return 6.8 + base
PLASTER, PLINTH, FRAME, GLASS = (244, 242, 236), (58, 60, 66), (52, 56, 62), (112, 158, 190)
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
def doorframe(face, plane, u, y, h):
    lbox(face, plane, u - 1.1, 0.0, 0.2, 0.2, y, h + 0.2, FRAME); lbox(face, plane, u + 1.1, 0.0, 0.2, 0.2, y, h + 0.2, FRAME)
    lbox(face, plane, u, 0.0, 0.2, 2.4, y + h, 0.2, FRAME)
_faces = {}
for z in range(H_):
    for x in range(W_):
        if cv[z][x] != '#' or not FOOT(x, z): continue
        top = wall_top(x, z)
        for face, dx, dz in (('S', 0, 1), ('N', 0, -1), ('E', 1, 0), ('W', -1, 0)):
            nx, nz = x + dx, z + dz
            if 0 <= nx < W_ and 0 <= nz < H_ and not FOOT(nx, nz) and cv[nz][nx] == '.':
                if face in 'SN': _faces.setdefault((face, 2 * (z + 1) if face == 'S' else 2 * z, top), []).append(x - SX)
                else: _faces.setdefault((face, 2 * (x - SX + 1) if face == 'E' else 2 * (x - SX), top), []).append(z)
for (face, plane, top), ps in sorted(_faces.items()):
    ps.sort()
    i = 0
    while i < len(ps):
        j = i
        while j + 1 < len(ps) and ps[j + 1] == ps[j] + 1 and j + 1 - i < 3: j += 1      # odcinki do 3 pol: pelne pudelka nie znikaja z widoku
        u0, u1 = ps[i] * 2.0, (ps[j] + 1) * 2.0
        lbox(face, plane, (u0 + u1) / 2, 0, 0.06, u1 - u0, 0, top, PLASTER)
        lbox(face, plane, (u0 + u1) / 2, 0, 0.12, u1 - u0, 0, 0.9, PLINTH)
        i = j + 1
# front (ulica, z = 90): okno lazienki z lewej, drzwi pod daszkiem, wielkie okno sypialni nad wejsciem
window('S', 90.0, 18.0, 1.6, 2.6, 1.2, 2)
doorframe('S', 90.0, 27.0, 0.5, 3.4)
# balkon nad wejsciem: szklana balustrada (nizej pomost D), drzwi tarasowe sypialni to drzwi U w polu (13, 44)
GLB = (170, 204, 220)
box(27.0, 93.9, 6.0, 0.14, DK, 1.15, GLB); box(27.0, 93.9, 6.1, 0.18, DK + 1.15, 0.08, FRAME)
for _sx in (24.1, 29.9): box(_sx, 92.0, 0.14, 4.0, DK, 1.15, GLB); box(_sx, 92.0, 0.18, 4.1, DK + 1.15, 0.08, FRAME)
doorframe('S', 90.0, 27.0, DK, 3.0)
box(29.6, 90.2, 0.3, 0.2, 2.9, 0.35, (230, 226, 210))
doorframe('W', 14.0, 58.0, 0.5, 3.4); box(15.0, 58.0, 2.0, 4.0, 7.3, 3.0, PLASTER)        # drzwi tarasowe salonu od zachodu: nadproze
# zachod (x = 14): okna salonu na parterze, okna sypialni i lazienki na pietrze
window('W', 14.0, 57.0, 1.5, 2.6, 1.4, 2); window('W', 14.0, 63.0, 1.5, 2.6, 1.4, 2)
window('W', 14.0, 60.0, 5.0, 2.4, 1.6, 2); window('W', 14.0, 76.0, 5.0, 2.0, 1.6, 1); window('W', 14.0, 84.0, 5.0, 1.6, 1.4, 1, False)
# tyl (z = 48): duze okno kuchni obok drzwi tarasowych, okna pietra, wyjscia na balkony (lacznie ze szklanymi balustradami)
window('N', 48.0, 27.0, 1.5, 2.6, 1.4, 2); window('N', 48.0, 22.0, 5.0, 3.0, 2.0, 2); window('N', 48.0, 27.0, 5.0, 2.6, 2.0, 2)
doorframe('N', 48.0, 22.0, 0.5, 3.4); box(22.0, 47.0, 4.0, 2.0, 7.3, 3.0, PLASTER)
for bx_, wx0, wx1 in ((17.0, 16.0, 20.0), (31.0, 28.0, 34.0)):
    box(bx_, 47.0, 2.0, 2.0, 0.5, 3.0, PLASTER, 1)                                   # parter pod wyjsciem na balkon jest zamkniety
    doorframe('N', 48.0, bx_, 3.5, 2.8); box(bx_, 47.0, 2.0, 2.0, 6.7, 3.6, PLASTER)
    GL2 = (190, 215, 230)
    box((wx0 + wx1) / 2, 44.0, wx1 - wx0, 0.1, 3.5, 1.0, GL2); box(wx0, 46.0, 0.1, 4.0, 3.5, 1.0, GL2); box(wx1, 46.0, 0.1, 4.0, 3.5, 1.0, GL2)
    box((wx0 + wx1) / 2, 44.0, wx1 - wx0, 0.14, 4.45, 0.08, FRAME)
# garaz: zamknieta brama segmentowa, lampa
box(41.4, 100.2, 0.5, 0.25, 4.9, 0.35, (230, 226, 210))
# bok z podjazdem (x = 44): okno garazu, panele fotowoltaiczne na scianie, drzwi boczne z waskim oknem klatki
window('E', 44.0, 86.0, 1.5, 2.6, 1.2, 2)
for k in range(3):
    py = 1.2 + k * 1.95
    lbox('E', 44.0, 94.0, 0.06, 0.10, 2.4, py, 1.8, (22, 26, 38)); lbox('E', 44.0, 94.0, 0.16, 0.02, 0.06, py, 1.8, (70, 80, 104))
    lbox('E', 44.0, 94.0, 0.16, 0.02, 2.4, py + 0.9, 0.04, (70, 80, 104))
doorframe('E', 44.0, 67.0, 0.5, 3.4)
lbox('E', 44.0, 67.0, 0.0, 0.06, 2.0, 3.9, 6.4, PLASTER); box(43.0, 67.0, 2.0, 2.0, 7.3, 3.0, PLASTER)
window('E', 44.0, 67.0, 5.2, 1.6, 2.6, 1, False)
box(45.0, 64.9, 0.3, 0.2, 2.9, 0.35, (230, 226, 210))
# pergola: belka na slupach
box(47.0, 47.0, 6.4, 0.55, 3.45, 0.28, (246, 244, 240)); box(47.0, 47.0, 5.0, 0.3, 3.73, 0.2, (246, 244, 240))
box(47.0, 46.5, 0.4, 1.6, 3.4, 0.12, (246, 244, 240)); box(47.0, 47.5, 0.4, 1.6, 3.4, 0.12, (246, 244, 240))
ARCH = (246, 244, 240)
for _ax in (44.0, 50.0):                                                         # luk z kratownicy: dwa slupy, na nich siatka listew, lampa na belce
    box(_ax, 47.0, 0.32, 0.32, 0.0, 3.45, ARCH)
    box(_ax, 47.0, 0.9, 0.06, 0.3, 3.1, ARCH)
    for _k in range(5): box(_ax - 0.36 + _k * 0.18, 47.0, 0.05, 0.08, 0.3, 3.1, ARCH)
    for _k in range(7): box(_ax, 47.0, 0.9, 0.07, 0.4 + _k * 0.45, 0.05, ARCH)
    box(_ax + (0.9 if _ax < 47 else -0.9), 47.0, 0.9, 0.08, 3.1, 0.1, ARCH)
box(47.0, 47.0, 0.9, 0.5, 3.8, 0.3, (58, 60, 64))
# ogrod: trampolina, huśtawka, zjezdzalnia domku, basen z drabinka
# domek zabaw (wg zdjec): schody na wieze z dachem (otwarta, balustrada), dalej mostek i domek z otwieranymi drzwiami i oknami po bokach,
# do ktorych mozna strzelac; zjezdzalnia z mostka, huśtawka obok. Poziom pomostu 2,5 m: rampa-schody (komorki 6..9), wieza 10-11, mostek 12-13, drzwi 14, domek 15-16 (wsp. domu, wiersz 15)
WOOD, ROOF, PINK, GREEN = (246, 244, 240), (96, 98, 104), (230, 96, 150), (44, 150, 112)
CAB, CABD, DH_ = (236, 214, 224), (204, 168, 188), 2.5
ZC = 31.0                                                                       # srodek wiersza 15 (oś z)
for _k in range(9):                                                              # stopnie schodow: rozowe deski na bialej belce, po bokach porecze
    _x = 12.5 + _k * 0.89; _y = 0.28 + _k * 0.27
    box(_x, ZC, 0.5, 1.7, _y - 0.1, 0.08, PINK)
for _zs in (-0.95, 0.95):
    for _k in range(8): box(12.5 + _k * 1.0, ZC + _zs, 1.0, 0.1, 0.4 + _k * 0.28 + 0.5, 0.1, WOOD)          # poręcz idąca w górę (schodkowo)
    box(12.0, ZC + _zs, 0.12, 0.12, 0.0, 1.2, WOOD)
box(22.0, ZC, 0.0 + 4.0, 2.0, DH_ - 0.2, 0.2, WOOD)                               # podest wieży
for _px, _pz in ((20.2, ZC - 0.9), (20.2, ZC + 0.9), (23.8, ZC - 0.9), (23.8, ZC + 0.9)): box(_px, _pz, 0.28, 0.28, DH_, 2.8, WOOD)
box(22.0, ZC, 5.0, 3.2, DH_ + 2.8, 0.2, (210, 214, 220)); gable(22.0, ZC, 5.0, 3.4, DH_ + 2.8, 0.9, 1, (200, 204, 212)); box(22.0, ZC, 0.5, 0.2, DH_ + 3.7, 0.6, PINK)   # dach z rozowym ozdobnikiem
for _sz in (ZC - 0.95, ZC + 0.95):                                                # balustrada wieży i mostka (deski; kolizyjna do 1,2 m)
    box(22.0, _sz, 4.0, 0.14, DH_, 1.2, WOOD, 1)
    box(26.0, _sz, 4.0, 0.14, DH_, 1.2, WOOD, 1)
for _px in (20.0, 24.0, 28.0): box(_px, ZC, 0.2, 2.0, 0.0, DH_ - 0.2, WOOD)            # podpory pod pomostem
for _sz in (ZC - 0.95, ZC + 0.95):
    for _px in (20.2, 22.0, 23.8, 26.0, 27.8): box(_px, _sz, 0.2, 0.2, DH_ + 1.2, 0.0, WOOD)
box(26.0, ZC, 4.0, 2.0, DH_ - 0.2, 0.2, WOOD)                                       # mostek
# domek: sciany z otworami okiennymi (pasma strzelnicze po lewej i prawej od strony schodow), tylna sciana pelna, drzwi w polu 14
box(28.0, ZC, 4.0, 2.0, DH_ - 0.2, 0.2, WOOD); box(31.0, ZC, 6.0, 2.0, DH_ - 0.2, 0.2, WOOD)
for _sz, _sg in ((ZC - 0.95, -1), (ZC + 0.95, 1)):
    box(29.2, _sz, 2.4, 0.2, DH_, 2.4, CAB, 1)                                    # sciana przy drzwiach
    box(31.5, _sz, 1.6, 0.2, DH_, 0.95, CAB, 1); box(31.5, _sz, 1.6, 0.2, DH_ + 1.9, 0.5, CAB, 1)   # pod i nad oknem
    box(33.15, _sz, 1.7, 0.2, DH_, 2.4, CAB, 1)                                  # za oknem
    box(31.5, _sz + _sg * 0.12, 1.7, 0.06, DH_ + 0.95, 0.07, PINK); box(31.5, _sz + _sg * 0.12, 1.7, 0.06, DH_ + 1.88, 0.07, PINK)
    for _jx in (30.65, 32.35): box(_jx, _sz + _sg * 0.12, 0.07, 0.06, DH_ + 0.95, 1.0, PINK)
box(33.9, ZC, 0.2, 2.0, DH_, 2.4, CAB, 1)                                          # tylna sciana
for _ly in (0.5, 1.0, 1.5, 2.0): box(31.0, ZC, 6.0, 2.06, DH_ + _ly, 0.03, CABD)    # fakturowane deski
gable(31.0, ZC, 6.4, 2.8, DH_ + 2.4, 0.9, 1, ROOF); box(31.0, ZC, 0.2, 0.2, DH_ + 3.3, 0.5, PINK)
box(31.0, ZC, 5.8, 1.9, DH_ + 2.38, 0.02, (255, 238, 244))
# zjezdzalnia z mostka (po poludniowej stronie), huśtawka
for _k in range(7): box(25.5 + _k * 0.45, ZC + 2.0 + _k * 0.55, 0.6, 1.0, 2.3 - _k * 0.32, 0.1, GREEN)
for _px in (16.0, 20.0): box(_px, 40.0, 0.2, 0.2, 0.0, 2.6, (200, 160, 110))
box(18.0, 40.0, 4.4, 0.2, 2.5, 0.2, (200, 160, 110))
for _sx in (17.2, 18.8): box(_sx, 40.0, 0.04, 0.04, 0.7, 1.8, (60, 60, 64)); box(_sx, 40.0, 0.5, 0.3, 0.6, 0.1, PINK)
box(8.0, 42.0, 3.2, 1.4, 0.0, 0.8, WOOD)                                           # stol piknikowy (ławki w prop A)
cyl(40.0, 26.0, 2.3, 0.15, 1.15, (60, 130, 200)); cyl(40.0, 26.0, 2.1, 0.2, 1.1, (140, 200, 240))
# wnetrza: okap i lampy nad wyspa, zyrandol, telewizor, monitor, kociol z zasobnikiem, zabawki
for dx in (-2.0, 0.0, 2.0): cyl(29.0 + dx, 61.0, 0.02, 2.2, 1.0, (214, 170, 76)); ball(29.0 + dx, 2.1, 61.0, 0.3, (250, 214, 120))
ball(20.0, 2.6, 58.0, 0.6, (250, 214, 120)); cyl(20.0, 58.0, 0.03, 2.8, 0.5, (214, 170, 76))
box(32.0, 75.0, 0.9, 0.12, 1.0, 0.6, (30, 30, 34)); box(32.0, 75.4, 0.9, 0.5, 0.95, 0.05, (20, 20, 24))
box(41.0, 50.5, 1.1, 0.7, 0.6, 1.6, (236, 236, 238), 0); box(36.9, 58.0, 1.2, 1.5, HF, 2.2, (186, 192, 200), 1); box(41.5, 61.0, 1.0, 1.2, HF, 1.2, (246, 246, 246), 1)
for i, (cx, cz, cc) in enumerate(((17.6, 63.4, (220, 60, 50)), (18.4, 63.0, (60, 120, 220)), (17.2, 62.5, (240, 200, 50)))): box(cx, cz, 0.5, 0.5, HF, 0.5, cc)
box(37.2, 90.0, 1.1, 0.6, HF + 0.25, 0.9, (60, 60, 66)); box(41.0, 86.0, 0.5, 1.8, HF + 0.25, 1.0, (210, 40, 40))
box(20.0, 80.0, 0.9, 0.9, DK + 0.7, 0.2, (240, 240, 244)); box(32.5, 52.0, 0.9, 0.9, DK + 0.7, 0.2, (240, 240, 244)); box(26.0, 83.0, 0.9, 0.9, DK + 0.7, 0.2, (240, 240, 244))
box(16.15, 82.0, 0.08, 1.6, DK + 1.0, 1.4, (214, 170, 76)); box(33.85, 78.0, 0.08, 1.4, DK + 1.0, 1.4, (214, 170, 76))
# zamkniecie gornych przegrod w polach otwartych na parterze (przejscia salon-jadalnia, lazienka-gabinet): pelne pudelko tylko na pietrze
for _cx, _cz in ((12, 27), (12, 28), (12, 31), (10, 41), (14, 40)): box(_cx * 2 + 1.0, _cz * 2 + 1.0, 2.0, 2.0, DK, 6.8, (238, 236, 230), 1)
# meble pietra (pelne, kolizyjne): sypialnie, lazienki
def bed(x, z, w, d):
    box(x, z, w, d, DK, 0.55, (238, 236, 240), 1); box(x, z, w, d * 0.3, DK + 0.55, 0.15, (214, 170, 76), 0)
bed(20.5, 58.0, 3.2, 4.0); box(16.6, 62.0, 1.0, 5.0, DK, 2.6, (200, 190, 170), 1)
bed(32.0, 59.0, 3.2, 4.0); box(33.6, 53.0, 1.0, 5.0, DK, 2.6, (200, 190, 170), 1)
bed(27.0, 77.0, 2.0, 3.6); box(22.6, 82.6, 1.0, 3.0, DK, 2.6, (200, 190, 170), 1)
box(17.0, 84.0, 2.2, 4.2, DK, 0.8, (248, 248, 250), 1); box(19.5, 86.5, 0.9, 0.9, DK, 0.5, (240, 240, 242), 0)
box(33.2, 85.0, 1.6, 3.0, DK, 2.2, (170, 205, 225), 1); box(33.4, 76.0, 1.2, 2.4, DK, 0.9, (214, 170, 76), 1)

# polna droga (dwie koleiny) od furtki wjazdowej wzdluz domu po prawej, przed samochodem: zakreca (jak na zdjeciach)
import math
DIRT, RUT = (118, 88, 62), (84, 62, 44)
for _zc in range(104, 46, -2):
    _t = (_zc - 46) / 58.0                                          # 0 przy aucie .. 1 przy furtce
    _cx = 53.0 + 6.5 * math.sin(_t * 3.0) - 3.0 * _t                    # zakret: najpierw w prawo, potem w lewo
    box(_cx, _zc, 10.0, 2.2, 0.0, 0.03, DIRT)
    for _o in (-2.2, 1.8): box(_cx + _o, _zc, 1.1, 2.2, 0.03, 0.02, RUT)
    if _zc % 4 == 0: box(_cx - 0.2, _zc, 3.2, 2.2, 0.03, 0.01, (96, 118, 70))   # pasek trawy miedzy koleinami
# ---- elewacje wg projektu: drewniane okladziny, okna dachowe (po trzy na kazdej polaci), pergola z tylu, lustro i obrazy na gorze
WOODC, WOODD, GOLD = (200, 148, 86), (150, 104, 64), (222, 176, 70)
def wood(face, plane, u, w, y0, h, col=WOODC):
    lbox(face, plane, u, 0.0, 0.1, w, y0, h, col)
    for _k in range(1, int(h / 0.45)): lbox(face, plane, u, 0.08, 0.03, w, y0 + _k * 0.45, 0.04, tuple(int(c * 0.72) for c in col))
wood('S', 90.0, 15.2, 2.4, 0.9, 2.6)                          # front: drewno z lewej pod oknem
wood('S', 90.0, 24.6, 1.8, 0.0, 3.5); wood('S', 90.0, 29.4, 1.8, 0.0, 3.5)   # portal wejscia: drewno po obu stronach drzwi
wood('S', 100.0, 35.0, 2.0, 0.0, 4.6)                         # drewno po lewej od bramy garazowej
wood('N', 48.0, 17.0, 5.6, 0.0, 2.6); wood('N', 48.0, 32.2, 3.6, 0.0, 2.6)   # tyl: drewno po bokach drzwi tarasowych
wood('W', 14.0, 90.0, 6.0, 0.0, 3.0, WOODD)                   # zachodni bok: ciemniejsze drewno od strony garazu
def roof_window(side, zc, w=1.3):
    surf = lambda s: EAVE + 8.0 - s * 8.0 / 11.0
    for _i in range(5):
        s = 5.6 + _i * 0.3
        box(25.0 + side * s, zc, 0.30, w, surf(s) - 0.1, 0.2, (116, 164, 208))
    for s in (5.45, 7.25):
        box(25.0 + side * s, zc, 0.22, w + 0.3, surf(s) - 0.12, 0.26, (60, 64, 72))
    for dz in (-w / 2 - 0.08, w / 2 + 0.08): box(25.0 + side * 6.4, zc + dz, 2.1, 0.14, surf(6.4) - 0.14, 0.26, (60, 64, 72))
for _z in (81.6, 78.2, 56.8): roof_window(1, _z)
for _z in (82.9, 74.9, 58.9): roof_window(-1, _z)
# pergola z drewna nad drzwiami tarasowymi od ogrodu: slupy z cegly, belki poprzeczne
for _px in (16.5, 27.5): box(_px, 44.4, 0.5, 0.5, 0.0, 3.5, (150, 120, 108))
box(22.0, 44.4, 11.4, 0.3, 3.5, 0.22, WOODC)
for _k in range(9): box(17.0 + _k * 1.25, 46.0, 0.18, 4.0, 3.72, 0.18, WOODC)
# lustro w zlotej ramie i obrazy na scianach korytarza gornego (korytarz biegnie wzdluz z = 68..70)
lbox('N', 70.0, 22.0, 0.0, 0.06, 2.6, DK + 0.45, 2.3, GOLD)
lbox('N', 70.0, 22.0, 0.06, 0.02, 2.3, DK + 0.58, 2.04, (196, 212, 224))
for _u, _c in ((22.0, (150, 120, 170)), (32.0, (70, 110, 150))):
    lbox('S', 66.0, _u, 0.0, 0.05, 1.3, DK + 1.1, 1.5, GOLD); lbox('S', 66.0, _u, 0.05, 0.02, 1.0, DK + 1.25, 1.2, _c)

# ---- wnetrza wg panoramy: salon (kanapa narozna, choinka, TV, akwarium), kuchnia (zlew, ekspres, wyspa z plyta i okapem, wieza z piekarnikiem), jadalnia
import math
MARB, MARBV, WHT, SOFA, SOFA2, GOLD2 = (238, 236, 232), (170, 172, 182), (246, 246, 244), (122, 104, 128), (104, 88, 112), (196, 150, 56)
PINKB, GREYC, DARK = (230, 96, 150), (168, 162, 146), (26, 26, 30)
FL = HF
def vein(x, z, w, d, y, k):                                   # zylki marmuru: cienkie jasnoszare paski na blacie
    box(x, z, w, d, y, 0.004, MARBV)
# -- kuchnia: ciag szafek pod oknem (zlew, kran, ekspres, czajnik, kuchenny reczniczek), mirrored splashback, szafka gorna z kratownica
box(28.2, 50.65, 4.4, 1.3, FL, 0.85, WHT, 1); box(28.2, 50.7, 4.5, 1.4, FL + 0.85, 0.05, MARB)      # cztery pola do x=30,5; pole (15,25) zostaje wolne (dojscie do drzwi balkonu)
box(28.1, 51.33, 0.03, 0.03, FL + 0.05, 0.75, (200, 200, 198))
for _dy in (0.3, 0.55): box(29.3, 51.33, 2.3, 0.03, FL + _dy, 0.03, (200, 200, 198))
vein(29.0, 50.9, 1.8, 0.03, FL + 0.9, 0); vein(30.2, 50.5, 0.04, 0.9, FL + 0.9, 0)
cyl(27.2, 50.85, 0.55, FL + 0.9, 0.025, (236, 220, 176)); cyl(27.2, 50.85, 0.40, FL + 0.915, 0.012, (214, 196, 150))        # okragly zlew
box(27.2, 50.3, 0.06, 0.06, FL + 0.9, 0.5, GOLD); box(27.2, 50.52, 0.06, 0.5, FL + 1.34, 0.06, GOLD); box(27.4, 50.3, 0.05, 0.05, FL + 0.95, 0.2, GOLD)   # zloty kran
box(29.9, 50.75, 0.55, 0.45, FL + 0.9, 0.7, (236, 236, 238)); box(29.9, 51.0, 0.45, 0.04, FL + 1.2, 0.3, (60, 64, 72)); box(29.9, 50.9, 0.5, 0.35, FL + 0.9, 0.06, (210, 210, 214))   # ekspres do kawy
cyl(28.4, 50.8, 0.17, FL + 0.9, 0.32, (24, 24, 28)); cyl(29.0, 50.8, 0.02, FL + 0.9, 0.34, GOLD); cyl(29.0, 50.8, 0.15, FL + 0.9, 0.02, GOLD); cyl(29.0, 50.8, 0.12, FL + 0.95, 0.26, (250, 250, 248))
box(29.6, 50.08, 2.4, 0.04, FL + 1.0, 0.9, (196, 212, 224))                             # lustrzana plytka nad blatem
box(30.7, 50.37, 3.6, 0.74, FL + 1.95, 0.9, WHT)                                        # szafka gorna
for _i in range(2):
    for _j in range(3): box(29.8 + _i * 0.7, 50.76, 0.55, 0.02, FL + 2.05 + _j * 0.27, 0.22, (34, 32, 38))        # kratownica na butelki
window('S', 50.0, 27.0, 1.65, 2.6, 1.3, 2)
lbox('S', 50.0, 27.0, 0.14, 0.07, 2.6, 2.05, 0.9, (244, 242, 236))                      # biala zaluzja drewniana, opuszczona do polowy
for _k in range(7): lbox('S', 50.0, 27.0, 0.21, 0.015, 2.6, 2.1 + _k * 0.115, 0.02, (206, 202, 190))
# -- wieza z piekarnikiem i mikrofala przy wschodniej scianie
box(33.4, 54.1, 1.2, 7.8, FL, 2.5, WHT, 1)
for _jz in (52.0, 56.2): lbox('W', 32.8, _jz, 0.0, 0.02, 0.03, FL + 0.05, 2.4, (198, 198, 196))
lbox('W', 32.8, 54.1, 0.0, 0.07, 2.0, FL + 1.25, 0.6, (232, 232, 236)); lbox('W', 32.8, 53.9, 0.07, 0.015, 1.1, FL + 1.3, 0.5, (28, 30, 38)); lbox('W', 32.8, 55.0, 0.07, 0.015, 0.4, FL + 1.3, 0.5, (60, 64, 72))   # mikrofala
lbox('W', 32.8, 54.1, 0.0, 0.07, 2.0, FL + 0.45, 0.75, (232, 232, 236)); lbox('W', 32.8, 54.1, 0.07, 0.015, 1.6, FL + 0.55, 0.5, (22, 22, 28)); lbox('W', 32.8, 54.1, 0.085, 0.04, 1.7, FL + 1.1, 0.04, (190, 192, 198))   # piekarnik
# -- wyspa z plyta indukcyjna i zlotym okapem
box(29.0, 59.2, 6.0, 1.7, FL, 0.9, WHT, 1); box(29.0, 59.45, 6.3, 2.3, FL + 0.9, 0.06, MARB)
for _sx in (25.95, 32.05): box(_sx, 59.45, 0.1, 2.3, FL, 0.96, MARB)
vein(27.5, 60.0, 0.04, 1.6, FL + 0.96, 0); vein(30.6, 59.7, 0.04, 1.8, FL + 0.96, 0); vein(30.0, 60.4, 2.0, 0.03, FL + 0.96, 0)
box(29.0, 59.1, 2.6, 1.1, FL + 0.96, 0.02, DARK)
for _hx in (28.2, 29.8):
    for _hz in (58.8, 59.4): cyl(_hx, _hz, 0.22, FL + 0.98, 0.006, (92, 94, 104))
cyl(29.0, 59.1, 0.40, 2.75, 0.55, GOLD); cyl(29.0, 59.1, 0.40, 3.2, 0.5, GOLD2); cyl(29.0, 59.1, 0.65, 2.45, 0.3, GOLD)   # zloty okap-walec
# -- jadalnia: bialy stol z krzeslami i zyrandolem
box(28.3, 55.2, 3.4, 1.5, FL + 0.7, 0.08, (242, 240, 236), 1)
for _lx in (26.8, 29.8):
    for _lz in (54.6, 55.8): box(_lx, _lz, 0.14, 0.14, FL, 0.7, WHT)
def chair(x, z, f):
    box(x, z, 0.55, 0.55, FL + 0.42, 0.1, GREYC)
    for _dx, _dz in ((-0.24, -0.24), (0.24, -0.24), (-0.24, 0.24), (0.24, 0.24)): box(x + _dx, z + _dz, 0.06, 0.06, FL, 0.42, (208, 204, 196))
    if f in 'NS':
        bz = z + (0.24 if f == 'N' else -0.24); box(x, bz, 0.55, 0.08, FL + 0.52, 0.62, (150, 144, 130)); box(x, bz + (0.045 if f == 'N' else -0.045), 0.4, 0.015, FL + 0.9, 0.04, GOLD)
    else:
        bx_ = x + (0.24 if f == 'W' else -0.24); box(bx_, z, 0.08, 0.55, FL + 0.52, 0.62, (150, 144, 130)); box(bx_ + (0.045 if f == 'W' else -0.045), z, 0.015, 0.4, FL + 0.9, 0.04, GOLD)
for _cx in (27.4, 29.2): chair(_cx, 53.7, 'S'); chair(_cx, 56.7, 'N')
chair(30.5, 55.2, 'E')
box(28.3, 55.2, 3.0, 0.7, 2.75, 0.35, GOLD); box(28.3, 55.2, 2.7, 0.5, 2.5, 0.25, (214, 226, 236))
for _hx in (27.2, 29.4): cyl(_hx, 55.2, 0.02, 3.1, 0.3, GOLD)
# -- salon: kanapa narozna, stolik z marmuru, choinka, TV na komodzie, akwarium, zaslony
box(17.0, 63.1, 1.9, 5.5, FL, 0.5, SOFA, 1); box(16.3, 63.1, 0.5, 5.5, FL + 0.5, 0.55, SOFA2)
box(18.95, 65.0, 1.9, 1.3, FL, 0.5, SOFA, 1); box(18.95, 65.75, 1.9, 0.5, FL + 0.5, 0.55, SOFA2)
for _z in (61.2, 62.8, 64.4): box(17.35, _z, 1.1, 1.5, FL + 0.5, 0.18, (136, 118, 142))                       # poduchy siedziska
box(17.0, 60.2, 1.9, 0.3, FL + 0.5, 0.45, SOFA2); box(19.85, 65.0, 0.3, 1.3, FL + 0.5, 0.45, SOFA2)              # podlokietniki
ball(17.55, FL + 1.0, 61.0, 0.24, PINKB); ball(17.5, FL + 1.0, 64.8, 0.24, (240, 238, 232)); ball(19.0, FL + 0.95, 65.2, 0.2, (214, 170, 76))
box(19.4, 60.5, 1.3, 1.3, FL, 0.45, (130, 112, 136))                                                             # pufa
box(19.3, 62.4, 1.4, 1.0, FL, 0.45, MARB, 1); box(19.3, 62.4, 1.5, 1.1, FL + 0.45, 0.04, GOLD)                   # stolik kawowy
box(21.0, 55.0, 1.0, 1.0, FL, 2.4, (70, 54, 40), 1)                                                              # pien choinki (kolizja)
DECO.append(('C', 21.0 + SXM, FL + 0.15, 55.0, 1.25, 1.0, 0.5, (246, 246, 248), 0, (0, 0, 0)))
DECO.append(('C', 21.0 + SXM, FL + 0.95, 55.0, 1.0, 0.9, 0.3, (240, 240, 244), 0, (0, 0, 0)))
DECO.append(('C', 21.0 + SXM, FL + 1.7, 55.0, 0.75, 0.8, 0.06, (246, 246, 248), 0, (0, 0, 0)))
ball(21.0, FL + 2.55, 55.0, 0.16, (250, 214, 120))
for _i in range(24):
    _t = _i * 2.4; _h = 0.45 + (_i % 8) * 0.28; _r = 1.05 - _h * 0.36
    ball(21.0 + math.cos(_t) * _r, FL + 0.2 + _h, 55.0 + math.sin(_t) * _r, 0.09, (PINKB, (250, 214, 120), (240, 70, 80), (255, 240, 220))[_i % 4])
box(23.93, 60.0, 0.1, 2.6, 1.4, 1.2, (16, 16, 20)); box(23.4, 60.0, 1.2, 3.4, FL, 0.6, WHT, 1); box(23.4, 60.0, 1.3, 3.5, FL + 0.6, 0.04, MARB)   # TV i komoda
box(23.3, 53.0, 1.4, 2.4, FL, 0.8, WHT, 1); box(23.3, 53.0, 1.2, 2.2, FL + 0.8, 0.9, (110, 186, 210)); box(23.3, 53.0, 1.2, 2.2, FL + 0.8, 0.12, (216, 196, 150))   # akwarium na szafce
for _k, _pz in enumerate((52.3, 53.0, 53.6)): box(23.5, _pz, 0.15, 0.2, FL + 0.92, 0.3 + _k * 0.1, (40, 140, 70))
ball(23.2, FL + 1.1, 52.7, 0.18, (70, 70, 76)); box(23.3, 53.0, 1.3, 2.3, FL + 1.72, 0.06, (238, 238, 242))
for _fx, _fz, _fy in ((23.0, 52.4, 1.45), (23.2, 53.4, 1.65), (23.1, 52.9, 1.9)): DECO.append(('O', _fx + SXM, FL + _fy, _fz, 0.09, 0.05, 0.03, (226, 170, 50), 0, (0, 0, 0)))
box(20.3, 50.3, 0.6, 0.4, FL, 2.7, (112, 100, 96)); box(23.7, 50.3, 0.6, 0.4, FL, 2.7, (112, 100, 96))              # zaslony przy drzwiach tarasowych
# -- pietro: polpietrzna scianka i bramka przy schodach, okno z zaluzja i drapak dla kota na koncu korytarza, kartony
for _i in range(5):
    _zc = 79.0 - 2.0 * _i; _y0 = HF + (DK - HF) * (80.0 - _zc) / 10.0
    box(37.9, _zc, 0.12, 2.0, _y0, 0.95, WHT); box(37.9, _zc, 0.16, 2.0, _y0 + 0.95, 0.05, GOLD)
box(38.1, 69.6, 0.1, 1.0, DK, 0.9, WHT)
for _k in range(6): box(38.1, 69.15 + _k * 0.18, 0.04, 0.04, DK, 0.9, (214, 214, 212))
window('E', 16.0, 69.0, DK + 0.9, 1.6, 1.5, 1)
lbox('E', 16.0, 69.0, 0.14, 0.07, 1.6, DK + 1.35, 1.0, (244, 242, 236))
for _k in range(6): lbox('E', 16.0, 69.0, 0.21, 0.015, 1.6, DK + 1.4 + _k * 0.15, 0.02, (206, 202, 190))
cyl(17.2, 68.7, 0.1, DK, 1.9, (206, 184, 140))
for _k, _py in enumerate((0.55, 1.15, 1.75)): box(17.2, 68.7, 0.7, 0.7, DK + _py, 0.1, (150, 120, 100))
box(17.2, 68.7, 0.55, 0.55, DK + 1.25, 0.45, (200, 176, 140))
box(23.4, 68.5, 1.0, 0.8, DK, 0.7, (190, 160, 120)); box(23.4, 68.45, 0.8, 0.6, DK + 0.7, 0.5, (178, 148, 108)); box(23.4, 68.5, 0.1, 0.8, DK + 0.5, 0.05, (220, 210, 190))
box(24.4, 68.55, 0.7, 0.6, DK, 0.5, (186, 156, 116))

# ---- tyl dzialki: czarna brama dwuskrzydlowa z lampa, palety z kostka, betoniarka, konstrukcja PV (spawn Jasnych)
BLK, CON = (28, 30, 34), (176, 176, 172)
GX = 18.0                                                                       # srodek bramy (90 m od lewej krawedzi planszy)
box(GX, 2.3, 8.6, 0.35, 0.0, 0.5, CON)                                          # cokol
for _s in (-1, 1):
    box(GX + _s * 4.4, 2.3, 0.4, 0.4, 0.0, 2.3, BLK)                             # slupki
    box(GX + _s * 2.2, 2.3, 4.0, 0.06, 0.5, 0.06, BLK); box(GX + _s * 2.2, 2.3, 4.0, 0.06, 1.95, 0.06, BLK)
    for _i in range(9): box(GX + _s * (0.25 + 0.45 * _i), 2.3, 0.04, 0.04, 0.5, 1.5, BLK)   # siatka skrzydla (pretami)
cyl(GX - 6.2, 2.6, 0.07, 0.0, 3.4, (40, 42, 48)); ball(GX - 6.2, 3.55, 2.6, 0.25, (250, 236, 190))   # lampa przy bramie
for _k in range(2):                                                             # dwie palety kostki brukowej z niebieskimi tasmami
    _px = GX + 8.0 + _k * 1.8
    box(_px, 8.0, 1.5, 1.0, 0.0, 0.15, (190, 160, 110), 1)
    box(_px, 8.0, 1.4, 0.9, 0.15, 0.95, (150, 152, 150), 1)
    for _o in (-0.4, 0.4): box(_px + _o, 8.0, 0.05, 0.95, 0.4, 0.5, (40, 90, 200))
box(GX + 11.0, 9.6, 0.5, 0.35, 0.0, 0.08, (160, 160, 156)); box(GX + 11.7, 9.4, 0.5, 0.35, 0.0, 0.08, (160, 160, 156))   # luzem kostki
box(GX - 8.0, 5.0, 0.15, 0.15, 0.0, 1.7, (150, 100, 60)); box(GX - 8.0, 5.0, 0.3, 0.2, 1.1, 0.4, (236, 236, 236), 1); cyl(GX - 8.0, 5.3, 0.03, 0.2, 1.2, (50, 90, 200))   # slup z puszka i niebieska rura
cyl(GX - 3.2, 12.6, 0.55, 0.45, 0.8, (236, 120, 24)); ball(GX - 3.2, 1.4, 12.6, 0.5, (236, 120, 24)); box(GX - 3.2, 12.6, 0.9, 0.9, 0.0, 0.5, (60, 60, 64), 1)   # betoniarka
cyl(GX - 4.5, 13.6, 0.22, 0.0, 0.4, (24, 24, 26))                                # czarne wiadro
# konstrukcja PV: dwa rzedy po 3 panele pochylone (stopniowane plastry + pelna plyta za nimi)
PVC, PVF = (22, 44, 96), (180, 184, 190)
for _r, _z in enumerate((9.5, 13.0)):
    _x0 = GX - 17.0
    for _i in range(3):
        _cx = _x0 + 1.15 * _i * 1.0 + 0.6
        for _q in range(4): box(_cx, _z + 0.38 * _q, 1.08, 0.38, 0.5 + 0.2 * (3 - _q) * 1.0, 0.07, PVC)
        box(_cx, _z + 0.6, 1.1, 0.06, 0.0, 0.95, PVF)
    box(_x0 + 1.8, _z + 1.1, 3.5, 0.2, 0.0, 1.35, PVF, 1)
# domek gospodarczy z tylu (5,8 x 6,0 m, okno i drzwi od strony ogrodu)
box(51.0, 6.0, 5.8, 6.0, 0.0, 2.8, (232, 226, 214), 1); gable(51.0, 6.0, 6.4, 6.6, 2.8, 1.5, 1, ROOF)
lbox('S', 9.0, 49.5, 0.0, 0.06, 1.0, 0.0, 2.1, (70, 50, 40)); lbox('S', 9.0, 52.6, 0.0, 0.06, 1.2, 1.0, 1.1, (150, 190, 220))

LAYOUT = U(name='Dom', w=W_, h=H_,
  t=_sh((3, 55, 12, 55)), j=(21, 3, 25, 3), a=_sh((8, 26, 11, 31)), b=(19, 13, 23, 15), au=0, bu=0, jk=0, slack=16,
  dig=rects(), wall=[], lv=lv, ladders=[], doors=[_sh(d[:4]) + tuple(d[4:]) for d in DOORS], windows=WINDOWS,
  A=[((13 + SX, 38), (9 + SX, 33)), ((14 + SX, 34), (12 + SX, 28))], B=[((19, 40), (19, 20)), ((13, 34), (20, 17))], mid=(13 + SX, 40),
  props=P, deco=DECO)
