/* niszcz.h - elementy map, ktore da sie zniszczyc (2.5.0).
 *
 * Na kazdej mapie stoi 5 stalych rzeczy zwiazanych z jej tematem: szyba w oknie, fontanna, balonik, drzwi w waskim
 * przejsciu, akwarium... Maja od 1 do 200 HP (losowo co runde), tracą je od kul, rzuconych rzeczy i cial, wybuchow
 * oraz ciosow, a po zniszczeniu zostaja po nich okruchy, kaluza albo sama rama. Z co trzeciej (33%) wypada niebezpieczny
 * odlamek (50-100 obrazen), ktory mozna podniesc i rzucic jak kazdy przedmiot.
 *
 * Rozmieszczenie jest stale dla mapy i trybu, ale uczciwe: dwie pary lezą "lustrzanie" (tyle samo krokow od spawnu
 * Ciemnych co druga od Jasnych), piata posrodku. Obiekty, ktore blokuja pole (wolnostojace, drzwi), nie rozcinaja mapy.
 * Rysowanie jest w niszcz_rys.h. W grze sieciowej ich nie ma (serwer ich nie zna). */

static int classicMode;                                      /* tryb klasyczny (definicja dalej w strefa.c) */
static int doorsGlass(int i, V3 *mn, V3 *mx, float *y);       /* drabiny.h */
static void doorsLink(int i, int dd);

static int bgDirty;                                         /* kolizje.h: siatka bryl do przebudowy */
#define MAX_DEST 64                                         /* 5 z losowania + 1 zapasowy + szyby z ukladu (Dom ma kilkanascie okien) */
#define DEST_PER_MAP 5
#define NPASS 9
#define MAX_CHUNK 240
enum { DM_FREE, DM_WALL, DM_DOOR };                           /* wolnostojacy (blokuje pole), na scianie, w waskim przejsciu */
enum { DS_GLASS, DS_WOOD, DS_STONE, DS_POP, DS_SPLASH, DS_ZAP, DS_CLANG, DS_SOFT };    /* jak brzmi i leca okruchy */
enum { DF_CONFETTI = 1, DF_FEATHERS = 2, DF_SPARKS = 4, DF_FLOUR = 8, DF_WATER = 16, DF_BEES = 32, DF_JET = 64 };
enum {
    SH_WINDOW, SH_STAINED, SH_PORTHOLE, SH_DOOR, SH_BALLOON, SH_FOUNTAIN, SH_VASE, SH_BUST, SH_ARMOR, SH_CASE,
    SH_BARREL, SH_CRATES, SH_VENDING, SH_AQUARIUM, SH_PINATA, SH_HAY, SH_HIVE, SH_CAKE, SH_SERVER, SH_MONITOR,
    SH_LAMP, SH_SNOWMAN, SH_SIGN, SH_MIRROR, SH_DISCO, SH_NEON, SH_SACKS, SH_BIN, SH_TIRES, SH_PAINT,
    SH_TARGET, SH_DUMMY, SH_BOARDS, SH_SOLAR, SH_SHELF, SH_MUSH, SH_LOGS, SH_GLOBE, SH_CLOCK, SH_COOP,
    SH_DISH, SH_POT, SH_STALL, SH_INSUL, SH_CART, SH_WINDSH, SH_HYDRANT, SH_COPIER, SH_SCALES, SH_PLANT,
    SH_BENCH, SH_ORNAMENT, SH_XTREE, SH_CANDLES, SH_PIPES, SH_CABINET, SH_TRAMP, SH_COUNT
};

/* opis rodzaju; kolory jako 0xRRGGBB: a - rama/podstawa, b - glowny material, c - dodatek */
typedef struct {
    const wchar_t *name, *cry;                       /* nazwa i okrzyk przy zniszczeniu */
    unsigned char shape, var, mount, snd, stump, fx;
    unsigned a, b, c, puff, pud;                     /* puff: kolor chmurki, pud: kolor kaluzy (gdy pudR > 0) */
    float w, h, d, y0, pudR;                         /* wymiary (m), wysokosc nad podloga (okna), promien kaluzy */
    const wchar_t *loot; unsigned char lshape, lsharp; unsigned la, lb; float lkg;     /* co moze z tego wypasc */
} DestDef;

typedef struct {
    int def, cell, alive, blocks, box, door, grp;   /* grp: ile kolejnych deco nalezy do tej szyby (okno dachowe z kilku pasow) */       /* door: numer drzwi + 1, gdy to szyba drzwi tarasowych; -(numer deco + 1), gdy szyba okna z ukladu (obie nie rysowane tu) */
    float hp, hpMax, x, y, z, yaw, wob, wobT, t, hitT;
    V3 c;
} Dest;

typedef struct { int on, rest, flat; V3 p, v, rot, spin; float sz; unsigned col; } Chunk;
typedef struct { int on; V3 p; float r, t; unsigned col; } Puddle;

static Dest dest[MAX_DEST];
static int ndest;
static int glassDecoBroken(int k)                             /* czy szyba okna z ukladu (deco k) jest juz rozbita */
{
    int i;
    for (i = 0; i < ndest; i++) if (dest[i].door < 0 && k >= -dest[i].door - 1 && k < -dest[i].door - 1 + (dest[i].grp > 1 ? dest[i].grp : 1)) return !dest[i].alive;
    return 0;
}
static Chunk chunk[MAX_CHUNK];
static int chunkNext;
static Puddle puddle[MAX_DEST];
static int shardNext;

