# -*- coding: utf-8 -*-
"""Wspolne elementy broni (chwyty, kolby, lunety, magazynki) dla bron3.py i bron4.py. Wymiary i polozenia jak w starych modelach (arsenal.h)."""
from blib import *
import math

def grip(P, mat='poly', z=0.0, w=0.032):
    """chwyt pistoletowy pochylony do tylu + kablak i spust (jak pGrip: chwyt przy z=0.068)"""
    P.m(mat, 0.0025).prof([(0.030 + z, -0.030), (0.078 + z, -0.030), (0.100 + z, -0.108), (0.103 + z, -0.138), (0.058 + z, -0.142), (0.052 + z, -0.110)], -w / 2, w / 2)
    P.m('steel2', 0.0012).strip([(-0.060, -0.032), (-0.060, -0.058), (-0.050, -0.070), (0.020, -0.070), (0.044, -0.058), (0.046, -0.032)], 0.006, -0.0045, 0.0045)
    P.m('bright').strip([(0.003, -0.032), (0.001, -0.046), (-0.007, -0.056)], 0.0065, -0.0030, 0.0030)

def rod(P, a, b, r, mat='steel2', seg=8): return P.m(mat).cyl(a, b, r, seg=seg)

def wirestock(P, z0, L, mat='steel'):
    """skladana kolba z drutu: dwie prety i plytka (jak pWireStock)"""
    P.m(mat)
    P.cyl((0, 0.012, z0), (0, 0.006, z0 + L), 0.0065, seg=8)
    P.cyl((0, -0.028, z0), (0, -0.068, z0 + L), 0.0065, seg=8)
    P.cyl((0, 0.006, z0 + L), (0, -0.068, z0 + L), 0.0060, seg=8)
    P.m('steel2').prof([(z0 + L, 0.004), (z0 + L + 0.014, 0.000), (z0 + L + 0.012, -0.074), (z0 + L, -0.072)], -0.013, 0.013, 0.0008)
    P.m(mat).prof([(z0, 0.020), (z0 + 0.020, 0.020), (z0 + 0.018, -0.040), (z0, -0.040)], -0.011, 0.011)

def stock(P, z0, L, mat='poly', top=-0.008, drop=0.034, h0=0.050, h1=0.094, w=0.036, cheek=False):
    """pelna kolba z lekkim opadem (jak pStock) i gumowym kolbowaniem"""
    P.m(mat, 0.0028)
    pts = [(z0, top + h0 / 2 - 0.004), (z0 + L, top - drop * 0.4 + 0.004), (z0 + L, top - drop * 0.4 + 0.004 - h1 - 0.004), (z0 + L * 0.35, top - drop * 0.35 - h0 * 0.9), (z0, top - h0 / 2 - 0.004)]
    if cheek: pts.insert(1, (z0 + L * 0.35, top + h0 / 2 + 0.010))
    P.prof(pts, -w / 2, w / 2)
    P.m('rubber', 0.001).prof([(z0 + L, top - drop * 0.4 + 0.006), (z0 + L + 0.014, top - drop * 0.4 + 0.002), (z0 + L + 0.014, top - drop * 0.4 - h1 - 0.004), (z0 + L, top - drop * 0.4 - h1 - 0.002)], -w / 2 - 0.003, w / 2 + 0.003, 0.0012)

def scope(P, y, zc, L, rad, base_y=None, mat='steel2', mounts=True):
    z0, z1 = zc + L / 2, zc - L / 2
    P.m(mat).lathe((0, y, z0), (0, y, z1), [(0, rad * 1.05), (0.07, rad * 1.05), (0.10, rad * 0.70), (0.82, rad * 0.70), (0.86, rad * 1.02), (0.97, rad * 1.18), (1.0, rad * 1.18)], seg=20)
    P.m('lens').cyl((0, y, z1 - 0.0005), (0, y, z1 + 0.003), rad * 1.05, seg=20)
    P.m('lens').cyl((0, y, z0 + 0.0005), (0, y, z0 - 0.002), rad * 0.9, seg=20)
    P.m('steel2').cyl((0, y, zc + L * 0.05), (0, y + rad * 1.35, zc + L * 0.05), rad * 0.34, seg=10)                  # wieżyczka
    P.cyl((0, y, zc + L * 0.05), (rad * 1.35, y, zc + L * 0.05), rad * 0.30, seg=10)
    if mounts:
        by = base_y if base_y is not None else y - rad - 0.020
        for zz in (zc + L * 0.30, zc - L * 0.30):
            P.m('steel2').box((0, (y - rad * 0.6 + by) / 2, zz), (0.020, (y - rad * 0.6) - by + 0.004, 0.018), bev=0.0012)
        P.m('steel2').box((0, by, zc), (0.022, 0.006, L * 0.80), bev=0.0010)

