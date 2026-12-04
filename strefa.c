/* STREFA - prosta strzelanka FPS dla Windows (Win32 + OpenGL 1.1, bez zewnetrznych bibliotek).
 * Wersja 1.3. Pliki: strefa.c, postacie.h, bron.h, arsenal.h, walka.h, mapy.h, swiat.h
 * Kompilacja (MinGW-w64):
 *   x86_64-w64-mingw32-gcc -O2 -municode -mwindows -static strefa.c -o Strefa.exe -lopengl32 -lgdi32 -lwinmm -luser32
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <GL/gl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define PI 3.14159265f
#define MW 24
#define MH 24
#define CELL 2.0f
#define WALL_H 3.6f
#define MAX_BOX (MW*MH)
#define MAX_BOTS 12
#define EYE_STAND 1.65f
#define EYE_CROUCH 1.05f
#define RADIUS 0.35f
#define BUY_TIME 90.0f      /* tyle sekund od startu rundy mozna kupowac */
#define FREEZE_TIME 5.0f    /* na starcie rundy nikt sie nie rusza i nie strzela */
#define START_MONEY 800
#define WIN_MONEY 3250
#define MAX_MONEY 16000
#define MAX_NADES 8
#define MAX_CLOUDS 4
#define SMOKE_TIME 15.0f

#include "mapy.h"
static int curMap;

typedef struct { float x, y, z; } V3;
typedef struct { V3 mn, mx; int tex; } Box;
typedef struct {
    V3 pos;
    float yaw, hp, react, cool, think, dead, walk, flash;
    float armor, blind;      /* kamizelka; czas oslepienia */
    int helmet;
    int alive, sees, ch;     /* ch: numer postaci */
    float tx, tz;      /* cel marszu */
    float lx, lz;      /* ostatnio widziana pozycja gracza */
    int hunting;
} Bot;
typedef struct { V3 a, b; float life; } Tracer;
typedef struct { V3 p, v; float life; float r, g, bl; } Particle;
typedef struct { V3 p, v; float fuse, spin; int type, live; } Nade;     /* granat w locie */
typedef struct { V3 p; float t; } Cloud;                                 /* chmura dymu */

static Box boxes[MAX_BOX];
static int nbox;
static Bot bots[MAX_BOTS];
static int nbots;
static Tracer tracers[64];
static Particle parts[256];

static V3 ppos;
static float pvy, yaw, pitch, php, eye = EYE_STAND, recoil, shootCool, reloadT, dmgFlash, hitMark, bobT, stepT, msgT;
static int onGround, kills, headshots, roundNo, difficulty = 1;
static float hitFromYaw;
static wchar_t msg[128];

enum { ST_MENU, ST_PLAY, ST_PAUSE, ST_DEAD, ST_CLEAR, ST_SELECT, ST_MAP };
static int playerChar = 4, mouseX, mouseY, mouseDownR, mousePressedR;
static float deployT, swingT;        /* wyciaganie broni; czas do trafienia nozem */
static int swingHeavy;
static int state = ST_MENU;

static HWND hwnd;
static HDC hdc;
static int winW = 1280, winH = 720, running = 1, focused = 1, fullscreen = 0;
static int keys[256], pressed[256], mouseDown, mousePressed, mouseDX, mouseDY, wheel;
static float sens = 0.0022f;

static GLuint fontSmall, fontBig, fontTiny;