#include "niszcz_dane.h"

static RGB8 hexc(unsigned x) { return rgb((int)((x >> 16) & 255), (int)((x >> 8) & 255), (int)(x & 255)); }
static const DestDef *destDef(const Dest *d) { return &DESTDEF[d->def]; }
static float destFrac(const Dest *d) { return clampf(1.0f - d->hp / d->hpMax, 0, 1); }

/* ------------------------------------------------------------ okruchy */
static void chunkAdd(V3 p, V3 v, float sz, int flat, unsigned col)
{
    Chunk *c = NULL;
    int i;
    for (i = 0; i < MAX_CHUNK; i++) if (!chunk[i].on) { c = &chunk[i]; break; }
    if (!c) { c = &chunk[chunkNext]; chunkNext = (chunkNext + 1) % MAX_CHUNK; }
    c->on = 1; c->rest = 0; c->flat = flat; c->p = p; c->v = v; c->sz = sz; c->col = col;
    c->rot = v3(frand() * 360, frand() * 360, 0);
    c->spin = v3((frand() - 0.5f) * 900, (frand() - 0.5f) * 900, 0);
}

static void updateChunks(float dt)
{
    int i, k;
    for (i = 0; i < MAX_CHUNK; i++) {
        Chunk *c = &chunk[i];
        if (!c->on || c->rest) continue;
        for (k = 0; k < 2; k++) {
            float h = dt / 2, fl;
            V3 p;
            c->v.y -= 14.0f * h;
            p = c->p; p.x += c->v.x * h;
            if (solidAt(p)) c->v.x *= -0.35f; else c->p.x = p.x;
            p = c->p; p.z += c->v.z * h;
            if (solidAt(p)) c->v.z *= -0.35f; else c->p.z = p.z;
            p = c->p; p.y += c->v.y * h;
            fl = lvlNow() ? terrainSupport(p, 0.05f, p.y + 0.25f) : 0.0f;
            if (p.y - c->sz * (c->flat ? 0.1f : 0.5f) < fl) {
                c->p.y = fl + c->sz * (c->flat ? 0.1f : 0.5f);
                if (c->v.y < -2.2f) c->v.y *= -0.38f; else c->v.y = 0;
                c->v.x *= 0.62f; c->v.z *= 0.62f;
                c->spin = mul(c->spin, 0.5f);
            } else c->p.y = p.y;
        }
        c->rot.x += c->spin.x * dt; c->rot.y += c->spin.y * dt;
        if (c->v.y == 0 && fabsf(c->v.x) + fabsf(c->v.z) < 0.25f) { c->rest = 1; if (c->flat) c->rot.x = 0; }
    }
}

/* ------------------------------------------------------------ ustalanie miejsc */
static unsigned destSeed;
static unsigned destRnd(void) { destSeed = destSeed * 1664525u + 1013904223u; return destSeed >> 8; }

static int navStartDark = -1, navStartLight = -1;

/* ile wezlow dosiegnie sie ze startu; seen: ktore */
static int destReach(int start, unsigned char *seen)
{
    static int q[NNODEMAX];
    int head = 0, tail = 0, n = 0, i;
    memset(seen, 0, NNODEMAX);
    if (start < 0) return 0;
    seen[start] = 1; q[tail++] = start;
    while (head < tail) {
        int c = q[head++];
        n++;
        for (i = 0; i < 4; i++) {
            int m = navLink[c][i];
            if (m < 0 || seen[m]) continue;
            seen[m] = 1; q[tail++] = m;
        }
    }
    return n;
}

/* dlugosc najkrotszej drogi miedzy startami (w krokach), -1 gdy nie ma */
static int destPathLen(void)
{
    static int q[NNODEMAX];
    static short d[NNODEMAX];
    int head = 0, tail = 0, i;
    if (navStartDark < 0 || navStartLight < 0) return -1;
    for (i = 0; i < NNODE; i++) d[i] = -1;
    d[navStartDark] = 0; q[tail++] = navStartDark;
    while (head < tail) {
        int c = q[head++];
        if (c == navStartLight) return d[c];
        for (i = 0; i < 4; i++) {
            int m = navLink[c][i];
            if (m < 0 || d[m] >= 0) continue;
            d[m] = (short)(d[c] + 1);
            q[tail++] = m;
        }
    }
    return -1;
}
static int destBasePath;
static short destBase[2][NNODEMAX];                     /* odleglosci od startow przed jakimkolwiek przedmiotem */

/* czy zadne pole nie oddalilo sie od ktoregos startu o wiecej niz 'slack' krokow (blokada nie moze zrobic wielkiego objazdu) */
static int destDetourOk(int slack)
{
    static short d[NNODEMAX];
    int side, i;
    for (side = 0; side < 2; side++) {
        spawnSteps(side ? 'J' : 'T', d);
        for (i = 0; i < NNODE; i++) {
            if (destBase[side][i] < 0) continue;
            if (d[i] < 0 || d[i] > destBase[side][i] + slack) {
                if (i < NC && destBlock[i]) continue;      /* samo zablokowane pole */
                return 0;
            }
        }
    }
    return 1;
}

