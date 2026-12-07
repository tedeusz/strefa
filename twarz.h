/* twarz.h - glowa postaci w grafice 2.0 (tylko gdy rysuje silnik r2.h; w 1.x i na Androidzie rysuje sie klasyczna kula z namalowana twarza).
 *
 * Wszystko jest liczone w kodzie, bez zdjec i bez zewnetrznych modeli:
 *   - czaszka to ta sama bryla co w 1.x (te same wymiary, wiec czapki, hitboxy i portrety pasuja), ale z rzezba: brwi, oczodoly, grzbiet i skrzydelka nosa,
 *     kosci policzkowe, wargi z rowkiem, broda, fałdy nosowo-wargowe, otwory na oczy z powiekami. Parametry zalezne od postaci (plec, wiek, sylwetka
 *     i losowa zmiennosc z numeru postaci), wiec kazda twarz ma inne proporcje,
 *   - normalne gladkie z siatki, zaglebienia dostaja tanie zaciemnienie (kolor wierzcholka), a skora w shaderze ma rozpraszanie pod powierzchnia,
 *     pory i polysk (r2.h, rodzaj materialu 2),
 *   - oczy to osobne kule z tegowka, zrenica, rogowka i odbiciem nieba (rodzaj 4); powieki sa czescia siatki,
 *   - wlosy i zarost to osobna powloka nad skora (grubosc zalezna od maski linii wlosow), cieniowana pasmami i polyskiem Kajiya-Kay (rodzaj 3),
 *   - cala glowa jest budowana raz na postac i trzymana w liscie wyswietlania. */

#define TJ 84
#define TI 150
#define TF 41                      /* ile kolumn siatki z kazdej strony osi twarzy dostaje teksture (okolo 99 stopni) */
static float tzP[TJ + 1][TI + 1][3], tzN[TJ + 1][TI + 1][3], tzD[TJ + 1][TI + 1], tzAO[TJ + 1][TI + 1], tzUV[TJ + 1][TI + 1][2];
static float tzQ[TJ + 1][TI + 1][3], tzQN[TJ + 1][TI + 1][3], tzM[TJ + 1][TI + 1];
static GLuint tzList[NCHAR], tzTex[NCHAR];

typedef struct { float nose, noseW, lip, brow, chin, cheek, hollow, age, squint; } FaceP;

