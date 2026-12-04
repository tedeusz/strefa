#!/usr/bin/env python3
# Projekt 25 map; zapisuje mapy.h i sprawdza, czy kazde wolne pole jest osiagalne.
import sys
from collections import deque

N = 24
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
}

class Grid:
    def __init__(s, props):
        s.g = [['.'] * N for _ in range(N)]
        s.props = props
        for i in range(N):
            s.g[0][i] = s.g[N-1][i] = s.g[i][0] = s.g[i][N-1] = '#'
    def wall(s, x0, z0, x1=None, z1=None):
        x1 = x0 if x1 is None else x1; z1 = z0 if z1 is None else z1
        for z in range(z0, z1+1):
            for x in range(x0, x1+1): s.g[z][x] = '#'
    def open(s, *cells):
        for x, z in cells: s.g[z][x] = '.'
    def room(s, x0, z0, x1, z1, doors):
        s.wall(x0, z0, x1, z0); s.wall(x0, z1, x1, z1); s.wall(x0, z0, x0, z1); s.wall(x1, z0, x1, z1)
        s.open(*doors)
    def put(s, k, *cells, turn=False):
        name, w, d = s.props['ABCDE'.index(k)]
        if turn: w, d = d, w
        for x, z in cells:
            for j in range(d):
                for i in range(w):
                    assert 0 < x+i < N-1 and 0 < z+j < N-1 and s.g[z+j][x+i] in '.,', (k, name, x, z, s.g[z+j][x+i])
                    s.g[z+j][x+i] = '+'
            s.g[z][x] = k.lower() if turn else k
    def run(s, x0, z0, x1=None, z1=None):
        x1 = x0 if x1 is None else x1; z1 = z0 if z1 is None else z1
        for z in range(z0, z1+1):
            for x in range(x0, x1+1):
                if s.g[z][x] == '.': s.g[z][x] = ','
    def ring(s, cx, cz, r):
        for z in range(N):
            for x in range(N):
                d = ((x-cx)**2 + (z-cz)**2) ** .5
                if r - .6 < d < r + .6 and s.g[z][x] == '.': s.g[z][x] = ','
    def spawn(s, x, z):
        assert s.g[z][x] in '.,', ('spawn', x, z, s.g[z][x]); s.g[z][x] = 'S'
    def check(s, name):
        free = {(x, z) for z in range(N) for x in range(N) if s.g[z][x] in '.,S'}
        start = next((x, z) for x, z in free if s.g[z][x] == 'S')
        seen = {start}; q = deque([start])
        while q:
            x, z = q.popleft()
            for c in ((x+1, z), (x-1, z), (x, z+1), (x, z-1)):
                if c in free and c not in seen: seen.add(c); q.append(c)
        lost = free - seen
        # male zamkniete kieszenie zamieniamy w sciane
        assert len(lost) <= 6, (name, 'niedostepne pola', sorted(lost)[:20])
        for x, z in lost: s.g[z][x] = '#'
        assert len(seen) > 180, (name, 'za malo miejsca', len(seen))

# ---------------------------------------------------------------- 25 map
def L(*a): return list(a)
MAPS = []
def theme(**kw):
    def deco(fn):
        g = Grid(kw['props']); fn(g); g.check(kw['name']); kw['rows'] = [''.join(r) for r in g.g]; MAPS.append(kw); return fn
    return deco

# 0 Papiez: bazylika - nawa glowna z kolumnadami i baldachimem
@theme(name='Bazylika', floor=('MARBLE',(222,214,198),(150,60,50)), wall=('MARBLE',(214,200,172),(170,140,90)), h=4.6, sky=(150,176,214), flags=0,
       run=(160,25,35), props=[('COLUMN',1,1),('PEW',3,1),('ALTAR',4,2),('CANDLE',1,1),('STATUE',1,1)])
def m(g):
    for z in (5,8,11,14,17): g.put('A',(6,z),(17,z))
    for z in (10,12,15,17): g.put('B',(8,z),(13,z))
    g.put('C',(10,3)); g.put('D',(8,3),(15,3),(8,6),(15,6))
    for z in (4,9,14,19): g.put('E',(2,z),(21,z))
    g.wall(1,7,3,7); g.wall(20,7,22,7); g.wall(1,16,3,16); g.wall(20,16,22,16)
    g.run(11,6,12,21); g.spawn(11,21)

