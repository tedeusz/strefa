# -*- coding: utf-8 -*-
"""Bronie, czesc 2: pistolety (USP, P228, Desert Eagle, Five-seveN, Elite). Chwyt, magazynek i spust w tych samych miejscach co w starych modelach."""
from blib import *

def pistol(name, L, top, slide_mat='steel', frame_mat='poly', grip_mat=None, grip_w=0.0345, rake_mag=True, front_cut=0.012,
           serr=5, hammer=False, open_slide=False, rail=True, mag_mat='poly', plate_mat='polygrey', tall=0.0):
    """wspolny szkielet pistoletu: zamek (slide), szkielet z chwytem (body), magazynek (mag)"""
    M = Model(name)
    zf = 0.062 - L
    sl = M.part('slide').m(slide_mat, 0.0013)
    sl.prof([(0.062, top - 0.003), (0.062, 0.010), (zf, 0.010), (zf - 0.001, top - 0.010), (zf + front_cut, top), (zf + 0.060, top + 0.001)], -0.0188, 0.0188)
    sl.m('steel2')
    for i in range(serr):
        sl.sym(lambda s, i=i: sl.box((s * 0.0190, (top + 0.010) / 2, 0.056 - i * 0.0072), (0.0012, top - 0.012, 0.0033), bev=0.0003))
    for i in range(2 if serr else 0):
        sl.sym(lambda s, i=i: sl.box((s * 0.0190, (top + 0.010) / 2, zf + 0.020 + i * 0.0072), (0.0012, top - 0.014, 0.0033), bev=0.0003))
    sl.box((0.0190, top - 0.011, -0.045), (0.0012, 0.015, 0.056), bev=0.0004)                              # okno wyrzutowe
    sl.m('bright').box((0.0187, top - 0.015, -0.050), (0.0010, 0.007, 0.038), bev=0.0003)
    sl.m('steel2').box((0, top + 0.0045, zf + 0.012), (0.0060, 0.0110, 0.010), bev=0.0006)                 # muszka
    sl.m('white').box((0, top + 0.0072, zf + 0.0072), (0.0035, 0.0040, 0.0008), bev=0)
    sl.m('steel2').sym(lambda s: sl.box((s * 0.0105, top + 0.0035, 0.052), (0.0070, 0.011, 0.012), bev=0.0006))
    sl.m('white').sym(lambda s: sl.box((s * 0.0105, top + 0.0060, 0.0575), (0.0034, 0.0040, 0.0008), bev=0))
    sl.m('bright').cyl((0, 0.028, zf), (0, 0.028, zf - 0.007), 0.0083, seg=14)
    sl.m('black').cyl((0, 0.028, zf - 0.0071), (0, 0.028, zf - 0.0069), 0.0052, seg=10)
    fr = M.part('body').m(frame_mat, 0.0013)
    fr.prof([(0.052, 0.014), (0.048, 0.006), (zf + 0.012, 0.006), (zf + 0.012, -0.020), (zf + 0.040, -0.024), (0.012, -0.020), (0.020, -0.036), (0.050, -0.012)], -0.0182, 0.0182)
    fr.m(grip_mat or frame_mat).box((0, -0.068, 0.038), (grip_w, 0.118, 0.054), rx=-17, bev=0.0035)
    fr.m(frame_mat).strip([(-0.052, -0.021), (-0.056, -0.046), (-0.046, -0.054), (-0.004, -0.054), (0.014, -0.046), (0.016, -0.026)], 0.0060, -0.0070, 0.0070)
    fr.m('bright').strip([(-0.026, -0.028), (-0.030, -0.040), (-0.036, -0.048)], 0.0055, -0.0030, 0.0030)
    fr.m('steel2').sym(lambda s: fr.box((s * 0.0184, 0.002, -0.012), (0.0030, 0.007, 0.028), bev=0.0004))
    fr.sym(lambda s: fr.box((s * 0.0183, 0.001, 0.021), (0.0030, 0.006, 0.014), bev=0.0004))
    if rail: fr.m('polygrey').box((0, -0.020, zf + 0.060), (0.030, 0.006, 0.060), bev=0.0008)
    if hammer: fr.m('steel2').prof([(0.068, 0.036), (0.068, 0.018), (0.056, 0.018), (0.058, 0.034)], -0.0045, 0.0045, bev=0.0008)
    mg = M.part('mag').m(mag_mat, 0.0012)
    mg.box((0, -0.075, 0.0401), (0.0300, 0.104, 0.0440), rx=-17, bev=0.0012)
    mg.m(plate_mat).box((0, -0.1285, 0.0568), (0.0372, 0.0080, 0.0560), rx=-17, bev=0.0016)
    return M, sl, fr, mg

