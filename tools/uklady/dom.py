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
    D((13, 44, 13, 44), DK), D((12, 45, 14, 46), DK),   # balkon nad wejsciem (drzwi tarasowe sypialni, szklana balustrada)
]
# korytarz: komorki w scianach dzialowych bez przejsc nie sa wolne, wiec pomost nad nimi nic nie zmienia
DOORS = [(13, 44, 13, 44, 'x', 'D'), (10, 24, 11, 24, 'x', 'D'), (21, 33, 21, 33, 'z', 'D'), (10, 41, 10, 41, 'z', 'D'),
         (14, 40, 14, 40, 'z', 'D'), (19, 31, 19, 31, 'x', 'D'), (19, 40, 19, 40, 'x', 'D'),
         (18, 49, 20, 49, 'x', 'S'), (7, 28, 7, 29, 'z', 'D'),                       # brama garazowa i drzwi tarasowe salonu
         # pietro (U): sypialnie, lazienka, garderoba, balkony; to samo pole ma osobno drzwi na parterze (D)
         (9, 33, 9, 33, 'x', 'D'), (14, 33, 14, 33, 'x', 'D'), (9, 35, 9, 35, 'x', 'D'), (12, 35, 12, 35, 'x', 'D'), (15, 35, 15, 35, 'x', 'D'),
         (9, 33, 9, 33, 'x', 'U'), (14, 33, 14, 33, 'x', 'U'), (9, 35, 9, 35, 'x', 'U'), (12, 35, 12, 35, 'x', 'U'), (15, 35, 15, 35, 'x', 'U'),
         (8, 24, 8, 24, 'x', 'U'), (15, 24, 15, 24, 'x', 'U'), (13, 44, 13, 44, 'x', 'U')] + GAPS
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
put(3, 18, 'H'); put(21, 17, 'H'); put(25, 3, 'H'); put(9, 3, 'H'); put(14, 2, 'H'); put(19, 2, 'H')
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
put(9, 29, 'B', 1); put(9, 26, 'A'); put(11, 27, 'P'); put(9, 25, 'G'); put(11, 31, 'W')
for z in (25, 26, 27, 28): put(16, z, 'C')
put(16, 29, 'D'); put(13, 25, 'C'); put(14, 25, 'C')
put(13, 29, 'C'); put(14, 29, 'C'); put(15, 29, 'C'); put(13, 27, 'A')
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
# ogrod: trampolina, huśtawka, zjezdzalnia domku, basen z drabinka
# domek zabaw na palach (jak na zdjeciach: biale drewno, szare dachy, rozowe stopnie, zielona zjezdzalnia), huśtawka obok
WOOD, ROOF, PINK, GREEN = (246, 244, 240), (96, 98, 104), (230, 96, 150), (44, 150, 112)
PX, PZ = 14.0, 26.0
box(PX, PZ, 3.4, 3.4, 1.1, 0.2, WOOD)                                         # podest lewej wiezy z domkiem
for dx, dz in ((-1.6, -1.6), (1.6, -1.6), (-1.6, 1.6), (1.6, 1.6)): box(PX + dx, PZ + dz, 0.22, 0.22, 0.0, 1.1, WOOD)
box(PX, PZ, 1.2, 1.2, 0.0, 1.1, (214, 190, 120), 1)                           # piaskownica pod spodem (pelna, zeby sie nie dalo wejsc pod podest)
box(PX, PZ, 3.0, 3.0, 1.3, 2.2, WOOD)                                          # domek ze scianami
box(PX, PZ + 1.52, 1.0, 0.06, 1.7, 1.3, (60, 70, 90)); box(PX - 1.52, PZ, 0.06, 1.1, 2.1, 1.0, (60, 70, 90))
gable(PX, PZ, 3.8, 3.8, 3.5, 1.1, 1, ROOF)
QX = PX + 4.2                                                                  # druga wieza z dachem, drabinka i zjezdzalnia
box(QX, PZ, 3.0, 3.0, 1.1, 0.2, WOOD)
for dx, dz in ((-1.4, -1.4), (1.4, -1.4), (-1.4, 1.4), (1.4, 1.4)): box(QX + dx, PZ + dz, 0.2, 0.2, 0.0, 3.5, WOOD)
for dx, dz, w, d in ((0, -1.45, 2.9, 0.08), (0, 1.45, 2.9, 0.08), (-1.45, 0, 0.08, 2.9)): box(QX + dx, PZ + dz, w, d, 1.3, 0.9, WOOD)
gable(QX, PZ, 3.6, 3.6, 4.6, 1.0, 1, ROOF)
for k in range(5): box(QX + 2.0 + k * 0.45, PZ, 0.35, 1.0, 0.2 + k * 0.2, 0.08, PINK)                    # schodki
for k in range(7): box(PX - 1.7 - k * 0.45, PZ + 2.0, 0.55, 1.0, 1.15 - k * 0.15, 0.1, GREEN)            # zjezdzalnia
box(PX - 1.7 - 3.2, PZ + 2.0, 0.1, 1.1, 0.06, 0.3, GREEN)
for px in (QX + 4.2, QX + 8.2): box(px, PZ + 5.0, 0.2, 0.2, 0.0, 2.6, (200, 160, 110))                   # huśtawka: dwa slupki i belka
box(QX + 6.2, PZ + 5.0, 4.4, 0.2, 2.5, 0.2, (200, 160, 110))
for sx in (QX + 5.4, QX + 7.0): box(sx, PZ + 5.0, 0.04, 0.04, 0.7, 1.8, (60, 60, 64)); box(sx, PZ + 5.0, 0.5, 0.3, 0.6, 0.1, PINK)
box(PX - 3.5, PZ + 8.5, 3.2, 1.4, 0.0, 0.8, WOOD)                                                          # stol piknikowy (ławki w prop A)
cyl(40.0, 26.0, 2.3, 0.15, 1.15, (60, 130, 200)); cyl(40.0, 26.0, 2.1, 0.2, 1.1, (140, 200, 240))
# wnetrza: okap i lampy nad wyspa, zyrandol, telewizor, monitor, kociol z zasobnikiem, zabawki
box(29.0, 59.0, 5.6, 1.1, 2.75, 0.45, (214, 170, 76)); box(29.0, 59.0, 0.7, 0.7, 3.1, 0.15, (160, 130, 60))
for dx in (-2.0, 0.0, 2.0): cyl(29.0 + dx, 61.0, 0.02, 2.2, 1.0, (214, 170, 76)); ball(29.0 + dx, 2.1, 61.0, 0.3, (250, 214, 120))
ball(20.0, 2.6, 58.0, 0.6, (250, 214, 120)); cyl(20.0, 58.0, 0.03, 2.8, 0.5, (214, 170, 76))
box(23.85, 55.0, 0.15, 2.4, 1.6, 1.3, (18, 18, 22)); box(32.0, 75.0, 0.9, 0.12, 1.0, 0.6, (30, 30, 34)); box(32.0, 75.4, 0.9, 0.5, 0.95, 0.05, (20, 20, 24))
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