/* zablokuj pole w nawigacji, ale tylko gdy mapa zostaje cala (oba spawny sie widza, nic nie odpada) i objazd nie jest dluzszy niz o kilka krokow */
static int destForce;                                   /* 1: szyba z ukladu mapy - stoi zawsze, byle nie odcinala mapy */
static int destBlockCell(int c, int *reach)
{
    static unsigned char seen[NNODEMAX];
    int n;
    destBlock[c] = 1;
    buildNavAt(c);
    n = destReach(navStartDark, seen);
    if (destForce && n >= *reach - 1 && n <= *reach && (navStartLight < 0 || seen[navStartLight])) { *reach = n; return 1; }
    if (n == *reach - 1 && (navStartLight < 0 || seen[navStartLight]) && destPathLen() <= destBasePath + 4 && destDetourOk(8)) { *reach = n; return 1; }
    destBlock[c] = 0;
    buildNavAt(c);
    return 0;
}

/* pole potrzebne botom (punkty trasy, wejscia, stanowiska) albo lezace na bombsite: nic blokujacego tam nie stanie */
static int destReserved(int x, int z)
{
    const MapDef *m = &mapSet[curMap];
    int s, e, dx, dz;
    for (s = 0; s < 2; s++) {
        const unsigned char *r = m->site[s];
        if (x >= r[0] && x <= r[2] && z >= r[1] && z <= r[3]) return 1;
        for (e = 0; e < 2; e++) {
            const unsigned char *w = m->way[s][e], *n = m->entry[s][e];
            if (x == w[0] && z == w[1]) return 1;
            if (x == n[0] && z == n[1]) return 1;
        }
        for (e = 0; e < 6; e++) {
            const unsigned char *h = m->hold[s][e];
            dx = x - h[0]; dz = z - h[1];
            if (dx == 0 && dz == 0) return 1;
        }
    }
    for (e = 0; e < 6; e++) if (x == m->midhold[e][0] && z == m->midhold[e][1]) return 1;
    for (e = 0; e < m->nlad; e++) {                     /* drabiny i drzwi: wolne pole wokol */
        const LadDef *d = &m->lad[e];
        int ux = d->x + (d->dir == 0) - (d->dir == 1), uz = d->z + (d->dir == 2) - (d->dir == 3);
        if ((abs(x - d->x) <= 1 && abs(z - d->z) <= 1) || (abs(x - ux) <= 1 && abs(z - uz) <= 1)) return 1;
    }
    for (e = 0; e < m->ndoor; e++) {
        const DoorDef *d = &m->door[e];
        if (x >= d->x0 - 1 && x <= d->x1 + 1 && z >= d->z0 - 1 && z <= d->z1 + 1) return 1;
    }
    return 0;
}

typedef struct { short c, a, b; unsigned char mask; signed char wall; } DCand;      /* mask: bit mountu; wall: strona sciany (0 +x, 1 -x, 2 +z, 3 -z) */

static void destRegister(int def, int c, int wall, int *reach)
{
    const DestDef *D = &DESTDEF[def];
    Dest *d = &dest[ndest];
    int cx = c % MW, cz = c / MW;
    float base = groundAt(cx, cz, (cx + 0.5f) * CELL, (cz + 0.5f) * CELL), fx = (cx + 0.5f) * CELL, fz = (cz + 0.5f) * CELL, yaw = 0, ex, ez;
    V3 mn, mx;
    memset(d, 0, sizeof(*d));
    d->def = def; d->cell = c; d->alive = 1;
    if (D->mount == DM_FREE) {
        yaw = frand() * 360.0f;
        ex = D->w; ez = D->d;
        if (!destBlockCell(c, reach)) return;
        d->blocks = 1;
    } else if (D->mount == DM_DOOR) {
        int alongX = cellAt(cx - 1, cz) == '#';                  /* sciany po bokach (x): drzwi biegna wzdluz x */
        yaw = alongX ? 0.0f : 90.0f;
        ex = alongX ? CELL : D->d; ez = alongX ? D->d : CELL;
        if (!destBlockCell(c, reach)) return;
        d->blocks = 1;
    } else {
        static const float DX[4] = { 1, -1, 0, 0 }, DZ[4] = { 0, 0, 1, -1 };
        float fdx = -DX[wall], fdz = -DZ[wall];                  /* przodem od sciany */
        yaw = atan2f(fdx, fdz) * 180.0f / PI;
        fx += DX[wall] * CELL * 0.5f; fz += DZ[wall] * CELL * 0.5f;
        ex = fdx != 0 ? D->d : D->w; ez = fdx != 0 ? D->w : D->d;
        mn = v3(fx + fdx * D->d * 0.5f - ex * 0.5f, 0, fz + fdz * D->d * 0.5f - ez * 0.5f);
        mx = v3(mn.x + ex, 0, mn.z + ez);
        goto boxed;
    }
    mn = v3(fx - ex * 0.5f, 0, fz - ez * 0.5f);
    mx = v3(fx + ex * 0.5f, 0, fz + ez * 0.5f);
boxed:
    mn.y = base + D->y0; mx.y = base + D->y0 + D->h;
    d->x = D->mount == DM_WALL ? fx : (cx + 0.5f) * CELL;
    d->z = D->mount == DM_WALL ? fz : (cz + 0.5f) * CELL;
    d->y = base; d->yaw = yaw;
    d->c = v3((mn.x + mx.x) / 2, base, (mn.z + mx.z) / 2);
    d->box = nbox;
    boxes[nbox].mn = mn; boxes[nbox].mx = mx; boxes[nbox].tex = 2;
    nbox++;
    d->hpMax = (float)(1 + rand() % 200);
    d->hp = d->hpMax;
    ndest++;
}