/* ---------------------------------------------------------------- matematyka */
static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static float frand(void) { return (float)rand() / (float)RAND_MAX; }
static V3 v3(float x, float y, float z) { V3 v = { x, y, z }; return v; }
static V3 add(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static V3 sub(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static V3 mul(V3 a, float s) { return v3(a.x * s, a.y * s, a.z * s); }
static float len(V3 a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
static V3 norm(V3 a) { float l = len(a); return l > 1e-6f ? mul(a, 1.0f / l) : a; }
static V3 dirFrom(float y, float p) { return v3(sinf(y) * cosf(p), sinf(p), -cosf(y) * cosf(p)); }

#include "postacie.h"
#include "bron.h"
static Knife knife;
#include "arsenal.h"

static int weapon = W_GLOCK, lastWeapon = W_KNIFE, mag[W_COUNT], res[W_COUNT];
static int money, helmet, priW = -1, secW = W_GLOCK, nade[3];
static int buyMenu, buySide, bought[16], nBought, lastBought[16], nLastBought, zoom, rezoom;
static float armor, roundT, freezeT, flashT, whiteT, popT, hitT, throwT, boomT;
static wchar_t popText[64], hitText[64];
static Nade flying[MAX_NADES];
static Cloud clouds[MAX_CLOUDS];
static V3 boomPos;

/* ---------------------------------------------------------------- dzwiek (wlasny mikser) */
#define RATE 22050
#define NBUF 4
#define BUFS 512
#define NVOICE 24
enum { S_RIFLE, S_PISTOL, S_ENEMY, S_HIT, S_HURT, S_RELOAD, S_STEP, S_KILL, S_EMPTY, S_SLASH, S_CLICK,
       S_SHOTGUN, S_SNIPER, S_SMG, S_BOOM, S_BANG, S_SMOKE, S_BUY, S_COUNT };
static short *snd[S_COUNT];
static int sndLen[S_COUNT];
static struct { int id, pos; float vol; } voice[NVOICE];
static HWAVEOUT wo;
static WAVEHDR hdr[NBUF];
static short wbuf[NBUF][BUFS];
static int audioOk = 0;

static void makeSound(int id, float secs, float noise, float tone, float f0, float f1, float decay)
{
    int n = (int)(secs * RATE), i;
    float ph = 0, lp = 0;
    snd[id] = (short *)malloc(n * sizeof(short));
    sndLen[id] = n;
    for (i = 0; i < n; i++) {
        float t = (float)i / n;
        float f = f0 + (f1 - f0) * t;
        float env = expf(-decay * t);
        ph += 2 * PI * f / RATE;
        lp += ((frand() * 2 - 1) - lp) * 0.45f;
        snd[id][i] = (short)(clampf((lp * noise + sinf(ph) * tone) * env, -1, 1) * 22000);
    }
}

static void initAudio(void)
{
    WAVEFORMATEX wf = { WAVE_FORMAT_PCM, 1, RATE, RATE * 2, 2, 16, 0 };
    int i;
    makeSound(S_RIFLE, 0.20f, 1.3f, 0.5f, 160, 50, 6);
    makeSound(S_PISTOL, 0.18f, 1.0f, 0.5f, 320, 90, 7);
    makeSound(S_ENEMY, 0.22f, 0.9f, 0.4f, 120, 40, 6);
    makeSound(S_HIT, 0.06f, 0.1f, 0.7f, 1400, 1100, 3);
    makeSound(S_HURT, 0.20f, 0.3f, 0.8f, 180, 70, 4);
    makeSound(S_RELOAD, 0.09f, 0.8f, 0.2f, 700, 500, 5);
    makeSound(S_STEP, 0.07f, 0.5f, 0.2f, 90, 60, 6);
    makeSound(S_KILL, 0.18f, 0.0f, 0.7f, 600, 1200, 3);
    makeSound(S_EMPTY, 0.04f, 0.4f, 0.4f, 900, 900, 4);
    makeSound(S_SLASH, 0.16f, 0.9f, 0.1f, 500, 900, 4);
    makeSound(S_CLICK, 0.035f, 0.5f, 0.6f, 2600, 1900, 5);
    makeSound(S_SHOTGUN, 0.32f, 1.5f, 0.5f, 110, 35, 5);
    makeSound(S_SNIPER, 0.48f, 1.4f, 0.7f, 120, 30, 4.5f);
    makeSound(S_SMG, 0.12f, 1.1f, 0.3f, 300, 110, 8);
    makeSound(S_BOOM, 0.85f, 1.6f, 0.9f, 75, 25, 4);
    makeSound(S_BANG, 0.55f, 0.8f, 0.8f, 2300, 1700, 5);
    makeSound(S_SMOKE, 0.75f, 0.7f, 0.0f, 100, 100, 3);
    makeSound(S_BUY, 0.12f, 0.1f, 0.6f, 900, 1900, 4);
    for (i = 0; i < NVOICE; i++) voice[i].id = -1;
    if (waveOutOpen(&wo, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return;
    for (i = 0; i < NBUF; i++) {
        hdr[i].lpData = (LPSTR)wbuf[i];
        hdr[i].dwBufferLength = BUFS * sizeof(short);
        waveOutPrepareHeader(wo, &hdr[i], sizeof(WAVEHDR));
        hdr[i].dwFlags |= WHDR_DONE;
    }
    audioOk = 1;
}

static void play(int id, float vol)
{
    int i, best = 0;
    for (i = 0; i < NVOICE; i++) {
        if (voice[i].id < 0) { best = i; break; }
        if (voice[i].pos > voice[best].pos) best = i;
    }
    voice[best].id = id;
    voice[best].pos = 0;
    voice[best].vol = vol;
}

static void pumpAudio(void)
{
    int b, i, v;
    if (!audioOk) return;
    for (b = 0; b < NBUF; b++) {
        if (!(hdr[b].dwFlags & WHDR_DONE)) continue;
        for (i = 0; i < BUFS; i++) {
            float s = 0;
            for (v = 0; v < NVOICE; v++) {
                if (voice[v].id < 0) continue;
                s += snd[voice[v].id][voice[v].pos++] * voice[v].vol;
                if (voice[v].pos >= sndLen[voice[v].id]) voice[v].id = -1;
            }
            wbuf[b][i] = (short)clampf(s * 0.6f, -32000, 32000);
        }
        hdr[b].dwFlags &= ~WHDR_DONE;
        waveOutWrite(wo, &hdr[b], sizeof(WAVEHDR));
    }
}

/* ---------------------------------------------------------------- mapa i kolizje */
static char cellAt(int cx, int cz)
{
    if (cx < 0 || cz < 0 || cx >= MW || cz >= MH) return '#';
    return MAPS[curMap].row[cz][cx];
}
static int walkable(int cx, int cz) { char c = cellAt(cx, cz); return c == '.' || c == ',' || c == 'S'; }
static int isProp(char c) { return (c >= 'A' && c <= 'E') || (c >= 'a' && c <= 'e'); }
/* wymiary pola zajmowanego przez przedmiot (metry); mala litera = obrocony */
static void slotSize(const Slot *s, char c, float *w, float *d)
{
    int turned = c >= 'a';
    *w = (turned ? s->d : s->w) * CELL;
    *d = (turned ? s->w : s->d) * CELL;
}

static void buildMap(void)
{
    const MapDef *m = &MAPS[curMap];
    int x, z;
    nbox = 0;
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            char c = cellAt(x, z);
            Box *b;
            if (c == '#') {
                float h = m->wallH;
                if ((x == 0 || z == 0 || x == MW - 1 || z == MH - 1) && h < 5.0f) h = 5.0f;   /* nie da sie wyskoczyc z mapy */
                b = &boxes[nbox++];
                b->mn = v3(x * CELL, 0, z * CELL);
                b->mx = v3((x + 1) * CELL, h, (z + 1) * CELL);
                b->tex = 0;
            } else if (isProp(c)) {
                const Slot *s = &m->slot[(c | 32) - 'a'];
                const PropDef *p = &PROPDEF[s->type];
                float w, d, inx = p->inset, inz = p->inset;
                slotSize(s, c, &w, &d);
                b = &boxes[nbox++];
                b->mn = v3(x * CELL + inx, 0, z * CELL + inz);
                b->mx = v3(x * CELL + w - inx, p->h, z * CELL + d - inz);
                b->tex = 1;
            }
        }
}

static int overlaps(V3 p, float h)
{
    int i;
    for (i = 0; i < nbox; i++) {
        Box *b = &boxes[i];
        if (p.x + RADIUS > b->mn.x && p.x - RADIUS < b->mx.x &&
            p.z + RADIUS > b->mn.z && p.z - RADIUS < b->mx.z &&
            p.y + h > b->mn.y && p.y < b->mx.y - 0.00001f) return 1;
    }
    return 0;
}

static float rayBox(V3 o, V3 d, V3 mn, V3 mx)
{
    float t0 = 0, t1 = 1e9f;
    float oo[3] = { o.x, o.y, o.z }, dd[3] = { d.x, d.y, d.z };
    float a[3] = { mn.x, mn.y, mn.z }, b[3] = { mx.x, mx.y, mx.z };
    int i;
    for (i = 0; i < 3; i++) {
        if (fabsf(dd[i]) < 1e-8f) {
            if (oo[i] < a[i] || oo[i] > b[i]) return -1;
        } else {
            float u = (a[i] - oo[i]) / dd[i], w = (b[i] - oo[i]) / dd[i];
            if (u > w) { float t = u; u = w; w = t; }
            if (u > t0) t0 = u;
            if (w < t1) t1 = w;
            if (t0 > t1) return -1;
        }
    }
    return t0;
}

static float rayWorld(V3 o, V3 d, float maxd)
{
    int i;
    float best = maxd;
    for (i = 0; i < nbox; i++) {
        float t = rayBox(o, d, boxes[i].mn, boxes[i].mx);
        if (t >= 0 && t < best) best = t;
    }
    if (d.y < -1e-6f) {
        float t = -o.y / d.y;
        if (t >= 0 && t < best) best = t;
    }
    return best;
}

static int visible(V3 a, V3 b)
{
    V3 d = sub(b, a);
    float l = len(d);
    return rayWorld(a, norm(d), l) >= l - 0.01f;
}

/* BFS po siatce: zwraca nastepne pole na drodze z (sx,sz) do (gx,gz) */
static int pathNext(int sx, int sz, int gx, int gz, int *nx, int *nz)
{
    static int prev[MW * MH], q[MW * MH];
    static const int dx[4] = { 1, -1, 0, 0 }, dz[4] = { 0, 0, 1, -1 };
    int head = 0, tail = 0, i, s = sz * MW + sx, g = gz * MW + gx, c;
    if (s == g) { *nx = gx; *nz = gz; return 1; }
    for (i = 0; i < MW * MH; i++) prev[i] = -1;
    prev[s] = s;
    q[tail++] = s;
    while (head < tail) {
        c = q[head++];
        if (c == g) break;
        for (i = 0; i < 4; i++) {
            int x = c % MW + dx[i], z = c / MW + dz[i];
            if (!walkable(x, z) || prev[z * MW + x] >= 0) continue;
            prev[z * MW + x] = c;
            q[tail++] = z * MW + x;
        }
    }
    if (prev[g] < 0) return 0;
    c = g;
    while (prev[c] != s) c = prev[c];
    *nx = c % MW;
    *nz = c / MW;
    return 1;
}

/* ---------------------------------------------------------------- rozgrywka */
static void say(const wchar_t *s) { wcsncpy(msg, s, 127); msgT = 2.5f; }

static void randomCell(float *x, float *z)
{
    int cx, cz;
    do { cx = rand() % MW; cz = rand() % MH; } while (!walkable(cx, cz));
    *x = (cx + 0.5f) * CELL;
    *z = (cz + 0.5f) * CELL;
}

/* talia postaci: bez powtorek w rundzie i bez powrotow, dopoki nie wyjda wszystkie */
static int deck[NCHAR], deckN;
static int dealCharacter(const int *used)
{
    int i, c;
    for (;;) {
        if (deckN == 0) {
            for (i = 0; i < NCHAR; i++)
                if (i != playerChar && !used[i]) deck[deckN++] = i;
            for (i = deckN - 1; i > 0; i--) { int j = rand() % (i + 1), t = deck[i]; deck[i] = deck[j]; deck[j] = t; }
        }
        c = deck[--deckN];
        if (!used[c] && c != playerChar) return c;
    }
}

static void startRound(void)
{
    int i, tries, used[NCHAR] = { 0 };
    wchar_t t[64];
    {
        int x, z;
        for (z = 0; z < MH; z++)
            for (x = 0; x < MW; x++)
                if (cellAt(x, z) == 'S') ppos = v3((x + 0.5f) * CELL, 0, (z + 0.5f) * CELL);
    }
    yaw = atan2f(MW * CELL / 2 - ppos.x, -(MH * CELL / 2 - ppos.z)) * 0.5f; pitch = 0; pvy = 0; php = 100;
    recoil = shootCool = reloadT = dmgFlash = hitMark = 0;
    flashT = whiteT = popT = hitT = throwT = boomT = roundT = 0;
    freezeT = FREEZE_TIME;
    buyMenu = BM_CLOSED; zoom = rezoom = 0;
    memset(flying, 0, sizeof(flying));
    memset(clouds, 0, sizeof(clouds));
    memcpy(lastBought, bought, sizeof(bought)); nLastBought = nBought; nBought = 0;
    weapon = priW >= 0 ? priW : secW;          /* bron i amunicja zostaja z poprzedniej rundy */
    lastWeapon = priW >= 0 ? secW : W_KNIFE;
    deployT = 0.3f; swingT = 0;
    knifeReset(&knife);
    memset(tracers, 0, sizeof(tracers));
    memset(parts, 0, sizeof(parts));
    nbots = 3 + roundNo;
    if (nbots > MAX_BOTS) nbots = MAX_BOTS;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        memset(b, 0, sizeof(*b));
        {
            V3 best = v3(0, 0, 0);
            float bestScore = -1;
            for (tries = 0; tries < 300; tries++) {
                float x, z, score;
                V3 p;
                randomCell(&x, &z);
                p = v3(x, 0, z);
                score = len(sub(p, ppos));
                if (score > 30) score = 30 + frand() * 4;
                if (!visible(add(ppos, v3(0, 1.6f, 0)), add(p, v3(0, 1.5f, 0)))) score += 20;
                if (score > bestScore) { bestScore = score; best = p; }
                if (score > 38) break;
            }
            b->pos = best;
        }
        b->hp = 100;
        b->armor = roundNo >= 3 ? 100.0f : 0.0f;
        b->helmet = roundNo >= 5;
        b->alive = 1;
        b->ch = dealCharacter(used);
        used[b->ch] = 1;
        b->yaw = frand() * 2 * PI;
        randomCell(&b->tx, &b->tz);
    }
    swprintf(t, 64, L"Runda %d - przeciwnicy: %d%ls", roundNo, nbots,
             roundNo >= 5 ? L" (kamizelki i hełmy)" : roundNo >= 3 ? L" (kamizelki)" : L"");
    say(t);
    state = ST_PLAY;
}

static void newGame(void)
{
    roundNo = 1; kills = 0; headshots = 0; deckN = 0;
    money = START_MONEY; armor = 0; helmet = 0;
    priW = -1; secW = W_GLOCK;
    memset(nade, 0, sizeof(nade));
    memset(mag, 0, sizeof(mag));
    memset(res, 0, sizeof(res));
    mag[W_GLOCK] = WEAP[W_GLOCK].mag; res[W_GLOCK] = WEAP[W_GLOCK].reserve;
    nBought = nLastBought = 0;
    startRound();
}

static void spawnParts(V3 p, float r, float g, float b, int n)
{
    int i, k = 0;
    for (i = 0; i < 256 && k < n; i++) {
        if (parts[i].life > 0) continue;
        parts[i].p = p;
        parts[i].v = v3(frand() * 4 - 2, frand() * 3, frand() * 4 - 2);
        parts[i].life = 0.25f + frand() * 0.25f;
        parts[i].r = r; parts[i].g = g; parts[i].bl = b;
        k++;
    }
}

static void addTracer(V3 a, V3 b)
{
    int i;
    for (i = 0; i < 64; i++)
        if (tracers[i].life <= 0) { tracers[i].a = a; tracers[i].b = b; tracers[i].life = 0.06f; return; }
}

static void alertBots(void)
{
    int i;
    for (i = 0; i < nbots; i++)
        if (bots[i].alive && len(sub(bots[i].pos, ppos)) < 22) { bots[i].hunting = 1; bots[i].lx = ppos.x; bots[i].lz = ppos.z; }
}

static void startReload(void)
{
    if (!isGun(weapon) || reloadT > 0 || mag[weapon] >= WEAP[weapon].mag || res[weapon] <= 0) return;
    reloadT = WEAP[weapon].reload;
    zoom = rezoom = 0;
    play(S_RELOAD, 0.7f);
}

static void addMoney(int n)
{
    money += n;
    if (money > MAX_MONEY) money = MAX_MONEY;
    if (money < 0) money = 0;
}

/* obrazenia dla zdrowia po przejsciu przez pancerz bota (pancerz sie zuzywa) */
static float throughArmor(Bot *b, int w, float raw, int group)
{
    float d = raw;
    if (armorCovers(group, b->armor, b->helmet)) {
        d = raw * WEAP[w].pen;
        b->armor = clampf(b->armor - (raw - d) * 0.5f, 0, 100);
    }
    return floorf(d + 0.001f);
}

static void damageBot(int hit, float dmg, int group, V3 at, int w)
{
    Bot *b = &bots[hit];
    wchar_t t[96];
    int i, alive = 0, head = group == HG_HEAD;
    swprintf(hitText, 64, L"-%d  %ls%ls", (int)dmg, HG_NAME[group], armorCovers(group, b->armor, b->helmet) ? L" (pancerz)" : L"");
    hitT = 1.4f;
    b->hp -= dmg;
    b->hunting = 1; b->lx = ppos.x; b->lz = ppos.z;
    spawnParts(at, 0.8f, 0.1f, 0.1f, 8);
    hitMark = 0.15f;
    play(S_HIT, 0.5f);
    if (b->hp > 0) return;
    b->alive = 0;
    b->dead = 0.001f;
    kills++;
    if (head) headshots++;
    swprintf(t, 96, head ? L"Strzał w głowę: %ls" : L"Wyeliminowano: %ls", CHARS[b->ch].name);
    say(t);
    play(S_KILL, 0.5f);
    addMoney(WEAP[w].award);
    swprintf(popText, 64, L"+%d $", WEAP[w].award);
    popT = 1.6f;
    for (i = 0; i < nbots; i++) alive += bots[i].alive;
    if (!alive) { state = ST_CLEAR; say(L""); buyMenu = BM_CLOSED; zoom = rezoom = 0; addMoney(WIN_MONEY); }
}

#include "walka.h"

static void knifeAttack(int heavy)
{
    if (shootCool > 0) return;
    knifeReset(&knife);
    knifeStart(&knife, heavy ? KN_STAB : KN_SLASH);
    swingHeavy = heavy;
    swingT = heavy ? 0.30f : 0.12f;
    shootCool = heavy ? 1.0f : 0.45f;
    play(S_SLASH, 0.6f);
}

static void knifeStrike(void)
{
    float range = swingHeavy ? 1.9f : 2.2f;
    V3 o = add(ppos, v3(0, eye, 0));
    int i;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        float dx = b->pos.x - ppos.x, dz = b->pos.z - ppos.z, d = sqrtf(dx * dx + dz * dz), ang, back, raw;
        if (!b->alive || d > range || fabsf(b->pos.y - ppos.y) > 1.2f) continue;
        ang = atan2f(dx, -dz) - yaw;
        while (ang > PI) ang -= 2 * PI;
        while (ang < -PI) ang += 2 * PI;
        if (fabsf(ang) > 0.7f || !visible(o, add(b->pos, v3(0, 1.2f, 0)))) continue;
        back = d > 0.01f ? (sinf(b->yaw) * dx - cosf(b->yaw) * dz) / d : 0;     /* >0: bot stoi tylem */
        raw = swingHeavy ? (back > 0.4f ? 180.0f : 65.0f) : (back > 0.4f ? 90.0f : WEAP[W_KNIFE].dmg);
        damageBot(i, throughArmor(b, W_KNIFE, raw, HG_CHEST), HG_CHEST, add(b->pos, v3(0, 1.25f, 0)), W_KNIFE);
        return;
    }
    if (rayWorld(o, dirFrom(yaw, pitch), range) < range) {
        spawnParts(add(o, mul(dirFrom(yaw, pitch), rayWorld(o, dirFrom(yaw, pitch), range) - 0.05f)), 0.9f, 0.8f, 0.55f, 4);
        play(S_CLICK, 0.4f);
    }
}

static void fireSound(void)
{
    int kind = WEAP[weapon].kind;
    if (kind == K_SHOTGUN) play(S_SHOTGUN, 0.9f);
    else if (kind == K_SNIPER) play(S_SNIPER, 0.9f);
    else if (kind == K_SMG) play(S_SMG, weapon == W_TMP ? 0.4f : 0.75f);
    else if (kind == K_PISTOL) play(weapon == W_DEAGLE ? S_RIFLE : S_PISTOL, weapon == W_USP ? 0.5f : 0.8f);
    else play(S_RIFLE, 0.8f);
}

static void fire(int moving)
{
    const WeaponDef *w = &WEAP[weapon];
    V3 o = add(ppos, v3(0, eye, 0)), right = v3(cosf(yaw), 0, sinf(yaw)), at[MAX_BOTS];
    float spread, total[MAX_BOTS] = { 0 };
    int i, k, where[MAX_BOTS], scoped = zoom && w->kind == K_SNIPER;

    if (reloadT > 0) {                       /* strzelbe mozna przerwac w trakcie ladowania */
        if (w->kind == K_SHOTGUN && mag[weapon] > 0) reloadT = 0;
        else return;
    }
    if (shootCool > 0) return;
    if (mag[weapon] <= 0) {
        shootCool = 0.25f;
        play(S_EMPTY, 0.8f);
        startReload();
        return;
    }
    mag[weapon]--;
    shootCool = (shootCool > -0.02f ? shootCool : 0) + 60.0f / w->rpm;
    spread = (scoped ? 0.0008f : w->spread) + (w->kind == K_SHOTGUN ? 0 : recoil * 0.12f);
    if (moving) spread += w->moveSpread;
    if (!onGround) spread += 0.07f;
    if (eye < 1.3f) spread *= w->kind == K_SHOTGUN ? 0.85f : 0.6f;
    for (i = 0; i < MAX_BOTS; i++) where[i] = -1;

    for (k = 0; k < w->pellets; k++) {
        V3 d = norm(add(dirFrom(yaw, pitch), v3((frand() - 0.5f) * 2 * spread, (frand() - 0.5f) * 2 * spread, (frand() - 0.5f) * 2 * spread))), end;
        float best = rayWorld(o, d, 100), t;
        int hit = -1, group = HG_CHEST;
        for (i = 0; i < nbots; i++) {
            Bot *b = &bots[i];
            if (!b->alive) continue;
            t = rayBox(o, d, v3(b->pos.x - 0.19f, 1.46f, b->pos.z - 0.19f), v3(b->pos.x + 0.19f, 1.86f, b->pos.z + 0.19f));
            if (t >= 0 && t < best) { best = t; hit = i; group = HG_HEAD; }
            t = rayBox(o, d, v3(b->pos.x - 0.34f, 0, b->pos.z - 0.34f), v3(b->pos.x + 0.34f, 1.46f, b->pos.z + 0.34f));
            if (t >= 0 && t < best) {
                float y = o.y + d.y * t - b->pos.y;
                best = t; hit = i; group = y < 0.86f ? HG_LEGS : y < 1.10f ? HG_STOMACH : HG_CHEST;
            }
        }
        end = add(o, mul(d, best));
        if (k < 4) addTracer(add(add(o, mul(d, 0.8f)), add(mul(right, 0.15f), v3(0, -0.12f, 0))), end);
        if (hit >= 0) {
            float raw = w->dmg * powf(w->range, best / 9.525f) * HG_MULT[group];
            total[hit] += throughArmor(&bots[hit], weapon, raw, group);
            if (where[hit] < 0 || group == HG_HEAD) { where[hit] = group; at[hit] = end; }
        } else if (best < 99) spawnParts(sub(end, mul(d, 0.05f)), 0.85f, 0.75f, 0.5f, w->pellets > 1 ? 2 : 5);
    }
    fireSound();
    flashT = 0.05f;
    recoil = clampf(recoil + w->kick, 0, 0.35f);
    pitch = clampf(pitch + w->climb, -1.5f, 1.5f);
    alertBots();
    if (zoom && (weapon == W_AWP || weapon == W_SCOUT)) { rezoom = zoom; zoom = 0; }     /* przeladowanie zamka */

    for (i = 0; i < nbots; i++)
        if (where[i] >= 0 && total[i] >= 1 && bots[i].alive) damageBot(i, total[i], where[i], at[i], weapon);
}

/* bot nie schodzi z pol, po ktorych umie wyznaczyc trase (inaczej klinowal sie przy przedmiotach) */
static int botMayStand(const Bot *b, V3 p)
{
    if (overlaps(p, 1.8f)) return 0;
    return walkable((int)(p.x / CELL), (int)(p.z / CELL)) || !walkable((int)(b->pos.x / CELL), (int)(b->pos.z / CELL));
}

static void moveBot(Bot *b, float dx, float dz)
{
    V3 p = b->pos;
    p.x += dx;
    if (botMayStand(b, p)) b->pos.x = p.x;
    p = b->pos;
    p.z += dz;
    if (botMayStand(b, p)) b->pos.z = p.z;
}

static void updateBots(float dt)
{
    static const float reactT[3] = { 0.85f, 0.50f, 0.28f };
    static const float fireT[3] = { 0.80f, 0.50f, 0.32f };
    static const float acc[3] = { 0.40f, 0.60f, 0.78f };
    static const float dmg[3] = { 7, 10, 14 };
    int i, j;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        V3 from, to;
        float dist, want, speed = 2.4f;
        int moving = 0;
        if (b->flash > 0) b->flash -= dt;
        if (!b->alive) { if (b->dead < 1) b->dead += dt * 3; continue; }
        if (freezeT > 0) continue;
        if (b->blind > 0) { b->blind -= dt; b->sees = 0; b->react = 0; continue; }     /* oslepiony stoi */
        from = add(b->pos, v3(0, 1.6f, 0));
        to = add(ppos, v3(0, eye - 0.1f, 0));
        dist = len(sub(to, from));
        want = atan2f(ppos.x - b->pos.x, -(ppos.z - b->pos.z));
        b->sees = 0;
        if (dist < 40 && visible(from, to) && !smoked(from, to)) {
            float diff = want - b->yaw;
            while (diff > PI) diff -= 2 * PI;
            while (diff < -PI) diff += 2 * PI;
            if (b->hunting || fabsf(diff) < 1.2f || dist < 5) b->sees = 1;
        }
        if (b->sees) {
            b->hunting = 1;
            b->lx = ppos.x; b->lz = ppos.z;
            b->yaw = want;
            b->react += dt;
            if (b->cool > 0) b->cool -= dt;
            if (b->react > reactT[difficulty] && b->cool <= 0) {
                float chance = acc[difficulty] * clampf(1.2f - dist / 35.0f, 0.15f, 1.0f);
                V3 muzzle = add(b->pos, v3(sinf(b->yaw) * 0.95f + cosf(b->yaw) * 0.16f, 1.25f, -cosf(b->yaw) * 0.95f + sinf(b->yaw) * 0.16f));
                V3 aim = to;
                if (eye < 1.3f) chance *= 0.7f;
                b->cool = fireT[difficulty] * (0.7f + frand() * 0.6f);
                b->flash = 0.07f;
                play(S_ENEMY, clampf(8.0f / dist, 0.15f, 0.8f));
                if (frand() < chance) {
                    float hurt = dmg[difficulty] * (0.8f + frand() * 0.4f);
                    if (armor > 0) {              /* kamizelka gracza */
                        float through = hurt * 0.775f;
                        armor = clampf(armor - (hurt - through) * 0.5f, 0, 100);
                        hurt = through;
                    }
                    php -= hurt;
                    dmgFlash = 0.4f;
                    hitFromYaw = atan2f(b->pos.x - ppos.x, -(b->pos.z - ppos.z));
                    play(S_HURT, 0.7f);
                    aim.y -= 0.35f;
                } else {
                    aim = add(aim, v3(frand() - 0.5f, frand() * 0.6f - 0.2f, frand() - 0.5f));
                }
                addTracer(muzzle, aim);
                if (php <= 0) { php = 0; state = ST_DEAD; buyMenu = BM_CLOSED; zoom = rezoom = 0; }
            }
            /* ruch w bok podczas walki */
            b->think -= dt;
            if (b->think <= 0) { b->think = 0.5f + frand(); b->tx = (float)(rand() % 3 - 1); }
            if (b->tx > 1.5f || b->tx < -1.5f) b->tx = 0;
            moveBot(b, cosf(b->yaw) * b->tx * 1.4f * dt, sinf(b->yaw) * b->tx * 1.4f * dt);
            moving = b->tx != 0;
        } else {
            int sx = (int)(b->pos.x / CELL), sz = (int)(b->pos.z / CELL), gx, gz, nx, nz;
            float goalx, goalz, px, pz, dx, dz, d;
            b->react = 0;
            if (b->hunting) { goalx = b->lx; goalz = b->lz; speed = 3.2f; }
            else {
                /* po walce w polu tx moze zostac kierunek uniku */
                if (fabsf(b->tx) <= 1.5f) randomCell(&b->tx, &b->tz);
                goalx = b->tx; goalz = b->tz;
            }
            gx = (int)(goalx / CELL); gz = (int)(goalz / CELL);
            if (!walkable(gx, gz)) {      /* gracz stoi na skrzyni: idz na sasiednie pole */
                for (j = 0; j < 4; j++) {
                    int ox = gx + (j == 0) - (j == 1), oz = gz + (j == 2) - (j == 3);
                    if (walkable(ox, oz)) { gx = ox; gz = oz; break; }
                }
            }
            dx = goalx - b->pos.x; dz = goalz - b->pos.z;
            if ((sx == gx && sz == gz) || !walkable(gx, gz) || !pathNext(sx, sz, gx, gz, &nx, &nz)) {
                b->hunting = 0;
                randomCell(&b->tx, &b->tz);
                continue;
            }
            px = (nx + 0.5f) * CELL; pz = (nz + 0.5f) * CELL;
            dx = px - b->pos.x; dz = pz - b->pos.z;
            d = sqrtf(dx * dx + dz * dz);
            if (d > 0.01f) {
                b->yaw = atan2f(dx, -dz);
                moveBot(b, dx / d * speed * dt, dz / d * speed * dt);
                moving = 1;
            }
        }
        if (moving) b->walk += dt * speed * 3;
        for (j = 0; j < nbots; j++) {      /* boty nie wchodza w siebie */
            float dx, dz, d;
            if (j == i || !bots[j].alive) continue;
            dx = b->pos.x - bots[j].pos.x; dz = b->pos.z - bots[j].pos.z;
            d = sqrtf(dx * dx + dz * dz);
            if (d > 0.01f && d < 0.8f) moveBot(b, dx / d * dt, dz / d * dt);
        }
    }
}

static void updateEffects(float dt)
{
    int i;
    for (i = 0; i < 64; i++) if (tracers[i].life > 0) tracers[i].life -= dt;
    for (i = 0; i < 256; i++) {
        if (parts[i].life <= 0) continue;
        parts[i].life -= dt;
        parts[i].v.y -= 9 * dt;
        parts[i].p = add(parts[i].p, mul(parts[i].v, dt));
    }
    if (dmgFlash > 0) dmgFlash -= dt;
    if (hitMark > 0) hitMark -= dt;
    if (msgT > 0) msgT -= dt;
    if (flashT > 0) flashT -= dt;
    if (whiteT > 0) whiteT -= dt;
    if (popT > 0) popT -= dt;
    if (hitT > 0) hitT -= dt;
}

/* polowa pionowego kata widzenia w stopniach */
static float viewHalf(void)
{
    if (!zoom) return 37.0f;
    if (WEAP[weapon].kind == K_SNIPER) return zoom == 1 ? 16.0f : 5.0f;
    return 24.0f;
}

static void cycleNade(void)
{
    int from = weapon >= W_HE ? weapon - W_HE + 1 : 0, k;
    for (k = 0; k < 3; k++)
        if (nade[(from + k) % 3]) { selectWeapon(W_HE + (from + k) % 3); return; }
}

static void nextWeapon(void)
{
    int list[6], n = 0, i;
    if (priW >= 0) list[n++] = priW;
    list[n++] = secW;
    list[n++] = W_KNIFE;
    for (i = 0; i < 3; i++) if (nade[i]) list[n++] = W_HE + i;
    for (i = 0; i < n; i++)
        if (list[i] == weapon) break;
    selectWeapon(list[(i + 1) % n]);
}

static void updatePlayer(float dt)
{
    float fx, fz, mx = 0, mz = 0, l, speed, targetEye, height, look = sens * tanf(viewHalf() * PI / 180) / tanf(37.0f * PI / 180);
    int crouch = keys[VK_CONTROL] || keys['C'], walk = keys[VK_SHIFT], moving, frozen = freezeT > 0;
    V3 p;

    yaw += mouseDX * look;
    pitch = clampf(pitch - mouseDY * look, -1.5f, 1.5f);
    roundT += dt;
    if (freezeT > 0) freezeT -= dt;

    fx = sinf(yaw); fz = -cosf(yaw);
    if (!frozen) {
        if (keys['W']) { mx += fx; mz += fz; }
        if (keys['S']) { mx -= fx; mz -= fz; }
        if (keys['D']) { mx -= fz; mz += fx; }
        if (keys['A']) { mx += fz; mz -= fx; }
    }
    l = sqrtf(mx * mx + mz * mz);
    moving = l > 0.1f;

    if (!crouch && eye < EYE_STAND - 0.05f && overlaps(ppos, 1.8f)) crouch = 1;
    targetEye = crouch ? EYE_CROUCH : EYE_STAND;
    eye += (targetEye - eye) * clampf(dt * 12, 0, 1);
    height = crouch ? 1.2f : 1.8f;

    speed = crouch ? 2.2f : (walk ? 2.6f : 5.8f * WEAP[weapon].mobility / 250.0f);
    if (zoom && WEAP[weapon].kind == K_SNIPER && speed > 2.6f) speed = 2.6f;
    if (moving) {
        p = ppos; p.x += mx / l * speed * dt;
        if (!overlaps(p, height)) ppos.x = p.x;
        p = ppos; p.z += mz / l * speed * dt;
        if (!overlaps(p, height)) ppos.z = p.z;
    }

    if (!frozen && keys[VK_SPACE] && onGround) { pvy = 5.8f; onGround = 0; }
    pvy -= 14.0f * dt;
    p = ppos; p.y += pvy * dt;
    if (p.y <= 0) { ppos.y = 0; pvy = 0; onGround = 1; }
    else if (overlaps(p, height)) {
        if (pvy < 0) {                      /* ladowanie na skrzyni */
            int i;
            for (i = 0; i < nbox; i++) {
                Box *b = &boxes[i];
                if (p.x + RADIUS > b->mn.x && p.x - RADIUS < b->mx.x && p.z + RADIUS > b->mn.z && p.z - RADIUS < b->mx.z &&
                    b->mx.y <= ppos.y + 0.01f && b->mx.y > p.y) ppos.y = b->mx.y;
            }
            onGround = 1;
        }
        pvy = 0;
    } else { ppos.y = p.y; onGround = 0; }

    if (moving && onGround) {
        bobT += dt * speed * 2.0f;
        if (!walk && !crouch) {
            stepT -= dt;
            if (stepT <= 0) { play(S_STEP, 0.35f); stepT = 0.34f; }
        }
    }

    buyInput();                              /* przy otwartym menu zuzywa cyfry */
    if (pressed['1'] && priW >= 0) selectWeapon(priW);
    if (pressed['2']) selectWeapon(secW);
    if (pressed['3']) selectWeapon(W_KNIFE);
    if (pressed['4']) cycleNade();
    if (pressed['Q'] && owns(lastWeapon)) selectWeapon(lastWeapon);
    if (wheel) nextWeapon();
    if (pressed['R']) startReload();

    if (shootCool > 0) shootCool -= dt;
    if (deployT > 0) deployT -= dt;
    if (throwT > 0) throwT -= dt;
    recoil = clampf(recoil - dt * 0.35f, 0, 1);
    if (rezoom && shootCool <= 0) { zoom = rezoom; rezoom = 0; }
    if (reloadT > 0) {
        reloadT -= dt;
        if (reloadT <= 0) {
            int need = WEAP[weapon].mag - mag[weapon];
            if (need > res[weapon]) need = res[weapon];
            if (WEAP[weapon].kind == K_SHOTGUN && need > 1) need = 1;      /* po jednym naboju */
            mag[weapon] += need;
            res[weapon] -= need;
            play(S_RELOAD, 0.7f);
            if (WEAP[weapon].kind == K_SHOTGUN && mag[weapon] < WEAP[weapon].mag && res[weapon] > 0) reloadT = WEAP[weapon].reload;
        }
    }
    if (weapon == W_KNIFE) {
        if (knifeUpdate(&knife, dt, clampf(mouseDX * 0.9f, -60, 60) + (moving && onGround ? sinf(bobT * 0.8f) * speed * 0.9f * dt * 60 : 0)))
            play(S_CLICK, 0.5f);
        if (pressed['F'] && knife.anim == KN_IDLE) knifeStart(&knife, KN_INSPECT);
        if (!frozen) {
            if (mousePressedR) knifeAttack(1);
            else if (mouseDown) knifeAttack(0);
        }
        if (swingT > 0) {
            swingT -= dt;
            if (swingT <= 0) knifeStrike();
        }
    } else if (weapon >= W_HE) {
        if (!frozen && shootCool <= 0 && nade[weapon - W_HE]) {
            if (mousePressed) throwNade(0);
            else if (mousePressedR) throwNade(1);
        }
        if (throwT <= 0 && !nade[weapon - W_HE]) { selectWeapon(priW >= 0 ? priW : secW); lastWeapon = W_KNIFE; }
    } else {
        if (mousePressedR && WEAP[weapon].zoom && reloadT <= 0) {
            zoom = (zoom + 1) % (WEAP[weapon].zoom + 1);
            rezoom = 0;
            play(S_CLICK, 0.3f);
        }
        if (!frozen && (mousePressed || (mouseDown && WEAP[weapon].automatic))) fire(moving);
    }
    updateNades(dt);
}

/* ---------------------------------------------------------------- grafika */
/* prostopadloscian z cieniowaniem scian; tu/tv = ile razy powtorzyc teksture (0 = bez tekstury) */
static void drawBox(V3 a, V3 b, float r, float g, float bl, int textured, float vscale)
{
    float w = textured ? (b.x - a.x) / 2 : 0, d = textured ? (b.z - a.z) / 2 : 0, h = textured ? (b.y - a.y) / vscale : 0;
#define SHADE(s) glColor3f(r * (s), g * (s), bl * (s))
#define V(u, v, x, y, z) glTexCoord2f(u, v); glVertex3f(x, y, z)
    glBegin(GL_QUADS);
    SHADE(1.00f);
    V(0, 0, a.x, b.y, a.z); V(0, d, a.x, b.y, b.z); V(w, d, b.x, b.y, b.z); V(w, 0, b.x, b.y, a.z);
    SHADE(0.45f);
    V(0, 0, a.x, a.y, a.z); V(w, 0, b.x, a.y, a.z); V(w, d, b.x, a.y, b.z); V(0, d, a.x, a.y, b.z);
    SHADE(0.85f);
    V(0, h, a.x, a.y, b.z); V(w, h, b.x, a.y, b.z); V(w, 0, b.x, b.y, b.z); V(0, 0, a.x, b.y, b.z);
    SHADE(0.70f);
    V(0, h, b.x, a.y, a.z); V(w, h, a.x, a.y, a.z); V(w, 0, a.x, b.y, a.z); V(0, 0, b.x, b.y, a.z);
    SHADE(0.75f);
    V(0, h, b.x, a.y, b.z); V(d, h, b.x, a.y, a.z); V(d, 0, b.x, b.y, a.z); V(0, 0, b.x, b.y, b.z);
    SHADE(0.62f);
    V(0, h, a.x, a.y, a.z); V(d, h, a.x, a.y, b.z); V(d, 0, a.x, b.y, b.z); V(0, 0, a.x, b.y, a.z);
    glEnd();
#undef V
#undef SHADE
}
static void cube(float x, float y, float z, float w, float h, float d, float r, float g, float b)
{
    drawBox(v3(x - w / 2, y - h / 2, z - d / 2), v3(x + w / 2, y + h / 2, z + d / 2), r, g, b, 0, 1);
}

#include "swiat.h"

static void loadMap(int i)
{
    curMap = i;
    buildMap();
    loadMapGraphics();
}

static void drawWorld(int ceiling)
{
    glCallList(worldList);
    if (ceiling && (MAPS[curMap].flags & MF_CEILING)) drawCeiling();
}

static void drawBots(void)
{
    int i;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        glPushMatrix();
        glTranslatef(b->pos.x, 0, b->pos.z);
        glRotatef(-b->yaw * 180 / PI, 0, 1, 0);
        if (!b->alive) { glTranslatef(0, 0.18f * clampf(b->dead, 0, 1), 0); glRotatef(90 * clampf(b->dead, 0, 1), 1, 0, 0); }
        drawCharacter(b->ch, b->walk, 1);
        glPushMatrix();
        glTranslatef(0.15f, 1.25f, -0.33f);
        glScalef(1.05f, 1.05f, 1.05f);
        drawAK(0, 0);
        glPopMatrix();
        if (b->flash > 0 && b->alive) cube(0.15f, 1.25f, -0.97f, 0.16f, 0.16f, 0.12f, 1.0f, 0.85f, 0.3f);
        glPopMatrix();
    }
}