# polna droga (dwie koleiny) od furtki wjazdowej wzdluz domu po prawej, przed samochodem
DIRT, RUT = (118, 88, 62), (84, 62, 44)
for _zc in range(104, 46, -4):
    _t = (_zc - 46) / 58.0
    box(53.0 - 4.0 * (1 - _t) * 0.0, _zc, 11.0, 4.2, 0.0, 0.03, DIRT)
    for _o in (-2.4, 1.6): box(51.0 + _o + 1.6 * (1 - _t) * (1 if _o < 0 else -1) * 0.5, _zc, 1.1, 4.1, 0.03, 0.02, RUT)
box(48.0, 70.0, 7.5, 4.0, 0.03, 0.01, (96, 118, 70))                          # pasek trawy miedzy koleinami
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
box(22.0, 46.0, 11.4, 0.3, 3.5, 0.22, WOODC)
for _k in range(9): box(17.0 + _k * 1.25, 46.0, 0.18, 4.0, 3.72, 0.18, WOODC)
# lustro w zlotej ramie i obrazy na scianach korytarza gornego (korytarz biegnie wzdluz z = 68..70)
lbox('N', 70.0, 22.0, 0.0, 0.06, 2.6, DK + 0.45, 2.3, GOLD)
lbox('N', 70.0, 22.0, 0.06, 0.02, 2.3, DK + 0.58, 2.04, (196, 212, 224))
for _u, _c in ((22.0, (150, 120, 170)), (32.0, (70, 110, 150))):
    lbox('S', 66.0, _u, 0.0, 0.05, 1.3, DK + 1.1, 1.5, GOLD); lbox('S', 66.0, _u, 0.05, 0.02, 1.0, DK + 1.25, 1.2, _c)

# ---- tyl dzialki: czarna brama dwuskrzydlowa z lampa, palety z kostka, betoniarka, konstrukcja PV (spawn Jasnych)
BLK, CON = (28, 30, 34), (176, 176, 172)
GX = 62.0                                                                       # srodek bramy (90 m od lewej krawedzi planszy)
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
cyl(GX - 3.2, 6.8, 0.55, 0.45, 0.8, (236, 120, 24)); ball(GX - 3.2, 1.4, 6.8, 0.5, (236, 120, 24)); box(GX - 3.2, 6.8, 0.9, 0.9, 0.0, 0.5, (60, 60, 64), 1)   # betoniarka
cyl(GX - 4.5, 7.5, 0.22, 0.0, 0.4, (24, 24, 26))                                # czarne wiadro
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
box(11.0, 6.0, 5.8, 6.0, 0.0, 2.8, (232, 226, 214), 1); gable(11.0, 6.0, 6.4, 6.6, 2.8, 1.5, 1, ROOF)
lbox('S', 9.0, 9.5, 0.0, 0.06, 1.0, 0.0, 2.1, (70, 50, 40)); lbox('S', 9.0, 12.6, 0.0, 0.06, 1.2, 1.0, 1.1, (150, 190, 220))

LAYOUT = U(name='Dom', w=W_, h=H_,
  t=_sh((3, 55, 12, 55)), j=(43, 3, 47, 3), a=_sh((8, 26, 11, 31)), b=(18, 16, 21, 18), au=0, bu=0, jk=0, slack=16,
  dig=rects(), wall=[], lv=lv, ladders=[], doors=[_sh(d[:4]) + tuple(d[4:]) for d in DOORS], windows=WINDOWS,
  A=[((13 + SX, 38), (9 + SX, 33)), ((14 + SX, 34), (12 + SX, 28))], B=[((19, 40), (19, 20)), ((13, 34), (18, 19))], mid=(13 + SX, 40),
  props=P, deco=DECO)
