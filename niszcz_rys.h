/* niszcz_rys.h - modele zniszczalnych przedmiotow map (patrz niszcz.h). Wlaczany po swiat.h i postacie.h.
 *
 * Model stoi na podlodze w (0,0,0), przod do +z; przedmioty na scianie maja tyl w z = 0 (przylegaja do sciany),
 * drzwi lezą w poprzek przejscia (os x). dm: 0..1 jak bardzo uszkodzone (pekniecia), t: czas (ruch), broken: pozostalosci.
 * Szyby rysuja sie jako ramka i jasne pasy odbic, zeby przez nie bylo widac, co jest w srodku. */

static RGB8 dtn(RGB8 c, float f) { return tint(c, f); }
static void dbx(float x, float y, float z, float w, float h, float d, RGB8 c) { sbox(x, y + h / 2, z, w, h, d, c); }
static void dcy(float x, float y, float z, float r0, float r1, float h, RGB8 c) { tube(v3(x, y, z), v3(x, y + h, z), r0, r1, c, 14); }
static void dzy(float x, float y, float z, float r0, float r1, float len_, RGB8 c) { tube(v3(x, y, z), v3(x, y, z + len_), r0, r1, c, 14); }   /* walec w osi z */
static void dxy(float x, float y, float z, float r0, float r1, float len_, RGB8 c) { tube(v3(x, y, z), v3(x + len_, y, z), r0, r1, c, 14); }   /* walec w osi x */
static void drd(float x0, float y0, float z0, float x1, float y1, float z1, float r, RGB8 c) { tube(v3(x0, y0, z0), v3(x1, y1, z1), r, r, c, 7); }
static void dbl(float x, float y, float z, float rx, float ry, float rz, RGB8 c) { ellipsoid(x, y, z, rx, ry, rz, c); }
static float dh(int a, int b) { return hashf(a, b); }

/* pekniecia na plaszczyznie z = zz: od srodka (cx, cy) promieniscie, im bardziej uszkodzone, tym wiecej i dluzsze */
static void dcracks(float cx, float cy, float zz, float hw, float hh, float frac, RGB8 col, int seed)
{
    int n = (int)(frac * 8.0f + 0.3f), i;
    for (i = 0; i < n; i++) {
        float a = dh(i, seed) * 2 * PI, r = (0.35f + 0.65f * dh(i, seed + 7)) * (0.3f + frac * 0.7f);
        float ex = clampf(cx + cosf(a) * hw * r * 1.4f, cx - hw, cx + hw), ey = clampf(cy + sinf(a) * hh * r * 1.4f, cy - hh, cy + hh);
        drd(cx, cy, zz, ex, ey, zz, 0.007f + 0.004f * (i & 1), col);
        if (frac > 0.5f && (i & 1)) drd(ex, ey, zz, ex + (dh(i, seed + 3) - 0.5f) * 0.3f, ey + (dh(i, seed + 4) - 0.5f) * 0.3f, zz, 0.005f, col);
    }
}

/* jasne pasy odbicia na szkle */
static void dglare(float cx, float cy, float zz, float w, float h, RGB8 glass)
{
    RGB8 g = dtn(glass, 1.22f);
    drd(cx - w * 0.30f, cy - h * 0.15f, zz, cx - w * 0.05f, cy + h * 0.40f, zz, 0.035f, g);
    drd(cx - w * 0.05f, cy - h * 0.30f, zz, cx + w * 0.18f, cy + h * 0.20f, zz, 0.018f, g);
}