# 1 Biskup: katedra na planie krzyza
@theme(name='Katedra', floor=('SLABS',(128,122,112),(90,84,76)), wall=('STAINED',(138,130,118),(60,80,170)), h=5.0, sky=(52,48,60), flags=0,
       run=(100,30,110), props=[('PEW',3,1),('ORGAN',4,1),('CONFESSIONAL',1,2),('ALTAR',3,1),('COLUMN',1,1)])
def m(g):
    g.wall(1,1,5,5); g.wall(18,1,22,5); g.wall(1,15,5,22); g.wall(18,15,22,22)
    g.put('D',(10,3)); g.put('B',(10,21))
    for z in (12,14,16,18): g.put('A',(7,z),(14,z))
    g.put('C',(1,8),(1,12),(22,8),(22,12))
    for p in ((8,6),(15,6),(8,10),(15,10),(4,8),(19,8),(4,13),(19,13)): g.put('E',p)
    g.run(11,5,12,19); g.run(2,10,21,10); g.spawn(11,20)

# 2 Krol: zamek z sala tronowa, basztami i dziedzincem
@theme(name='Zamek królewski', floor=('SLABS',(120,110,96),(78,70,60)), wall=('ASHLAR',(150,140,124),(80,70,60)), h=4.4, sky=(120,165,225), flags=0,
       run=(170,25,35), props=[('THRONE',2,1),('TABLE',1,4),('BARREL',1,1),('STATUE',1,1),('COLUMN',1,1)])
def m(g):
    g.room(5,1,18,12,[(11,12),(12,12),(5,6),(18,6)])
    g.put('A',(11,2)); g.put('B',(8,5),(15,5)); g.put('D',(9,2),(14,2)); g.put('E',(7,3),(16,3),(7,10),(16,10))
    for x0 in (1,19):
        for z0 in (1,19): g.room(x0,z0,x0+3,z0+3,[(x0+3 if x0==1 else x0, z0+1),(x0+1, z0+3 if z0==1 else z0)])
    g.put('C',(6,15),(7,15),(6,16),(16,18),(17,18),(2,10),(2,11),(21,13),(21,14))
    g.put('D',(9,15),(14,15))
    g.wall(8,19,9,19); g.wall(14,19,15,19)
    g.run(11,3,12,21); g.spawn(11,21)

# 3 Krolowa: ogrod z zywoplotami, fontanna i rozami
@theme(name='Ogrody pałacowe', floor=('GRASS',(78,136,58),(52,104,40)), wall=('HEDGE',(44,100,44),(210,60,90)), h=3.6, sky=(140,190,240), flags=0,
       run=(205,185,140), props=[('FOUNTAIN',4,4),('ROSES',2,1),('STATUE',1,1),('BENCH',2,1),('OAK',1,1)])
def m(g):
    for x0,x1 in ((3,8),(15,20)):
        for z in (4,19): g.wall(x0,z,x1,z)
        for z0,z1 in ((5,8),(15,18)): g.wall(x0 if x0==3 else x1, z0, x0 if x0==3 else x1, z1)
    g.wall(7,8,8,8); g.wall(15,8,16,8); g.wall(7,15,8,15); g.wall(15,15,16,15)
    g.put('A',(10,10))
    g.put('B',(5,6),(17,6),(5,17),(17,17),(10,5),(12,5),(10,18),(12,18))
    g.put('C',(8,11),(15,11),(8,12),(15,12)); g.put('D',(1,11),(21,11),(11,2),(11,21))
    g.put('E',(2,2),(21,2),(2,21),(21,21),(6,11),(17,12))
    g.run(11,3,12,9); g.run(11,14,12,20); g.run(2,13,21,13); g.run(2,10,21,10); g.spawn(9,21)

# 4 Policjant: komisariat - biura, cele z kratami, parking
@theme(name='Komisariat', floor=('TILES',(170,174,180),(128,134,142)), wall=('WAINSCOT',(214,216,208),(46,70,120)), h=3.4, sky=(80,84,92), flags=1,
       run=(40,60,120), props=[('DESK',2,1),('BARS',1,1),('POLICECAR',3,2),('LOCKER',1,1),('BENCH',2,1)])
def m(g):
    for x in (5,9,13,17): g.wall(x,1,x,5)
    for x in (1,6,10,14,18):
        g.put('B',(x,6),(x+1,6),(x+2,6))
    g.put('B',(4,6),(21,6),(22,6))
    for x in (4,6,10,14,18):
        if g.g[6][x]=='+' or g.g[6][x]=='B': g.g[6][x]='.'
    g.room(1,9,9,15,[(5,9),(9,12),(5,15)]); g.room(14,9,22,15,[(18,9),(14,12),(18,15)])
    g.put('A',(3,11),(6,11),(3,13),(6,13),(16,11),(19,11),(16,13),(19,13))
    g.put('D',(1+1,10),(8,10),(15,10),(21,10),(2,14),(21,14))
    g.put('C',(2,18),(7,18),(15,18),(20,18),turn=False)
    g.put('E',(10,9),(12,9),(10,15),(12,15))
    g.run(11,2,12,21); g.spawn(11,21)