static float tzRnd(int id, int k) { float v = sinf(id * 12.9898f + k * 78.233f) * 43758.5453f; return v - floorf(v); }
static float tzG(float x, float y, float cx, float cy, float sx, float sy) { float a = (x - cx) / sx, b = (y - cy) / sy; return expf(-(a * a + b * b)); }
static float tzSm(float a, float b, float x) { float t = clampf((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t); }
static float tzNoise(float x, float y)
{
    int ix = (int)floorf(x), iy = (int)floorf(y);
    float fx = x - ix, fy = y - iy, a, b, c, d;
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    a = hashf(ix, iy); b = hashf(ix + 1, iy); c = hashf(ix, iy + 1); d = hashf(ix + 1, iy + 1);
    return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
}

static FaceP tzParams(int id)
{
    const CharDef *c = &CHARS[id];
    FaceP p;
    p.nose = (c->female ? 0.88f : 1.0f) * (0.80f + 0.45f * tzRnd(id, 1));
    p.noseW = 0.85f + 0.4f * tzRnd(id, 2);
    p.lip = (c->female ? 1.30f : 0.95f) * (0.75f + 0.5f * tzRnd(id, 3));
    p.brow = (c->female ? 0.55f : 1.0f) * (0.7f + 0.6f * tzRnd(id, 4)) + (c->extra == 4 ? 0.6f : 0.0f);
    p.chin = (c->female ? 0.8f : 1.0f) * (0.6f + 0.8f * tzRnd(id, 5));
    p.cheek = 0.7f + 0.6f * tzRnd(id, 6) + (c->female ? 0.2f : 0.0f);
    p.hollow = (c->build == 1 ? 1.0f : c->build == 2 ? 0.1f : 0.4f) + 0.3f * c->age;
    p.age = (float)c->age;
    p.squint = c->extra == 4 ? 0.55f : 1.0f;
    return p;
}

/* przemieszczenie powierzchni czaszki wzdluz normalnej kuli (metry); nx, ny, nz - kierunek na jednostkowej kuli, twarz w stronie -z */
static float tzDisp(const FaceP *p, float nx, float ny, float nz)
{
    float ax = fabsf(nx), d = 0, fw = tzSm(0.12f, -0.35f, nz), dx, dy, hh, taper, e, open, nl;
    d += 0.008f * tzG(nx, ny, 0, 0.62f, 0.55f, 0.28f);                                   /* czolo */
    d += 0.016f * p->brow * tzG(ax, ny, 0.26f, 0.255f, 0.17f, 0.040f);                   /* luk brwiowy */
    d += 0.006f * p->brow * tzG(ax, ny, 0.05f, 0.20f, 0.09f, 0.06f);                     /* gladzizna */
    d -= 0.012f * (1 + 0.3f * p->age) * tzG(ax, ny, 0.30f, 0.085f, 0.17f, 0.12f);        /* oczodol */
    d += 0.040f * p->nose * tzG(ax, ny, 0, -0.205f, 0.075f * p->noseW, 0.075f);          /* czubek nosa */
    d += 0.022f * p->nose * tzG(ax, ny, 0, 0.0f, 0.05f, 0.22f);                          /* grzbiet nosa */
    d += 0.014f * p->nose * p->noseW * tzG(ax, ny, 0.115f * p->noseW, -0.235f, 0.050f, 0.050f);   /* skrzydelka */
    d -= 0.010f * tzG(ax, ny, 0.060f, -0.30f, 0.030f, 0.025f);                           /* pod nosem, nozdrza */
    d -= 0.0035f * tzG(ax, ny, 0.17f, -0.255f, 0.035f, 0.05f);                           /* bruzda skrzydelka */
    d += 0.011f * p->cheek * tzG(ax, ny, 0.50f, -0.05f, 0.17f, 0.12f);                   /* kosc policzkowa */
    d -= 0.010f * p->hollow * tzG(ax, ny, 0.46f, -0.40f, 0.17f, 0.13f);                  /* zapadniete policzki */
    d += 0.009f * p->lip * tzG(ax, ny, 0, -0.448f, 0.23f, 0.032f);                       /* warga gorna */
    d += 0.011f * p->lip * tzG(ax, ny, 0, -0.528f, 0.22f, 0.040f);                       /* warga dolna */
    d -= 0.010f * tzG(ax, ny, 0, -0.487f, 0.27f, 0.0085f);                               /* linia ust */
    d -= 0.0035f * tzG(ax, ny, 0, -0.37f, 0.022f, 0.045f);                               /* rynienka */
    d -= 0.004f * tzG(ax, ny, 0.235f, -0.49f, 0.03f, 0.04f);                             /* kaciki ust */
    d += 0.014f * p->chin * tzG(ax, ny, 0, -0.76f, 0.20f, 0.10f);                        /* broda */
    d -= 0.008f * tzG(ax, ny, 0, -0.625f, 0.22f, 0.030f);                                /* bruzda pod warga */
    nl = 0.0025f + 0.0035f * p->age;                                                     /* faldy nosowo-wargowe */
    d -= nl * (tzG(ax, ny, 0.17f, -0.28f, 0.025f, 0.04f) + tzG(ax, ny, 0.20f, -0.36f, 0.025f, 0.04f) + tzG(ax, ny, 0.235f, -0.44f, 0.025f, 0.04f));
    d += 0.006f * tzG(ax, ny, 0.289f, 0.150f, 0.13f, 0.030f);                            /* powieka gorna */
    d += 0.003f * tzG(ax, ny, 0.289f, -0.020f, 0.12f, 0.025f);                           /* powieka dolna */
    d -= 0.003f * p->age * tzG(ax, ny, 0.26f, -0.075f, 0.10f, 0.03f);                    /* worki pod oczami */
    d *= fw;
    /* otwor oka: migdalowy, z ostrymi kacikami */
    dx = (ax - 0.289f) / 0.115f; dy = ny - 0.070f;
    hh = (dy > 0 ? 0.040f * p->squint : 0.026f);
    taper = powf(fmaxf(1 - dx * dx, 0.03f), 0.55f);
    e = dx * dx + (dy / (hh * taper)) * (dy / (hh * taper));
    open = (1 - tzSm(0.55f, 1.0f, e)) * fw;
    d += 0.0045f * expf(-((e - 1.25f) / 0.30f) * ((e - 1.25f) / 0.30f)) * fw;            /* brzeg powieki */
    return d - 0.030f * open;
}

static void tzNormals(float (*P)[TI + 1][3], float (*N)[TI + 1][3])
{
    int i, j, k;
    for (j = 0; j <= TJ; j++)
        for (i = 0; i <= TI; i++) {
            int i0 = (i + TI - 1) % TI, i1 = (i + 1) % TI, j0 = j > 0 ? j - 1 : 0, j1 = j < TJ ? j + 1 : TJ;
            float du[3], dv[3], n[3], l, out[3];
            if (j == 0 || j == TJ) { N[j][i][0] = 0; N[j][i][1] = j == 0 ? -1.0f : 1.0f; N[j][i][2] = 0; continue; }
            for (k = 0; k < 3; k++) { du[k] = P[j][i1][k] - P[j][i0][k]; dv[k] = P[j1][i][k] - P[j0][i][k]; }
            n[0] = du[1] * dv[2] - du[2] * dv[1]; n[1] = du[2] * dv[0] - du[0] * dv[2]; n[2] = du[0] * dv[1] - du[1] * dv[0];
            out[0] = P[j][i][0]; out[1] = P[j][i][1] - HEAD_Y; out[2] = P[j][i][2];
            if (n[0] * out[0] + n[1] * out[1] + n[2] * out[2] < 0) { n[0] = -n[0]; n[1] = -n[1]; n[2] = -n[2]; }
            l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
            if (l < 1e-9f) l = 1;
            for (k = 0; k < 3; k++) N[j][i][k] = n[k] / l;
        }
    for (j = 0; j <= TJ; j++) for (k = 0; k < 3; k++) N[j][TI][k] = N[j][0][k];
}

/* maska wlosow na glowie: 1 tam, gdzie rosna, miekki brzeg na linii wlosow; uklad jak w paintHair (tekstura 256, y w dol) */
static float tzHairMask(const CharDef *c, float nx, float ny, float nz)
{
    float x = 128 * (1 - nx), y = 128 * (1 - ny), edge = tzNoise(nx * 14, ny * 14) * 7, nxt = -nx, f = 0, b = 0, line, a;
    (void)x;
    if (c->hairStyle == HS_BALD) return 0;
    if (c->hairStyle == HS_SIDES) {
        f = tzSm(0.72f - 0.02f, 0.72f + 0.02f, fabsf(nx) - edge * 0.006f) * tzSm(55, 62, y) * (1 - tzSm(155, 162, y));
        b = tzSm(-0.30f, -0.22f, ny) * (1 - tzSm(0.50f, 0.58f, ny));
    } else {
        line = 46 + nx * nx * 70 + edge;
        if (c->female) line = 50 + nx * nx * 95 + edge + (nxt > 0 ? 8 * nxt : 0);
        f = 1 - tzSm(line - 3, line + 3, y);
        if (c->hairStyle == HS_LONG) f = fmaxf(f, tzSm(0.70f, 0.76f, fabsf(nx) + edge * 0.004f + (y > 200 ? 0.08f : 0)));
        else f = fmaxf(f, tzSm(0.80f, 0.84f, fabsf(nx)) * (1 - tzSm(130, 138, y)));
        b = c->hairStyle == HS_LONG ? tzSm(-0.50f, -0.42f, ny) : tzSm(-0.15f, -0.07f, ny);
    }
    a = tzSm(-0.30f, 0.10f, nz);
    f = f * (1 - a) + b * a;
    if (c->hairStyle == HS_CROWN) f *= 1 - tzSm(0.70f, 0.80f, ny);
    return f;
}

/* maska zarostu (broda, wasy) */
static float tzBeardMask(const CharDef *c, float nx, float ny, float nz)
{
    float x = 128 * (1 - nx), y = 128 * (1 - ny), m = 0, nxt, top, bot, mouth, edge = tzNoise(nx * 12, ny * 12) * 6;
    int s, k;
    if (c->beard < BE_MOUSTACHE || nz > 0.1f) return 0;
    if (c->beard == BE_FULL || c->beard == BE_LONG) {
        nxt = 1.42f * nx; top = 188 - nxt * nxt * 48 + edge;
        bot = c->beard == BE_LONG ? 400.0f : 250 - nxt * nxt * 20;
        m = tzSm(top - 3, top + 3, y) * (1 - tzSm(bot - 3, bot + 3, y)) * (1 - tzSm(0.94f, 1.02f, fabsf(nxt)));
    } else if (c->beard == BE_SHORT) {
        nxt = 1.684f * nx; top = 194 - nxt * nxt * 40 + edge * 0.6f;
        bot = 238 - nxt * nxt * 28;
        m = tzSm(top - 3, top + 3, y) * (1 - tzSm(bot - 3, bot + 3, y)) * (1 - tzSm(0.94f, 1.02f, fabsf(nxt)));
    }
    mouth = (x - 128) * (x - 128) / 625.0f + (y - 189) * (y - 189) / 90.0f;
    m *= tzSm(0.85f, 1.2f, mouth);
    for (s = -1; s <= 1; s += 2)                                     /* wasy: luk od (128,174) przez (128+17s,170) do (128+34s,188) */
        for (k = 0; k <= 14; k++) {
            float t = k / 14.0f, u = 1 - t, bx = 128 * u * u + 2 * u * t * (128 + 17.0f * s) + t * t * (128 + 34.0f * s), by = 174 * u * u + 2 * u * t * 170 + t * t * 188;
            float dd = sqrtf((x - bx) * (x - bx) + (y - by) * (y - by)), mm = 1 - tzSm(3.0f, 6.0f, dd);
            if (mm > m) m = mm;
        }
    return m;
}

/* ------------------------------------------------------------ rysowanie siatek */
static void tzEmit(float (*P)[TI + 1][3], float (*N)[TI + 1][3], int useMask, int i0, int i1, int textured, RGB8 flat, int cavity)
{
    int i, j, k;
    glBegin(GL_QUADS);
    for (j = 0; j < TJ; j++)
        for (i = i0; i < i1; i++) {
            int jj[4] = { j, j, j + 1, j + 1 }, ii[4] = { i, i + 1, i + 1, i };
            if (useMask && fmaxf(fmaxf(tzM[jj[0]][ii[0]], tzM[jj[1]][ii[1]]), fmaxf(tzM[jj[2]][ii[2]], tzM[jj[3]][ii[3]])) < 0.02f) continue;
            for (k = 0; k < 4; k++) {
                float ao = cavity ? tzAO[jj[k]][ii[k]] : 1.0f;
                if (textured) {
                    glColor3f(powf(ao, 0.8f), powf(ao, 1.2f), powf(ao, 1.5f));
                    glTexCoord2f(tzUV[jj[k]][ii[k]][0], tzUV[jj[k]][ii[k]][1]);
                } else glColor3f(flat.r / 255.0f * powf(ao, 0.8f), flat.g / 255.0f * powf(ao, 1.2f), flat.b / 255.0f * powf(ao, 1.5f));
                if (useMask) glTexCoord2f(tzM[jj[k]][ii[k]], 0);                  /* maska idzie w teksture: shader wycina brzeg wlosow z dokladnoscia do piksela */
                glNormal3fv(N[jj[k]][ii[k]]);
                glVertex3fv(P[jj[k]][ii[k]]);
            }
        }
    glEnd();
}

/* gladka elipsoida z normalnymi (uszy, objetosc wlosow, nos klauna) */
static void tzEll(float cx, float cy, float cz, float rx, float ry, float rz, RGB8 col)
{
    int i, j, k;
    glTexCoord2f(1, 0);                              /* maska 1: nie wycinac */
    for (j = 0; j < 12; j++) {
        glBegin(GL_QUAD_STRIP);
        for (i = 0; i <= 20; i++)
            for (k = 0; k < 2; k++) {
                float a = -PI / 2 + PI * (j + k) / 12.0f, b = 2 * PI * i / 20.0f;
                float dx = cosf(a) * sinf(b), dy = sinf(a), dz = -cosf(a) * cosf(b), nx = dx / rx, ny = dy / ry, nz = dz / rz, l = sqrtf(nx * nx + ny * ny + nz * nz);
                glColor3f(col.r / 255.0f, col.g / 255.0f, col.b / 255.0f);
                glNormal3f(nx / l, ny / l, nz / l);
                glVertex3f(cx + dx * rx, cy + dy * ry, cz + dz * rz);
            }
        glEnd();
    }
}

/* oko: kula, wspolrzedne tekstury to kierunek w plaszczyznie xy (shader liczy z nich promien od osi wzroku) */
static void tzEye(float cx, float cy, float cz, float r, RGB8 iris)
{
    int i, j, k;
    for (j = 0; j < 24; j++) {
        glBegin(GL_QUAD_STRIP);
        for (i = 0; i <= 36; i++)
            for (k = 0; k < 2; k++) {
                float th = PI * (j + k) / 24.0f, ph = 2 * PI * i / 36.0f;
                float dx = sinf(th) * cosf(ph), dy = sinf(th) * sinf(ph), dz = -cosf(th);
                glColor3f(iris.r / 255.0f, iris.g / 255.0f, iris.b / 255.0f);
                glTexCoord2f(dx, dy);
                glNormal3f(dx, dy, dz);
                glVertex3f(cx + dx * r, cy + dy * r, cz + dz * r);
            }
        glEnd();
    }
}

/* obrecz okularow (os z): torus o promieniu R i grubosci r */
static void tzTorus(float cx, float cy, float cz, float R, float r, RGB8 col)
{
    int i, j, k;
    for (i = 0; i < 40; i++) {
        glBegin(GL_QUAD_STRIP);
        for (j = 0; j <= 8; j++)
            for (k = 0; k < 2; k++) {
                float u = 2 * PI * (i + k) / 40.0f, v = 2 * PI * j / 8.0f, cu = cosf(u), su = sinf(u), cv = cosf(v), sv = sinf(v);
                glColor3f(col.r / 255.0f, col.g / 255.0f, col.b / 255.0f);
                glNormal3f(cv * cu, cv * su, sv);
                glVertex3f(cx + (R + r * cv) * cu, cy + (R + r * cv) * su, cz + r * sv);
            }
        glEnd();
    }
}

/* patyk z gladkimi bokami (zauszniki i mostek okularow) */
static void tzRod(V3 a, V3 b, float r, RGB8 col)
{
    V3 d = sub(b, a), u, w;
    float l = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    int i;
    if (l < 1e-6f) return;
    d = mul(d, 1 / l);
    u = fabsf(d.y) < 0.9f ? v3(0, 1, 0) : v3(1, 0, 0);
    w = v3(d.y * u.z - d.z * u.y, d.z * u.x - d.x * u.z, d.x * u.y - d.y * u.x);
    l = sqrtf(w.x * w.x + w.y * w.y + w.z * w.z); w = mul(w, 1 / l);
    u = v3(w.y * d.z - w.z * d.y, w.z * d.x - w.x * d.z, w.x * d.y - w.y * d.x);
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= 8; i++) {
        float t = 2 * PI * i / 8.0f, c = cosf(t), sn = sinf(t);
        V3 n = add(mul(u, c), mul(w, sn));
        glColor3f(col.r / 255.0f, col.g / 255.0f, col.b / 255.0f);
        glNormal3f(n.x, n.y, n.z);
        glVertex3f(a.x + n.x * r, a.y + n.y * r, a.z + n.z * r);
        glVertex3f(b.x + n.x * r, b.y + n.y * r, b.z + n.z * r);
    }
    glEnd();
}

