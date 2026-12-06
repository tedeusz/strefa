/* STREFA - serwer gry sieciowej (etap 1: druzynowy deathmatch, do 10 graczy na strone).
 *
 * Slucha tylko na 127.0.0.1 (zwykly WebSocket); szyfrowanie (wss) zalatwia Apache jako posrednik, zob. docs/serwer.md.
 * Serwer decyduje o ruchu (sprawdza predkosc i kolizje tym samym kodem map co gra: kolizje.h) i o trafieniach
 * (promien kontra ukryte pudelka postaci z cofnieciem w czasie o opoznienie strzelajacego), zycie, amunicje i punkty.
 *
 * Kompilacja:  gcc -O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -fPIE -pie -Wl,-z,relro,-z,now serwer/serwer.c -o strefa-serwer -lm
 * Uruchomienie: ./strefa-serwer --port 7777 --kody /etc/strefa/kody-hosta.txt        (kody hosta: po jednym w wierszu, nie w repo)
 */
#define _GNU_SOURCE
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <poll.h>
#include <signal.h>
#include <stdarg.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define PI 3.14159265f
#define MWMAX 64
#define MHMAX 80
#define MW (mapSet[curMap].w)
#define MH (mapSet[curMap].h)
#define CELL 2.0f
#define WALL_H 3.6f
#define RADIUS 0.35f
#define MAX_BOX (MWMAX * MHMAX)
typedef struct { float x, y, z; } V3;
typedef struct { V3 mn, mx; int tex; } Box;
static int curMap;
#include "../mapy.h"
static const MapDef *mapSet = MAPS;
static Box boxes[MAX_BOX];
static int nbox;
static V3 v3(float x, float y, float z) { V3 v = { x, y, z }; return v; }
static V3 add(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static V3 sub(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static V3 mul(V3 a, float s) { return v3(a.x * s, a.y * s, a.z * s); }
static float len(V3 a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
static V3 norm(V3 a) { float l = len(a); return l > 1e-6f ? mul(a, 1.0f / l) : a; }
static float lvlTop;
#include "../kolizje.h"
#include "bron_tab.h"
#include "ws.h"

/* ---------------------------------------------------------------- ustawienia */
#define PROTO 1
#define MAXCONN 64
#define MAXROOM 8
#define MAXP 20
#define PER_SIDE 10
#define TICK_MS 50
#define MSG_MAX 2048
#define INBUF 4096
#define OUTBUF 32768
#define HIST 24
#define MATCH_MS (10 * 60 * 1000)
#define FRAG_LIMIT 50
#define RESPAWN_MS 3000
#define PROTECT_MS 2000
#define BUY_MS 8000                /* tyle po odrodzeniu mozna zmienic bron (klient pokazuje 7 s) */
#define MAX_IP_CONN 4
#define NIP 128

enum { ST_HTTP, ST_HELLO, ST_LOBBY, ST_ROOM };
enum { RS_LOBBY, RS_PLAY, RS_END };
enum { HG_HEAD, HG_CHEST, HG_STOMACH, HG_LEGS };
static const float HG_MULT[4] = { 4.0f, 1.0f, 1.25f, 0.75f };

typedef struct { int t; V3 p; int crouch; } Hist;
typedef struct Room Room;
typedef struct {
    int used, fd, stage, closing, inN, outN;
    unsigned char in[INBUF], out[OUTBUF];
    char ip[48];
    long long born, lastRx, tokT;
    double tokens;
    char name[24];
    int ch, wantSide;
    Room *room;
    int slot;
    /* gra */
    int side, alive, hp, epoch, kills, deaths, flags, viol;
    long long protectUntil, respawnAt, spawnAt, violT, lastS;
    V3 pos;
    float yaw, pitch, budH, budU;
    int weapon, primary, secondary, pickP, pickS, reloading;
    int mag[W_COUNT], res[W_COUNT];
    long long nextShot, reloadEnd;
    Hist hist[HIST];
    int hn;
} Conn;

struct Room {
    int used, map, classic, state, host, score[2], nsp[2], nbox;
    char code[9];
    Conn *p[MAXP];
    long long endAt, resetAt, lastSb;
    float top;
    Box boxes[MAX_BOX];
    V3 sp[2][96];
};

static Conn conns[MAXCONN];
static Room rooms[MAXROOM];
static Room *loaded;
static struct { char ip[48]; int fails, conns; long long firstFail, banUntil; } ips[NIP];
static char hostCodes[16][64];
static int nHostCodes;
static const char *wsPath = "/";
static volatile sig_atomic_t stopFlag;
static int tickNo;

static long long nowMs(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}
static void logf_(const char *fmt, ...)
{
    char ts[32];
    time_t t = time(NULL);
    va_list ap;
    strftime(ts, sizeof ts, "%Y-%m-%d %H:%M:%S", localtime(&t));
    printf("%s ", ts);
    va_start(ap, fmt); vprintf(fmt, ap); va_end(ap);
    printf("\n"); fflush(stdout);
}
static void randBytes(void *p, size_t n)
{
    unsigned char *b = p;
    while (n) {
        ssize_t r = getrandom(b, n, 0);
        if (r < 0) { if (errno == EINTR) continue; perror("getrandom"); exit(1); }
        b += r; n -= (size_t)r;
    }
}
static int randInt(int n) { unsigned v; randBytes(&v, sizeof v); return (int)(v % (unsigned)n); }
static int ctEq(const char *a, const char *b)     /* porownanie w stalym czasie */
{
    size_t la = strlen(a), lb = strlen(b), i;
    unsigned char d = (unsigned char)(la != lb);
    for (i = 0; i < la; i++) d |= (unsigned char)(a[i] ^ b[i % (lb ? lb : 1)]);
    return d == 0;
}

/* ---------------------------------------------------------------- IP: limity i blokady po nieudanych kodach */
static int ipSlot(const char *ip, int create)
{
    int i, free_ = -1;
    for (i = 0; i < NIP; i++) {
        if (ips[i].ip[0] && !strcmp(ips[i].ip, ip)) return i;
        if (!ips[i].ip[0] && free_ < 0) free_ = i;
    }
    if (!create) return -1;
    if (free_ < 0) {                               /* tablica pelna: wyrzuc wpis bez polaczen i blokady */
        long long n = nowMs();
        for (i = 0; i < NIP; i++) if (!ips[i].conns && ips[i].banUntil < n) { free_ = i; break; }
        if (free_ < 0) return -1;
    }
    memset(&ips[free_], 0, sizeof ips[free_]);
    snprintf(ips[free_].ip, sizeof ips[free_].ip, "%s", ip);
    return free_;
}
static int ipBanned(const char *ip) { int s = ipSlot(ip, 0); return s >= 0 && ips[s].banUntil > nowMs(); }
static void ipFail(const char *ip)
{
    int s = ipSlot(ip, 1);
    long long n = nowMs();
    if (s < 0) return;
    if (n - ips[s].firstFail > 5 * 60 * 1000) { ips[s].fails = 0; ips[s].firstFail = n; }
    if (++ips[s].fails >= 6) { ips[s].banUntil = n + 15 * 60 * 1000; ips[s].fails = 0; logf_("blokada adresu %s na 15 minut (zle kody)", ip); }
}

/* ---------------------------------------------------------------- wysylanie */
static void sendRaw(Conn *c, int opcode, const void *data, int n)
{
    int k;
    if (!c->used || c->closing) return;
    k = wsFrame(c->out + c->outN, OUTBUF - c->outN, opcode, data, n);
    if (k < 0) { c->closing = 1; return; }          /* za wolny odbiorca: rozlaczamy */
    c->outN += k;
}
static void sendf(Conn *c, const char *fmt, ...)
{
    char b[MSG_MAX];
    int n;
    va_list ap;
    va_start(ap, fmt); n = vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
    if (n > 0 && n < (int)sizeof b) sendRaw(c, 1, b, n);
}
static void sendRoom(Room *r, Conn *except, const char *fmt, ...)
{
    char b[MSG_MAX];
    int n, i;
    va_list ap;
    va_start(ap, fmt); n = vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
    if (n <= 0 || n >= (int)sizeof b) return;
    for (i = 0; i < MAXP; i++) if (r->p[i] && r->p[i] != except) sendRaw(r->p[i], 1, b, n);
}

/* ---------------------------------------------------------------- pokoj: mapa */
static void useRoom(Room *r)
{
    if (loaded == r) return;
    mapSet = r->classic ? CLASSIC : MAPS;
    curMap = r->map;
    nbox = r->nbox;
    memcpy(boxes, r->boxes, (size_t)r->nbox * sizeof(Box));
    lvlTop = r->top;
    loaded = r;
}
static void roomLoadMap(Room *r)
{
    int x, z, s;
    loaded = NULL;
    mapSet = r->classic ? CLASSIC : MAPS;
    curMap = r->map;
    buildMap();
    r->nbox = nbox;
    memcpy(r->boxes, boxes, (size_t)nbox * sizeof(Box));
    r->top = lvlTop;
    r->nsp[0] = r->nsp[1] = 0;
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            char ch = mapSet[curMap].row[z][x];
            if (ch != 'T' && ch != 'J') continue;
            s = ch == 'J';
            if (r->nsp[s] < 96) {
                float px = (x + 0.5f) * CELL, pz = (z + 0.5f) * CELL;
                r->sp[s][r->nsp[s]++] = v3(px, groundAt(x, z, px, pz), pz);
            }
        }
    loaded = r;
}

/* ---------------------------------------------------------------- pomocnicze o graczach */
static int isGun(int w) { return w > W_KNIFE && w < W_HE; }
static int isPistol(int w) { return w >= W_GLOCK && w <= W_ELITE; }
static int isPrimary(int w) { return w >= W_M3 && w < W_HE; }
static float eyeOf(const Conn *c) { return (c->flags & 1) ? 1.05f : 1.65f; }
static int sideCount(Room *r, int side)
{
    int i, n = 0;
    for (i = 0; i < MAXP; i++) if (r->p[i] && r->p[i]->side == side) n++;
    return n;
}
static int roomCount(Room *r) { int i, n = 0; for (i = 0; i < MAXP; i++) n += r->p[i] != NULL; return n; }

static void lobbySend(Room *r)
{
    char b[MSG_MAX];
    int i, n = 0, o;
    o = snprintf(b, sizeof b, "LOB %d %d %d %d %d", r->map, r->classic, r->state, r->host, roomCount(r));
    for (i = 0; i < MAXP && o < (int)sizeof b - 80; i++)
        if (r->p[i]) o += snprintf(b + o, sizeof b - o, " %d,%d,%d,%s", i, r->p[i]->side, r->p[i]->ch, r->p[i]->name), n++;
    sendRoom(r, NULL, "%s", b);
}

static void giveLoadout(Conn *c)
{
    int i;
    c->primary = c->pickP;
    c->secondary = c->pickS >= 0 ? c->pickS : (c->side == 0 ? W_GLOCK : W_USP);
    for (i = 0; i < W_COUNT; i++) { c->mag[i] = SW[i].mag; c->res[i] = SW[i].reserve; }
    c->weapon = c->primary >= 0 ? c->primary : c->secondary;
    c->reloading = 0;
    c->nextShot = 0;
}
static void ammoSend(Conn *c)
{
    sendf(c, "AM %d %d %d %d", c->weapon, c->mag[c->weapon], c->res[c->weapon], c->reloading);
}
static void loadoutSend(Conn *c) { sendf(c, "LD %d %d %d", c->primary, c->secondary, c->weapon); }

static void spawn(Room *r, Conn *c, long long now)
{
    int tries, k, best = 0, s = c->side;
    float bestD = -1;
    if (r->nsp[s] <= 0) { c->pos = v3(CELL * 3, 0, CELL * 3); }
    else {
        for (tries = 0; tries < 8; tries++) {
            int cand = randInt(r->nsp[s]);
            float dmin = 1e9f;
            for (k = 0; k < MAXP; k++) {
                Conn *o = r->p[k];
                if (!o || o == c || !o->alive || o->side == c->side) continue;
                { float dx = o->pos.x - r->sp[s][cand].x, dz = o->pos.z - r->sp[s][cand].z, d = dx * dx + dz * dz; if (d < dmin) dmin = d; }
            }
            if (dmin > bestD) { bestD = dmin; best = cand; }
        }
        c->pos = r->sp[s][best];
    }
    c->yaw = s == 0 ? 0 : PI;
    c->pitch = 0; c->flags = 0;
    c->alive = 1; c->hp = 100; c->epoch++;
    c->protectUntil = now + PROTECT_MS;
    c->spawnAt = now;
    c->budH = c->budU = 1.5f;
    c->lastS = now;
    c->hn = 0;
    giveLoadout(c);
    sendf(c, "SP %d %d %d %d %d", c->epoch, (int)lroundf(c->pos.x * 100), (int)lroundf(c->pos.y * 100), (int)lroundf(c->pos.z * 100), (int)lroundf(c->yaw * 1000));
    loadoutSend(c);
    ammoSend(c);
}

static void matchStart(Room *r, long long now)
{
    int i;
    r->state = RS_PLAY;
    r->score[0] = r->score[1] = 0;
    r->endAt = now + MATCH_MS;
    r->lastSb = 0;
    useRoom(r);
    for (i = 0; i < MAXP; i++)
        if (r->p[i]) {
            Conn *c = r->p[i];
            c->kills = c->deaths = 0;
            sendf(c, "GO %d %d %d", r->map, r->classic, MATCH_MS / 1000);
            spawn(r, c, now);
        }
    lobbySend(r);
    logf_("poczatek meczu: mapa %d%s, %d graczy", r->map, r->classic ? " (klasyczna)" : "", roomCount(r));
}
static void matchEnd(Room *r, long long now, int why)
{
    int win = r->score[0] > r->score[1] ? 0 : r->score[1] > r->score[0] ? 1 : -1;
    (void)why;
    r->state = RS_END;
    r->resetAt = now + 10000;
    sendRoom(r, NULL, "END %d %d %d", win, r->score[0], r->score[1]);
    logf_("koniec meczu: %d : %d", r->score[0], r->score[1]);
}
static void sbSend(Room *r, long long now)
{
    char b[MSG_MAX];
    int i, o;
    o = snprintf(b, sizeof b, "SB %d %d %d %d", (int)((r->endAt - now) / 1000 > 0 ? (r->endAt - now) / 1000 : 0), r->score[0], r->score[1], roomCount(r));
    for (i = 0; i < MAXP; i++)
        if (r->p[i]) o += snprintf(b + o, sizeof b - o, " %d,%d,%d", i, r->p[i]->kills, r->p[i]->deaths);
    sendRoom(r, NULL, "%s", b);
}

static void roomLeave(Conn *c)
{
    Room *r = c->room;
    int i;
    if (!r) return;
    r->p[c->slot] = NULL;
    c->room = NULL;
    if (c->stage == ST_ROOM) c->stage = ST_LOBBY;
    if (!roomCount(r)) { r->used = 0; if (loaded == r) loaded = NULL; logf_("pokoj zamkniety"); return; }
    if (r->host == c->slot) {
        for (i = 0; i < MAXP; i++) if (r->p[i]) { r->host = i; break; }
    }
    sendRoom(r, NULL, "LEFT %d", c->slot);
    lobbySend(r);
}

static void connClose(Conn *c)
{
    int s;
    if (!c->used) return;
    roomLeave(c);
    s = ipSlot(c->ip, 0);
    if (s >= 0 && ips[s].conns > 0) ips[s].conns--;
    close(c->fd);
    memset(c, 0, sizeof *c);
}

/* ---------------------------------------------------------------- walidacja ruchu */
static int svOverlaps(V3 p, float h, float r)
{
    int i;
    if (terrainBlocks(p, h, r)) return 1;
    for (i = 0; i < nbox; i++) {
        Box *b = &boxes[i];
        if (p.x + r > b->mn.x && p.x - r < b->mx.x && p.z + r > b->mn.z && p.z - r < b->mx.z && p.y + h > b->mn.y && p.y < b->mx.y - 0.00001f) return 1;
    }
    return 0;
}

static void correct(Conn *c, long long now)
{
    c->epoch++;
    c->budH = c->budU = 0.5f;
    c->lastS = now;
    sendf(c, "C %d %d %d %d", c->epoch, (int)lroundf(c->pos.x * 100), (int)lroundf(c->pos.y * 100), (int)lroundf(c->pos.z * 100));
    if (now - c->violT > 10000) { c->viol = 0; c->violT = now; }
    if (++c->viol > 60) { logf_("rozlaczono gracza %s: za duzo naruszen ruchu", c->ip); c->closing = 1; }
}

static void onState(Conn *c, int epoch, V3 p, float yaw, float pitch, int flags, long long now)
{
    Room *r = c->room;
    float dt, dx, dz, dh, dy;
    int steps, i;
    if (!r || r->state != RS_PLAY || !c->alive || epoch != c->epoch) return;
    if (!(p.x == p.x) || !(p.y == p.y) || !(p.z == p.z)) return;
    useRoom(r);
    dt = (float)(now - c->lastS) / 1000.0f;
    if (dt < 0.001f) dt = 0.001f;
    if (dt > 0.5f) dt = 0.5f;
    c->lastS = now;
    c->budH = fminf(c->budH + 7.5f * dt, 1.5f);
    c->budU = fminf(c->budU + 9.0f * dt, 1.5f);
    dx = p.x - c->pos.x; dz = p.z - c->pos.z; dy = p.y - c->pos.y;
    dh = sqrtf(dx * dx + dz * dz);
    if (p.x < 0 || p.z < 0 || p.x > MW * CELL || p.z > MH * CELL || p.y < -1.0f || p.y > 40.0f || dh > c->budH || (dy > 0 && dy > c->budU) || (dy < 0 && -dy > 40.0f * dt + 1.0f)) { correct(c, now); return; }
    steps = (int)(sqrtf(dh * dh + dy * dy) / 0.2f) + 1;
    for (i = 1; i <= steps; i++) {
        float t = (float)i / steps;
        V3 q = v3(c->pos.x + dx * t, c->pos.y + dy * t + 0.05f, c->pos.z + dz * t);
        if (svOverlaps(q, 1.0f, RADIUS - 0.04f)) { correct(c, now); return; }
    }
    c->budH -= dh;
    if (dy > 0) c->budU -= dy;
    c->pos = p;
    c->yaw = yaw; c->pitch = pitch;
    c->flags = flags & 7;
    if (c->hn == 0 || now - c->hist[(c->hn - 1) % HIST].t >= 25) {
        Hist *h = &c->hist[c->hn % HIST];
        h->t = (int)now; h->p = p; h->crouch = flags & 1;
        c->hn++;
    }
}

/* polozenie gracza o czasie t (cofniecie w czasie dla trafien) */
static V3 posAt(const Conn *c, long long t, int *crouch)
{
    int n = c->hn < HIST ? c->hn : HIST, i;
    const Hist *a = NULL, *b = NULL;
    *crouch = c->flags & 1;
    if (n < 2) return c->pos;
    for (i = c->hn - 1; i >= c->hn - n; i--) {
        const Hist *h = &c->hist[i % HIST];
        if (h->t <= t) { a = h; break; }
        b = h;
    }
    if (!a) return c->hist[(c->hn - n) % HIST].p;
    *crouch = a->crouch;
    if (!b || b->t == a->t) return a->p;
    {
        float f = (float)(t - a->t) / (float)(b->t - a->t);
        return add(a->p, mul(sub(b->p, a->p), f));
    }
}

/* ---------------------------------------------------------------- obrazenia */
static void slay(Room *r, Conn *v, Conn *a, int w, int head, long long now)
{
    v->alive = 0; v->deaths++; v->hp = 0;
    v->respawnAt = now + RESPAWN_MS;
    if (a && a != v) {
        if (a->side == v->side) { a->kills--; r->score[a->side]--; }
        else { a->kills++; r->score[a->side]++; }
    } else r->score[v->side]--, v->kills--;
    sendRoom(r, NULL, "KL %d %d %d %d", a ? a->slot : -1, v->slot, w, head);
    sbSend(r, now);
    if (r->score[0] >= FRAG_LIMIT || r->score[1] >= FRAG_LIMIT) matchEnd(r, now, 1);
}
static void hurt(Room *r, Conn *v, Conn *a, float dmg, int w, int head, long long now)
{
    int d = (int)(dmg + 0.5f);
    if (d < 1 || !v->alive || now < v->protectUntil) return;
    v->hp -= d;
    if (a) sendf(a, "H %d %d %d", v->slot, d, head);
    sendf(v, "D %d %d", a ? a->slot : -1, d);
    if (v->hp <= 0) slay(r, v, a, w, head, now);
}

static int rayVsPlayer(const Conn *t, V3 pos, int crouch, V3 o, V3 d, float *best, int *group)
{
    float t0, hb = crouch ? 1.2f : 1.46f, ht = crouch ? 1.26f : 1.86f, hl = crouch ? 0.86f : 1.46f;
    int hit = 0;
    (void)t;
    t0 = rayBox(o, d, v3(pos.x - 0.19f, pos.y + hl, pos.z - 0.19f), v3(pos.x + 0.19f, pos.y + ht, pos.z + 0.19f));
    if (t0 >= 0 && t0 < *best) { *best = t0; *group = HG_HEAD; hit = 1; }
    t0 = rayBox(o, d, v3(pos.x - 0.34f, pos.y, pos.z - 0.34f), v3(pos.x + 0.34f, pos.y + hb, pos.z + 0.34f));
    if (t0 >= 0 && t0 < *best) {
        float y = o.y + d.y * t0 - pos.y;
        *best = t0; hit = 1; *group = y < 0.86f ? HG_LEGS : y < 1.10f ? HG_STOMACH : HG_CHEST;
    }
    return hit;
}

static void onFire(Conn *c, int epoch, int w, int age, V3 o, int n, V3 *dirs, long long now)
{
    Room *r = c->room;
    const SWeap *sw;
    float dmgSum[MAXP], head[MAXP];
    int i, k;
    if (!r || r->state != RS_PLAY || !c->alive || epoch != c->epoch) return;
    if (w != c->weapon || !isGun(w) || c->reloading || c->mag[w] <= 0) return;
    sw = &SW[w];
    if (now < c->nextShot - 15) return;
    if (n < 1 || n > sw->pellets) return;
    {
        float ex = o.x - c->pos.x, ey = o.y - (c->pos.y + 1.4f), ez = o.z - c->pos.z;
        if (ex * ex + ey * ey + ez * ez > 1.2f * 1.2f) return;           /* promien musi wychodzic z okolicy postaci */
    }
    c->mag[w]--;
    c->nextShot = now + (long long)(60000.0f / sw->rpm * 0.9f);
    ammoSend(c);
    sendRoom(r, c, "X %d %d", c->slot, w);
    useRoom(r);
    if (age < 0) age = 0;
    if (age > 400) age = 400;
    for (i = 0; i < MAXP; i++) dmgSum[i] = head[i] = 0;
    for (k = 0; k < n; k++) {
        V3 d = dirs[k];
        float l = len(d), best, wall;
        int hit = -1, group = HG_CHEST;
        if (l < 0.9f || l > 1.1f) continue;
        d = mul(d, 1.0f / l);
        wall = rayWorld(o, d, 100.0f);
        best = wall;
        for (i = 0; i < MAXP; i++) {
            Conn *t = r->p[i];
            int cr;
            V3 tp;
            if (!t || t == c || !t->alive) continue;
            tp = posAt(t, now - age, &cr);
            if (rayVsPlayer(t, tp, cr, o, d, &best, &group)) hit = i;
        }
        if (hit >= 0) {
            float raw = sw->dmg * powf(sw->range, best / 9.525f) * HG_MULT[group];
            dmgSum[hit] += raw;
            if (group == HG_HEAD) head[hit] = 1;
        }
    }
    for (i = 0; i < MAXP; i++) if (dmgSum[i] > 0 && r->p[i]) hurt(r, r->p[i], c, dmgSum[i], w, (int)head[i], now);
}

static void onKnife(Conn *c, int epoch, int heavy, long long now)
{
    Room *r = c->room;
    int i, hit = -1;
    float nearest, range = heavy ? 1.9f : 2.2f, dmg;
    V3 o;
    if (!r || r->state != RS_PLAY || !c->alive || epoch != c->epoch || c->weapon != W_KNIFE || now < c->nextShot - 15) return;
    c->nextShot = now + (long long)((heavy ? 1000 : 450) * 0.85f);
    useRoom(r);
    o = add(c->pos, v3(0, eyeOf(c), 0));
    nearest = range;
    for (i = 0; i < MAXP; i++) {
        Conn *t = r->p[i];
        float dx, dz, d, ang;
        if (!t || t == c || !t->alive) continue;
        dx = t->pos.x - c->pos.x; dz = t->pos.z - c->pos.z; d = sqrtf(dx * dx + dz * dz);
        if (d > nearest || fabsf(t->pos.y - c->pos.y) > 1.2f) continue;
        ang = atan2f(dx, -dz) - c->yaw;
        while (ang > PI) ang -= 2 * PI;
        while (ang < -PI) ang += 2 * PI;
        if (fabsf(ang) > 0.7f) continue;
        { V3 to = add(t->pos, v3(0, 1.2f, 0)), dd = sub(to, o); float l = len(dd); if (rayWorld(o, norm(dd), l) < l - 0.01f) continue; }
        hit = i; nearest = d;
    }
    if (hit < 0) return;
    {
        Conn *t = r->p[hit];
        float dx = t->pos.x - c->pos.x, dz = t->pos.z - c->pos.z, d = sqrtf(dx * dx + dz * dz), back = d > 0.01f ? (sinf(t->yaw) * dx - cosf(t->yaw) * dz) / d : 0;
        dmg = heavy ? (back > 0.4f ? 180.0f : 65.0f) : (back > 0.4f ? 90.0f : SW[W_KNIFE].dmg);
        hurt(r, t, c, dmg, W_KNIFE, 0, now);
    }
}

/* ---------------------------------------------------------------- polecenia */
static int cleanName(const char *in, char *out, int cap)
{
    int n = 0;
    for (; *in && n < cap - 1; in++) {
        unsigned char ch = (unsigned char)*in;
        if (ch <= 0x20 || ch == 0x7f || ch == ',' || ch == ':' || ch == '<' || ch == '>' || ch == '"' || ch == '\\') continue;
        out[n++] = (char)ch;
    }
    out[n] = 0;
    if (!n) { snprintf(out, cap, "Gracz"); return 5; }
    return n;
}

static int toInt(const char *s, int lo, int hi, int *out)
{
    char *e;
    long v;
    if (!*s) return 0;
    v = strtol(s, &e, 10);
    if (*e || v < lo || v > hi) return 0;
    *out = (int)v;
    return 1;
}

static void cmdNew(Conn *c, int argc, char **argv)
{
    int i, map, cl, ok = 0;
    Room *r = NULL;
    if (argc != 4 || !toInt(argv[2], 0, NMAPS - 1, &map) || !toInt(argv[3], 0, 1, &cl)) { sendf(c, "ERR args"); return; }
    for (i = 0; i < nHostCodes; i++) ok |= ctEq(argv[1], hostCodes[i]);
    if (!nHostCodes || !ok) { ipFail(c->ip); sendf(c, "ERR code"); logf_("zly kod hosta z %s", c->ip); return; }
    for (i = 0; i < MAXROOM; i++) if (!rooms[i].used) { r = &rooms[i]; break; }
    if (!r) { sendf(c, "ERR rooms"); return; }
    memset(r, 0, sizeof *r);
    r->used = 1; r->map = map; r->classic = cl; r->state = RS_LOBBY;
    for (;;) {                                   /* kod zaproszenia: 8 znakow bez mylacych (I, O, 0, 1), losowy */
        static const char A[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
        int k, dup = 0;
        for (k = 0; k < 8; k++) r->code[k] = A[randInt(32)];
        r->code[8] = 0;
        for (k = 0; k < MAXROOM; k++) if (&rooms[k] != r && rooms[k].used && !strcmp(rooms[k].code, r->code)) dup = 1;
        if (!dup) break;
    }
    roomLoadMap(r);
    r->p[0] = c; c->room = r; c->slot = 0; c->side = c->wantSide; r->host = 0;
    c->stage = ST_ROOM;
    sendf(c, "ROOM %s %d", r->code, 0);
    lobbySend(r);
    logf_("nowy pokoj (mapa %d%s)", map, cl ? ", klasyczna" : "");
}

static void cmdJoin(Conn *c, int argc, char **argv)
{
    int i, k;
    Room *r = NULL;
    char code[16];
    if (argc != 2 || strlen(argv[1]) > 12) { sendf(c, "ERR args"); return; }
    for (i = 0; argv[1][i]; i++) code[i] = (char)toupper((unsigned char)argv[1][i]);
    code[i] = 0;
    for (i = 0; i < MAXROOM; i++) if (rooms[i].used && ctEq(code, rooms[i].code)) r = &rooms[i];
    if (!r) { ipFail(c->ip); sendf(c, "ERR code"); return; }
    {
        int s = c->wantSide;
        if (sideCount(r, s) >= PER_SIDE) s = 1 - s;
        if (sideCount(r, s) >= PER_SIDE) { sendf(c, "ERR full"); return; }
        c->side = s;
    }
    for (k = 0; k < MAXP && r->p[k]; k++) ;
    if (k >= MAXP) { sendf(c, "ERR full"); return; }
    r->p[k] = c; c->room = r; c->slot = k; c->stage = ST_ROOM;
    c->kills = c->deaths = 0; c->alive = 0;
    sendf(c, "JOINED %d %d %d %d", k, c->side, r->map, r->classic);
    lobbySend(r);
    if (r->state == RS_PLAY) {
        long long now = nowMs();
        sendf(c, "GO %d %d %d", r->map, r->classic, (int)((r->endAt - now) / 1000));
        spawn(r, c, now);
        sbSend(r, now);
    }
}

static void handleMsg(Conn *c, char *msg, long long now)
{
    char *argv[64];
    int argc = 0;
    char *p = msg;
    while (*p && argc < 64) {
        while (*p == ' ') *p++ = 0;
        if (!*p) break;
        argv[argc++] = p;
        while (*p && *p != ' ') p++;
    }
    if (*p && argc == 64) return;
    if (!argc) return;
    if (c->stage == ST_HELLO) {
        int proto, ch, side;
        if (strcmp(argv[0], "HI") || argc != 5 || !toInt(argv[1], 0, 1000, &proto) || !toInt(argv[3], 0, 99, &ch) || !toInt(argv[4], 0, 1, &side)) { sendf(c, "ERR hello"); c->closing = 1; return; }
        if (proto != PROTO) { sendf(c, "ERR version %d", PROTO); c->closing = 1; return; }
        cleanName(argv[2], c->name, sizeof c->name);
        c->ch = ch; c->wantSide = side;
        c->stage = ST_LOBBY;
        sendf(c, "OK %d", PROTO);
        return;
    }
    if (!strcmp(argv[0], "PING") && argc == 2) { sendf(c, "PONG %.20s", argv[1]); return; }
    if (!strcmp(argv[0], "BYE")) { c->closing = 1; return; }
    if (c->stage == ST_LOBBY) {
        if (!strcmp(argv[0], "NEW")) cmdNew(c, argc, argv);
        else if (!strcmp(argv[0], "JOIN")) cmdJoin(c, argc, argv);
        return;
    }
    if (c->stage != ST_ROOM || !c->room) return;
    {
        Room *r = c->room;
        const char *cmd = argv[0];
        if (!strcmp(cmd, "S") && argc == 8) {
            int e, x, y, z, yw, pt, fl;
            if (toInt(argv[1], 0, 1 << 30, &e) && toInt(argv[2], -10000000, 10000000, &x) && toInt(argv[3], -10000000, 10000000, &y) && toInt(argv[4], -10000000, 10000000, &z) &&
                toInt(argv[5], -100000, 100000, &yw) && toInt(argv[6], -100000, 100000, &pt) && toInt(argv[7], 0, 255, &fl))
                onState(c, e, v3(x / 100.0f, y / 100.0f, z / 100.0f), yw / 1000.0f, pt / 1000.0f, fl, now);
        } else if (!strcmp(cmd, "F") && argc >= 9) {
            int e, w, age, n, i, ox, oy, oz;
            V3 d[16];
            if (toInt(argv[1], 0, 1 << 30, &e) && toInt(argv[2], 0, W_COUNT - 1, &w) && toInt(argv[3], 0, 100000, &age) &&
                toInt(argv[4], -10000000, 10000000, &ox) && toInt(argv[5], -10000000, 10000000, &oy) && toInt(argv[6], -10000000, 10000000, &oz) && toInt(argv[7], 1, 16, &n) && argc == 8 + n * 3) {
                for (i = 0; i < n; i++) {
                    int a, b, cc;
                    if (!toInt(argv[8 + i * 3], -20000, 20000, &a) || !toInt(argv[9 + i * 3], -20000, 20000, &b) || !toInt(argv[10 + i * 3], -20000, 20000, &cc)) return;
                    d[i] = v3(a / 10000.0f, b / 10000.0f, cc / 10000.0f);
                }
                onFire(c, e, w, age, v3(ox / 100.0f, oy / 100.0f, oz / 100.0f), n, d, now);
            }
        } else if (!strcmp(cmd, "K") && argc == 3) {
            int e, h;
            if (toInt(argv[1], 0, 1 << 30, &e) && toInt(argv[2], 0, 1, &h)) onKnife(c, e, h, now);
        } else if (!strcmp(cmd, "G") && argc == 2) {
            int w;
            if (toInt(argv[1], 0, W_COUNT - 1, &w) && c->alive && (w == W_KNIFE || w == c->primary || w == c->secondary) && w != c->weapon) {
                c->weapon = w; c->reloading = 0;
                c->nextShot = now + 300;                               /* czas na wyciagniecie */
                ammoSend(c);
            }
        } else if (!strcmp(cmd, "L") && argc == 1) {
            int w = c->weapon;
            if (c->alive && isGun(w) && !c->reloading && c->mag[w] < SW[w].mag && c->res[w] > 0) {
                float t = SW[w].kind == K_SHOTGUN ? SW[w].reload * (SW[w].mag - c->mag[w]) : SW[w].reload;
                c->reloading = 1; c->reloadEnd = now + (long long)(t * 1000);
                ammoSend(c);
            }
        } else if (!strcmp(cmd, "PICK") && argc == 2) {
            int w;
            if (toInt(argv[1], 0, W_COUNT - 1, &w) && isGun(w)) {
                if (isPistol(w)) c->pickS = w; else if (isPrimary(w)) c->pickP = w;
                if (c->alive && now - c->spawnAt < BUY_MS) { giveLoadout(c); loadoutSend(c); ammoSend(c); }
            }
        } else if (!strcmp(cmd, "MAP") && argc == 3 && r->host == c->slot && r->state == RS_LOBBY) {
            int m, cl;
            if (toInt(argv[1], 0, NMAPS - 1, &m) && toInt(argv[2], 0, 1, &cl)) { r->map = m; r->classic = cl; roomLoadMap(r); lobbySend(r); }
        } else if (!strcmp(cmd, "GO") && argc == 1 && r->host == c->slot && r->state == RS_LOBBY) matchStart(r, now);
        else if (!strcmp(cmd, "SIDE") && argc == 2 && r->state == RS_LOBBY) {
            int s;
            if (toInt(argv[1], 0, 1, &s) && s != c->side && sideCount(r, s) < PER_SIDE) { c->side = s; lobbySend(r); }
        } else if (!strcmp(cmd, "LEAVE")) { roomLeave(c); }
    }
}

/* ---------------------------------------------------------------- polaczenia */
static void sendHttpError(Conn *c, const char *line)
{
    char b[160];
    int n = snprintf(b, sizeof b, "HTTP/1.1 %s\r\nConnection: close\r\nContent-Length: 0\r\n\r\n", line);
    if (c->outN + n < OUTBUF) { memcpy(c->out + c->outN, b, n); c->outN += n; }
    c->closing = 1;
}

static const char *hdr(const char *req, const char *name, char *out, int cap)
{
    size_t nl = strlen(name);
    const char *p = req;
    while ((p = strstr(p, "\r\n"))) {
        p += 2;
        if (!strncasecmp(p, name, nl) && p[nl] == ':') {
            const char *v = p + nl + 1;
            int n = 0;
            while (*v == ' ') v++;
            while (v[n] && v[n] != '\r' && n < cap - 1) { out[n] = v[n]; n++; }
            out[n] = 0;
            return out;
        }
    }
    return NULL;
}

static void doHandshake(Conn *c)
{
    char *end, key[80], tmp[200], acc[32], path[128];
    char *req = (char *)c->in;
    int hl, i, s;
    c->in[c->inN < INBUF ? c->inN : INBUF - 1] = 0;
    end = strstr(req, "\r\n\r\n");
    if (!end) { if (c->inN >= INBUF - 1) sendHttpError(c, "431 Request Header Fields Too Large"); return; }
    hl = (int)(end - req) + 4;
    if (strncmp(req, "GET ", 4)) { sendHttpError(c, "405 Method Not Allowed"); return; }
    for (i = 0; req[4 + i] && req[4 + i] != ' ' && i < 127; i++) path[i] = req[4 + i];
    path[i] = 0;
    if (strcmp(path, wsPath)) { sendHttpError(c, "404 Not Found"); return; }
    if (!hdr(req, "Upgrade", tmp, sizeof tmp) || strcasecmp(tmp, "websocket")) { sendHttpError(c, "400 Bad Request"); return; }
    if (!hdr(req, "Sec-WebSocket-Key", key, sizeof key) || strlen(key) < 16 || strlen(key) > 40) { sendHttpError(c, "400 Bad Request"); return; }
    if (!hdr(req, "Sec-WebSocket-Version", tmp, sizeof tmp) || strcmp(tmp, "13")) { sendHttpError(c, "426 Upgrade Required"); return; }
    if (hdr(req, "X-Forwarded-For", tmp, sizeof tmp)) {         /* za Apache: ostatni wpis dodal on sam */
        char *last = strrchr(tmp, ',');
        char *ipv = last ? last + 1 : tmp;
        while (*ipv == ' ') ipv++;
        for (i = 0; ipv[i] && ipv[i] != ' ' && i < 46; i++) c->ip[i] = ipv[i];
        c->ip[i] = 0;
        for (i = 0; c->ip[i]; i++) if (!(isxdigit((unsigned char)c->ip[i]) || c->ip[i] == '.' || c->ip[i] == ':')) { snprintf(c->ip, sizeof c->ip, "?"); break; }
    }
    s = ipSlot(c->ip, 1);
    if (ipBanned(c->ip)) { sendHttpError(c, "403 Forbidden"); return; }
    if (s >= 0 && ips[s].conns >= MAX_IP_CONN) { sendHttpError(c, "429 Too Many Requests"); return; }
    if (s >= 0) ips[s].conns++;
    wsAccept(key, acc);
    i = snprintf(tmp, sizeof tmp, "HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: %s\r\n\r\n", acc);
    memcpy(c->out + c->outN, tmp, i); c->outN += i;
    memmove(c->in, c->in + hl, c->inN - hl);
    c->inN -= hl;
    c->stage = ST_HELLO;
}

static void rateLimit(Conn *c, long long now, int *ok)
{
    c->tokens += (now - c->tokT) / 1000.0 * 80.0;          /* 80 komunikatow na sekunde, seria do 120 */
    if (c->tokens > 120) c->tokens = 120;
    c->tokT = now;
    *ok = c->tokens >= 1;
    if (*ok) c->tokens -= 1;
}

static void processInput(Conn *c, long long now)
{
    for (;;) {
        int op, plen, k, ok;
        unsigned char *pl;
        if (c->closing) return;
        if (c->stage == ST_HTTP) {
            doHandshake(c);
            if (c->stage == ST_HTTP) return;
            continue;
        }
        k = wsParse(c->in, c->inN, MSG_MAX, &op, &pl, &plen);
        if (k < 0) { c->closing = 1; return; }
        if (k == 0) return;
        c->lastRx = now;
        if (op == 8) { sendRaw(c, 8, "", 0); c->closing = 1; }
        else if (op == 9) sendRaw(c, 10, pl, plen > 125 ? 125 : plen);
        else if (op == 1) {
            char msg[MSG_MAX + 1];
            rateLimit(c, now, &ok);
            if (!ok) { c->closing = 1; logf_("przekroczony limit komunikatow (%s)", c->ip); return; }
            memcpy(msg, pl, plen);
            msg[plen] = 0;
            if (!memchr(msg, 0, plen)) handleMsg(c, msg, now);
        } else if (op != 10) { c->closing = 1; }
        memmove(c->in, c->in + k, c->inN - k);
        c->inN -= k;
    }
}

static void doAccept(int lfd)
{
    for (;;) {
        struct sockaddr_in sa;
        socklen_t sl = sizeof sa;
        int fd = accept4(lfd, (struct sockaddr *)&sa, &sl, SOCK_NONBLOCK | SOCK_CLOEXEC), i, one = 1;
        Conn *c = NULL;
        if (fd < 0) return;
        for (i = 0; i < MAXCONN; i++) if (!conns[i].used) { c = &conns[i]; break; }
        if (!c) { close(fd); continue; }
        setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);
        memset(c, 0, sizeof *c);
        c->used = 1; c->fd = fd; c->stage = ST_HTTP;
        c->born = c->lastRx = c->tokT = nowMs();
        c->tokens = 120;
        c->pickP = -1; c->pickS = -1;
        snprintf(c->ip, sizeof c->ip, "%s", inet_ntoa(sa.sin_addr));
    }
}

/* ---------------------------------------------------------------- petla */
static void tickRoom(Room *r, long long now)
{
    int i;
    if (r->state == RS_END) {
        if (now >= r->resetAt) {
            r->state = RS_LOBBY;
            for (i = 0; i < MAXP; i++) if (r->p[i]) { r->p[i]->alive = 0; r->p[i]->kills = r->p[i]->deaths = 0; }
            lobbySend(r);
        }
        return;
    }
    if (r->state != RS_PLAY) return;
    useRoom(r);
    if (now >= r->endAt) { matchEnd(r, now, 0); return; }
    for (i = 0; i < MAXP; i++) {
        Conn *c = r->p[i];
        if (!c) continue;
        if (!c->alive && now >= c->respawnAt && c->respawnAt) { c->respawnAt = 0; spawn(r, c, now); }
        if (c->reloading && now >= c->reloadEnd) {
            int w = c->weapon, take = SW[w].mag - c->mag[w];
            if (take > c->res[w]) take = c->res[w];
            c->mag[w] += take; c->res[w] -= take; c->reloading = 0;
            ammoSend(c);
        }
    }
    if (now - r->lastSb >= 1000) { r->lastSb = now; sbSend(r, now); }
    {
        char b[MSG_MAX];
        int o, n = 0;
        o = snprintf(b, sizeof b, "ST %d", tickNo);
        for (i = 0; i < MAXP; i++) {
            Conn *c = r->p[i];
            if (!c || o > (int)sizeof b - 120) continue;
            o += snprintf(b + o, sizeof b - o, " %d,%d,%d,%d,%d,%d,%d,%d,%d,%d", i, (int)lroundf(c->pos.x * 100), (int)lroundf(c->pos.y * 100), (int)lroundf(c->pos.z * 100),
                          (int)lroundf(c->yaw * 1000), (int)lroundf(c->pitch * 1000), c->flags, c->weapon, c->alive ? c->hp : 0, c->alive);
            n++;
        }
        if (n) sendRoom(r, NULL, "%s", b);
    }
}

static void onSignal(int s) { (void)s; stopFlag = 1; }

static void loadCodes(const char *file)
{
    FILE *f = fopen(file, "r");
    char line[128];
    if (!f) { fprintf(stderr, "nie moge otworzyc pliku kodow hosta: %s\n", file); exit(1); }
    while (fgets(line, sizeof line, f) && nHostCodes < 16) {
        int n = (int)strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r' || line[n - 1] == ' ')) line[--n] = 0;
        if (n < 8) { if (n) fprintf(stderr, "pominieto zbyt krotki kod hosta (min. 8 znakow)\n"); continue; }
        snprintf(hostCodes[nHostCodes++], sizeof hostCodes[0], "%s", line);
    }
    fclose(f);
}

int main(int argc, char **argv)
{
    int port = 7777, lfd, i, one = 1;
    const char *bind_ = "127.0.0.1";
    struct sockaddr_in sa;
    long long next;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--port") && i + 1 < argc) port = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--bind") && i + 1 < argc) bind_ = argv[++i];
        else if (!strcmp(argv[i], "--kody") && i + 1 < argc) loadCodes(argv[++i]);
        else if (!strcmp(argv[i], "--sciezka") && i + 1 < argc) wsPath = argv[++i];
        else if (!strcmp(argv[i], "--gen")) {
            static const char A[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
            char b[17];
            for (i = 0; i < 16; i++) b[i] = A[randInt(32)];
            b[16] = 0;
            printf("%s\n", b);
            return 0;
        } else { fprintf(stderr, "uzycie: %s [--port N] [--bind ADRES] [--kody PLIK] [--sciezka /] | --gen\n", argv[0]); return 2; }
    }
    if (!nHostCodes) fprintf(stderr, "uwaga: brak kodow hosta (--kody), nikt nie utworzy gry\n");
    signal(SIGPIPE, SIG_IGN);
    signal(SIGINT, onSignal);
    signal(SIGTERM, onSignal);
    lfd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET; sa.sin_port = htons((unsigned short)port);
    if (!inet_aton(bind_, &sa.sin_addr)) { fprintf(stderr, "zly adres\n"); return 2; }
    if (bind(lfd, (struct sockaddr *)&sa, sizeof sa) || listen(lfd, 16)) { perror("bind/listen"); return 1; }
    if (strcmp(bind_, "127.0.0.1")) fprintf(stderr, "UWAGA: serwer sluchas na %s, a nie tylko na 127.0.0.1 - bez szyfrowania. Tylko do testow w sieci domowej.\n", bind_);
    logf_("serwer Strefa, port %d, adres %s, kodow hosta: %d", port, bind_, nHostCodes);
    next = nowMs() + TICK_MS;
    while (!stopFlag) {
        struct pollfd pf[MAXCONN + 1];
        int map[MAXCONN + 1], n = 0;
        long long now;
        pf[n].fd = lfd; pf[n].events = POLLIN; map[n++] = -1;
        for (i = 0; i < MAXCONN; i++)
            if (conns[i].used) { pf[n].fd = conns[i].fd; pf[n].events = POLLIN | (conns[i].outN ? POLLOUT : 0); map[n++] = i; }
        poll(pf, n, 10);
        now = nowMs();
        for (i = 0; i < n; i++) {
            Conn *c;
            if (map[i] < 0) { if (pf[i].revents & POLLIN) doAccept(lfd); continue; }
            c = &conns[map[i]];
            if (!c->used) continue;
            if (pf[i].revents & (POLLERR | POLLHUP | POLLNVAL)) { c->closing = 1; c->outN = 0; }
            if (pf[i].revents & POLLIN) {
                int k = (int)recv(c->fd, c->in + c->inN, INBUF - c->inN, 0);
                if (k > 0) { c->inN += k; processInput(c, now); }
                else if (k == 0 || (errno != EAGAIN && errno != EINTR)) { c->closing = 1; c->outN = 0; }
                else if (c->inN >= INBUF) c->closing = 1;
            }
        }
        if (now >= next) {
            next += TICK_MS;
            if (next < now) next = now + TICK_MS;
            tickNo++;
            for (i = 0; i < MAXROOM; i++) if (rooms[i].used) tickRoom(&rooms[i], now);
        }
        for (i = 0; i < MAXCONN; i++) {
            Conn *c = &conns[i];
            if (!c->used) continue;
            if (c->outN) {
                int k = (int)send(c->fd, c->out, c->outN, MSG_NOSIGNAL);
                if (k > 0) { memmove(c->out, c->out + k, c->outN - k); c->outN -= k; }
                else if (k < 0 && errno != EAGAIN && errno != EINTR) { c->closing = 1; c->outN = 0; }
            }
            if (!c->outN && c->closing) { connClose(c); continue; }
            if ((c->stage == ST_HTTP && now - c->born > 5000) || now - c->lastRx > (c->stage >= ST_LOBBY ? 30000 : 10000)) connClose(c);
        }
    }
    logf_("zatrzymano");
    return 0;
}
