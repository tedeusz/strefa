# Narzedzia do zapisu ukladow trybu klasycznego (patrz klasyk.py): prostokaty (x0, z0, x1, z1) wlacznie, wspolrzedne w polach 2 m.
def U(**kw):
    kw.setdefault('lv', []); kw.setdefault('au', 0); kw.setdefault('bu', 0); kw.setdefault('wall', [])
    return kw

H = lambda r, h: ('H', r, h)                       # podloga na h metrach
R = lambda r, h0, h1, d: ('R', r, h0, h1, d)       # rampa od h0 do h1 w kierunku '+x', '-x', '+z', '-z'
D = lambda r, h: ('D', r, h)                       # pomost na h metrach (pod nim drugi poziom)
