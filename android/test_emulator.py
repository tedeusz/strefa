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
time.sleep(14)
swipe(200, 520, 200, 380, 2500)        # galka: do przodu
shot("6_po_ruchu")
swipe(gw * 0.6, 300, gw * 0.7, 300, 400)
swipe(gw - 175, gh - 235, gw - 175, gh - 235, 1200)   # ogien
shot("7_po_strzalach")
time.sleep(12)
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
    sys.exit("gra nie przetrwala odtworzenia okna")
if not alive:
    sys.exit("gra nie dziala na koncu testu")
if "FATAL EXCEPTION" in text or "Fatal signal" in text and PKG in text:
    sys.exit("w logu jest awaria")
print("OK")
