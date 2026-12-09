# Rezydencja: szczeliny w scianach - zalewanie z zewnatrz na siatce 2 cm na kilku wysokosciach (drzwi zamkniete, szyby jak sciana)
import sys, os, numpy as np
from scipy import ndimage
T = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, T); sys.path.insert(0, T + '/uklady'); os.chdir(T)
g = {}; exec(open('uklady/dom.py').read(), g)
SX, SXM, cv, DECO, DOORS, DK = g['SX'], g['SXM'], g['cv'], g['DECO'], g['DOORS'], g['DK']
R = 0.02
X0, X1, Z0, Z1 = 10.0, 50.0, 56.0, 100.0
NX, NZ = int((X1 - X0) / R), int((Z1 - Z0) / R)
def run(y, upper):
    sol = np.zeros((NZ, NX), bool)
    def fill(a, b, c, d):
        i0, i1 = max(0, int(round((a - X0) / R))), min(NX, int(round((b - X0) / R)))
        k0, k1 = max(0, int(round((c - Z0) / R))), min(NZ, int(round((d - Z0) / R)))
        if i1 > i0 and k1 > k0: sol[k0:k1, i0:i1] = True
    for z in range(len(cv)):
        for x in range(len(cv[0])):
            if cv[z][x] == '#': fill(x * 2 - SXM, x * 2 + 2 - SXM, z * 2, z * 2 + 2)
    for e in DECO:
        if e[0] != 'B': continue
        _, ex, ey, ez, ew, eh, ed = e[:7]
        if ey <= y <= ey + eh: fill(ex - SXM - ew / 2, ex - SXM + ew / 2, ez - ed / 2, ez + ed / 2)
    for x0, z0, x1, z1, ax, kind in DOORS:
        if kind[0] in 'GP': continue
        top = (DK + 3.4) if 'U' in kind else 3.9
        if ('U' in kind) == upper and y < top:
            if ax == 'x': zc = (z0 + z1 + 1); fill(x0 * 2, x1 * 2 + 2, zc - 0.05, zc + 0.05)
            else: xc = (x0 + x1 + 1); fill(xc - 0.05, xc + 0.05, z0 * 2, z1 * 2 + 2)
        else: fill(x0 * 2, x1 * 2 + 2, z0 * 2, z1 * 2 + 2)
    lab, n = ndimage.label(~sol)
    outl = lab[0, 0]
    pts = {'salon': (20, 68), 'kuchnia': (21, 77), 'lazienka': (20, 85), 'gabinet': (34, 66), 'przedpokoj': (26, 84), 'kotlownia': (34, 73), 'garaz': (34, 90)} if not upper else \
          {'syp_zach': (19, 66), 'syp_wsch': (34, 66), 'korytarz': (24, 75), 'syp_rodz': (34, 84), 'lazienka_g': (19, 80), 'garderoba': (19, 87)}
    for nm, (px, pz) in pts.items():
        l = lab[int((pz - Z0) / R), int((px - X0) / R)]
        if l == outl:
            # miejsca waskie: komorki etykiety zewnetrznej na obrysie domu (pas 14..40 x 60..90), sasiadujace z wnetrzem
            m = lab == outl
            ys, xs = np.nonzero(m[int((60 - Z0) / R):int((90.8 - Z0) / R), int((14 - X0) / R):int((42 - X0) / R)])
            # punkty najdalej w glab domu (najdalej od obrysu)
            xx = 14 + xs * R; zz = 60 + ys * R
            dist = np.minimum.reduce([xx - 14, 40 - xx, zz - 60, 90 - zz])
            idx = np.argsort(-dist)[:3]
            print('y=%.1f PRZECIEK do %s; najglebiej z zewnatrz:' % (y, nm), [(round(xx[i], 2), round(zz[i], 2)) for i in idx])
            break
    else: print('y=%.1f szczelnie' % y)
for y, up in ((0.6, False), (1.0, False), (1.8, False), (2.6, False), (3.3, False), (4.5, True), (6.0, True), (8.0, True), (9.8, True)): run(y, up)
