/* rany.h - rany dokladnie w miejscu trafienia.
 * Rana pamieta czesc ciala i polozenie na jej powierzchni, wiec porusza sie razem z noga czy reka.
 * Promien strzalu liczony jest w ukladzie stojacej postaci (przed skalowaniem sylwetki), a rane
 * dostaje ten punkt widocznego ciala, w ktory promien rzeczywiscie wchodzi. Wlaczany w postacie.h. */

#define MAX_WOUNDS 28
enum { WP_HEAD, WP_TORSO, WP_BELLY, WP_SKIRT, WP_THIGH_R, WP_THIGH_L, WP_SHIN_R, WP_SHIN_L, WP_UPARM_R, WP_UPARM_L, WP_FORE_R, WP_FORE_L, WP_COUNT };
enum { WK_BULLET, WK_CUT, WK_BLUNT, WK_SHRAPNEL };

/* glowa i brzuch: (u,v,t) = kierunek od srodka; tulow: u = w poziomie, v = wysokosc; konczyny i sutanna: u = 0..1 wzdluz, v = kat */
typedef struct { unsigned char part, face, kind, exit; float u, v, t, r; } Wound;
static Wound wounds[MAX_BOTS + 1][MAX_WOUNDS];
static int nWounds[MAX_BOTS + 1];
static int woundOf = -1;                      /* czyje rany rysowac na biezacej postaci (-1: zadne) */

static void woundsReset(void) { memset(nWounds, 0, sizeof(nWounds)); }

static void woundKeep(int id, const Wound *w)
{
    int i, k = 0;
    if (nWounds[id] < MAX_WOUNDS) { wounds[id][nWounds[id]++] = *w; return; }
    for (i = 1; i < MAX_WOUNDS; i++) if (wounds[id][i].r < wounds[id][k].r) k = i;     /* zostaja wieksze */
    if (w->r >= wounds[id][k].r) wounds[id][k] = *w;
}

static int woundLimbPart(int part) { return part == WP_SKIRT || part >= WP_THIGH_R; }

/* konczyna w zwyklej postawie (jak w drawCharacter z bronia przed soba) */
static void woundSegment(const CharDef *c, int part, float walk, V3 *a, V3 *b, float *r0, float *r1)
{
    float s = part == WP_THIGH_L || part == WP_SHIN_L || part == WP_UPARM_L || part == WP_FORE_L ? -1.0f : 1.0f;
    float f = sinf(walk) * 0.24f * s;
    V3 el = s > 0 ? v3(0.30f, 1.10f, -0.05f) : v3(-0.17f, 1.12f, -0.28f);
    *a = *b = v3(0, 0, 0); *r0 = *r1 = 0.1f;
    switch (part) {
    case WP_SKIRT:
        *a = v3(0, 0.88f, 0); *b = v3(0, 0.06f, 0);
        *r0 = 0.205f; *r1 = c->torso == T_QUEEN || c->torso == T_KING ? 0.37f : 0.29f;
        break;
    case WP_THIGH_R: case WP_THIGH_L:
        *a = v3(s * 0.12f, 0.86f, 0); *b = v3(s * 0.135f, 0.46f, f * 0.45f); *r0 = 0.105f; *r1 = 0.080f;
        break;
    case WP_SHIN_R: case WP_SHIN_L:
        *a = v3(s * 0.135f, 0.46f, f * 0.45f); *b = v3(s * 0.14f, 0.09f, f); *r0 = 0.080f; *r1 = 0.062f;
        break;
    case WP_UPARM_R: case WP_UPARM_L:
        *a = v3(s * 0.285f, 1.36f, 0); *b = el; *r0 = 0.075f; *r1 = 0.062f;
        break;
    case WP_FORE_R: case WP_FORE_L:
        *a = el; *b = s > 0 ? v3(0.16f, 1.17f, -0.26f) : v3(0.12f, 1.19f, -0.55f); *r0 = 0.062f; *r1 = 0.046f;
        break;
    }
}

static float torsoHalf(float y) { return 0.215f + (0.275f - 0.215f) * clampf((y - 0.84f) / 0.59f, 0, 1); }