def bipod(P, z, y, mat='steel2'):
    for s in (-1, 1):
        P.m(mat).cyl((s * 0.012, y, z), (s * 0.020, y - 0.022, z + 0.120), 0.0055, seg=8)
    P.cyl((-0.012, y, z), (0.012, y, z), 0.007, seg=8)

def mag_box(M, P, z, L, tilt, mat='poly', w=0.030, d=0.052, plate='polygrey'):
    """prosty magazynek wiszacy pod pivotem (z, -0.030) i pochylony o tilt stopni (jak pMag)"""
    P.xf = trans(0, -0.030, z) @ rotx(tilt)
    P.m(mat, 0.0014).box((0, -L / 2, 0), (w, L, d), bev=0.0014)
    P.m(plate, 0.0012).box((0, -L - 0.003, 0), (w + 0.006, 0.008, d + 0.006), bev=0.0014)
    P.xf = Matrix.Identity(4)

def mag_banana(P, z, n, mat='poly', w=0.030, d=0.056, start=-0.040, plate='steel2'):
    """zakrzywiony magazynek (jak pCurvedMag): idzie w dol i do przodu"""
    y, a = start, 4.0
    pts = [(z, y + 0.012)]
    for i in range(n):
        a += 6.0 * (7.0 / n if n < 7 else 1.0) if False else 6.0
        y -= 0.031 * math.cos(math.radians(a)); z -= 0.031 * math.sin(math.radians(a))
        pts.append((z, y))
    P.m(mat, 0.0014).strip(pts, d, -w / 2, w / 2)
    for k in range(1, len(pts), 2):
        P.m(mat).box((0, pts[k][1], pts[k][0]), (w + 0.0035, 0.004, d + 0.0035), bev=0.0006)
    (z1, y1), (z0_, y0_) = pts[-1], pts[-2]
    P.m(plate, 0.0010).box((0, y1 - 0.002, z1), (w + 0.006, 0.007, d + 0.006), bev=0.0012)

def front_sight(P, z, y, h=0.030, mat='steel2'):
    P.m(mat).box((0, y + h / 2, z), (0.005, h, 0.008), bev=0.0006)
    P.sym(lambda s: P.box((s * 0.007, y + h * 0.32, z), (0.003, h * 0.64, 0.010), bev=0.0005))

def rear_sight(P, z, y, mat='steel2'):
    P.m(mat).sym(lambda s: P.box((s * 0.010, y + 0.008, z), (0.007, 0.018, 0.012), bev=0.0006))
    P.box((0, y + 0.001, z), (0.028, 0.006, 0.012), bev=0.0005)

def rail(P, z0, z1, y, w=0.024, mat='steel2', slots=True):
    P.m(mat, 0.0007).box((0, y, (z0 + z1) / 2), (w, 0.006, abs(z1 - z0)), bev=0.0007)
    if slots:
        n = int(abs(z1 - z0) / 0.012)
        for i in range(n):
            P.m('black').box((0, y + 0.0035, min(z0, z1) + 0.008 + i * 0.012), (w + 0.0006, 0.0014, 0.005), bev=0)

def ring(P, c, R, r, axis='x', seg=14, mat='bright'):
    """okragla obraczka (kółko zawleczki) w plaszczyznie prostopadlej do osi axis"""
    pts = []
    for i in range(seg):
        a = 2 * math.pi * i / seg
        pts.append((math.cos(a) * R, math.sin(a) * R))
    for i in range(seg):
        (u0, v0), (u1, v1) = pts[i], pts[(i + 1) % seg]
        if axis == 'x': a, b = (c[0], c[1] + u0, c[2] + v0), (c[0], c[1] + u1, c[2] + v1)
        elif axis == 'y': a, b = (c[0] + u0, c[1], c[2] + v0), (c[0] + u1, c[1], c[2] + v1)
        else: a, b = (c[0] + u0, c[1] + v0, c[2]), (c[0] + u1, c[1] + v1, c[2])
        P.m(mat).cyl(a, b, r, seg=6)
