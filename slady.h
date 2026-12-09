/* slady.h - slady po kulach na scianach, podlodze, suficie i przedmiotach.
 * Wlaczany przed postacie.h: przy budowie mapy bryly zapisuja tu swoje trojkaty (capOn),
 * zeby slad siadal dokladnie na widocznej powierzchni, a nie na uproszczonym pudelku kolizji. */

#define MAX_CAPTRI 640000
#define MAX_SOLID 16000
#define MAX_HOLES 320
#define HOLE_LIFT 0.004f

typedef struct { V3 mn, mx; int first, n; } Solid;      /* jedna bryla: zakres trojkatow */

static V3 capTris[MAX_CAPTRI][3];
static Solid solids[MAX_SOLID];
static int nCapTri, nSolid, capOn, capDropped;
static int gunDry;       /* 1: bryly sie nie rysuja (drawGun liczy tylko punkty chwytu, patrz bron3d.h) */
static float capM[12], capSaved[12];                    /* przeksztalcenie 3x4, jak macierz OpenGL */

static void capIdentity(void)
{
    memset(capM, 0, sizeof(capM));
    capM[0] = capM[5] = capM[10] = 1;
}

static void capTranslate(float x, float y, float z)
{
    int r;
    for (r = 0; r < 3; r++) capM[r * 4 + 3] += capM[r * 4] * x + capM[r * 4 + 1] * y + capM[r * 4 + 2] * z;
}

/* obrot wokol osi x (axis 0) albo y (axis 1), jak glRotatef */
static void capRotate(float deg, int axis)
{
    float a = deg * 3.14159265f / 180.0f, c = cosf(a), s = sinf(a);
    int r, i = axis == 0 ? 1 : 2, j = axis == 0 ? 2 : 0;
    for (r = 0; r < 3; r++) {
        float u = capM[r * 4 + i], v = capM[r * 4 + j];
        capM[r * 4 + i] = u * c + v * s;
        capM[r * 4 + j] = v * c - u * s;
    }
}

static void capSave(void) { memcpy(capSaved, capM, sizeof(capM)); }
static void capRestore(void) { memcpy(capM, capSaved, sizeof(capM)); }
static void capClear(void) { nCapTri = nSolid = capDropped = 0; capIdentity(); }

static void capPrim(void)
{
    Solid *s;
    if (!capOn) return;
    if (nSolid >= MAX_SOLID) { capDropped++; return; }
    s = &solids[nSolid++];
    s->first = nCapTri; s->n = 0;
    s->mn.x = s->mn.y = s->mn.z = 1e9f;
    s->mx.x = s->mx.y = s->mx.z = -1e9f;
}

static void capTri(V3 a, V3 b, V3 c)
{
    V3 in[3];
    Solid *s;
    int i;
    if (!capOn || !nSolid) return;
    if (nCapTri >= MAX_CAPTRI) { capDropped++; return; }
    s = &solids[nSolid - 1];
    if (s->first + s->n != nCapTri) return;
    in[0] = a; in[1] = b; in[2] = c;
    for (i = 0; i < 3; i++) {
        V3 p = in[i], q;
        q.x = capM[0] * p.x + capM[1] * p.y + capM[2] * p.z + capM[3];
        q.y = capM[4] * p.x + capM[5] * p.y + capM[6] * p.z + capM[7];
        q.z = capM[8] * p.x + capM[9] * p.y + capM[10] * p.z + capM[11];
        capTris[nCapTri][i] = q;
        if (q.x < s->mn.x) s->mn.x = q.x;
        if (q.y < s->mn.y) s->mn.y = q.y;
        if (q.z < s->mn.z) s->mn.z = q.z;
        if (q.x > s->mx.x) s->mx.x = q.x;
        if (q.y > s->mx.y) s->mx.y = q.y;
        if (q.z > s->mx.z) s->mx.z = q.z;
    }
    nCapTri++;
    s->n++;
}

static void capQuad(V3 a, V3 b, V3 c, V3 d) { capTri(a, b, c); capTri(a, c, d); }

static void capBox(float x0, float y0, float z0, float x1, float y1, float z1)
{
    V3 p[8];
    int i;
    static const int f[6][4] = { {0,1,3,2}, {4,6,7,5}, {0,4,5,1}, {2,3,7,6}, {0,2,6,4}, {1,5,7,3} };
    if (!capOn) return;
    for (i = 0; i < 8; i++) { p[i].x = i & 1 ? x1 : x0; p[i].y = i & 2 ? y1 : y0; p[i].z = i & 4 ? z1 : z0; }
    capPrim();
    for (i = 0; i < 6; i++) capQuad(p[f[i][0]], p[f[i][1]], p[f[i][2]], p[f[i][3]]);
}

