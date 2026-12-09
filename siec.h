/* siec.h - gra sieciowa (klient): polaczenie WebSocket (wss przez WinHTTP w Windows), lobby, mecz druzynowy z serwerem.
 * Serwer: serwer/serwer.c (rozstrzyga o ruchu i trafieniach); protokol: docs/serwer.md.
 * Wlaczany w strefa.c po hud.h. Na Androidzie nie wchodzi (siec tylko w Windows). Wersja testowa dla Linuksa: -DSIEC_POSIX (gniazda, bez TLS).
 */
#ifndef STREFA_ANDROID
#include <stdarg.h>
#if defined(SIEC_POSIX)
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#elif defined(_WIN32)
#include <winhttp.h>
#endif

#define NET_MAXP 20
#define NET_FRAG_LIMIT 50              /* jak na serwerze */
#define NET_BUY_SECS 7.0f              /* po odrodzeniu tyle czasu na zmiane broni (serwer: 8 s) */
#define NET_SEND_DT 0.05f
#define NET_DELAY 0.10f                /* postacie innych rysujemy 100 ms w przeszlosci (wygladzanie) */

typedef struct { double t; V3 p; float yaw, pitch; int flags; } NetSnap;
typedef struct {
    int used, side, ch, alive, hp, weapon, kills, deaths, bi, nsn;
    wchar_t name[24];
    NetSnap sn[6];
} NetPlayer;

enum { NM_OFF, NM_CONNECTING, NM_HELLO, NM_PENDING, NM_ROOM };
enum { NF_HOST, NF_CODE, NF_NAME, NF_CHAR, NF_COUNT };

static struct {
    int mode, slot, host, epoch, map, classic, roomState, create;
    int score[2], timeLeft, endWin, nActive;
    float sendT, pingT, rtt, endT, spawnAge, timeFrac, flashT;
    double t;
    char invite[16], pending[160];
    wchar_t err[120], info[120];
    NetPlayer pl[NET_MAXP];
    int field;
    wchar_t host_[96], code[40], name[24];
    int vsecure;
} net;

