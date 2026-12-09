/* poziomy.h - mapy z wysokosciami (tryb klasyczny): podwyzszenia, rampy i pomosty nad innym poziomem.
 * Wlaczany w strefa.c po cellAt/walkable. Mapy plaskie (lvl == NULL) dzialaja jak dawniej.
 *
 * Kazde pole ma grunt (pelny blok od ziemi do h, ewentualnie ze skosem) i moze miec pomost: plyte na
 * wysokosci deck, pod ktora i po ktorej da sie chodzic. Wezel sciezki to (pole, poziom): 0 grunt, 1 pomost. */

static float LU = 0.25f;             /* jednostka wysokosci w danych mapy (m; w mapie realnej 0,25 * MSC) */
#define DECK_T 0.25f                 /* grubosc pomostu */
#define STEP_UP 0.55f                /* na tyle wchodzi sie bez skoku (schody, rampa) */
#define NC (MW * MH)
#define NNODE (2 * NC)
#define NNODEMAX (2 * MWMAX * MHMAX)

static short navLink[NNODEMAX][4];      /* sasiad w strone +x, -x, +z, -z albo -1 */
static unsigned char navFree[NNODEMAX];
static unsigned char decoBlk[NNODEMAX];     /* pole zajete pelna dekoracja (np. lozko na pietrze): [k * NC + pole] */
static float lvlTop;                 /* najwyzsza powierzchnia na mapie */

static const Lvl *lvlNow(void) { return mapSet[curMap].lvl; }

/* wysokosc gruntu w polu (cx,cz) w punkcie (x,z) */
static float groundAt(int cx, int cz, float x, float z)
{
    const Lvl *l = lvlNow();
    float h, t;
    if (!l || cx < 0 || cz < 0 || cx >= MW || cz >= MH) return 0;
    l += cz * MW + cx;
    h = l->h * LU;
    if (l->ramp) {
        t = l->ramp <= 2 ? (x - cx * CELL) / CELL : (z - cz * CELL) / CELL;
        t = t < 0 ? 0 : t > 1 ? 1 : t;
        if (!(l->ramp & 1)) t = 1 - t;               /* 1 +x, 2 -x, 3 +z, 4 -z */
        h += t * l->rise * LU;
    }
    return h;
}

static float deckAt(int cx, int cz)
{
    const Lvl *l = lvlNow();
    if (!l || cx < 0 || cz < 0 || cx >= MW || cz >= MH || !l[cz * MW + cx].deck) return -1;
    return l[cz * MW + cx].deck * LU;
}

/* najwyzsza powierzchnia terenu pod stopami o polowie boku r, nie wyzej niz maxY */
static float terrainSupport(V3 p, float r, float maxY)
{
    float best = 0, h;
    int i;
    if (!lvlNow()) return 0;
    if (r > 0.002f) r -= 0.001f;
    for (i = 0; i < 5; i++) {
        float x = p.x + (i == 4 ? 0 : i & 1 ? r : -r), z = p.z + (i == 4 ? 0 : i & 2 ? r : -r);
        int cx = (int)floorf(x / CELL), cz = (int)floorf(z / CELL);
        h = groundAt(cx, cz, x, z);
        if (h <= maxY && h > best) best = h;
        h = deckAt(cx, cz);
        if (h > 0 && h <= maxY && h > best) best = h;
    }
    return best;
}

/* czy postac wysoka na height wchodzi w teren */
static int terrainBlocks(V3 p, float height, float r)
{
    int i;
    if (!lvlNow()) return 0;
    r -= 0.001f;
    for (i = 0; i < 4; i++) {
        float x = p.x + (i & 1 ? r : -r), z = p.z + (i & 2 ? r : -r), d;
        int cx = (int)floorf(x / CELL), cz = (int)floorf(z / CELL);
        if (groundAt(cx, cz, x, z) > p.y + 0.001f) return 1;
        d = deckAt(cx, cz);
        if (d > 0 && p.y < d - 0.001f && p.y + height > d - DECK_T) return 1;
    }
    return 0;
}

/* na czym wyladuje rzecz puszczona w punkcie p (teren albo wierzch przeszkody pod nim) */
static float pointFloor(V3 p)
{
    float best, top;
    int i;
    if (!lvlNow()) return 0;
    best = terrainSupport(p, 0.0f, p.y + 0.15f);
    for (i = 0; i < nbox; i++) {
        const Box *b = &boxes[i];
        top = b->mx.y;
        if (b->tex && p.x > b->mn.x && p.x < b->mx.x && p.z > b->mn.z && p.z < b->mx.z && top <= p.y + 0.15f && top > best) best = top;
    }
    return best;
}

