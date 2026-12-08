# Dom 2.14 - dom jednorodzinny z ogrodem wg katalogowego projektu (dwie kondygnacje, schody, garaz, ogrod), skala ok. 2,8 razy wieksza.
# Zadnych danych osobowych: to typowy dom z katalogu, wnetrza i ogrod sa dowolnie umeblowane. Siatka 2 m: x na wschod, z na poludnie.
# Ulica na poludniu (start Ciemnych), siatkowy plot z furtka i brama wjazdowa, trawnik, dom: z lewej drzwi wejsciowe pod tarasem,
# z prawej garaz. Parter: przedpokoj (lazienka po lewej, gabinet po prawej), salon z kuchnia, klatka schodowa, kotlownia.
# Pietro: korytarz (start Jasnych), trzy sypialnie, dwie lazienki, taras nad wejsciem i balkony od ogrodu (skok 3 m).
# Podjazd po wschodniej stronie, na jego koncu auto (bombsite B), salon to bombsite A.
from ukladlib import *

HF, DK = 0.5, 3.5          # podloga parteru i pietra (m)

# ---- plansza: '#' mur, '.' wolne; budujemy z prostokatow
W_, H_ = 26, 60
cv = [['#'] * W_ for _ in range(H_)]
def dig(x0, z0, x1, z1):
    for z in range(z0, z1 + 1):
        for x in range(x0, x1 + 1): cv[z][x] = '.'
def wall(x0, z0, x1, z1):
    for z in range(z0, z1 + 1):
        for x in range(x0, x1 + 1): cv[z][x] = '#'

# ogrod i otoczenie
dig(1, 1, 24, 23)                       # ogrod z tylu i patio
dig(1, 24, 6, 53); dig(22, 24, 24, 53)  # pasy po bokach domu (zachodni, podjazd)
dig(7, 45, 16, 53); dig(17, 50, 21, 53) # trawnik przed domem i plac przed garazem
dig(1, 54, 24, 54)                      # linia ogrodzenia (furtka, brama)
dig(1, 55, 24, 58)                      # ulica
# dom: wnetrza parteru
dig(8, 25, 11, 32); dig(13, 25, 16, 32)             # salon, jadalnia z kuchnia
dig(12, 27, 12, 28); dig(12, 31, 12, 31)            # przejscia w scianie dzialowej
dig(8, 34, 17, 34)                                  # korytarz (na pietrze) i przejscie na parterze
dig(9, 33, 9, 33); dig(14, 33, 14, 33)              # wejscia z korytarza do salonu i jadalni
dig(9, 35, 9, 35); dig(12, 35, 12, 35); dig(15, 35, 15, 35)
dig(8, 36, 9, 43); dig(11, 36, 13, 43); dig(15, 36, 16, 43)    # lazienka, przedpokoj, gabinet
dig(10, 41, 10, 41); dig(14, 40, 14, 40)            # drzwi do lazienki i gabinetu
dig(11, 44, 11, 44); dig(13, 44, 13, 44); dig(9, 44, 9, 44); dig(15, 44, 15, 44)   # taras-lukowe wejscie, drzwi wejsciowe, okna
dig(8, 24, 8, 24); dig(15, 24, 15, 24); dig(10, 24, 11, 24); dig(13, 24, 13, 24)   # luki na balkony, drzwi tarasowe, okno
dig(18, 25, 20, 30); dig(19, 31, 19, 31)            # kotlownia i jej drzwi
dig(18, 32, 20, 39); dig(19, 40, 19, 40)            # klatka schodowa, drzwi do garazu
dig(18, 41, 20, 48); dig(18, 49, 19, 49)            # garaz i brama sekcyjna
dig(21, 33, 21, 33); dig(21, 28, 21, 28)   # drzwi boczne i okno
dig(7, 28, 7, 28); dig(7, 31, 7, 31)                # okna salonu od zachodu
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
    D((11, 44, 11, 44), DK), D((11, 45, 15, 46), DK),   # wyjscie na taras nad wejsciem
    D((8, 24, 8, 24), DK), D((8, 22, 9, 23), DK),       # balkon sypialni zachodniej
    D((15, 24, 15, 24), DK), D((14, 22, 16, 23), DK),   # balkon sypialni wschodniej
    # pola z drzwiami nie maja pomostu
    D((10, 41, 10, 41), 0), D((14, 40, 14, 40), 0),
    D((12, 33, 12, 33), 0),
]
# korytarz: komorki w scianach dzialowych bez przejsc nie sa wolne, wiec pomost nad nimi nic nie zmienia
DOORS = [(13, 44, 13, 44, 'x', 'D'), (10, 24, 11, 24, 'x', 'D'), (21, 33, 21, 33, 'z', 'D'), (10, 41, 10, 41, 'z', 'D'),
         (14, 40, 14, 40, 'z', 'D'), (19, 31, 19, 31, 'x', 'D'), (19, 40, 19, 40, 'x', 'D'), (18, 49, 19, 49, 'x', 'G')] + GAPS