/* ------------------------------------------------------------ okna, drzwi, neon (na scianie i w przejsciu) */
static void modelWall(const DestDef *D, float dm, int broken, float t, int seed)
{
    RGB8 ca = hexc(D->a), cb = hexc(D->b), cc = hexc(D->c), dark = rgb(22, 24, 30), white = rgb(236, 244, 250);
    float W = D->w, H = D->h, y = D->y0, f = 0.08f, ih = H - 2 * f;
    int i;
    switch (D->shape) {
    case SH_WINDOW: {
        dbx(0, y + f, 0.02f, W - 2 * f, ih, 0.02f, dark);                                       /* ciemny pokoj za szyba */
        dbx(0, y - 0.05f, 0.15f, W + 0.2f, 0.06f, 0.30f, dtn(ca, 0.9f));                        /* parapet */
        dbx(0, y, 0.07f, W, f, 0.14f, ca); dbx(0, y + H - f, 0.07f, W, f, 0.14f, ca);
        dbx(-W / 2 + f / 2, y + f, 0.07f, f, ih, 0.14f, ca); dbx(W / 2 - f / 2, y + f, 0.07f, f, ih, 0.14f, ca);
        if (D->var == 1) {                                                                        /* firanka */
            dbx(0, y + H - 0.02f, 0.12f, W + 0.1f, 0.03f, 0.04f, dtn(ca, 0.7f));
            for (i = 0; i < 5; i++) {
                float s = 0.9f + 0.2f * (i & 1);
                dbx(-W / 2 + f + 0.05f + i * 0.055f, y + f + 0.12f, 0.12f + (i & 1) * 0.015f, 0.05f, ih - 0.12f, 0.03f, dtn(cc, s));
                dbx(W / 2 - f - 0.05f - i * 0.055f, y + f + 0.12f, 0.12f + (i & 1) * 0.015f, 0.05f, ih - 0.12f, 0.03f, dtn(cc, s));
            }
        }
        if (D->var == 2) for (i = 0; i < 6; i++) drd(-W / 2 + 0.12f + i * (W - 0.24f) / 5, y - 0.02f, 0.16f, -W / 2 + 0.12f + i * (W - 0.24f) / 5, y + H + 0.02f, 0.16f, 0.014f, cc);
        if (!broken) {
            dbx(0, y + f, 0.045f, W - 2 * f, ih * 0.5f, 0.012f, dtn(cb, 0.88f)); dbx(0, y + f + ih * 0.5f, 0.045f, W - 2 * f, ih * 0.5f, 0.012f, cb);
            if (D->var != 3) { dbx(0, y + f, 0.08f, 0.04f, ih, 0.04f, ca); dbx(0, y + H / 2 - 0.02f, 0.08f, W - 2 * f, 0.04f, 0.04f, ca); }
            dglare(0, y + H / 2, 0.056f, W - 2 * f, ih, cb);
            if (D->var == 3) {                                                                    /* naklejka PROMOCJA */
                dbx(0, y + H * 0.55f, 0.062f, W - 2 * f, 0.20f, 0.01f, cc);
                for (i = 0; i < 6; i++) dbx(-0.45f + i * 0.18f, y + H * 0.55f + 0.05f, 0.07f, 0.10f, 0.10f, 0.008f, white);
                dbl(W * 0.25f, y + H * 0.22f, 0.065f, 0.20f, 0.20f, 0.008f, rgb(250, 220, 40));
                dbx(W * 0.25f - 0.10f, y + H * 0.22f - 0.03f, 0.07f, 0.20f, 0.06f, 0.008f, cc);
            }
            dcracks(W * 0.1f, y + H * 0.5f, 0.058f, W * 0.45f, ih * 0.45f, dm, white, seed);
        } else {
            for (i = 0; i < 9; i++) {                                                              /* zeby szkla w ramie */
                float x = -W / 2 + f + 0.06f + i * (W - 2 * f - 0.12f) / 8, hgt = 0.08f + 0.2f * dh(i, seed);
                drd(x, y + f, 0.055f, x + (dh(i, 5) - 0.5f) * 0.1f, y + f + hgt, 0.06f, 0.012f, cb);
                drd(x, y + H - f, 0.055f, x + 0.05f, y + H - f - hgt * 0.7f, 0.06f, 0.012f, cb);
            }
        }
        break;
    }
    case SH_PORTHOLE: {
        float r = W / 2;
        dbl(0, y + r, 0.03f, r * 0.82f, r * 0.82f, 0.02f, dark);
        for (i = 0; i < 14; i++) {
            float a = i * 2 * PI / 14, b = (i + 1) * 2 * PI / 14;
            drd(cosf(a) * r, y + r + sinf(a) * r, 0.08f, cosf(b) * r, y + r + sinf(b) * r, 0.08f, 0.06f, ca);
            dbl(cosf(a) * (r + 0.02f), y + r + sinf(a) * (r + 0.02f), 0.12f, 0.03f, 0.03f, 0.03f, dtn(ca, 1.3f));
        }
        if (!broken) {
            dbl(0, y + r, 0.05f, r * 0.84f, r * 0.84f, 0.015f, cb);
            dglare(0, y + r, 0.07f, r * 1.2f, r * 1.2f, cb);
            dcracks(0, y + r, 0.075f, r * 0.7f, r * 0.7f, dm, white, seed);
        } else for (i = 0; i < 7; i++) { float a = i * 0.9f + 0.3f; drd(cosf(a) * r * 0.82f, y + r + sinf(a) * r * 0.82f, 0.06f, cosf(a) * r * 0.5f, y + r + sinf(a) * r * 0.5f, 0.07f, 0.012f, cb); }
        break;
    }
    case SH_STAINED: {
        static const unsigned PAL[6] = { 0xd04a4a, 0x3a7ad0, 0xe0b030, 0x3aa04a, 0x8a4ab0, 0xe07a30 };
        dbx(0, y + 0.0f, 0.07f, W + 0.2f, 0.07f, 0.16f, dtn(ca, 0.9f));
        if (D->var == 0) {                                                                        /* okno ze stozkowym szczytem */
            int rows = 7, cols = 3;
            float cw = (W - 0.1f) / cols, rh = (H - 0.5f) / rows;
            dbx(0, y + 0.07f, 0.03f, W, H - 0.2f, 0.02f, dark);
            for (i = 0; i < rows * cols; i++) {
                int rr = i / cols, cx = i % cols;
                float x = -W / 2 + 0.05f + cw * (cx + 0.5f), yy = y + 0.1f + rr * rh;
                if (!broken || dh(i, seed) < 0.18f) dbx(x, yy, 0.05f, cw - 0.04f, rh - 0.04f, 0.015f, hexc(PAL[(i * 5 + rr) % 6]));
            }
            for (i = 0; i < 3; i++) { float w = W - 0.1f - i * 0.30f; if (!broken || i == 0) dbx(0, y + H - 0.5f + i * 0.16f, 0.05f, w, 0.15f, 0.015f, hexc(PAL[(i + 1) * 2 % 6])); }
            dbx(0, y + H - 0.02f, 0.06f, 0.08f, 0.02f, 0.03f, ca);
            for (i = -1; i <= 1; i += 2) dbx(i * (W / 2), y + 0.07f, 0.07f, 0.07f, H - 0.4f, 0.16f, ca);
            dbx(0, y + H - 0.36f, 0.07f, 0.4f, 0.4f, 0.16f, dtn(ca, 0.95f));
            for (i = 0; i < 3; i++) dbx(0, y + H - 0.22f + i * 0.08f, 0.09f, 0.18f - i * 0.05f, 0.06f, 0.14f, dtn(ca, 0.85f));
            dcracks(0, y + H * 0.45f, 0.062f, W * 0.45f, H * 0.4f, dm, rgb(40, 30, 30), seed);
        } else {                                                                                  /* rozeta */
            float r = W / 2;
            dbl(0, y + r, 0.03f, r, r, 0.02f, dark);
            if (!broken) {
                dbl(0, y + r, 0.055f, r * 0.17f, r * 0.17f, 0.012f, hexc(PAL[2]));
                for (i = 0; i < 8; i++) { float a = i * PI / 4; dbl(cosf(a) * r * 0.46f, y + r + sinf(a) * r * 0.46f, 0.055f, r * 0.22f, r * 0.22f, 0.012f, hexc(PAL[i % 6])); }
                for (i = 0; i < 16; i++) { float a = i * PI / 8; dbl(cosf(a) * r * 0.82f, y + r + sinf(a) * r * 0.82f, 0.055f, r * 0.12f, r * 0.12f, 0.012f, hexc(PAL[(i * 3) % 6])); }
                for (i = 0; i < 8; i++) { float a = i * PI / 4; drd(0, y + r, 0.065f, cosf(a) * r * 0.95f, y + r + sinf(a) * r * 0.95f, 0.065f, 0.012f, dtn(ca, 0.8f)); }
                dcracks(0, y + r, 0.07f, r * 0.8f, r * 0.8f, dm, rgb(40, 30, 30), seed);
            } else for (i = 0; i < 5; i++) { float a = dh(i, seed) * 6.28f; dbl(cosf(a) * r * 0.85f, y + r + sinf(a) * r * 0.85f, 0.055f, r * 0.1f, r * 0.1f, 0.012f, hexc(PAL[i % 6])); }
            for (i = 0; i < 20; i++) {
                float a = i * 2 * PI / 20, b = (i + 1) * 2 * PI / 20;
                drd(cosf(a) * r, y + r + sinf(a) * r, 0.08f, cosf(b) * r, y + r + sinf(b) * r, 0.08f, 0.055f, ca);
            }
        }
        break;
    }
    case SH_DOOR: {
        float hw = W / 2, lh = H - 0.12f;
        dbx(0, H - 0.1f, 0, W, 0.1f, 0.22f, dtn(ca, 0.8f));
        dbx(-hw + 0.04f, 0, 0, 0.08f, H, 0.22f, dtn(ca, 0.8f)); dbx(hw - 0.04f, 0, 0, 0.08f, H, 0.22f, dtn(ca, 0.8f));
        if (broken) {                                                                             /* sama rama i wiszace drzazgi */
            for (i = 0; i < 7; i++) { float x = -hw + 0.12f + i * 0.28f; drd(x, H - 0.1f, 0.0f, x + (dh(i, 3) - 0.5f) * 0.1f, H - 0.1f - 0.15f - 0.35f * dh(i, seed), 0.02f, 0.02f, cb); }
            for (i = 0; i < 3; i++) dbx(-hw + 0.08f, 0.22f + i * 0.9f, 0.0f, 0.06f, 0.12f, 0.1f, dtn(cc, 0.8f));
            break;
        }
        switch (D->var) {
        case 0: case 6:                                                                           /* drewniane: plyciny albo deski */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.08f, cb);
            if (D->var == 0) for (i = 0; i < 4; i++) { int c = i & 1, r = i >> 1; dbx(-0.42f + c * 0.84f, 0.2f + r * 1.0f, 0.045f, 0.6f, 0.8f, 0.02f, dtn(cb, 0.8f)); dbx(-0.42f + c * 0.84f, 0.26f + r * 1.0f, 0.05f, 0.46f, 0.68f, 0.02f, dtn(cb, 1.1f)); }
            else { for (i = 0; i < 8; i++) dbx(-0.77f + i * 0.22f, 0.02f, 0.045f, 0.02f, lh - 0.02f, 0.01f, dtn(cb, 0.6f)); drd(-0.8f, 0.2f, 0.06f, 0.8f, lh - 0.2f, 0.06f, 0.07f, dtn(cb, 0.8f)); }
            dbx(0.62f, 1.05f, 0.07f, 0.12f, 0.04f, 0.07f, cc); dbl(0.66f, 1.07f, 0.12f, 0.05f, 0.05f, 0.05f, cc);
            for (i = 0; i < 3; i++) dbx(-hw + 0.1f, 0.25f + i * 0.9f, 0.05f, 0.08f, 0.14f, 0.05f, dtn(cc, 0.6f));
            dcracks(0, 1.2f, 0.06f, 0.7f, 1.0f, dm, rgb(30, 22, 16), seed);
            break;
        case 1:                                                                                   /* przeszklone: rama i dwie tafle */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.07f, ca);
            dbx(0, 0.25f, 0.04f, W - 0.45f, 0.9f, 0.02f, dtn(cb, 0.9f)); dbx(0, 1.30f, 0.04f, W - 0.45f, lh - 1.42f, 0.02f, cb);
            dglare(0, 0.7f, 0.06f, 1.3f, 0.9f, cb); dglare(0, 1.85f, 0.06f, 1.3f, 0.6f, cb);
            dbx(0.6f, 0.95f, 0.07f, 0.04f, 0.5f, 0.06f, cc);
            dcracks(0, 1.1f, 0.065f, 0.75f, 1.0f, dm, white, seed);
            break;
        case 2:                                                                                   /* cela: stal, okienko z pretami, wizjer */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.09f, cb);
            for (i = 0; i < 5; i++) dbx(0, 0.15f + i * 0.5f, 0.05f, W - 0.3f, 0.05f, 0.02f, dtn(cb, 0.75f));
            dbx(0, 1.55f, 0.055f, 0.5f, 0.45f, 0.02f, dark);
            for (i = 0; i < 4; i++) drd(-0.18f + i * 0.12f, 1.52f, 0.075f, -0.18f + i * 0.12f, 2.02f, 0.075f, 0.014f, cc);
            dbx(0.55f, 0.95f, 0.06f, 0.14f, 0.2f, 0.04f, cc); dbx(0, 0.75f, 0.06f, 0.5f, 0.1f, 0.03f, dark);
            dbx(-0.55f, 1.95f, 0.06f, 0.2f, 0.12f, 0.02f, rgb(230, 230, 220));
            dcracks(0, 1.1f, 0.07f, 0.7f, 1.0f, dm, dark, seed);
            break;
        case 3:                                                                                   /* shoji: papier w kratce */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.04f, cb);
            for (i = 0; i < 5; i++) dbx(-0.64f + i * 0.32f, 0.02f, 0.03f, 0.03f, lh - 0.02f, 0.03f, ca);
            for (i = 0; i < 8; i++) dbx(0, 0.02f + i * (lh - 0.05f) / 7, 0.03f, W - 0.16f, 0.03f, 0.03f, ca);
            dbx(0.7f, 0.95f, 0.06f, 0.06f, 0.14f, 0.03f, cc);
            dcracks(0, 1.1f, 0.05f, 0.7f, 1.0f, dm, ca, seed);
            break;
        case 4:                                                                                   /* toi-toi: plastik z szczelinami */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.08f, cb);
            for (i = 0; i < 7; i++) dbx(0, 1.75f + i * 0.05f, 0.05f, W - 0.5f, 0.02f, 0.02f, dtn(cb, 0.6f));
            dbx(0.55f, 1.0f, 0.06f, 0.12f, 0.08f, 0.04f, rgb(220, 220, 220)); dbl(0.55f, 1.35f, 0.055f, 0.07f, 0.07f, 0.01f, rgb(60, 200, 80));
            dbx(0, 1.15f, 0.06f, 0.3f, 0.1f, 0.01f, white);
            dbx(0, 0.02f, 0.05f, W - 0.16f, 0.12f, 0.02f, dtn(cb, 0.7f));
            dcracks(0, 1.1f, 0.06f, 0.7f, 1.0f, dm, rgb(20, 40, 90), seed);
            break;
        case 5:                                                                                   /* chlodnia: gruby stalowy z klamka */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.12f, cb);
            dbx(0, 0.02f, 0.065f, W - 0.2f, 0.06f, 0.03f, dtn(cb, 0.8f)); dbx(0, lh - 0.1f, 0.065f, W - 0.2f, 0.06f, 0.03f, dtn(cb, 0.8f));
            dbx(0.6f, 1.0f, 0.1f, 0.06f, 0.30f, 0.08f, cc); drd(0.6f, 1.12f, 0.1f, 0.2f, 1.12f, 0.12f, 0.025f, cc);
            dbx(0, 1.65f, 0.065f, 0.3f, 0.25f, 0.02f, rgb(150, 200, 230));
            dcracks(0, 1.1f, 0.075f, 0.7f, 1.0f, dm, dark, seed);
            break;
        case 7:                                                                                   /* sluza: stal, pasy ostrzegawcze, bulaj, kolo */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.12f, cb);
            for (i = 0; i < 6; i++) dbx(-0.65f + i * 0.26f, 0.02f, 0.065f, 0.12f, 0.4f, 0.01f, i & 1 ? cc : dark);
            dbl(0, 1.7f, 0.07f, 0.22f, 0.22f, 0.02f, dark); dbl(0, 1.7f, 0.08f, 0.17f, 0.17f, 0.015f, rgb(120, 200, 230));
            for (i = 0; i < 8; i++) { float a = i * PI / 4; drd(0, 1.05f, 0.1f, cosf(a) * 0.2f, 1.05f + sinf(a) * 0.2f, 0.1f, 0.02f, dtn(cb, 0.7f)); }
            dbl(0, 1.05f, 0.1f, 0.06f, 0.06f, 0.04f, cc);
            dcracks(0, 1.1f, 0.075f, 0.7f, 1.0f, dm, dark, seed);
            break;
        default:                                                                                  /* szpital: dwuskrzydlowe, bulaje, plyta ochronna */
            dbx(0, 0.02f, 0, W - 0.16f, lh - 0.02f, 0.08f, cb);
            dbx(0, 0.5f, 0.045f, 0.03f, lh - 0.5f, 0.03f, dtn(cb, 0.6f));
            for (i = -1; i <= 1; i += 2) { dbl(i * 0.45f, 1.6f, 0.045f, 0.15f, 0.15f, 0.015f, dark); dbl(i * 0.45f, 1.6f, 0.055f, 0.12f, 0.12f, 0.012f, rgb(150, 200, 225)); dbx(i * 0.12f, 1.0f, 0.06f, 0.1f, 0.3f, 0.02f, cc); }
            dbx(0, 0.02f, 0.05f, W - 0.2f, 0.4f, 0.02f, dtn(ca, 0.9f));
            dcracks(0, 1.1f, 0.06f, 0.7f, 1.0f, dm, dark, seed);
        }
        break;
    }
    case SH_NEON: {
        float flick = broken ? 0 : 0.9f + 0.1f * sinf(t * 30 + seed) * (sinf(t * 2.1f) > 0.6f ? 1.0f : 0.2f);
        RGB8 p = dtn(cb, 0.5f + 0.5f * flick), q = dtn(cc, 0.5f + 0.5f * flick);
        dbx(0, y, 0.02f, W, H, 0.04f, ca);
        if (!broken) {
            static const float SEG[][4] = { { -0.52f, 0.2f, -0.52f, 0.62f }, { -0.52f, 0.62f, -0.36f, 0.62f }, { -0.36f, 0.62f, -0.36f, 0.42f }, { -0.36f, 0.42f, -0.52f, 0.42f }, { -0.36f, 0.42f, -0.36f, 0.2f }, { -0.36f, 0.2f, -0.52f, 0.2f },
                                            { -0.2f, 0.2f, -0.08f, 0.62f }, { -0.08f, 0.62f, 0.04f, 0.2f }, { -0.15f, 0.4f, 0.0f, 0.4f },
                                            { 0.2f, 0.2f, 0.2f, 0.62f }, { 0.2f, 0.62f, 0.36f, 0.62f }, { 0.36f, 0.62f, 0.36f, 0.42f }, { 0.36f, 0.42f, 0.2f, 0.42f }, { 0.2f, 0.42f, 0.38f, 0.2f } };
            for (i = 0; i < 14; i++) {
                drd(SEG[i][0], y + SEG[i][1], 0.07f, SEG[i][2], y + SEG[i][3], 0.07f, 0.028f * (1 + 0.5f * flick), dtn(p, 0.55f));
                drd(SEG[i][0], y + SEG[i][1], 0.075f, SEG[i][2], y + SEG[i][3], 0.075f, 0.014f, dtn(p, 1.5f));
            }
            drd(-0.55f, y + 0.1f, 0.07f, 0.45f, y + 0.1f, 0.07f, 0.014f, dtn(q, 1.3f));
            dcracks(0, y + 0.4f, 0.06f, 0.6f, 0.3f, dm, white, seed);
        } else {
            for (i = 0; i < 5; i++) drd(-0.5f + i * 0.25f, y + 0.5f, 0.07f, -0.5f + i * 0.25f + 0.05f, y + 0.25f - 0.1f * dh(i, seed), 0.09f, 0.02f, dtn(p, 0.35f));
        }
        break;
    }
    case SH_CASE: {                                                                               /* szafka p.poz. na scianie */
        dbx(0, y, 0.06f, W, H, 0.12f, ca);
        dbx(0, y + 0.05f, 0.125f, W - 0.1f, H - 0.1f, 0.02f, dark);
        if (!broken) {
            drd(-0.1f, y + 0.25f, 0.11f, 0.1f, y + 0.7f, 0.11f, 0.02f, rgb(120, 80, 40));                 /* topor */
            dbx(0.1f, y + 0.6f, 0.11f, 0.2f, 0.16f, 0.03f, cc);
            dbx(0, y + H - 0.2f, 0.135f, 0.5f, 0.1f, 0.01f, white);
            dbx(0, y + 0.05f, 0.13f, W - 0.1f, H - 0.1f, 0.012f, dtn(cb, 0.9f));
            dglare(0, y + H / 2, 0.14f, W - 0.1f, H - 0.1f, cb);
            dcracks(0, y + H / 2, 0.145f, W * 0.4f, H * 0.4f, dm, white, seed);
        } else for (i = 0; i < 6; i++) drd(-W / 2 + 0.08f + i * 0.1f, y + 0.07f, 0.135f, -W / 2 + 0.1f + i * 0.1f, y + 0.07f + 0.12f * dh(i, seed), 0.14f, 0.01f, cb);
        break;
    }
    }
}
