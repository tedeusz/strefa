#!/usr/bin/env python3
# Mapy 32x32 do trybu z bomba: spawn ciemnych (T) na dole, jasnych (J) na gorze, bombsite A po lewej, B po prawej.
# Kazda mapa ma trzy drogi (dluga A, srodek z lacznikami, dluga B) i przechodzi test balansu przed zapisem.
import sys, random
from collections import deque
from klasykgen import classic_lines

N = 32
# nazwa przedmiotu: (wciecie kolizji x/z w metrach, wysokosc kolizji)
PROPS = {
 'COLUMN':(0.55,3.6),'PEW':(0.35,0.95),'ALTAR':(0.25,1.15),'CANDLE':(0.75,1.5),'STATUE':(0.45,2.4),'ORGAN':(0.15,3.2),
 'CONFESSIONAL':(0.2,2.5),'THRONE':(0.35,2.2),'TABLE':(0.35,0.95),'BARREL':(0.5,1.1),'FOUNTAIN':(0.15,0.9),'ROSES':(0.3,1.0),
 'DESK':(0.35,0.95),'BARS':(0.05,3.0),'POLICECAR':(0.25,1.5),'CAR':(0.25,1.45),'FIRETRUCK':(0.2,2.6),'LOCKER':(0.35,2.0),
 'HOSE':(0.45,1.1),'SANDBAGS':(0.15,1.1),'TENT':(0.2,2.3),'CONTAINER':(0.1,2.4),'JEEP':(0.3,1.6),'STALL':(0.25,2.3),
 'LAMP':(0.85,3.4),'BENCH':(0.4,0.7),'MAST':(0.6,4.0),'LIFEBOAT':(0.25,1.2),'CRATE':(0.15,1.0),'PLANE':(0.4,2.4),
 'CART':(0.35,1.1),'BED':(0.3,0.8),'SCREEN':(0.15,1.9),'CABINET':(0.3,1.9),'DRIP':(0.8,1.8),'CHAIRS':(0.35,0.9),
 'AMBULANCE':(0.2,2.4),'WRECK':(0.25,1.2),'CONE':(0.75,0.7),'COUNTER':(0.15,1.0),'STOVE':(0.15,1.1),'FRIDGE':(0.2,2.2),
 'MINECART':(0.35,1.2),'SUPPORT':(0.7,3.4),'ROCKS':(0.2,1.1),'SCAFFOLD':(0.15,3.0),'BRICKS':(0.3,1.1),'MIXER':(0.4,1.6),
 'EXCAVATOR':(0.25,2.6),'TRANSFORMER':(0.2,2.4),'SWITCHGEAR':(0.2,2.2),'INSULATOR':(0.7,3.4),'DRUM':(0.35,1.2),
 'CORN':(0.2,2.1),'HAY':(0.2,1.1),'TRACTOR':(0.3,2.3),'SHELF':(0.15,2.5),'PARCELS':(0.25,1.2),'CONVEYOR':(0.15,0.9),
 'MAILBOX':(0.65,1.4),'JUDGEBENCH':(0.1,1.6),'BOOKCASE':(0.2,2.8),'WELL':(0.35,1.0),'MODULE':(0.15,2.8),'ROVER':(0.3,1.5),
 'SOLAR':(0.3,1.6),'PODIUM':(0.3,0.9),'BALL':(0.4,1.2),'CANNON':(0.3,1.5),'CHIMNEY':(0.4,2.3),'SKYLIGHT':(0.2,0.8),
 'PINE':(0.75,3.6),'OAK':(0.65,3.6),'LOG':(0.4,0.8),'STUMP':(0.55,0.6),'HUNTSTAND':(0.35,3.4),'BUSH':(0.25,1.2),
 'SHRINE':(0.3,2.2),'DUMPSTER':(0.3,1.3),'KUBEWHEEL':(0.2,2.1),'BLACKBOARD':(0.1,1.9),'TRIPOD':(0.45,1.7),'PARACHUTE':(0.2,0.9),
 'SERVER':(0.2,2.3),'ANVIL':(0.45,1.0),'FURNACE':(0.2,2.4),'XMASTREE':(0.35,3.4),'GIFTS':(0.25,1.1),'BEEHIVE':(0.4,1.3),'NET':(0.1,1.1),'FENCE':(0.05,2.2),
}

class Grid:
    """# mur, . podloga, , pas na podlodze, T/J spawny, + pole zajete przez przedmiot, A-E przedmioty"""
    def __init__(s, props, seed):
        s.g = [['#'] * N for _ in range(N)]
        s.props = props
        s.rnd = random.Random(seed)
    def dig(s, x0, z0, x1, z1):
        x0, x1 = sorted((x0, x1)); z0, z1 = sorted((z0, z1))
        for z in range(max(1, z0), min(N-2, z1)+1):
            for x in range(max(1, x0), min(N-2, x1)+1):
                if s.g[z][x] == '#': s.g[z][x] = '.'
    def wall(s, x0, z0, x1=None, z1=None):
        x1 = x0 if x1 is None else x1; z1 = z0 if z1 is None else z1
        for z in range(z0, z1+1):
            for x in range(x0, x1+1): s.g[z][x] = '#'
    def free(s, x, z): return 0 <= x < N and 0 <= z < N and s.g[z][x] in '.,TJ'
    def freecells(s): return [(x, z) for z in range(N) for x in range(N) if s.free(x, z)]
    def dist(s, src, blocked=()):
        d = {c: 0 for c in src if s.free(*c) and c not in blocked}
        q = deque(d)
        while q:
            x, z = q.popleft()
            for c in ((x+1, z), (x-1, z), (x, z+1), (x, z-1)):
                if c not in d and c not in blocked and s.free(*c): d[c] = d[(x, z)] + 1; q.append(c)
        return d
    def sight(s, a, b):
        """czy z pola a widac pole b (promien miedzy srodkami, tylko mury i wysokie przedmioty)"""
        n = int(max(abs(b[0]-a[0]), abs(b[1]-a[1])) * 6) + 1
        for i in range(n+1):
            x = a[0] + .5 + (b[0]-a[0]) * i / n; z = a[1] + .5 + (b[1]-a[1]) * i / n
            if s.g[int(z)][int(x)] == '#': return False
        return True
    def run(s, x0, z0, x1=None, z1=None):
        x1 = x0 if x1 is None else x1; z1 = z0 if z1 is None else z1
        for z in range(z0, z1+1):
            for x in range(x0, x1+1):
                if s.g[z][x] == '.': s.g[z][x] = ','

class Layout:
    """parametry ukladu; wszystko liczone dla lewej strony i odbijane (z drobnymi roznicami) na prawa"""
    def __init__(s, rnd, **kw):
        s.sw = [rnd.randint(8, 9), rnd.randint(8, 9)]        # szerokosc bombsite'ow
        s.sh = [rnd.randint(7, 9), rnd.randint(7, 9)]        # glebokosc
        s.sz = 2                                             # gorna krawedz
        s.lx = [rnd.randint(2, 3), rnd.randint(2, 3)]        # odsuniecie dlugiej drogi od brzegu
        s.lw = [3, 3]                                        # szerokosc dlugiej
        s.kink = [rnd.choice((-1, 0, 1, 2)), rnd.choice((-1, 0, 1, 2))]    # zalom dlugiej
        s.kz = [rnd.randint(17, 21), rnd.randint(17, 21)]
        s.mw = rnd.choice((3, 4))                            # szerokosc srodka
        s.mx = 16 - s.mw // 2 + rnd.choice((-1, 0, 0, 1))
        s.cz = [rnd.randint(13, 15), rnd.randint(13, 15)]    # lacznik srodek -> bombsite
        s.plaza = rnd.choice((0, 1, 1))                      # placyk na srodku
        s.yard = [rnd.choice((0, 0, 1)), rnd.choice((0, 0, 1))]     # poszerzenie dlugiej
        s.round = 0                                          # zaokraglone bombsite'y
        for k, v in kw.items(): setattr(s, k, v)

