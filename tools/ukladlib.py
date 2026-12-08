# Narzedzia do zapisu ukladow trybu klasycznego (patrz klasyk.py): prostokaty (x0, z0, x1, z1) wlacznie, wspolrzedne w polach 2 m.
def U(**kw):
    kw.setdefault('lv', []); kw.setdefault('au', 0); kw.setdefault('bu', 0); kw.setdefault('wall', [])
    kw.setdefault('ladders', []); kw.setdefault('doors', []); kw.setdefault('windows', []); kw.setdefault('deco', []); kw.setdefault('props', None); kw.setdefault('jk', 0)
    return kw

H = lambda r, h: ('H', r, h)                       # podloga na h metrach
R = lambda r, h0, h1, d: ('R', r, h0, h1, d)       # rampa od h0 do h1 w kierunku '+x', '-x', '+z', '-z'
D = lambda r, h: ('D', r, h)                       # pomost na h metrach (pod nim drugi poziom)
# Drabina: ladders=[(x, z, '+x')] - pole u dolu (x, z) i kierunek do wyzszego pola, do ktorego prowadzi (uskok miedzy nimi >= 1 m).
# Szyby:  windows=[(x, z)] - pole w waskim przejsciu (po bokach mury) z szyba do rozbicia (10 HP), po rozbiciu mozna przejsc.
# Drzwi:  doors=[(x0, z0, x1, z1, 'x'|'z', 'D'|'G')] - pola w poprzek przejscia; os 'x': skrzydla biegna wzdluz x; 'D' otwierane (E), 'G' uchylona brama.

# Pomocnik do rysowania ukladow z korytarzy: road([(x,z),...], w) kopie szlak o szerokosci w pol wzdluz odcinkow poziomych/pionowych
# (zakrety sie wypelniaja same); room(x0,z0,x1,z1) to zwykly prostokat.
def road(pts, w=2):
    lo, hi = (w - 1) // 2, w // 2
    out = []
    for (x0, z0), (x1, z1) in zip(pts, pts[1:]):
        assert x0 == x1 or z0 == z1, (pts, 'odcinek ukosny')
        out.append((min(x0, x1) - lo, min(z0, z1) - lo, max(x0, x1) + hi, max(z0, z1) + hi))
    return out
def flat(*parts):
    out = []
    for p in parts:
        out += p if isinstance(p, list) else [p]
    return out
def room(x0, z0, x1, z1): return (x0, z0, x1, z1)


# Odbicie ukladu w poziomie (A i B zamieniaja sie stronami, cala geometria razem z nimi): tak mapa wyglada z perspektywy Ciemnych,
# gdy w oryginale bombsite A jest po prawej, a B po lewej (Inferno, Dust II, Cobblestone, Cache, Anubis).
def mirrorx(L):
    W = L['w']
    mx = lambda x: W - 1 - x
    def rect(r): return (mx(r[2]), r[1], mx(r[0]), r[3])
    def pt(p): return (mx(p[0]),) + tuple(p[1:])
    def op(o):
        if o[0] == 'R': return ('R', rect(o[1]), o[2], o[3], {'+x': '-x', '-x': '+x'}.get(o[4], o[4]))
        return (o[0], rect(o[1])) + tuple(o[2:])
    M = dict(L)
    for k in ('t', 'j', 'a', 'b'): M[k] = rect(L[k])
    M['dig'] = [rect(r) for r in L['dig']]
    M['wall'] = [rect(r) for r in L['wall']]
    M['lv'] = [op(o) for o in L['lv']]
    for k in ('A', 'B'): M[k] = [(pt(w), pt(e)) for w, e in L[k]]
    M['mid'] = pt(L['mid'])
    M['ladders'] = [(mx(x), z, {'+x': '-x', '-x': '+x'}.get(d, d)) for x, z, d in L.get('ladders', [])]
    M['doors'] = [(mx(d[2]), d[1], mx(d[0]), d[3]) + tuple(d[4:]) for d in L.get('doors', [])]
    return M