static void destPlace(void)
{
    static const struct { int tol; float lo, hi; int gap; } PASS[NPASS] = {
        { 1, 0.20f, 0.46f, 16 }, { 2, 0.20f, 0.47f, 16 }, { 3, 0.12f, 0.49f, 9 }, { 4, 0.05f, 0.50f, 9 }, { 6, 0.05f, 0.50f, 6 }, { 8, 0.0f, 0.50f, 4 },
        { 12, 0.0f, 0.50f, 4 }, { 18, 0.0f, 1.0f, 2 }, { 24, 0.0f, 1.0f, 1 } };
    static DCand cand[MWMAX * MHMAX];
    static short taken[MAX_DEST];
    static unsigned char seen[NNODEMAX];
    static const char DIRC[4] = { 0, 0, 0, 0 };
    const unsigned char *row = DESTMAP[curMap];
    const Lvl *l = lvlNow();
    int nc = 0, c, i, j, pass, reach, slot[DEST_PER_MAP], done[DEST_PER_MAP] = { 0 }, spare = row[DEST_PER_MAP];
    (void)DIRC;
    destSeed = (unsigned)(curMap * 7919 + classicMode * 131 + 17);
    memset(taken, -1, sizeof(taken));
    navStartDark = navStartLight = -1;
    for (c = 0; c < NC; c++) {
        char ch = cellAt(c % MW, c / MW);
        if (ch == 'T' && navStartDark < 0) navStartDark = spawnNode(c);
        if (ch == 'J' && navStartLight < 0) navStartLight = spawnNode(c);
    }
    reach = destReach(navStartDark, seen);
    for (i = 0; i < mapSet[curMap].nwin; i++) {                  /* szyby do rozbicia z ukladu mapy (np. Nuke): 10 HP, po rozbiciu to przejscie */
        int before = ndest, rr = reach;
        destForce = 1;
        destRegister(mapSet[curMap].win[i * 3 + 2] == 1 ? DD_TRAMP : DD_WIN_PASS, mapSet[curMap].win[i * 3 + 1] * MW + mapSet[curMap].win[i * 3], 0, &rr);
        destForce = 0;
        if (ndest > before) { reach = rr; dest[before].hpMax = dest[before].hp = mapSet[curMap].win[i * 3 + 2] == 1 ? 100.0f : 10.0f; }
    }
    for (i = 0; ; i++) {                                        /* przeszklone drzwi tarasowe: 50 HP, szyba do trafiania tylko przy zamknietych drzwiach */
        V3 mn, mx;
        float y;
        int r = doorsGlass(i, &mn, &mx, &y);
        Dest *d;
        if (r < 0) break;
        doorsLink(i, -1);
        if (!r || ndest >= MAX_DEST || nbox >= MAX_BOX) continue;
        d = &dest[ndest];
        memset(d, 0, sizeof(*d));
        d->def = DD_WIN_PASS; d->alive = 1; d->door = i + 1;
        d->cell = (int)((mn.z + mx.z) * 0.5f / CELL) * MW + (int)((mn.x + mx.x) * 0.5f / CELL);
        d->x = (mn.x + mx.x) * 0.5f; d->z = (mn.z + mx.z) * 0.5f; d->y = y; d->c = v3(d->x, y, d->z);
        d->box = nbox; boxes[nbox].mn = mn; boxes[nbox].mx = mx; boxes[nbox].tex = 2; nbox++;
        d->hpMax = d->hp = 50.0f;
        doorsLink(i, ndest);
        ndest++;
    }
    {                                                           /* szyby okien z ukladu (deco z flaga 4): 25 HP, kolizja tylko przez pudelko celu */
        int nd, k;
        const Deco *dk = mapDeco(&mapSet[curMap], &nd);
        for (k = 0; dk && k < nd; k++) {
            const Deco *e = &dk[k];
            Dest *d;
            float tx, tz;
            if (!(e->f & 4) || e->k != 'B') continue;
            tx = e->w < 0.16f ? 0.08f : e->w / 2; tz = e->d < 0.16f ? 0.08f : e->d / 2;
            if ((e->f & 128) && ndest > 0 && dest[ndest - 1].door < 0 && -dest[ndest - 1].door - 1 + dest[ndest - 1].grp == k) {   /* 128: dalszy pas tej samej szyby */
                Box *g = &boxes[dest[ndest - 1].box];
                if (e->x - tx < g->mn.x) g->mn.x = e->x - tx; if (e->x + tx > g->mx.x) g->mx.x = e->x + tx;
                if (e->y < g->mn.y) g->mn.y = e->y; if (e->y + e->h > g->mx.y) g->mx.y = e->y + e->h;
                if (e->z - tz < g->mn.z) g->mn.z = e->z - tz; if (e->z + tz > g->mx.z) g->mx.z = e->z + tz;
                dest[ndest - 1].grp++;
                dest[ndest - 1].c = mul(add(g->mn, g->mx), 0.5f); dest[ndest - 1].x = dest[ndest - 1].c.x; dest[ndest - 1].z = dest[ndest - 1].c.z;
                continue;
            }
            if (ndest >= MAX_DEST || nbox >= MAX_BOX) continue;
            d = &dest[ndest];
            memset(d, 0, sizeof(*d));
            d->def = DD_WIN_PASS; d->alive = 1; d->door = -(k + 1); d->grp = 1;
            d->x = e->x; d->z = e->z; d->y = e->y; d->c = v3(e->x, e->y + e->h * 0.5f, e->z);
            d->cell = (int)(e->z / CELL) * MW + (int)(e->x / CELL);
            d->box = nbox; boxes[nbox].mn = v3(e->x - tx, e->y, e->z - tz); boxes[nbox].mx = v3(e->x + tx, e->y + e->h, e->z + tz); boxes[nbox].tex = 2; nbox++;
            d->hpMax = d->hp = 25.0f;
            ndest++;
        }
    }
    spawnSteps('T', itemSteps[0]);                              /* punkt odniesienia po szybach z ukladu (stoja zawsze), dalej liczy sie tylko to, co dolozy losowanie */
    spawnSteps('J', itemSteps[1]);
    reach = destReach(navStartDark, seen);
    destBasePath = destPathLen();
    memcpy(destBase[0], itemSteps[0], sizeof(destBase[0]));
    memcpy(destBase[1], itemSteps[1], sizeof(destBase[1]));
    for (c = 0; c < NC; c++) {
        int x = c % MW, z = c / MW, n[4], nw = 0, open = 0, diag = 1;
        char ch = cellAt(x, z);
        DCand *k = &cand[nc];
        static const int DX[4] = { 1, -1, 0, 0 }, DZ[4] = { 0, 0, 1, -1 };
        if (ch != '.' && ch != ',') continue;
        if (itemSteps[0][c] < 7 || itemSteps[1][c] < 7) continue;                    /* nie przy spawnach */
        if (l && (l[c].ramp || l[c].deck)) continue;
        for (i = 0; i < 4; i++) {
            n[i] = cellAt(x + DX[i], z + DZ[i]);
            nw += n[i] == '#';
            open += walkable(x + DX[i], z + DZ[i]);
        }
        for (i = -1; i <= 1; i += 2) for (j = -1; j <= 1; j += 2) diag &= walkable(x + i, z + j);
        k->c = (short)c; k->a = itemSteps[0][c]; k->b = itemSteps[1][c]; k->mask = 0; k->wall = -1;
        if (nw == 0 && open == 4 && diag && !destReserved(x, z)) k->mask |= 1 << DM_FREE;
        else if (nw == 1 && open == 3 && !destReserved(x, z)) k->mask |= 1 << DM_FREE;
        if (nw == 1 && open == 3) {
            k->mask |= 1 << DM_WALL;
            for (i = 0; i < 4; i++) if (n[i] == '#') k->wall = (signed char)i;
        }
        if (nw == 2 && open == 2 && ((n[0] == '#' && n[1] == '#') || (n[2] == '#' && n[3] == '#')) && !destReserved(x, z)) k->mask |= 1 << DM_DOOR;
        if (k->mask) nc++;
    }
    for (i = nc - 1; i > 0; i--) { DCand t = cand[i]; j = (int)(destRnd() % (unsigned)(i + 1)); cand[i] = cand[j]; cand[j] = t; }
    /* waskich przejsc jest malo: drzwi trafiaja na srodkowe miejsce (wystarczy jedno pole), drugie drzwi i brak miejsca zastepuje rezerwowy wolnostojacy */
    {
        int doors = 0, di = -1;
        for (i = 0; i < DEST_PER_MAP; i++) slot[i] = row[i];
        for (i = 0; i < DEST_PER_MAP; i++) if (DESTDEF[slot[i]].mount == DM_DOOR) {
            int any = 0;
            for (j = 0; j < nc; j++) if (cand[j].mask & (1 << DM_DOOR)) { any = 1; break; }
            if (!any || doors++) slot[i] = spare;
            else di = i;
        }
        if (di >= 0 && di != 4) { int t = slot[4]; slot[4] = slot[di]; slot[di] = t; }
        for (i = 0; i < DEST_PER_MAP; i++) {
            int m = DESTDEF[slot[i]].mount, any = 0;
            for (j = 0; j < nc; j++) if (cand[j].mask & (1 << m)) { any = 1; break; }
            if (!any) slot[i] = spare;
        }
    }
    for (pass = 0; pass < NPASS; pass++) {
        int g = PASS[pass].gap;
        /* dwie pary: pierwszy z pary blizej Ciemnych (pary A i B na roznej glebokosci), drugi tyle samo od Jasnych */
        for (int pr = 0; pr < 2; pr++) {
            int s0 = pr * 2, s1 = pr * 2 + 1;
            float lo = pr == 0 ? PASS[pass].lo : PASS[pass].lo + 0.14f, hi = pr == 0 ? PASS[pass].hi - 0.10f : PASS[pass].hi;
            if (PASS[pass].hi >= 1.0f) { lo = 0.0f; hi = 1.0f; }
            if (done[s0] || done[s1]) continue;
            for (i = 0; i < nc && !done[s0]; i++) {
                const DCand *p = &cand[i];
                float r = (float)p->a / (float)(p->a + p->b);
                int ok = 1;
                if (!(p->mask & (1 << DESTDEF[slot[s0]].mount)) || r < lo || r > hi) continue;
                for (j = 0; j < ndest; j++) if ((dest[j].cell % MW - p->c % MW) * (dest[j].cell % MW - p->c % MW) + (dest[j].cell / MW - p->c / MW) * (dest[j].cell / MW - p->c / MW) < g) ok = 0;
                if (!ok) continue;
                for (j = 0; j < nc && !done[s0]; j++) {
                    const DCand *q = &cand[j];
                    int kx, kz;
                    if (j == i || !(q->mask & (1 << DESTDEF[slot[s1]].mount))) continue;
                    if (abs(q->a - p->b) > PASS[pass].tol || abs(q->b - p->a) > PASS[pass].tol) continue;
                    kx = q->c % MW - p->c % MW; kz = q->c / MW - p->c / MW;
                    if (kx * kx + kz * kz < g) continue;
                    ok = 1;
                    for (int t = 0; t < ndest; t++) { int dx = dest[t].cell % MW - q->c % MW, dz = dest[t].cell / MW - q->c / MW; if (dx * dx + dz * dz < g) ok = 0; }
                    if (!ok) continue;
                    {
                        int before = ndest, rr = reach;
                        destRegister(slot[s0], p->c, p->wall, &rr);
                        if (ndest == before) { if (DESTDEF[slot[s0]].mount != DM_WALL) ((DCand *)p)->mask &= (unsigned char)~((1 << DM_FREE) | (1 << DM_DOOR)); continue; }   /* odrzucone: zablokowaloby mape */
                        reach = rr;
                        destRegister(slot[s1], q->c, q->wall, &rr);
                        if (ndest == before + 1) {                             /* drugiego nie da sie: cofnij pierwszy */
                            if (DESTDEF[slot[s1]].mount != DM_WALL) ((DCand *)q)->mask &= (unsigned char)~((1 << DM_FREE) | (1 << DM_DOOR));
                            Dest *d0 = &dest[before];
                            if (d0->blocks) { destBlock[d0->cell] = 0; buildNavAt(d0->cell); reach = destReach(navStartDark, seen); }
                            nbox--; ndest--;
                            continue;
                        }
                        reach = rr;
                        done[s0] = done[s1] = 1;
                    }
                }
            }
        }
        if (!done[4]) {
            for (i = 0; i < nc && !done[4]; i++) {
                const DCand *p = &cand[i];
                int ok = 1, before = ndest, rr = reach;
                if (!(p->mask & (1 << DESTDEF[slot[4]].mount)) || abs(p->a - p->b) > (PASS[pass].tol > 14 ? 14 : PASS[pass].tol)) continue;
                for (j = 0; j < ndest; j++) { int dx = dest[j].cell % MW - p->c % MW, dz = dest[j].cell / MW - p->c / MW; if (dx * dx + dz * dz < g) ok = 0; }
                if (!ok) continue;
                destRegister(slot[4], p->c, p->wall, &rr);
                if (ndest == before) { if (DESTDEF[slot[4]].mount != DM_WALL) ((DCand *)p)->mask &= (unsigned char)~((1 << DM_FREE) | (1 << DM_DOOR)); continue; }
                reach = rr;
                done[4] = 1;
            }
        }
    }
    /* ostatnia deska ratunku: co sie nie zmiescilo w parach, trafia sam, jak najblizej rowno od obu spawnow (drzwi, ktore rozcinalyby mape, zastepuje rezerwowy) */
    for (i = 0; i < DEST_PER_MAP; i++) {
        int tryd, best, bd;
        if (done[i]) continue;
        for (tryd = 0; tryd < 2 && !done[i]; tryd++) {
            int def = tryd ? row[DEST_PER_MAP] : slot[i], m = DESTDEF[def].mount;
            for (;;) {
                best = -1; bd = 9999;
                for (j = 0; j < nc; j++) {
                    int ok = 1, t, dd = abs(cand[j].a - cand[j].b);
                    if (!(cand[j].mask & (1 << m)) || dd >= bd || (tryd == 0 && dd > 14)) continue;
                    for (t = 0; t < ndest; t++) { int dx = dest[t].cell % MW - cand[j].c % MW, dz = dest[t].cell / MW - cand[j].c / MW; if (dx * dx + dz * dz < 4) ok = 0; }
                    if (ok) { best = j; bd = dd; }
                }
                if (best < 0) break;
                {
                    int before = ndest, rr = reach;
                    destRegister(def, cand[best].c, cand[best].wall, &rr);
                    if (ndest > before) { reach = rr; done[i] = 1; break; }
                    cand[best].mask &= (unsigned char)~(1 << m);
                }
            }
        }
    }
#ifdef DESTDBG
    if (getenv("DESTCAND")) for (j = 0; j < nc; j++) printf("C %d %d %d\n", cand[j].a, cand[j].b, cand[j].mask);
    { int cnt[3] = { 0, 0, 0 };
      for (j = 0; j < nc; j++) for (i = 0; i < 3; i++) if (cand[j].mask & (1 << i)) cnt[i]++;
      printf("map %d nc=%d free=%d wall=%d door=%d done=%d%d%d%d%d slots mounts=%d%d%d%d%d ndest=%d\n", curMap, nc, cnt[0], cnt[1], cnt[2], done[0], done[1], done[2], done[3], done[4],
        DESTDEF[slot[0]].mount, DESTDEF[slot[1]].mount, DESTDEF[slot[2]].mount, DESTDEF[slot[3]].mount, DESTDEF[slot[4]].mount, ndest); }
#endif
    (void)taken;
}

