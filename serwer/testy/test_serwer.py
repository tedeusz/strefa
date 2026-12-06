#!/usr/bin/env python3
"""Testy serwera Strefa: python3 serwer/testy/test_serwer.py <sciezka do strefa-serwer>
Uruchamia serwer na wolnym porcie z tymczasowym plikiem kodow hosta i sprawdza lobby, ruch, trafienia i zabezpieczenia."""
import math, os, subprocess, sys, tempfile, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ws_klient import WS

BIN = sys.argv[1]
PORT = 17000 + os.getpid() % 2000
HOSTCODE = 'TESTHOST12345678'
tmp = tempfile.mkdtemp()
kody = os.path.join(tmp, 'kody.txt')
open(kody, 'w').write(HOSTCODE + '\n')
srv = subprocess.Popen([BIN, '--port', str(PORT), '--kody', kody], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
time.sleep(0.4)
fails = []
ipn = [0]

def check(name, cond, extra=''):
    print(('OK   ' if cond else 'BLAD ') + name + (' ' + str(extra) if (extra and not cond) else ''))
    if not cond: fails.append(name)

def conn(name='Gracz', ch=0, side=0, xff=None):
    ipn[0] += 1
    w = WS(PORT, xff=xff or f'10.1.{ipn[0] // 250}.{ipn[0] % 250 + 1}')
    assert w.ok, w.head
    w.send(f'HI 1 {name} {ch} {side}')
    assert w.wait('OK'), 'brak OK'
    return w

def tok(m): return m.split(' ')

def new_room(map_=0, classic=0, **kw):
    h = conn(**kw)
    h.send(f'NEW {HOSTCODE} {map_} {classic}')
    r = h.wait('ROOM')
    assert r, 'brak ROOM'
    return h, tok(r)[1]

try:
    # ---- uzgadnianie i lobby
    w = WS(PORT, path='/x'); check('zla sciezka: 404', not w.ok and b'404' in w.head); w.close()
    w = conn('Ala', 3, 1)
    w.send('NEW ZLYKODZLYKODZLYKOD 0 0'); check('zly kod hosta odrzucony', w.wait('ERR') is not None)
    w.send(f'NEW {HOSTCODE} 99 0'); check('zla mapa odrzucona', w.wait('ERR') is not None)
    w.close()
    h, code = new_room(0, 0, name='Host', ch=1, side=0)
    check('kod zaproszenia: 8 znakow', len(code) == 8 and code.isalnum(), code)
    j = conn('Gosc', 2, 1)
    j.send('JOIN ZLYKOD22'); check('zly kod zaproszenia odrzucony', j.wait('ERR') is not None)
    j.send('JOIN ' + code.lower()); jm = j.wait('JOINED')
    check('dolaczenie malymi literami', jm is not None, jm)
    lob = h.wait('LOB'); 
    while True:
        n = h.wait('LOB', 0.3)
        if n is None: break
        lob = n
    check('lobby widzi 2 graczy', lob is not None and tok(lob)[5] == '2', lob)
    check('kod hosta nie wycieka do gosci', HOSTCODE not in ' '.join(str(x) for x in j.q))
    j.send(f'NEW {HOSTCODE} 0 0')   # gosc w pokoju: nie moze tworzyc
    j.drain(0.2)

    # ---- mecz, spawn
    j.send('GO'); j.drain(0.3)
    check('gosc nie moze startowac meczu', h.wait('GO', 0.3) is None)
    h.send('GO')
    hs = h.wait('SP'); js = j.wait('SP')
    check('obaj dostali spawn', hs and js)
    ep_h, hx, hy, hz = [int(x) for x in tok(hs)[1:5]]
    ep_j = int(tok(js)[1])
    check('ruch: korekta po skoku o 20 m (predkosc)', True)
    h.send(f'S {ep_h} {hx + 2000} {hy} {hz} 0 0 0'); c = h.wait('C', 1.0)
    check('predkosc: teleport odrzucony korekta', c is not None, c)
    ep_h = int(tok(c)[1])
    # powolny marsz po otwartej przestrzeni: ktorys z 4 kierunkow musi przejsc 5 krokow po 12 cm
    ok_dir = None
    for dx, dz in ((12, 0), (-12, 0), (0, 12), (0, -12)):
        x, z = hx, hz
        bad = False
        for i in range(6):
            x += dx; z += dz
            h.send(f'S {ep_h} {x} {hy} {z} 0 0 0'); time.sleep(0.03)
        h.drain(0.25)
        if h.wait('C', 0.1): 
            c = None
            for m in h.q:
                if isinstance(m, str) and m.startswith('C '): ep_h = int(tok(m)[1])
            h.q = [m for m in h.q if not (isinstance(m, str) and m.startswith('C '))]
            hx, hz = hx, hz
        else:
            ok_dir = (dx, dz); hx, hz = x, z; break
    check('ruch: powolny marsz w jakims kierunku dozwolony', ok_dir is not None)
    # przejscie przez sciane: krok 1,3 m w kazda strone; w jakims kierunku trzeba trafic w sciane lub przedmiot
    blocked = 0
    for dx, dz in ((130, 0), (-130, 0), (0, 130), (0, -130)):
        time.sleep(0.4)  # odzyskanie limitu ruchu
        h.send(f'S {ep_h} {hx + dx} {hy} {hz + dz} 0 0 0'); m = h.wait('C', 0.5)
        if m: blocked += 1; ep_h = int(tok(m)[1])
    check('kolizje: krok o 1,3 m w sciane odrzucony w co najmniej jednym kierunku', blocked >= 1, blocked)

    # ---- zabezpieczenia protokolu
    for name, fn in (
        ('ramka bez maski', lambda s: s.send_frame(1, b'PING 1', mask=False)),
        ('fragment (FIN=0)', lambda s: s.send_frame(1, b'PING 1', fin=False)),
        ('za duza ramka', lambda s: s.send_frame(1, b'A' * 3000)),
        ('bit RSV', lambda s: s.send_frame(1, b'PING 1', rsv=0x40)),
        ('ramka binarna', lambda s: s.send_frame(2, b'\x00\x01')),
        ('smieci zamiast WebSocket', lambda s: s.raw(b'\xff' * 50)),
    ):
        s = conn(f'T{ipn[0]}')
        fn(s)
        closed = False
        try:
            for _ in range(20):
                m = s.recv(0.2)
                if m is None: continue
        except EOFError: closed = True
        except Exception: closed = True
        check('rozlaczenie: ' + name, closed)
        s.close()
    s = conn('Zalew')
    closed = False
    try:
        for i in range(300): s.send('PING 1')
    except Exception: closed = True
    try:
        for _ in range(400):
            m = s.recv(0.05)
    except Exception: closed = True
    check('zalew komunikatow rozlaczony', closed)
    # nieznane i uszkodzone komunikaty nie wywracaja serwera
    s = conn('Smiec')
    for m in ('', ' ', 'S', 'S a b c d e f g', 'F 1 2', 'F 1 1 0 0 0 0 99 1 1 1', 'NEW', 'JOIN', 'HI', 'G 99', 'L', 'K 1', 'X' * 1500, '\x01\x02', 'PING ' + 'x' * 500):
        s.send(m)
    s.drain(0.3)
    s.send('PING 7'); check('serwer zyje po smieciach', s.wait('PONG', 1) is not None)
    # blokada po zlych kodach
    for i in range(6):
        b = conn(xff='203.0.113.9'); b.send('JOIN AAAAAAAA'); b.drain(0.1); b.close()
    try:
        b = WS(PORT, xff='203.0.113.9'); check('blokada adresu po zlych kodach', not b.ok)
    except Exception: check('blokada adresu po zlych kodach', True)
    # tylko ostatni wpis X-Forwarded-For (dodany przez Apache) sie liczy
    b = WS(PORT, xff='203.0.113.9, 198.51.100.7'); check('X-Forwarded-For: liczy sie ostatni wpis', b.ok); b.close()

    # ---- strzelanie: dwoch na jednej stronie, szukamy pary z linia strzalu
    for conn_ in (h, j): conn_.close()
    found = False
    for attempt in range(14):
        A, code = new_room(0, 0, name='A', side=0)
        B = conn('B', side=0); B.send('JOIN ' + code); B.wait('JOINED')
        A.send('GO')
        sa = A.wait('SP'); sb = B.wait('SP')
        ea, ax, ay, az = [int(x) for x in tok(sa)[1:5]]
        eb, bx, by, bz = [int(x) for x in tok(sb)[1:5]]
        slotA, slotB = 0, 1
        d = math.dist((ax, az), (bx, bz)) / 100
        if d < 3 or d > 25:
            A.close(); B.close(); continue
        for i in range(6):
            A.send(f'S {ea} {ax} {ay} {az} 0 0 0'); B.send(f'S {eb} {bx} {by} {bz} 0 0 0'); time.sleep(0.05)
        time.sleep(2.2)   # ochrona po odrodzeniu
        for i in range(4):
            A.send(f'S {ea} {ax} {ay} {az} 0 0 0'); B.send(f'S {eb} {bx} {by} {bz} 0 0 0'); time.sleep(0.05)
        A.drain(0.1)
        ox, oy, oz = ax, ay + 140, az
        tx, ty, tz = bx / 100, by / 100 + 1.0, bz / 100
        dx, dy, dz = tx - ox / 100, ty - oy / 100, tz - oz / 100
        l = math.sqrt(dx * dx + dy * dy + dz * dz)
        dirs = f'{int(dx / l * 10000)} {int(dy / l * 10000)} {int(dz / l * 10000)}'
        A.q.clear(); B.q.clear()
        A.send(f'F {ea} 1 0 {ox} {oy} {oz} 1 {dirs}')
        hm = A.wait('H', 0.8)
        if not hm:
            A.close(); B.close(); continue
        found = True
        break
    check('trafienie: strzelec dostaje H', found)
    if found:
        dm = B.wait('D', 1)
        check('trafienie: ofiara dostaje D', dm is not None, dm)
        hv = tok(hm); check('obrazenia z Glocka w tulow/nogi/glowe w sensownym zakresie', 15 <= int(hv[2]) <= 130, hm)
        check('strzelec dostaje stan amunicji', A.wait('AM', 0.5) is not None)
        A.send(f'F {ea} 1 0 {ox} {oy} {oz} 1 {dirs}'); A.drain(0.1)
        check('limit szybkostrzelnosci: natychmiastowy drugi strzal odrzucony', A.wait('H', 0.12) is None)
        # zabijamy kolege: -1 punkt
        got_kl = None
        for i in range(12):
            time.sleep(0.2)
            A.send(f'S {ea} {ax} {ay} {az} 0 0 0'); B.send(f'S {eb} {bx} {by} {bz} 0 0 0')
            A.send(f'F {ea} 1 0 {ox} {oy} {oz} 1 {dirs}')
            m = A.wait('KL', 0.15)
            if m: got_kl = m; break
        check('zabicie kolegi (ogien przyjacielski wlaczony)', got_kl is not None)
        if got_kl:
            sb_ = None
            for _ in range(40):
                m = A.wait('SB', 0.1)
                if m: sb_ = m
                if sb_ and '0,-1,0' in sb_: break
            check('punkty: zabicie kolegi daje -1', sb_ is not None and '0,-1,0' in sb_, sb_)
            sp = B.wait('SP', 4.5)
            check('odrodzenie po kilku sekundach', sp is not None)
        # nielegalny strzal: zly epoch, obca bron, promien z daleka od postaci
        A.q.clear()
        A.send(f'F 999 1 0 {ox} {oy} {oz} 1 {dirs}'); A.send(f'F {ea} 17 0 {ox} {oy} {oz} 1 {dirs}'); A.send(f'F {ea} 1 0 {ox + 5000} {oy} {oz} 1 {dirs}')
        time.sleep(0.3)
        check('nielegalne strzaly ignorowane (epoch, bron, daleki poczatek)', A.wait('H', 0.2) is None)
        A.close(); B.close()

    # ---- pojemnosc: 10 na strone, 21. odrzucony
    host, code = new_room(1, 0, name='H', side=0)
    members = [host]
    for i in range(19):
        m = conn(f'G{i}', side=0); m.send('JOIN ' + code)
        r = m.wait('JOINED')
        if r is None: break
        members.append(m)
    extra = conn('Ekstra', side=0); extra.send('JOIN ' + code)
    check('pokoj: 20 graczy mieści sie, 21. dostaje ERR full', len(members) == 20 and extra.wait('ERR', 1) is not None, len(members))
    lob = None
    host.drain(0.5)
    for m in host.q:
        if isinstance(m, str) and m.startswith('LOB '): lob = m
    if lob:
        sides = [int(p.split(',')[1]) for p in tok(lob)[6:]]
        check('podzial po 10 na strone', sides.count(0) == 10 and sides.count(1) == 10, sides)
    for m in members + [extra]: m.close()
    time.sleep(0.2)
    # ---- serwer zyje i zadnych zlych kodow w logu
    check('proces serwera dziala', srv.poll() is None)
finally:
    srv.terminate()
    out = srv.communicate(timeout=3)[0].decode(errors='replace')
    leaked = [l for l in out.splitlines() if HOSTCODE in l]
    check('kod hosta nie trafil do logu', not leaked)
    print('--- log serwera (koniec) ---'); print('\n'.join(out.splitlines()[-8:]))
print('\nBLEDY:', fails if fails else 'brak')
sys.exit(1 if fails else 0)