# 5 Strazak: remiza - boksy z wozami i zaplecze
@theme(name='Remiza strażacka', floor=('CONCRETE',(126,126,124),(224,180,40)), wall=('BRICK',(160,56,44),(210,200,190)), h=3.8, sky=(130,170,225), flags=0,
       run=(224,180,40), props=[('FIRETRUCK',2,4),('HOSE',1,1),('LOCKER',1,1),('BARREL',1,1),('TABLE',3,1)])
def m(g):
    for x in (6,11,16): g.wall(x,1,x,8)
    g.put('A',(2,2),(8,2),(13,2),(19,2))
    for x in (1,5,7,10,12,15,17,22): g.put('B',(x,7))
    g.wall(1,12,8,12); g.wall(15,12,22,12); g.open((4,12),(19,12))
    g.wall(8,13,8,18); g.wall(15,13,15,18); g.open((8,15),(15,15))
    g.put('C',(1,13),(2,13),(3,13),(20,13),(21,13),(22,13))
    g.put('E',(3,17),(18,17)); g.put('D',(11,13),(12,13),(2,21),(21,21),(11,17))
    g.run(1,10,22,10); g.run(11,19,12,22); g.spawn(11,21)

# 6 Zolnierz: baza - okopy z workow, namioty i kontenery
@theme(name='Baza wojskowa', floor=('DIRT',(140,116,80),(96,100,56)), wall=('CORRUGATED',(92,102,66),(60,66,42)), h=3.6, sky=(160,180,196), flags=0,
       run=(96,84,60), props=[('SANDBAGS',3,1),('TENT',3,3),('CONTAINER',4,2),('JEEP',3,2),('CRATE',1,1)])
def m(g):
    g.put('B',(2,2),(19,2),(2,19),(19,19))
    g.put('C',(10,4),(10,18))
    g.put('A',(6,8),(15,8),(6,15),(15,15),(10,9),(10,14))
    g.put('A',(8,11),(15,11),turn=True)
    g.put('D',(2,11),(19,11))
    g.put('E',(11,11),(12,12),(6,3),(17,3),(6,20),(17,20),(3,7),(20,16),(4,15),(19,8))
    g.run(2,6,21,6); g.run(2,17,21,17); g.spawn(8,21)

# 7 Strazniczka miejska: rynek - ratusz posrodku, stragany i kamienice
@theme(name='Rynek miejski', floor=('COBBLE',(138,128,118),(92,84,78)), wall=('TENEMENT',(206,150,96),(80,50,40)), h=4.8, sky=(150,196,240), flags=0,
       run=(170,150,130), props=[('STALL',2,2),('LAMP',1,1),('BENCH',2,1),('CAR',3,2),('FOUNTAIN',2,2)])
def m(g):
    g.room(9,9,14,14,[(11,9),(12,14),(9,11),(14,12)])
    for x in (4,8,14,18): g.put('A',(x,4)); g.put('A',(x,18))
    g.put('A',(4,9),(4,13),(18,9),(18,13))
    g.put('B',(7,7),(16,7),(7,16),(16,16),(2,11),(21,11),(11,2),(11,21))
    g.put('C',(10,7),(12,16)); g.put('D',(1,1),(20,1),(1,21),(20,21)); g.put('E',(11,4),(11,18))
    g.wall(1,7,2,7); g.wall(21,7,22,7); g.wall(1,16,2,16); g.wall(21,16,22,16)
    g.spawn(8,21)

# 8 Marynarz: poklad - dziob, nadbudowki, maszty i szalupy
@theme(name='Statek', floor=('DECK',(172,128,78),(70,48,30)), wall=('HULL',(40,60,100),(220,224,228)), h=1.3, sky=(130,190,235), flags=4,
       run=(110,80,50), props=[('MAST',1,1),('LIFEBOAT',1,3),('BARREL',1,1),('CRATE',2,2),('CANNON',2,1)])
