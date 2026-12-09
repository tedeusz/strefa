# -*- coding: utf-8 -*-
"""Bronie, czesc 5: granaty (odlamkowy, blyskowy, dymny). Srodek bryly w poczatku ukladu, jak w grenadeModel."""
from bronlib import *

def lever(P, z, ytop, ybot, w=0.016):
    P.m('bright', 0.0008).strip([(z - 0.020, ytop), (z, ytop - 0.016), (z + 0.010, (ytop + ybot) / 2), (z + 0.006, ybot)], 0.0045, -w / 2, w / 2)

def fuze(P, ybase, mat='bright'):
    P.m(mat).lathe((0, ybase, 0), (0, ybase + 0.030, 0), [(0, 0.0165), (0.55, 0.0165), (0.62, 0.0125), (1, 0.0125)], seg=16)
    P.m('steel2').cyl((0, ybase + 0.030, 0), (0, ybase + 0.034, 0), 0.0100, seg=12)
    P.m('brass').cyl((-0.016, ybase + 0.020, 0.0), (0.016, ybase + 0.020, 0.0), 0.0030, seg=8)           # zawleczka
    ring(P, (0.021, ybase + 0.020, 0.0), 0.0100, 0.0020, axis='x', seg=14, mat='brass')

def he():
    M = Model('HE'); b = M.part('body')
    prof = []
    for i in range(0, 13):
        a = math.pi * (-0.5 + i / 12.0)
        prof.append((i / 12.0, 0.0400 * math.cos(a) + 0.0006))
    b.m('olive').ell((0, 0, 0), (0.0400, 0.0475, 0.0400), seg=26, rings=18)
    b.m('khaki').lathe((0, -0.006, 0), (0, 0.006, 0), [(0, 0.0408), (1, 0.0408)], seg=22)                     # pas
    b.m('khaki').lathe((0, -0.0475, 0), (0, -0.0455, 0), [(0, 0.012), (1, 0.012)], seg=12)
    fuze(b, 0.040); lever(b, 0.028, 0.060, -0.020)
    return M

def flash():
    M = Model('FLASH'); b = M.part('body')
    b.m('bright').cyl((0, -0.050, 0), (0, 0.040, 0), 0.0300, seg=22)
    b.m('blue').cyl((0, 0.002, 0), (0, 0.022, 0), 0.0308, seg=22)
    for i in range(8): b.m('black').box((math.sin(i * math.pi / 4) * 0.0296, -0.026, math.cos(i * math.pi / 4) * 0.0296), (0.007, 0.012, 0.007), bev=0.0003)
    for i in range(8): b.box((math.sin(i * math.pi / 4 + 0.39) * 0.0300, 0.030, math.cos(i * math.pi / 4 + 0.39) * 0.0300), (0.006, 0.009, 0.006), bev=0.0003)
    b.m('steel2').cyl((0, -0.052, 0), (0, -0.050, 0), 0.0290, seg=22)
    fuze(b, 0.040); lever(b, 0.028, 0.060, -0.030)
    return M

def smoke():
    M = Model('SMOKE'); b = M.part('body')
    b.m('olive').cyl((0, -0.050, 0), (0, 0.040, 0), 0.0300, seg=22)
    b.m('yellow').cyl((0, 0.002, 0), (0, 0.022, 0), 0.0308, seg=22)
    b.m('khaki').cyl((0, 0.036, 0), (0, 0.042, 0), 0.0310, seg=22)
    for i in range(6): b.m('black').box((math.sin(i * math.pi / 3) * 0.0255, 0.041, math.cos(i * math.pi / 3) * 0.0255), (0.007, 0.0022, 0.007), bev=0)
    fuze(b, 0.040, 'steel2'); lever(b, 0.028, 0.060, -0.030)
    return M

if __name__ == '__main__':
    reset()
    ms = [he(), flash(), smoke()]
    objs = finish(ms)
    for m in ms:
        o = [x for x in objs if x.name.startswith(m.name + '.')]
        render('/tmp/g_%s.png' % m.name, o, 'persp', center=(0, 0.0, 0), size=0.20, res=(360, 360), samples=16)
