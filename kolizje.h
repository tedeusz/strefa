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
        if (!(e->f & 1) || e->k != 'B') continue;
        x0 = e->x - e->w / 2; x1 = e->x + e->w / 2; z0 = e->z - e->d / 2; z1 = e->z + e->d / 2;
        if (addBoxes && nbox < MAX_BOX) {
            Box *b = &boxes[nbox++];
            b->mn = v3(x0, e->y, z0); b->mx = v3(x1, e->y + e->h, z1); b->tex = 1;
        }
        for (z = (int)(z0 / CELL); z <= (int)(z1 / CELL); z++)
            for (x = (int)(x0 / CELL); x <= (int)(x1 / CELL); x++) {
                float ox = fminf(x1, (x + 1) * CELL) - fmaxf(x0, x * CELL), oz = fminf(z1, (z + 1) * CELL) - fmaxf(z0, z * CELL);
                if (x < 0 || z < 0 || x >= MW || z >= MH || ox < 0.5f || oz < 0.5f) continue;
                decoBlk[z * MW + x + (m->lvl && deckAt(x, z) > 0 && e->y >= deckAt(x, z) - 0.1f ? NC : 0)] = 1;
            }
    }
}

static void buildMap(void)
{
    const MapDef *m = &mapSet[curMap];
    int x, z;
    nbox = 0;
    memset(destBlock, 0, sizeof(destBlock));
    decoPrep(0);
    buildNav();
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            char c = cellAt(x, z);
            Box *b;
            if (c == '#') {
                float h = m->wallH;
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
                slotSize(s, c, &w, &d);
                b = &boxes[nbox++];
                float base = groundAt(x, z, (x + 0.5f) * CELL, (z + 0.5f) * CELL);
                b->mn = v3(x * CELL + inx, base, z * CELL + inz);
                b->mx = v3(x * CELL + w - inx, base + p->h, z * CELL + d - inz);
                b->tex = 1;
            }
        }
    decoPrep(1);
}

/* wysokosc sufitu na zamknietych mapach (na otwartych nic nie ogranicza) */
static float ceilingY(void) { return mapSet[curMap].flags & MF_CEILING ? mapSet[curMap].wallH + lvlTop : 1e9f; }

/* sufit rzutow: przedmioty i granaty nie wylatuja ponad sciany (jak niebo z blokada w CS), takze na mapach otwartych; gracza i pociskow nie dotyczy */
static float lobCeilY(void)
{
    const MapDef *m = &mapSet[curMap];
    return m->wallH + lvlTop + (m->flags & MF_CEILING ? 0.0f : 9.0f);     /* na zewnatrz wysoko, zeby wygladalo jak niebo; ucieczke ponad mur blokuje przedluzenie scian (solidAt) */
}

static int overlaps(V3 p, float h)
{
    int i;
    if (p.y + h > ceilingY() || terrainBlocks(p, h, RADIUS)) return 1;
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
    float best = maxd, ex = o.x + d.x * maxd, ey = o.y + d.y * maxd, ez = o.z + d.z * maxd;
    float lx = fminf(o.x, ex), hx = fmaxf(o.x, ex), ly = fminf(o.y, ey), hy = fmaxf(o.y, ey), lz = fminf(o.z, ez), hz = fmaxf(o.z, ez);
    for (i = 0; i < nbox; i++) {                                 /* najpierw tanie odrzucenie: pudelko poza obwiednia odcinka */
        const Box *bx = &boxes[i];
        float t;
        if (bx->mx.x < lx || bx->mn.x > hx || bx->mx.z < lz || bx->mn.z > hz || bx->mx.y < ly || bx->mn.y > hy) continue;
        t = rayBox(o, d, bx->mn, bx->mx);
        if (t >= 0 && t < best) best = t;
    }
    if (d.y < -1e-6f) {
        float t = -o.y / d.y;
        if (t >= 0 && t < best) best = t;
    }
    return rayTerrain(o, d, best, NULL);
}