def m(g):
    # kadlub zwezajacy sie ku dziobowi
    for z, w in zip(range(1,8), (9,7,6,5,4,3,2)):
        g.wall(1,z,w,z); g.wall(23-w,z,22,z)
    for z, w in ((20,2),(21,3),(22,4)): g.wall(1,z,w,z); g.wall(23-w,z,22,z)
    g.room(8,15,15,19,[(11,15),(12,19),(8,17),(15,17)])
    g.put('A',(11,5),(12,11))
    g.put('B',(2,10),(21,10),(2,15),(21,15))
    g.put('C',(10,2),(13,2),(8,8),(9,8),(14,8),(5,13),(18,13),(5,18),(18,18),(11,17))
    g.put('D',(6,10),(16,10),(9,12)); g.put('E',(4,8),(18,8),(14,13))
    g.run(11,1,12,4); g.spawn(11,21)

# 9 Pilot: plyta lotniska z samolotami i hangarem
@theme(name='Lotnisko', floor=('ASPHALT',(76,78,82),(230,230,230)), wall=('CORRUGATED',(150,160,172),(90,100,114)), h=3.8, sky=(130,185,245), flags=0,
       run=(232,196,40), props=[('PLANE',5,4),('CART',2,1),('BARREL',1,1),('CONTAINER',3,2),('CONE',1,1)])
def m(g):
    g.put('A',(3,9),(16,9))
    g.room(7,1,16,6,[(10,6),(11,6),(12,6),(13,6),(7,3),(16,3)])
    g.put('D',(8,2),(13,2)); g.put('D',(2,17),(19,17)); g.put('D',(10,15))
    g.put('B',(4,5),(18,5),(7,14),(15,14),(8,19),(14,19))
    g.put('C',(2,2),(3,2),(20,2),(21,2),(11,10),(12,10))
    g.put('E',(9,9),(14,9),(9,12),(14,12),(5,20),(18,20),(11,17),(12,17))
    g.run(1,8,22,8); g.run(1,22,22,22); g.spawn(11,21)

# 10 Lekarka: szpital - korytarz i sale chorych po obu stronach
@theme(name='Szpital', floor=('TILES',(210,222,222),(180,200,200)), wall=('WAINSCOT',(236,240,238),(90,170,150)), h=3.2, sky=(200,206,204), flags=1,
       run=(80,150,190), props=[('BED',1,2),('CABINET',1,1),('SCREEN',1,2),('DRIP',1,1),('BENCH',2,1)])
def m(g):
    for z in (6,12,17):
        g.wall(1,z,8,z); g.wall(15,z,22,z)
    g.wall(8,1,8,17); g.wall(15,1,15,17)
    g.open((8,3),(8,9),(8,14),(15,3),(15,9),(15,14),(4,6),(19,6),(4,12),(19,12))
    for z in (1,7,13):
        g.put('A',(2,z),(6,z),(17,z),(21,z)); g.put('B',(4,z),(19,z)); g.put('D',(3,z),(20,z))
    g.put('C',(5,3),(18,3),(5,9),(18,9))
    g.put('E',(9,5),(13,8),(9,11),(13,15))
    g.put('B',(1,18),(2,18),(21,18),(22,18)); g.put('E',(5,20),(17,20))
    g.run(11,1,12,22); g.spawn(11,21)

# 11 Pielegniarka: przychodnia - poczekalnia i gabinety
@theme(name='Przychodnia', floor=('CHECKER',(224,230,226),(120,180,170)), wall=('WAINSCOT',(238,236,226),(120,190,210)), h=3.2, sky=(206,208,200), flags=1,
       run=(230,150,90), props=[('CHAIRS',3,1),('DESK',3,1),('CABINET',1,1),('BED',2,1),('DRIP',1,1)])
def m(g):
    for x0 in (1,8,15):
        g.room(x0,1,x0+7,7,[(x0+3,7),(x0+4,7)])
        g.put('D',(x0+1,2)); g.put('C',(x0+5,2),(x0+6,2)); g.put('E',(x0+3,2)); g.put('B',(x0+1,5))
    g.open((8,4),(15,4))
    for z in (11,13,15): g.put('A',(3,z),(8,z),(13,z),(18,z))
    g.put('B',(10,19)); g.wall(6,18,6,20); g.wall(17,18,17,20)
    g.put('C',(1,9),(22,9),(1,17),(22,17))
    g.run(1,9,22,9); g.spawn(11,21)

# 12 Ratownik: karambol na drodze ekspresowej
@theme(name='Wypadek na drodze', floor=('ASPHALT',(70,72,76),(230,230,230)), wall=('NOISEWALL',(120,150,130),(180,186,190)), h=3.6, sky=(116,130,160), flags=0,
       run=(236,236,236), props=[('AMBULANCE',2,3),('WRECK',3,2),('CONE',1,1),('CAR',2,3),('FIRETRUCK',2,4)])