def usp():
    M, sl, fr, mg = pistol('USP', 0.230, 0.050, 'steel', 'poly', hammer=True)
    sl.m('steel2').box((0, 0.020, -0.100), (0.0384, 0.004, 0.060), bev=0.0006)
    fr.m('steel2').box((0.0186, -0.010, 0.0), (0.0020, 0.010, 0.030), bev=0.0004)       # dzwignia
    return M

def p228():
    M, sl, fr, mg = pistol('P228', 0.185, 0.047, 'bright', 'steel2', grip_mat='poly', hammer=True, rail=False)
    fr.m('poly').sym(lambda s: [fr.box((s * 0.0181, -0.068 - i * 0.013, 0.037 + i * 0.004), (0.0014, 0.0050, 0.042), rx=-17, bev=0.0003) for i in range(6)])
    return M

def deagle():
    M, sl, fr, mg = pistol('DEAGLE', 0.265, 0.058, 'bright', 'bright', grip_mat='poly', grip_w=0.040, serr=4, front_cut=0.030, rail=False)
    sl.m('bright').box((0, 0.0655, -0.095), (0.0230, 0.0070, 0.200), bev=0.0006)            # zeberko na gorze
    for i in range(7): sl.m('steel2').box((0, 0.0695, -0.020 - i * 0.026), (0.0236, 0.0020, 0.010), bev=0.0003)
    sl.m('steel2').box((0, 0.034, -0.060), (0.0384, 0.004, 0.100), bev=0.0006)
    fr.m('steel').sym(lambda s: fr.box((s * 0.0185, 0.0, -0.100), (0.0026, 0.012, 0.130), bev=0.0004))     # wystajace listwy
    fr.m('rubber').sym(lambda s: [fr.box((s * 0.0205, -0.060 - i * 0.015, 0.040 + i * 0.0046), (0.0012, 0.0060, 0.044), rx=-17, bev=0.0004) for i in range(6)])
    return M

def fiveseven():
    M, sl, fr, mg = pistol('FIVESEVEN', 0.215, 0.046, 'steel', 'tan', grip_mat='tan', hammer=False)
    fr.m('polygrey').sym(lambda s: [fr.box((s * 0.0181, -0.056 - i * 0.012, 0.035 + i * 0.0037), (0.0014, 0.0050, 0.046), rx=-17, bev=0.0003) for i in range(7)])
    return M

def elite():
    M, sl, fr, mg = pistol('ELITE', 0.220, 0.047, 'bright', 'steel', grip_mat='wood', serr=3, hammer=True, rail=False)
    sl.m('steel2').box((0, 0.034, -0.050), (0.0376, 0.0160, 0.110), bev=0.0005)             # otwarty zamek, ciemna komora
    sl.m('bright').cyl((0, 0.047, -0.040), (0, 0.047, -0.175), 0.0058, seg=10)
    fr.m('wood').sym(lambda s: fr.box((s * 0.0198, -0.068, 0.038), (0.0050, 0.1100, 0.0500), rx=-17, bev=0.0016))
    return M

if __name__ == '__main__':
    reset()
    ms = [usp(), p228(), deagle(), fiveseven(), elite()]
    objs = finish(ms)
    for m in ms:
        o = [x for x in objs if x.name.startswith(m.name + '.')]
        render('/tmp/p_%s.png' % m.name, o, 'side', center=(0, -0.04, -0.04), size=0.36, res=(540, 360), samples=12)
