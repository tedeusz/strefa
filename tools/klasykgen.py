# Sklada mapy trybu klasycznego: uklady z klasyk.py + wyglad motywow z mapgen.py. Wola to mapgen.py przy zapisie.
# Sprawdza, czy wszystko jest dostepne (schody, pomosty), czy nie ma widoku spawn-spawn i czy jasni sa pierwsi.
import random
from collections import deque
from klasyk import LAYOUTS, ASSIGN

PK = 'ABCDEFGHIKLMNOPQRSUVWXYZ'   # litery przedmiotow na polach (J i T to spawny)
W, H = 32, 38                  # rozmiar biezacego ukladu (ustawia setsize)
LU = 0.25
DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))
CODE = {'+x': 1, '-x': 2, '+z': 3, '-z': 4}
BACK = {1: 2, 2: 1, 3: 4, 4: 3}

def cells(r):
    x0, z0, x1, z1 = r
    return [(x, z) for z in range(z0, z1 + 1) for x in range(x0, x1 + 1)]

def units(m):
    u = round(m / LU)
    assert abs(u * LU - m) < 1e-6, m
    return u

def setsize(L):
    global W, H
    W, H = L['w'], L['h']

class Level:
    def __init__(s, L):
        setsize(L)
        s.L = L
        s.K = L.get('real', 1.0)                               # mapa realna (Rezydencja): uklad w skali K, ludzie w metrach -> progi ludzkie razy K
        s.g = [['#'] * W for _ in range(H)]
        s.v = [[[0, 0, 0, 0] for _ in range(W)] for _ in range(H)]      # h, ramp, rise, deck
        for r in L['dig'] + [L['t'], L['j'], L['a'], L['b']]:
            assert 1 <= r[0] <= r[2] <= W - 2 and 1 <= r[1] <= r[3] <= H - 2, (L['name'], r)
            for x, z in cells(r): s.g[z][x] = '.'
        for r in L['wall']:
            for x, z in cells(r): s.g[z][x] = '#'
        for op in L['lv']:
            if op[0] == 'H':
                for x, z in cells(op[1]): s.v[z][x][:3] = [units(op[2]), 0, 0]
            elif op[0] == 'D':
                for x, z in cells(op[1]): s.v[z][x][3] = units(op[2])
            else:
                _, r, h0, h1, d = op
                code = CODE[d]
                along = 0 if code <= 2 else 1
                n = r[along + 2] - r[along] + 1
                total = units(h1) - units(h0)
                for x, z in cells(r):
                    i = (x if along == 0 else z) - r[along]
                    if code in (2, 4): i = n - 1 - i                 # liczone w kierunku marszu
                    a = units(h0) + total * i // n
                    b = units(h0) + total * (i + 1) // n
                    s.v[z][x][:3] = [min(a, b), code if total > 0 else BACK[code], abs(b - a)]
        s.blk = set()                                          # pola zajete pelnymi dekoracjami: (x, z, pietro)
        s.dshut = {}                                           # pola z pelnymi drzwiami parteru: do jakiej wysokosci zaslaniaja
        for x0, z0, x1, z1, ax, kind in L.get('doors', []):
            if kind[0] in 'GPS' or 'T' in kind or 'U' in kind: continue
            for zz in range(z0, z1 + 1):
                for xx in range(x0, x1 + 1): s.dshut[(xx, zz)] = 99.0
        s.dsee = {}                                            # pelne dekoracje z kolizja (mury, przegrody) zaslaniaja widok: pole -> pudelka (m)
        for e in L.get('deco', []):
            if not (e[0] == 'B' and len(e) > 8 and e[8] & 1) or e[5] < 1.6 * L.get('real', 1.0): continue
            _, ex, ey, ez, ew, eh, ed = e[:7]
            bx = (ex - ew / 2, ey, ez - ed / 2, ex + ew / 2, ey + eh, ez + ed / 2)
            for cz in range(int(bx[2] // 2), int(bx[5] // 2) + 1):
                for cx in range(int(bx[0] // 2), int(bx[3] // 2) + 1): s.dsee.setdefault((cx, cz), []).append(bx)
        s.ladders, s.ladlinks, s.doors = [], {}, []
        for x, z, d in L.get('ladders', []):                      # drabina: z pola u dolu na uskok do wyzszego pola
            dx, dz = DIRS[{'+x': 0, '-x': 1, '+z': 2, '-z': 3}[d]]
            ux, uz = x + dx, z + dz
            for c in ((x, z), (ux, uz)):
                assert s.g[c[1]][c[0]] == '.' and s.v[c[1]][c[0]][1] == 0 and s.v[c[1]][c[0]][3] == 0, (L['name'], 'drabina', c)
            y0, y1 = s.v[z][x][0], s.v[uz][ux][0]
            assert 4 <= y1 - y0 <= 40, (L['name'], 'drabina: uskok', (x, z), y0, y1)
            s.ladders.append((x, z, {'+x': 0, '-x': 1, '+z': 2, '-z': 3}[d], y0, y1))
            s.ladlinks.setdefault((x, z, 0), []).append((ux, uz, 0))
            s.ladlinks.setdefault((ux, uz, 0), []).append((x, z, 0))
        for x0, z0, x1, z1, axis, kind in L.get('doors', []):
            assert (x0 == x1 or z0 == z1) and axis in 'xz' and set(kind) <= set('DGPUSTFHWNI'), (L['name'], 'drzwi', (x0, z0, x1, z1))
            for x, z in cells((x0, z0, x1, z1)):
                assert s.g[z][x] == '.' and s.v[z][x][1] == 0 and (s.v[z][x][3] == 0 or kind[0] in 'DUS'), (L['name'], 'drzwi na polu', (x, z))
                assert 'U' not in kind or s.v[z][x][3] > 0, (L['name'], 'drzwi na pietrze bez pomostu', (x, z))
            s.doors.append((x0, z0, x1, z1, 0 if axis == 'x' else 1, {'G': 1, 'P': 2}.get(kind[0], 0), (1 if 'U' in kind else 0) | (2 if 'S' in kind else 0) | (4 if 'T' in kind else 0) | (8 if 'F' in kind else 0) | (16 if 'W' in kind else 0) | (64 if 'N' in kind else 0) | (32 if 'H' in kind else 0) | (128 if 'I' in kind else 0)))     # I: nadproze cienkie jak mur (0,45 m), na osi drzwi     # H: wysokie drzwi (dom w skali ok. 2,8x: skrzydlo do 5,8 m)     # T: przeszklone drzwi tarasowe - rozbijalne (50 HP)

    # ---- to samo co w grze (poziomy.h)
    def walk(s, x, z): return 0 <= x < W and 0 <= z < H and s.g[z][x] in '.,TJ'
    def ground(s, x, z, fx, fz):
        h, ramp, rise, _ = s.v[z][x]
        y = h * LU
        if ramp:
            t = fx if ramp <= 2 else fz
            if not ramp & 1: t = 1 - t
            y += t * rise * LU
        return y
    def free(s, n):
        x, z, k = n
        if not (0 <= x < W and 0 <= z < H) or n in s.blk: return False
        h, ramp, rise, deck = s.v[z][x]
        if k: return deck > 0 and (s.walk(x, z) or s.g[z][x] in '+' + PK + PK.lower())
        if not s.walk(x, z): return False
        return not (deck and deck * LU - .25 - (h + (rise if ramp else 0)) * LU < 1.8 * s.K)
    def y(s, n):
        x, z, k = n
        return s.v[z][x][3] * LU if k else s.ground(x, z, .5, .5)
    def edge(s, n, d):
        x, z, k = n
        if k: return s.v[z][x][3] * LU
        return s.ground(x, z, (1, 0, .5, .5)[d], (.5, .5, 1, 0)[d])
    def links(s, n):
        x, z, k = n
        for d, (dx, dz) in enumerate(DIRS):
            nx, nz = x + dx, z + dz
            if not (0 <= nx < W and 0 <= nz < H): continue
            for j in (0, 1):
                m = (nx, nz, j)
                if not s.free(m): continue
                if abs(s.edge(n, d) - s.edge(m, d ^ 1)) > 0.3 * s.K: continue
                yield m
                break
        yield from s.ladlinks.get(n, ())
    def nodes(s): return [(x, z, k) for k in (0, 1) for z in range(H) for x in range(W) if s.free((x, z, k))]
    def dist(s, src, blocked=()):
        d = {n: 0 for n in src}
        q = deque(d)
        while q:
            n = q.popleft()
            for m in s.links(n):
                if m not in d and m not in blocked: d[m] = d[n] + 1; q.append(m)
        return d
    def blockedAt(s, x, y, z):
        cx, cz = int(x), int(z)
        if s.g[cz][cx] == '#': return True
        if (cx, cz) in s.dshut and y < s.dshut[(cx, cz)]: return True       # zamkniete drzwi pelne (nie szklane, nie furtki) zaslaniaja widok
        for q in s.dsee.get((cx, cz), ()):
            if q[0] <= x * 2 <= q[3] and q[1] <= y <= q[4] and q[2] <= z * 2 <= q[5]: return True
        if y < s.ground(cx, cz, x - cx, z - cz): return True
        deck = s.v[cz][cx][3] * LU
        return bool(deck) and deck - .25 < y < deck
    def sight(s, a, b, eye=None):
        """czy z wezla a widac wezel b (wysokosc oczu); wspolrzedne w polach, wysokosc w metrach"""
        eye = 1.6 * s.K if eye is None else eye
        ay, by = s.y(a) + eye, s.y(b) + eye
        n = int(max(abs(b[0] - a[0]), abs(b[1] - a[1]), 1) * 12) + 1
        for i in range(n + 1):
            t = i / n
            if s.blockedAt(a[0] + .5 + (b[0] - a[0]) * t, ay + (by - ay) * t, a[1] + .5 + (b[1] - a[1]) * t): return False
        return True

def node(p): return (p[0], p[1], p[2] if len(p) > 2 else 0)

def spread(rect, ch, lv):
    """piec miejsc startu w prostokacie"""
    x0, z0, x1, z1 = rect
    cx, cz = (x0 + x1 + 1) // 2, (z0 + z1) // 2
    want = [(cx, cz), (cx - 2, cz), (cx + 2, cz), (cx - 1, cz + (1 if ch == 'T' else -1)), (cx + 1, cz + (1 if ch == 'T' else -1))]
    got = []
    up = ch == 'J' and lv.L.get('jk')                 # start na pomoscie (poddasze bez parteru pod spodem)
    for p in want + sorted(cells(rect), key=lambda c: abs(c[0] - cx) + abs(c[1] - cz)):
        if len(got) == 5: break
        if up and not lv.v[p[1]][p[0]][3]: continue
        if x0 <= p[0] <= x1 and z0 <= p[1] <= z1 and lv.walk(*p) and not lv.v[p[1]][p[0]][1] and p not in got: got.append(p)
    assert len(got) == 5, (lv.L['name'], ch)
    for x, z in got: lv.g[z][x] = ch
    return [(x, z, 1 if up else 0) for x, z in got]

def siteNodes(lv, i):
    k = lv.L['au' if i == 0 else 'bu']
    return [(x, z, k) for x, z in cells(lv.L['ab'[i]]) if lv.free((x, z, k))]

def check(lv, T, J):
    L = lv.L
    errs = []
    dt, dj = lv.dist(T), lv.dist(J)
    closed = L.get('closed', set())                    # pola zamkniete z zalozenia (ogrody sasiadow za plotem)
    lost = [n for n in lv.nodes() if n not in dt and (n[0], n[1]) not in closed]
    if lost: errs.append('nieosiagalne %d: %s' % (len(lost), lost[:6]))
    # w obie strony: z kazdego pola da sie tez wrocic (wezel bez powrotu to pulapka)
    for n in lv.nodes():
        for m in lv.links(n):
            if n not in list(lv.links(m)): errs.append('jednokierunkowe %s %s' % (n, m)); break
        if errs and errs[-1].startswith('jedno'): break
    pts = [('mid', node(L['mid']))]
    for i, key in enumerate('AB'):
        for k in (0, 1):
            pts += [('%s way%d' % (key, k), node(L[key][k][0])), ('%s entry%d' % (key, k), node(L[key][k][1]))]
    for name, p in pts:
        if p not in dt: errs.append('punkt %s %s' % (name, p))
    m = {}
    for i, key in enumerate('AB'):
        sc = siteNodes(lv, i)
        if not sc: errs.append('pusty site ' + key); continue
        if centre(lv, i) not in dt: errs.append('srodek site %s zajety %s' % (key, centre(lv, i)))
        m['T' + key] = min(dt.get(c, 999) for c in sc)
        m['J' + key] = min(dj.get(c, 999) for c in sc)
        if m['J' + key] > m['T' + key] - 2 + lv.L.get('slack', 0): errs.append('jasni nie sa pierwsi na %s (J %d, T %d)' % (key, m['J' + key], m['T' + key]))
    seen = [(a, b) for a in T for b in J if lv.sight(a, b)]
    if seen: errs.append('widok spawn-spawn %d %s' % (len(seen), seen[:2]))
    return errs, m

def centre(lv, i):
    x0, z0, x1, z1 = lv.L['ab'[i]]
    k = lv.L['au' if i == 0 else 'bu']
    return ((x0 + x1) // 2, (z0 + z1) // 2, k)

def slots_of(th, L):
    """rozmiary przedmiotow motywu, z nadpisaniem w ukladzie (mapa realna: auto 7 x 3 pola)"""
    o = L.get('slots', {})
    return [(n,) + tuple(o.get(n, (w, d))) for n, w, d in th['props']]

def dress(lv, theme, props, seed):
    """przedmioty motywu: oslony na bombsite'ach, przy drogach i na spawnach; nic nie odcinaja"""
    rnd = random.Random(seed)
    if lv.L.get('props') is not None:                  # uklad z recznym rozmieszczeniem (dom): (x, z, litera, obrot)
        for x, z, k, turn in lv.L['props']:
            name, w, d = props[PK.index(k)]
            if turn: w, d = d, w
            for i in range(w):
                for j in range(d):
                    assert lv.g[z + j][x + i] == '.', (lv.L['name'], 'przedmiot', k, (x + i, z + j), lv.g[z + j][x + i])
                    lv.g[z + j][x + i] = '+'
            lv.g[z][x] = k.lower() if turn else k
        return len(lv.L['props'])
    T = [(x, z, 0) for z in range(H) for x in range(W) if lv.g[z][x] == 'T']
    J = [(x, z, 1 if lv.L.get('jk') else 0) for z in range(H) for x in range(W) if lv.g[z][x] == 'J']
    keep = {tuple(lv.L['mid'][:2])}
    for key in 'AB':
        for way, entry in lv.L[key]: keep |= {tuple(way[:2]), tuple(entry[:2])}
    keep |= {centre(lv, 0)[:2], centre(lv, 1)[:2]}
    for x, z, d, y0, y1 in lv.ladders: keep |= {(x, z), (x + DIRS[d][0], z + DIRS[d][1])}
    for x0, z0, x1, z1, a, k, fl in lv.doors: keep |= set(cells((x0, z0, x1, z1)))
    keep = {(x + i, z + j) for x, z in keep for i in (-1, 0, 1) for j in (-1, 0, 1)}
    base = [lv.dist(T), lv.dist(J)]
    goals = [centre(lv, 0), centre(lv, 1)]
    for key in 'AB':
        for way, entry in lv.L[key]: goals += [node(way), node(entry)]
    used = 0

    def can(x, z, w, d):
        if x < 1 or z < 1 or x + w > W - 1 or z + d > H - 1: return False
        level = lv.v[z][x][0]
        for i in range(w):
            for j in range(d):
                c = (x + i, z + j)
                if lv.g[c[1]][c[0]] != '.' or c in keep: return False
                if lv.v[c[1]][c[0]] != [level, 0, 0, 0]: return False
        for i in range(-1, w + 1):                      # z dala od ramp, pomostow i innych przedmiotow
            for j in range(-1, d + 1):
                a, b = x + i, z + j
                if lv.v[b][a][1] or lv.v[b][a][3] or lv.g[b][a] in '+' + PK + PK.lower(): return False
        return True

    def put(k, x, z, turn):
        nonlocal used
        name, w, d = props[PK.index(k)]
        if turn: w, d = d, w
        if not can(x, z, w, d): return False
        old = [r[:] for r in lv.g]
        for i in range(w):
            for j in range(d): lv.g[z + j][x + i] = '+'
        lv.g[z][x] = k.lower() if turn else k
        dt, dj = lv.dist(T), lv.dist(J)
        ok = all(n in dt for n in lv.nodes()) and all(g in dt and dt[g] <= base[0][g] + 3 and dj[g] <= base[1][g] + 3 for g in goals)
        for i in (0, 1):
            sc = siteNodes(lv, i)
            ok = ok and min(dj[c] for c in sc) <= min(dt[c] for c in sc) - 2
        if not ok: lv.g = old; return False
        used += 1
        return True

    def scatter(rect, count):
        x0, z0, x1, z1 = rect
        spots = [(x, z) for z in range(z0, z1 + 1) for x in range(x0, x1 + 1)]
        rnd.shuffle(spots)
        done = 0
        for x, z in spots:
            if done >= count: break
            k = rnd.choice('ABCDE')
            name, w, d = props[PK.index(k)]
            if put(k, x, z, w != d and rnd.random() < .5): done += 1

    for i in (0, 1): scatter(lv.L['ab'[i]], 5)
    for r in lv.L['dig']:
        if (r[2] - r[0] + 1) * (r[3] - r[1] + 1) >= 12: scatter(r, 1 if (r[2] - r[0] + 1) * (r[3] - r[1] + 1) < 36 else 3)
    scatter(lv.L['t'], 1); scatter(lv.L['j'], 1)
    return used

def holds(lv, i, dj):
    L = lv.L
    key = 'AB'[i]
    cand = []
    near = [n for n in siteNodes(lv, i)]
    x0, z0, x1, z1 = L['ab'[i]]
    wide = [n for n in lv.nodes() if x0 - 3 <= n[0] <= x1 + 3 and z0 - 3 <= n[1] <= z1 + 3 and n[2] == L['au' if i == 0 else 'bu']]
    for k in (0, 1):
        door = node(L[key][k][1])
        other = node(L[key][1 - k][1])
        lst = []
        for pool in (near, wide, [n for n in lv.nodes() if abs(n[0] - door[0]) + abs(n[1] - door[1]) <= 11]):
            for p in pool:
                d = ((p[0] - door[0]) ** 2 + (p[1] - door[1]) ** 2) ** .5
                if d < 3.0 or d > 11 or dj.get(p, 999) > dj.get(door, 999) + 2 or not lv.sight(p, door): continue
                cover = sum(not lv.walk(p[0] + dx, p[1] + dz) for dx, dz in DIRS)
                lst.append((-(min(cover, 2) * 2 + lv.sight(p, other) * 3 + (lv.y(p) > lv.y(door) + .5) * 2 - abs(d - 6) * .3), p))
            if len(lst) >= 4: break
        lst.sort()
        cand.append([p for _, p in lst])
    spots, turn = [], 0
    while len(spots) < 6 and (cand[0] or cand[1]):
        c = cand[turn & 1] or cand[1 - (turn & 1)]
        p = c.pop(0)
        if all(abs(p[0] - q[0]) + abs(p[1] - q[1]) >= 2 for q in spots): spots.append(p); turn += 1
    if not spots: spots = [centre(lv, i)]
    n = len(spots)
    while len(spots) < 6: spots.append(spots[len(spots) % n])
    return spots[:6]

def midholds(lv, dt, dj):
    mid = node(lv.L['mid'])
    lst = []
    for p in lv.nodes():
        d = ((p[0] - mid[0]) ** 2 + (p[1] - mid[1]) ** 2) ** .5
        if d < 4 or d > 14 or dj.get(p, 999) >= dt.get(p, 999) or not lv.sight(p, mid): continue
        cover = sum(not lv.walk(p[0] + dx, p[1] + dz) for dx, dz in DIRS)
        lst.append((abs(d - 7) - min(cover, 2), p))
    lst.sort()
    spots = []
    for _, p in lst:
        if len(spots) == 6: break
        if all(abs(p[0] - q[0]) + abs(p[1] - q[1]) >= 2 for q in spots): spots.append(p)
    if not spots:                                       # nikt nie widzi srodka: stan na drodze od jasnych
        spots = [min((p for p in lv.nodes() if dj.get(p, 999) < dt.get(p, 999)), key=lambda p: abs(p[0] - mid[0]) + abs(p[1] - mid[1]))]
    n = len(spots)
    while len(spots) < 6: spots.append(spots[len(spots) % n])
    return spots

def pt(n): return '{%d,%d}' % (n[0] + (W if n[2] else 0), n[1])

def build(L):
    lv = Level(L)
    T = spread(L['t'], 'T', lv)
    J = spread(L['j'], 'J', lv)
    errs, m = check(lv, T, J)
    return lv, errs, m

def classic_wall_h(th):
    """wysokosc scian map klasycznych: jak w mapach CS (sciany 2,5-4 razy wyzsze od gracza): otwarte 6,8 m, pod sufitem motyw + 1,6 m"""
    return th['h'] + 1.6 if th['flags'] & 1 else 6.8


def classic_lines(themes):
    """dopisek do mapy.h: poziomy ukladow i CLASSIC[] w kolejnosci motywow"""
    of = {i: name for name, lst in ASSIGN.items() for i in lst}
    assert sorted(of) == list(range(len(themes))) and sum(map(len, ASSIGN.values())) == len(themes)
    byName = {L['name']: (k, L) for k, L in enumerate(LAYOUTS)}
    o, bad = [], []
    for k, L in enumerate(LAYOUTS):
        lv, errs, m = build(L)
        if errs: bad.append((L['name'], errs))
        o.append('static const Lvl LVL_%d[%d] = {   /* %s */' % (k, L['w'] * L['h'], L['name']))
        for row in lv.v: o.append(' ' + ''.join('{%d,%d,%d,%d},' % tuple(c) for c in row))
        o.append('};')
        if lv.ladders: o.append('static const LadDef LAD_%d[%d] = { %s };' % (k, len(lv.ladders), ', '.join('{%d,%d,%d,%d,%d}' % t for t in lv.ladders)))
        if lv.doors: o.append('static const DoorDef DOOR_%d[%d] = { %s };' % (k, len(lv.doors), ', '.join('{%d,%d,%d,%d,%d,%d,%d}' % t for t in lv.doors)))
        if L.get('deco'):
            o.append('static const Deco DECO_%d[%d] = {' % (k, len(L['deco'])))
            for e in L['deco']:
                kind, x, y, z, w, h, d, col = e[:8]
                fl = e[8] if len(e) > 8 else 0
                col2 = e[9] if len(e) > 9 else (0, 0, 0)
                o.append(' {\'%s\',%d,{%d,%d,%d,%d,%d,%d},%.3ff,%.3ff,%.3ff,%.3ff,%.3ff,%.3ff},' % ((kind, fl) + tuple(col) + tuple(col2) + (x, y, z, w, h, d)))
            o.append('};')
        if L.get('windows'): o.append('static const unsigned char WIN_%d[%d] = { %s };' % (k, 3 * len(L['windows']), ', '.join('%d,%d,%d' % ((w + (0,))[:3]) for w in L['windows'])))
        print('  klasyczna %-12s %s  drabiny %d drzwi %d' % (L['name'], ' '.join('%s %d' % kv for kv in m.items()), len(lv.ladders), len(lv.doors)))
    if bad:
        for name, errs in bad: print('BLAD', name, errs)
        raise SystemExit('uklady klasyczne nie przechodza sprawdzenia')
    o.append('static const MapDef CLASSIC[NMAPS] = {')
    c = lambda t: '{%d,%d,%d}' % t
    least = 99
    for i, th in enumerate(themes):
        k, L = byName[of[i]]
        lv, _, _ = build(L)
        setsize(L)
        used = dress(lv, th, slots_of(th, lv.L), 7000 + i)
        for e in L.get('deco', []):                        # pelne dekoracje zajmuja pola (jak w grze, decoPrep)
            if not (e[0] == 'B' and len(e) > 8 and e[8] & 1): continue
            _, ex, ey, ez, ew, eh, ed = e[:7]
            for cz in range(int((ez - ed / 2) / 2), int((ez + ed / 2) / 2) + 1):
                for cx in range(int((ex - ew / 2) / 2), int((ex + ew / 2) / 2) + 1):
                    ox = min(ex + ew / 2, (cx + 1) * 2) - max(ex - ew / 2, cx * 2); oz = min(ez + ed / 2, (cz + 1) * 2) - max(ez - ed / 2, cz * 2)
                    if ox < 0.5 or oz < 0.5 or not (0 <= cx < W and 0 <= cz < H): continue
                    dk = lv.v[cz][cx][3] * LU
                    lv.blk.add((cx, cz, 1 if dk > 0 and ey >= dk - 0.1 else 0))
        least = min(least, used)
        T = [(x, z, 0) for z in range(H) for x in range(W) if lv.g[z][x] == 'T']
        J = [(x, z, 1 if L.get('jk') else 0) for z in range(H) for x in range(W) if lv.g[z][x] == 'J']
        errs, _ = check(lv, T, J)
        assert not errs, (i, L['name'], errs)
        dt, dj = lv.dist(T), lv.dist(J)
        for z in range(H * 3 // 8, H * 7 // 10):          # pas na srodku
            x = L['mid'][0]
            if lv.g[z][x] == '.' and not lv.v[z][x][1] and not lv.v[z][x][3]: lv.g[z][x] = ','
        o.append(' { /* %d */ L"%s",' % (i, th['name']))
        o.append('   FL_%s, %s, %s, WL_%s, %s, %s, %.1ff, %s, %d, %s,' % (th['floor'][0], c(th['floor'][1]), c(th['floor'][2]), th['wall'][0],
                 c(th['wall'][1]), c(th['wall'][2]), classic_wall_h(th), c(th['sky']), th['flags'], c(th['run'])))
        o.append('   { %s },' % ', '.join('{PR_%s,%d,%d}' % s for s in (slots_of(th, L) + [('COLUMN',1,1)] * 24)[:24]))
        o.append('   { %s },' % ', '.join('{%d,%d,%d,%d}' % tuple(L[s]) for s in 'ab'))
        o.append('   { %s },' % ', '.join('{%s,%s}' % (pt(node(L[s][0][0])), pt(node(L[s][1][0]))) for s in 'AB'))
        o.append('   { %s },' % ', '.join('{%s,%s}' % (pt(node(L[s][0][1])), pt(node(L[s][1][1]))) for s in 'AB'))
        o.append('   %s,' % pt(node(L['mid'])))
        o.append('   { %s },' % ', '.join('{%s}' % ','.join(pt(p) for p in holds(lv, s, dj)) for s in (0, 1)))
        o.append('   { %s },' % ', '.join(pt(p) for p in midholds(lv, dt, dj)))
        o.append('   {' + ',\n    '.join('"%s"' % ''.join(r) for r in lv.g) + '},')
        o.append('   LVL_%d, L"%s", {%d,%d}, %d, %d, %s, %d, %s, %d, %s, %d },' % (k, L['name'], L['au'], L['bu'], W, H,
                 'LAD_%d' % k if lv.ladders else '0', len(lv.ladders), 'DOOR_%d' % k if lv.doors else '0', len(lv.doors),
                 'WIN_%d' % k if L.get('windows') else '0', len(L.get('windows', []))))
    o.append('};')
    o.append('static const Deco *mapDeco(const MapDef *m, int *n)')
    o.append('{')
    o.append('    *n = 0;')
    for k, L in enumerate(LAYOUTS):
        if L.get('deco'):
            o.append('    if (m->base && !wcscmp(m->base, L"%s")) { *n = %d; return DECO_%d; }' % (L['name'], len(L['deco']), k))
    o.append('    return 0;')
    o.append('}')
    print('  klasyczne: %d map z %d ukladow, przedmioty min %d' % (len(themes), len(LAYOUTS), least))
    return o