/* czy punkt tkwi w gruncie albo w plycie pomostu */
static int terrainPoint(V3 p)
{
    int cx, cz;
    float d;
    if (!lvlNow()) return 0;
    cx = (int)floorf(p.x / CELL); cz = (int)floorf(p.z / CELL);
    if (p.y < groundAt(cx, cz, p.x, p.z) - 0.001f) return 1;
    d = deckAt(cx, cz);
    return d > 0 && p.y < d - 0.001f && p.y > d - DECK_T - 0.05f;
}

/* promien kontra jeden klocek gruntu ze skosem: przyciecie odcinka szescioma plaszczyznami */
static int clipHalf(float a, float b, float *t0, float *t1)       /* zostaje a*t + b <= 0 */
{
    if (fabsf(a) < 1e-8f) return b <= 0;
    if (a > 0) { if (-b / a < *t1) *t1 = -b / a; }
    else if (-b / a > *t0) *t0 = -b / a;
    return *t0 <= *t1;
}

static float rayRamp(V3 o, V3 d, float maxd, int cx, int cz, V3 *n)
{
    const Lvl *l = &lvlNow()[cz * MW + cx];
    float x0 = cx * CELL, z0 = cz * CELL, h0 = l->h * LU, k = l->rise * LU / CELL;
    float a[6], b[6], t0 = 0, t1 = maxd, before;
    V3 nn[6] = { { -1, 0, 0 }, { 1, 0, 0 }, { 0, 0, -1 }, { 0, 0, 1 }, { 0, -1, 0 }, { 0, 1, 0 } }, hit = { 0, 1, 0 };
    int i;
    a[0] = -d.x; b[0] = x0 - o.x;
    a[1] = d.x;  b[1] = o.x - x0 - CELL;
    a[2] = -d.z; b[2] = z0 - o.z;
    a[3] = d.z;  b[3] = o.z - z0 - CELL;
    a[4] = -d.y; b[4] = -o.y;
    switch (l->ramp) {                                /* y <= h0 + k * (odleglosc od niskiej krawedzi) */
    case 1: a[5] = d.y - k * d.x; b[5] = o.y - h0 - k * (o.x - x0); nn[5].x = -k; break;
    case 2: a[5] = d.y + k * d.x; b[5] = o.y - h0 - k * (x0 + CELL - o.x); nn[5].x = k; break;
    case 3: a[5] = d.y - k * d.z; b[5] = o.y - h0 - k * (o.z - z0); nn[5].z = -k; break;
    default: a[5] = d.y + k * d.z; b[5] = o.y - h0 - k * (z0 + CELL - o.z); nn[5].z = k; break;
    }
    for (i = 0; i < 6; i++) {
        before = t0;
        if (!clipHalf(a[i], b[i], &t0, &t1)) return maxd;
        if (t0 > before) hit = nn[i];
    }
    if (t0 >= maxd) return maxd;
    if (n) { float s = 1.0f / sqrtf(hit.x * hit.x + hit.y * hit.y + hit.z * hit.z); n->x = hit.x * s; n->y = hit.y * s; n->z = hit.z * s; }
    return t0;
}

static float rayAabb(V3 o, V3 d, float maxd, V3 mn, V3 mx, V3 *n)
{
    float oo[3] = { o.x, o.y, o.z }, dd[3] = { d.x, d.y, d.z }, lo[3] = { mn.x, mn.y, mn.z }, hi[3] = { mx.x, mx.y, mx.z };
    float t0 = 0, t1 = maxd;
    int i, axis = 1;
    for (i = 0; i < 3; i++) {
        float u, w;
        if (fabsf(dd[i]) < 1e-8f) { if (oo[i] < lo[i] || oo[i] > hi[i]) return maxd; continue; }
        u = (lo[i] - oo[i]) / dd[i]; w = (hi[i] - oo[i]) / dd[i];
        if (u > w) { float t = u; u = w; w = t; }
        if (u > t0) { t0 = u; axis = i; }
        if (w < t1) t1 = w;
        if (t0 > t1) return maxd;
    }
    if (n) {
        n->x = axis == 0 ? (dd[0] > 0 ? -1.0f : 1.0f) : 0;
        n->y = axis == 1 ? (dd[1] > 0 ? -1.0f : 1.0f) : 0;
        n->z = axis == 2 ? (dd[2] > 0 ? -1.0f : 1.0f) : 0;
    }
    return t0;
}