/* wejscie promienia w prostopadloscian (-1: mija); *axis: przez ktora sciane */
static float slab(V3 o, V3 d, V3 mn, V3 mx, int *axis)
{
    float t0 = 0, t1 = 1e9f;
    float oo[3] = { o.x, o.y, o.z }, dd[3] = { d.x, d.y, d.z };
    float a[3] = { mn.x, mn.y, mn.z }, b[3] = { mx.x, mx.y, mx.z };
    int i;
    *axis = -1;
    for (i = 0; i < 3; i++) {
        if (fabsf(dd[i]) < 1e-8f) {
            if (oo[i] < a[i] || oo[i] > b[i]) return -1;
        } else {
            float u = (a[i] - oo[i]) / dd[i], w = (b[i] - oo[i]) / dd[i];
            if (u > w) { float t = u; u = w; w = t; }
            if (u > t0) { t0 = u; *axis = i; }
            if (w < t1) t1 = w;
            if (t0 > t1) return -1;
        }
    }
    return t0;
}

/* trafienie w trojkaty jednej bryly blizsze niz best (n: normalna, moze byc NULL) */
static float raySolid(V3 o, V3 d, const Solid *s, float best, V3 *n)
{
    int k, axis;
    float t = slab(o, d, s->mn, s->mx, &axis);
    if (t < 0 || t >= best) return best;
    for (k = s->first; k < s->first + s->n; k++) {     /* Moller-Trumbore, obie strony */
        V3 e1 = sub(capTris[k][1], capTris[k][0]), e2 = sub(capTris[k][2], capTris[k][0]), p, q, tv, nn;
        float det, inv, u, v, hit;
        p.x = d.y * e2.z - d.z * e2.y; p.y = d.z * e2.x - d.x * e2.z; p.z = d.x * e2.y - d.y * e2.x;
        det = e1.x * p.x + e1.y * p.y + e1.z * p.z;
        if (fabsf(det) < 1e-9f) continue;
        inv = 1.0f / det;
        tv = sub(o, capTris[k][0]);
        u = (tv.x * p.x + tv.y * p.y + tv.z * p.z) * inv;
        if (u < -1e-4f || u > 1.0001f) continue;
        q.x = tv.y * e1.z - tv.z * e1.y; q.y = tv.z * e1.x - tv.x * e1.z; q.z = tv.x * e1.y - tv.y * e1.x;
        v = (d.x * q.x + d.y * q.y + d.z * q.z) * inv;
        if (v < -1e-4f || u + v > 1.0001f) continue;
        hit = (e2.x * q.x + e2.y * q.y + e2.z * q.z) * inv;
        if (hit < 0 || hit >= best) continue;
        best = hit;
        if (!n) continue;
        nn.x = e1.y * e2.z - e1.z * e2.y; nn.y = e1.z * e2.x - e1.x * e2.z; nn.z = e1.x * e2.y - e1.y * e2.x;
        if (nn.x * d.x + nn.y * d.y + nn.z * d.z > 0) nn = mul(nn, -1);
        *n = norm(nn);
    }
    return best;
}

/* ---------------------------------------------------------------- siatka po polach mapy
 * Dla kazdego pola lista bryl, ktore na nie zachodza: pocisk sprawdza tylko bryly po drodze. */
#define MAX_CELLREF 3000000
static int cellStart[MWMAX * MHMAX + 1], cellRef[MAX_CELLREF], capMap = -1;   /* capMap: dla ktorej mapy jest siatka */
static unsigned solidSeen[MAX_SOLID], seenNow;

static int cellClamp(float v, int n)
{
    int c = (int)floorf(v / CELL);
    return c < 0 ? 0 : c >= n ? n - 1 : c;
}

static void capIndex(int map)
{
    static int fill[MWMAX * MHMAX];
    int pass, i, x, z, total = 0;
    capMap = -1;
    if (capDropped) return;                          /* geometria niepelna: zostaja pudelka kolizji */
    memset(cellStart, 0, sizeof(cellStart));
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < nSolid; i++) {
            const Solid *s = &solids[i];
            if (!s->n) continue;
            for (z = cellClamp(s->mn.z, MH); z <= cellClamp(s->mx.z, MH); z++)
                for (x = cellClamp(s->mn.x, MW); x <= cellClamp(s->mx.x, MW); x++) {
                    int c = z * MW + x;
                    if (!pass) { cellStart[c + 1]++; total++; }
                    else cellRef[cellStart[c] + fill[c]++] = i;
                }
        }
        if (!pass) {
            if (total > MAX_CELLREF) return;
            for (i = 0; i < MW * MH; i++) cellStart[i + 1] += cellStart[i];
            memset(fill, 0, sizeof(fill));
        }
    }
    capMap = map;
}

