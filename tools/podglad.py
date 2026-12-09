#!/usr/bin/env python3
# Podglad ukladu: python3 tools/podglad.py <nazwa|all> -- rysuje mape, sprawdza ja i liczy szerokosc przejsc oraz dlugie proste.
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import klasykgen as g
from klasyk import LAYOUTS

def metrics(lv, L):
    W, H = L['w'], L['h']
    walk = [[lv.g[z][x] in '.,TJ' for x in range(W)] for z in range(H)]
    def run(x, z, dx, dz):
        n = 1
        for s in (1, -1):
            a, b = x + dx * s, z + dz * s
            while 0 <= a < W and 0 <= b < H and walk[b][a]: n += 1; a += dx * s; b += dz * s
        return n
    cnt = wide = narrow = long_ = 0
    def inr(r, x, z): return r[0] <= x <= r[2] and r[1] <= z <= r[3]
    for z in range(H):
        for x in range(W):
            if not walk[z][x] or inr(L['t'], x, z) or inr(L['j'], x, z): continue
            cnt += 1
            wx, wz = run(x, z, 1, 0), run(x, z, 0, 1)
            if min(wx, wz) >= 5: wide += 1
            if min(wx, wz) <= 3: narrow += 1
            if max(wx, wz) >= 18: long_ += 1
    return cnt, wide / cnt, narrow / cnt, long_ / cnt


def deadends(lv, L):
    """Slepe zaulki: komorki, do ktorych odleglosc od obu spawnow tylko rosnie (wchodzi sie i trzeba zawrocic). Zwraca skupiska poza spawnami i bombsite'ami."""
    from collections import deque
    W, H = L['w'], L['h']
    walk = [[lv.g[z][x] in '.,TJ' for x in range(W)] for z in range(H)]
    def inr(r, x, z): return r[0] <= x <= r[2] and r[1] <= z <= r[3]
    def bfs(r):
        d = [[None] * W for _ in range(H)]
        q = deque()
        cx, cz = (r[0] + r[2]) // 2, (r[1] + r[3]) // 2
        d[cz][cx] = 0; q.append((cx, cz))
        while q:
            x, z = q.popleft()
            for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                a, b = x + dx, z + dz
                if 0 <= a < W and 0 <= b < H and walk[b][a] and d[b][a] is None: d[b][a] = d[z][x] + 1; q.append((a, b))
        return d
    dt, dj = bfs(L['t']), bfs(L['j'])
    ends = set()
    for z in range(H):
        for x in range(W):
            if not walk[z][x] or dt[z][x] is None or inr(L['t'], x, z) or inr(L['j'], x, z) or inr(L['a'], x, z) or inr(L['b'], x, z): continue
            nb = [(x + dx, z + dz) for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1)) if walk[z + dz][x + dx]]
            if all(dt[b][a] <= dt[z][x] and dj[b][a] <= dj[z][x] for a, b in nb): ends.add((x, z))
    out, seen = [], set()
    for c in sorted(ends):
        if c in seen: continue
        comp, st = [], [c]; seen.add(c)
        while st:
            x, z = st.pop(); comp.append((x, z))
            for dx in (-1, 0, 1):
                for dz in (-1, 0, 1):
                    n = (x + dx, z + dz)
                    if n in ends and n not in seen: seen.add(n); st.append(n)
        out.append(comp)
    return out

def show(L, draw=True):
    lv, errs, m = g.build(L)
    W, H = L['w'], L['h']
    if draw:
        mx, mz = L['mid'][:2]
        print('    ' + ''.join(str(x // 10) if x % 10 == 0 else ' ' for x in range(W)))
        print('    ' + ''.join(str(x % 10) for x in range(W)))
        for z in range(H):
            row = ''
            for x in range(W):
                c = lv.g[z][x]
                if (x, z) == (mx, mz): c = 'M'
                elif c == '.':
                    h, ramp, rise, deck = lv.v[z][x]
                    c = '^' if ramp else (str(h // 4) if h else ('=' if deck else '.'))
                    if h and not ramp: c = 'abcdefgh'[min(7, h // 4 - 1)] if False else str(min(9, h // 4))
                row += c
            print('%3d %s' % (z, row))
    if os.environ.get('DBG'):
        walk = [[lv.g[z][x] in '.,TJ' for x in range(W)] for z in range(H)]
        def run(x, z, dx, dz):
            n = 1
            for s_ in (1, -1):
                a, b = x + dx * s_, z + dz * s_
                while 0 <= a < W and 0 <= b < H and walk[b][a]: n += 1; a += dx * s_; b += dz * s_
            return n
        for z in range(H):
            print('%3d %s' % (z, ''.join(('L' if max(run(x, z, 1, 0), run(x, z, 0, 1)) >= 18 else 'w' if min(run(x, z, 1, 0), run(x, z, 0, 1)) >= 5 else '.') if walk[z][x] else '#' for x in range(W))))
    if os.environ.get('DEAD'):
        for comp in deadends(lv, L): print('   zaulek:', sorted(comp)[:6], 'komorek', len(comp))
    c, w, n, l = metrics(lv, L)
    print('%-12s %dx%d pol=%d  szerokie(>=10m)=%.0f%%  waskie(<=6m)=%.0f%%  dlugie proste(>=36m)=%.0f%%  %s %s' % (
        L['name'], W, H, c, w * 100, n * 100, l * 100, m, 'BLEDY: %s' % errs if errs else 'ok'))
    return errs

if __name__ == '__main__':
    want = sys.argv[1] if len(sys.argv) > 1 else 'all'
    for L in LAYOUTS:
        if want in ('all', L['name'], L['name'].lower().replace(' ', '')):
            show(L, draw=want != 'all')
