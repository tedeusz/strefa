/* kolizje.h - mapa, teren i kolizje; wspolne dla gry (strefa.c) i serwera (serwer/serwer.c), zeby oba liczyly tak samo.
 * Wymaga wczesniej: V3, Box, v3/sub/norm, MW, MH, CELL, WALL_H, curMap, mapSet, boxes, nbox, lvlTop. */
/* ---------------------------------------------------------------- mapa i kolizje */
static char cellAt(int cx, int cz)
{
    if (cx < 0 || cz < 0 || cx >= MW || cz >= MH) return '#';
    return mapSet[curMap].row[cz][cx];
}
static unsigned char destBlock[MWMAX * MHMAX];       /* pole zajete przez zniszczalny przedmiot (niszcz.h): nie do przejscia, dopoki stoi */
static int walkable(int cx, int cz)
{
    char c = cellAt(cx, cz);
    if (cx >= 0 && cz >= 0 && cx < MW && cz < MH && destBlock[cz * MW + cx]) return 0;
    return c == '.' || c == ',' || c == 'T' || c == 'J';
}
/* przedmioty: litery A-I, K-S, U-Z (J i T to spawny), mala litera = obrocony; 24 rodzaje na mape */
static int propSlot(char c) { int u = c & ~32; return u < 'A' || u > 'Z' || u == 'J' || u == 'T' ? -1 : u < 'J' ? u - 'A' : u < 'T' ? u - 'A' - 1 : u - 'A' - 2; }
static int isProp(char c) { return (c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z') && propSlot(c) >= 0; }
#include "poziomy.h"
/* wymiary pola zajmowanego przez przedmiot (metry); mala litera = obrocony */
static void slotSize(const Slot *s, char c, float *w, float *d)
{
    int turned = c >= 'a';
    *w = (turned ? s->d : s->w) * CELL;
    *d = (turned ? s->w : s->d) * CELL;
}

/* pelne dekoracje (flaga 1): bryly kolizji i zablokowane pola nawigacji; wysoko (od 2 m nad gruntem pola) liczy sie pietro */
static void decoPrep(int addBoxes)
{
    const MapDef *m = &mapSet[curMap];
    int n, i, x, z;
    const Deco *dk = mapDeco(m, &n);
    memset(decoBlk, 0, sizeof(decoBlk));
    for (i = 0; i < n; i++) {
        const Deco *e = &dk[i];
        float x0, x1, z0, z1;
        if (e->k == 'N') {                              /* pole tylko dla gracza: boty nie planuja tedy drogi (np. furtka tuz obok szerokiej bramy) */
            x = (int)(e->x / CELL); z = (int)(e->z / CELL);
            if (x >= 0 && z >= 0 && x < MW && z < MH) decoBlk[z * MW + x] = 1;
            continue;
        }
        if (!(e->f & 1) || e->k != 'B') continue;
        x0 = e->x - e->w / 2; x1 = e->x + e->w / 2; z0 = e->z - e->d / 2; z1 = e->z + e->d / 2;
        if (addBoxes && nbox < MAX_BOX) {
            Box *b = &boxes[nbox++];
            b->mn = v3(x0, e->y, z0); b->mx = v3(x1, e->y + e->h, z1); b->tex = 1;
        }
        for (z = (int)(z0 / CELL); z <= (int)(z1 / CELL); z++)
            for (x = (int)(x0 / CELL); x <= (int)(x1 / CELL); x++) {
                float ox = fminf(x1, (x + 1) * CELL) - fmaxf(x0, x * CELL), oz = fminf(z1, (z + 1) * CELL) - fmaxf(z0, z * CELL);
                if (x < 0 || z < 0 || x >= MW || z >= MH || ox < 0.25f * CELL || oz < 0.25f * CELL) continue;
                decoBlk[z * MW + x + (m->lvl && deckAt(x, z) > 0 && e->y >= deckAt(x, z) - 0.1f ? NC : 0)] = 1;
            }
    }
}

static int bgDirty = 1;                                     /* siatka bryl kolizji do przebudowy (nizej, przy overlaps) */

/* plot panelowy rysowany dekoracja 'F' (Rezydencja): kolizja cienka, dokladnie na linii paneli. Pola plotu na skosnej granicy to schodki,
 * ktore wystawaly do ogrodu do ok. 0,8 m i niewidzialnie spychaly idacego wzdluz plotu; nawigacja botow nadal omija te pola. */
static float fenceSegDist(const Deco *e, float px, float pz)
{
    float L2 = e->w * e->w + e->d * e->d, t, ax = e->x - e->w / 2, az = e->z - e->d / 2;
    if (L2 < 1e-6f) return 1e9f;
    t = ((px - ax) * e->w + (pz - az) * e->d) / L2;
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return hypotf(px - ax - t * e->w, pz - az - t * e->d);
}
static int fenceCovered(int x, int z)
{
    int n, i;
    const Deco *dk = mapDeco(&mapSet[curMap], &n);
    float px = (x + 0.5f) * CELL, pz = (z + 0.5f) * CELL;
    for (i = 0; i < n; i++)
        if (dk[i].k == 'F' && fenceSegDist(&dk[i], px, pz) < 1.1f * CELL) return 1;
    return 0;
}
static void fenceBoxes(void)
{
    int n, i;
    const Deco *dk = mapDeco(&mapSet[curMap], &n);
    for (i = 0; i < n; i++) {
        const Deco *e = &dk[i];
        float L, ux, uz, t, top, hx, hz;
        const float SEG = 0.2f, TH = 0.1f;
        if (e->k != 'F') continue;
        L = sqrtf(e->w * e->w + e->d * e->d);
        if (L < 0.02f) continue;
        ux = e->w / L; uz = e->d / L;
        top = e->y + 0.25f + e->h + 0.08f;
        if (top < PROPDEF[PR_FENCE].h) top = PROPDEF[PR_FENCE].h;
        hx = fabsf(ux) * SEG / 2 + fabsf(uz) * TH / 2; hz = fabsf(uz) * SEG / 2 + fabsf(ux) * TH / 2;
        for (t = -L / 2 + SEG / 2; t < L / 2 - SEG / 2 + SEG * 0.75f && nbox < MAX_BOX; t += SEG * 0.75f) {       /* bryly koncza sie dokladnie na koncu panelu (nie zwezaja furtki) */
            float tt = t > L / 2 - SEG / 2 ? L / 2 - SEG / 2 : t, cx = e->x + ux * tt, cz = e->z + uz * tt;
            Box *b = &boxes[nbox++];
            b->mn = v3(cx - hx, 0, cz - hz); b->mx = v3(cx + hx, top, cz + hz); b->tex = 1;
        }
    }
}

static void buildMap(void)
{
    const MapDef *m = &mapSet[curMap];
    int x, z;
    nbox = 0;
    bgDirty = 1;
    memset(destBlock, 0, sizeof(destBlock));
    decoPrep(0);
    buildNav();
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            char c = cellAt(x, z);
            Box *b;
            if (c == '#') {
                float h = m->wallH * MSC;
                if (m->lvl) {                      /* mur siega nad najwyzsza podloge obok */
                    float base = 0;
                    int i, j;
                    for (j = -1; j <= 1; j++)
                        for (i = -1; i <= 1; i++) {
                            int cx = x + i, cz = z + j;
                            float t;
                            if (cx < 0 || cz < 0 || cx >= MW || cz >= MH || cellAt(cx, cz) == '#') continue;
                            t = (m->lvl[cz * MW + cx].h + (m->lvl[cz * MW + cx].ramp ? m->lvl[cz * MW + cx].rise : 0)) * LU;
                            if (deckAt(cx, cz) > t) t = deckAt(cx, cz);
                            if (t > base) base = t;
                        }
                    h += base;
                }
                if ((x == 0 || z == 0 || x == MW - 1 || z == MH - 1) && h < 5.0f + lvlTop) h = 5.0f + lvlTop;   /* nie da sie wyskoczyc z mapy */
                b = &boxes[nbox++];
                b->mn = v3(x * CELL, 0, z * CELL);
                b->mx = v3((x + 1) * CELL, h, (z + 1) * CELL);
                b->tex = 0;
            } else if (isProp(c)) {
                const Slot *s = &m->slot[propSlot(c)];
                const PropDef *p = &PROPDEF[s->type];
                float w, d, inx = p->inset, inz = p->inset;
                if (s->type == PR_FENCE && fenceCovered(x, z)) continue;     /* bryly plotu dodaje fenceBoxes() */
                slotSize(s, c, &w, &d);
                if (MSC < 1.0f) { if (inx > w * 0.3f) inx = w * 0.3f; if (inz > d * 0.3f) inz = d * 0.3f; }   /* mapa realna: pola 0,72 m - wciecie nie moze odwrocic pudelka (sosna) */
                b = &boxes[nbox++];
                float base = groundAt(x, z, (x + 0.5f) * CELL, (z + 0.5f) * CELL);
                b->mn = v3(x * CELL + inx, base, z * CELL + inz);
                b->mx = v3(x * CELL + w - inx, base + p->h, z * CELL + d - inz);
                b->tex = 1;
            }
        }
    fenceBoxes();
    decoPrep(1);
}

/* wysokosc sufitu na zamknietych mapach (na otwartych nic nie ogranicza) */
static float ceilingY(void) { return mapSet[curMap].flags & MF_CEILING ? mapSet[curMap].wallH * MSC + lvlTop : 1e9f; }

/* sufit rzutow: przedmioty i granaty nie wylatuja ponad sciany (jak niebo z blokada w CS), takze na mapach otwartych; gracza i pociskow nie dotyczy */
static float lobCeilY(void)
{
    const MapDef *m = &mapSet[curMap];
    return m->wallH * MSC + lvlTop + (m->flags & MF_CEILING ? 0.0f : 9.0f);     /* na zewnatrz wysoko, zeby wygladalo jak niebo; ucieczke ponad mur blokuje przedluzenie scian (solidAt) */
}

/* siatka bryl kolizji: stale bryly (mury, dekoracje, nadproza) w polach planszy, ruchome (skrzydla drzwi tex >= 100, cele
 * do rozbicia tex 2) i bardzo duze sprawdzane zawsze. Budowana od nowa, gdy zmieni sie liczba bryl albo ktos ja uniewazni. */
#define BG_REFS 65536
static int bgStart[MWMAX * MHMAX + 1], bgRef[BG_REFS], bgDynList[MAX_BOX], bgDyn, bgN = -1, bgMap = -1;
static int bgCell(float v, int n) { int c = (int)floorf(v / CELL); return c < 0 ? 0 : c >= n ? n - 1 : c; }
static void boxGridBuild(void)
{
    static int cnt[MWMAX * MHMAX];
    static unsigned char big[MAX_BOX];
    int i, x, z, pass, used = 0;
    memset(cnt, 0, sizeof(cnt));
    bgDyn = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass) {
            int c, sum = 0;
            for (c = 0; c < MW * MH; c++) { bgStart[c] = sum; sum += cnt[c]; cnt[c] = 0; }
            bgStart[MW * MH] = sum;
        }
        for (i = 0; i < nbox; i++) {
            const Box *b = &boxes[i];
            int x0, x1, z0, z1;
            if (b->tex == 2 || b->tex >= 100) { if (pass) bgDynList[bgDyn++] = i; continue; }
            x0 = bgCell(b->mn.x, MW); x1 = bgCell(b->mx.x, MW); z0 = bgCell(b->mn.z, MH); z1 = bgCell(b->mx.z, MH);
            if (!pass) big[i] = (x1 - x0 + 1) * (z1 - z0 + 1) > 64 || used + (x1 - x0 + 1) * (z1 - z0 + 1) > BG_REFS;
            if (big[i]) { if (pass) bgDynList[bgDyn++] = i; continue; }      /* bardzo duze: zawsze sprawdzane */
            for (z = z0; z <= z1; z++) for (x = x0; x <= x1; x++) {
                if (pass) bgRef[bgStart[z * MW + x] + cnt[z * MW + x]] = i;
                cnt[z * MW + x]++;
            }
            if (!pass) used += (x1 - x0 + 1) * (z1 - z0 + 1);
        }
    }
    bgN = nbox; bgMap = curMap; bgDirty = 0;
}
static int boxHit(const Box *b, V3 p, float h)
{
    return p.x + RADIUS > b->mn.x && p.x - RADIUS < b->mx.x && p.z + RADIUS > b->mn.z && p.z - RADIUS < b->mx.z &&
           p.y + h > b->mn.y && p.y < b->mx.y - 0.00001f;
}