static void drawEffects(void)
{
    int i;
    glBegin(GL_LINES);
    for (i = 0; i < 64; i++) {
        if (tracers[i].life <= 0) continue;
        glColor3f(1.0f, 0.9f, 0.45f);
        glVertex3f(tracers[i].a.x, tracers[i].a.y, tracers[i].a.z);
        glVertex3f(tracers[i].b.x, tracers[i].b.y, tracers[i].b.z);
    }
    glEnd();
    for (i = 0; i < 256; i++)
        if (parts[i].life > 0) cube(parts[i].p.x, parts[i].p.y, parts[i].p.z, 0.05f, 0.05f, 0.05f, parts[i].r, parts[i].g, parts[i].bl);
}

/* reka: rekaw w kolorze stroju wybranej postaci i dlon */
static void drawArm(V3 elbow, V3 hand)
{
    const CharDef *c = &CHARS[playerChar];
    RGB8 skin = c->extra == 2 ? rgb(244, 242, 238) : c->torso == T_SPACE ? rgb(150, 155, 165) : c->skin;
    V3 wrist = add(hand, mul(norm(sub(elbow, hand)), 0.055f));
    tube(elbow, wrist, 0.060f, 0.034f, c->top, 10);
    tube(add(wrist, mul(norm(sub(elbow, hand)), 0.025f)), wrist, 0.040f, 0.038f, c->accent, 10);
    ellipsoid(hand.x, hand.y, hand.z, 0.034f, 0.040f, 0.046f, skin);
    ellipsoid(hand.x - 0.022f, hand.y + 0.022f, hand.z - 0.012f, 0.012f, 0.014f, 0.030f, tint(skin, 0.94f));
}