/* punkt powierzchni przesuniety od rany o du (w bok) i dv (w gore), odsuniety o lift; *n = normalna */
static V3 woundSurf(const CharDef *c, const Wound *w, V3 a, V3 b, float r0, float r1, float du, float dv, float lift, V3 *n)
{
    if (woundLimbPart(w->part)) {                           /* owija sie wokol konczyny */
        V3 axis = norm(sub(b, a)), f = v3(0, 0, -1), side;
        float l = len(sub(b, a)), t = clampf(w->u - dv / (l > 0.01f ? l : 0.01f), 0, 1), r = r0 + (r1 - r0) * t, phi = w->v + du / r;
        f = norm(sub(f, mul(axis, f.x * axis.x + f.y * axis.y + f.z * axis.z)));
        side = v3(axis.y * f.z - axis.z * f.y, axis.z * f.x - axis.x * f.z, axis.x * f.y - axis.y * f.x);
        *n = add(mul(f, cosf(phi)), mul(side, sinf(phi)));
        return add(add(a, mul(sub(b, a), t)), mul(*n, r + lift));
    }
    if (w->part == WP_TORSO) {
        float zf = -0.145f, zb = c->torso == T_KING ? 0.220f : 0.135f;       /* krol: na plaszczu */
        float y = clampf(w->v + dv, 0.84f, 1.43f), half = torsoHalf(y);
        if (w->face < 2) {
            *n = v3(0, 0, w->face ? 1.0f : -1.0f);
            return v3(clampf(w->u + du, -half, half), y, (w->face ? zb : zf) + (w->face ? lift : -lift));
        }
        *n = v3(w->face == 2 ? 1.0f : -1.0f, 0, 0);
        return v3((w->face == 2 ? half + lift : -half - lift), y, clampf(w->u + du, -0.145f, 0.135f));
    } else {                                                 /* glowa i brzuszek: elipsoida */
        int head = w->part == WP_HEAD;
        V3 o = head ? v3(0, HEAD_Y, 0) : v3(0, 1.00f, -0.07f);
        float rx = head ? 0.145f : 0.23f, ry = head ? 0.19f : 0.19f, rz = head ? 0.155f : 0.16f;
        V3 q = v3(w->u, w->v, w->t), nn = norm(v3(q.x / rx, q.y / ry, q.z / rz)), e, g, p;
        float jaw;
        e = fabsf(nn.y) < 0.95f ? norm(v3(-nn.z, 0, nn.x)) : v3(1, 0, 0);
        g = v3(e.y * nn.z - e.z * nn.y, e.z * nn.x - e.x * nn.z, e.x * nn.y - e.y * nn.x);
        if (g.y < 0) g = mul(g, -1.0f);
        p = add(v3(q.x * rx, q.y * ry, q.z * rz), add(mul(e, du), mul(g, dv)));
        q = norm(v3(p.x / rx, p.y / ry, p.z / rz));
        jaw = head && q.y < 0 ? 1.0f + q.y * 0.22f : 1.0f;
        *n = norm(v3(q.x / rx, q.y / ry, q.z / rz));
        return add(add(o, v3(q.x * rx * jaw, q.y * ry, q.z * rz * jaw)), mul(*n, lift));
    }
}

static void woundVertex(const CharDef *c, const Wound *w, V3 a, V3 b, float r0, float r1, float du, float dv, float lift, RGB8 col)
{
    V3 n, p = woundSurf(c, w, a, b, r0, r1, du, dv, lift, &n);
    colorLit(col, 0.45f + 0.55f * lightAt(n.x, n.y, n.z));
    glVertex3f(p.x, p.y, p.z);
}