static int overlaps(V3 p, float h)
{
    int i;
    if (p.y + h > ceilingY() || terrainBlocks(p, h, RADIUS)) return 1;
    if (bgDirty || bgN != nbox || bgMap != curMap) boxGridBuild();
    {
        int x, z, x0 = bgCell(p.x - RADIUS, MW), x1 = bgCell(p.x + RADIUS, MW), z0 = bgCell(p.z - RADIUS, MH), z1 = bgCell(p.z + RADIUS, MH);
        for (z = z0; z <= z1; z++) for (x = x0; x <= x1; x++)
            for (i = bgStart[z * MW + x]; i < bgStart[z * MW + x + 1]; i++) if (boxHit(&boxes[bgRef[i]], p, h)) return 1;
        for (i = 0; i < bgDyn; i++) if (boxHit(&boxes[bgDynList[i]], p, h)) return 1;
        return 0;
    }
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

/* promien przez siatke bryl: najblizsze trafienie w bryle (shot: tylko mury i drzwi, jak tor pocisku) */
static int bgSeen[MAX_BOX], bgStamp;
static float rayBoxGrid(V3 o, V3 d, float best, int shot)
{
    float enter = 0, tx, tz, dtx, dtz;
    int i, x, z, sx = d.x > 0 ? 1 : -1, sz = d.z > 0 ? 1 : -1;
    if (bgDirty || bgN != nbox || bgMap != curMap) boxGridBuild();
    {
    float ex = o.x + d.x * best, ez = o.z + d.z * best, lx = fminf(o.x, ex), hx = fmaxf(o.x, ex), lz = fminf(o.z, ez), hz = fmaxf(o.z, ez);
    for (i = 0; i < bgDyn; i++) {
        const Box *b = &boxes[bgDynList[i]];
        float t;
        if (shot && b->tex != 0 && b->tex < 100) continue;
        if (b->mx.x < lx || b->mn.x > hx || b->mx.z < lz || b->mn.z > hz) continue;      /* schowane skrzydla (-100) i bryly poza droga */
        t = rayBox(o, d, b->mn, b->mx);
        if (t >= 0 && t < best) best = t;
    }
    }
    x = (int)floorf(o.x / CELL); z = (int)floorf(o.z / CELL);
    if (x < 0 || x >= MW || z < 0 || z >= MH) {                  /* poza plansza: po staremu, wszystkie */
        for (i = 0; i < nbox; i++) {
            float t;
            if (shot && boxes[i].tex != 0 && boxes[i].tex < 100) continue;
            t = rayBox(o, d, boxes[i].mn, boxes[i].mx);
            if (t >= 0 && t < best) best = t;
        }
        return best;
    }
    if (++bgStamp == 0x7fffffff) { memset(bgSeen, 0, sizeof(bgSeen)); bgStamp = 1; }
    dtx = fabsf(d.x) < 1e-8f ? 1e30f : CELL / fabsf(d.x);
    dtz = fabsf(d.z) < 1e-8f ? 1e30f : CELL / fabsf(d.z);
    tx = fabsf(d.x) < 1e-8f ? 1e30f : ((x + (d.x > 0)) * CELL - o.x) / d.x;
    tz = fabsf(d.z) < 1e-8f ? 1e30f : ((z + (d.z > 0)) * CELL - o.z) / d.z;
    while (x >= 0 && x < MW && z >= 0 && z < MH && enter < best) {
        int c = z * MW + x;
        for (i = bgStart[c]; i < bgStart[c + 1]; i++) {
            int k = bgRef[i];
            const Box *b = &boxes[k];
            float t;
            if (bgSeen[k] == bgStamp) continue;
            bgSeen[k] = bgStamp;
            if (shot && b->tex != 0 && b->tex < 100) continue;
            t = rayBox(o, d, b->mn, b->mx);
            if (t >= 0 && t < best) best = t;
        }
        if (tx < tz) { enter = tx; tx += dtx; x += sx; }
        else { enter = tz; tz += dtz; z += sz; }
    }
    return best;
}

static float rayWorld(V3 o, V3 d, float maxd)
{
    float best = rayBoxGrid(o, d, maxd, 0);
    if (d.y < -1e-6f) {
        float t = -o.y / d.y;
        if (t >= 0 && t < best) best = t;
    }
    return rayTerrain(o, d, best, NULL);
}