def m(g):
    g.wall(11,1,12,4); g.wall(11,19,12,22)
    g.put('A',(3,14),(18,5))
    g.put('B',(7,7),(13,10),(8,12),(15,15),(3,4))
    g.put('D',(2,8),(20,12),(14,2),(7,18),(17,18))
    g.put('E',(10,15))
    for z in range(6,18,2): g.put('C',(5,z))
    g.put('C',(17,10),(17,12),(9,10),(12,14),(10,5),(13,6),(16,8))
    g.run(6,1,6,22); g.run(16,1,16,22) ; g.spawn(8,21)

# 13 Kucharz: kuchnia restauracyjna z wyspami i sala
@theme(name='Kuchnia restauracji', floor=('CHECKER',(230,230,224),(60,60,64)), wall=('SUBWAY',(240,242,240),(150,156,160)), h=3.2, sky=(190,180,166), flags=1,
       run=(150,90,60), props=[('COUNTER',4,1),('STOVE',3,1),('FRIDGE',1,1),('TABLE',2,2),('BARREL',1,1)])
def m(g):
    g.put('B',(3,1),(8,1),(13,1),(18,1))
    for z in (4,8): g.put('A',(3,z),(10,z),(17,z))
    g.put('B',(6,6),(15,6))
    g.put('C',(1,3),(1,4),(1,5),(22,3),(22,4),(22,5),(1,8),(22,8))
    g.wall(1,12,9,12); g.wall(14,12,22,12); g.open((4,12),(19,12))
    for x in (3,8,14,19):
        g.put('D',(x,15)); g.put('D',(x,19))
    g.put('E',(1,10),(2,10),(21,10),(22,10),(11,17),(12,17))
    g.run(11,12,12,22); g.spawn(11,21)

# 14 Gornik: kopalnia - ciasne chodniki i komory
@theme(name='Kopalnia', floor=('GRAVEL',(70,62,54),(40,36,32)), wall=('ROCK',(82,72,62),(30,28,26)), h=3.4, sky=(16,14,12), flags=1,
       run=(120,110,100), props=[('MINECART',2,1),('SUPPORT',1,1),('ROCKS',1,1),('BARREL',1,1),('CRATE',1,1)])
def m(g):
    g.wall(1,1,22,22)
    def dig(x0,z0,x1,z1):
        for z in range(z0,z1+1):
            for x in range(x0,x1+1): g.g[z][x]='.'
    dig(2,2,6,6); dig(17,2,21,6); dig(9,9,14,14); dig(2,17,6,21); dig(17,17,21,21)
    dig(7,3,16,4); dig(3,7,4,16); dig(19,7,20,16); dig(7,19,16,20); dig(5,11,8,12); dig(15,11,18,12); dig(11,5,12,8); dig(11,15,12,18)
    dig(1,9,2,10); dig(21,13,22,14)
    g.put('A',(3,3),(18,5),(10,10),(4,19),(18,18))
    g.put('B',(7,3),(16,4),(7,20),(16,19),(9,9),(14,14),(3,8),(20,15))
    g.put('C',(6,2),(17,2),(2,21),(21,21),(14,9),(9,14),(1,9),(22,14))
    g.put('D',(2,2),(21,6)); g.put('E',(13,11),(10,13),(5,17))
    g.run(3,12,20,12); g.run(11,4,11,19); g.spawn(12,19)

# 15 Budowlaniec: plac budowy - szkielet budynku i rusztowania
@theme(name='Plac budowy', floor=('DIRT',(166,134,92),(120,96,66)), wall=('PLYWOOD',(190,150,90),(240,150,20)), h=3.6, sky=(150,190,232), flags=0,
       run=(140,140,136), props=[('SCAFFOLD',3,1),('BRICKS',1,1),('MIXER',1,1),('EXCAVATOR',3,3),('CONTAINER',4,2)])
def m(g):
    for x in (7,10,13,16):
        for z in (7,10,13,16): g.wall(x,z)
    g.wall(8,7,9,7); g.wall(14,16,15,16); g.wall(7,14,7,15); g.wall(16,8,16,9); g.wall(11,10,12,10); g.wall(13,11,13,12)
    g.put('A',(3,5),(18,5),(3,18),(18,18),(10,5),(11,19))
    g.put('D',(2,10),(19,12)); g.put('E',(3,2),(17,2))
    g.put('B',(8,12),(9,12),(14,9),(15,14),(5,14),(5,15),(18,8),(11,15),(10,2),(13,2))
    g.put('C',(8,8),(15,11),(20,20),(2,15))
    g.run(7,19,16,19); g.spawn(8,21)