/* ------------------------------------------------------------ zniszczenie i obrazenia */
static void destPuddle(const Dest *d, const DestDef *D)
{
    int i;
    if (D->pudR <= 0) return;
    for (i = 0; i < MAX_DEST; i++) if (!puddle[i].on) break;
    if (i == MAX_DEST) i = 0;
    puddle[i].on = 1; puddle[i].p = v3(d->c.x, d->y + 0.012f, d->c.z); puddle[i].r = D->pudR; puddle[i].t = 0; puddle[i].col = D->pud;
}

static void destSpawnLoot(const Dest *d, const DestDef *D)
{
    ItemDef *s;
    V3 p;
    if (!D->loot || frand() >= 0.33f) return;
    s = &shardDef[shardNext % MAX_SHARDS];
    s->name = D->loot; s->shape = D->lshape; s->a = hexc(D->la); s->b = hexc(D->lb); s->kg = D->lkg; s->sharp = D->lsharp;
    s->dmg = 50 + rand() % 51;
    p = d->c;
    if (D->mount == DM_WALL) {
        float a = d->yaw * PI / 180.0f;
        p.x += sinf(a) * 0.55f; p.z += cosf(a) * 0.55f;
    }
    p.y = pointFloor(v3(p.x, d->y + 0.3f, p.z));
    itemLay(SHARD0 + shardNext % MAX_SHARDS, p);
    shardNext++;
}