/* najblizsze trafienie w teren na odcinku do maxd (idzie po polach wzdluz promienia) */
static float rayTerrain(V3 o, V3 d, float maxd, V3 *n)
{
    const Lvl *l = lvlNow();
    float best = maxd, enter = 0, tx, tz, dtx, dtz;
    int x, z, sx = d.x > 0 ? 1 : -1, sz = d.z > 0 ? 1 : -1;
    if (!l) return maxd;
    x = (int)floorf(o.x / CELL);
    z = (int)floorf(o.z / CELL);
    dtx = fabsf(d.x) < 1e-8f ? 1e30f : CELL / fabsf(d.x);
    dtz = fabsf(d.z) < 1e-8f ? 1e30f : CELL / fabsf(d.z);
    tx = fabsf(d.x) < 1e-8f ? 1e30f : ((x + (d.x > 0)) * CELL - o.x) / d.x;
    tz = fabsf(d.z) < 1e-8f ? 1e30f : ((z + (d.z > 0)) * CELL - o.z) / d.z;
    while (enter < best) {
        if (x >= 0 && x < MW && z >= 0 && z < MH) {
            const Lvl *c = &l[z * MW + x];
            V3 nn;
            float t;
            if (c->ramp) {
                t = rayRamp(o, d, best, x, z, &nn);
                if (t < best) { best = t; if (n) *n = nn; }
            } else if (c->h) {
                V3 mn = { x * CELL, 0, z * CELL }, mx = { (x + 1) * CELL, c->h * LU, (z + 1) * CELL };
                t = rayAabb(o, d, best, mn, mx, &nn);
                if (t < best) { best = t; if (n) *n = nn; }
            }
            if (c->deck) {
                V3 mn = { x * CELL, c->deck * LU - DECK_T, z * CELL }, mx = { (x + 1) * CELL, c->deck * LU, (z + 1) * CELL };
                t = rayAabb(o, d, best, mn, mx, &nn);
                if (t < best) { best = t; if (n) *n = nn; }
            }
        } else if ((x < 0 && sx < 0) || (x >= MW && sx > 0) || (z < 0 && sz < 0) || (z >= MH && sz > 0)) break;
        if (tx >= 1e30f && tz >= 1e30f) break;
        if (tx < tz) { enter = tx; tx += dtx; x += sx; }
        else { enter = tz; tz += dtz; z += sz; }
    }
    return best;
}

/* ---------------------------------------------------------------- wezly sciezek */
static int nodeLayer(int n) { return n >= NC; }

static V3 nodePos(int n)
{
    int c = n % NC;
    V3 p = { (c % MW + 0.5f) * CELL, 0, (c / MW + 0.5f) * CELL };
    if (lvlNow()) p.y = nodeLayer(n) ? deckAt(c % MW, c / MW) : groundAt(c % MW, c / MW, p.x, p.z);
    if (p.y < 0) p.y = 0;
    return p;
}

static int nodeAt(V3 p)
{
    int cx = (int)(p.x / CELL), cz = (int)(p.z / CELL), c;
    float d;
    cx = cx < 0 ? 0 : cx >= MW ? MW - 1 : cx;
    cz = cz < 0 ? 0 : cz >= MH ? MH - 1 : cz;
    /* stoi na krawedzi uskoku: srodek jest juz nad dolem, ale nogi wciaz na gorze - licz pole, ktore go trzyma */
    if (lvlNow() && deckAt(cx, cz) < 0 && p.y - groundAt(cx, cz, p.x, p.z) > STEP_UP) {
        for (c = 0; c < 4; c++) {
            float x = p.x + (c & 1 ? RADIUS : -RADIUS), z = p.z + (c & 2 ? RADIUS : -RADIUS);
            int ox = (int)floorf(x / CELL), oz = (int)floorf(z / CELL);
            if (walkable(ox, oz) && fabsf(groundAt(ox, oz, x, z) - p.y) <= STEP_UP) { cx = ox; cz = oz; break; }
        }
    }
    c = cz * MW + cx;
    d = deckAt(cx, cz);
    if (d > 0 && (p.y > d - 0.6f || (!navFree[c] && navFree[c + NC]))) return c + NC;
    return c;
}