# 16 Elektryk: stacja transformatorowa i rozdzielnia
@theme(name='Rozdzielnia', floor=('GRAVEL',(140,140,136),(92,92,90)), wall=('SUBSTATION',(176,180,184),(240,200,20)), h=3.6, sky=(150,176,200), flags=0,
       run=(240,200,20), props=[('TRANSFORMER',3,2),('SWITCHGEAR',4,1),('INSULATOR',1,1),('DRUM',1,1),('CABINET',1,1)])
def m(g):
    for x in (3,10,18): g.put('A',(x,5),(x,10))
    for x in (2,7,13,18): g.put('C',(x,2),(x+3,2)); g.put('C',(x+1,8))
    g.room(1,13,22,19,[(4,13),(11,13),(12,13),(19,13),(4,19),(11,19),(12,19),(19,19)])
    g.put('B',(3,15),(9,15),(15,15),(3,17),(9,17),(15,17))
    g.put('E',(2,14),(21,14),(2,18),(21,18))
    g.put('D',(7,12),(16,12),(1,8),(22,8),(7,21),(16,21))
    g.run(8,3,8,12); g.run(15,3,15,12); g.spawn(11,21)

# 17 Rolnik: gospodarstwo - kukurydza, stodola, ciagniki
@theme(name='Gospodarstwo', floor=('GRASS',(120,140,60),(150,110,60)), wall=('PLANKS',(150,60,40),(236,224,200)), h=3.6, sky=(144,196,244), flags=0,
       run=(150,112,70), props=[('CORN',1,4),('HAY',1,1),('TRACTOR',3,2),('BARREL',1,1),('WELL',2,2)])
def m(g):
    for x in (2,4,6,8):
        g.put('A',(x,2),(x,7))
    g.room(12,1,21,9,[(16,9),(17,9),(12,5),(21,5)])
    g.put('B',(13,2),(14,2),(13,3),(20,2),(20,3),(19,8),(15,5),(18,4))
    g.put('C',(3,13),(16,13)); g.put('E',(10,13))
    g.put('B',(7,17),(8,17),(8,18),(14,18),(15,17),(20,19),(2,20),(11,6),(10,10),(11,10))
    g.put('D',(13,12),(14,12),(2,16),(21,11))
    for x in (4,18): g.put('A',(x,17))
    g.run(1,11,22,11); g.run(11,11,12,22); g.spawn(11,21)

# 18 Listonosz: sortownia - regaly i tasmociagi
@theme(name='Sortownia pocztowa', floor=('CONCRETE',(150,146,138),(200,60,40)), wall=('BRICK',(188,150,100),(220,210,190)), h=3.6, sky=(120,112,100), flags=1,
       run=(240,190,30), props=[('SHELF',1,4),('PARCELS',1,1),('CONVEYOR',6,1),('MAILBOX',1,1),('DESK',2,1)])
def m(g):
    for x in (3,6,9,14,17,20): g.put('A',(x,2),(x,16))
    g.put('C',(2,8),(9,8),(16,8),(5,12),(13,12))
    g.put('B',(1,1),(22,1),(11,3),(12,4),(2,10),(21,10),(8,14),(15,14),(11,17),(1,22),(22,22),(19,12))
    g.put('D',(11,6),(12,15),(1,13),(22,13)); g.put('E',(4,21),(18,21))
    g.run(11,1,11,22); g.spawn(11,21)

# 19 Sedzia: sad - sala rozpraw, korytarz i archiwum
@theme(name='Sąd', floor=('PARQUET',(160,104,56),(116,70,36)), wall=('WOODPANEL',(220,206,180),(96,56,32)), h=4.0, sky=(110,86,64), flags=1,
       run=(100,24,40), props=[('JUDGEBENCH',6,1),('PEW',3,1),('BOOKCASE',1,3),('DESK',2,1),('COLUMN',1,1)])
def m(g):
    g.room(5,1,18,14,[(11,14),(12,14),(5,7),(18,7),(5,12),(18,12)])
    g.put('A',(9,3)); g.put('D',(7,6),(15,6))
    for z in (9,11): g.put('B',(7,z),(14,z))
    for x in (1,3,19,22):
        g.put('C',(x,2),(x,8))
    g.put('C',(1,15),(22,15))
    g.put('E',(4,17),(8,17),(15,17),(19,17),(4,20),(19,20))
    g.run(11,5,12,21); g.spawn(11,21)