static void muzzleFlash(float y, float z)
{
    cube(0, y, z, 0.06f, 0.06f, 0.05f, 1.0f, 0.88f, 0.4f);
    cube(0, y, z, 0.13f, 0.022f, 0.02f, 1.0f, 0.65f, 0.2f);
    cube(0, y, z, 0.022f, 0.13f, 0.02f, 1.0f, 0.65f, 0.2f);
}

static void drawKnifeView(void)
{
    float u = knife.dur > 0 ? clampf(knife.t / knife.dur, 0, 1) : 0;
    float mx = 0, my = 0, mz = 0, rz = 0, rx = 0;
    V3 hand = v3(-0.008f, -0.112f, -0.004f);
    if (knife.anim == KN_SLASH) {
        float s = sinf(u * PI);
        mx = -s * 0.17f; my = s * 0.035f; mz = -s * 0.07f; rz = s * 80; rx = -s * 45;
    } else if (knife.anim == KN_STAB) {
        float s = u < 0.3f ? -u / 0.3f * 0.5f : (u < 0.5f ? -0.5f + (u - 0.3f) / 0.2f * 1.5f : (1 - u) * 2);
        mx = -s * 0.09f; my = s * 0.015f; mz = -s * 0.15f; rx = -clampf(s, 0, 1) * 65;
    } else if (knife.anim == KN_INSPECT) {
        float s = sinf(u * PI);
        mx = -s * 0.09f; my = s * 0.045f; mz = -s * 0.02f;
    }
    glTranslatef(0.15f + mx, -0.095f + my, -0.40f + mz);
    glRotatef(22, 0, 0, 1);
    glRotatef(-14, 1, 0, 0);
    glRotatef(-20, 0, 1, 0);
    /* lokiec zostaje przy brzegu ekranu, obraca sie tylko dlon z nozem */
    drawArm(v3(0.13f - mx * 0.6f, -0.29f - my, 0.14f - mz * 0.6f), hand);
    glTranslatef(hand.x, hand.y, hand.z);
    glRotatef(rz, 0, 0, 1);
    glRotatef(rx, 1, 0, 0);
    glTranslatef(-hand.x, -hand.y, -hand.z);
    glScalef(1.12f, 1.12f, 1.12f);
    drawButterfly(&knife);
}