/* najblizsza widoczna powierzchnia na promieniu; zwraca odleglosc (maxd: nic) i normalna */
static float rayVisual(V3 o, V3 d, float maxd, V3 *n)
{
    const MapDef *m = &mapSet[curMap];
    float best = maxd, t;
    int i, axis;
    for (i = 0; i < nbox; i++) {                       /* mury: tylko do widocznej wysokosci */
        V3 top;
        if (boxes[i].tex != 0) continue;
        top = boxes[i].mx;
        if (!m->lvl) top.y = m->wallH * MSC;
        t = slab(o, d, boxes[i].mn, top, &axis);
        if (t < 0 || t >= best || axis < 0) continue;
        best = t;
        n->x = axis == 0 ? (d.x > 0 ? -1.0f : 1.0f) : 0;
        n->y = axis == 1 ? (d.y > 0 ? -1.0f : 1.0f) : 0;
        n->z = axis == 2 ? (d.z > 0 ? -1.0f : 1.0f) : 0;
    }
    if (d.y < -1e-6f && -o.y / d.y >= 0 && -o.y / d.y < best) { best = -o.y / d.y; n->x = n->z = 0; n->y = 1; }
    best = rayTerrain(o, d, best, n);
    if ((m->flags & MF_CEILING) && d.y > 1e-6f) {
        t = (m->wallH * MSC + lvlTop + 0.01f - o.y) / d.y;
        if (t >= 0 && t < best) { best = t; n->x = n->z = 0; n->y = -1; }
    }
    for (i = 0; i < nSolid; i++) best = raySolid(o, d, &solids[i], best, n);
    return best;
}

/* ---------------------------------------------------------------- slady */
typedef struct { V3 p, u, v; } Hole;          /* srodek i polowki bokow kwadratu */
static Hole holes[MAX_HOLES];
static int nHoles, nextHole;
static GLuint texHole;

static void clearHoles(void) { nHoles = nextHole = 0; }

static void addHole(V3 p, V3 n, float size)
{
    Hole *h = &holes[nextHole];
    V3 ref, u, v;
    float a = (float)rand() / RAND_MAX * 6.2832f, s = size * 0.5f;
    ref.x = fabsf(n.y) < 0.9f ? 0.0f : 1.0f; ref.y = fabsf(n.y) < 0.9f ? 1.0f : 0.0f; ref.z = 0;
    u.x = ref.y * n.z - ref.z * n.y; u.y = ref.z * n.x - ref.x * n.z; u.z = ref.x * n.y - ref.y * n.x;
    u = norm(u);
    v.x = n.y * u.z - n.z * u.y; v.y = n.z * u.x - n.x * u.z; v.z = n.x * u.y - n.y * u.x;
    h->p = add(p, mul(n, HOLE_LIFT));
    h->u = mul(add(mul(u, cosf(a)), mul(v, sinf(a))), s);
    h->v = mul(add(mul(v, cosf(a)), mul(u, -sinf(a))), s);
    nextHole = (nextHole + 1) % MAX_HOLES;
    if (nHoles < MAX_HOLES) nHoles++;
}

/* pocisk lecacy z o w kierunku d zatrzymal sie po stopped metrach (na kolizji); zostaw slad na tym,
 * co widac. Kolizja przedmiotu bywa wieksza niz on sam, wiec szukamy jeszcze kawalek za nia. */
static void markShot(V3 o, V3 d, float stopped, float size)
{
    V3 n;
    float reach = stopped + 1.4f, t = rayVisual(o, d, reach, &n);
    if (t < reach) addHole(add(o, mul(d, t)), n, size);
}

static void initHoleTexture(void)
{
    static unsigned char px[64 * 64 * 4];
    int x, y;
    for (y = 0; y < 64; y++)
        for (x = 0; x < 64; x++) {
            float dx = (x - 31.5f) / 31.5f, dy = (y - 31.5f) / 31.5f, r = sqrtf(dx * dx + dy * dy);
            float ang = atan2f(dy, dx), edge = 1.0f + 0.16f * sinf(ang * 5 + 1.3f) + 0.10f * sinf(ang * 11);
            unsigned char *p = &px[(y * 64 + x) * 4];
            float q = r / edge;
            int c = 0, al = 0;
            if (q < 0.34f) { c = 6; al = 255; }                              /* otwor */
            else if (q < 0.56f) { c = 40; al = 225; }                        /* osmalona krawedz */
            else if (q < 0.80f) { c = 205; al = 150; }                       /* jasne odpryski: widac na ciemnym */
            else if (q < 0.95f) { c = 90; al = (int)(90 * (0.95f - q) / 0.15f); }
            p[0] = (unsigned char)c; p[1] = (unsigned char)(c * 0.96f); p[2] = (unsigned char)(c * 0.90f);
            p[3] = (unsigned char)al;
        }
    glGenTextures(1, &texHole);
    glBindTexture(GL_TEXTURE_2D, texHole);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

static void drawHoles(void)
{
    int i;
    if (!nHoles) return;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texHole);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -2.0f);
    glColor3f(1, 1, 1);
    glBegin(GL_QUADS);
    for (i = 0; i < nHoles; i++) {
        const Hole *h = &holes[i];
        V3 a = sub(sub(h->p, h->u), h->v), b = sub(add(h->p, h->u), h->v), c = add(add(h->p, h->u), h->v), e = add(sub(h->p, h->u), h->v);
        glTexCoord2f(0, 0); glVertex3f(a.x, a.y, a.z);
        glTexCoord2f(1, 0); glVertex3f(b.x, b.y, b.z);
        glTexCoord2f(1, 1); glVertex3f(c.x, c.y, c.z);
        glTexCoord2f(0, 1); glVertex3f(e.x, e.y, e.z);
    }
    glEnd();
    glDisable(GL_POLYGON_OFFSET_FILL);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}
