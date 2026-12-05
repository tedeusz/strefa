#!/usr/bin/env python3
"""Uruchamia gre na wlaczonym emulatorze, przeklikuje ja i zbiera zrzuty ekranu oraz log (uzywa adb)."""
import re, subprocess, sys, time

OUT = sys.argv[1]
PKG = "pl.tedeusz.strefa"


def adb(*args, **kw):
    return subprocess.run(["adb", *args], capture_output=True, timeout=120, **kw).stdout


def log():
    return adb("logcat", "-d", "-v", "brief").decode("utf-8", "replace")


def shot(name):
    open("%s/%s.png" % (OUT, name), "wb").write(adb("exec-out", "screencap", "-p"))


adb("shell", "settings", "put", "secure", "immersive_mode_confirmations", "confirmed")
adb("logcat", "-c")
print(adb("shell", "am", "start", "-W", "-n", PKG + "/.StrefaActivity").decode())
start = None
for _ in range(60):
    time.sleep(2)
    start = re.search(r"start: ekran (\d+)x(\d+), gra (\d+)x(\d+)", log())
    if start:
        break
if not start:
    shot("0_brak_startu")
    open(OUT + "/logcat.txt", "w").write(log())
    sys.exit("gra sie nie uruchomila")
sw, sh, gw, gh = map(int, start.groups())
k = sh / gh
# okno bywa wezsze od ekranu (wciecie na aparat): adb podaje dotyk we wspolrzednych calego ekranu
size = [int(v) for v in re.findall(rb"(\d+)x(\d+)", adb("shell", "wm", "size"))[-1]]
off = max(size) - sw
cx, cy = gw / 2, gh / 2
print("ekran", sw, sh, "gra", gw, gh, "przesuniecie", off)


def tap(x, y, wait=4):
    adb("shell", "input", "tap", str(int(x * k) + off), str(int(y * k)))
    time.sleep(wait)


def swipe(x0, y0, x1, y1, ms):
    adb("shell", "input", "swipe", *(str(int(v)) for v in (x0 * k + off, y0 * k, x1 * k + off, y1 * k, ms)))


time.sleep(20)                         # swiezo uruchomiony system potrafi jeszcze przestawiac motyw
failed = False
shot("1_menu")
tap(cx, cy + 231)                      # GRAJ
shot("2_postacie")
tap(gw * 0.85, 36)                     # DALEJ
shot("3_mapa")
tap(gw * 0.85, 36, 6)                  # GRAJ
shot("4_start")
tap(91, 274)                           # SKLEP
shot("5_sklep")
tap(cx - 440 + 110, cy + 240 - 24)     # ZAMKNIJ


def state():
    time.sleep(11)                     # gra zapisuje stan co 5 s
    found = re.findall(r"gra: faza (\d+), pozycja ([\d.-]+) ([\d.-]+), kierunek ([\d.-]+), naboje (\d+)", log())
    f = found[-1]
    return int(f[0]), float(f[1]), float(f[2]), float(f[3]), int(f[4])


for _ in range(40):                    # emulator jest wolny, wiec czas w grze plynie wolniej
    before = state()
    if before[0] == 1:
        break
print("przed ruchem", before)
swipe(200, 520, 200, 380, 5000)        # galka: do przodu
moved = state()
print("po ruchu", moved)
if abs(moved[1] - before[1]) + abs(moved[2] - before[2]) < 0.3:
    print("UWAGA: galka nie ruszyla postaci")
    failed = True
shot("6_po_ruchu")
swipe(gw * 0.6, 300, gw * 0.7, 300, 600)             # celowanie
turned = state()
print("po obrocie", turned)
if abs(turned[3] - moved[3]) < 0.1:
    print("UWAGA: przeciaganie nie obraca widoku")
    failed = True
swipe(gw - 175, gh - 235, gw - 175, gh - 235, 3000)  # ogien
fired = state()
print("po strzale", fired)
if fired[4] >= turned[4]:
    print("UWAGA: przycisk ognia nie strzela")
    failed = True
shot("7_po_strzalach")
adb("shell", "input", "keyevent", "KEYCODE_VOLUME_UP")        # glosniej = lewy przycisk myszy
louder = state()
print("po przycisku glosnosci", louder)
if louder[4] >= fired[4]:
    print("UWAGA: przycisk glosniej nie strzela")
    failed = True
adb("shell", "input", "keyevent", "KEYCODE_VOLUME_DOWN")
time.sleep(3)
if "glosnosc 0: 1" not in log() or "glosnosc 1: 1" not in log():
    print("UWAGA: gra nie przejela przyciskow glosnosci")
    failed = True
shot("8_pozniej")
tap(gw - 44, 36)                       # pauza
shot("9_pauza")
adb("shell", "input", "keyevent", "KEYCODE_HOME")
time.sleep(3)
adb("shell", "am", "start", "-W", "-n", PKG + "/.StrefaActivity")
time.sleep(6)
shot("10_po_powrocie")
# system niszczy i odtwarza okno (tu: zmiana rozmiaru czcionki) - gra ma przetrwac
adb("shell", "settings", "put", "system", "font_scale", "1.15")
time.sleep(10)
shot("11_po_odtworzeniu")
if "okno zniszczone" not in log() or "wznowienie okna" not in log().split("okno zniszczone")[-1]:
    print("UWAGA: okno nie zostalo odtworzone")
    failed = True
alive = adb("shell", "pidof", PKG).strip()
text = log()
open(OUT + "/logcat.txt", "w").write("\n".join(l for l in text.splitlines() if re.search(r"Strefa|AndroidRuntime|DEBUG|FATAL|libc|strefa|ANR", l)))
errors = [l for l in text.splitlines() if "BLAD GL" in l]
print("bledy GL: %d" % len(errors))
for l in errors[:20]:
    print(l)
if errors:
    sys.exit("sa bledy OpenGL")
if failed:
    sys.exit("test nie przeszedl (patrz UWAGA wyzej)")
if not alive:
    sys.exit("gra nie dziala na koncu testu")
if "FATAL EXCEPTION" in text or "Fatal signal" in text and PKG in text:
    sys.exit("w logu jest awaria")
print("OK")