static void drawWeapon(void)
{
    const WeaponDef *w = &WEAP[weapon];
    float bx = sinf(bobT * 0.8f) * 0.008f, by = fabsf(cosf(bobT * 0.8f)) * 0.008f;
    float dip = 0, kick = recoil * 0.14f, magDrop = 0, p = 0, deploy = clampf(deployT / 0.3f, 0, 1);
    int fired = flashT > 0, shotgun = w->kind == K_SHOTGUN;
    if (zoom) return;
    if (reloadT > 0) {
        p = 1 - reloadT / w->reload;
        if (shotgun) dip = 0.5f;
        else {
            dip = sinf(p * PI);
            if (p > 0.2f && p < 0.8f) magDrop = clampf(p < 0.5f ? (p - 0.2f) * 3 : (0.8f - p) * 3, 0, 1);
        }
    }
    glClear(GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(bx, -by - deploy * 0.25f - dip * 0.07f, kick * 0.6f);

    if (weapon == W_KNIFE) drawKnifeView();
    else if (weapon >= W_HE) {
        float s = throwT > 0 ? sinf((1 - throwT / 0.35f) * PI) : 0;
        V3 hand = v3(0.016f, -0.040f, 0.022f);
        float mx = -s * 0.05f, my = s * 0.07f, mz = -s * 0.12f;
        glTranslatef(0.15f + mx, -0.13f + my, -0.42f + mz);
        glRotatef(14, 0, 0, 1);
        glRotatef(12, 1, 0, 0);
        /* lokiec zostaje przy brzegu ekranu, do przodu idzie tylko dlon */
        drawArm(v3(0.10f - mx * 0.8f, -0.20f - my, 0.20f - mz * 0.8f), hand);
        if (throwT <= 0 && nade[weapon - W_HE]) { glScalef(1.15f, 1.15f, 1.15f); grenadeModel(weapon); }
    } else if (w->kind == K_PISTOL) {
        float slide = fired ? 0.032f : (mag[weapon] == 0 && reloadT <= 0 ? 0.032f : (p > 0.86f && p < 0.94f ? 0.032f : 0));
        int side, pair = weapon == W_ELITE;
        for (side = 1; side >= (pair ? -1 : 1); side -= 2) {
            int mine = !pair || (mag[weapon] % 2 == (side > 0 ? 1 : 0));    /* Berettas strzelaja na zmiane */
            GunPose g;
            glPushMatrix();
            glTranslatef(side * (pair ? 0.17f : 0.14f), -0.15f, -0.44f);
            glRotatef(side * (pair ? 10.0f : 19.0f) + dip * 18, 0, 1, 0);
            glRotatef((mine ? recoil * 38 : 0) + dip * 18, 1, 0, 0);
            glRotatef(side * dip * 30, 0, 0, 1);
            glScalef(1.15f, 1.15f, 1.15f);
            g = drawGun(weapon, magDrop, mine ? slide : 0);
            drawArm(v3(side * 0.12f, -0.19f, 0.25f), v3(side * 0.008f, -0.070f, 0.052f));
            if (!pair) {
                if (reloadT > 0 && p > 0.15f && p < 0.85f) drawArm(v3(-0.18f, -0.24f, 0.16f), v3(-0.01f, -0.17f - magDrop * 0.12f, 0.06f));
                else drawArm(v3(-0.16f, -0.21f, 0.20f), v3(-0.022f, -0.085f, 0.030f));
            }
            if (fired && mine) muzzleFlash(g.muzzleY, g.muzzleZ - 0.03f);
            glPopMatrix();
        }
    } else {
        float action = 0, delay = 60.0f / w->rpm;
        GunPose g;
        if (weapon == W_M3 || weapon == W_SCOUT || weapon == W_AWP) {       /* pompka i zamek reczny */
            float t = 1 - shootCool / delay;
            if (shootCool > 0 && reloadT <= 0 && flashT <= 0 && t > 0.2f && t < 0.8f) action = 0.035f * sinf((t - 0.2f) / 0.6f * PI);
        } else action = fired ? 0.030f : (p > 0.86f && p < 0.95f ? 0.040f : 0);
        glTranslatef(0.17f, -0.145f, -0.47f);
        glRotatef(13 + dip * 10, 0, 1, 0);
        glRotatef(recoil * 16, 1, 0, 0);
        glRotatef(dip * 28, 0, 0, 1);
        g = drawGun(weapon, magDrop, action);
        drawArm(v3(0.11f, -0.20f, 0.30f), v3(0.004f, -0.085f, 0.075f));
        if (reloadT > 0 && shotgun) drawArm(v3(-0.20f, -0.25f, 0.18f), v3(-0.012f, -0.070f, -0.090f + sinf(p * PI) * 0.050f));
        else if (reloadT > 0 && p > 0.15f && p < 0.85f) drawArm(v3(-0.20f, -0.25f, 0.18f), v3(-0.01f, -0.11f - magDrop * 0.18f, -0.095f));
        else drawArm(v3(-0.22f, -0.20f, 0.12f), v3(-0.012f, g.foreY, g.foreZ));
        if (fired && weapon != W_TMP) muzzleFlash(g.muzzleY, g.muzzleZ - 0.025f);
    }
}

/* ---------------------------------------------------------------- granaty i dym w swiecie */
static GLuint texPuff;
static void initPuffTexture(void)
{
    static unsigned char a[64 * 64];
    int x, y;
    for (y = 0; y < 64; y++)
        for (x = 0; x < 64; x++) {
            float dx = (x - 31.5f) / 31.5f, dy = (y - 31.5f) / 31.5f, d = sqrtf(dx * dx + dy * dy);
            a[y * 64 + x] = (unsigned char)(clampf((1 - d) * 1.8f, 0, 1) * (215 + hashf(x / 5, y / 5) * 40));
        }
    glGenTextures(1, &texPuff);
    glBindTexture(GL_TEXTURE_2D, texPuff);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_ALPHA, 64, 64, 0, GL_ALPHA, GL_UNSIGNED_BYTE, a);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

/* plaski klab zwrocony w strone kamery */
static void puff(V3 c, float s, float camYaw, float r, float g, float b, float a)
{
    V3 rt = v3(cosf(camYaw) * s, 0, sinf(camYaw) * s);
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(c.x - rt.x, c.y - s, c.z - rt.z);
    glTexCoord2f(1, 0); glVertex3f(c.x + rt.x, c.y - s, c.z + rt.z);
    glTexCoord2f(1, 1); glVertex3f(c.x + rt.x, c.y + s, c.z + rt.z);
    glTexCoord2f(0, 1); glVertex3f(c.x - rt.x, c.y + s, c.z - rt.z);
    glEnd();
}

static void drawNades(float camYaw)
{
    int i, k;
    for (i = 0; i < MAX_NADES; i++) {
        if (!flying[i].live) continue;
        glPushMatrix();
        glTranslatef(flying[i].p.x, flying[i].p.y, flying[i].p.z);
        glRotatef(flying[i].spin, 1, 0, 0.4f);
        glScalef(1.8f, 1.8f, 1.8f);
        grenadeModel(W_HE + flying[i].type);
        glPopMatrix();
    }
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texPuff);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (i = 0; i < MAX_CLOUDS; i++) {
        float r, a;
        if (clouds[i].t <= 0) continue;
        r = cloudRadius(&clouds[i]);
        a = clampf(clouds[i].t / 2.0f, 0, 1) * 0.75f;
        for (k = 0; k < 70; k++) {
            float an = hashf(k, 301) * 2 * PI + clouds[i].t * 0.15f * (k & 1 ? 1 : -1), rr = sqrtf(hashf(k, 302)) * r * 0.78f;
            float shade = 0.62f + hashf(k, 304) * 0.2f;
            puff(add(clouds[i].p, v3(sinf(an) * rr, 0.3f + hashf(k, 303) * r * 0.95f, cosf(an) * rr)), r * 0.45f, camYaw,
                 shade, shade, shade + 0.02f, a);
        }
    }
    if (boomT > 0) {
        float u = 1 - boomT / 0.25f;
        puff(boomPos, 0.5f + u * 2.2f, camYaw, 1.0f, 0.55f, 0.1f, 1 - u * 0.7f);
        puff(boomPos, 0.3f + u * 1.2f, camYaw, 1.0f, 0.92f, 0.5f, 1 - u * 0.7f);
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

static void rect(float x, float y, float w, float h, float r, float g, float b, float a)
{
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x, y + h); glVertex2f(x + w, y + h); glVertex2f(x + w, y);
    glEnd();
}

static GLuint makeFont(int height, int weight)
{
    HFONT f = CreateFontW(-height, 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                          NONANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, L"Segoe UI");
    GLuint base = glGenLists(384);
    HGDIOBJ old = SelectObject(hdc, f);
    wglUseFontBitmapsW(hdc, 0, 384, base);   /* zakres obejmuje polskie znaki */
    SelectObject(hdc, old);
    DeleteObject(f);
    return base;
}

static int textWidth(GLuint font, int height, int weight, const wchar_t *s)
{
    SIZE sz = { 0, 0 };
    HFONT f = CreateFontW(-height, 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                          NONANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ old = SelectObject(hdc, f);
    (void)font;
    GetTextExtentPoint32W(hdc, s, (int)wcslen(s), &sz);
    SelectObject(hdc, old);
    DeleteObject(f);
    return sz.cx;
}

/* align: 0 lewo, 1 srodek, 2 prawo */
static void text(int big, float x, float y, int align, float r, float g, float b, const wchar_t *s)
{
    GLuint font = big == 2 ? fontTiny : big ? fontBig : fontSmall;     /* 0 zwykla, 1 duza, 2 mala */
    int w = align ? textWidth(font, big == 2 ? 17 : big ? 44 : 22, big == 1 ? FW_BOLD : FW_SEMIBOLD, s) : 0;
    if (align == 1) x -= w / 2;
    if (align == 2) x -= w;
    glColor3f(0, 0, 0);
    glRasterPos2f(x + 2, y + 2);
    glListBase(font);
    glCallLists((GLsizei)wcslen(s), GL_UNSIGNED_SHORT, s);
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    glCallLists((GLsizei)wcslen(s), GL_UNSIGNED_SHORT, s);
}

static void drawRadar(void)
{
    float s = 6, ox = 16, oy = 16;
    int x, z, i;
    rect(ox - 4, oy - 4, MW * s + 8, MH * s + 8, 0, 0, 0, 0.55f);
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            char c = cellAt(x, z);
            if (c == '#') rect(ox + x * s, oy + z * s, s, s, 0.62f, 0.62f, 0.64f, 0.8f);
            else if (c == '+' || isProp(c)) rect(ox + x * s, oy + z * s, s, s, 0.55f, 0.4f, 0.2f, 0.8f);
        }
    for (i = 0; i < nbots; i++)     /* na radarze tylko wrogowie, ktorzy widza gracza lub strzelaja */
        if (bots[i].alive && (bots[i].sees || bots[i].flash > 0))
            rect(ox + bots[i].pos.x / CELL * s - 3, oy + bots[i].pos.z / CELL * s - 3, 6, 6, 1, 0.2f, 0.15f, 1);
    {
        float px = ox + ppos.x / CELL * s, pz = oy + ppos.z / CELL * s;
        rect(px - 3, pz - 3, 6, 6, 0.3f, 1, 0.4f, 1);
        glColor3f(0.3f, 1, 0.4f);
        glBegin(GL_LINES);
        glVertex2f(px, pz);
        glVertex2f(px + sinf(yaw) * 12, pz - cosf(yaw) * 12);
        glEnd();
    }
}

static const wchar_t *DIFF[3] = { L"łatwy", L"normalny", L"trudny" };

static void setOrtho(void)
{
    glViewport(0, 0, winW, winH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, winW, winH, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

/* model 3D w prostokacie ekranu; full = cala sylwetka, inaczej popiersie */
static void portrait(int x, int y, int w, int h, int id, int full, float turn)
{
    float dist = full ? 4.0f : 1.6f, mid = full ? 1.10f : (h < 110 ? 1.76f : 1.70f), half = (full ? 0.31f : (h < 110 ? 0.225f : 0.272f)) * 0.1f;
    if (w < 4 || h < 4) return;
    glViewport(x, winH - y - h, w, h);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, winH - y - h, w, h);
    glClear(GL_DEPTH_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-half * w / h, half * w / h, -half, half, 0.1, 20);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0, -mid, -dist);
    glRotatef(180 + turn, 0, 1, 0);
    if (full) drawCharacter(id, 0, 0);
    else drawBust(id);
    setOrtho();
}

/* uklad siatki wyboru postaci (5 x 5) */
static void selectCell(int i, int *x, int *y, int *w, int *h)
{
    *w = (int)(winW * 0.68f) / 5;
    *h = (winH - 120) / 5;
    *x = (int)(winW * 0.02f) + (i % 5) * *w;
    *y = 76 + (i / 5) * *h;
}

static void drawSelect(void)
{
    float cx = winW / 2.0f;
    int i, x, y, w, h;
    rect(0, 0, (float)winW, (float)winH, 0.05f, 0.06f, 0.09f, 0.90f);
    text(1, cx, 52, 1, 1.0f, 0.65f, 0.15f, L"Wybierz postać");
    for (i = 0; i < NCHAR; i++) {
        selectCell(i, &x, &y, &w, &h);
        if (i == playerChar) rect((float)x + 2, (float)y + 1, (float)w - 4, (float)h - 2, 1.0f, 0.65f, 0.15f, 0.95f);
        rect((float)x + 5, (float)y + 4, (float)w - 10, (float)h - 8, 0.17f, 0.21f, 0.29f, 1);
        portrait(x + 5, y + 4, w - 10, h - 28, i, 0, 0);
        text(0, x + w / 2.0f, (float)(y + h - 9), 1, 1, 1, 1, CHARS[i].name);
    }
    x = (int)(winW * 0.72f); w = (int)(winW * 0.26f);
    rect((float)x, 76, (float)w, (float)winH - 196, 0.13f, 0.17f, 0.24f, 1);
    portrait(x, 80, w, winH - 204, playerChar, 1, sinf((GetTickCount() % 6000) / 6000.0f * 2 * PI) * 35);
    text(1, x + w / 2.0f, winH - 74.0f, 1, 1, 1, 1, CHARS[playerChar].name);
    text(0, x + w / 2.0f, winH - 40.0f, 1, 0.4f, 1.0f, 0.5f, L"ENTER - dalej (mapa)");
    text(0, winW * 0.36f, winH - 16.0f, 1, 0.75f, 0.75f, 0.75f, L"Mysz lub strzałki - wybór     L - losowo     Esc - wstecz");
}

/* miniatura planu mapy */
static void miniMap(float ox, float oy, float s, int id)
{
    const MapDef *m = &MAPS[id];
    int x, z;
    rect(ox, oy, s * MW, s * MH, m->fa[0] / 255.0f, m->fa[1] / 255.0f, m->fa[2] / 255.0f, 1);
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            char c = m->row[z][x];
            if (c == '#') rect(ox + x * s, oy + z * s, s, s, m->wa[0] / 330.0f, m->wa[1] / 330.0f, m->wa[2] / 330.0f, 1);
            else if (c == '+' || isProp(c)) rect(ox + x * s, oy + z * s, s, s, 0.20f, 0.14f, 0.10f, 0.85f);
            else if (c == ',') rect(ox + x * s, oy + z * s, s, s, m->run[0] / 255.0f, m->run[1] / 255.0f, m->run[2] / 255.0f, 0.9f);
        }
}

