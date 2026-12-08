# Dom 2.14 - dom jednorodzinny z ogrodem wg katalogowego projektu (dwie kondygnacje, schody, garaz, ogrod), skala ok. 2,8 razy wieksza.
# Zadnych danych osobowych: to typowy dom z katalogu, wnetrza i ogrod sa dowolnie umeblowane. Siatka 2 m: x na wschod, z na poludnie.
# Ulica na poludniu (start Ciemnych), siatkowy plot z furtka i brama wjazdowa, trawnik, dom: z lewej drzwi wejsciowe pod tarasem,
# z prawej garaz. Parter: przedpokoj (lazienka po lewej, gabinet po prawej), salon z kuchnia, klatka schodowa, kotlownia.
# Pietro: korytarz (start Jasnych), trzy sypialnie, dwie lazienki, taras nad wejsciem i balkony od ogrodu (skok 3 m).
# Podjazd po wschodniej stronie, na jego koncu auto (bombsite B), salon to bombsite A.
from ukladlib import *

HF, DK = 0.5, 3.5          # podloga parteru i pietra (m)

# ---- plansza: '#' mur, '.' wolne; budujemy z prostokatow
W_, H_ = 31, 60
cv = [['#'] * W_ for _ in range(H_)]
def dig(x0, z0, x1, z1):
    for z in range(z0, z1 + 1):
        for x in range(x0, x1 + 1): cv[z][x] = '.'
def wall(x0, z0, x1, z1):
    for z in range(z0, z1 + 1):
        for x in range(x0, x1 + 1): cv[z][x] = '#'

# ogrod i otoczenie
for _z in range(1, 24):                 # dzialka jest nieco przekrzywiona wzgledem domu i zwezona ku tylowi (wg zdjecia satelitarnego)
    dig(1 + round((23 - _z) * 0.22), _z, 24 + round((23 - _z) * 0.16), _z)
dig(1, 24, 6, 53); dig(22, 24, 24, 53)  # pasy po bokach domu (zachodni, podjazd)
dig(7, 45, 16, 53); dig(17, 50, 21, 53) # trawnik przed domem i plac przed garazem
dig(1, 54, 24, 54)                      # linia ogrodzenia (furtka, brama)
dig(1, 55, 29, 58)                      # ulica
# dom: wnetrza parteru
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
dig(17, 34, 17, 34)                                 # przejscie do klatki
dig(10, 45, 16, 47)                                 # ganek ze schodkami (juz w trawniku, dla porzadku)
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
    H((18, 35, 18, 39), 0.75),                       # pas przy schodach (obejscie na dol)
    H((18, 25, 21, 40), HF),                         # kotlownia i klatka na poziomie parteru
    R((19, 35, 20, 39), HF, DK, '-z'),               # schody na pietro
    D((8, 25, 16, 43), DK),                          # pietro nad lewa czescia domu
    D((17, 34, 17, 34), DK), D((18, 32, 20, 34), DK),   # korytarz do klatki i podest
    D((8, 24, 8, 24), DK), D((8, 22, 9, 23), DK),       # balkon sypialni zachodniej
    D((15, 24, 15, 24), DK), D((14, 22, 16, 23), DK),   # balkon sypialni wschodniej
    # pola z drzwiami nie maja pomostu
    D((10, 41, 10, 41), 0), D((14, 40, 14, 40), 0),
    D((12, 33, 12, 33), 0),
]
# korytarz: komorki w scianach dzialowych bez przejsc nie sa wolne, wiec pomost nad nimi nic nie zmienia
DOORS = [(13, 44, 13, 44, 'x', 'D'), (10, 24, 11, 24, 'x', 'D'), (21, 33, 21, 33, 'z', 'D'), (10, 41, 10, 41, 'z', 'D'),
         (14, 40, 14, 40, 'z', 'D'), (19, 31, 19, 31, 'x', 'D'), (19, 40, 19, 40, 'x', 'D')] + GAPS
WINDOWS = []                                        # okna sa tylko wizualne (elewacja wg elewacji z projektu)

# ---- przedmioty ('litera' = rodzaj z motywu, male = obrocony): (x, z, litera, obrot)
P = []
def put(x, z, k, t=0): P.append((x, z, k, t))
# ogrodzenie od ulicy: siatka na cokole (BARS), z przerwami na furtke i brame
for x in range(1, 25):
    if x in (13, 14, 19, 20, 21, 22): continue
    put(x, 54, 'K')
# smietniki wzdluz podjazdu
for z in range(26, 40, 2): put(24, z, 'R')
# auto na koncu podjazdu, pergola
put(23, 17, 'I', 1)
put(22, 23, 'V'); put(24, 23, 'V')
# ogrod: basen z pojemnikiem, domek na palach, huśtawka, stol piknikowy
put(19, 12, 'L'); put(22, 10, 'Y'); put(7, 17, 'A'); put(8, 19, 'B')
put(3, 18, 'H'); put(21, 17, 'H'); put(25, 3, 'H'); put(9, 3, 'H'); put(14, 2, 'H'); put(19, 2, 'H')
# palety z kostka przy furtce z tylu
put(21, 4, 'Y'); put(22, 4, 'Y'); put(22, 5, 'Y')
# miskanty wzdluz plotow, hortensje przy domu, krzewy
for z in range(26, 52, 3): put(1, z, 'S')
for x in range(8, 27, 3):
    if x not in (11, 14, 20, 23): put(x, 1, 'S')