static void destBurst(const Dest *d, const DestDef *D, V3 dir)
{
    int n = 10 + (int)(D->w * D->h * 6), i;
    V3 c = add(d->c, v3(0, D->y0 + D->h * 0.5f, 0));
    unsigned col[3];
    float r = D->w > D->d ? D->w : D->d;
    col[0] = D->b; col[1] = D->a; col[2] = D->c;
    if (n > 26) n = 26;
    if (D->snd == DS_POP) n = 8;
    for (i = 0; i < n; i++) {
        V3 p = add(c, v3((frand() - 0.5f) * r * 0.8f, (frand() - 0.5f) * D->h * 0.7f, (frand() - 0.5f) * r * 0.8f));
        V3 v = add(mul(dir, 2.0f), v3((frand() - 0.5f) * 6.0f, 1.5f + frand() * 4.5f, (frand() - 0.5f) * 6.0f));
        int flat = D->snd == DS_GLASS && (i & 1);
        chunkAdd(p, v, 0.035f + frand() * (flat ? 0.07f : 0.06f), flat, col[i % 3]);
    }
    {
        RGB8 pf = hexc(D->puff);
        spawnParts(c, pf.r / 255.0f, pf.g / 255.0f, pf.b / 255.0f, 16);
        spawnParts(c, pf.r / 255.0f * 0.8f, pf.g / 255.0f * 0.8f, pf.b / 255.0f * 0.8f, 8);
    }
    if (D->fx & DF_CONFETTI)
        for (i = 0; i < 7; i++) spawnParts(c, 0.4f + frand() * 0.6f, 0.4f + frand() * 0.6f, 0.4f + frand() * 0.6f, 9);
    if (D->fx & DF_FEATHERS) { spawnParts(c, 1, 1, 0.95f, 20); spawnParts(c, 0.8f, 0.8f, 0.8f, 10); }
    if (D->fx & DF_SPARKS) { spawnParts(c, 1.0f, 0.85f, 0.2f, 18); spawnParts(c, 1.0f, 0.5f, 0.1f, 10); spawnParts(c, 0.3f, 0.3f, 0.32f, 8); }
    if (D->fx & DF_FLOUR) { for (i = 0; i < 5; i++) spawnParts(add(c, v3(frand() - 0.5f, 0, frand() - 0.5f)), 0.95f, 0.95f, 0.92f, 10); }
    if (D->fx & DF_WATER) { spawnParts(c, 0.45f, 0.7f, 1.0f, 24); spawnParts(c, 0.8f, 0.9f, 1.0f, 14); }
    if (D->fx & DF_BEES) spawnParts(c, 0.95f, 0.8f, 0.1f, 22);
}