/* powloka wlosow albo zarostu nad skora: maska wybiera, gdzie rosna, grubosc zalezy od maski i szumu */
static void tzShell(const CharDef *c, int beard, RGB8 col)
{
    int i, j, k, any = 0;
    float base = beard ? (c->beard == BE_LONG ? 0.013f : 0.009f) : c->hairStyle == HS_LONG ? 0.012f : c->hairStyle == HS_SIDES ? 0.007f : c->hairStyle == HS_CROWN ? 0.009f : 0.010f;
    for (j = 0; j <= TJ; j++)
        for (i = 0; i <= TI; i++) {
            float lat = -PI / 2 + PI * j / TJ, lon = -PI + 2 * PI * (i % TI) / TI;
            float nx = cosf(lat) * sinf(lon), ny = sinf(lat), nz = -cosf(lat) * cosf(lon);
            float m = beard ? tzBeardMask(c, nx, ny, nz) : tzHairMask(c, nx, ny, nz), t;
            if (j == 0 || j == TJ) m = beard ? 0 : (j == TJ ? m : 0);
            tzM[j][i] = m;
            if (m > 0.1f) any = 1;
            t = base * tzSm(0.15f, 0.85f, m) * (0.75f + 0.5f * tzNoise(nx * 30 + 5, ny * 30 + nz * 30)) * (beard ? 1.0f : 1.0f + 0.35f * fmaxf(ny, 0));
            for (k = 0; k < 3; k++) tzQ[j][i][k] = tzP[j][i][k] + tzN[j][i][k] * t;
        }
    if (!any) return;
    tzNormals(tzQ, tzQN);
    tzEmit(tzQ, tzQN, 1, 0, TI, 0, col, 0);
}