/* ---------------------------------------------------------------- tekst: UTF-8 <-> wchar_t */
static int w2u8(const wchar_t *w, char *out, int cap)
{
    int n = 0;
    for (; *w && n < cap - 4; w++) {
        unsigned c = (unsigned)*w;
        if (c < 0x80) out[n++] = (char)c;
        else if (c < 0x800) { out[n++] = (char)(0xC0 | c >> 6); out[n++] = (char)(0x80 | (c & 63)); }
        else { out[n++] = (char)(0xE0 | c >> 12); out[n++] = (char)(0x80 | ((c >> 6) & 63)); out[n++] = (char)(0x80 | (c & 63)); }
    }
    out[n] = 0;
    return n;
}
static void u82w(const char *s, wchar_t *out, int cap)
{
    int n = 0;
    while (*s && n < cap - 1) {
        unsigned char c = (unsigned char)*s;
        unsigned v;
        if (c < 0x80) { v = c; s++; }
        else if ((c & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) { v = (c & 31) << 6 | (s[1] & 63); s += 2; }
        else if ((c & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80) { v = (c & 15) << 12 | (s[1] & 63) << 6 | (s[2] & 63); s += 3; }
        else { v = '?'; s++; }
        out[n++] = (wchar_t)v;
    }
    out[n] = 0;
}

/* ---------------------------------------------------------------- transport: kolejka odebranych komunikatow */
#define NQ 512
static char *netQ[NQ];
static int netQh, netQt;
static volatile int netTp;                  /* 0 zamkniety, 1 laczy, 2 otwarty, 3 blad/zamkniety przez serwer */
static char netTpErr[96];
#if defined(SIEC_POSIX)
static pthread_mutex_t netMx = PTHREAD_MUTEX_INITIALIZER;
#define NLOCK() pthread_mutex_lock(&netMx)
#define NUNLOCK() pthread_mutex_unlock(&netMx)
#elif defined(_WIN32)
static CRITICAL_SECTION netCs;
static int netCsOk;
#define NLOCK() EnterCriticalSection(&netCs)
#define NUNLOCK() LeaveCriticalSection(&netCs)
#else
#define NLOCK() ((void)0)
#define NUNLOCK() ((void)0)
#endif

static void qPush(const char *s, int n)
{
    char *c;
    if (n <= 0 || n > 4000) return;
    c = (char *)malloc((size_t)n + 1);
    if (!c) return;
    memcpy(c, s, (size_t)n); c[n] = 0;
    NLOCK();
    if ((netQt + 1) % NQ == netQh) { NUNLOCK(); free(c); return; }
    netQ[netQt] = c; netQt = (netQt + 1) % NQ;
    NUNLOCK();
}
static char *qPop(void)
{
    char *c = NULL;
    NLOCK();
    if (netQh != netQt) { c = netQ[netQh]; netQh = (netQh + 1) % NQ; }
    NUNLOCK();
    return c;
}
static void qClear(void) { char *c; while ((c = qPop())) free(c); }

typedef struct { char host[128], path[160]; int port, secure; } NetTarget;
static NetTarget netTarget;

#if defined(_WIN32) && !defined(SIEC_POSIX)
/* ---- WinHTTP: wss z walidacja certyfikatu przez system (lancuch zaufania Windows i nazwa hosta) */
static HINTERNET wsSes, wsCon, wsWs;
static HANDLE wsThreadH;
static volatile int wsStop;

static void tpFail(const char *why) { snprintf(netTpErr, sizeof netTpErr, "%s", why); netTp = 3; }

static DWORD WINAPI wsThread(LPVOID unused)
{
    HINTERNET req;
    wchar_t hostW[128], pathW[170];
    char buf[4096], msg[4100];
    int mn = 0;
    (void)unused;
    MultiByteToWideChar(CP_UTF8, 0, netTarget.host, -1, hostW, 128);
    MultiByteToWideChar(CP_UTF8, 0, netTarget.path, -1, pathW, 170);
    wsSes = WinHttpOpen(L"Strefa", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!wsSes) { tpFail("WinHttpOpen"); return 0; }
    WinHttpSetTimeouts(wsSes, 8000, 8000, 8000, 0);
    wsCon = WinHttpConnect(wsSes, hostW, (INTERNET_PORT)netTarget.port, 0);
    if (!wsCon) { tpFail("Nie znaleziono serwera"); return 0; }
    req = WinHttpOpenRequest(wsCon, L"GET", pathW, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, netTarget.secure ? WINHTTP_FLAG_SECURE : 0);
    if (!req) { tpFail("WinHttpOpenRequest"); return 0; }
    WinHttpSetOption(req, WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET, NULL, 0);
    if (!WinHttpSendRequest(req, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || !WinHttpReceiveResponse(req, NULL)) {
        DWORD e = GetLastError();
        char t[96];
        snprintf(t, sizeof t, e == 12175 || e == 12045 || e == 12057 ? "Certyfikat serwera odrzucony (blad %lu)" : "Nie udalo sie polaczyc (blad %lu)", (unsigned long)e);
        WinHttpCloseHandle(req);
        tpFail(t);
        return 0;
    }
    wsWs = WinHttpWebSocketCompleteUpgrade(req, 0);
    WinHttpCloseHandle(req);
    if (!wsWs) { tpFail("Serwer nie przyjal WebSocket"); return 0; }
    netTp = 2;
    while (!wsStop) {
        DWORD n = 0;
        WINHTTP_WEB_SOCKET_BUFFER_TYPE type;
        if (WinHttpWebSocketReceive(wsWs, buf, sizeof buf, &n, &type) != NO_ERROR) break;
        if (type == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE) break;
        if (mn + (int)n > (int)sizeof msg - 1) { mn = 0; continue; }
        memcpy(msg + mn, buf, n); mn += (int)n;
        if (type == WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE) { qPush(msg, mn); mn = 0; }
        else if (type == WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE) mn = 0;
    }
    if (!wsStop) tpFail("Polaczenie przerwane");
    return 0;
}
static void tpOpen(void)
{
    if (!netCsOk) { InitializeCriticalSection(&netCs); netCsOk = 1; }
    qClear();
    wsStop = 0; netTp = 1; netTpErr[0] = 0;
    wsThreadH = CreateThread(NULL, 0, wsThread, NULL, 0, NULL);
    if (!wsThreadH) tpFail("Nie mozna uruchomic watku");
}
static void tpSend(const char *s, int n)
{
    if (netTp == 2 && wsWs) WinHttpWebSocketSend(wsWs, WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE, (PVOID)s, (DWORD)n);
}
static void tpClose(void)
{
    wsStop = 1;
    if (wsWs) { WinHttpWebSocketClose(wsWs, 1000, NULL, 0); WinHttpCloseHandle(wsWs); wsWs = NULL; }
    if (wsCon) { WinHttpCloseHandle(wsCon); wsCon = NULL; }
    if (wsSes) { WinHttpCloseHandle(wsSes); wsSes = NULL; }
    if (wsThreadH) { WaitForSingleObject(wsThreadH, 1500); CloseHandle(wsThreadH); wsThreadH = NULL; }
    netTp = 0;
}

#elif defined(SIEC_POSIX)
/* ---- tylko do testow na Linuksie: goly WebSocket bez szyfrowania */
static int psock = -1;
static pthread_t pth;
static volatile int pstop;
static void tpFail(const char *why) { snprintf(netTpErr, sizeof netTpErr, "%s", why); netTp = 3; }
static int pread_(void *b, int n) { int g = 0; while (g < n) { int k = (int)recv(psock, (char *)b + g, (size_t)(n - g), 0); if (k <= 0) return 0; g += k; } return 1; }
static void *pthreadMain(void *unused)
{
    struct addrinfo hints, *ai = NULL;
    char port[16], req[512], head[2048];
    int hn = 0;
    (void)unused;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET; hints.ai_socktype = SOCK_STREAM;
    snprintf(port, sizeof port, "%d", netTarget.port);
    if (netTarget.secure) { tpFail("Wersja testowa nie ma TLS"); return NULL; }
    if (getaddrinfo(netTarget.host, port, &hints, &ai) || !ai) { tpFail("Nie znaleziono serwera"); return NULL; }
    psock = socket(AF_INET, SOCK_STREAM, 0);
    if (connect(psock, ai->ai_addr, ai->ai_addrlen)) { freeaddrinfo(ai); tpFail("Nie udalo sie polaczyc"); return NULL; }
    freeaddrinfo(ai);
    snprintf(req, sizeof req, "GET %s HTTP/1.1\r\nHost: %s\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 13\r\n\r\n", netTarget.path, netTarget.host);
    send(psock, req, strlen(req), 0);
    while (hn < (int)sizeof head - 1) {
        if (recv(psock, head + hn, 1, 0) <= 0) { tpFail("Polaczenie przerwane"); return NULL; }
        hn++;
        if (hn >= 4 && !memcmp(head + hn - 4, "\r\n\r\n", 4)) break;
    }
    head[hn] = 0;
    if (strncmp(head, "HTTP/1.1 101", 12)) { tpFail("Serwer odrzucil polaczenie"); return NULL; }
    netTp = 2;
    while (!pstop) {
        unsigned char h[2], ext[8], m[4100];
        unsigned n;
        if (!pread_(h, 2)) break;
        n = h[1] & 127;
        if (n == 126) { if (!pread_(ext, 2)) break; n = ext[0] << 8 | ext[1]; }
        else if (n == 127) break;
        if (n > sizeof m - 1 || !pread_(m, (int)n)) break;
        if ((h[0] & 15) == 1) qPush((char *)m, (int)n);
        else if ((h[0] & 15) == 8) break;
    }
    if (!pstop) tpFail("Polaczenie przerwane");
    return NULL;
}
static void tpOpen(void) { qClear(); pstop = 0; netTp = 1; netTpErr[0] = 0; pthread_create(&pth, NULL, pthreadMain, NULL); }
static void tpSend(const char *s, int n)
{
    unsigned char fr[2200], mk[4] = { 0x12, 0x34, 0x56, 0x78 };
    int h = 2, i;
    if (netTp != 2 || n > 2000) return;
    fr[0] = 0x81;
    if (n < 126) fr[1] = (unsigned char)(0x80 | n); else { fr[1] = 0x80 | 126; fr[2] = (unsigned char)(n >> 8); fr[3] = (unsigned char)n; h = 4; }
    memcpy(fr + h, mk, 4); h += 4;
    for (i = 0; i < n; i++) fr[h + i] = (unsigned char)s[i] ^ mk[i & 3];
    send(psock, fr, (size_t)(h + n), MSG_NOSIGNAL);
}
static void tpClose(void)
{
    pstop = 1;
    if (psock >= 0) { shutdown(psock, SHUT_RDWR); close(psock); psock = -1; pthread_join(pth, NULL); }
    netTp = 0;
}
#else
static void tpOpen(void) { netTp = 3; snprintf(netTpErr, sizeof netTpErr, "Brak obslugi sieci"); }
static void tpSend(const char *s, int n) { (void)s; (void)n; }
static void tpClose(void) { netTp = 0; }
#endif

/* ---------------------------------------------------------------- wysylanie */
static void netSendf(const char *fmt, ...)
{
    char b[1800];
    int n;
    va_list ap;
    va_start(ap, fmt); n = vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
    if (n > 0 && n < (int)sizeof b) tpSend(b, n);
}

static int netAge(void) { float a = net.rtt * 0.5f + NET_DELAY; return (int)(clampf(a, 0, 0.4f) * 1000.0f); }

static void netSendFire(V3 o, const V3 *d, int n)
{
    char b[1800];
    int k, len;
    if (n < 1 || n > 16) return;
    len = snprintf(b, sizeof b, "F %d %d %d %d %d %d %d", net.epoch, weapon, netAge(), (int)lroundf(o.x * 100), (int)lroundf(o.y * 100), (int)lroundf(o.z * 100), n);
    for (k = 0; k < n && len < (int)sizeof b - 40; k++) len += snprintf(b + len, sizeof b - len, " %d %d %d", (int)lroundf(d[k].x * 10000), (int)lroundf(d[k].y * 10000), (int)lroundf(d[k].z * 10000));
    tpSend(b, len);
}
static void netSendKnife(int heavy) { netSendf("K %d %d", net.epoch, heavy); }
static void netSendWeapon(int w) { netSendf("G %d", w); }
static void netSendReload(void) { netSendf("L"); }
static void netSendPick(int w) { netSendf("PICK %d", w); }
static int netBuyOpen(void) { return netOn && !pdead && net.spawnAge < NET_BUY_SECS; }

/* ---------------------------------------------------------------- lista graczy i bohaterowie w grze */
static int netSlotOfBot(int bi) { int s; for (s = 0; s < NET_MAXP; s++) if (net.pl[s].used && s != net.slot && net.pl[s].bi == bi) return s; return -1; }
static int netBotOf(int slot) { return slot >= 0 && slot < NET_MAXP && slot != net.slot && net.pl[slot].used ? net.pl[slot].bi : -1; }
static const wchar_t *netNameOfSlot(int s) { return s >= 0 && s < NET_MAXP && net.pl[s].used ? net.pl[s].name : L"?"; }

/* ustawia bots[] zgodnie z lista graczy (bez mnie); zachowuje stan botow, ktorzy zostaja */
static void netSyncRoster(void)
{
    Bot old[MAX_BOTS];
    int oldBi[NET_MAXP], s, n = 0;
    memcpy(old, bots, sizeof old);
    for (s = 0; s < NET_MAXP; s++) { oldBi[s] = net.pl[s].used && s != net.slot ? net.pl[s].bi : -1; }
    memset(bots, 0, sizeof bots);
    for (s = 0; s < NET_MAXP; s++) {
        if (!net.pl[s].used || s == net.slot || n >= MAX_BOTS) { net.pl[s].bi = -1; continue; }
        if (oldBi[s] >= 0) bots[n] = old[oldBi[s]];
        bots[n].ch = net.pl[s].ch; bots[n].side = net.pl[s].side;
        if (oldBi[s] < 0) { bots[n].pos = v3(-100, -100, -100); bots[n].pri = -1; bots[n].sec = net.pl[s].side == SIDE_DARK ? W_GLOCK : W_USP; bots[n].target = -1; }
        net.pl[s].bi = n++;
    }
    nbots = n;
    net.nActive = n + 1;
}

static void netBegin(int map, int classic, int secs)
{
    int i;
    net.timeLeft = secs; net.timeFrac = 0; net.endT = 0;
    net.score[0] = net.score[1] = 0;
    classicMode = classic; mapSet = classic ? CLASSIC : MAPS;
    playerSide = net.pl[net.slot].side;
    loadMap(map);
    { int s; for (s = 0; s < NET_MAXP; s++) { net.pl[s].bi = -1; net.pl[s].nsn = 0; net.pl[s].alive = 0; } }
    netSyncRoster();
    for (i = 0; i < MAX_BOTS; i++) bots[i].kills = bots[i].deaths = 0;
    pkills = pdeaths = 0; kills = headshots = 0;
    statsReset();
    score[0] = score[1] = 0;
    roundNo = 1;
    chatClear();
    netOn = 1;
    doorsOffNet();
    money = MAX_MONEY;
    startRound();                                  /* wspolne zerowanie stanu; polozenie i bron i tak ustawi serwer */
    phase = PH_LIVE; phaseT = 99999; freezeT = 0;
    bombState = BOMB_DEFUSED; bombCarrier = -1; bombSite = -1; bombPlanted = 0;
    for (i = 0; i <= MAX_BOTS; i++) hands[i].held = -1;
    for (i = 0; i < nbots; i++) { bots[i].alive = 0; bots[i].dead = 1; bots[i].hp = 0; }
    pdead = 1; php = 0; net.epoch = -1;
    net.sendT = 0; net.spawnAge = 99;
    say(L"Gra sieciowa: czekam na odrodzenie…");
    state = ST_PLAY;
}

static void netRespawn(V3 p, float y)
{
    ppos = p; yaw = y; pitch = 0; pvy = 0; php = 100; pdead = 0;
    eye = EYE_STAND; onGround = 1; airDuck = airSlow = 0; duckT = 0;
    recoil = shootCool = reloadT = dmgFlash = hitMark = 0;
    aimPendYaw = aimPendPitch = shakeT = deafT = 0;
    recoilReset();
    memset(hurtMark, 0, sizeof hurtMark);
    memset(&stun[PLAYER], 0, sizeof stun[PLAYER]);
    memset(&melee[PLAYER], 0, sizeof melee[PLAYER]);
    zoom = rezoom = 0; nadeArm = 0; buyMenu = BM_CLOSED; spectate = 0; deadCamT = 0; deadCamHitT = -1; joyT = 0; itemOut = itemArm = 0;
    armor = 0; helmet = 0; pkit = 0;
    net.spawnAge = 0;
    money = MAX_MONEY;
    say(L"Odrodziłeś się. B - zmiana broni (kilka sekund)");
}

static void netLoadout(int pri, int sec, int cur)
{
    priW = pri >= 0 && pri < W_COUNT ? pri : -1;
    secW = sec >= 0 && sec < W_COUNT ? sec : (playerSide == SIDE_DARK ? W_GLOCK : W_USP);
    if (priW >= 0) giveGun(priW);
    giveGun(secW);
    weapon = W_KNIFE;
    selectWeapon(cur >= 0 && cur < W_COUNT ? cur : secW);
    lastWeapon = weapon == secW ? (priW >= 0 ? priW : W_KNIFE) : secW;
}

/* ---------------------------------------------------------------- odbior */
static void netLeaveGame(void)
{
    netOn = 0;
    nbots = 0;
    pdead = 0;
}

static void netDisconnect(void)
{
    if (net.mode != NM_OFF) { netSendf("BYE"); }
    tpClose();
    netLeaveGame();
    net.mode = NM_OFF;
    memset(net.pl, 0, sizeof net.pl);
}

static void netError(const wchar_t *why)
{
    wcsncpy(net.err, why, 119); net.err[119] = 0;
    netDisconnect();
    state = ST_NET;
}

static int tokens(char *s, char **argv, int max)
{
    int n = 0;
    while (*s && n < max) {
        while (*s == ' ') *s++ = 0;
        if (!*s) break;
        argv[n++] = s;
        while (*s && *s != ' ') s++;
    }
    return n;
}
static int ival(const char *s) { return atoi(s); }

static void netOnLobby(int argc, char **argv)
{
    int i, n, seen[NET_MAXP] = { 0 }, prevState = net.roomState;
    if (argc < 6) return;
    net.map = ival(argv[1]); net.classic = ival(argv[2]); net.roomState = ival(argv[3]); net.host = ival(argv[4]);
    n = ival(argv[5]);
    for (i = 0; i < n && 6 + i < argc; i++) {
        char *f[4], *p = argv[6 + i];
        int k = 0, slot;
        f[k++] = p;
        while (*p && k < 4) { if (*p == ',') { *p = 0; f[k++] = p + 1; } p++; }
        if (k < 4) continue;
        slot = ival(f[0]);
        if (slot < 0 || slot >= NET_MAXP) continue;
        seen[slot] = 1;
        if (!net.pl[slot].used) { memset(&net.pl[slot], 0, sizeof net.pl[slot]); net.pl[slot].bi = -1; }
        net.pl[slot].used = 1;
        net.pl[slot].side = ival(f[1]) ? SIDE_LIGHT : SIDE_DARK;
        net.pl[slot].ch = ival(f[2]) % NCHAR;
        u82w(f[3], net.pl[slot].name, 24);
    }
    for (i = 0; i < NET_MAXP; i++) if (!seen[i]) memset(&net.pl[i], 0, sizeof net.pl[i]);
    if (netOn) {
        netSyncRoster();
        if (net.roomState == 0 && prevState != 0) { netLeaveGame(); state = ST_LOBBY; }
    } else if (state == ST_NET || state == ST_MENU || state == ST_LOBBY) state = ST_LOBBY;
}

static void netPushSnap(NetPlayer *p, V3 pos, float yw, float pt, int flags)
{
    int i;
    NetSnap *s;
    if (p->nsn >= 6) { for (i = 1; i < 6; i++) p->sn[i - 1] = p->sn[i]; p->nsn = 5; }
    s = &p->sn[p->nsn++];
    s->t = net.t; s->p = pos; s->yaw = yw; s->pitch = pt; s->flags = flags;
}

static void netOnState(int argc, char **argv)
{
    int i;
    for (i = 2; i < argc; i++) {
        char *f[10], *p = argv[i];
        int k = 0, slot;
        f[k++] = p;
        while (*p && k < 10) { if (*p == ',') { *p = 0; f[k++] = p + 1; } p++; }
        if (k < 10) continue;
        slot = ival(f[0]);
        if (slot < 0 || slot >= NET_MAXP || !net.pl[slot].used) continue;
        {
            NetPlayer *pl = &net.pl[slot];
            pl->weapon = ival(f[7]); pl->hp = ival(f[8]); pl->alive = ival(f[9]);
            if (slot == net.slot) { if (pl->alive && !pdead) php = (float)pl->hp; continue; }
            netPushSnap(pl, v3(ival(f[1]) / 100.0f, ival(f[2]) / 100.0f, ival(f[3]) / 100.0f), ival(f[4]) / 1000.0f, ival(f[5]) / 1000.0f, ival(f[6]));
        }
    }
}

static void netOnKill(int killer, int victim, int w, int head)
{
    int vl = victim == net.slot ? PLAYER : netBotOf(victim), kl = killer == net.slot ? PLAYER : killer < 0 ? -1 : netBotOf(killer);
    if (vl < 0 || w < 0 || w >= W_COUNT) return;
    if (!aliveOf(vl)) return;
    if (vl != PLAYER) bots[vl].hp = 1;
    killActor(vl, kl, w, head);
}

static void netOnShot(int slot, int w)
{
    int bi = netBotOf(slot);
    if (bi < 0 || w < W_GLOCK || w > W_M249) return;
    bots[bi].flash = 0.06f;
    soundAt(bots[bi].pos, S_GUN + w - W_GLOCK, 0.75f, 60.0f);
}

static void netHandle(char *msg)
{
    char *a[48];
    int n = tokens(msg, a, 48);
    if (!n) return;
    if (!strcmp(a[0], "ST")) { netOnState(n, a); return; }
    if (!strcmp(a[0], "OK")) {
        if (net.mode == NM_HELLO) { net.mode = NM_PENDING; tpSend(net.pending, (int)strlen(net.pending)); }
    } else if (!strcmp(a[0], "ERR")) {
        const char *w = n > 1 ? a[1] : "";
        netError(!strcmp(w, "code") ? (net.create ? L"Zły kod hosta" : L"Zły kod zaproszenia albo pokój nie istnieje") : !strcmp(w, "full") ? L"Pokój jest pełny" :
                 !strcmp(w, "rooms") ? L"Serwer ma za dużo pokoi" : !strcmp(w, "version") ? L"Inna wersja gry niż serwer" : L"Serwer odrzucił polecenie");
    } else if (!strcmp(a[0], "ROOM") && n >= 2) {
        snprintf(net.invite, sizeof net.invite, "%s", a[1]);
        net.mode = NM_ROOM; net.slot = n > 2 ? ival(a[2]) : 0;
        state = ST_LOBBY;
    } else if (!strcmp(a[0], "JOINED") && n >= 5) {
        net.mode = NM_ROOM; net.slot = ival(a[1]);
        state = ST_LOBBY;
    } else if (!strcmp(a[0], "LOB")) netOnLobby(n, a);
    else if (!strcmp(a[0], "GO") && n >= 4 && net.mode == NM_ROOM) netBegin(ival(a[1]), ival(a[2]), ival(a[3]));
    else if (!netOn) return;
    else if (!strcmp(a[0], "SP") && n >= 6) { net.epoch = ival(a[1]); netRespawn(v3(ival(a[2]) / 100.0f, ival(a[3]) / 100.0f, ival(a[4]) / 100.0f), ival(a[5]) / 1000.0f); }
    else if (!strcmp(a[0], "C") && n >= 5) { net.epoch = ival(a[1]); ppos = v3(ival(a[2]) / 100.0f, ival(a[3]) / 100.0f, ival(a[4]) / 100.0f); pvy = 0; }
    else if (!strcmp(a[0], "LD") && n >= 4) netLoadout(ival(a[1]), ival(a[2]), ival(a[3]));
    else if (!strcmp(a[0], "AM") && n >= 5) {
        int w = ival(a[1]);
        if (w >= 0 && w < W_COUNT) { mag[w] = ival(a[2]); res[w] = ival(a[3]); }
    } else if (!strcmp(a[0], "H") && n >= 4) {
        int d = ival(a[2]), head = ival(a[3]), vs = ival(a[1]), vb = netBotOf(vs);
        swprintf(hitText, 64, L"-%d  %ls%ls", d, head ? L"głowa" : L"trafiony", vb >= 0 && bots[vb].side == playerSide ? L"  SWÓJ!" : L"");
        hitT = 1.4f; hitMark = 0.15f;
        if (vb >= 0) spawnParts(add(bots[vb].pos, v3(0, 1.2f, 0)), 0.8f, 0.1f, 0.1f, 8);
        play(S_HIT, 0.5f);
    } else if (!strcmp(a[0], "D") && n >= 3) {
        int from = ival(a[1]), bi = netBotOf(from), d = ival(a[2]);
        dmgFlash = 0.4f;
        hurtFrom(bi >= 0 ? bots[bi].pos : ppos, (float)d, bi >= 0 ? bi : -1);
        if (bi >= 0) gunShake(bots[bi].pos, (float)d);
        play(S_HURT, 0.7f);
    } else if (!strcmp(a[0], "KL") && n >= 5) netOnKill(ival(a[1]), ival(a[2]), ival(a[3]), ival(a[4]));
    else if (!strcmp(a[0], "X") && n >= 3) netOnShot(ival(a[1]), ival(a[2]));
    else if (!strcmp(a[0], "SB") && n >= 5) {
        int i;
        net.timeLeft = ival(a[1]); net.timeFrac = 0;
        net.score[0] = ival(a[2]); net.score[1] = ival(a[3]);
        for (i = 5; i < n; i++) {
            char *f[3], *p = a[i];
            int k = 0, s;
            f[k++] = p;
            while (*p && k < 3) { if (*p == ',') { *p = 0; f[k++] = p + 1; } p++; }
            if (k < 3) continue;
            s = ival(f[0]);
            if (s >= 0 && s < NET_MAXP && net.pl[s].used) { net.pl[s].kills = ival(f[1]); net.pl[s].deaths = ival(f[2]); }
        }
    } else if (!strcmp(a[0], "END") && n >= 4) {
        net.endWin = ival(a[1]); net.score[0] = ival(a[2]); net.score[1] = ival(a[3]); net.endT = 10.0f;
        say(L"Koniec meczu");
    } else if (!strcmp(a[0], "PONG") && n >= 2) {
        net.rtt = clampf((float)(net.t - atof(a[1])), 0, 2.0f);
    }
}

/* wywolywane co klatke (takze w menu): odbior komunikatow, laczenie, ping */
static void netTick(float dt)
{
    char *m;
    net.t += dt;
    if (net.mode == NM_OFF) return;
    if (netTp == 3) { wchar_t w[120]; u82w(netTpErr[0] ? netTpErr : "Polaczenie przerwane", w, 120); netError(w); return; }
    if (net.mode == NM_CONNECTING && netTp == 2) {
        char nm[80];
        w2u8(net.name, nm, sizeof nm);
        netSendf("HI 1 %s %d %d", nm, playerChar, isDark(playerChar) ? 0 : 1);
        net.mode = NM_HELLO;
    }
    while ((m = qPop())) { netHandle(m); free(m); if (net.mode == NM_OFF) return; }
    if (net.mode >= NM_ROOM) {
        net.pingT -= dt;
        if (net.pingT <= 0) { net.pingT = 2.0f; netSendf("PING %.3f", net.t); }
    }
    if (netOn && net.endT > 0) net.endT -= dt;
}

/* kazda klatka meczu: wysylanie polozenia i wygladzanie ruchu innych */
static void netFrame(float dt)
{
    int s;
    net.timeFrac += dt;
    if (net.timeFrac >= 1) { int k = (int)net.timeFrac; net.timeFrac -= k; if (net.timeLeft > 0) net.timeLeft -= k; }
    if (net.spawnAge < 99) net.spawnAge += dt;
    if (state == ST_PLAY && !pdead && net.epoch >= 0) {
        net.sendT += dt;
        if (net.sendT >= NET_SEND_DT) {
            int fl = (eye < 1.3f ? 1 : 0) | ((keys['W'] || keys['A'] || keys['S'] || keys['D']) ? 2 : 0) | (onGround ? 4 : 0);
            net.sendT = 0;
            netSendf("S %d %d %d %d %d %d %d", net.epoch, (int)lroundf(ppos.x * 100), (int)lroundf(ppos.y * 100), (int)lroundf(ppos.z * 100), (int)lroundf(yaw * 1000), (int)lroundf(pitch * 1000), fl);
        }
    }
    for (s = 0; s < NET_MAXP; s++) {
        NetPlayer *p = &net.pl[s];
        Bot *b;
        double rt = net.t - NET_DELAY;
        V3 pos;
        float yw, gone;
        int i;
        if (!p->used || s == net.slot || p->bi < 0 || p->nsn < 1) continue;
        b = &bots[p->bi];
        if (b->flash > 0) b->flash -= dt;
        pos = p->sn[p->nsn - 1].p; yw = p->sn[p->nsn - 1].yaw;
        for (i = p->nsn - 1; i > 0; i--)
            if (p->sn[i - 1].t <= rt) {
                const NetSnap *a = &p->sn[i - 1], *c = &p->sn[i];
                float f = c->t > a->t ? (float)((rt - a->t) / (c->t - a->t)) : 1, dy;
                f = clampf(f, 0, 1);
                pos = add(a->p, mul(sub(c->p, a->p), f));
                dy = c->yaw - a->yaw;
                while (dy > PI) dy -= 2 * PI;
                while (dy < -PI) dy += 2 * PI;
                yw = a->yaw + dy * f;
                break;
            }
        if (rt < p->sn[0].t) { pos = p->sn[0].p; yw = p->sn[0].yaw; }
        gone = sqrtf((pos.x - b->pos.x) * (pos.x - b->pos.x) + (pos.z - b->pos.z) * (pos.z - b->pos.z));
        if (gone < 3.0f && p->alive) b->walk += gone * 2.4f;
        if (b->alive && !p->alive) b->dead = 0.001f;
        if (!b->alive && p->alive) b->dead = 0;
        b->alive = p->alive; b->hp = (float)p->hp;
        if (!p->alive) b->dead = b->dead < 1 ? b->dead + dt * 2.5f : 1;
        b->pos = pos; b->yaw = yw; b->aimYaw = yw;
        { int w = p->weapon; if (isPrimary(w)) b->pri = w; else { b->pri = -1; if (isPistol(w)) b->sec = w; } }
        b->seen = 0;
    }
    score[0] = net.score[playerSide]; score[1] = net.score[1 - playerSide];
}

/* ---------------------------------------------------------------- start polaczenia */
static int parseTarget(const wchar_t *in, NetTarget *t)
{
    char u[200], *p = u, *hostEnd;
    int i;
    w2u8(in, u, sizeof u);
    while (*p == ' ') p++;
    t->secure = 1;
    if (!strncmp(p, "wss://", 6)) p += 6;
    else if (!strncmp(p, "ws://", 5)) { p += 5; t->secure = 0; }
    t->port = t->secure ? 443 : 80;
    for (i = 0; p[i] && p[i] != ':' && p[i] != '/' && p[i] != ' ' && i < 120; i++) t->host[i] = p[i];
    t->host[i] = 0;
    if (!i) return 0;
    for (i = 0; t->host[i]; i++) { unsigned char c = (unsigned char)t->host[i]; if (!(isalnum(c) || c == '.' || c == '-')) return 0; }
    hostEnd = p + strlen(t->host);
    if (*hostEnd == ':') { t->port = atoi(hostEnd + 1); while (*hostEnd && *hostEnd != '/') hostEnd++; if (t->port < 1 || t->port > 65535) return 0; }
    if (*hostEnd == '/') { for (i = 0; hostEnd[i] && hostEnd[i] != ' ' && i < 150; i++) t->path[i] = hostEnd[i]; t->path[i] = 0; }
    else snprintf(t->path, sizeof t->path, "/");
    return 1;
}

static void netStart(int create)
{
    char code[80], nm[80];
    int i;
    wcsncpy(net.err, L"", 2);
    if (!parseTarget(net.host_, &netTarget)) { wcsncpy(net.err, L"Zły adres serwera (np. gra.example.com/strefa)", 119); return; }
    w2u8(net.code, code, sizeof code);
    for (i = 0; code[i]; i++) if (code[i] == ' ') { memmove(code + i, code + i + 1, strlen(code + i)); i--; }
    if (strlen(code) < 6) { wcsncpy(net.err, L"Wpisz kod (zaproszenia albo hosta)", 119); return; }
    w2u8(net.name, nm, sizeof nm);
    if (!nm[0]) { wcsncpy(net.name, L"Gracz", 23); }
    net.create = create;
    if (create) snprintf(net.pending, sizeof net.pending, "NEW %s %d %d", code, curMap % NMAPS, classicMode);
    else snprintf(net.pending, sizeof net.pending, "JOIN %s", code);
    memset(net.pl, 0, sizeof net.pl);
    net.rtt = 0.08f; net.pingT = 0.5f;
    net.mode = NM_CONNECTING;
    tpOpen();
    wcsncpy(net.info, L"Łączenie…", 119);
}

/* ---------------------------------------------------------------- ekrany: formularz, poczekalnia, tabela */
static void netInit(void)
{
    wcsncpy(net.name, L"Gracz", 23);
    wcsncpy(net.host_, L"", 2);
    net.field = NF_HOST;
}

static void netFieldEdit(wchar_t *buf, int cap)
{
    int i, n = (int)wcslen(buf);
    for (i = 0; i < ntyped; i++) {
        wchar_t c = typed[i];
        if (c == 8) { if (n) buf[--n] = 0; }
        else if (c == 0x16) {
#ifdef _WIN32
            if (OpenClipboard(NULL)) {
                HANDLE h = GetClipboardData(CF_UNICODETEXT);
                const wchar_t *s = h ? (const wchar_t *)GlobalLock(h) : NULL;
                if (s) { while (*s && n < cap - 1) { if (*s >= 32) buf[n++] = *s; s++; } buf[n] = 0; GlobalUnlock(h); }
                CloseClipboard();
            }
#endif
        } else if (c >= 32 && c < 384 && n < cap - 1) { buf[n++] = c; buf[n] = 0; }
    }
}

static void netMenuKeys(void)
{
    if (net.mode != NM_OFF) { if (pressed[VK_ESCAPE]) { netDisconnect(); } ntyped = 0; return; }
    if (net.field == NF_HOST) netFieldEdit(net.host_, 96);
    else if (net.field == NF_CODE) netFieldEdit(net.code, 40);
    else if (net.field == NF_NAME) netFieldEdit(net.name, 20);
    ntyped = 0;
    if (pressed[VK_TAB] || pressed[VK_DOWN]) net.field = (net.field + 1) % NF_COUNT;
    if (pressed[VK_UP]) net.field = (net.field + NF_COUNT - 1) % NF_COUNT;
    if (net.field == NF_CHAR) {
        if (pressed[VK_LEFT]) playerChar = charStep(playerChar, -1, 0);
        if (pressed[VK_RIGHT]) playerChar = charStep(playerChar, 1, 0);
    }
    if (pressed[VK_F2]) netStart(1);
    else if (pressed[VK_RETURN]) netStart(0);
    else if (pressed[VK_ESCAPE]) state = ST_MENU;
}

static void netLobbyKeys(void)
{
    int me = net.slot;
    if (pressed[VK_ESCAPE]) { netSendf("LEAVE"); netDisconnect(); state = ST_MENU; return; }
    if (me < 0 || me >= NET_MAXP) return;
    if (pressed['T']) netSendf("SIDE %d", net.pl[me].side == SIDE_DARK ? 1 : 0);
    if (net.host == me && net.roomState == 0) {
        int m = net.map;
        if (pressed[VK_LEFT]) m = (m + NMAPS - 1) % NMAPS;
        if (pressed[VK_RIGHT]) m = (m + 1) % NMAPS;
        if (pressed['C']) { netSendf("MAP %d %d", net.map, !net.classic); }
        else if (m != net.map) netSendf("MAP %d %d", m, net.classic);
        if (pressed[VK_RETURN] || pressed[VK_F5]) netSendf("GO");
    }
}

static void netDrawField(float x, float y, float w, const wchar_t *label, const wchar_t *val, int focus, int mask)
{
    wchar_t t[120];
    int i, n = (int)wcslen(val);
    text(2, x, y - 8, 0, 0.7f, 0.75f, 0.85f, label);
    rect(x, y, w, 36, focus ? 0.16f : 0.08f, focus ? 0.22f : 0.10f, focus ? 0.34f : 0.14f, 0.95f);
    if (mask) { for (i = 0; i < n && i < 100; i++) t[i] = L'*'; t[i] = 0; }
    else wcsncpy(t, val, 119);
    if (focus && ((int)(net.t * 2) & 1) == 0) wcscat(t, L"|");
    text(0, x + 10, y + 26, 0, 1, 1, 1, t);
}

static void drawNetForm(void)
{
    float cx = winW / 2.0f, cy = winH / 2.0f, w = 520, x = cx - w / 2, y = cy - 190;
    rect(0, 0, (float)winW, (float)winH, 0.03f, 0.04f, 0.06f, 0.86f);
    text(1, cx, y - 20, 1, 1.0f, 0.65f, 0.15f, L"GRA SIECIOWA");
    netDrawField(x, y + 30, w, L"Adres serwera (np. gra.example.com/strefa; ws:// = bez szyfrowania)", net.host_, net.field == NF_HOST, 0);
    netDrawField(x, y + 100, w, L"Kod zaproszenia (dołączanie) albo kod hosta (tworzenie gry)", net.code, net.field == NF_CODE, 1);
    netDrawField(x, y + 170, w, L"Twoja nazwa", net.name, net.field == NF_NAME, 0);
    {
        wchar_t t[120];
        swprintf(t, 120, L"%ls%ls   (%ls)", net.field == NF_CHAR ? L"◄ " : L"", CHARS[playerChar].name, isDark(playerChar) ? L"Ciemni" : L"Jaśni");
        text(2, x, y + 232, 0, 0.7f, 0.75f, 0.85f, L"Postać (Tab, potem strzałki lewo/prawo)");
        rect(x, y + 240, w, 36, net.field == NF_CHAR ? 0.16f : 0.08f, net.field == NF_CHAR ? 0.22f : 0.10f, net.field == NF_CHAR ? 0.34f : 0.14f, 0.95f);
        text(0, x + 10, y + 266, 0, 1, 1, 1, t);
    }
    if (net.mode != NM_OFF) text(0, cx, y + 322, 1, 0.9f, 0.9f, 0.4f, net.info);
    else {
        text(0, cx, y + 322, 1, 0.4f, 1.0f, 0.5f, L"Enter - dołącz do gry      F2 - utwórz grę (kod hosta)      Esc - wróć");
        text(2, cx, y + 350, 1, 0.65f, 0.65f, 0.7f, L"Ctrl+V wkleja. Kodów nie zapisujemy na dysku.");
    }
    if (net.err[0]) text(0, cx, y + 384, 1, 1.0f, 0.4f, 0.3f, net.err);
}

static void drawLobby(void)
{
    float cx = winW / 2.0f, y = 70;
    wchar_t t[200];
    int s, i, me = net.slot;
    const MapDef *ms = net.classic ? CLASSIC : MAPS;
    rect(0, 0, (float)winW, (float)winH, 0.03f, 0.04f, 0.06f, 0.88f);
    text(1, cx, y, 1, 1.0f, 0.65f, 0.15f, L"POCZEKALNIA");
    { int n = 0; for (i = 0; i < NET_MAXP; i++) n += net.pl[i].used; swprintf(t, 200, L"Mapa: %ls (tryb %ls)      graczy: %d / %d", ms[net.map % NMAPS].name, net.classic ? L"klasyczny" : L"szybki", n, NET_MAXP); }
    text(0, cx, y + 40, 1, 1, 1, 1, t);
    if (net.host == me && net.invite[0]) {
        wchar_t code[24];
        u82w(net.invite, code, 24);
        swprintf(t, 200, L"Kod zaproszenia: %ls", code);
        text(1, cx, y + 95, 1, 0.4f, 1.0f, 0.5f, t);
        text(2, cx, y + 120, 1, 0.75f, 0.75f, 0.8f, L"Przekaż znajomym adres serwera i ten kod (nie podawaj kodu hosta).");
    }
    for (s = 0; s < 2; s++) {
        int side = s == 0 ? SIDE_LIGHT : SIDE_DARK, row = 0;
        float x0 = cx + (s == 0 ? -420 : 20);
        rect(x0, y + 140, 400, 330, SIDE_COL[side][0] * 0.2f, SIDE_COL[side][1] * 0.2f, SIDE_COL[side][2] * 0.2f, 0.9f);
        text(0, x0 + 12, y + 168, 0, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], SIDE_NAME[side]);
        for (i = 0; i < NET_MAXP; i++) {
            if (!net.pl[i].used || net.pl[i].side != side) continue;
            swprintf(t, 200, L"%ls%ls   (%ls)%ls", i == net.host ? L"[H] " : L"", net.pl[i].name, CHARS[net.pl[i].ch].name, i == me ? L"  < ty" : L"");
            text(2, x0 + 14, y + 198 + row * 26.0f, 0, i == me ? 0.4f : 0.9f, i == me ? 1.0f : 0.9f, i == me ? 0.5f : 0.9f, t);
            row++;
        }
    }
    if (net.endT > 0 || net.roomState == 0) {
        if (net.endWin >= -1 && net.score[0] + net.score[1] > 0) {
            swprintf(t, 200, L"Ostatni mecz: Ciemni %d : %d Jaśni  -  %ls", net.score[0], net.score[1], net.endWin == 0 ? L"wygrali Ciemni" : net.endWin == 1 ? L"wygrali Jaśni" : L"remis");
            text(0, cx, y + 495, 1, 1.0f, 0.85f, 0.4f, t);
        }
    }
    if (net.host == me) text(0, cx, winH - 60.0f, 1, 0.4f, 1.0f, 0.5f, L"Enter - start      strzałki - mapa      C - tryb szybki/klasyczny      T - zmień drużynę      Esc - wyjdź");
    else text(0, cx, winH - 60.0f, 1, 0.8f, 0.8f, 0.85f, L"Czekasz na start od gospodarza      T - zmień drużynę      Esc - wyjdź");
}

static void drawNetTop(void)
{
    float cx = winW / 2.0f;
    wchar_t t[64];
    int s, secs = net.timeLeft > 0 ? net.timeLeft : 0;
    rect(cx - 70, 8, 140, 58, 0, 0, 0, 0.65f);
    swprintf(t, 64, L"%d:%02d", secs / 60, secs % 60);
    text(0, cx, 33, 1, 1, 1, 1, t);
    swprintf(t, 64, L"do %d", NET_FRAG_LIMIT);
    text(2, cx, 56, 1, 0.75f, 0.75f, 0.8f, t);
    for (s = 0; s < 2; s++) {
        int side = s == 0 ? SIDE_LIGHT : SIDE_DARK, i, alive = 0, total = 0;
        float dir = s == 0 ? -1.0f : 1.0f, x0 = cx + dir * 74 - (s == 0 ? 150 : 0);
        rect(x0, 8, 150, 58, SIDE_COL[side][0] * 0.25f, SIDE_COL[side][1] * 0.25f, SIDE_COL[side][2] * 0.25f, 0.85f);
        swprintf(t, 64, L"%ls  %d", SIDE_NAME[side], net.score[side]);
        text(0, x0 + 75, 33, 1, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], t);
        for (i = 0; i < NET_MAXP; i++) if (net.pl[i].used && net.pl[i].side == side) { total++; alive += i == net.slot ? !pdead : net.pl[i].alive; }
        swprintf(t, 64, L"żywi %d / %d", alive, total);
        text(2, x0 + 75, 56, 1, 0.8f, 0.8f, 0.85f, t);
        if (side == playerSide) rect(x0, 66, 150, 3, 0.3f, 1.0f, 0.4f, 1);
    }
    if (net.endT > 0) {
        swprintf(t, 64, net.endWin < 0 ? L"KONIEC MECZU - REMIS" : net.endWin == playerSide ? L"KONIEC MECZU - WYGRALIŚCIE" : L"KONIEC MECZU - PRZEGRALIŚCIE");
        text(1, cx, 140, 1, 1.0f, 0.85f, 0.3f, t);
    }
}

static void drawNetScoreboard(void)
{
    float w = 860, x = winW / 2.0f - w / 2, y = 90;
    int s, i;
    wchar_t t[160];
    rect(x, y, w, winH - 180.0f, 0.04f, 0.05f, 0.08f, 0.93f);
    swprintf(t, 160, L"%ls     ping %d ms", mapSet[curMap].name, (int)(net.rtt * 1000));
    text(0, x + w / 2, y + 28, 1, 1, 1, 1, t);
    for (s = 0; s < 2; s++) {
        int side = s == 0 ? SIDE_LIGHT : SIDE_DARK, row = 0;
        float x0 = x + 12 + s * (w / 2), cw = w / 2 - 24;
        rect(x0, y + 44, cw, 28, SIDE_COL[side][0] * 0.35f, SIDE_COL[side][1] * 0.35f, SIDE_COL[side][2] * 0.35f, 0.9f);
        swprintf(t, 160, L"%ls  %d", SIDE_NAME[side], net.score[side]);
        text(0, x0 + 10, y + 66, 0, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], t);
        text(2, x0 + cw - 90, y + 66, 2, 0.8f, 0.8f, 0.85f, L"K");
        text(2, x0 + cw - 20, y + 66, 2, 0.8f, 0.8f, 0.85f, L"D");
        for (i = 0; i < NET_MAXP; i++) {
            const NetPlayer *p = &net.pl[i];
            int alive = i == net.slot ? !pdead : p->alive;
            if (!p->used || p->side != side) continue;
            text(2, x0 + 10, y + 96 + row * 24.0f, 0, i == net.slot ? 0.4f : alive ? 0.95f : 0.5f, i == net.slot ? 1.0f : alive ? 0.95f : 0.5f, i == net.slot ? 0.5f : alive ? 0.95f : 0.5f, p->name);
            swprintf(t, 160, L"%d", p->kills);
            text(2, x0 + cw - 90, y + 96 + row * 24.0f, 2, 0.95f, 0.95f, 0.95f, t);
            swprintf(t, 160, L"%d", p->deaths);
            text(2, x0 + cw - 20, y + 96 + row * 24.0f, 2, 0.95f, 0.95f, 0.95f, t);
            row++;
        }
    }
}
#endif