WINDOWS = [(9, 44), (15, 44), (13, 24), (7, 28), (7, 31), (21, 28)]

# ---- przedmioty ('litera' = rodzaj z motywu, male = obrocony): (x, z, litera, obrot)
P = []
def put(x, z, k, t=0): P.append((x, z, k, t))
# ogrodzenie od ulicy: siatka na cokole (BARS), z przerwami na furtke i brame
for x in range(1, 25):
    if x in (13, 14, 19, 20, 21, 22): continue
    put(x, 54, 'K')
# smietniki wzdluz podjazdu
for z in range(26, 40, 2): put(24, z, 'R')
# panele PV na scianie garazu
for z in (42, 44, 46): put(22, z, 'M')
# auto na koncu podjazdu, pergola
put(23, 17, 'I', 1)
put(22, 23, 'V'); put(24, 23, 'V')
# ogrod: basen z pojemnikiem, domek na palach, huśtawka, stol piknikowy
put(8, 12, 'L'); put(10, 12, 'Y'); put(3, 10, 'Z'); put(14, 10, 'A'); put(15, 12, 'B')
put(3, 18, 'H'); put(20, 9, 'H'); put(23, 3, 'H'); put(4, 2, 'H'); put(12, 2, 'H'); put(17, 2, 'H')
# palety z kostka przy furtce z tylu
put(21, 4, 'Y'); put(22, 4, 'Y'); put(22, 5, 'Y')
# miskanty wzdluz plotow, hortensje przy domu, krzewy
for z in range(26, 52, 3): put(1, z, 'S')
for x in range(2, 24, 3):
    if x not in (11, 14, 20, 23): put(x, 1, 'S')
for x in (2, 4, 6, 8, 16): put(x, 53, 'S')
for z in (28, 31, 34, 37, 40, 43): put(6, z, 'U')
put(9, 46, 'U'); put(16, 46, 'U'); put(12, 50, 'G'); put(10, 50, 'G'); put(16, 50, 'G'); put(7, 48, 'H')
put(11, 46, 'V'); put(15, 46, 'V')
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
def gable(x, z, w, d, y, h, along_x=0):
    DECO.append(('G', x, y, z, w, h, d, (62, 54, 56), 2 if along_x else 0, (246, 242, 234)))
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
# cokol antracytowy, daszek nad wejsciem
box(25.0, 90.1, 22.2, 0.3, 0.0, 1.0, (58, 60, 66)); box(13.9, 69.0, 0.3, 42.0, 0.0, 1.0, (58, 60, 66))
box(39.0, 100.1, 10.2, 0.3, 0.0, 1.0, (58, 60, 66)); box(44.1, 80.0, 0.3, 40.0, 0.0, 1.0, (58, 60, 66))
# oszklenie lukowego wejscia na taras (parter: szyba, pietro: wolne)
box(23.0, 89.0, 2.0, 0.3, HF, 2.7, (140, 186, 214), 1)
# okno w szczycie
box(25.0, 90.15, 4.2, 0.25, EAVE + 1.2, 4.0, (120, 170, 205)); box(25.0, 90.2, 4.8, 0.2, EAVE + 0.9, 0.3, (240, 238, 232))
# pergola: belka na slupach
box(47.0, 47.0, 6.4, 0.55, 3.45, 0.28, (246, 244, 240)); box(47.0, 47.0, 5.0, 0.3, 3.73, 0.2, (246, 244, 240))
box(47.0, 46.5, 0.4, 1.6, 3.4, 0.12, (246, 244, 240)); box(47.0, 47.5, 0.4, 1.6, 3.4, 0.12, (246, 244, 240))
# ogrod: trampolina, huśtawka, zjezdzalnia domku, basen z drabinka
cyl(25.0, 35.0, 2.1, 0.62, 0.16, (40, 40, 48)); cyl(25.0, 35.0, 1.8, 0.78, 0.05, (26, 26, 30))
for dx, dz in ((-1.5, -1.5), (1.5, -1.5), (-1.5, 1.5), (1.5, 1.5)): box(25.0 + dx, 35.0 + dz, 0.12, 0.12, 0.0, 0.62, (70, 72, 80))
for px in (10.4, 13.6): box(px, 31.0, 0.22, 0.22, 0.0, 2.7, (130, 96, 60))
box(12.0, 31.0, 3.6, 0.22, 2.55, 0.22, (130, 96, 60)); box(11.2, 31.0, 0.5, 0.35, 0.6, 0.06, (200, 60, 50)); box(12.8, 31.0, 0.5, 0.35, 0.8, 0.06, (240, 190, 40))
box(11.0, 24.6, 1.0, 3.2, 1.4, 0.16, (226, 70, 56)); box(11.0, 26.4, 1.0, 1.2, 0.5, 0.16, (226, 70, 56))
cyl(18.0, 25.5, 2.3, 0.15, 1.15, (60, 130, 200)); cyl(18.0, 25.5, 2.1, 0.2, 1.1, (140, 200, 240))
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