static void tzGlasses(const CharDef *c)
{
    int ex;
    if (!c->glasses) return;                                         /* okulary: dwie obreczki, mostek i zauszniki */
    {
        RGB8 fr = rgb(30, 30, 34);
        float ey = HEAD_Y + 0.0134f, zc = -0.182f, R = 0.029f;
        r2KindCur = 1; r2Mat(0.35f, 0.25f, 0);
        for (ex = -1; ex <= 1; ex += 2) {
            tzTorus(ex * 0.0419f, ey, zc, R, 0.0016f, fr);
            tzRod(v3(ex * (0.0419f + R), ey + 0.002f, zc), v3(ex * 0.1425f, HEAD_Y + 0.006f, -0.03f), 0.0013f, fr);
        }
        tzRod(v3(-0.0419f + R, ey + 0.006f, zc), v3(0.0419f - R, ey + 0.006f, zc), 0.0014f, fr);
    }
}
static int tzMhTry(int id);
static void tzBuild(int id)
{
    const CharDef *c = &CHARS[id];
    FaceP p = tzParams(id);
    RGB8 skin = c->extra == 2 ? rgb(244, 242, 238) : c->skin;
    int i, j, k, ex;
    float eyeR = 0.0185f;
    if (tzMhTry(id)) return;                          /* jest glowa MakeHuman z paczki: nia zastepujemy czaszke, oczy i uszy */
    paintHD = 1; paintFace(c); paintHD = 0;
    tzTex[id] = cvUpload(0);
    for (j = 0; j <= TJ; j++)
        for (i = 0; i <= TI; i++) {
            float lat = -PI / 2 + PI * j / TJ, lon = -PI + 2 * PI * (i % TI) / TI;
            float nx = cosf(lat) * sinf(lon), ny = sinf(lat), nz = -cosf(lat) * cosf(lon);
            float jaw = ny < 0 ? 1.0f + ny * 0.22f : 1.0f, d = tzDisp(&p, nx, ny, nz);
            tzD[j][i] = d;
            tzP[j][i][0] = nx * 0.145f * jaw + nx * d;
            tzP[j][i][1] = HEAD_Y + ny * 0.19f + ny * d;
            tzP[j][i][2] = nz * 0.155f * jaw + nz * d;
            tzUV[j][i][0] = 0.5f - nx * 0.5f; tzUV[j][i][1] = 0.5f - ny * 0.5f;
        }
    tzNormals(tzP, tzN);
    for (j = 0; j <= TJ; j++)                       /* zaciemnienie we wglebieniach: srednia sasiadow wyzej niz punkt */
        for (i = 0; i <= TI; i++) {
            int i0 = (i + TI - 1) % TI, i1 = (i + 1) % TI, j0 = j > 0 ? j - 1 : j, j1 = j < TJ ? j + 1 : j;
            float avg = (tzD[j][i0] + tzD[j][i1] + tzD[j0][i] + tzD[j1][i]) * 0.25f;
            tzAO[j][i] = 1 - clampf((avg - tzD[j][i]) / 0.006f, 0, 1) * 0.55f;
        }
    tzList[id] = glGenLists(1);
    glNewList(tzList[id], GL_COMPILE);
    r2KindCur = 2; r2Mat(0.5f, 0, 0);
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tzTex[id]);
    tzEmit(tzP, tzN, 0, TI / 2 - TF, TI / 2 + TF, 1, skin, 1);
    glDisable(GL_TEXTURE_2D);
    tzEmit(tzP, tzN, 0, 0, TI / 2 - TF, 0, skin, 1);
    tzEmit(tzP, tzN, 0, TI / 2 + TF, TI, 0, skin, 1);
    if (c->hat != H_VEIL && c->hairStyle != HS_LONG) {              /* uszy */
        tzEll(-0.146f, HEAD_Y, 0.005f, 0.018f, 0.040f, 0.028f, skin);
        tzEll(0.146f, HEAD_Y, 0.005f, 0.018f, 0.040f, 0.028f, skin);
    }
    if (c->extra == 2) { r2Mat(0.3f, 0, 0); tzEll(0, HEAD_Y - 0.025f, -0.185f, 0.034f, 0.034f, 0.034f, rgb(225, 25, 40)); r2Mat(0.5f, 0, 0); }
    r2KindCur = 4; r2Mat(0.1f, 0, 0);                                /* oczy */
    for (ex = -1; ex <= 1; ex += 2) {
        float nx = 0.289f, ny = 0.0703f, nz = -sqrtf(1 - nx * nx - ny * ny), jaw = 1.0f;
        tzEye(ex * nx * 0.145f * jaw, HEAD_Y + ny * 0.19f, nz * 0.155f * jaw + eyeR - 0.0008f, eyeR, c->extra == 2 ? rgb(60, 110, 200) : c->eyes);
    }
    tzGlasses(c);
    r2KindCur = 3; r2Mat(0.5f, 0, 0);                                /* wlosy i zarost */
    if (c->hairStyle != HS_BALD) tzShell(c, 0, c->hair);
    if (c->beard >= BE_MOUSTACHE) tzShell(c, 1, tint(c->hair, 0.95f));
    if (c->hairStyle == HS_LONG) {
        tzEll(0, HEAD_Y - 0.06f, 0.075f, 0.165f, 0.22f, 0.095f, c->hair);
        tzEll(-0.138f, HEAD_Y - 0.09f, 0.025f, 0.040f, 0.15f, 0.055f, c->hair);
        tzEll(0.138f, HEAD_Y - 0.09f, 0.025f, 0.040f, 0.15f, 0.055f, c->hair);
    }
    if (c->beard == BE_LONG) tzEll(0, HEAD_Y - 0.19f, -0.085f, 0.075f, 0.10f, 0.045f, tint(c->hair, 0.95f));
    r2KindCur = 0; r2Mat(1.0f, 0, 0);
    glEndList();
    (void)k;
}