/* wysokosc przy srodku krawedzi pola (dir 0 +x, 1 -x, 2 +z, 3 -z) */
static float edgeHeight(int n, int dir)
{
    int c = n % NC, cx = c % MW, cz = c / MW;
    float x = (cx + (dir == 0 ? 1.0f : dir == 1 ? 0.0f : 0.5f)) * CELL, z = (cz + (dir == 2 ? 1.0f : dir == 3 ? 0.0f : 0.5f)) * CELL;
    return nodeLayer(n) ? deckAt(cx, cz) : groundAt(cx, cz, x, z);
}

/* wolnosc jednego pola (obie warstwy) i lacza jednego wezla */
static void navFreeCell(const Lvl *l, int n)
{
    int free_ = walkable(n % MW, n / MW);
    float under = 0;
    if (l) under = l[n].h * LU + (l[n].ramp ? l[n].rise * LU : 0);
    navFree[n] = (unsigned char)(free_ && !decoBlk[n] && !(l && l[n].deck && l[n].deck * LU - DECK_T - under < 1.8f));
    {                                                       /* pietro: przedmiot stojacy na parterze nie przeszkadza (stoi pod pomostem) */
        char c = cellAt(n % MW, n / MW);
        int up = free_ || (c == '+' || isProp(c));
        navFree[n + NC] = (unsigned char)(up && !decoBlk[n + NC] && l && l[n].deck);
    }
}
/* wezel startowy pola spawnu: jesli pod pomostem nie ma miejsca na stanie (poddasze bez parteru), start jest na pomoscie */
static int spawnNode(int c)
{
    if (navFree[c + NC] && cellAt(c % MW, c / MW) == 'J' && mapSet[curMap].base && !wcscmp(mapSet[curMap].base, L"Dom")) return c + NC;  /* jasni na poddaszu */
    return !navFree[c] && navFree[c + NC] ? c + NC : c;
}
static void navLinkNode(const Lvl *l, int n)
{
    static const int DX[4] = { 1, -1, 0, 0 }, DZ[4] = { 0, 0, 1, -1 };
    int dir, k;
    for (dir = 0; dir < 4; dir++) {
        int x = n % NC % MW + DX[dir], z = n % NC / MW + DZ[dir];
        navLink[n][dir] = -1;
        if (x < 0 || z < 0 || x >= MW || z >= MH) continue;
        if (nodeLayer(n) && !navFree[n]) continue;
        for (k = 0; k < 2; k++) {
            int m = z * MW + x + k * NC;
            if (!navFree[m]) continue;
            if (l && fabsf(edgeHeight(n, dir) - edgeHeight(m, dir ^ 1)) > 0.3f) continue;
            navLink[n][dir] = (short)m;
            break;
        }
    }
}
static void navLadders(void)
{
    static const int DX[4] = { 1, -1, 0, 0 }, DZ[4] = { 0, 0, 1, -1 };
    const MapDef *md = &mapSet[curMap];
    int k;
    for (k = 0; k < md->nlad; k++) {
        const LadDef *d = &md->lad[k];
        int lo = d->z * MW + d->x, up = (d->z + DZ[d->dir]) * MW + d->x + DX[d->dir];
        if (!navFree[lo] || !navFree[up]) continue;
        navLink[lo][d->dir] = (short)up;
        navLink[up][d->dir ^ 1] = (short)lo;
    }
}
/* po zmianie jednego pola (zniszczalny przedmiot staje albo znika): odswiez tylko je i sasiadow */
static void buildNavAt(int c)
{
    static const int DX[4] = { 1, -1, 0, 0 }, DZ[4] = { 0, 0, 1, -1 };
    const Lvl *l = lvlNow();
    int i, k;
    navFreeCell(l, c);
    for (k = 0; k < 2; k++) {
        navLinkNode(l, c + k * NC);
        for (i = 0; i < 4; i++) {
            int x = c % MW + DX[i], z = c / MW + DZ[i];
            if (x < 0 || z < 0 || x >= MW || z >= MH) continue;
            navLinkNode(l, z * MW + x + k * NC);
        }
    }
    navLadders();
}

static void buildNav(void)
{
    const Lvl *l = lvlNow();
    int n;
    lvlTop = 0;
    for (n = 0; n < NC; n++) {
        if (l) {
            float under = l[n].h * LU + (l[n].ramp ? l[n].rise * LU : 0);
            if (under > lvlTop) lvlTop = under;
            if (l[n].deck * LU > lvlTop) lvlTop = l[n].deck * LU;
        }
        navFreeCell(l, n);
    }
    for (n = 0; n < NNODE; n++) navLinkNode(l, n);
    navLadders();
}