/* jedna rana: ciemny poszarpany brzeg, jasniejszy srodek, przy wiekszych zaciek w dol */
static void woundDraw(const CharDef *c, const Wound *w, V3 a, V3 b, float r0, float r1)
{
    int bruise = w->kind == WK_BLUNT, pass, ring, i, k;
    float sx = w->kind == WK_CUT ? 2.1f : 1.0f, sy = w->kind == WK_CUT ? 0.36f : 0.9f;
    RGB8 rim = bruise ? rgb(78, 36, 82) : rgb(92, 2, 8), mid = bruise ? rgb(128, 40, 66) : rgb(178, 10, 14);
    for (pass = 0; pass < 2; pass++) {
        float size = pass ? w->r * 0.55f : w->r, lift = 0.005f + 0.0025f * pass;
        for (ring = 0; ring < 2; ring++) {
            glBegin(GL_QUAD_STRIP);
            for (i = 0; i <= 12; i++) {
                float ang = (i % 12) * 2 * PI / 12, jag = 0.65f + 0.55f * fabsf(sinf((i % 12) * 2.3f + w->u * 31 + w->v * 17));
                for (k = 0; k < 2; k++) {
                    float d = size * jag * (ring + k) * 0.5f;
                    woundVertex(c, w, a, b, r0, r1, cosf(ang) * d * sx, sinf(ang) * d * sy, lift, pass ? mid : rim);
                }
            }
            glEnd();
        }
    }
    if (!bruise && !w->exit && w->r > 0.042f) {              /* zaciek: im ciezsza rana, tym dluzszy */
        float length = (w->r - 0.035f) * 4.5f;
        glBegin(GL_QUAD_STRIP);
        for (i = 0; i <= 6; i++) {
            float dv = -w->r * 0.4f - length * i / 6.0f, wide = 0.012f * (1.0f - 0.09f * i);
            woundVertex(c, w, a, b, r0, r1, -wide, dv, 0.006f, rgb(130, 4, 10));
            woundVertex(c, w, a, b, r0, r1, wide, dv, 0.006f, rgb(130, 4, 10));
        }
        glEnd();
    }
}

/* rany na czesci ciala bez wlasnego ksztaltu ruchomego (glowa, tulow, brzuszek) */
static void woundsOn(const CharDef *c, int part)
{
    int i;
    V3 z = v3(0, 0, 0);
    if (woundOf < 0) return;
    for (i = 0; i < nWounds[woundOf]; i++)
        if (wounds[woundOf][i].part == part) woundDraw(c, &wounds[woundOf][i], z, z, 0, 0);
}

/* rany na konczynie narysowanej akurat miedzy a i b */
static void woundsOnLimb(const CharDef *c, int part, V3 a, V3 b, float r0, float r1)
{
    int i;
    if (woundOf < 0) return;
    for (i = 0; i < nWounds[woundOf]; i++)
        if (wounds[woundOf][i].part == part) woundDraw(c, &wounds[woundOf][i], a, b, r0, r1);
}

/* ------------------------------------------------ gdzie na ciele trafil promien */

/* srodek rany w ukladzie postaci po skalowaniu sylwetki (tym, w ktorym biegnie promien o,d) */
static V3 woundPoint(const CharDef *c, const Wound *w, float walk, V3 *n)
{
    V3 a, b, p;
    float r0, r1, bx, by, bz;
    woundSegment(c, w->part, walk, &a, &b, &r0, &r1);
    p = woundSurf(c, w, a, b, r0, r1, 0, 0, 0, n);
    buildScale(c->build, &bx, &by, &bz);
    if (w->part == WP_HEAD) { bx = sqrtf(bx); bz = sqrtf(bz); }
    p = v3(p.x * bx, p.y * by, p.z * bz);
    *n = norm(v3(n->x / bx, n->y / by, n->z / bz));
    return p;
}

typedef struct { const CharDef *c; float walk; V3 o, d; int want, found; float key, along; Wound best; } WoundSearch;

/* want 0: wlot (najblizszy strzelcowi punkt zwrocony do niego), 1: wylot po drugiej stronie tej samej czesci */
static void woundTry(WoundSearch *s, const Wound *w)
{
    V3 n, p = woundPoint(s->c, w, s->walk, &n), rel = sub(p, s->o), off;
    float along = rel.x * s->d.x + rel.y * s->d.y + rel.z * s->d.z, perp, face = n.x * s->d.x + n.y * s->d.y + n.z * s->d.z, key;
    off = sub(rel, mul(s->d, along));
    perp = len(off);
    if (!s->want) key = face < -0.08f ? (perp < 0.040f ? along + perp * 0.5f : 100.0f + perp) : 200.0f + perp;
    else {
        if (face < 0.08f || along < s->along + 0.02f || perp > 0.09f) return;
        key = perp;
    }
    if (!s->found || key < s->key) { s->found = 1; s->key = key; s->best = *w; if (!s->want) s->along = along; }
}