static int drawFaceHD(int id)
{
    if (!tzList[id]) tzBuild(id);
    glCallList(tzList[id]);
    return 1;
}

static void tzEnsure(int id) { if (id >= 0 && id < NCHAR && !tzList[id]) tzBuild(id); }     /* przed kompilacja listy, w ktorej glowa ma byc wywolana (listy nie zagniezdzaja budowy) */


/* ---------------------------------------------------------------- glowy z MakeHuman (glTF, patrz gltf.h i tools/glowy)
   Skora i oczy z siatki MakeHuman (prawdziwa anatomia: nozdrza, wargi, powieki, uszy). Z naszego kodu zostaja: skora w shaderze, oczy,
   wlosy, brwi i zarost jako powloki wyliczane z maski, makijaz na teksturze, okulary. Siatka jest wypieczona w ukladzie glowy gry (gltfBakeHead). */
static const unsigned char *(*tzMhGet)(int id, size_t *size);     /* zrodlo plikow .glb glow (NULL: tylko glowy proceduralne) */

typedef struct { int nv, nt; float *p, *n; unsigned *t; } TzMesh;
static void tzMeshFree(TzMesh *m) { free(m->p); free(m->n); free(m->t); memset(m, 0, sizeof *m); }
static TzMesh tzSubdiv(const TzMesh *in)                           /* jeden poziom podzialu trojkatow w polowie krawedzi */
{
    TzMesh o; int cap = 1, i, e; unsigned *ha, *hb, *hm;
    while (cap < in->nt * 8) cap <<= 1;
    ha = (unsigned *)malloc((size_t)cap * 4); hb = (unsigned *)malloc((size_t)cap * 4); hm = (unsigned *)malloc((size_t)cap * 4);
    memset(ha, 0xff, (size_t)cap * 4);
    o.nv = in->nv; o.nt = in->nt * 4;
    o.p = (float *)malloc((size_t)(in->nv + in->nt * 3) * 3 * sizeof(float)); o.n = (float *)malloc((size_t)(in->nv + in->nt * 3) * 3 * sizeof(float));
    o.t = (unsigned *)malloc((size_t)o.nt * 3 * sizeof(unsigned));
    memcpy(o.p, in->p, (size_t)in->nv * 3 * sizeof(float)); memcpy(o.n, in->n, (size_t)in->nv * 3 * sizeof(float));
    for (i = 0; i < in->nt; i++) {
        unsigned v[3] = { in->t[i * 3], in->t[i * 3 + 1], in->t[i * 3 + 2] }, m[3];
        for (e = 0; e < 3; e++) {
            unsigned a = v[e], b = v[(e + 1) % 3], lo = a < b ? a : b, hi = a < b ? b : a, h = (lo * 73856093u ^ hi * 19349663u) & (unsigned)(cap - 1);
            while (ha[h] != 0xffffffffu && !(ha[h] == lo && hb[h] == hi)) h = (h + 1) & (unsigned)(cap - 1);
            if (ha[h] == 0xffffffffu) {
                int k; float l, nn[3];
                ha[h] = lo; hb[h] = hi; hm[h] = (unsigned)o.nv;
                for (k = 0; k < 3; k++) { o.p[o.nv * 3 + k] = (in->p[lo * 3 + k] + in->p[hi * 3 + k]) * 0.5f; nn[k] = in->n[lo * 3 + k] + in->n[hi * 3 + k]; }
                l = sqrtf(nn[0] * nn[0] + nn[1] * nn[1] + nn[2] * nn[2]); if (l < 1e-6f) l = 1;
                for (k = 0; k < 3; k++) o.n[o.nv * 3 + k] = nn[k] / l;
                o.nv++;
            }
            m[e] = hm[h];
        }
        { unsigned *t = o.t + i * 12;
          t[0] = v[0]; t[1] = m[0]; t[2] = m[2];  t[3] = m[0]; t[4] = v[1]; t[5] = m[1];
          t[6] = m[2]; t[7] = m[1]; t[8] = v[2];  t[9] = m[0]; t[10] = m[1]; t[11] = m[2]; }
    }
    free(ha); free(hb); free(hm);
    return o;
}