for x in (2, 4, 6, 8, 16): put(x, 53, 'S')
for z in (28, 31, 34, 37, 40, 43): put(6, z, 'U')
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
    DECO.append(('B', x, y, z, w, h, d, col, fl, (0, 0, 0)))
def cyl(x, z, r, y, h, col):
    DECO.append(('C', x, y, z, r, h, r, col, 0, (0, 0, 0)))
def ball(x, y, z, r, col):
    DECO.append(('O', x, y, z, r, r, r, col, 0, (0, 0, 0)))
def gable(x, z, w, d, y, h, along_x=0, col=(62, 54, 56)):
    DECO.append(('G', x, y, z, w, h, d, col, 2 if along_x else 0, (246, 242, 234)))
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
FOOT = lambda x, z: (7 <= x <= 17 and 24 <= z <= 44) or (17 <= x <= 21 and 24 <= z <= 49)
_faces = {}
for z in range(H_):
    for x in range(W_):
        if cv[z][x] != '#' or not FOOT(x, z): continue
        top = wall_top(x, z)
        for face, dx, dz in (('S', 0, 1), ('N', 0, -1), ('E', 1, 0), ('W', -1, 0)):
            nx, nz = x + dx, z + dz
            if 0 <= nx < W_ and 0 <= nz < H_ and not FOOT(nx, nz) and cv[nz][nx] == '.':
                if face in 'SN': _faces.setdefault((face, 2 * (z + 1) if face == 'S' else 2 * z, top), []).append(x)
                else: _faces.setdefault((face, 2 * (x + 1) if face == 'E' else 2 * x, top), []).append(z)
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
lbox('S', 90.0, 27.0, 0.0, 0.06, 2.0, 3.9, 6.4, PLASTER); box(27.0, 89.0, 2.0, 2.0, 7.3, 3.0, PLASTER)        # nadproze i zamkniecie muru nad drzwiami
box(27.0, 91.6, 5.2, 3.2, 4.25, 0.35, (246, 244, 240)); box(27.0, 91.6, 0.7, 0.7, 4.2, 0.05, (250, 232, 170))   # plaski daszek z lampa
box(29.2, 90.2, 0.3, 0.2, 2.9, 0.35, (230, 226, 210))
window('S', 90.0, 24.0, 5.0, 3.0, 2.2, 2)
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
lbox('S', 100.0, 38.0, 0.06, 0.12, 4.2, 0.25, 4.4, (62, 66, 72))
for gy in (1.3, 2.4, 3.5): lbox('S', 100.0, 38.0, 0.18, 0.03, 4.2, gy, 0.05, (36, 38, 44))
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
cyl(25.0, 35.0, 2.1, 0.62, 0.16, (40, 40, 48)); cyl(25.0, 35.0, 1.8, 0.78, 0.05, (26, 26, 30))
for dx, dz in ((-1.5, -1.5), (1.5, -1.5), (-1.5, 1.5), (1.5, 1.5)): box(25.0 + dx, 35.0 + dz, 0.12, 0.12, 0.0, 0.62, (70, 72, 80))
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
# meble pietra (pelne, kolizyjne): sypialnie, lazienki
def bed(x, z, w, d):
    box(x, z, w, d, DK, 0.55, (238, 236, 240), 1); box(x, z, w, d * 0.3, DK + 0.55, 0.15, (214, 170, 76), 0)
bed(20.5, 58.0, 3.2, 4.0); box(16.6, 62.0, 1.0, 5.0, DK, 2.6, (200, 190, 170), 1)
bed(32.0, 59.0, 3.2, 4.0); box(33.6, 53.0, 1.0, 5.0, DK, 2.6, (200, 190, 170), 1)
bed(27.0, 77.0, 2.0, 3.6); box(22.6, 82.6, 1.0, 3.0, DK, 2.6, (200, 190, 170), 1)
box(17.0, 84.0, 2.2, 4.2, DK, 0.8, (248, 248, 250), 1); box(19.5, 86.5, 0.9, 0.9, DK, 0.5, (240, 240, 242), 0)
box(33.2, 85.0, 1.6, 3.0, DK, 2.2, (170, 205, 225), 1); box(33.4, 76.0, 1.2, 2.4, DK, 0.9, (214, 170, 76), 1)

LAYOUT = U(name='Dom', w=W_, h=H_,
  t=(3, 55, 12, 55), j=(12, 34, 16, 34), a=(8, 26, 11, 31), b=(21, 14, 24, 21), au=0, bu=0, jk=1,
  dig=rects(), wall=[], lv=lv, ladders=[], doors=DOORS, windows=WINDOWS,
  A=[((13, 38), (9, 33)), ((14, 34), (12, 28))], B=[((23, 45), (23, 23)), ((14, 16), (20, 17))], mid=(13, 40),
  props=P, deco=DECO)