static const int DSND[8] = { S_GLASS, S_CRASH, S_CLANG, S_POP, S_SPLASH, S_ZAP, S_CLANG, S_THUD };

static void destUnblock(Dest *d)
{
    boxes[d->box].mn = v3(-900, -900, -900);
    boxes[d->box].mx = v3(-899, -899, -899);
    if (d->blocks) { destBlock[d->cell] = 0; d->blocks = 0; buildNavAt(d->cell); }
}

static void destBreak(int i, int from, V3 dir)
{
    Dest *d = &dest[i];
    const DestDef *D = destDef(d);
    d->alive = 0; d->t = 0; d->hp = 0;
    destUnblock(d);
    destBurst(d, D, dir);
    destPuddle(d, D);
    soundAt(add(d->c, v3(0, 1, 0)), DSND[D->snd], 1.0f, 45.0f);
    if (D->snd == DS_GLASS) soundAt(d->c, S_CLICK, 0.6f, 30.0f);
    if (D->fx & DF_WATER) soundAt(d->c, S_SPLASH, 0.8f, 40.0f);
    destSpawnLoot(d, D);
    if (from == PLAYER) {
        swprintf(hitText, 64, L"%ls  %ls", D->cry, D->name);
        hitT = 1.8f; hitMark = 0.2f;
        play(S_HIT, 0.5f);
    }
    noise(d->c, from >= 0 && from != PLAYER ? bots[from].side : playerSide);
}

/* obrazenia; zwraca 1, gdy zniszczone */
static int destDamage(int i, float dmg, V3 at, V3 dir, int from)
{
    Dest *d = &dest[i];
    const DestDef *D = destDef(d);
    int k;
    if (!d->alive || dmg < 1) return 0;
    d->hp -= dmg;
    d->hitT = 0.25f;
    d->wob = clampf(dmg * 0.08f, 0.8f, 5.0f); d->wobT = 0;
    if (from == PLAYER) hitMark = 0.15f;
    if (d->hp <= 0) { destBreak(i, from, dir); return 1; }
    for (k = 0; k < 4; k++) {
        float sz = 0.025f + frand() * 0.035f;
        chunkAdd(at, add(mul(dir, -1.5f), v3((frand() - 0.5f) * 3, 1.0f + frand() * 2.5f, (frand() - 0.5f) * 3)), sz, D->snd == DS_GLASS, k & 1 ? D->b : D->a);
    }
    spawnParts(at, 0.9f, 0.9f, 0.85f, 3);
    soundAt(at, D->snd == DS_GLASS ? S_CLICK : D->snd == DS_WOOD ? S_THUD : S_CLANG, D->snd == DS_GLASS ? 0.9f : 0.5f, 28.0f);
    return 0;
}