/* obracajacy sie widok z gory wybranej mapy w prostokacie ekranu */
static void mapView(int x, int y, int w, int h)
{
    const MapDef *m = &MAPS[curMap];
    float a = (float)(GetTickCount() % 40000) / 40000.0f * 2 * PI, half = 0.1f * 0.52f;
    if (w < 4 || h < 4) return;
    glViewport(x, winH - y - h, w, h);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, winH - y - h, w, h);
    glClearColor(m->sky[0] / 255.0f, m->sky[1] / 255.0f, m->sky[2] / 255.0f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-half * w / h, half * w / h, -half, half, 0.1, 300);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(46, 1, 0, 0);
    glTranslatef(0, -46, -43);
    glRotatef(a * 180 / PI, 0, 1, 0);
    glTranslatef(-MW * CELL / 2, 0, -MH * CELL / 2);
    drawWorld(0);
    glDisable(GL_SCISSOR_TEST);
    setOrtho();
}

static void drawMapSelect(void)
{
    float cx = winW / 2.0f;
    int i, x, y, w, h;
    wchar_t t[96];
    rect(0, 0, (float)winW, (float)winH, 0.05f, 0.06f, 0.09f, 0.93f);
    text(1, cx, 52, 1, 1.0f, 0.65f, 0.15f, L"Wybierz mapę");
    for (i = 0; i < NMAPS; i++) {
        float s;
        selectCell(i, &x, &y, &w, &h);
        if (i == curMap) rect((float)x + 2, (float)y + 1, (float)w - 4, (float)h - 2, 1.0f, 0.65f, 0.15f, 0.95f);
        rect((float)x + 5, (float)y + 4, (float)w - 10, (float)h - 8, 0.15f, 0.19f, 0.26f, 1);
        s = (float)(h - 36) / MH;
        miniMap(x + (w - s * MW) / 2, (float)y + 8, s, i);
        text(2, x + w / 2.0f, (float)(y + h - 9), 1, 1, 1, 1, MAPS[i].name);
    }
    x = (int)(winW * 0.72f); w = (int)(winW * 0.26f);
    mapView(x, 80, w, winH - 204);
    text(1, x + w / 2.0f, winH - 74.0f, 1, 1, 1, 1, MAPS[curMap].name);
    swprintf(t, 96, L"ENTER - graj   (postać: %ls)", CHARS[playerChar].name);
    text(0, x + w / 2.0f, winH - 40.0f, 1, 0.4f, 1.0f, 0.5f, t);
    text(0, winW * 0.36f, winH - 16.0f, 1, 0.75f, 0.75f, 0.75f, L"Mysz lub strzałki - wybór     L - losowo     Esc - wstecz");
}

/* obrazek broni z boku w prostokacie ekranu */
static void weaponIcon(int x, int y, int w, int h, int id)
{
    float u0 = -0.40f, u1 = 0.76f, v0 = -0.19f, v1 = 0.14f, du, dv, k, cu, cv0;
    if (isPistol(id)) { u0 = -0.12f; u1 = 0.28f; v0 = -0.14f; v1 = 0.08f; }
    else if (id >= W_HE) { u0 = -0.08f; u1 = 0.08f; v0 = -0.06f; v1 = 0.085f; }
    else if (WEAP[id].kind == K_SMG) { u0 = -0.34f; u1 = 0.46f; }
    du = u1 - u0; dv = v1 - v0;
    k = du / w > dv / h ? du / w : dv / h;
    cu = (u0 + u1) / 2; cv0 = (v0 + v1) / 2;
    rect((float)x, (float)y, (float)w, (float)h, 0.62f, 0.68f, 0.76f, 1);
    glViewport(x, winH - y - h, w, h);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, winH - y - h, w, h);
    glClear(GL_DEPTH_BUFFER_BIT);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(cu - k * w / 2, cu + k * w / 2, cv0 - k * h / 2, cv0 + k * h / 2, -3, 3);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(-90, 0, 1, 0);           /* lufa w prawo */
    drawGun(id, 0, 0);
    glDisable(GL_SCISSOR_TEST);
    setOrtho();
}

static void drawBuyMenu(void)
{
    float w = 880, h = 430, x = winW / 2.0f - w / 2, y = winH / 2.0f - h / 2;
    wchar_t t[160];
    int i;
    rect(x, y, w, h, 0.05f, 0.07f, 0.10f, 0.92f);
    rect(x, y, w, 4, 1.0f, 0.65f, 0.15f, 1);
    swprintf(t, 160, L"Zakupy: %ls      układ: %ls (TAB)", buyMenu == BM_MAIN ? L"wybierz grupę" : buyMenu == BM_EQUIP ? L"Wyposażenie" : BUY_MAIN[buyMenu - BM_PISTOLS], SIDE_NAME[buySide]);
    text(0, x + 20, y + 34, 0, 1.0f, 0.75f, 0.3f, t);
    swprintf(t, 160, L"$ %d      zostało %d s", money, (int)ceilf(BUY_TIME - roundT));
    text(0, x + w - 20, y + 34, 2, 0.45f, 1.0f, 0.5f, t);
    if (buyMenu == BM_MAIN) {
        for (i = 0; i < 8; i++) {
            swprintf(t, 160, L"%d   %ls", i + 1, BUY_MAIN[i]);
            text(0, x + 30, y + 80 + i * 38.0f, 0, 1, 1, 1, t);
        }
    } else {
        const int *list = BUY_LIST[buySide][buyMenu - BM_PISTOLS];
        if (buyMenu != BM_EQUIP) text(2, x + w - 20, y + 60, 2, 0.7f, 0.75f, 0.85f, L"obrażenia z bliska: bez pancerza / z pancerzem");
        for (i = 0; i < 8 && list[i] != IT_NONE; i++) {
            int it = list[i], price = itemPrice(it), have = it < W_HE ? owns(it) : it == IT_KEVLAR ? armor >= 100 : it == IT_VESTHELM ? armor >= 100 && helmet : nade[it - W_HE] >= NADE_MAX[it - W_HE];
            float ry = y + 76 + i * 50.0f;
            swprintf(t, 160, L"%d   %ls", i + 1, itemName(it));
            text(0, x + 20, ry + 22, 0, 1, 1, 1, t);
            if (have) text(0, x + 330, ry + 22, 2, 0.45f, 0.8f, 1.0f, L"masz");
            else {
                swprintf(t, 160, L"$ %d", price);
                text(0, x + 330, ry + 22, 2, money >= price ? 0.45f : 1.0f, money >= price ? 1.0f : 0.35f, money >= price ? 0.5f : 0.3f, t);
            }
            if (it < W_COUNT) weaponIcon((int)x + 350, (int)ry - 2, 150, 44, it);
            if (it < W_HE) {
                wchar_t each[24];
                if (WEAP[it].pellets > 1) swprintf(each, 24, L"  ×%d śrutów", WEAP[it].pellets);
                else each[0] = 0;
                swprintf(t, 160, L"głowa %d / %d%ls", (int)hitDamage(it, HG_HEAD, 0, 0, 0), (int)hitDamage(it, HG_HEAD, 0, 100, 1), each);
                text(2, x + 515, ry + 14, 0, 1.0f, 0.85f, 0.6f, t);
                swprintf(t, 160, L"tułów %d / %d    nogi %d", (int)hitDamage(it, HG_CHEST, 0, 0, 0), (int)hitDamage(it, HG_CHEST, 0, 100, 1), (int)hitDamage(it, HG_LEGS, 0, 0, 0));
                text(2, x + 515, ry + 34, 0, 0.85f, 0.88f, 0.95f, t);
            } else {
                const wchar_t *d = it == IT_KEVLAR ? L"chroni tułów" : it == IT_VESTHELM ? L"chroni tułów i głowę" :
                                   it == W_HE ? L"do 99 obrażeń, także dla ciebie" : it == W_FLASH ? L"oślepia na kilka sekund" : L"zasłona na 15 sekund";
                text(2, x + 515, ry + 24, 0, 0.85f, 0.88f, 0.95f, d);
            }
        }
    }
    text(2, x + w / 2, y + h - 14, 1, 0.7f, 0.7f, 0.7f, L"cyfra - wybór    0 / B / Esc - zamknij    , . - amunicja    F1 - autozakup    F2 - powtórka");
}

/* luneta: czern poza okregiem i krzyz */
static void drawScope(void)
{
    float cx = winW / 2.0f, cy = winH / 2.0f, rad = winH * 0.47f, outer = (float)(winW + winH);
    int sniper = WEAP[weapon].kind == K_SNIPER, i;
    glColor4f(0, 0, 0, sniper ? 1.0f : 0.75f);
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= 64; i++) {
        float a = i * PI / 32;
        glVertex2f(cx + cosf(a) * rad, cy + sinf(a) * rad);
        glVertex2f(cx + cosf(a) * outer, cy + sinf(a) * outer);
    }
    glEnd();
    if (sniper) {
        rect(cx - rad, cy - 0.5f, rad * 2, 1, 0, 0, 0, 1);
        rect(cx - 0.5f, cy - rad, 1, rad * 2, 0, 0, 0, 1);
    } else rect(cx - 2, cy - 2, 4, 4, 1, 0.15f, 0.1f, 1);
}