# 20 Zakonnica: klasztor - kruzganki wokol wirydarza i cele
@theme(name='Klasztor', floor=('TERRACOTTA',(170,106,74),(130,80,56)), wall=('PLASTER',(222,206,172),(150,110,80)), h=3.8, sky=(160,184,222), flags=0,
       run=(90,130,60), props=[('WELL',2,2),('COLUMN',1,1),('BUSH',1,1),('CANDLE',1,1),('PEW',2,1)])
def m(g):
    for x in range(3,22,3): g.wall(x,1,x,3); g.wall(x,20,x,22)
    for z in (6,17):
        for x in (7,9,14,16): g.put('B',(x,z))
    for x in (6,17):
        for z in (6,9,14,17): g.put('B',(x,z))
    g.put('A',(11,11)); g.put('C',(8,8),(9,8),(8,9),(15,8),(14,8),(15,9),(8,15),(9,15),(8,14),(15,15),(14,15),(15,14))
    g.wall(3,7,3,10); g.wall(3,13,3,16); g.wall(20,7,20,10); g.wall(20,13,20,16)
    g.put('D',(1,5),(22,5),(1,18),(22,18),(1,11),(22,11))
    g.put('E',(10,5),(12,5),(10,18),(12,18))
    g.run(7,11,10,12); g.run(13,11,16,12); g.run(11,7,12,10); g.run(11,13,12,16); g.spawn(11,21)

# 21 Astronautka: baza na Ksiezycu - moduly, kratery, lazik
@theme(name='Baza księżycowa', floor=('REGOLITH',(130,130,134),(80,80,86)), wall=('HABITAT',(200,204,212),(60,100,200)), h=3.4, sky=(3,3,8), flags=2,
       run=(96,96,104), props=[('MODULE',4,3),('ROVER',3,2),('SOLAR',2,1),('ROCKS',1,1),('CRATE',1,1)])
def m(g):
    g.put('A',(3,3),(17,3),(10,10),(3,17),(17,17))
    g.wall(7,4,16,4); g.open((11,4),(12,4))
    g.put('B',(5,11),(16,11))
    for x in (8,11,14): g.put('C',(x,2)); g.put('C',(x,19))
    g.put('D',(2,9),(8,8),(15,7),(21,10),(9,15),(14,16),(3,14),(20,15),(12,7),(1,1),(22,22))
    g.put('E',(8,12),(15,13),(11,15))
    g.ring(12,11,5); g.spawn(8,21)

# 22 Klaun: cyrk - arena posrodku namiotu
@theme(name='Cyrk', floor=('SAWDUST',(198,162,104),(160,124,76)), wall=('STRIPES',(206,36,44),(244,236,220)), h=4.2, sky=(70,40,90), flags=0,
       run=(200,30,40), props=[('PODIUM',2,2),('BALL',1,1),('CANNON',3,2),('CRATE',1,1),('LAMP',1,1)])
def m(g):
    # okragly namiot
    for z in range(24):
        for x in range(24):
            if (x-11.5)**2 + (z-11.5)**2 > 11.7**2: g.g[z][x] = '#'
    g.put('A',(8,8),(14,8),(8,14),(14,14),(11,4),(11,18))
    g.put('C',(4,11),(17,11))
    g.put('B',(11,11),(12,12),(7,5),(16,5),(7,18),(16,18),(5,8),(18,15))
    g.put('D',(5,15),(6,15),(17,7),(18,8))
    g.put('E',(11,7),(12,16),(8,11),(15,12))
    g.ring(11.5,11.5,7); g.spawn(11,21)

# 23 Kominiarz: dachy kamienic - kominy, swietliki, uliczki
@theme(name='Dachy kamienic', floor=('ROOFTILES',(156,74,52),(100,46,34)), wall=('BRICK',(120,64,48),(160,150,140)), h=1.4, sky=(232,140,100), flags=8,
       run=(110,100,92), props=[('CHIMNEY',1,1),('SKYLIGHT',3,2),('CHIMNEY',3,1),('CRATE',1,1),('LAMP',1,1)])
def m(g):
    g.wall(8,1,8,9); g.wall(8,14,8,22); g.wall(15,1,15,7); g.wall(15,12,15,22); g.wall(1,11,5,11); g.wall(18,10,22,10)
    for x,z in ((3,3),(5,6),(2,8),(11,3),(13,8),(10,12),(13,16),(11,19),(18,3),(20,7),(4,15),(2,19),(19,14),(21,18),(17,20),(5,21)):
        g.put('A',(x,z))
    g.put('B',(3,17),(10,8),(18,16),(18,5))
    g.put('C',(3,13),(10,15),(17,12),(11,5))
    g.put('D',(7,2),(16,21),(12,12),(6,9)); g.put('E',(1,1),(22,1),(1,22),(22,22))
    g.run(8,10,8,13); g.run(15,8,15,11); g.spawn(11,21)