/* wszystkie punkty probne danej czesci, w zakresie wysokosci ylo..yhi */
static void woundScan(WoundSearch *s, int part, float ylo, float yhi)
{
    Wound w;
    int i, j;
    memset(&w, 0, sizeof(w));
    w.part = (unsigned char)part;
    if (woundLimbPart(part)) {
        int around = part == WP_SKIRT ? 30 : 16, along = part == WP_SKIRT ? 20 : 11;
        V3 a, b;
        float r0, r1;
        woundSegment(s->c, part, s->walk, &a, &b, &r0, &r1);
        for (j = 0; j < along; j++) {
            float y;
            w.u = (j + 0.5f) / along;
            y = a.y + (b.y - a.y) * w.u;
            if (part == WP_SKIRT && (y < ylo || y > yhi)) continue;
            for (i = 0; i < around; i++) { w.v = i * 2 * PI / around; woundTry(s, &w); }
        }
    } else if (part == WP_TORSO) {
        float y;
        for (y = 0.855f; y <= 1.42f; y += 0.03f) {
            float x, half = torsoHalf(y);
            if (y < ylo || y > yhi) continue;
            w.v = y;
            for (w.face = 0; w.face < 2; w.face++)
                for (x = -half + 0.015f; x <= half - 0.01f; x += 0.03f) { w.u = x; woundTry(s, &w); }
            for (w.face = 2; w.face < 4; w.face++)
                for (x = -0.125f; x <= 0.12f; x += 0.035f) { w.u = x; woundTry(s, &w); }
        }
    } else {
        for (j = 0; j < 13; j++)
            for (i = 0; i < 24; i++) {
                float lat = -1.32f + 2.64f * j / 12.0f, lon = i * 2 * PI / 24;
                w.u = cosf(lat) * sinf(lon); w.v = sinf(lat); w.t = -cosf(lat) * cosf(lon);
                if (part == WP_BELLY && w.t > 0.2f) continue;
                woundTry(s, &w);
            }
    }
}

/* promien o,d (uklad postaci); group: HG_* z arsenalu albo -1 = dowolna czesc ciala */
static void woundRay(int id, int ch, float walk, int group, V3 o, V3 d, float dmg, int kind)
{
    static const char HEAD = 0, CHEST = 1, STOMACH = 2, LEGS = 3;
    const CharDef *c = &CHARS[ch];
    WoundSearch s;
    int part;
    float r = clampf(0.026f + 0.0009f * dmg, 0.030f, 0.095f);
    memset(&s, 0, sizeof(s));
    s.c = c; s.walk = walk; s.o = o; s.d = norm(d);
    if (group == HEAD) woundScan(&s, WP_HEAD, 0, 9);
    else if (group == CHEST) {
        woundScan(&s, WP_TORSO, 1.06f, 9);
        for (part = WP_UPARM_R; part <= WP_FORE_L; part++) woundScan(&s, part, 0, 9);
        if (c->torso == T_SANTA) woundScan(&s, WP_BELLY, 0, 9);
    } else if (group == STOMACH) {
        woundScan(&s, WP_TORSO, 0, 1.14f);
        woundScan(&s, WP_FORE_R, 0, 9);
        woundScan(&s, WP_FORE_L, 0, 9);
        if (c->torso == T_SANTA) woundScan(&s, WP_BELLY, 0, 9);
    } else if (group == LEGS) {
        if (c->robe) woundScan(&s, WP_SKIRT, 0.1f, 0.86f);
        else for (part = WP_THIGH_R; part <= WP_SHIN_L; part++) woundScan(&s, part, 0, 9);
    } else {
        for (part = 0; part < WP_COUNT; part++) {
            if (c->robe && part >= WP_THIGH_R && part <= WP_SHIN_L) continue;
            if (!c->robe && part == WP_SKIRT) continue;
            if (part == WP_BELLY && c->torso != T_SANTA) continue;
            woundScan(&s, part, 0, 9);
        }
    }
    if (!s.found) return;
    s.best.kind = (unsigned char)kind;
    s.best.r = kind == WK_BLUNT ? r * 1.15f : r;
    woundKeep(id, &s.best);
    if (kind == WK_BULLET && dmg >= 12) {                    /* kula przeszla na wylot: mniejsza rana z drugiej strony */
        int p = s.best.part;
        s.want = 1; s.found = 0;
        woundScan(&s, p, 0, 9);
        if (s.found) {
            s.best.kind = WK_BULLET;
            s.best.exit = 1;
            s.best.r = r * 0.62f;
            woundKeep(id, &s.best);
        }
    }
}