def build(g, L):
    """kopie spawny, bombsite'y i drogi; zwraca opis stref"""
    z = {}
    mx0, mx1 = L.mx, L.mx + L.mw - 1
    g.dig(11, 26, 20, 29)                                     # spawn ciemnych
    g.dig(12, 2, 19, 5)                                       # spawn jasnych
    sites = []
    for side in (0, 1):
        sw, sh = L.sw[side], L.sh[side]
        x0 = 2 if side == 0 else N - 2 - sw
        x1 = x0 + sw - 1; z0 = L.sz; z1 = z0 + sh - 1
        g.dig(x0, z0, x1, z1)
        sites.append((x0, z0, x1, z1))
    z['site'] = sites
    for side in (0, 1):
        x0, z0, x1, z1 = sites[side]
        # droga jasnych: spawn -> bombsite
        c = 3
        if side == 0: g.dig(x1, c, 12, c+1)
        else: g.dig(19, c, x0, c+1)
        # dluga droga ciemnych
        lw = OPT.get('lw', L.lw[side])
        a = L.lx[side] if side == 0 else N - L.lx[side] - lw
        k = L.kink[side] if side == 0 else -L.kink[side]
        kz = L.kz[side]
        if side == 0: g.dig(a, 27, 11, 28)
        else: g.dig(20, 27, a+lw-1, 28)
        g.dig(a, kz, a+lw-1, 28)
        g.dig(a+k, z1, a+k+lw-1, kz+1)
        z.setdefault('long', []).append((a + lw//2, kz + 3))
        z.setdefault('longentry', []).append((a + k + lw//2, z1 + 1))
        if L.yard[side]:
            ym = (z1 + kz) // 2
            if side == 0: g.dig(a+k, ym-2, a+k+lw+2, ym+2)
            else: g.dig(a+k-3, ym-2, a+k+lw-1, ym+2)
        # lacznik ze srodka
        cz = L.cz[side]
        if side == 0:
            ex = x1 - 2
            g.dig(ex, cz, mx0, cz+1); g.dig(ex, z1, ex+1, cz+1)
        else:
            ex = x0 + 1
            g.dig(mx1, cz, ex+1, cz+1); g.dig(ex, z1, ex+1, cz+1)
        z.setdefault('conentry', []).append((ex + (0 if side else 1), z1 + 1))
        z.setdefault('con', []).append((mx0 if side == 0 else mx1, cz))
    # srodek: od spawnu ciemnych do spawnu jasnych, z "drzwiami", ktore zaslaniaja widok na wylot
    g.dig(mx0, 6, mx1, 26)
    if L.plaza: g.dig(mx0-3, 17, mx1+3, 22)
    g.wall(mx0, 9, mx0 + L.mw//2, 9)
    g.wall(mx0 + L.mw//2 - 1 + (L.mw & 1), 11, mx1, 11)
    g.wall(mx0, 23, mx0 + L.mw//2 - 1, 23)
    z['mid'] = ((mx0 + mx1)//2, 19)
    z['mx'] = (mx0, mx1)
    z['midrect'] = (mx0-3 if L.plaza else mx0, 17, mx1+3 if L.plaza else mx1, 22)
    return z

OPT = {}                 # opcje biezacej mapy (z tabeli TUNE)
# Warianty ukladu osobno dla kazdej mapy (szersze lub zwezone wejscia, szerokosc drog, stanowiska obronne).
# UWAGA: w meczach botow na nowych losowaniach nie daly mierzalnej poprawy balansu wzgledem ukladu
# bazowego (patrz README, "Balans map"). door - szerokosc wejsc na bombsite w polach (0 = bez zwezenia),
# depth - dlugosc zwezenia, lw - szerokosc bocznych drog, mid - rzad zwezenia na srodku (0 = brak),
# dist - odleglosc stanowisk obronnych od wejsc, seed - inny wariant rozstawienia.
TUNE = {
    0: dict(door=2, depth=1, lw=3, mid=0, dist=6, seed=28),
    1: dict(door=0, depth=3, lw=2, mid=0, dist=4, seed=36),
    2: dict(door=2, depth=1, lw=3, mid=0, dist=6, seed=2),
    3: dict(door=2, depth=2, lw=3, mid=12, dist=4, seed=28),
    4: dict(door=0, depth=2, lw=3, mid=0, dist=4, seed=49),
    5: dict(door=2, depth=2, lw=2, mid=16, dist=8, seed=2),
    6: dict(door=2, depth=2, lw=3, mid=0, dist=4, seed=23),
    7: dict(door=0, depth=1, lw=3, mid=12, dist=6, seed=40),
    8: dict(door=0, depth=1, lw=3, mid=12, dist=8, seed=50),
    9: dict(door=2, depth=1, lw=3, mid=0, dist=8, seed=49),
    10: dict(door=2, depth=1, lw=3, mid=12, dist=8, seed=53),
    11: dict(door=0, depth=1, lw=2, mid=0, dist=6, seed=9),
    12: dict(door=2, depth=3, lw=3, mid=12, dist=4, seed=26),
    13: dict(door=0, depth=1, lw=2, mid=12, dist=8, seed=44),
    14: dict(door=2, depth=3, lw=3, mid=0, dist=4, seed=39),
    15: dict(door=0, depth=2, lw=3, mid=0, dist=8, seed=49),
    16: dict(door=2, depth=1, lw=3, mid=12, dist=4, seed=60),
    17: dict(door=0, depth=3, lw=2, mid=16, dist=4, seed=4),
    18: dict(door=2, depth=1, lw=2, mid=16, dist=8, seed=46),
    19: dict(door=0, depth=1, lw=3, mid=12, dist=6, seed=20),
    20: dict(door=0, depth=3, lw=3, mid=16, dist=4, seed=13),
    21: dict(door=0, depth=1, lw=2, mid=0, dist=8, seed=40),
    22: dict(door=2, depth=3, lw=3, mid=12, dist=8, seed=24),
    23: dict(door=0, depth=3, lw=2, mid=16, dist=8, seed=56),
    24: dict(door=2, depth=3, lw=3, mid=0, dist=8, seed=29),
    25: dict(door=0, depth=1, lw=3, mid=0, dist=6, seed=43),
    26: dict(door=0, depth=1, lw=2, mid=12, dist=4, seed=47),
    27: dict(door=2, depth=3, lw=3, mid=0, dist=6, seed=1),
    28: dict(door=2, depth=1, lw=3, mid=12, dist=8, seed=31),
    29: dict(door=2, depth=2, lw=3, mid=0, dist=4, seed=18),
    30: dict(door=0, depth=2, lw=2, mid=0, dist=6, seed=20),
    31: dict(door=0, depth=3, lw=3, mid=0, dist=8, seed=11),
    32: dict(door=2, depth=1, lw=3, mid=0, dist=6, seed=31),
    33: dict(door=0, depth=2, lw=3, mid=12, dist=6, seed=6),
}

def chokes(g, z):
    """zwezenie wejsc do bombsite'ow do waskich drzwi"""
    width, depth = OPT.get('door', 0), OPT.get('depth', 1)
    if not width: return
    for i in (0, 1):
        z1 = z['site'][i][3]
        for key in ('longentry', 'conentry'):
            ex, ez = z[key][i]
            if not g.free(ex, ez): continue
            lo = hi = ex
            while g.free(lo-1, ez): lo -= 1
            while g.free(hi+1, ez): hi += 1
            a = max(lo, min(hi - width + 1, ex - (width - 1) // 2))
            for zz in range(ez, ez + depth):
                for x in range(lo, hi+1):
                    if not (a <= x < a + width): g.wall(x, zz)
            z[key][i] = (a + (width-1)//2, ez)

def midchoke(g, z):
    zz = OPT.get('mid', 0)
    if not zz: return
    x0, x1 = z['mx']
    cells_ = [x for x in range(x0-4, x1+5) if g.free(x, zz)]
    keep = (x0 + x1) // 2
    for x in range(x0-4, x1+5):
        if x != keep and g.free(x, zz): g.wall(x, zz)

def midspots(g, z):
    zz = OPT.get('mid', 16) or 16
    x0, x1 = z['mx']
    door = ((x0 + x1) // 2, zz)
    lst = []
    for y in range(6, zz - 2):
        for x in range(x0, x1+1):
            if not g.free(x, y) or not clear_line(g, (x, y), door): continue
            d = zz - y
            cover = sum(not g.free(x+dx, y+dy) for dx, dy in ((1,0),(-1,0),(0,1),(0,-1)))
            lst.append((abs(d - 6) - min(cover, 2), x, y))
    lst.sort()
    spots = [(x, y) for _, x, y in lst[:6]] or [(door[0], 8)]
    while len(spots) < 6: spots.append(spots[len(spots) % len(spots)])
    return spots

def clear_line(g, a, b):
    n = int(max(abs(b[0]-a[0]), abs(b[1]-a[1])) * 6) + 1
    for i in range(n+1):
        x = int(a[0] + .5 + (b[0]-a[0]) * i / n); zz = int(a[1] + .5 + (b[1]-a[1]) * i / n)
        if g.g[zz][x] not in '.,TJ': return False
    return True

def holdspots(g, z):
    out = []
    for i in (0, 1):
        x0, z0, x1, z1 = z['site'][i]
        cand = {}
        for k, key in enumerate(('longentry', 'conentry')):
            door = z[key][i]
            lst = []
            for zz in range(z0, z1+1):
                for x in range(x0, x1+1):
                    if not g.free(x, zz): continue
                    d = ((x-door[0])**2 + (zz-door[1])**2) ** .5
                    if d < 3.0 or not clear_line(g, (x, zz), door): continue
                    cover = sum(not g.free(x+dx, zz+dz) for dx, dz in ((1,0),(-1,0),(0,1),(0,-1)))
                    both = clear_line(g, (x, zz), z['conentry' if k == 0 else 'longentry'][i])
                    lst.append((-(min(cover, 2) * 2 + both * 3 - abs(d - OPT.get('dist', 6)) * .3), x, zz))
            lst.sort()
            cand[k] = [(x, zz) for _, x, zz in lst]
        spots = []
        turn = 0
        while len(spots) < 6 and (cand[0] or cand[1]):
            c = cand[turn & 1] or cand[1 - (turn & 1)]
            p = c.pop(0)
            if all(abs(p[0]-q[0]) + abs(p[1]-q[1]) >= 2 for q in spots): spots.append(p); turn += 1
        if not spots: spots = [((x0+x1)//2, (z0+z1)//2)]
        while len(spots) < 6: spots.append(spots[len(spots) % max(1, len(spots))])
        out.append(spots[:6])
    return out

def roundsite(g, rect):
    x0, z0, x1, z1 = rect
    for x, z in ((x0, z0), (x0+1, z0), (x0, z0+1), (x1, z0), (x1-1, z0), (x1, z0+1), (x0, z1), (x1, z1)):
        g.wall(x, z)

def spawns(g):
    for i, (x, z) in enumerate(((16, 28), (14, 28), (18, 28), (13, 27), (19, 27))):
        assert g.free(x, z), ('spawn T', x, z); g.g[z][x] = 'T'
    for x, z in ((15, 3), (13, 3), (17, 3), (14, 2), (18, 2)):
        assert g.free(x, z), ('spawn J', x, z); g.g[z][x] = 'J'

def cells(rect):
    x0, z0, x1, z1 = rect
    return [(x, z) for z in range(z0, z1+1) for x in range(x0, x1+1)]

def metrics(g, z):
    T = [c for c in g.freecells() if g.g[c[1]][c[0]] == 'T']
    J = [c for c in g.freecells() if g.g[c[1]][c[0]] == 'J']
    dt, dj = g.dist(T), g.dist(J)
    m = {}
    mid = []
    for i, n in enumerate('AB'):
        sc = [c for c in cells(z['site'][i]) if g.free(*c)]
        cx = (z['site'][i][0] + z['site'][i][2]) // 2; cz = (z['site'][i][1] + z['site'][i][3]) // 2
        center = min(sc, key=lambda c: abs(c[0]-cx) + abs(c[1]-cz))
        mid.append(center)
        m['T'+n] = min(dt.get(c, 999) for c in sc)
        m['J'+n] = min(dj.get(c, 999) for c in sc)
    m['rot'] = g.dist([mid[0]]).get(mid[1], 999)
    m['sight'] = sum(g.sight(a, b) for a in T for b in J)
    return m, T, J, mid

def entries(g, z, i):
    """ile niezaleznych wejsc do bombsite'u maja ciemni: zamykamy jedno i sprawdzamy, czy drugie zostaje"""
    T = [c for c in g.freecells() if g.g[c[1]][c[0]] == 'T']
    J = [c for c in g.freecells() if g.g[c[1]][c[0]] == 'J']
    x0, z0, x1, z1 = z['site'][i]
    ring = {(x, zz) for x in range(x0-1, x1+2) for zz in range(z0, z1+2)}
    # wejscia od dolu: pola tuz pod bombsite'em
    below = [x for x in range(x0, x1+1) if g.free(x, z1+1)]
    groups = []
    for x in below:
        if groups and x == groups[-1][-1] + 1: groups[-1].append(x)
        else: groups.append([x])
    ways = 0
    for k, gr in enumerate(groups):
        blocked = {(x, z1+1) for j, other in enumerate(groups) if j != k for x in other}
        # bez drogi przez spawn jasnych
        blocked |= {(x, zz) for x in range(11, 21) for zz in range(2, 7)}
        d = g.dist(T, blocked)
        if any(c in d for c in cells(z['site'][i])): ways += 1
    return ways

SPAWN_BACK = 6          # o tyle pol spawn jasnych jest cofniety za bombsite'y (1 pole = 2 m)
H = N + SPAWN_BACK      # glebokosc gotowej mapy

def retreat(g, z):
    """cofa spawn jasnych: mape zbudowana na N x N przesuwa w dol i dokleja z tylu nowy spawn.
    Reszta ukladu zostaje bez zmian, wiec jasni maja o co najmniej SPAWN_BACK pol dalej na A i na B."""
    E = SPAWN_BACK
    rows = [['#'] * N for _ in range(E)] + [['.' if c == 'J' else c for c in r] for r in g.g]
    for zz in range(2, 6):                      # nowy spawn
        for x in range(12, 20): rows[zz][x] = '.'
    for zz in range(6, 2 + E):                  # przejscie do dawnego spawnu
        for x in range(12, 20):
            if rows[zz][x] == '#': rows[zz][x] = '.'
    for x, zz in ((15, 3), (13, 3), (17, 3), (14, 2), (18, 2)): rows[zz][x] = 'J'
    down = lambda p: (p[0], p[1] + E)
    z['site'] = [(a, b + E, c, d + E) for a, b, c, d in z['site']]
    for key in ('long', 'con', 'longentry', 'conentry', 'mids'): z[key] = [down(p) for p in z[key]]
    z['holds'] = [[down(p) for p in h] for h in z['holds']]
    z['mid'] = down(z['mid'])
    return [''.join(r) for r in rows]

def distances(rows):
    """najkrotsze drogi ze spawnow na bombsite'y (w polach): do sprawdzenia gotowej mapy"""
    def bfs(ch):
        d = {(x, zz): 0 for zz, r in enumerate(rows) for x, c in enumerate(r) if c == ch}
        q = deque(d)
        while q:
            x, zz = q.popleft()
            for a, b in ((x+1, zz), (x-1, zz), (x, zz+1), (x, zz-1)):
                if (a, b) not in d and rows[b][a] in '.,TJ': d[(a, b)] = d[(x, zz)] + 1; q.append((a, b))
        return d
    return bfs('T'), bfs('J')

def balanced(g, z):
    m, T, J, mid = metrics(g, z)
    errs = []
    if m['sight']: errs.append('widok spawn-spawn %d' % m['sight'])
    for n in 'AB':
        if not m['J'+n] + 8 <= m['T'+n]: errs.append('jasni nie sa pierwsi na ' + n)
        if m['T'+n] > 44: errs.append('za daleko na ' + n)
    if abs(m['TA'] - m['TB']) > 8: errs.append('ciemni nierowno')
    if abs(m['JA'] - m['JB']) > 5: errs.append('jasni nierowno')
    if m['rot'] > 34: errs.append('rotacja %d' % m['rot'])
    for i in (0, 1):
        if entries(g, z, i) < 2: errs.append('jedno wejscie na ' + 'AB'[i])
    return errs, m

def canput(g, z, name, w, d, x, zz, base):
    if x < 1 or zz < 1 or x+w > N-1 or zz+d > N-1: return False
    if any(g.g[zz+j][x+i] != '.' for i in range(w) for j in range(d)): return False
    for c in z['keep']:
        if x-0 <= c[0] < x+w and zz <= c[1] < zz+d: return False
    return True

class Dresser:
    def __init__(s, g, z):
        s.g, s.z = g, z
        s.base = s.snapshot()
        keep = []
        for key in ('long', 'longentry', 'conentry', 'con'): keep += z[key]
        keep += [z['mid']]
        for r in z['site']:
            x0, z0, x1, z1 = r
            keep += [((x0+x1)//2, (z0+z1)//2)]
        z['keep'] = keep
    def snapshot(s):
        m, T, J, mid = metrics(s.g, s.z)
        return m
    def put(s, k, x, zz, turn=False):
        g = s.g
        name, w, d = g.props['ABCDE'.index(k)]
        if turn: w, d = d, w
        if not canput(g, s.z, name, w, d, x, zz, s.base): return False
        old = [r[:] for r in g.g]
        for j in range(d):
            for i in range(w): g.g[zz+j][x+i] = '+'
        g.g[zz][x] = k.lower() if turn else k
        # przedmiot nie moze niczego odciac ani wydluzyc drog
        T = [c for c in g.freecells() if g.g[c[1]][c[0]] == 'T']
        if len(g.dist(T)) != len(g.freecells()): g.g = old; return False
        m = s.snapshot()
        if any(m[n] > s.base[n] + 3 for n in ('TA', 'TB', 'JA', 'JB', 'rot')): g.g = old; return False
        return True
    def scatter(s, k, rect, count, gap=1, turnable=True):
        """stawia do `count` sztuk w prostokacie, z odstepem od innych przedmiotow"""
        g = s.g
        x0, z0, x1, z1 = rect
        spots = [(x, zz) for zz in range(z0, z1+1) for x in range(x0, x1+1)]
        g.rnd.shuffle(spots)
        done = 0
        for x, zz in spots:
            if done >= count: break
            name, w, d = g.props['ABCDE'.index(k)]
            turn = turnable and w != d and g.rnd.random() < .5
            if turn: w, d = d, w
            near = any(0 <= zz+j < N and 0 <= x+i < N and g.g[zz+j][x+i] in '+ABCDEabcde'
                       for i in range(-gap, w+gap) for j in range(-gap, d+gap))
            if near: continue
            if s.put(k, x, zz, turn): done += 1
        return done

MAPS = []
BASE = dict(door=0)        # awaryjnie, gdy wariant z TUNE nie przechodzi testu ukladu

def theme(**kw):
    def deco(fn):
        idx = len(MAPS)
        last = None
        tries = [TUNE.get(idx, BASE)]
        for attempt in range(800):
            if attempt % 400 == 0:
                OPT.clear(); OPT.update(tries[0] if attempt == 0 else BASE)
                if attempt: print('uwaga: mapa', idx, 'bez poprawek z TUNE')
            seed = idx * 1000 + OPT.get('seed', 0) * 977 + attempt % 400
            rnd = random.Random(seed)
            g = Grid(kw['props'], seed)
            L = Layout(rnd, **kw.get('lay', {}))
            z = build(g, L)
            chokes(g, z)
            midchoke(g, z)
            if L.round:
                for r in z['site']: roundsite(g, r)
            spawns(g)
            errs, m = balanced(g, z)
            if errs: last = errs; continue
            d = Dresser(g, z)
            fn(g, z, d)
            errs, m = balanced(g, z)
            if errs: last = errs; continue
            x0, z0, x1, z1 = z['midrect']
            g.run((x0+x1)//2, 12, (x0+x1)//2, 25)
            z['holds'] = holdspots(g, z)
            z['mids'] = midspots(g, z)
            before = {k: m[k] for k in ('TA', 'TB', 'JA', 'JB')}
            kw['rows'] = retreat(g, z)
            dt, dj = distances(kw['rows'])
            for i, n in enumerate('AB'):
                x0, z0, x1, z1 = z['site'][i]
                sc = [(x, zz) for zz in range(z0, z1+1) for x in range(x0, x1+1)]
                m['T'+n] = min(dt.get(c, 999) for c in sc); m['J'+n] = min(dj.get(c, 999) for c in sc)
                assert m['J'+n] >= before['J'+n] + SPAWN_BACK, (idx, n, before, m)
                assert m['T'+n] == before['T'+n] and m['J'+n] + 8 <= m['T'+n], (idx, n, before, m)
            kw['zones'] = z; kw['m'] = m
            kw['used'] = sum(r.count(c) for r in kw['rows'] for c in 'ABCDEabcde')
            kw['opt'] = dict(OPT)
            MAPS.append(kw)
            return fn
        raise SystemExit('nie da sie zbudowac: %s %s' % (kw['name'], last))
    return deco

def dress(site=(), mid=(), long=(), spawn=(), extra=None):
    """typowe urzadzenie mapy: lista (klucz, liczba) dla stref"""
    def fn(g, z, d):
        if extra: extra(g, z, d)
        for k, n in site:
            for r in z['site']:
                x0, z0, x1, z1 = r
                d.scatter(k, (x0+1, z0+1, x1-1, z1-1), n)
        for k, n in mid:
            x0, z0, x1, z1 = z['midrect']
            d.scatter(k, (x0, z0, x1, z1), n)
        for k, n in long:
            for i in (0, 1):
                lx, lz = z['long'][i]; ex, ez = z['longentry'][i]
                d.scatter(k, (min(lx, ex)-2, ez, max(lx, ex)+2, 25), n, gap=2)
        for k, n in spawn:
            d.scatter(k, (11, 26, 20, 29), n)
            d.scatter(k, (12, 2, 19, 5), n)
    return fn

# ---- elementy ukladu charakterystyczne dla niektorych motywow
def colonnade(g, z, d):          # rzedy kolumn na placyku i w bombsite'ach
    x0, z0, x1, z1 = z['midrect']
    for zz in (z0+1, z1-1):
        d.put('A', x0+1, zz); d.put('A', x1-1, zz)
    for r in z['site']:
        sx0, sz0, sx1, sz1 = r
        for x, zz in ((sx0+2, sz0+2), (sx1-2, sz0+2), (sx0+2, sz1-2), (sx1-2, sz1-2)): d.put('A', x, zz)

def siteblock(g, z, d):          # maly budynek/blok na srodku kazdego bombsite'u (oslona z obu stron)
    for r in z['site']:
        x0, z0, x1, z1 = r
        cx, cz = (x0+x1)//2, (z0+z1)//2
        old = [row[:] for row in g.g]
        g.wall(cx-1, cz+1, cx, cz+1)
        m, T, J, mid = metrics(g, z)
        if len(g.dist(T)) != len(g.freecells()): g.g = old

def midisland(g, z, d):          # wyspa posrodku placyku
    x0, z0, x1, z1 = z['midrect']
    if x1 - x0 < 7: return
    cx, cz = (x0+x1)//2, (z0+z1)//2
    g.wall(cx-1, cz, cx+1, cz+1)

def centerpiece(k):
    def fn(g, z, d):
        name, w, dd = g.props['ABCDE'.index(k)]
        x0, z0, x1, z1 = z['midrect']
        for x, zz in ((x0+1, z0+1), (x1-w, z1-dd), (x0+1, z1-dd), (x1-w, z0+1)):
            if d.put(k, x, zz): break
        for r in z['site']:
            sx0, sz0, sx1, sz1 = r
            d.put(k, sx0+1, sz0+1) or d.put(k, sx1-w, sz0+1)
    return fn

def both(*fs):
    def fn(g, z, d):
        for f in fs: f(g, z, d)
    return fn

def nooks(n):                    # nieregularne wneki (las, kopalnia, ksiezyc)
    def fn(g, z, d):
        base = d.snapshot()
        done = 0
        for _ in range(500):
            if done >= n: break
            x, zz = g.rnd.randrange(2, N-3), g.rnd.randrange(12, 26)
            around = sum(g.free(x+i, zz+j) for i in (-1, 0, 1) for j in (-1, 0, 1))
            if g.g[zz][x] != '#' or not 2 <= around <= 4: continue
            old = [row[:] for row in g.g]
            g.dig(x, zz, x+1, zz+1)
            if balanced(g, z)[0]: g.g = old
            else: done += 1
        d.base = d.snapshot()
    return fn

def theme_map(name, floor, wall, h, sky, flags, run, props, lay=None, **dr):
    theme(name=name, floor=floor, wall=wall, h=h, sky=sky, flags=flags, run=run, props=props, lay=lay or {})(dress(**dr))

# ---------------------------------------------------------------- mapy w kolejnosci postaci
theme_map('Bazylika', ('MARBLE',(222,214,198),(150,60,50)), ('MARBLE',(214,200,172),(170,140,90)), 4.6, (150,176,214), 0, (160,25,35),
    [('COLUMN',1,1),('PEW',3,1),('ALTAR',4,2),('CANDLE',1,1),('STATUE',1,1)], lay=dict(plaza=1, mw=4),
    extra=both(colonnade, centerpiece('C')), site=[('B',2),('E',1)], mid=[('D',3),('B',2)], long=[('D',2),('E',1)], spawn=[('D',2)])
theme_map('Katedra', ('SLABS',(128,122,112),(90,84,76)), ('STAINED',(138,130,118),(60,80,170)), 5.0, (52,48,60), 0, (100,30,110),
    [('PEW',3,1),('ORGAN',4,1),('CONFESSIONAL',1,2),('ALTAR',3,1),('COLUMN',1,1)], lay=dict(plaza=1, cz=[14,14]),
    extra=both(centerpiece('B'), centerpiece('D')), site=[('E',3),('A',2)], mid=[('E',3),('A',1)], long=[('C',2)], spawn=[('E',2)])
theme_map('Zamek królewski', ('SLABS',(120,110,96),(78,70,60)), ('ASHLAR',(150,140,124),(80,70,60)), 4.4, (120,165,225), 0, (170,25,35),
    [('THRONE',2,1),('TABLE',1,4),('BARREL',1,1),('STATUE',1,1),('COLUMN',1,1)], lay=dict(plaza=1, mw=4),
    extra=both(midisland, siteblock, centerpiece('A')), site=[('B',1),('C',4)], mid=[('E',3),('D',2)], long=[('C',3),('D',1)], spawn=[('C',2)])
theme_map('Ogrody pałacowe', ('GRASS',(78,136,58),(52,104,40)), ('HEDGE',(44,100,44),(210,60,90)), 3.6, (140,190,240), 0, (205,185,140),
    [('FOUNTAIN',3,3),('ROSES',2,1),('STATUE',1,1),('BENCH',2,1),('OAK',1,1)], lay=dict(plaza=1, mw=4, yard=[1,1]),
    extra=centerpiece('A'), site=[('B',3),('C',2)], mid=[('C',2),('D',2),('E',2)], long=[('B',2),('E',2)], spawn=[('C',2)])
theme_map('Komisariat', ('TILES',(170,174,180),(128,134,142)), ('WAINSCOT',(214,216,208),(46,70,120)), 3.4, (80,84,92), 1, (40,60,120),
    [('DESK',2,1),('BARS',1,1),('POLICECAR',3,2),('LOCKER',1,1),('BENCH',2,1)], lay=dict(yard=[1,0]),
    extra=both(siteblock, centerpiece('C')), site=[('A',3),('D',3)], mid=[('A',2),('B',2)], long=[('D',2),('E',2),('B',1)], spawn=[('D',2)])
theme_map('Remiza strażacka', ('CONCRETE',(126,126,124),(224,180,40)), ('BRICK',(160,56,44),(210,200,190)), 3.8, (130,170,225), 0, (224,180,40),
    [('FIRETRUCK',2,4),('HOSE',1,1),('LOCKER',1,1),('BARREL',1,1),('TABLE',3,1)], lay=dict(plaza=1, yard=[1,1]),
    extra=centerpiece('A'), site=[('A',1),('B',2),('D',2)], mid=[('E',1),('B',2)], long=[('C',2),('D',2)], spawn=[('C',2)])
theme_map('Baza wojskowa', ('DIRT',(140,116,80),(96,100,56)), ('CORRUGATED',(92,102,66),(60,66,42)), 3.6, (160,180,196), 0, (96,84,60),
    [('SANDBAGS',3,1),('TENT',3,3),('CONTAINER',4,2),('JEEP',3,2),('CRATE',1,1)], lay=dict(yard=[1,1], plaza=1),
    extra=centerpiece('C'), site=[('A',3),('E',3)], mid=[('A',2),('D',1),('E',2)], long=[('A',1),('E',3)], spawn=[('B',1),('E',2)])
theme_map('Skwer pod sklepem', ('CONCRETE',(128,126,120),(98,96,92)), ('TENEMENT',(184,176,160),(70,64,58)), 4.8, (150,160,172), 0, (150,140,120),
    [('DUMPSTER',2,2),('LAMP',1,1),('BENCH',2,1),('CAR',3,2),('CRATE',2,2)], lay=dict(plaza=1, mw=4),
    extra=both(midisland, centerpiece('E')), site=[('A',2),('C',2),('B',2)], mid=[('A',2),('B',2)], long=[('D',1),('B',2)], spawn=[('B',1)])
theme_map('Rynek w Brudnowie', ('COBBLE',(96,90,82),(64,60,56)), ('TENEMENT',(150,138,120),(58,52,46)), 4.6, (96,98,108), 0, (150,40,36),
    [('DUMPSTER',2,2),('WRECK',3,2),('LAMP',1,1),('BENCH',2,1),('BARREL',1,1)], lay=dict(plaza=1, mw=4),
    extra=both(midisland, centerpiece('D')), site=[('A',1),('D',2),('C',3)], mid=[('A',2),('C',3)], long=[('B',1),('C',2),('E',1)], spawn=[('C',2)])
theme_map('Lotnisko', ('ASPHALT',(76,78,82),(230,230,230)), ('CORRUGATED',(150,160,172),(90,100,114)), 3.8, (130,185,245), 0, (232,196,40),
    [('PLANE',5,4),('CART',2,1),('BARREL',1,1),('CONTAINER',3,2),('CONE',1,1)], lay=dict(sw=[9,9], sh=[9,9], yard=[1,1], plaza=1),
    extra=centerpiece('A'), site=[('D',1),('B',2),('C',2)], mid=[('B',2),('D',1),('E',3)], long=[('E',3),('B',1)], spawn=[('E',2)])
theme_map('Szpital', ('TILES',(210,222,222),(180,200,200)), ('WAINSCOT',(236,240,238),(90,170,150)), 3.2, (200,206,204), 1, (80,150,190),
    [('BED',1,2),('CABINET',1,1),('SCREEN',1,2),('DRIP',1,1),('BENCH',2,1)], lay=dict(plaza=0, mw=4, lw=[3,3]),
    extra=siteblock, site=[('A',3),('B',3),('C',2)], mid=[('E',2),('B',1)], long=[('A',2),('D',2),('E',2)], spawn=[('B',2)])
theme_map('Przychodnia', ('CHECKER',(224,230,226),(120,180,170)), ('WAINSCOT',(238,236,226),(120,190,210)), 3.2, (206,208,200), 1, (230,150,90),
    [('CHAIRS',3,1),('DESK',3,1),('CABINET',1,1),('BED',2,1),('DRIP',1,1)], lay=dict(plaza=1, yard=[0,1]),
    extra=both(midisland, siteblock), site=[('B',2),('C',3),('D',1)], mid=[('A',3),('C',2)], long=[('C',2),('E',2)], spawn=[('C',2)])
theme_map('Wypadek na drodze', ('ASPHALT',(70,72,76),(230,230,230)), ('NOISEWALL',(120,150,130),(180,186,190)), 3.6, (116,130,160), 0, (236,236,236),
    [('AMBULANCE',2,3),('WRECK',3,2),('CONE',1,1),('CAR',2,3),('FIRETRUCK',2,4)], lay=dict(yard=[1,1], mw=4, plaza=1, lw=[3,3]),
    extra=centerpiece('E'), site=[('A',1),('D',1),('B',2),('C',3)], mid=[('D',2),('C',3),('B',1)], long=[('D',1),('C',3)], spawn=[('C',2)])
theme_map('Kuchnia restauracji', ('CHECKER',(230,230,224),(60,60,64)), ('SUBWAY',(240,242,240),(150,156,160)), 3.2, (190,180,166), 1, (150,90,60),
    [('COUNTER',4,1),('STOVE',3,1),('FRIDGE',1,1),('TABLE',2,2),('BARREL',1,1)], lay=dict(plaza=1),
    site=[('A',2),('B',1),('C',3),('E',2)], mid=[('D',3),('E',2)], long=[('C',2),('E',2)], spawn=[('C',2)])
theme_map('Kopalnia', ('GRAVEL',(70,62,54),(40,36,32)), ('ROCK',(82,72,62),(30,28,26)), 3.4, (16,14,12), 1, (120,110,100),
    [('MINECART',2,1),('SUPPORT',1,1),('ROCKS',1,1),('BARREL',1,1),('CRATE',1,1)], lay=dict(round=1, plaza=0, mw=3, kink=[2,2]),
    extra=nooks(14), site=[('C',3),('E',3),('A',2)], mid=[('A',2),('B',2)], long=[('C',2),('B',2),('A',1)], spawn=[('D',2)])
theme_map('Plac budowy', ('DIRT',(166,134,92),(120,96,66)), ('PLYWOOD',(190,150,90),(240,150,20)), 3.6, (150,190,232), 0, (140,140,136),
    [('SCAFFOLD',3,1),('BRICKS',1,1),('MIXER',1,1),('EXCAVATOR',3,3),('CONTAINER',4,2)], lay=dict(yard=[0,1], plaza=1),
    extra=both(siteblock, centerpiece('D')), site=[('A',2),('B',3),('E',1)], mid=[('A',1),('B',3),('C',1)], long=[('B',3),('C',1)], spawn=[('B',2)])
theme_map('Rozdzielnia', ('GRAVEL',(140,140,136),(92,92,90)), ('SUBSTATION',(176,180,184),(240,200,20)), 3.6, (150,176,200), 0, (240,200,20),
    [('TRANSFORMER',3,2),('SWITCHGEAR',4,1),('INSULATOR',1,1),('DRUM',1,1),('CABINET',1,1)], lay=dict(plaza=1, mw=4, sw=[9,9]),
    extra=centerpiece('A'), site=[('A',1),('B',1),('E',2),('D',2)], mid=[('A',1),('C',3)], long=[('D',2),('E',2),('C',1)], spawn=[('E',2)])
theme_map('Gospodarstwo', ('GRASS',(120,140,60),(150,110,60)), ('PLANKS',(150,60,40),(236,224,200)), 3.6, (144,196,244), 0, (150,112,70),
    [('CORN',1,4),('HAY',1,1),('TRACTOR',3,2),('BARREL',1,1),('WELL',2,2)], lay=dict(yard=[1,1], plaza=1),
    extra=centerpiece('E'), site=[('C',1),('B',4),('A',1)], mid=[('A',2),('B',3)], long=[('A',2),('B',2),('D',1)], spawn=[('B',2)])
theme_map('Sortownia pocztowa', ('CONCRETE',(150,146,138),(200,60,40)), ('BRICK',(188,150,100),(220,210,190)), 3.6, (120,112,100), 1, (240,190,30),
    [('SHELF',1,4),('PARCELS',1,1),('CONVEYOR',6,1),('MAILBOX',1,1),('DESK',2,1)], lay=dict(plaza=1),
    extra=siteblock, site=[('A',2),('B',3),('C',1)], mid=[('C',1),('B',2),('A',1)], long=[('B',2),('D',2)], spawn=[('D',2)])
theme_map('Sąd', ('PARQUET',(160,104,56),(116,70,36)), ('WOODPANEL',(220,206,180),(96,56,32)), 4.0, (110,86,64), 1, (100,24,40),
    [('JUDGEBENCH',5,1),('PEW',3,1),('BOOKCASE',1,3),('DESK',2,1),('COLUMN',1,1)], lay=dict(plaza=1, mw=4),
    extra=centerpiece('A'), site=[('B',2),('C',2),('E',2)], mid=[('E',4),('B',1)], long=[('D',1),('E',2)], spawn=[('E',2)])
theme_map('Klasztor', ('TERRACOTTA',(170,106,74),(130,80,56)), ('PLASTER',(222,206,172),(150,110,80)), 3.8, (160,184,222), 0, (90,130,60),
    [('WELL',2,2),('COLUMN',1,1),('BUSH',1,1),('CANDLE',1,1),('PEW',2,1)], lay=dict(plaza=1, mw=4),
    extra=both(centerpiece('A'), lambda g,z,d: [d.put('B', x, zz) for r in z['site'] for x, zz in ((r[0]+2, r[1]+2), (r[2]-2, r[3]-2))]),
    site=[('C',3),('E',2)], mid=[('B',4),('C',2)], long=[('C',2),('D',2)], spawn=[('D',2)])
theme_map('Baza księżycowa', ('REGOLITH',(130,130,134),(80,80,86)), ('HABITAT',(200,204,212),(60,100,200)), 3.4, (3,3,8), 2, (96,96,104),
    [('MODULE',4,3),('ROVER',3,2),('SOLAR',2,1),('ROCKS',1,1),('CRATE',1,1)], lay=dict(round=1, plaza=1, yard=[1,1]),
    extra=both(nooks(6), centerpiece('A')), site=[('B',1),('E',3),('D',2)], mid=[('C',2),('D',3)], long=[('D',3),('E',1)], spawn=[('E',2)])
theme_map('Cyrk', ('SAWDUST',(198,162,104),(160,124,76)), ('STRIPES',(206,36,44),(244,236,220)), 4.2, (70,40,90), 0, (200,30,40),
    [('PODIUM',2,2),('BALL',1,1),('CANNON',3,2),('CRATE',1,1),('LAMP',1,1)], lay=dict(round=1, plaza=1, mw=4, sw=[9,9], sh=[9,9]),
    extra=both(midisland, centerpiece('C')), site=[('A',3),('B',3),('D',2)], mid=[('A',2),('B',3)], long=[('B',2),('D',2)], spawn=[('E',2)])
theme_map('Dachy kamienic', ('ROOFTILES',(156,74,52),(100,46,34)), ('BRICK',(120,64,48),(160,150,140)), 3.2, (232,140,100), 8, (110,100,92),
    [('CHIMNEY',1,1),('SKYLIGHT',3,2),('CHIMNEY',3,1),('CRATE',1,1),('LAMP',1,1)], lay=dict(yard=[1,0], kink=[2,-1], mw=3),
    extra=siteblock, site=[('A',3),('B',1),('C',1),('D',2)], mid=[('A',3),('C',1)], long=[('A',3),('D',2)], spawn=[('E',2)])
theme_map('Las', ('FORESTFLOOR',(78,96,48),(104,78,48)), ('TREELINE',(30,64,34),(70,50,32)), 4.8, (150,186,214), 0, (140,112,74),
    [('PINE',1,1),('OAK',1,1),('LOG',3,1),('STUMP',1,1),('HUNTSTAND',2,2)], lay=dict(round=1, plaza=1, yard=[1,1]),
    extra=nooks(16), site=[('A',3),('B',2),('C',2),('D',2)], mid=[('A',3),('B',2),('E',1)], long=[('A',3),('C',1),('D',2)], spawn=[('D',2)])
# ---- nowe zawody
theme_map('Serwerownia', ('TILES',(86,92,104),(58,62,74)), ('HABITAT',(70,80,96),(40,200,140)), 3.4, (14,18,28), 1, (40,200,140),
    [('SERVER',1,3),('DESK',2,1),('CABINET',1,1),('CRATE',1,1),('SCREEN',1,2)], lay=dict(plaza=1),
    extra=siteblock, site=[('A',3),('B',2),('D',2)], mid=[('A',2),('B',2)], long=[('C',2),('D',2),('E',1)], spawn=[('B',2)])
theme_map('Kuźnia', ('COBBLE',(92,82,74),(58,50,46)), ('BRICK',(132,66,44),(90,84,80)), 3.6, (96,80,74), 0, (200,110,30),
    [('ANVIL',1,1),('FURNACE',3,2),('BARREL',1,1),('CRATE',2,2),('TABLE',3,1)], lay=dict(plaza=1, yard=[1,0]),
    extra=centerpiece('B'), site=[('A',3),('C',2),('E',1)], mid=[('A',3),('D',2)], long=[('C',2),('D',1),('E',1)], spawn=[('C',2)])
theme_map('Dzielnica neonów', ('ASPHALT',(52,48,60),(230,60,160)), ('TENEMENT',(110,70,120),(40,30,60)), 4.8, (20,12,40), 0, (230,60,160),
    [('LAMP',1,1),('CAR',3,2),('BENCH',2,1),('STALL',2,2),('BARREL',1,1)], lay=dict(plaza=1, kink=[2,1]),
    extra=both(midisland, centerpiece('B')), site=[('D',2),('E',3),('A',2)], mid=[('A',3),('C',2)], long=[('A',2),('E',2),('C',1)], spawn=[('A',2)])
theme_map('Wioska Mikołaja', ('REGOLITH',(232,238,246),(186,200,220)), ('PLANKS',(150,40,40),(240,244,250)), 3.6, (60,80,130), 0, (200,40,40),
    [('XMASTREE',2,2),('GIFTS',1,1),('CRATE',2,2),('LAMP',1,1),('BENCH',2,1)], lay=dict(plaza=1, mw=4, yard=[1,1]),
    extra=centerpiece('A'), site=[('A',1),('B',4),('C',2)], mid=[('A',1),('B',3),('D',2)], long=[('B',3),('A',1),('D',1)], spawn=[('B',2)])
theme_map('Piekarnia', ('CHECKER',(236,222,196),(170,110,70)), ('BRICK',(196,128,80),(230,214,190)), 3.4, (230,190,140), 1, (170,110,70),
    [('STOVE',3,1),('COUNTER',4,1),('SHELF',1,4),('PARCELS',1,1),('TABLE',2,2)], lay=dict(plaza=1),
    extra=siteblock, site=[('A',2),('E',1),('D',3),('B',1)], mid=[('E',2),('D',3)], long=[('D',3),('C',1)], spawn=[('D',2)])
theme_map('Pasieka', ('GRASS',(110,152,56),(80,118,40)), ('HEDGE',(70,110,40),(240,200,40)), 3.4, (160,204,244), 0, (190,160,100),
    [('BEEHIVE',1,1),('OAK',1,1),('BUSH',1,1),('LOG',3,1),('WELL',2,2)], lay=dict(plaza=1, yard=[1,1], round=1),
    extra=both(nooks(8), centerpiece('E')), site=[('A',5),('D',2),('C',2)], mid=[('A',4),('B',2)], long=[('B',2),('C',2),('A',2)], spawn=[('A',2)])
theme_map('Kamienica w remoncie', ('PARQUET',(176,140,96),(130,100,66)), ('PLASTER',(214,214,206),(90,150,200)), 3.4, (200,206,214), 1, (90,150,200),
    [('SCAFFOLD',3,1),('BARREL',1,1),('SHELF',1,3),('CRATE',1,1),('SCREEN',1,2)], lay=dict(plaza=0, mw=4, yard=[1,1]),
    extra=siteblock, site=[('A',2),('B',3),('D',3)], mid=[('B',2),('D',1)], long=[('A',1),('B',2),('E',2)], spawn=[('B',2)])
theme_map('Dojo', ('PARQUET',(198,160,104),(150,112,70)), ('WOODPANEL',(236,228,210),(140,30,30)), 4.0, (170,140,110), 1, (160,30,30),
    [('STUMP',1,1),('COLUMN',1,1),('SCREEN',1,2),('BENCH',2,1),('STATUE',1,1)], lay=dict(plaza=1, mw=4),
    extra=lambda g,z,d: [d.put('B', x, zz) for r in z['site'] for x, zz in ((r[0]+2, r[1]+2), (r[2]-2, r[1]+2), (r[0]+2, r[3]-2), (r[2]-2, r[3]-2))],
    site=[('C',2),('E',1),('A',2)], mid=[('E',2),('A',3),('C',1)], long=[('D',2),('C',1)], spawn=[('E',2)])
theme_map('Korty tenisowe', ('TERRACOTTA',(188,100,60),(236,236,230)), ('HEDGE',(40,96,52),(240,240,240)), 3.4, (150,200,245), 0, (240,240,236),
    [('NET',4,1),('BENCH',2,1),('BALL',1,1),('CABINET',1,1),('CONE',1,1)], lay=dict(plaza=1, yard=[1,1], sw=[9,9]),
    extra=centerpiece('A'), site=[('A',2),('B',2),('D',2)], mid=[('A',2),('C',3)], long=[('B',2),('D',2),('E',2)], spawn=[('C',2)])

theme_map('Open space', ('PARQUET',(170,170,176),(122,122,130)), ('WAINSCOT',(226,228,232),(60,130,110)), 3.4, (170,200,225), 1, (60,150,120),
    [('DESK',2,1),('CABINET',1,1),('SCREEN',1,2),('CHAIRS',3,1),('TABLE',2,2)], lay=dict(plaza=1, mw=4),
    extra=siteblock, site=[('A',4),('C',2),('B',2)], mid=[('C',2),('A',3)], long=[('B',2),('C',2)], spawn=[('B',2)])
theme_map('Rezydencja', ('MARBLE',(238,234,226),(176,146,86)), ('MARBLE',(246,246,244),(226,226,228)), 3.4, (170,200,230), 0, (120,122,128),   # elewacja biala (bez zoltych zylek)
    [('TABLE',2,1),('BENCH',2,1),('COUNTER',1,1),('FRIDGE',1,1),('BED',1,2),('DESK',2,1),('BUSH',1,1),('PINE',1,1),('CAR',3,2),('FENCE',1,1),('FOUNTAIN',2,2),('SOLAR',1,1),('BOOKCASE',2,1),('SHELF',2,1),('CABINET',1,1),('NET',2,1),('DUMPSTER',1,1),('CORN',1,1),('ROSES',1,1),('COLUMN',1,1),('STATUE',1,1),('LAMP',1,1),('CRATE',1,1),('HUNTSTAND',2,2)], lay=dict(plaza=1),
    extra=both(midisland, centerpiece('E')), site=[('A',2),('B',2),('D',2)], mid=[('B',3),('E',2)], long=[('C',2),('B',2),('E',1)], spawn=[('B',2)])
theme_map('Bar z kebabem', ('CHECKER',(232,228,214),(180,50,40)), ('TENEMENT',(214,140,70),(90,40,30)), 4.0, (140,180,225), 0, (200,60,40),
    [('COUNTER',4,1),('STOVE',3,1),('FRIDGE',1,1),('TABLE',2,2),('LAMP',1,1)], lay=dict(plaza=1, yard=[1,0]),
    extra=siteblock, site=[('A',2),('B',1),('D',2),('C',2)], mid=[('D',3),('E',2)], long=[('C',3),('E',2)], spawn=[('E',2)])
theme_map('Osiedle', ('ASPHALT',(96,98,104),(240,240,236)), ('TENEMENT',(170,176,170),(90,110,130)), 4.8, (150,180,215), 0, (150,150,150),
    [('CAR',3,2),('BENCH',2,1),('BUSH',1,1),('CONTAINER',3,2),('LAMP',1,1)], lay=dict(plaza=1, mw=4, yard=[0,1]),
    extra=both(midisland, centerpiece('E')), site=[('A',2),('C',3),('B',2)], mid=[('B',2),('C',2)], long=[('A',1),('C',3),('E',1)], spawn=[('C',2)])
theme_map('Zbrojownia', ('SLABS',(106,100,96),(70,66,62)), ('ASHLAR',(124,118,112),(66,60,54)), 4.2, (24,22,24), 1, (150,30,35),
    [('STATUE',1,1),('ANVIL',1,1),('BARREL',1,1),('CANNON',2,1),('COLUMN',1,1)], lay=dict(plaza=1),
    extra=both(colonnade, centerpiece('A')), site=[('D',2),('C',2),('B',1)], mid=[('A',3),('C',2)], long=[('A',2),('C',2),('D',1)], spawn=[('C',2)])
theme_map('Warsztat samochodowy', ('CONCRETE',(146,144,140),(100,98,94)), ('CORRUGATED',(110,128,150),(230,140,30)), 3.6, (150,175,205), 0, (230,160,30),
    [('CAR',3,2),('SHELF',1,3),('BARREL',1,1),('CRATE',1,1),('CABINET',1,1)], lay=dict(plaza=1),
    extra=both(siteblock, centerpiece('C')), site=[('A',2),('B',2),('C',2),('D',2)], mid=[('C',2),('D',3)], long=[('B',2),('C',3)], spawn=[('E',2)])

# ---- druga seria postaci (2.3): Tomek, Marek, Katarzyna, Krzychu, Zona Krzycha, PeeDee
theme_map('Klaster Kubernetesa', ('TILES',(38,48,72),(26,34,54)), ('HABITAT',(34,52,96),(70,130,255)), 3.4, (12,16,32), 1, (60,120,240),
    [('SERVER',1,3),('KUBEWHEEL',1,1),('DESK',2,1),('CABINET',1,1),('CRATE',1,1)], lay=dict(plaza=1),
    extra=both(siteblock, centerpiece('B')), site=[('A',3),('B',1),('D',2)], mid=[('A',2),('C',1)], long=[('C',2),('D',2),('E',1)], spawn=[('E',2)])
theme_map('Katedra matematyki', ('PARQUET',(166,124,84),(122,88,58)), ('WOODPANEL',(206,196,176),(92,62,42)), 3.8, (176,166,146), 1, (90,60,40),
    [('BOOKCASE',1,3),('BLACKBOARD',3,1),('DESK',2,1),('CHAIRS',3,1),('TABLE',2,2)], lay=dict(plaza=1, mw=4),
    extra=both(siteblock, centerpiece('E')), site=[('A',2),('C',2),('D',2)], mid=[('E',2),('B',1)], long=[('A',2),('D',2),('C',1)], spawn=[('D',2)])
theme_map('Redakcja', ('PARQUET',(186,182,176),(146,142,136)), ('WAINSCOT',(232,230,226),(190,60,72)), 3.4, (214,212,206), 1, (190,60,72),
    [('DESK',2,1),('SCREEN',1,2),('SHELF',1,3),('TRIPOD',1,1),('CHAIRS',3,1)], lay=dict(plaza=1),
    extra=both(siteblock, centerpiece('D')), site=[('A',2),('D',1),('E',2)], mid=[('A',2),('B',2)], long=[('C',2),('E',2),('A',1)], spawn=[('B',2)])
theme_map('Pub po wdrożeniu', ('PARQUET',(122,80,46),(88,56,32)), ('BRICK',(132,72,52),(204,192,172)), 3.4, (70,48,36), 1, (232,172,52),
    [('COUNTER',4,1),('BARREL',1,1),('TABLE',2,2),('CHAIRS',3,1),('LAMP',1,1)], lay=dict(plaza=1, yard=[1,0]),
    extra=siteblock, site=[('A',2),('B',2),('C',2)], mid=[('C',2),('D',2)], long=[('B',2),('D',2),('E',1)], spawn=[('D',2)])
theme_map('Park biegowy', ('TERRACOTTA',(184,92,62),(152,72,50)), ('HEDGE',(62,124,58),(232,232,228)), 3.6, (152,198,242), 0, (204,84,54),
    [('BENCH',2,1),('BUSH',1,1),('LAMP',1,1),('OAK',1,1),('FOUNTAIN',2,2)], lay=dict(plaza=1, yard=[1,1], round=1),
    extra=centerpiece('E'), site=[('A',2),('B',2),('D',1)], mid=[('B',2),('E',1),('C',1)], long=[('A',2),('B',2),('D',1)], spawn=[('B',2)])
theme_map('Lądowisko skoczków', ('GRASS',(112,152,72),(92,128,58)), ('TREELINE',(38,84,42),(72,62,42)), 4.8, (144,198,250), 0, (228,60,40),
    [('PARACHUTE',3,2),('PLANE',4,3),('CRATE',1,1),('CONE',1,1),('LAMP',1,1)], lay=dict(sw=[9,9], sh=[9,9], yard=[1,1], plaza=1),
    extra=centerpiece('B'), site=[('A',1),('C',2),('D',2)], mid=[('A',2),('C',2)], long=[('C',2),('D',1),('A',1)], spawn=[('C',2)])

# ---- Michal (kult Jana Pawla II) i Prezydent
theme_map('Wadowice, rynek papieski', ('SLABS',(190,180,160),(150,140,120)), ('PLASTER',(236,226,196),(150,120,70)), 4.2, (180,206,240), 0, (232,200,80),
    [('SHRINE',1,1),('STATUE',1,1),('BENCH',2,1),('CANDLE',1,1),('FOUNTAIN',2,2)], lay=dict(plaza=1, mw=4),
    extra=both(siteblock, centerpiece('E')), site=[('A',2),('D',2),('B',1)], mid=[('C',2),('A',1)], long=[('C',2),('D',2),('B',1)], spawn=[('C',2)])
theme_map('Pałac Prezydencki', ('MARBLE',(214,208,196),(120,110,100)), ('MARBLE',(228,222,210),(140,120,70)), 4.4, (170,190,220), 1, (150,30,40),
    [('COLUMN',1,1),('BOOKCASE',3,1),('DESK',2,1),('PODIUM',1,1),('STATUE',1,1)], lay=dict(plaza=1, mw=4),
    extra=both(colonnade, centerpiece('E')), site=[('A',2),('C',1),('D',1)], mid=[('B',2),('C',1)], long=[('B',2),('D',1),('A',1)], spawn=[('B',2)])

# ---------------------------------------------------------------- zapis
def emit(path):
    assert len(MAPS) == 48, len(MAPS)
    kinds_f = sorted({m['floor'][0] for m in MAPS} | {'DECK'}); kinds_w = sorted({m['wall'][0] for m in MAPS} | {'HULL'}); names = list(PROPS)   # DECK/HULL: tekstury dawnego Statku zostaja w silniku
    o = ['/* mapy.h - %d map do trybu z bomba (generuje tools/mapgen.py).' % len(MAPS),
         ' * # mur, . podloga, , pas na podlodze, T spawn ciemnych, J spawn jasnych, A-E przedmioty motywu (male: obrocone), + zajete */',
         '#define NMAPS %d' % len(MAPS),
         'enum { %s };' % ', '.join('FL_' + k for k in kinds_f),
         'enum { %s };' % ', '.join('WL_' + k for k in kinds_w),
         'enum { %s, PR_COUNT };' % ', '.join('PR_' + k for k in names),
         '#define MF_CEILING 1\n#define MF_STARS 2\n#define MF_SEA 4\n#define MF_CITY 8',
         '/* wysokosci pola w jednostkach 0,25 m: grunt, kierunek skosu (1 +x, 2 -x, 3 +z, 4 -z), przyrost skosu, pomost */',
         'typedef struct { unsigned char h, ramp, rise, deck; } Lvl;',
         '/* drabina: pole u dolu, kierunek do wyzszego pola (0 +x, 1 -x, 2 +z, 3 -z), wysokosc dolu i gory (0,25 m) */',
         'typedef struct { unsigned char x, z, dir, y0, y1; } LadDef;',
         '/* drzwi: prostokat pol w poprzek przejscia, os skrzydel (0 wzdluz x, 1 wzdluz z), rodzaj (0 otwierane, 1 uchylona brama) */',
         'typedef struct { unsigned char x0, z0, x1, z1, axis, kind, fl; } DoorDef;',
         'typedef struct { float inset, h; } PropDef;',
         'static const PropDef PROPDEF[PR_COUNT] = {']
    for k in names: o.append('    { %.2ff, %.2ff },   /* %s */' % (PROPS[k][0], PROPS[k][1], k))
    o += ['};', 'typedef struct { int type, w, d; } Slot;',
          '/* dekoracje bez siatki pol (dom: dach, kominy, meble pietra): k - rodzaj, f - flagi (1 bryla pelna, 2 os kalenicy x), c - dwa kolory */',
          'typedef struct { char k; unsigned char f, c[6]; float x, y, z, w, h, d; } Deco;',
          'typedef struct {', '    const wchar_t *name;', '    int floorKind; unsigned char fa[3], fb[3];',
          '    int wallKind; unsigned char wa[3], wb[3];', '    float wallH; unsigned char sky[3]; int flags; unsigned char run[3];',
          '    Slot slot[24];', '    unsigned char site[2][4];        /* bombsite A i B: x0, z0, x1, z1 */',
          '    unsigned char way[2][2][2];      /* [A/B][dluga/lacznik]: punkt po drodze */',
          '    unsigned char entry[2][2][2];    /* [A/B][dluga/lacznik]: wejscie na bombsite */',
          '    unsigned char mid[2];', '    unsigned char hold[2][6][2];', '    unsigned char midhold[6][2];', '    const char *row[MHMAX];',
          '    const Lvl *lvl;                  /* NULL: mapa plaska */', '    const wchar_t *base;             /* uklad, na ktorym sie wzoruje (tryb klasyczny) */',
          '    unsigned char siteUp[2];         /* bombsite na pomoscie */', '    int w, h;                        /* rozmiar mapy w polach */',
          '    const LadDef *lad; int nlad;     /* drabiny (tryb klasyczny) */', '    const DoorDef *door; int ndoor;  /* drzwi i bramy */', '    const unsigned char *win; int nwin;     /* do rozbicia z ukladu: trojki x, z, rodzaj (0 szyba w przejsciu HP 10, 1 trampolina z siatka HP 100) */', '} MapDef;', 'static const MapDef MAPS[NMAPS] = {']
    c = lambda t: '{%d,%d,%d}' % t
    pt = lambda p: '{%d,%d}' % tuple(p)
    for i, m in enumerate(MAPS):
        z = m['zones']
        o.append(' { /* %d */ L"%s",' % (i, m['name']))
        o.append('   FL_%s, %s, %s, WL_%s, %s, %s, %.1ff, %s, %d, %s,' % (m['floor'][0], c(m['floor'][1]), c(m['floor'][2]), m['wall'][0],
                 c(m['wall'][1]), c(m['wall'][2]), m['h'], c(m['sky']), m['flags'], c(m['run'])))
        o.append('   { %s },' % ', '.join('{PR_%s,%d,%d}' % s for s in (list(m['props']) + [('COLUMN',1,1)] * 24)[:24]))
        o.append('   { %s },' % ', '.join('{%d,%d,%d,%d}' % r for r in z['site']))
        o.append('   { %s },' % ', '.join('{%s,%s}' % (pt(z['long'][k]), pt(z['con'][k])) for k in (0, 1)))
        o.append('   { %s },' % ', '.join('{%s,%s}' % (pt(z['longentry'][k]), pt(z['conentry'][k])) for k in (0, 1)))
        o.append('   %s,' % pt(z['mid']))
        o.append('   { %s },' % ', '.join('{%s}' % ','.join(pt(p) for p in z['holds'][k]) for k in (0, 1)))
        o.append('   { %s },' % ', '.join(pt(p) for p in z['mids']))
        o.append('   {' + ',\n    '.join('"%s"' % r for r in m['rows']) + '}, 0, 0, {0,0}, %d, %d },' % (len(m['rows'][0]), len(m['rows'])))
    o.append('};')
    o += classic_lines(MAPS)
    open(path, 'w', encoding='utf-8').write('\n'.join(o) + '\n')
    print('map:', len(MAPS), 'unikalne uklady:', len({tuple(m['rows']) for m in MAPS}))
    for k in ('TA', 'TB', 'JA', 'JB', 'rot', 'sight'):
        v = [m['m'][k] for m in MAPS]
        print('  %-5s min %d max %d' % (k, min(v), max(v)))
    print('  przedmioty na mape: min %d max %d' % (min(m['used'] for m in MAPS), max(m['used'] for m in MAPS)))

emit(sys.argv[1])