static float tzBrowMask(const CharDef *c, const float *p, float eyeY)
{
    float ax = fabsf(p[0]), t = (ax - 0.010f) / 0.072f, yc, hw, m;
    if (t < -0.05f || t > 1.1f || p[2] > -0.04f) return 0;
    t = clampf(t, 0, 1.05f);
    yc = eyeY + 0.024f + 0.018f * (t * (1.4f - 0.9f * t));
    hw = 0.0088f * (1 - 0.45f * t) * (c->female ? 0.72f : 1.0f) * (c->extra == 4 ? 1.25f : 1.0f);
    m = (1 - tzSm(hw * 0.5f, hw, fabsf(p[1] - yc))) * tzSm(0.0f, 0.10f, t) * (1 - tzSm(0.82f, 1.04f, t));
    return m;
}

/* emituje trojkaty powloki (maska w teksturze, grubosc z maski) */
static void tzMhShell(const CharDef *c, const TzMesh *m, int kind, RGB8 col, float base, float eyeY)
{
    float *M = (float *)malloc((size_t)m->nv * sizeof(float)), *Q = (float *)malloc((size_t)m->nv * 3 * sizeof(float));
    int v, i, any = 0;
    for (v = 0; v < m->nv; v++) {
        const float *p = m->p + v * 3, *n = m->n + v * 3;
        float dx = p[0] / 0.145f, dy = (p[1] - HEAD_Y) / 0.19f, dz = p[2] / 0.155f, l = sqrtf(dx * dx + dy * dy + dz * dz), mk, t;
        if (l < 1e-5f) l = 1;
        dx /= l; dy /= l; dz /= l;
        mk = kind == 0 ? tzHairMask(c, dx, dy, dz) : kind == 1 ? tzBeardMask(c, dx, dy, dz) : tzBrowMask(c, p, eyeY);
        M[v] = mk; if (mk > 0.1f) any = 1;
        t = base * tzSm(0.15f, 0.85f, mk) * (0.75f + 0.5f * tzNoise(dx * 30 + 5, dy * 30 + dz * 30)) * (kind == 0 ? 1.0f + 0.35f * fmaxf(dy, 0) : 1.0f);
        Q[v * 3] = p[0] + n[0] * t; Q[v * 3 + 1] = p[1] + n[1] * t; Q[v * 3 + 2] = p[2] + n[2] * t;
    }
    if (any) {
        glBegin(GL_TRIANGLES);
        for (i = 0; i < m->nt; i++) {
            unsigned a = m->t[i * 3], b = m->t[i * 3 + 1], d = m->t[i * 3 + 2];
            int k;
            if (fmaxf(fmaxf(M[a], M[b]), M[d]) < 0.02f) continue;
            for (k = 0; k < 3; k++) {
                unsigned vv = k == 0 ? a : k == 1 ? b : d;
                glColor3f(col.r / 255.0f, col.g / 255.0f, col.b / 255.0f);
                glTexCoord2f(M[vv], 0);
                glNormal3fv(m->n + vv * 3);
                glVertex3fv(Q + vv * 3);
            }
        }
        glEnd();
    }
    free(M); free(Q);
}