static void drawHud(void)
{
    float cx = winW / 2.0f, cy = winH / 2.0f;
    wchar_t t[160];
    int i, alive = 0;

    setOrtho();

    if (state == ST_SELECT) { drawSelect(); return; }
    if (state == ST_MAP) { drawMapSelect(); return; }
    if (state == ST_MENU) {
        rect(0, 0, (float)winW, (float)winH, 0.03f, 0.04f, 0.06f, 0.80f);
        text(1, cx, cy - 190, 1, 1.0f, 0.65f, 0.15f, L"STREFA 1.3");
        text(0, cx, cy - 145, 1, 0.85f, 0.85f, 0.85f, L"Wyeliminuj wszystkich przeciwników. Każda runda to jeden więcej.");
        text(0, cx, cy - 95, 1, 1, 1, 1, L"W A S D - ruch     Mysz - celowanie     Lewy - strzał     Prawy - luneta / pchnięcie nożem");
        text(0, cx, cy - 64, 1, 1, 1, 1, L"Spacja - skok     Ctrl lub C - kucanie     Shift - cichy chód     R - przeładowanie");
        text(0, cx, cy - 33, 1, 1.0f, 0.85f, 0.4f, L"B - zakupy     O - wyposażenie     , . - amunicja     F1 - autozakup     F2 - powtórka");
        text(0, cx, cy - 2, 1, 1, 1, 1, L"1 główna   2 pistolet   3 nóż   4 granaty   Q - poprzednia   F - oglądanie noża");
        text(0, cx, cy + 29, 1, 1, 1, 1, L"Esc - pauza     F11 - pełny ekran");
        swprintf(t, 160, L"Poziom trudności (F1 / F2 / F3): %ls", DIFF[difficulty]);
        text(0, cx, cy + 75, 1, 0.4f, 0.9f, 1.0f, t);
        text(1, cx, cy + 155, 1, 0.4f, 1.0f, 0.5f, L"ENTER - wybór postaci i mapy");
        text(0, cx, cy + 205, 1, 0.65f, 0.65f, 0.65f, L"Esc - wyjście");
        return;
    }

    if (smoked(add(ppos, v3(0, eye, 0)), add(ppos, v3(0, eye, 0)))) rect(0, 0, (float)winW, (float)winH, 0.70f, 0.70f, 0.72f, 0.82f);
    if (zoom) drawScope();
    if (whiteT > 0) rect(0, 0, (float)winW, (float)winH, 1, 1, 1, clampf(whiteT / 1.4f, 0, 1));
    if (dmgFlash > 0) {
        float ang = hitFromYaw - yaw;
        rect(0, 0, (float)winW, (float)winH, 0.8f, 0, 0, dmgFlash * 0.7f);
        rect(cx + sinf(ang) * 90 - 8, cy - cosf(ang) * 90 - 8, 16, 16, 1, 0.1f, 0.1f, 0.95f);
    }
    if (!zoom) {   /* celownik */
        float gap = 5 + recoil * 70 + (WEAP[weapon].kind == K_SHOTGUN ? 22 : 0);
        rect(cx - gap - 8, cy - 1, 8, 2, 0.2f, 1, 0.3f, 1);
        rect(cx + gap, cy - 1, 8, 2, 0.2f, 1, 0.3f, 1);
        rect(cx - 1, cy - gap - 8, 2, 8, 0.2f, 1, 0.3f, 1);
        rect(cx - 1, cy + gap, 2, 8, 0.2f, 1, 0.3f, 1);
    }
    if (hitMark > 0) {
        glColor3f(1, 1, 1);
        glBegin(GL_LINES);
        glVertex2f(cx - 12, cy - 12); glVertex2f(cx - 5, cy - 5);
        glVertex2f(cx + 12, cy - 12); glVertex2f(cx + 5, cy - 5);
        glVertex2f(cx - 12, cy + 12); glVertex2f(cx - 5, cy + 5);
        glVertex2f(cx + 12, cy + 12); glVertex2f(cx + 5, cy + 5);
        glEnd();
    }
    if (hitT > 0) text(0, cx + 40, cy + 36, 0, 1.0f, 0.55f, 0.4f, hitText);
    drawRadar();
    for (i = 0; i < nbots; i++) alive += bots[i].alive;
    swprintf(t, 160, L"%ls    Runda %d    Wrogowie: %d    Trafieni: %d (w głowę: %d)", MAPS[curMap].name, roundNo, alive, kills, headshots);
    text(0, winW - 20.0f, 32, 2, 1, 1, 1, t);

    /* wybrana postac przy krawedzi ekranu */
    rect(16, winH - 264.0f, 200, 180, 0, 0, 0, 0.40f);
    portrait(16, winH - 264, 200, 154, playerChar, 0, -18);
    text(0, 116, winH - 92.0f, 1, 1.0f, 0.85f, 0.4f, CHARS[playerChar].name);
    rect(16, winH - 82.0f, 200, 66, 0, 0, 0, 0.55f);
    rect(24, winH - 24.0f, php * 1.84f, 5, php > 35 ? 0.3f : 1.0f, php > 35 ? 0.9f : 0.25f, 0.3f, 1);
    swprintf(t, 160, L"Zdrowie: %d", (int)ceilf(php));
    text(0, 24, winH - 58.0f, 0, 1, 1, 1, t);
    swprintf(t, 160, L"Pancerz: %d%ls", (int)ceilf(armor), helmet && armor > 0 ? L" + hełm" : L"");
    text(0, 24, winH - 33.0f, 0, 0.7f, 0.85f, 1.0f, t);

    if (weapon == W_KNIFE) swprintf(t, 160, L"%ls", WEAP[weapon].name);
    else if (weapon >= W_HE) swprintf(t, 160, L"%ls   × %d", WEAP[weapon].name, nade[weapon - W_HE]);
    else swprintf(t, 160, L"%ls   %d / %d", WEAP[weapon].name, mag[weapon], res[weapon]);
    text(0, winW - 24.0f, winH - 28.0f, 2, 1, 0.9f, 0.6f, t);
    swprintf(t, 160, L"4: HE %d   błysk %d   dym %d", nade[0], nade[1], nade[2]);
    if (nade[0] + nade[1] + nade[2]) text(2, winW - 24.0f, winH - 56.0f, 2, 0.85f, 0.9f, 0.8f, t);
    swprintf(t, 160, L"$ %d", money);
    text(0, winW - 24.0f, winH - 82.0f, 2, 0.45f, 1.0f, 0.5f, t);
    if (popT > 0) text(0, winW - 24.0f, winH - 110.0f, 2, 0.7f, 1.0f, 0.6f, popText);

    if (reloadT > 0) text(0, cx, cy + 70, 1, 1, 0.85f, 0.4f, L"Przeładowanie...");
    else if (isGun(weapon) && mag[weapon] == 0 && res[weapon] == 0)
        text(0, cx, cy + 70, 1, 1, 0.4f, 0.3f, isPrimary(weapon) ? L"Brak amunicji: dokup klawiszem ,  albo zmień broń" : L"Brak amunicji: dokup klawiszem .  albo zmień broń");
    if (msgT > 0 && msg[0]) text(0, cx, cy - 90, 1, 1, 0.85f, 0.3f, msg);
    if (freezeT > 0 && state == ST_PLAY) {
        swprintf(t, 160, L"Start za %d", (int)ceilf(freezeT));
        text(1, cx, cy - 130, 1, 1, 1, 1, t);
    }
    if (state == ST_PLAY && roundT < BUY_TIME && !buyMenu) {
        swprintf(t, 160, L"B - zakupy (jeszcze %d s)", (int)ceilf(BUY_TIME - roundT));
        text(2, cx, winH - 20.0f, 1, 0.8f, 0.9f, 1.0f, t);
    }
    if (buyMenu && state == ST_PLAY) drawBuyMenu();

    if (state == ST_PAUSE) {
        rect(0, 0, (float)winW, (float)winH, 0, 0, 0, 0.6f);
        text(1, cx, cy - 40, 1, 1, 1, 1, L"PAUZA");
        text(0, cx, cy + 10, 1, 1, 1, 1, L"Enter lub Esc - wróć do gry     M - menu główne");
        swprintf(t, 160, L"Czułość myszy ( [ ] ): %d", (int)(sens * 10000 + 0.5f));
        text(0, cx, cy + 45, 1, 0.7f, 0.9f, 1, t);
    }
    if (state == ST_DEAD) {
        rect(0, 0, (float)winW, (float)winH, 0.25f, 0, 0, 0.65f);
        text(1, cx, cy - 40, 1, 1, 0.35f, 0.3f, L"ZGINĄŁEŚ");
        swprintf(t, 160, L"Dotrwałeś do rundy %d, trafieni przeciwnicy: %d", roundNo, kills);
        text(0, cx, cy + 10, 1, 1, 1, 1, t);
        text(0, cx, cy + 50, 1, 1, 1, 1, L"Enter - od nowa     Esc - menu");
    }
    if (state == ST_CLEAR) {
        rect(0, 0, (float)winW, (float)winH, 0, 0.12f, 0, 0.5f);
        text(1, cx, cy - 40, 1, 0.4f, 1, 0.5f, L"RUNDA WYGRANA");
        swprintf(t, 160, L"Premia za rundę: %d $     Masz: %d $", WIN_MONEY, money);
        text(0, cx, cy + 10, 1, 0.6f, 1, 0.6f, t);
        text(0, cx, cy + 50, 1, 1, 1, 1, L"Enter - następna runda     Esc - menu");
    }
}

static void render(void)
{
    float aspect = (float)winW / (float)(winH > 0 ? winH : 1);
    float menuCam = state == ST_MENU || state == ST_SELECT || state == ST_MAP;
    float top = 0.05f * tanf((menuCam ? 37.0f : viewHalf()) * PI / 180.0f), right = top * aspect;
    V3 cam = add(ppos, v3(0, eye, 0));
    float camYaw = yaw, camPitch = pitch;

    if (state == ST_MENU || state == ST_SELECT || state == ST_MAP) {         /* krazaca kamera w tle menu */
        float a = (float)(GetTickCount() % 60000) / 60000.0f * 2 * PI;
        cam = v3(MW * CELL / 2 + sinf(a) * 20, 17, MH * CELL / 2 + cosf(a) * 20);
        camYaw = -a;
        camPitch = -0.7f;
    }
    glViewport(0, 0, winW, winH);
    glClearColor(MAPS[curMap].sky[0] / 255.0f, MAPS[curMap].sky[1] / 255.0f, MAPS[curMap].sky[2] / 255.0f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-right, right, -top, top, 0.05, 200);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(-camPitch * 180 / PI, 1, 0, 0);
    glRotatef(camYaw * 180 / PI, 0, 1, 0);
    glTranslatef(-cam.x, -cam.y, -cam.z);
    drawWorld(state != ST_MENU && state != ST_SELECT && state != ST_MAP);
    if (state != ST_MENU && state != ST_SELECT && state != ST_MAP) {
        drawBots();
        drawEffects();
        drawNades(camYaw);
        glMatrixMode(GL_PROJECTION);          /* bron zawsze w zwyklym kacie widzenia */
        glLoadIdentity();
        glFrustum(-0.05f * tanf(37.0f * PI / 180) * aspect, 0.05f * tanf(37.0f * PI / 180) * aspect, -0.05f * tanf(37.0f * PI / 180), 0.05f * tanf(37.0f * PI / 180), 0.05, 200);
        glMatrixMode(GL_MODELVIEW);
        drawWeapon();
    }
    drawHud();
}

/* ---------------------------------------------------------------- okno i wejscie */
static void grabMouse(int on)
{
    static int grabbed = 0;
    if (on) {
        RECT r;
        POINT a, b;
        GetClientRect(hwnd, &r);
        a.x = r.left; a.y = r.top; b.x = r.right; b.y = r.bottom;
        ClientToScreen(hwnd, &a);
        ClientToScreen(hwnd, &b);
        r.left = a.x; r.top = a.y; r.right = b.x; r.bottom = b.y;
        ClipCursor(&r);
        SetCursorPos((a.x + b.x) / 2, (a.y + b.y) / 2);
    } else ClipCursor(NULL);
    if (on != grabbed) { ShowCursor(!on); grabbed = on; }
}