/* pierwszy zywy przedmiot na promieniu bliżej niz *best; -1 gdy zaden */
static int destRay(V3 o, V3 d, float *best)
{
    int i, hit = -1;
    for (i = 0; i < ndest; i++) {
        float t;
        if (!dest[i].alive) continue;
        t = rayBox(o, d, boxes[dest[i].box].mn, boxes[dest[i].box].mx);
        if (t >= 0 && t < *best) { *best = t; hit = i; }
    }
    return hit;
}

/* pocisk wypuszczony z o w kierunku d, dalej niz dist przestaje sie liczyc: trafia przedmiot przed celem */
static int destShot(V3 o, V3 d, float maxd, float dmg, int from)
{
    float t = maxd;
    int i = destRay(o, d, &t);
    if (i < 0) return 0;
    destDamage(i, dmg, add(o, mul(d, t)), d, from);
    return 1;
}

/* wybuch: im blizej, tym mocniej (obrazenia 'dmg' w srodku) */
static void destBlast(V3 at, float dmg, float sig)
{
    int i;
    for (i = 0; i < ndest; i++) {
        V3 c = add(dest[i].c, v3(0, DESTDEF[dest[i].def].y0 + DESTDEF[dest[i].def].h * 0.5f, 0));
        float d = len(sub(c, at)), k;
        if (!dest[i].alive || d > sig * 2.6f) continue;
        k = dmg * expf(-d * d / (2 * sig * sig));
        destDamage(i, k, c, norm(sub(c, at)), -1);
    }
}

/* rzucona rzecz lub cialo na odcinku p -> p + dir * len_: uderza w pierwszy przedmiot; zwraca numer albo -1 */
static int destSweep(V3 p, V3 dir, float len_, float dmg, int from, int pad)
{
    float best = len_ + (float)pad * 0.0f;
    int i, hit = -1;
    for (i = 0; i < ndest; i++) {
        float t;
        V3 mn, mx;
        if (!dest[i].alive) continue;
        mn = sub(boxes[dest[i].box].mn, v3(0.12f, 0.12f, 0.12f));
        mx = add(boxes[dest[i].box].mx, v3(0.12f, 0.12f, 0.12f));
        t = rayBox(p, dir, mn, mx);
        if (t >= 0 && t <= best) { best = t; hit = i; }
    }
    if (hit >= 0) destDamage(hit, dmg, add(p, mul(dir, best)), dir, from);
    return hit;
}

/* cios: najblizszy przedmiot przed graczem w zasiegu reki */
static int destMelee(V3 o, float yawA, float range, float dmg, int from)
{
    int i, hit = -1;
    float bd = range;
    for (i = 0; i < ndest; i++) {
        const Box *b = &boxes[dest[i].box];
        float cx, cz, dx, dz, d, ang;
        if (!dest[i].alive) continue;
        cx = clampf(o.x, b->mn.x, b->mx.x); cz = clampf(o.z, b->mn.z, b->mx.z);
        dx = cx - o.x; dz = cz - o.z; d = sqrtf(dx * dx + dz * dz);
        if (d > bd || o.y > b->mx.y + 0.3f || o.y < b->mn.y - 0.6f) continue;
        ang = atan2f(dx, -dz) - yawA;
        while (ang > PI) ang -= 2 * PI;
        while (ang < -PI) ang += 2 * PI;
        if (d > 0.35f && fabsf(ang) > 0.9f) continue;
        bd = d; hit = i;
    }
    if (hit >= 0) destDamage(hit, dmg, v3(clampf(o.x, boxes[dest[hit].box].mn.x, boxes[dest[hit].box].mx.x), o.y, clampf(o.z, boxes[dest[hit].box].mn.z, boxes[dest[hit].box].mx.z)), v3(sinf(yawA), 0, -cosf(yawA)), from);
    return hit >= 0;
}

/* ------------------------------------------------------------ runda */
static void destReset(void)
{
    int i, k = 0;
    for (i = 0; i < nbox; i++) if (boxes[i].tex != 2) boxes[k++] = boxes[i];
    nbox = k;
    bgDirty = 1;
    ndest = 0;
    memset(destBlock, 0, sizeof(destBlock));
    memset(chunk, 0, sizeof(chunk));
    memset(puddle, 0, sizeof(puddle));
    chunkNext = 0;
    buildNav();
    if (netOn) return;
    destPlace();
}

static void updateDest(float dt)
{
    int i;
    for (i = 0; i < ndest; i++) {
        Dest *d = &dest[i];
        d->t += dt;
        d->wobT += dt;
        if (d->hitT > 0) d->hitT -= dt;
        if (d->wob > 0) { d->wob -= dt * 6.0f; if (d->wob < 0) d->wob = 0; }
    }
    for (i = 0; i < MAX_DEST; i++) if (puddle[i].on) puddle[i].t += dt;
    updateChunks(dt);
}