static int tzMhTry(int id)
{
    const CharDef *c = &CHARS[id];
    RGB8 skin = c->extra == 2 ? rgb(244, 242, 238) : c->skin;
    const unsigned char *data; size_t sz; GModel *g; GPrim *sk = 0, *ey = 0;
    int i, v, side;
    float *vc, *avg, eyeC[2][3], eyeR[2], lipT[3], eyeY = HEAD_Y + 0.0134f;
    int *cnt, *front;
    if (!tzMhGet || !(data = tzMhGet(id, &sz))) return 0;
    g = gltfLoad(data, sz);
    if (!g) return 0;
    gltfBakeHead(g, HEAD_Y, 1.10f);
    for (i = 0; i < g->npr; i++) { int k = g->mat[g->pr[i].mat].kind; if (k == 2 && !sk) sk = &g->pr[i]; if (k == 4 && !ey) ey = &g->pr[i]; }
    if (!sk || !ey) { gltfFree(g); return 0; }
        /* oczy: srodki i promienie (po wypieczeniu) */
    for (side = 0; side < 2; side++) {
        float sx = 0, sy = 0, sz2 = 0, y0 = 1e9f, y1 = -1e9f; int n = 0;
        for (v = 0; v < ey->nv; v++) if ((ey->p0[v * 3] > 0) == side) { sx += ey->p0[v * 3]; sy += ey->p0[v * 3 + 1]; sz2 += ey->p0[v * 3 + 2]; n++;
            if (ey->p0[v * 3 + 1] < y0) y0 = ey->p0[v * 3 + 1]; if (ey->p0[v * 3 + 1] > y1) y1 = ey->p0[v * 3 + 1]; }
        if (n) { sx /= n; sy /= n; sz2 /= n; }
        { float mx = (y1 - y0) * 0.5f;         eyeC[side][0] = sx; eyeC[side][1] = sy; eyeC[side][2] = sz2; eyeR[side] = mx; }
    }
    if (c->extra == 3) { lipT[0] = 0.92f; lipT[1] = 0.14f; lipT[2] = 0.24f; }
    else if (c->female) { lipT[0] = 0.86f; lipT[1] = 0.46f; lipT[2] = 0.52f; }
    else { lipT[0] = 1.0f; lipT[1] = 0.66f; lipT[2] = 0.64f; }
    /* kolor wierzcholka skory: zaciemnienie we wglebieniach, wargi, brzegi powiek */
    vc = (float *)malloc((size_t)sk->nv * 3 * sizeof(float)); avg = (float *)calloc((size_t)sk->nv * 3, sizeof(float)); cnt = (int *)calloc((size_t)sk->nv, sizeof(int));
    front = (int *)calloc((size_t)sk->nv, sizeof(int));
    for (i = 0; i < sk->ni / 3; i++) {
        unsigned a = sk->idx[i * 3], b = sk->idx[i * 3 + 1], d = sk->idx[i * 3 + 2], q[3] = { a, b, d };
        int k, e;
        for (k = 0; k < 3; k++) for (e = 0; e < 3; e++) if (e != k) { int w; for (w = 0; w < 3; w++) avg[q[k] * 3 + w] += sk->p0[q[e] * 3 + w]; cnt[q[k]]++; }
    }
    for (v = 0; v < sk->nv; v++) {
        const float *p = sk->p0 + v * 3, *n = sk->n0 + v * 3;
        float cav = 0, ao, lip, lid = 1, g1 = sk->col ? sk->col[v * 3 + 1] : 1.0f, dx, dy, dz, l, hyp;
        if (cnt[v]) cav = ((avg[v * 3] / cnt[v] - p[0]) * n[0] + (avg[v * 3 + 1] / cnt[v] - p[1]) * n[1] + (avg[v * 3 + 2] / cnt[v] - p[2]) * n[2]);
        ao = 1 - clampf(cav / 0.0035f, 0, 1) * 0.42f;
        lip = clampf((1 - g1) / 0.42f, 0, 1);
        for (side = 0; side < 2; side++) {
            float ddx = p[0] - eyeC[side][0], ddy = p[1] - eyeC[side][1], ddz = p[2] - eyeC[side][2], d = sqrtf(ddx * ddx + ddy * ddy + ddz * ddz);
            if (eyeR[side] > 0 && d < eyeR[side] * 1.7f) lid = fminf(lid, 1 - 0.34f * (1 - tzSm(eyeR[side] * 1.05f, eyeR[side] * 1.7f, d)));
        }
        vc[v * 3]     = powf(ao * lid, 0.8f)  * (1 + (lipT[0] - 1) * lip);
        vc[v * 3 + 1] = powf(ao * lid, 1.2f)  * (1 + (lipT[1] - 1) * lip);
        vc[v * 3 + 2] = powf(ao * lid, 1.5f)  * (1 + (lipT[2] - 1) * lip);
        dx = p[0] / 0.145f; dy = (p[1] - HEAD_Y) / 0.19f; dz = p[2] / 0.155f; l = sqrtf(dx * dx + dy * dy + dz * dz); if (l < 1e-5f) l = 1;
        dx /= l; dy /= l; dz /= l; hyp = sqrtf(dx * dx + dz * dz);
        front[v] = dz < 0.156f * hyp && dy > -0.9f;
        sk->uv[v * 2] = 0.5f - dx * 0.5f; sk->uv[v * 2 + 1] = 0.5f - dy * 0.5f;
    }
    paintHD = 2; paintFace(c); paintHD = 0;
    tzTex[id] = cvUpload(0);
    tzList[id] = glGenLists(1);
    glNewList(tzList[id], GL_COMPILE);
    r2KindCur = 2; r2Mat(0.5f, 0, 0);
    for (side = 1; side >= 0; side--) {                              /* 1: front z tekstura twarzy, 0: reszta w kolorze skory */
        int t;
        if (side) { glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tzTex[id]); }
        glBegin(GL_TRIANGLES);
        for (t = 0; t < sk->ni / 3; t++) {
            unsigned q[3] = { sk->idx[t * 3], sk->idx[t * 3 + 1], sk->idx[t * 3 + 2] };
            int k, f = front[q[0]] && front[q[1]] && front[q[2]];
            if (f != side) continue;
            for (k = 0; k < 3; k++) {
                const float *w = vc + q[k] * 3;
                if (side) { glColor3f(w[0], w[1], w[2]); glTexCoord2f(sk->uv[q[k] * 2], sk->uv[q[k] * 2 + 1]); }
                else glColor3f(skin.r / 255.0f * w[0], skin.g / 255.0f * w[1], skin.b / 255.0f * w[2]);
                glNormal3fv(sk->n0 + q[k] * 3);
                glVertex3fv(sk->p0 + q[k] * 3);
            }
        }
        glEnd();
        if (side) glDisable(GL_TEXTURE_2D);
    }
    if (c->extra == 2) { r2Mat(0.3f, 0, 0); tzEll(0, HEAD_Y - 0.025f, -0.185f, 0.034f, 0.034f, 0.034f, rgb(225, 25, 40)); r2Mat(0.5f, 0, 0); }
    r2KindCur = 4; r2Mat(0.1f, 0, 0);                                /* oczy: kolor teczowki w kolorze wierzcholka, uv = kierunek lokalny */
    {
        RGB8 ic = c->extra == 2 ? rgb(60, 110, 200) : c->eyes; int t;
        glBegin(GL_TRIANGLES);
        for (t = 0; t < ey->ni / 3; t++) {
            int k;
            for (k = 0; k < 3; k++) {
                unsigned q = ey->idx[t * 3 + k];
                glColor3f(ic.r / 255.0f, ic.g / 255.0f, ic.b / 255.0f);
                glTexCoord2f(ey->uv[q * 2], ey->uv[q * 2 + 1]);
                glNormal3fv(ey->n0 + q * 3);
                glVertex3fv(ey->p0 + q * 3);
            }
        }
        glEnd();
    }
    tzGlasses(c);
    r2KindCur = 3; r2Mat(0.5f, 0, 0);                                /* wlosy, brwi i zarost jako powloki */
    {
        TzMesh m0, m1, m2; float hairBase;
        m0.nv = sk->nv; m0.nt = sk->ni / 3; m0.p = (float *)malloc((size_t)m0.nv * 12); m0.n = (float *)malloc((size_t)m0.nv * 12); m0.t = (unsigned *)malloc((size_t)sk->ni * 4);
        memcpy(m0.p, sk->p0, (size_t)m0.nv * 12); memcpy(m0.n, sk->n0, (size_t)m0.nv * 12); memcpy(m0.t, sk->idx, (size_t)sk->ni * 4);
        m1 = tzSubdiv(&m0);
        hairBase = c->hairStyle == HS_LONG ? 0.012f : c->hairStyle == HS_SIDES ? 0.007f : c->hairStyle == HS_CROWN ? 0.009f : 0.010f;
        if (c->hairStyle != HS_BALD) tzMhShell(c, &m1, 0, c->hair, hairBase, eyeY);
        if (c->beard >= BE_MOUSTACHE) tzMhShell(c, &m1, 1, tint(c->hair, 0.95f), c->beard == BE_LONG ? 0.013f : 0.009f, eyeY);
        if (c->extra != 2) { m2 = tzSubdiv(&m1); tzMhShell(c, &m2, 2, tint(c->hair, 0.85f), 0.0042f, eyeY); tzMeshFree(&m2); }
        tzMeshFree(&m0); tzMeshFree(&m1);
    }
    if (c->hairStyle == HS_LONG) {
        tzEll(0, HEAD_Y - 0.06f, 0.075f, 0.165f, 0.22f, 0.095f, c->hair);
        tzEll(-0.138f, HEAD_Y - 0.09f, 0.025f, 0.040f, 0.15f, 0.055f, c->hair);
        tzEll(0.138f, HEAD_Y - 0.09f, 0.025f, 0.040f, 0.15f, 0.055f, c->hair);
    }
    if (c->beard == BE_LONG) tzEll(0, HEAD_Y - 0.19f, -0.085f, 0.075f, 0.10f, 0.045f, tint(c->hair, 0.95f));
    r2KindCur = 0; r2Mat(1.0f, 0, 0);
    glEndList();
    free(vc); free(avg); free(cnt); free(front);
    gltfFree(g);
    return 1;
}