# 24 Lesnik: las - drzewa, polany, ambony i klody
@theme(name='Las', floor=('FORESTFLOOR',(78,96,48),(104,78,48)), wall=('TREELINE',(30,64,34),(70,50,32)), h=4.8, sky=(150,186,214), flags=0,
       run=(140,112,74), props=[('PINE',1,1),('OAK',1,1),('LOG',3,1),('STUMP',1,1),('HUNTSTAND',2,2)])
def m(g):
    import random
    rnd = random.Random(7)
    g.run(11,1,12,22); g.run(1,12,22,12)
    g.put('E',(4,4),(18,18))
    g.put('C',(6,9),(15,6),(7,17),(16,14))
    g.put('C',(19,3),turn=True); g.put('C',(3,16),turn=True)
    placed = 0
    while placed < 62:
        x, z = rnd.randrange(2,22), rnd.randrange(2,21)
        if all(g.g[z+j][x+i] == '.' for i in (-1,0,1) for j in (-1,0,1)):
            g.put('A' if placed % 5 < 3 else 'B', (x,z)); placed += 1
        else:
            placed += 0.05
    for x,z in ((9,5),(14,10),(5,13),(17,9),(9,19),(20,15)):
        if g.g[z][x] == '.': g.put('D',(x,z))
    g.spawn(11,21)

# ---------------------------------------------------------------- zapis
def emit(path):
    assert len(MAPS) == 25
    kinds_f = sorted({m['floor'][0] for m in MAPS}); kinds_w = sorted({m['wall'][0] for m in MAPS}); names = list(PROPS)
    o = ['/* mapy.h - 25 map: motywy, przedmioty i uklady 24x24.',
         ' * # sciana, . podloga, , pas na podlodze, S start, A-E przedmioty motywu (male litery: obrocone), + pole zajete */',
         '#define NMAPS 25',
         'enum { %s };' % ', '.join('FL_' + k for k in kinds_f),
         'enum { %s };' % ', '.join('WL_' + k for k in kinds_w),
         'enum { %s, PR_COUNT };' % ', '.join('PR_' + k for k in names),
         '#define MF_CEILING 1\n#define MF_STARS 2\n#define MF_SEA 4\n#define MF_CITY 8',
         'typedef struct { float inset, h; } PropDef;',
         'static const PropDef PROPDEF[PR_COUNT] = {']
    for k in names: o.append('    { %.2ff, %.2ff },   /* %s */' % (PROPS[k][0], PROPS[k][1], k))
    o += ['};', 'typedef struct { int type, w, d; } Slot;',
          'typedef struct {', '    const wchar_t *name;', '    int floorKind; unsigned char fa[3], fb[3];',
          '    int wallKind; unsigned char wa[3], wb[3];', '    float wallH; unsigned char sky[3]; int flags; unsigned char run[3];',
          '    Slot slot[5];', '    const char *row[24];', '} MapDef;', 'static const MapDef MAPS[NMAPS] = {']
    c = lambda t: '{%d,%d,%d}' % t
    for i, m in enumerate(MAPS):
        o.append(' { /* %d */ L"%s",' % (i, m['name']))
        o.append('   FL_%s, %s, %s, WL_%s, %s, %s, %.1ff, %s, %d, %s,' % (m['floor'][0], c(m['floor'][1]), c(m['floor'][2]), m['wall'][0],
                 c(m['wall'][1]), c(m['wall'][2]), m['h'], c(m['sky']), m['flags'], c(m['run'])))
        o.append('   { %s },' % ', '.join('{PR_%s,%d,%d}' % s for s in m['props']))
        o.append('   {' + ',\n    '.join('"%s"' % r for r in m['rows']) + '} },')
    o.append('};')
    open(path, 'w', encoding='utf-8').write('\n'.join(o) + '\n')
    print('map:', len(MAPS), 'unikalne uklady:', len({tuple(m['rows']) for m in MAPS}), 'podlogi:', len(kinds_f), 'sciany:', len(kinds_w), 'przedmioty:', len(names))
    print('uzyte przedmioty:', len({s[0] for m in MAPS for s in m['props']}), 'nieuzyte:', set(names) - {s[0] for m in MAPS for s in m['props']})

emit(sys.argv[1])
