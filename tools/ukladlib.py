# Narzedzia do zapisu ukladow trybu klasycznego (patrz klasyk.py): prostokaty (x0, z0, x1, z1) wlacznie, wspolrzedne w polach 2 m.
def U(**kw):
    kw.setdefault('lv', []); kw.setdefault('au', 0); kw.setdefault('bu', 0); kw.setdefault('wall', [])
    return kw

H = lambda r, h: ('H', r, h)                       # podloga na h metrach
R = lambda r, h0, h1, d: ('R', r, h0, h1, d)       # rampa od h0 do h1 w kierunku '+x', '-x', '+z', '-z'
D = lambda r, h: ('D', r, h)                       # pomost na h metrach (pod nim drugi poziom)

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