static void toggleFullscreen(void)
{
    static WINDOWPLACEMENT wp = { sizeof(WINDOWPLACEMENT) };
    fullscreen = !fullscreen;
    if (fullscreen) {
        MONITORINFO mi = { sizeof(mi) };
        GetWindowPlacement(hwnd, &wp);
        GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi);
        SetWindowLongPtrW(hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                     mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_FRAMECHANGED);
    } else {
        SetWindowLongPtrW(hwnd, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        SetWindowPlacement(hwnd, &wp);
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
}

static LRESULT CALLBACK wndProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_CLOSE:
    case WM_DESTROY: running = 0; return 0;
    case WM_SIZE: winW = LOWORD(l); winH = HIWORD(l); return 0;
    case WM_ACTIVATE:
        focused = LOWORD(w) != WA_INACTIVE;
        if (!focused) {
            memset(keys, 0, sizeof(keys));
            mouseDown = mouseDownR = 0;
            if (state == ST_PLAY) state = ST_PAUSE;
        }
        return 0;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        if (m == WM_SYSKEYDOWN && w == VK_F4) break;   /* Alt+F4 */
        if (w < 256) { if (!(l & (1 << 30))) pressed[w] = 1; keys[w] = 1; }
        return 0;
    case WM_KEYUP:
    case WM_SYSKEYUP: if (w < 256) keys[w] = 0; return 0;
    case WM_LBUTTONDOWN:
        mouseDown = 1; mousePressed = 1;
        mouseX = (short)LOWORD(l); mouseY = (short)HIWORD(l);
        return 0;
    case WM_RBUTTONDOWN: mouseDownR = 1; mousePressedR = 1; return 0;
    case WM_RBUTTONUP: mouseDownR = 0; return 0;
    case WM_LBUTTONUP: mouseDown = 0; return 0;
    case WM_MOUSEWHEEL: wheel = 1; return 0;
    case WM_INPUT: {
        RAWINPUT ri;
        UINT size = sizeof(ri);
        if (GetRawInputData((HRAWINPUT)l, RID_INPUT, &ri, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
            ri.header.dwType == RIM_TYPEMOUSE && !(ri.data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE)) {
            mouseDX += ri.data.mouse.lLastX;
            mouseDY += ri.data.mouse.lLastY;
        }
        break;
    }
    case WM_SETCURSOR:
        if (state == ST_PLAY && LOWORD(l) == HTCLIENT) { SetCursor(NULL); return TRUE; }
        break;
    }
    return DefWindowProcW(h, m, w, l);
}

static void handleKeys(void)
{
    if (pressed[VK_F11]) toggleFullscreen();
    if (pressed[VK_OEM_4]) sens = clampf(sens - 0.0002f, 0.0004f, 0.008f);
    if (pressed[VK_OEM_6]) sens = clampf(sens + 0.0002f, 0.0004f, 0.008f);
    switch (state) {
    case ST_MENU:
        if (pressed[VK_F1]) difficulty = 0;
        if (pressed[VK_F2]) difficulty = 1;
        if (pressed[VK_F3]) difficulty = 2;
        if (pressed[VK_RETURN]) state = ST_SELECT;
        else if (pressed[VK_ESCAPE]) running = 0;
        break;
    case ST_SELECT: {
        int i, x, y, w, h;
        if (pressed[VK_LEFT]) playerChar = (playerChar + NCHAR - 1) % NCHAR;
        if (pressed[VK_RIGHT]) playerChar = (playerChar + 1) % NCHAR;
        if (pressed[VK_UP]) playerChar = (playerChar + NCHAR - 5) % NCHAR;
        if (pressed[VK_DOWN]) playerChar = (playerChar + 5) % NCHAR;
        if (pressed['L']) playerChar = rand() % NCHAR;
        if (mousePressed)
            for (i = 0; i < NCHAR; i++) {
                selectCell(i, &x, &y, &w, &h);
                if (mouseX >= x && mouseX < x + w && mouseY >= y && mouseY < y + h) playerChar = i;
            }
        if (pressed[VK_RETURN] || (mousePressed && mouseX > winW * 0.72f && mouseY > winH - 110)) {
            state = ST_MAP;
            loadMap(playerChar);          /* domyslnie mapa pasujaca do postaci */
        } else if (pressed[VK_ESCAPE]) state = ST_MENU;
        break; }
    case ST_MAP: {
        int i, x, y, w, h, sel = curMap;
        if (pressed[VK_LEFT]) sel = (sel + NMAPS - 1) % NMAPS;
        if (pressed[VK_RIGHT]) sel = (sel + 1) % NMAPS;
        if (pressed[VK_UP]) sel = (sel + NMAPS - 5) % NMAPS;
        if (pressed[VK_DOWN]) sel = (sel + 5) % NMAPS;
        if (pressed['L']) sel = rand() % NMAPS;
        if (mousePressed)
            for (i = 0; i < NMAPS; i++) {
                selectCell(i, &x, &y, &w, &h);
                if (mouseX >= x && mouseX < x + w && mouseY >= y && mouseY < y + h) sel = i;
            }
        if (sel != curMap) loadMap(sel);
        if (pressed[VK_RETURN] || (mousePressed && mouseX > winW * 0.72f && mouseY > winH - 110)) newGame();
        else if (pressed[VK_ESCAPE]) state = ST_SELECT;
        break; }
    case ST_PLAY:
        if (pressed[VK_ESCAPE]) { if (buyMenu) buyMenu = BM_CLOSED; else state = ST_PAUSE; }
        break;
    case ST_PAUSE:
        if (pressed[VK_ESCAPE] || pressed[VK_RETURN]) state = ST_PLAY;
        if (pressed['M']) state = ST_MENU;
        break;
    case ST_DEAD:
        if (pressed[VK_RETURN]) newGame();
        if (pressed[VK_ESCAPE]) state = ST_MENU;
        break;
    case ST_CLEAR:
        if (pressed[VK_RETURN]) { roundNo++; startRound(); }
        if (pressed[VK_ESCAPE]) state = ST_MENU;
        break;
    }
}

#ifdef SELFTEST
/* tylko do testow automatycznych - nie trafia do wydanej gry */
static void saveShot(const char *name)
{
    int w = winW, h = winH;
    unsigned char *px = (unsigned char *)malloc((size_t)w * h * 3);
    FILE *f = fopen(name, "wb");
    int y;
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, px);
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (y = h - 1; y >= 0; y--) fwrite(px + (size_t)y * w * 3, 1, (size_t)w * 3, f);
    fclose(f);
    free(px);
}
static void selfTest(void)
{
    int frame, i, r, cleared = 0, died = 0, stuck = 0;
    float dt = 1.0f / 60;
    FILE *log = fopen("test.log", "w");
    srand(7);
    render(); saveShot("menu.ppm"); SwapBuffers(hdc);
    /* 1: widok z bliska na przeciwnika */
    newGame();
    ppos = v3(11 * CELL, 0, 20.5f * CELL); yaw = 0; pitch = -0.05f;
    for (i = 1; i < nbots; i++) bots[i].alive = 0, bots[i].dead = 1;
    bots[0].pos = v3(11 * CELL + 0.2f, 0, 18.4f * CELL); bots[0].yaw = PI;
    render(); saveShot("game.ppm"); SwapBuffers(hdc);
    /* 2: automat gra: celuje w widocznych, idzie do pozostalych */
    for (r = 0; r < 12; r++) {
        float hpSum = 0;
        newGame(); difficulty = r % 3;
        for (frame = 0; frame < 60 * 180 && state == ST_PLAY; frame++) {
            int target = -1; V3 o = add(ppos, v3(0, eye, 0));
            memset(keys, 0, sizeof(keys)); mouseDX = mouseDY = 0; mouseDown = mousePressed = 0;
            for (i = 0; i < nbots; i++)
                if (bots[i].alive && visible(o, add(bots[i].pos, v3(0, 1.2f, 0)))) { target = i; break; }
            if (target >= 0) {
                V3 d = sub(add(bots[target].pos, v3(0, 1.2f, 0)), o);
                yaw = atan2f(d.x, -d.z); pitch = atan2f(d.y, sqrtf(d.x * d.x + d.z * d.z));
                mouseDown = 1; mousePressed = (frame % 8) == 0;
            } else {
                for (i = 0; i < nbots; i++) if (bots[i].alive) break;
                if (i < nbots) {
                    int nx, nz;
                    if (pathNext((int)(ppos.x / CELL), (int)(ppos.z / CELL), (int)(bots[i].pos.x / CELL), (int)(bots[i].pos.z / CELL), &nx, &nz)) {
                        yaw = atan2f((nx + 0.5f) * CELL - ppos.x, -((nz + 0.5f) * CELL - ppos.z)); pitch = 0; keys['W'] = 1;
                    }
                }
            }
            if (res[weapon] == 0 && mag[weapon] == 0) pressed['Q'] = 1;
            updatePlayer(dt); if (state == ST_PLAY) updateBots(dt); updateEffects(dt);
            memset(pressed, 0, sizeof(pressed));
            for (i = 0; i < nbots; i++) if (bots[i].alive && overlaps(bots[i].pos, 1.8f)) stuck++;
            if (target >= 0 && frame % 20 == 0 && r == 0 && frame < 2000) { render(); saveShot("fight.ppm"); SwapBuffers(hdc); }
        }
        hpSum = php;
        cleared += state == ST_CLEAR; died += state == ST_DEAD;
        fprintf(log, "gra %d poziom %d stan %d klatki %d hp %.0f trafieni %d/%d\n", r, difficulty, state, frame, hpSum, kills, nbots);
        if (r == 0) { render(); saveShot("end.ppm"); SwapBuffers(hdc); }
    }
    fprintf(log, "wygrane %d przegrane %d bot_w_scianie %d gl_error %d\n", cleared, died, stuck, (int)glGetError());
    state = ST_PAUSE; render(); saveShot("pause.ppm");
    fclose(log);
}
#endif

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prevInst, PWSTR cmd, int show)
{
    WNDCLASSW wc = { 0 };
    PIXELFORMATDESCRIPTOR pfd = { sizeof(pfd), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 32 };
    RAWINPUTDEVICE rid;
    RECT r = { 0, 0, 1280, 720 };
    LARGE_INTEGER freq, last, now;
    HGLRC rc;
    BOOL (WINAPI *swapInterval)(int);
    (void)prevInst; (void)cmd;

    SetProcessDPIAware();
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = wndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.lpszClassName = L"StrefaFPS";
    RegisterClassW(&wc);
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    hwnd = CreateWindowW(wc.lpszClassName, L"Strefa", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                         r.right - r.left, r.bottom - r.top, NULL, NULL, inst, NULL);
    hdc = GetDC(hwnd);
    pfd.cDepthBits = 24;
    if (!SetPixelFormat(hdc, ChoosePixelFormat(hdc, &pfd), &pfd) || !(rc = wglCreateContext(hdc)) || !wglMakeCurrent(hdc, rc)) {
        MessageBoxW(hwnd, L"Nie udało się uruchomić OpenGL. Zaktualizuj sterownik karty graficznej.", L"Strefa", MB_ICONERROR);
        return 1;
    }
    ShowWindow(hwnd, show);
    swapInterval = (BOOL (WINAPI *)(int))(void *)wglGetProcAddress("wglSwapIntervalEXT");
    if (swapInterval) swapInterval(1);

    rid.usUsagePage = 1; rid.usUsage = 2; rid.dwFlags = 0; rid.hwndTarget = hwnd;
    RegisterRawInputDevices(&rid, 1, sizeof(rid));

    srand((unsigned)GetTickCount());
    fontSmall = makeFont(22, FW_SEMIBOLD);
    fontTiny = makeFont(17, FW_SEMIBOLD);
    fontBig = makeFont(44, FW_BOLD);
    initWeaponTextures();
    initCharacters();
    initPropTextures();
    initPuffTexture();
    loadMap(0);
    initAudio();

#ifdef SELFTEST
    selfTest();
    return 0;
#endif

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    while (running) {
        MSG m;
        float dt;
        int wasPlaying = state == ST_PLAY;
        memset(pressed, 0, sizeof(pressed));
        mousePressed = mousePressedR = 0; mouseDX = mouseDY = 0; wheel = 0;
        while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
        QueryPerformanceCounter(&now);
        dt = (float)(now.QuadPart - last.QuadPart) / (float)freq.QuadPart;
        last = now;
        if (dt > 0.05f) dt = 0.05f;

        handleKeys();
        if (!wasPlaying) { mousePressed = mousePressedR = 0; mouseDX = mouseDY = 0; mouseDown = 0; }
        grabMouse(focused && state == ST_PLAY);
        if (state == ST_PLAY) {
            updatePlayer(dt);
            if (state == ST_PLAY) updateBots(dt);
        }
        if (state != ST_PAUSE) updateEffects(dt);
        pumpAudio();
        render();
        SwapBuffers(hdc);
        if (IsIconic(hwnd)) Sleep(50);
        else if (!swapInterval) Sleep(5);
        else Sleep(1);
    }
    grabMouse(0);
    if (audioOk) { waveOutReset(wo); waveOutClose(wo); }
    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(rc);
    return 0;
}
