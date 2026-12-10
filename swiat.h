/* swiat.h - wyglad map: tekstury podlog i scian, przedmioty, otoczenie.
 * Wymaga mapy.h, postacie.h i bron.h oraz funkcji drawBox() ze strefa.c. */

static GLuint texGrass, texFloor, texWall, texLeaf, texHay, texBark, texCard, texStone, texMarb, texCloth;
static GLuint worldList;

static RGB8 col3(const unsigned char *c) { return rgb(c[0], c[1], c[2]); }

/* kropki / kamyki rozrzucone po plotnie */
static void speckle(int n, float rmin, float rmax, RGB8 a, RGB8 b, float alpha, int seed)
{
    int i;
    for (i = 0; i < n; i++) {
        float r = rmin + hashf(i, seed + 2) * (rmax - rmin);
        cvEll(hashf(i, seed) * cvSize, hashf(i, seed + 1) * cvSize, r, r * (0.6f + 0.4f * hashf(i, seed + 3)),
              i & 1 ? a : b, alpha, 0.3f);
    }
}
static void veins(int n, RGB8 c, float alpha, int seed)
{
    int i;
    for (i = 0; i < n; i++) {
        float x = hashf(i, seed) * cvSize, y = hashf(i, seed + 1) * cvSize;
        cvCurve(x, y, x + hashf(i, seed + 2) * 60 - 20, y + hashf(i, seed + 3) * 40 - 20,
                x + hashf(i, seed + 4) * 90 - 30, y + hashf(i, seed + 5) * 70 - 20, 0.7f, c, alpha);
    }
}
/* mur z blokow bw x bh z fuga */
static void blocks(int bw, int bh, RGB8 face, RGB8 mortar, int gap, float vary)
{
    int x, y;
    for (y = 0; y < cvSize; y++)
        for (x = 0; x < cvSize; x++) {
            int row = y / bh, sx = (x + (row & 1) * bw / 2) % cvSize, id = sx / bw;
            if (y % bh < gap || sx % bw < gap) cvPix(x, y, mortar, 1);
            else cvPix(x, y, tint(face, 1.0f - vary + 2 * vary * hashf(id + 3, row + 11)), 1);
        }
}

static void paintFloor(int kind, RGB8 a, RGB8 b)
{
    int x, y, i;
    cvFill(a, 128);
    switch (kind) {
    case FL_MARBLE:
        for (y = 0; y < 128; y++) for (x = 0; x < 128; x++) if (((x / 64) ^ (y / 64)) & 1) cvPix(x, y, tint(a, 0.82f), 1);
        veins(30, tint(a, 0.6f), 0.5f, 3);
        for (i = 0; i < 128; i += 64) { cvRect(i, 0, i + 2, 128, tint(b, 1.2f), 0.8f); cvRect(0, i, 128, i + 2, tint(b, 1.2f), 0.8f); }
        break;
    case FL_SLABS: blocks(64, 42, a, b, 2, 0.16f); speckle(150, 0.6f, 2, b, tint(a, 1.2f), 0.5f, 7); break;
    case FL_GRASS:
        speckle(500, 1, 4, b, tint(a, 1.25f), 0.75f, 11);
        for (i = 0; i < 260; i++) { float gx = hashf(i, 5) * 128, gy = hashf(i, 6) * 128; cvCurve(gx, gy, gx + 1, gy - 3, gx + hashf(i, 8) * 4 - 2, gy - 6, 0.4f, tint(a, 1.35f), 0.7f); }
        break;
    case FL_TILES: blocks(32, 32, a, b, 2, 0.05f); break;
    case FL_CONCRETE: speckle(260, 1, 7, tint(a, 0.86f), tint(a, 1.1f), 0.45f, 13); veins(3, tint(a, 0.6f), 0.7f, 15); break;
    case FL_DIRT: speckle(220, 2, 11, b, tint(a, 1.14f), 0.4f, 17); speckle(120, 0.8f, 2.4f, tint(a, 0.55f), tint(a, 1.4f), 0.8f, 19); break;
    case FL_COBBLE:
        cvFill(b, 128);
        for (y = 0; y < 8; y++) for (x = 0; x < 8; x++) {
            float px = x * 16 + 8 + (y & 1) * 8.0f, py = y * 16 + 8.0f;
            RGB8 st = tint(a, 0.82f + 0.38f * hashf(x, y + 40));
            cvEll(px > 127 ? px - 128 : px, py, 7.4f, 6.6f, st, 1, 0.12f);
            cvEll((px > 127 ? px - 128 : px) - 2, py - 2, 3, 2.4f, tint(st, 1.25f), 0.6f, 0.8f);
        }
        break;
    case FL_DECK:
        for (y = 0; y < 128; y++) for (x = 0; x < 128; x++) {
            cvPix(x, y, tint(a, 0.84f + 0.32f * hashf(x / 16, 3)), 1);
            cvPix(x, y, tint(a, 0.65f), clampf(sinf(y * 0.5f + sinf(x * 0.9f) * 2 + hashf(x / 16, 9) * 6) * 0.35f, 0, 1));
        }
        for (x = 0; x < 128; x += 16) cvRect(x, 0, x + 2, 128, b, 1);
        for (i = 0; i < 8; i++) { int yy = (int)(hashf(i, 44) * 120); cvRect(i * 16, yy, i * 16 + 16, yy + 2, b, 1); cvEll(i * 16 + 8.0f, yy + 5.0f, 1.5f, 1.5f, b, 1, 0); }
        break;
    case FL_ASPHALT: speckle(900, 0.7f, 2, tint(a, 0.65f), tint(a, 1.35f), 0.7f, 23); veins(2, tint(a, 0.5f), 0.8f, 25); break;
    case FL_CHECKER:
        for (y = 0; y < 128; y++) for (x = 0; x < 128; x++) if (((x / 32) ^ (y / 32)) & 1) cvPix(x, y, b, 1);
        for (i = 0; i < 128; i += 32) { cvRect(i, 0, i + 1, 128, rgb(110, 110, 110), 0.5f); cvRect(0, i, 128, i + 1, rgb(110, 110, 110), 0.5f); }
        break;
    case FL_GRAVEL: speckle(800, 1.2f, 3.6f, b, tint(a, 1.4f), 0.9f, 29); break;
    case FL_PARQUET:
        for (y = 0; y < 128; y++) for (x = 0; x < 128; x++) {
            int horiz = ((x / 32) ^ (y / 32)) & 1, strip = horiz ? y / 8 : x / 8;
            cvPix(x, y, tint(a, 0.78f + 0.4f * hashf(strip, (x / 32) * 7 + y / 32)), 1);
            if ((horiz ? y : x) % 8 == 0 || x % 32 == 0 || y % 32 == 0) cvPix(x, y, b, 0.85f);
        }
        break;
    case FL_TERRACOTTA: blocks(32, 32, a, tint(b, 1.25f), 2, 0.16f); speckle(200, 0.6f, 2, b, tint(a, 1.2f), 0.5f, 31); break;
    case FL_REGOLITH:
        speckle(500, 0.6f, 2.6f, b, tint(a, 1.3f), 0.8f, 37);
        for (i = 0; i < 7; i++) { float cx = 12 + hashf(i, 51) * 104, cy = 12 + hashf(i, 52) * 104, r = 4 + hashf(i, 53) * 9;
            cvEll(cx, cy, r + 2, r + 2, tint(a, 1.3f), 0.8f, 0.3f); cvEll(cx + 1, cy + 1, r, r, b, 0.95f, 0.35f); }
        break;
    case FL_SAWDUST: speckle(1100, 0.6f, 2.2f, b, tint(a, 1.22f), 0.85f, 41); break;
    case FL_ROOFTILES:
        cvFill(b, 128);
        for (y = 0; y < 8; y++) for (x = 0; x < 9; x++) {
            float px = x * 16 + (y & 1) * 8.0f, py = y * 16.0f + 5;
            cvEll(px, py, 8, 11, tint(a, 0.8f + 0.42f * hashf(x % 8, y + 60)), 1, 0.1f);
        }
        for (y = 0; y < 128; y += 16) cvRect(0, y, 128, y + 2, tint(b, 0.7f), 0.8f);
        break;
    default: /* FL_FORESTFLOOR */
        speckle(260, 2, 9, b, tint(a, 0.75f), 0.6f, 43);
        speckle(260, 1, 3, rgb(150, 110, 50), rgb(100, 130, 50), 0.85f, 45);
        veins(14, rgb(70, 50, 30), 0.8f, 47);
        break;
    }
    cvNoise(14);
}

static void paintWall(int kind, RGB8 a, RGB8 b)
{
    int x, y, i, k;
    cvFill(a, 128);
    switch (kind) {
    case WL_MARBLE:
        veins(40, tint(a, 0.7f), 0.55f, 61);
        cvRect(0, 0, 128, 7, b, 1); cvRect(0, 118, 128, 128, tint(a, 0.7f), 1);
        for (x = 20; x < 108; x += 12) cvRect(x, 16, x + 5, 108, tint(a, 0.86f), 0.8f);
        cvRect(12, 10, 116, 15, b, 1); cvRect(12, 109, 116, 114, b, 1);
        break;
    case WL_STAINED:
        blocks(32, 12, a, tint(a, 0.6f), 1, 0.12f);
        cvEll(64, 40, 26, 30, tint(a, 0.45f), 1, 0.05f); cvRect(38, 40, 90, 100, tint(a, 0.45f), 1);
        for (y = 14; y < 96; y += 9) for (x = 42; x < 86; x += 9) {
            float dx = (x + 4 - 64) / 22.0f, dy = (y + 4 - 40) / 26.0f;
            static const RGB8 glass[5] = { {60,90,200}, {190,40,50}, {230,180,40}, {40,150,90}, {130,60,170} };
            if (y > 38 || dx * dx + dy * dy < 1) cvRect(x, y, x + 8, y + 8, glass[(int)(hashf(x, y) * 4.99f)], 1);
        }
        cvEll(64, 40, 9, 9, rgb(250, 225, 140), 1, 0.15f);
        break;
    case WL_ASHLAR: blocks(48, 26, a, b, 3, 0.18f); speckle(240, 0.8f, 3, b, tint(a, 1.15f), 0.45f, 63); break;
    case WL_HEDGE:
        speckle(900, 2, 5, tint(a, 0.6f), tint(a, 1.4f), 0.9f, 65);
        speckle(16, 2.2f, 3.4f, b, tint(b, 1.3f), 1, 67);
        break;
    case WL_WAINSCOT:
        cvRect(0, 78, 128, 128, b, 1); cvRect(0, 74, 128, 80, tint(b, 0.65f), 1); cvRect(0, 120, 128, 128, tint(b, 0.5f), 1);
        speckle(60, 3, 12, tint(a, 0.95f), tint(a, 1.04f), 0.4f, 69);
        break;
    case WL_BRICK: blocks(32, 12, a, b, 2, 0.2f); speckle(180, 0.8f, 2.5f, tint(a, 0.65f), tint(a, 1.25f), 0.6f, 71); break;
    case WL_CORRUGATED:
        for (x = 0; x < 128; x++) cvRect(x, 0, x + 1, 128, tint(a, 1.0f + 0.3f * sinf(x * 0.393f)), 1);
        cvRect(0, 0, 128, 4, b, 1); cvRect(0, 62, 128, 65, b, 0.8f);
        speckle(40, 1, 5, rgb(120, 70, 40), b, 0.5f, 73);
        break;
    case WL_TENEMENT:
        speckle(100, 2, 9, tint(a, 0.9f), tint(a, 1.08f), 0.5f, 75);
        for (y = 8; y < 90; y += 32) for (x = 14; x < 128; x += 64) {
            cvRect(x - 3, y - 3, x + 39, y + 23, rgb(236, 226, 206), 1);
            cvRect(x, y, x + 36, y + 20, rgb(70, 100, 140), 1);
            cvRect(x + 17, y, x + 19, y + 20, rgb(236, 226, 206), 1); cvRect(x, y + 8, x + 36, y + 10, rgb(236, 226, 206), 1);
            cvCurve((float)x + 3, y + 16.0f, x + 9.0f, y + 6.0f, x + 15.0f, y + 3.0f, 1, rgb(170, 200, 225), 0.8f);
        }
        cvRect(44, 100, 82, 128, b, 1); cvRect(48, 104, 62, 128, tint(b, 1.4f), 1); cvRect(64, 104, 78, 128, tint(b, 1.4f), 1);
        cvRect(0, 96, 128, 100, rgb(236, 226, 206), 1);
        break;
    case WL_HULL:
        cvRect(0, 0, 128, 18, b, 1); cvRect(0, 18, 128, 26, rgb(170, 40, 40), 1);
        for (x = 8; x < 128; x += 16) { cvEll((float)x, 36, 2, 2, tint(a, 1.8f), 1, 0.2f); cvEll((float)x, 112, 2, 2, tint(a, 1.8f), 1, 0.2f); }
        for (x = 32; x < 128; x += 64) { cvEll((float)x, 70, 15, 24, rgb(200, 170, 90), 1, 0.08f); cvEll((float)x, 70, 11, 18, rgb(90, 160, 200), 1, 0.1f); }
        break;
    case WL_SUBWAY: blocks(32, 16, a, b, 2, 0.03f); cvRect(0, 48, 128, 56, rgb(60, 130, 140), 0.9f); break;
    case WL_ROCK:
        speckle(130, 5, 18, b, tint(a, 1.3f), 0.55f, 77); veins(26, b, 0.9f, 79);
        speckle(14, 1, 2.4f, rgb(230, 200, 90), rgb(200, 210, 220), 0.9f, 81);
        break;
    case WL_PLYWOOD:
        veins(60, tint(a, 0.75f), 0.55f, 83);
        for (x = 0; x < 128; x += 64) cvRect(x, 0, x + 2, 128, tint(a, 0.5f), 1);
        for (x = 0; x < 128; x++) for (y = 54; y < 76; y++) cvPix(x, y, ((x + y) / 10) & 1 ? b : rgb(36, 34, 32), 1);
        break;
    case WL_SUBSTATION:
        blocks(64, 128, a, tint(a, 0.7f), 3, 0.05f);
        for (x = 32; x < 128; x += 64) {
            for (i = 0; i < 26; i++) cvRect(x - i * 3 / 4, 24 + i, x + i * 3 / 4 + 1, 25 + i, b, 1);
            for (i = 0; i < 10; i++) { cvRect(x - i / 3, 31 + i, x - i / 3 + 4, 32 + i, rgb(20, 20, 20), 1); cvRect(x - i / 3 - 1, 39 + i, x - i / 3 + 2, 40 + i, rgb(20, 20, 20), 1); }
            for (i = 0; i < 5; i++) cvRect(x - 18, 70 + i * 6, x + 18, 73 + i * 6, tint(a, 0.6f), 1);
        }
        break;
    case WL_PLANKS:
        for (x = 0; x < 128; x++) cvRect(x, 0, x + 1, 128, tint(a, 0.82f + 0.36f * hashf(x / 16, 5)), 1);
        veins(50, tint(a, 0.6f), 0.6f, 85);
        for (x = 0; x < 128; x += 16) cvRect(x, 0, x + 2, 128, tint(a, 0.45f), 1);
        cvRect(0, 6, 128, 14, b, 1);
        for (i = 0; i < 128; i++) { cvRect(i, 14 + i * 112 / 128, i + 1, 20 + i * 112 / 128, b, 0.9f); }
        break;
    case WL_WOODPANEL:
        cvRect(0, 58, 128, 128, b, 1);
        for (x = 6; x < 128; x += 42) { cvRect(x, 68, x + 32, 118, tint(b, 1.28f), 1); cvRect(x + 4, 72, x + 28, 114, tint(b, 0.88f), 1); }
        cvRect(0, 54, 128, 62, tint(b, 0.7f), 1); veins(30, tint(b, 0.6f), 0.4f, 87);
        break;
    case WL_PLASTER:
        speckle(120, 3, 14, tint(a, 0.9f), tint(a, 1.08f), 0.5f, 89);
        for (i = 0; i < 2; i++) { float cx = 32.0f + i * 64; cvEll(cx, 62, 22, 26, b, 1, 0.05f); cvRect((int)cx - 22, 62, (int)cx + 22, 128, b, 1);
            cvEll(cx, 64, 17, 21, tint(a, 0.55f), 1, 0.05f); cvRect((int)cx - 17, 64, (int)cx + 17, 128, tint(a, 0.55f), 1); }
        break;
    case WL_HABITAT:
        blocks(64, 64, a, tint(a, 0.6f), 3, 0.04f);
        for (x = 10; x < 128; x += 64) for (y = 10; y < 128; y += 64) { cvEll((float)x, (float)y, 2.5f, 2.5f, tint(a, 0.5f), 1, 0.2f); cvEll(x + 44.0f, y + 44.0f, 2.5f, 2.5f, tint(a, 0.5f), 1, 0.2f); }
        cvRect(0, 100, 128, 108, b, 1);
        cvEll(96, 32, 16, 16, rgb(90, 96, 110), 1, 0.08f); cvEll(96, 32, 11, 11, rgb(60, 190, 230), 1, 0.2f);
        break;
    case WL_STRIPES:
        for (x = 0; x < 128; x++) if ((x / 16) & 1) cvRect(x, 0, x + 1, 128, b, 1);
        for (x = 0; x < 128; x++) cvRect(x, 0, x + 1, 128, rgb(0, 0, 0), clampf(0.22f * sinf(x * 0.39f), 0, 1));
        cvRect(0, 0, 128, 9, rgb(240, 200, 50), 1);
        for (x = 8; x < 128; x += 16) cvEll((float)x, 10, 8, 8, rgb(240, 200, 50), 1, 0.05f);
        break;
    case WL_NOISEWALL:
        cvRect(0, 0, 128, 128, a, 1); cvRect(0, 80, 128, 128, b, 1);
        for (x = 0; x < 128; x += 32) cvRect(x, 0, x + 4, 128, rgb(80, 86, 92), 1);
        for (y = 8; y < 78; y += 12) cvRect(0, y, 128, y + 2, tint(a, 1.3f), 0.7f);
        break;
    default: /* WL_TREELINE */
        cvFill(tint(a, 0.55f), 128);
        for (i = 0; i < 6; i++) cvRect(i * 22 + 6, 60, i * 22 + 12 + (i & 1) * 3, 128, b, 1);
        for (i = 0; i < 12; i++) { float cx = hashf(i, 91) * 128; for (k = 0; k < 40; k++) cvEll(cx + (hashf(i, k) - 0.5f) * k * 0.9f, 8.0f + k * 2.3f, 5, 3, tint(a, 0.8f + 0.8f * hashf(k, i)), 0.85f, 0.4f); }
        break;
    }
    cvNoise(13);
}

static void initPropTextures(void)
{
    int i, x, y;
    cvFill(rgb(52, 112, 42), 128); speckle(700, 2, 5, rgb(28, 70, 24), rgb(112, 170, 60), 0.9f, 101); texLeaf = cvUpload(1);
    cvFill(rgb(208, 172, 76), 128);
    for (i = 0; i < 700; i++) { float px = hashf(i, 103) * 128, py = hashf(i, 104) * 128; cvCurve(px, py, px + 5, py + 1, px + 11, py + hashf(i, 105) * 6 - 3, 0.5f, i & 1 ? rgb(150, 114, 40) : rgb(244, 218, 130), 0.9f); }
    texHay = cvUpload(1);
    cvFill(rgb(98, 70, 46), 128);
    for (y = 0; y < 128; y++) for (x = 0; x < 128; x++) cvPix(x, y, rgb(48, 32, 20), clampf(sinf(x * 0.6f + sinf(y * 0.09f) * 3 + hashf(x / 5, y / 14) * 3) * 0.8f, 0, 1));
    cvNoise(24); texBark = cvUpload(1);
    cvFill(rgb(180, 138, 86), 128); cvRect(0, 56, 128, 70, rgb(120, 90, 56), 0.8f); cvRect(0, 0, 128, 3, rgb(110, 80, 48), 1); cvRect(0, 0, 3, 128, rgb(110, 80, 48), 1);
    cvRect(18, 16, 62, 40, rgb(236, 232, 220), 1); for (i = 0; i < 4; i++) cvRect(22, 20 + i * 5, 52, 22 + i * 5, rgb(60, 60, 70), 1);
    cvNoise(16); texCard = cvUpload(1);
    cvFill(rgb(160, 156, 148), 128); speckle(300, 1, 6, rgb(112, 108, 100), rgb(200, 196, 188), 0.6f, 107); veins(10, rgb(90, 86, 80), 0.7f, 109); texStone = cvUpload(1);
    cvFill(rgb(232, 228, 218), 128); veins(40, rgb(150, 146, 140), 0.55f, 111); cvNoise(8); texMarb = cvUpload(1);
    cvFill(rgb(220, 220, 220), 128); for (i = 0; i < 128; i += 4) { cvRect(i, 0, i + 1, 128, rgb(160, 160, 160), 0.6f); cvRect(0, i, 128, i + 1, rgb(160, 160, 160), 0.6f); } cvNoise(18); texCloth = cvUpload(1);
}

/* ---------------------------------------------------------------- bryly dla przedmiotow (y = spod) */
static void bx(float x, float y, float z, float w, float h, float d, int r, int g, int b) { sbox(x, y + h / 2, z, w, h, d, rgb(r, g, b)); }
static void cy(float x, float y, float z, float r0, float r1, float h, int r, int g, int b) { tube(v3(x, y, z), v3(x, y + h, z), r0, r1, rgb(r, g, b), 12); }
static void rod(float x0, float y0, float z0, float x1, float y1, float z1, float rad, int r, int g, int b) { tube(v3(x0, y0, z0), v3(x1, y1, z1), rad, rad, rgb(r, g, b), 8); }
static void ball(float x, float y, float z, float rx, float ry, float rz, int r, int g, int b) { ellipsoid(x, y, z, rx, ry, rz, rgb(r, g, b)); }
/* prostopadloscian z tekstura i kolorem mnozacym */
static void mb(GLuint tex, float x, float y, float z, float w, float h, float d, int r, int g, int b)
{
    float k = 1.0f, x0 = x - w / 2, x1 = x + w / 2, y1 = y + h, z0 = z - d / 2, z1 = z + d / 2;
    float cr = r / 255.0f, cg = g / 255.0f, cb = b / 255.0f;
#define MV(u, v, X, Y, Z) glTexCoord2f((u) * k, (v) * k); glVertex3f(X, Y, Z)
#define MS(s) glColor3f(cr * s, cg * s, cb * s)
    capBox(x0, y, z0, x1, y1, z1);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glBegin(GL_QUADS);
    MS(1.00f); MV(0, 0, x0, y1, z0); MV(0, d, x0, y1, z1); MV(w, d, x1, y1, z1); MV(w, 0, x1, y1, z0);
    MS(0.80f); MV(0, h, x0, y, z1); MV(w, h, x1, y, z1); MV(w, 0, x1, y1, z1); MV(0, 0, x0, y1, z1);
    MS(0.68f); MV(0, h, x1, y, z0); MV(w, h, x0, y, z0); MV(w, 0, x0, y1, z0); MV(0, 0, x1, y1, z0);
    MS(0.74f); MV(0, h, x1, y, z1); MV(d, h, x1, y, z0); MV(d, 0, x1, y1, z0); MV(0, 0, x1, y1, z1);
    MS(0.62f); MV(0, h, x0, y, z0); MV(d, h, x0, y, z1); MV(d, 0, x0, y1, z1); MV(0, 0, x0, y1, z0);
    glEnd();
    glDisable(GL_TEXTURE_2D);
#undef MV
#undef MS
}
static void wheel3(float x, float z, float r, float wd)
{
    tube(v3(x, r, z - wd / 2), v3(x, r, z + wd / 2), r, r, rgb(24, 24, 26), 12);
    tube(v3(x, r, z - wd / 2 - 0.01f), v3(x, r, z + wd / 2 + 0.01f), r * 0.45f, r * 0.45f, rgb(180, 184, 190), 10);
}
/* nadwozie samochodu: dlugosc l, szerokosc s */
static void carBody(float l, float s, int r, int g, int b)
{
    int i, k;
    for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) wheel3(i * l * 0.31f, k * s * 0.43f, 0.34f, 0.24f);
    bx(0, 0.34f, 0, l * 0.96f, 0.50f, s * 0.86f, r, g, b);
    bx(-l * 0.06f, 0.84f, 0, l * 0.50f, 0.46f, s * 0.80f, 60, 80, 100);
    bx(-l * 0.06f, 1.30f, 0, l * 0.46f, 0.08f, s * 0.82f, r, g, b);
    for (k = -1; k <= 1; k += 2) {
        bx(l * 0.48f, 0.60f, k * s * 0.28f, 0.04f, 0.14f, 0.28f, 255, 244, 190);
        bx(-l * 0.48f, 0.60f, k * s * 0.28f, 0.04f, 0.14f, 0.28f, 210, 30, 30);
        bx(-l * 0.06f, 0.84f, k * s * 0.405f, 0.07f, 0.46f, 0.03f, r, g, b);
    }
}
static void books(float x, float y, float z, float len, int seed)
{
    float p = x - len / 2;
    int i = 0;
    while (p < x + len / 2 - 0.06f) {
        float w = 0.05f + hashf(i, seed) * 0.07f, h = 0.28f + hashf(i, seed + 1) * 0.14f;
        static const unsigned char c[5][3] = { {150,40,36}, {40,70,120}, {50,100,60}, {120,86,44}, {210,196,160} };
        const unsigned char *k = c[(int)(hashf(i, seed + 2) * 4.99f)];
        bx(p + w / 2, y, z, w * 0.88f, h, 0.30f, k[0], k[1], k[2]);
        p += w; i++;
    }
}

/* przedmiot; srodek w (0,0), l - dluzszy bok pola, s - krotszy (metry); dluzsza os = x */
#define CORN_TRI(ax, ay, az, bx, by, bz, cx, cy, cz) do { glVertex3f(ax, ay, az); glVertex3f(bx, by, bz); glVertex3f(cx, cy, cz); if (capOn) capTri(v3(ax, ay, az), v3(bx, by, bz), v3(cx, cy, cz)); } while (0)
static int propInterior;                         /* 1: pole przedmiotu otoczone ze wszystkich stron innymi przedmiotami/murami (lekka wersja) */
static void drawProp(int type, float l, float s, int seed)
{
    int i, k;
    float t;
    switch (type) {
    case PR_COLUMN:
        mb(texMarb, 0, 0, 0, 1.0f, 0.22f, 1.0f, 230, 220, 200);
        cy(0, 0.22f, 0, 0.36f, 0.30f, 3.1f, 228, 220, 204);
        for (i = 0; i < 12; i++) { t = i * PI / 6; rod(sinf(t) * 0.345f, 0.3f, cosf(t) * 0.345f, sinf(t) * 0.295f, 3.25f, cosf(t) * 0.295f, 0.022f, 196, 186, 168); }
        cy(0, 3.3f, 0, 0.34f, 0.46f, 0.16f, 214, 180, 90); mb(texMarb, 0, 3.46f, 0, 1.0f, 0.18f, 1.0f, 230, 220, 200);
        break;
    case PR_PEW:
        mb(texWood, 0, 0.40f, 0.05f, l - 0.7f, 0.08f, 0.55f, 200, 170, 140);
        mb(texWood, 0, 0.45f, 0.36f, l - 0.7f, 0.50f, 0.08f, 190, 160, 130);
        for (i = -1; i <= 1; i++) mb(texWood, i * (l - 0.8f) / 2, 0, 0.1f, 0.10f, 0.72f, 0.62f, 150, 120, 100);
        break;
    case PR_ALTAR:
        mb(texMarb, 0, 0, 0, l - 0.5f, 0.16f, s - 0.4f, 200, 190, 170);
        mb(texMarb, 0, 0.16f, 0, l - 1.4f, 0.84f, s - 1.0f, 250, 244, 230);
        mb(texCloth, 0, 1.00f, 0, l - 1.2f, 0.07f, s - 0.9f, 250, 250, 245);
        bx(0, 0.35f, -(s - 1.0f) / 2 - 0.01f, 0.5f, 0.5f, 0.02f, 214, 170, 50);
        rod(0, 1.07f, 0, 0, 1.95f, 0, 0.035f, 224, 184, 60); rod(-0.24f, 1.70f, 0, 0.24f, 1.70f, 0, 0.035f, 224, 184, 60);
        for (i = -2; i <= 2; i++) if (i) { cy(i * 0.38f, 1.07f, 0, 0.06f, 0.03f, 0.22f, 224, 184, 60); cy(i * 0.38f, 1.29f, 0, 0.025f, 0.025f, 0.22f, 245, 238, 220); ball(i * 0.38f, 1.55f, 0, 0.025f, 0.05f, 0.025f, 255, 200, 60); }
        break;
    case PR_CANDLE:
        cy(0, 0, 0, 0.22f, 0.05f, 0.14f, 190, 150, 50); rod(0, 0.1f, 0, 0, 1.25f, 0, 0.03f, 214, 172, 56);
        for (i = -2; i <= 2; i++) {
            rod(0, 1.0f, 0, i * 0.13f, 1.22f, 0, 0.018f, 214, 172, 56);
            cy(i * 0.13f, 1.22f, 0, 0.025f, 0.025f, 0.24f, 246, 240, 222); ball(i * 0.13f, 1.51f, 0, 0.022f, 0.05f, 0.022f, 255, 190, 50);
        }
        break;
    case PR_STATUE:
        mb(texStone, 0, 0, 0, 0.9f, 0.7f, 0.9f, 220, 214, 200);
        cy(0, 0.7f, 0, 0.33f, 0.17f, 1.05f, 214, 212, 204); ball(0, 1.78f, 0, 0.24f, 0.2f, 0.17f, 214, 212, 204);
        ball(0, 2.12f, 0, 0.15f, 0.18f, 0.15f, 222, 220, 212);
        rod(-0.22f, 1.75f, 0, -0.34f, 1.30f, -0.12f, 0.07f, 206, 204, 196); rod(0.22f, 1.75f, 0, 0.38f, 2.15f, -0.1f, 0.07f, 206, 204, 196);
        break;
    case PR_ORGAN:
        mb(texWood, 0, 0, 0.2f, l - 0.4f, 1.3f, s - 0.7f, 170, 130, 100);
        bx(0, 0.95f, -0.62f, 1.6f, 0.06f, 0.3f, 240, 236, 220);
        for (i = 0; i < 24; i++) { t = -(l - 1.0f) / 2 + i * (l - 1.0f) / 23.0f; cy(t, 1.3f, 0.2f, 0.09f, 0.09f, 1.0f + 0.9f * fabsf(sinf(i * 0.42f)), 200, 190, 150); bx(t, 1.5f, 0.10f, 0.08f, 0.03f, 0.02f, 40, 30, 20); }
        mb(texWood, -(l - 0.5f) / 2, 0, 0.2f, 0.18f, 3.2f, s - 0.6f, 150, 112, 84); mb(texWood, (l - 0.5f) / 2, 0, 0.2f, 0.18f, 3.2f, s - 0.6f, 150, 112, 84);
        break;
    case PR_CONFESSIONAL:
        mb(texWood, 0, 0, 0, l - 0.5f, 2.2f, s - 0.7f, 150, 110, 84);
        mb(texWood, 0, 2.2f, 0, l - 0.3f, 0.14f, s - 0.5f, 120, 88, 66);
        for (i = -1; i <= 1; i++) for (k = -1; k <= 1; k += 2) bx(i * (l - 0.6f) / 3.1f, 0.1f, k * ((s - 0.7f) / 2 + 0.01f), (l - 0.9f) / 3.4f, 1.75f, 0.02f, i ? 60 : 100, i ? 40 : 22, i ? 28 : 40);
        rod(0, 2.34f, 0, 0, 2.75f, 0, 0.03f, 214, 172, 56); rod(-0.12f, 2.6f, 0, 0.12f, 2.6f, 0, 0.03f, 214, 172, 56);
        break;
    case PR_THRONE:
        mb(texStone, 0, 0, 0.1f, l - 0.4f, 0.22f, s - 0.3f, 180, 172, 160);
        mb(texCloth, 0, 0.22f, 0, 1.2f, 0.45f, 0.9f, 170, 22, 34);
        mb(texCloth, 0, 0.67f, 0.38f, 1.0f, 1.35f, 0.14f, 170, 22, 34);
        for (i = -1; i <= 1; i += 2) { bx(i * 0.64f, 0.22f, 0.38f, 0.16f, 2.0f, 0.2f, 214, 170, 50); ball(i * 0.64f, 2.3f, 0.38f, 0.12f, 0.12f, 0.12f, 240, 200, 70); bx(i * 0.68f, 0.9f, 0, 0.16f, 0.1f, 0.85f, 214, 170, 50); bx(i * 0.68f, 0.22f, -0.32f, 0.12f, 0.7f, 0.12f, 214, 170, 50); }
        bx(0, 2.0f, 0.38f, 1.2f, 0.18f, 0.18f, 214, 170, 50); ball(0, 2.3f, 0.38f, 0.16f, 0.2f, 0.1f, 240, 200, 70);
        break;
    case PR_TABLE:
        mb(texWood, 0, 0.82f, 0, l - 0.7f, 0.1f, s - 0.7f, 210, 170, 130);
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) mb(texWood, i * (l - 1.0f) / 2, 0, k * (s - 1.0f) / 2, 0.12f, 0.82f, 0.12f, 160, 120, 90);
        for (i = 0; i < (int)(l / 1.2f); i++) { t = -(l - 1.6f) / 2 + i * 1.1f; cy(t, 0.92f, (i & 1) * 0.3f - 0.15f, 0.14f, 0.17f, 0.04f, 230, 230, 226); cy(t + 0.35f, 0.92f, 0, 0.05f, 0.07f, 0.16f, 190, 150, 60); ball(t, 1.0f, (i & 1) * 0.3f - 0.15f, 0.09f, 0.06f, 0.09f, 170, 96, 40); }
        break;
    case PR_BARREL:
        cy(0, 0, 0, 0.40f, 0.49f, 0.55f, 134, 84, 44); cy(0, 0.55f, 0, 0.49f, 0.40f, 0.55f, 144, 92, 48);
        cy(0, 0.14f, 0, 0.445f, 0.46f, 0.07f, 60, 62, 68); cy(0, 0.52f, 0, 0.50f, 0.50f, 0.07f, 60, 62, 68); cy(0, 0.90f, 0, 0.455f, 0.44f, 0.07f, 60, 62, 68);
        cy(0, 1.10f, 0, 0.36f, 0.36f, 0.01f, 110, 70, 36);
        break;
    case PR_FOUNTAIN:
        t = (s < l ? s : l) / 2 - 0.15f;
        cy(0, 0, 0, t, t, 0.62f, 190, 184, 170); cy(0, 0.62f, 0, t * 1.03f, t * 1.03f, 0.1f, 220, 214, 200);
        cy(0, 0.72f, 0, t * 0.88f, t * 0.88f, 0.03f, 80, 160, 215);
        cy(0, 0.7f, 0, 0.30f, 0.16f, 1.0f, 206, 200, 186); cy(0, 1.7f, 0, 0.25f, t * 0.42f, 0.2f, 220, 214, 200); cy(0, 1.9f, 0, t * 0.38f, t * 0.38f, 0.02f, 110, 185, 230);
        ball(0, 2.15f, 0, 0.14f, 0.28f, 0.14f, 170, 215, 245);
        for (i = 0; i < 8; i++) { float a = i * PI / 4; for (k = 1; k <= 4; k++) { float u = k / 4.0f; ball(sinf(a) * t * (0.1f + 0.55f * u), 2.2f + 0.6f * u - 1.9f * u * u, cosf(a) * t * (0.1f + 0.55f * u), 0.035f, 0.06f, 0.035f, 190, 228, 250); } }
        break;
    case PR_ROSES:
        mb(texStone, 0, 0, 0, l - 0.5f, 0.28f, s - 0.6f, 200, 180, 160);
        mb(texLeaf, 0, 0.28f, 0, l - 0.7f, 0.50f, s - 0.8f, 220, 240, 210);
        for (i = 0; i < 38; i++) { float px = (hashf(i, seed) - 0.5f) * (l - 0.8f), pz = (hashf(i, seed + 1) - 0.5f) * (s - 0.9f);
            ball(px, 0.80f + hashf(i, seed + 2) * 0.16f, pz, 0.075f, 0.065f, 0.075f, i % 3 == 0 ? 245 : 205, i % 3 == 0 ? 150 : 20, i % 3 == 0 ? 170 : 40); }
        break;
    case PR_DESK:
        mb(texWood, 0, 0.78f, 0, l - 0.7f, 0.08f, 1.0f, 205, 165, 125);
        mb(texWood, -(l - 1.2f) / 2, 0, 0, 0.5f, 0.78f, 0.9f, 170, 130, 96); mb(texWood, (l - 0.8f) / 2, 0, 0, 0.08f, 0.78f, 0.9f, 170, 130, 96);
        bx(0.1f, 0.86f, 0.1f, 0.55f, 0.36f, 0.05f, 30, 32, 38); bx(0.1f, 0.90f, 0.07f, 0.49f, 0.29f, 0.01f, 90, 160, 220); bx(0.1f, 0.86f, 0.12f, 0.2f, 0.06f, 0.12f, 40, 40, 44);
        bx(0.1f, 0.865f, -0.25f, 0.5f, 0.02f, 0.18f, 60, 62, 68); bx(-0.55f, 0.86f, -0.1f, 0.28f, 0.02f, 0.36f, 245, 244, 236); cy(0.62f, 0.86f, -0.15f, 0.06f, 0.06f, 0.11f, 200, 50, 40);
        break;
    case PR_BARS:
        for (i = 0; i < 9; i++) { t = -0.89f + i * 0.222f; rod(t, 0, 0, t, 2.95f, 0, 0.028f, 92, 98, 108); }
        bx(0, 0.05f, 0, 2.0f, 0.09f, 0.10f, 70, 74, 84); bx(0, 1.45f, 0, 2.0f, 0.09f, 0.10f, 70, 74, 84); bx(0, 2.9f, 0, 2.0f, 0.12f, 0.12f, 70, 74, 84);
        break;
    case PR_POLICECAR:
        carBody(l - 0.6f, s - 1.4f, 30, 70, 170);
        for (k = -1; k <= 1; k += 2) { bx(0, 0.52f, k * ((s - 1.4f) * 0.43f + 0.005f), (l - 0.6f) * 0.9f, 0.18f, 0.01f, 235, 238, 242); bx(-(l - 0.6f) * 0.06f, 1.38f, k * 0.28f, 0.28f, 0.13f, 0.34f, k < 0 ? 230 : 30, 30, k < 0 ? 40 : 240); }
        break;
    case PR_CAR: {
        static const int c[5][3] = { {180,30,30}, {40,110,70}, {220,222,226}, {40,44,52}, {220,170,30} };
        k = seed % 5;
        if (curMap == 35) {                                              /* mapa Rezydencja: czarny Opel Vectra C GTS z boxem dachowym */
            float ll = 4.80f, ww = 2.06f;                                  /* Vectra C GTS: 4,61 x 1,80 x 1,46 m (slot 7 x 3 pola po 0,72 m) */
            int q;
            for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) wheel3(i * ll * 0.30f, k * ww * 0.42f, 0.33f, 0.24f);
            bx(0, 0.30f, 0, ll * 0.96f, 0.56f, ww * 0.86f, 22, 24, 28);                         /* nadwozie */
            bx(ll * 0.40f, 0.62f, 0, ll * 0.14f, 0.16f, ww * 0.84f, 24, 26, 30);                  /* maska opadajaca */
            bx(-ll * 0.07f, 0.86f, 0, ll * 0.52f, 0.50f, ww * 0.78f, 52, 66, 84);                 /* szyby */
            bx(-ll * 0.07f, 1.36f, 0, ll * 0.46f, 0.08f, ww * 0.80f, 22, 24, 28);                 /* dach */
            for (k = -1; k <= 1; k += 2) {
                bx(ll * 0.48f, 0.62f, k * ww * 0.30f, 0.04f, 0.12f, 0.34f, 236, 236, 230);         /* reflektory */
                bx(-ll * 0.48f, 0.66f, k * ww * 0.30f, 0.04f, 0.14f, 0.36f, 200, 24, 28);          /* lampy tylne */
                bx(-ll * 0.07f, 0.86f, k * ww * 0.392f, 0.07f, 0.50f, 0.03f, 22, 24, 28);          /* slupki B */
                bx(-ll * 0.07f, 1.45f, k * ww * 0.28f, ll * 0.42f, 0.04f, 0.04f, 120, 124, 130);   /* relingi */
            }
            bx(-ll * 0.48f, 0.42f, 0, 0.04f, 0.11f, 0.52f, 230, 230, 230);                       /* tablica */
            for (q = 0; q < 3; q++) bx(-ll * 0.06f, 1.49f + q * 0.11f, 0, ll * (0.40f - q * 0.03f), 0.11f, 0.80f - q * 0.06f, 96, 100, 108);   /* box dachowy */
            break;
        }
        carBody(l - 0.7f, s - 1.5f < 1.8f ? s - 1.4f : s - 1.5f, c[k][0], c[k][1], c[k][2]);
        break; }
    case PR_FIRETRUCK:
        for (i = -1; i <= 1; i++) for (k = -1; k <= 1; k += 2) wheel3(i * (l - 2.2f) / 2, k * (s - 1.2f) / 2, 0.48f, 0.34f);
        bx(-0.7f, 0.5f, 0, l - 2.4f, 1.55f, s - 1.1f, 196, 28, 24);
        bx((l - 2.1f) / 2, 0.5f, 0, 1.5f, 1.9f, s - 1.1f, 212, 36, 28); bx((l - 2.1f) / 2 + 0.76f, 1.5f, 0, 0.02f, 0.7f, s - 1.4f, 90, 130, 170);
        for (i = 0; i < 4; i++) for (k = -1; k <= 1; k += 2) bx(-(l - 2.9f) / 2 + i * (l - 3.2f) / 3.6f - 0.3f, 0.8f, k * ((s - 1.1f) / 2 + 0.01f), 0.7f, 1.0f, 0.02f, 175, 180, 188);
        for (k = -1; k <= 1; k += 2) { rod(-(l - 1.2f) / 2, 2.25f, k * 0.38f, (l - 3.4f) / 2, 2.45f, k * 0.38f, 0.05f, 200, 204, 212); bx((l - 2.1f) / 2, 2.4f, k * 0.4f, 0.4f, 0.16f, 0.3f, 40, 90, 240); bx(-0.7f, 0.62f, k * ((s - 1.1f) / 2 + 0.02f), l - 2.5f, 0.1f, 0.02f, 240, 220, 60); }
        for (i = 0; i < 9; i++) { t = -(l - 1.6f) / 2 + i * (l - 3.0f) / 8; rod(t, 2.25f + i * 0.025f, -0.38f, t, 2.25f + i * 0.025f, 0.38f, 0.025f, 200, 204, 212); }
        break;
    case PR_LOCKER:
        bx(0, 0, 0, 1.3f, 2.0f, 0.8f, 90, 100, 116);
        for (i = -1; i <= 1; i++) for (k = -1; k <= 1; k += 2) {
            bx(i * 0.42f, 0.06f, k * 0.405f, 0.38f, 1.86f, 0.01f, 118, 130, 150);
            bx(i * 0.42f, 1.62f, k * 0.413f, 0.24f, 0.03f, 0.005f, 50, 56, 66); bx(i * 0.42f, 1.72f, k * 0.413f, 0.24f, 0.03f, 0.005f, 50, 56, 66);
            bx(i * 0.42f + 0.13f, 1.05f, k * 0.415f, 0.04f, 0.14f, 0.015f, 220, 222, 226);
        }
        break;
    case PR_HOSE:
        cy(0, 0, 0, 0.1f, 0.1f, 1.1f, 190, 30, 26);
        for (i = 0; i < 5; i++) tube(v3(0, 0.75f, -0.2f + i * 0.1f), v3(0, 0.75f, -0.13f + i * 0.1f), 0.40f - (i & 1) * 0.04f, 0.40f - (i & 1) * 0.04f, rgb(226, 216, 190), 14);
        tube(v3(0, 0.75f, -0.28f), v3(0, 0.75f, 0.33f), 0.1f, 0.1f, rgb(200, 36, 28), 10);
        break;
    case PR_SANDBAGS:
        for (k = 0; k < 4; k++) for (i = 0; i < (int)((l - 0.3f) / 0.62f); i++) {
            t = -(l - 0.9f) / 2 + i * 0.62f + (k & 1) * 0.3f;
            if (t < (l - 0.6f) / 2) ball(t, 0.14f + k * 0.27f, 0, 0.36f, 0.17f, 0.34f, 168 - (i + k) % 3 * 12, 146 - (i + k) % 3 * 10, 98);
        }
        break;
    case PR_TENT:
        t = l / 2 - 0.25f;
        capPrim();
        for (i = -1; i <= 1; i += 2) {
            capTri(v3(i * t, 0, -(s / 2 - 0.2f)), v3(i * t, 0, s / 2 - 0.2f), v3(i * t, 2.35f, 0));
            capQuad(v3(-t, 0, i * (s / 2 - 0.2f)), v3(t, 0, i * (s / 2 - 0.2f)), v3(t, 2.35f, 0), v3(-t, 2.35f, 0));
        }
        glBegin(GL_TRIANGLES);
        for (i = -1; i <= 1; i += 2) {
            glColor3f(0.30f, 0.36f, 0.20f); glVertex3f(i * t, 0, -(s / 2 - 0.2f)); glVertex3f(i * t, 0, s / 2 - 0.2f); glVertex3f(i * t, 2.35f, 0);
            glColor3f(0.10f, 0.12f, 0.07f); glVertex3f(i * (t + 0.01f), 0, -0.55f); glVertex3f(i * (t + 0.01f), 0, 0.55f); glVertex3f(i * (t + 0.01f), 1.5f, 0);
        }
        glEnd();
        glBegin(GL_QUADS);
        for (k = -1; k <= 1; k += 2) { glColor3f(0.36f + k * 0.04f, 0.43f + k * 0.04f, 0.24f); glVertex3f(-t, 0, k * (s / 2 - 0.2f)); glVertex3f(t, 0, k * (s / 2 - 0.2f)); glVertex3f(t, 2.35f, 0); glVertex3f(-t, 2.35f, 0); }
        glEnd();
        rod(-t - 0.1f, 2.37f, 0, t + 0.1f, 2.37f, 0, 0.05f, 70, 60, 40);
        break;
    case PR_CONTAINER: {
        static const int c[4][3] = { {150,60,40}, {40,90,130}, {70,104,60}, {180,140,40} };
        k = seed % 4;
        bx(0, 0.05f, 0, l - 0.3f, 2.3f, s - 0.4f, c[k][0], c[k][1], c[k][2]);
        for (i = 0; i < (int)((l - 0.5f) / 0.3f); i++) { t = -(l - 0.7f) / 2 + i * 0.3f; bx(t, 0.15f, 0, 0.12f, 2.1f, s - 0.34f, c[k][0] * 4 / 5, c[k][1] * 4 / 5, c[k][2] * 4 / 5); }
        for (i = -1; i <= 1; i += 2) { rod(i * (l - 0.28f) / 2, 0.1f, -0.2f, i * (l - 0.28f) / 2, 2.3f, -0.2f, 0.035f, 200, 200, 205); rod(i * (l - 0.28f) / 2, 0.1f, 0.2f, i * (l - 0.28f) / 2, 2.3f, 0.2f, 0.035f, 200, 200, 205); }
        break; }
    case PR_JEEP:
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) wheel3(i * (l - 2.0f) / 2, k * (s - 1.6f) / 2, 0.46f, 0.36f);
        bx(0, 0.5f, 0, l - 0.9f, 0.55f, s - 1.6f, 92, 104, 60); bx(-0.5f, 1.05f, 0, l - 2.8f, 0.4f, s - 1.7f, 82, 94, 54);
        rod(0.45f, 1.05f, -0.9f, 0.3f, 1.7f, -0.9f, 0.04f, 40, 44, 30); rod(0.45f, 1.05f, 0.9f, 0.3f, 1.7f, 0.9f, 0.04f, 40, 44, 30); rod(0.3f, 1.7f, -0.9f, 0.3f, 1.7f, 0.9f, 0.04f, 40, 44, 30);
        wheel3(-(l - 0.9f) / 2 - 0.1f, 0, 0.4f, 0.2f);
        break;
    case PR_STALL: {
        static const int c[4][3] = { {200,40,40}, {40,120,190}, {50,150,70}, {230,150,30} };
        k = seed % 4;
        mb(texWood, 0, 0, 0, l - 0.8f, 0.9f, s - 1.4f, 200, 160, 120);
        for (i = -1; i <= 1; i += 2) { rod(i * (l - 0.7f) / 2, 0, -(s - 1.2f) / 2, i * (l - 0.7f) / 2, 2.2f, -(s - 1.2f) / 2, 0.05f, 110, 80, 50); rod(i * (l - 0.7f) / 2, 0, (s - 1.2f) / 2, i * (l - 0.7f) / 2, 2.5f, (s - 1.2f) / 2, 0.05f, 110, 80, 50); }
        for (i = 0; i < 8; i++) { t = -(l - 0.5f) / 2 + (i + 0.5f) * (l - 0.5f) / 8; bx(t, 2.3f, 0, (l - 0.5f) / 8, 0.1f, s - 0.7f, i & 1 ? 245 : c[k][0], i & 1 ? 242 : c[k][1], i & 1 ? 232 : c[k][2]); }
        for (i = 0; i < 30; i++) ball((hashf(i, seed) - 0.5f) * (l - 1.0f), 0.98f, (hashf(i, seed + 1) - 0.5f) * (s - 1.7f), 0.1f, 0.09f, 0.1f, i % 3 == 0 ? 220 : (i % 3 == 1 ? 250 : 90), i % 3 == 0 ? 30 : (i % 3 == 1 ? 150 : 170), 30);
        break; }
    case PR_LAMP:
        cy(0, 0, 0, 0.16f, 0.09f, 0.3f, 36, 40, 44); rod(0, 0.3f, 0, 0, 3.0f, 0, 0.05f, 40, 44, 50);
        cy(0, 3.0f, 0, 0.1f, 0.2f, 0.32f, 255, 232, 150); cy(0, 3.32f, 0, 0.24f, 0.02f, 0.16f, 36, 40, 44);
        break;
    case PR_BENCH:
        for (i = 0; i < 3; i++) mb(texWood, 0, 0.45f, -0.2f + i * 0.2f, l - 0.9f, 0.06f, 0.16f, 205, 160, 115);
        mb(texWood, 0, 0.68f, 0.34f, l - 0.9f, 0.2f, 0.06f, 205, 160, 115);
        for (i = -1; i <= 1; i += 2) { bx(i * (l - 1.2f) / 2, 0, 0, 0.08f, 0.45f, 0.56f, 46, 50, 56); bx(i * (l - 1.2f) / 2, 0.45f, 0.33f, 0.08f, 0.45f, 0.06f, 46, 50, 56); }
        break;
    case PR_MAST:
        mb(texWood, 0, 0, 0, 0.8f, 0.4f, 0.8f, 160, 120, 80);
        cy(0, 0.4f, 0, 0.22f, 0.1f, 7.5f, 150, 106, 62);
        rod(-2.2f, 6.4f, 0, 2.2f, 6.4f, 0, 0.07f, 130, 92, 56); rod(-1.7f, 4.0f, 0, 1.7f, 4.0f, 0, 0.07f, 130, 92, 56);
        mb(texCloth, 0, 4.1f, 0.05f, 3.3f, 2.2f, 0.04f, 245, 240, 220);
        rod(0, 7.6f, 0, 2.5f, 0.5f, 0, 0.012f, 60, 50, 36); rod(0, 7.6f, 0, -2.5f, 0.5f, 0, 0.012f, 60, 50, 36);
        bx(0.35f, 7.6f, 0, 0.7f, 0.4f, 0.02f, 200, 30, 40);
        break;
    case PR_LIFEBOAT:
        for (i = -1; i <= 1; i += 2) bx(i * l * 0.28f, 0, 0, 0.16f, 0.45f, s - 0.7f, 90, 94, 102);
        ball(0, 0.75f, 0, l / 2 - 0.3f, 0.45f, s / 2 - 0.3f, 232, 118, 30);
        bx(0, 0.98f, 0, l - 1.6f, 0.2f, s - 1.0f, 240, 238, 230);
        break;
    case PR_CRATE:
        t = (l < s ? l : s) - 0.3f;
        mb(texWood, 0, 0, 0, l - 0.3f, 1.0f, s - 0.3f, 220, 180, 130);
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) bx(i * (l - 0.3f) / 2, 0, k * (s - 0.3f) / 2, 0.1f, 1.01f, 0.1f, 110, 76, 42);
        for (k = -1; k <= 1; k += 2) { rod(-(l - 0.4f) / 2, 0.05f, k * (s - 0.28f) / 2, (l - 0.4f) / 2, 0.95f, k * (s - 0.28f) / 2, 0.035f, 120, 84, 46); bx(0, 0.92f, k * (s - 0.28f) / 2, l - 0.3f, 0.09f, 0.03f, 110, 76, 42); }
        break;
    case PR_PLANE:
        tube(v3(-l * 0.36f, 1.7f, 0), v3(l * 0.30f, 1.7f, 0), 0.75f, 0.75f, rgb(236, 238, 242), 16);
        tube(v3(l * 0.30f, 1.7f, 0), v3(l * 0.46f, 1.55f, 0), 0.75f, 0.15f, rgb(236, 238, 242), 16);
        tube(v3(-l * 0.36f, 1.7f, 0), v3(-l * 0.48f, 2.0f, 0), 0.75f, 0.18f, rgb(236, 238, 242), 16);
        bx(0.3f, 1.35f, 0, 1.7f, 0.14f, s - 0.4f, 180, 188, 200);
        bx(-l * 0.43f, 2.0f, 0, 0.9f, 0.1f, s * 0.42f, 180, 188, 200); bx(-l * 0.43f, 2.1f, 0, 1.0f, 1.5f, 0.12f, 40, 80, 180);
        for (k = -1; k <= 1; k += 2) {
            tube(v3(0.0f, 1.0f, k * s * 0.24f), v3(1.4f, 1.0f, k * s * 0.24f), 0.34f, 0.38f, rgb(150, 156, 168), 14);
            bx(1.42f, 0.98f, k * s * 0.24f, 0.04f, 0.1f, 0.66f, 40, 44, 52);
            bx(0, 1.75f, k * 0.745f, l * 0.6f, 0.14f, 0.02f, 40, 80, 180);
            for (i = -5; i <= 5; i++) bx(i * l * 0.052f, 1.95f, k * 0.73f, 0.14f, 0.2f, 0.03f, 60, 90, 130);
            wheel3(-0.5f, k * 0.9f, 0.3f, 0.2f); rod(-0.5f, 0.3f, k * 0.9f, -0.2f, 1.35f, k * 0.5f, 0.07f, 100, 106, 116);
        }
        wheel3(l * 0.30f, 0, 0.26f, 0.18f); rod(l * 0.30f, 0.26f, 0, l * 0.30f, 1.1f, 0, 0.06f, 100, 106, 116);
        bx(l * 0.35f, 2.05f, 0, 0.55f, 0.3f, 0.8f, 60, 90, 130);
        break;
    case PR_CART:
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) wheel3(i * (l - 1.4f) / 2, k * 0.5f, 0.22f, 0.14f);
        bx(0, 0.34f, 0, l - 0.8f, 0.1f, 1.2f, 220, 180, 40);
        for (i = 0; i < 6; i++) { static const int c[3][3] = { {40,50,90}, {130,40,40}, {50,50,54} }; k = i % 3;
            bx(-(l - 1.7f) / 2 + (i % 3) * (l - 1.7f) / 2, 0.44f + (i / 3) * 0.35f, (i & 1) * 0.3f - 0.15f, 0.65f, 0.34f, 0.42f, c[k][0], c[k][1], c[k][2]); }
        rod((l - 0.8f) / 2, 0.4f, 0, l / 2, 0.55f, 0, 0.03f, 60, 60, 66);
        break;
    case PR_BED:
        bx(0, 0.28f, 0, l - 0.7f, 0.14f, 1.2f, 160, 168, 180);
        mb(texCloth, 0, 0.42f, 0, l - 0.8f, 0.2f, 1.1f, 244, 246, 250);
        mb(texCloth, -0.25f, 0.62f, 0, l - 1.6f, 0.08f, 1.14f, 110, 170, 210);
        ball((l - 1.3f) / 2, 0.70f, 0, 0.24f, 0.1f, 0.4f, 250, 250, 252);
        for (i = -1; i <= 1; i += 2) { bx(i * (l - 0.66f) / 2, 0, 0, 0.07f, i > 0 ? 1.05f : 0.8f, 1.2f, 190, 196, 208); }
        break;
    case PR_SCREEN:
        for (i = 0; i < 4; i++) { t = -(l - 0.9f) / 2 + i * (l - 0.5f) / 4; mb(texCloth, t, 0.3f, (i & 1) * 0.1f - 0.05f, (l - 0.5f) / 4.2f, 1.55f, 0.05f, 150, 214, 200);
            rod(t - (l - 0.5f) / 8.4f, 0, 0, t - (l - 0.5f) / 8.4f, 1.9f, 0, 0.022f, 190, 196, 205); }
        rod((l - 0.5f) / 2, 0, 0, (l - 0.5f) / 2, 1.9f, 0, 0.022f, 190, 196, 205);
        break;
    case PR_CABINET:
        bx(0, 0, 0, 1.4f, 1.9f, 0.9f, 232, 236, 238);
        for (k = -1; k <= 1; k += 2) {
            bx(0, 0.95f, k * 0.455f, 1.24f, 0.86f, 0.01f, 150, 200, 215); bx(0, 0.08f, k * 0.455f, 1.24f, 0.78f, 0.01f, 214, 220, 224);
            for (i = 0; i < 6; i++) cy(-0.48f + i * 0.19f, 1.4f, k * 0.465f, 0.05f, 0.05f, 0.16f + (i % 3) * 0.04f, i & 1 ? 200 : 60, 110, i & 1 ? 60 : 190);
            bx(0, 1.36f, k * 0.466f, 1.24f, 0.03f, 0.01f, 190, 196, 200); bx(0, 0.95f, k * 0.468f, 0.04f, 0.86f, 0.01f, 232, 236, 238);
            bx(0, 1.62f, k * 0.47f, 0.28f, 0.09f, 0.005f, 40, 160, 90); bx(0, 1.53f, k * 0.47f, 0.09f, 0.28f, 0.005f, 40, 160, 90);
        }
        break;
    case PR_DRIP:
        for (i = 0; i < 4; i++) { float a = i * PI / 2; rod(0, 0.08f, 0, sinf(a) * 0.28f, 0.03f, cosf(a) * 0.28f, 0.02f, 150, 156, 168); }
        rod(0, 0.05f, 0, 0, 1.8f, 0, 0.018f, 190, 196, 208); rod(-0.16f, 1.78f, 0, 0.16f, 1.78f, 0, 0.012f, 190, 196, 208);
        bx(-0.14f, 1.45f, 0, 0.14f, 0.3f, 0.06f, 170, 215, 240); bx(0.14f, 1.52f, 0, 0.12f, 0.23f, 0.05f, 230, 200, 120); rod(-0.14f, 1.45f, 0, -0.05f, 0.7f, 0.05f, 0.006f, 200, 220, 230);
        break;
    case PR_CHAIRS:
        bx(0, 0.3f, 0.05f, l - 0.7f, 0.06f, 0.1f, 90, 96, 106);
        for (i = 0; i < (int)((l - 0.6f) / 0.7f); i++) { t = -(l - 1.3f) / 2 + i * 0.72f;
            bx(t, 0.42f, 0, 0.6f, 0.08f, 0.55f, 40, 110, 180); bx(t, 0.55f, 0.3f, 0.6f, 0.38f, 0.07f, 40, 110, 180); rod(t, 0, 0.05f, t, 0.42f, 0.05f, 0.03f, 90, 96, 106); }
        break;
    case PR_AMBULANCE:
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) wheel3(i * (l - 1.9f) / 2, k * (s - 1.8f) / 2, 0.38f, 0.28f);
        bx(-0.5f, 0.42f, 0, l - 1.8f, 1.85f, s - 1.8f, 240, 196, 30);
        bx((l - 1.9f) / 2, 0.42f, 0, 1.3f, 1.25f, s - 1.8f, 244, 244, 240); bx((l - 1.9f) / 2 + 0.66f, 1.15f, 0, 0.02f, 0.45f, s - 2.0f, 80, 120, 160);
        for (k = -1; k <= 1; k += 2) { bx(-0.5f, 1.0f, k * ((s - 1.8f) / 2 + 0.01f), l - 1.9f, 0.3f, 0.01f, 210, 40, 30); bx(-0.6f, 1.55f, k * ((s - 1.8f) / 2 + 0.015f), 0.5f, 0.15f, 0.01f, 30, 80, 190); bx(-0.6f, 1.375f, k * ((s - 1.8f) / 2 + 0.017f), 0.15f, 0.5f, 0.01f, 30, 80, 190);
            bx((l - 2.1f) / 2, 1.67f, k * 0.35f, 0.35f, 0.14f, 0.3f, 40, 90, 240); }
        break;
    case PR_WRECK:
        glPushMatrix(); glRotatef((seed % 2) ? 7.0f : -6.0f, 0, 1, 0); glRotatef(4, 1, 0, 0);
        capSave(); capRotate((seed % 2) ? 7.0f : -6.0f, 1); capRotate(4, 0);
        carBody(l - 1.1f, s - 1.8f, (seed % 3) == 0 ? 130 : 60, 70, (seed % 3) == 1 ? 140 : 66);
        glPopMatrix();
        capRestore();
        bx((l - 1.1f) / 2, 0.8f, 0.1f, 0.5f, 0.2f, 1.2f, 50, 46, 44);
        for (i = 0; i < 14; i++) bx((hashf(i, seed) - 0.5f) * l * 0.9f, 0, (hashf(i, seed + 1) - 0.5f) * s * 0.9f, 0.08f, 0.02f, 0.06f, 180, 210, 220);
        for (i = 0; i < 5; i++) ball((l - 1.1f) / 2, 1.2f + i * 0.28f, 0.1f * i, 0.16f + i * 0.06f, 0.16f + i * 0.05f, 0.16f + i * 0.06f, 80 + i * 18, 80 + i * 18, 84 + i * 18);
        break;
    case PR_CONE:
        bx(0, 0, 0, 0.5f, 0.05f, 0.5f, 40, 40, 44); cy(0, 0.05f, 0, 0.2f, 0.12f, 0.3f, 240, 100, 20); cy(0, 0.35f, 0, 0.12f, 0.09f, 0.14f, 245, 245, 240); cy(0, 0.49f, 0, 0.09f, 0.03f, 0.22f, 240, 100, 20);
        break;
    case PR_COUNTER:
        mb(texSteel, 0, 0, 0, l - 0.3f, 0.9f, s - 0.6f, 255, 255, 255);
        bx(0, 0.9f, 0, l - 0.2f, 0.08f, s - 0.5f, 196, 200, 208);
        for (i = 0; i < (int)(l / 1.4f); i++) { t = -(l - 1.2f) / 2 + i * 1.35f;
            if (i & 1) { mb(texWood, t, 0.98f, 0, 0.6f, 0.05f, 0.45f, 240, 200, 150); ball(t - 0.12f, 1.09f, 0, 0.09f, 0.07f, 0.09f, 210, 40, 30); ball(t + 0.12f, 1.09f, 0.05f, 0.14f, 0.06f, 0.07f, 80, 150, 50); }
            else { cy(t, 0.98f, 0, 0.2f, 0.22f, 0.26f, 170, 174, 184); cy(t, 1.24f, 0, 0.23f, 0.2f, 0.04f, 120, 124, 134); } }
        break;
    case PR_STOVE:
        bx(0, 0, 0, l - 0.3f, 1.0f, s - 0.7f, 176, 180, 190);
        for (i = 0; i < 3; i++) { t = -(l - 2.0f) / 2 + i * (l - 2.0f) / 2;
            cy(t, 1.0f, 0, 0.27f, 0.27f, 0.03f, 36, 36, 40); cy(t, 1.03f, 0, 0.16f, 0.16f, 0.02f, 60, 130, 255);
            cy(t, 1.07f, 0, 0.2f, 0.22f, 0.2f + 0.08f * i, 120, 124, 134);
            for (k = -1; k <= 1; k += 2) { bx(t, 0.2f, k * ((s - 0.7f) / 2 + 0.01f), 0.9f, 0.55f, 0.01f, 60, 64, 72); bx(t, 0.8f, k * ((s - 0.7f) / 2 + 0.015f), 0.7f, 0.05f, 0.02f, 220, 224, 230); } }
        bx(0, 2.5f, 0, l - 0.5f, 0.35f, s - 0.8f, 150, 156, 168);
        break;
    case PR_FRIDGE:
        bx(0, 0, 0, 1.5f, 2.2f, 1.4f, 214, 218, 226);
        for (k = -1; k <= 1; k += 2) { bx(0, 1.42f, k * 0.705f, 1.5f, 0.03f, 0.01f, 90, 96, 106); bx(0.52f, 1.6f, k * 0.72f, 0.06f, 0.45f, 0.04f, 110, 116, 128); bx(0.52f, 0.7f, k * 0.72f, 0.06f, 0.55f, 0.04f, 110, 116, 128); }
        break;
    case PR_MINECART:
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) wheel3(i * (l - 1.9f) / 2, k * 0.55f, 0.24f, 0.12f);
        mb(texSteel, 0, 0.35f, 0, l - 1.2f, 0.65f, 1.15f, 255, 220, 190);
        bx(0, 1.0f, 0, l - 1.1f, 0.08f, 1.25f, 70, 62, 56);
        for (i = 0; i < 16; i++) ball((hashf(i, seed) - 0.5f) * (l - 1.7f), 1.08f + hashf(i, seed + 2) * 0.1f, (hashf(i, seed + 1) - 0.5f) * 0.8f, 0.18f, 0.13f, 0.16f, 24 + i % 3 * 8, 24 + i % 3 * 8, 28 + i % 3 * 8);
        break;
    case PR_SUPPORT:
        for (i = -1; i <= 1; i += 2) mb(texBark, i * 0.2f, 0, 0, 0.22f, 3.15f, 0.22f, 230, 210, 180);
        mb(texBark, 0, 3.15f, 0, 2.0f, 0.25f, 0.3f, 230, 210, 180);
        rod(-0.2f, 2.5f, 0, -0.75f, 3.15f, 0, 0.07f, 100, 70, 44); rod(0.2f, 2.5f, 0, 0.75f, 3.15f, 0, 0.07f, 100, 70, 44);
        cy(0, 2.6f, 0.18f, 0.07f, 0.1f, 0.18f, 255, 210, 90);
        break;
    case PR_ROCKS:
        for (i = 0; i < 9; i++) { float px = (hashf(i, seed) - 0.5f) * 1.1f, pz = (hashf(i, seed + 1) - 0.5f) * 1.1f, r = 0.24f + hashf(i, seed + 2) * 0.24f;
            k = (int)(hashf(i, seed + 3) * 36); ball(px, r * 0.75f + (i > 5 ? 0.45f : 0), pz, r * 1.15f, r, r, 108 + k, 104 + k, 100 + k); }
        break;
    case PR_SCAFFOLD:
        for (i = 0; i <= 3; i++) { t = -(l - 0.4f) / 2 + i * (l - 0.4f) / 3;
            for (k = -1; k <= 1; k += 2) rod(t, 0, k * 0.65f, t, 3.0f, k * 0.65f, 0.04f, 150, 154, 164);
            rod(t, 1.4f, -0.65f, t, 1.4f, 0.65f, 0.03f, 150, 154, 164); }
        mb(texWood, 0, 1.45f, 0, l - 0.2f, 0.1f, 1.45f, 230, 190, 130); mb(texWood, 0, 2.9f, 0, l - 0.2f, 0.1f, 1.45f, 230, 190, 130);
        for (k = -1; k <= 1; k += 2) { rod(-(l - 0.4f) / 2, 0.1f, k * 0.67f, 0, 1.4f, k * 0.67f, 0.025f, 230, 170, 30); rod((l - 0.4f) / 2, 0.1f, k * 0.67f, 0, 1.4f, k * 0.67f, 0.025f, 230, 170, 30); rod(-(l - 0.4f) / 2, 2.0f, k * 0.65f, (l - 0.4f) / 2, 2.0f, k * 0.65f, 0.025f, 230, 170, 30); }
        break;
    case PR_BRICKS:
        mb(texWood, 0, 0, 0, 1.45f, 0.14f, 1.45f, 220, 190, 140);
        for (k = 0; k < 6; k++) for (i = 0; i < 4; i++) for (t = 0; t < 2; t += 1)
            bx(-0.5f + i * 0.34f, 0.14f + k * 0.16f, -0.34f + t * 0.68f, 0.31f, 0.14f, 0.62f, 176 + (i + k) % 3 * 12, 74 + (i + k) % 2 * 8, 48);
        break;
    case PR_MIXER:
        wheel3(-0.35f, 0.4f, 0.22f, 0.14f); wheel3(-0.35f, -0.4f, 0.22f, 0.14f);
        rod(-0.35f, 0.25f, 0, 0.45f, 0.25f, 0, 0.07f, 60, 64, 70); rod(0, 0.25f, 0, 0, 0.9f, 0, 0.08f, 60, 64, 70);
        tube(v3(-0.25f, 0.75f, 0), v3(0.1f, 1.1f, 0), 0.30f, 0.52f, rgb(240, 130, 24), 14);
        tube(v3(0.1f, 1.1f, 0), v3(0.4f, 1.45f, 0), 0.52f, 0.28f, rgb(240, 130, 24), 14);
        tube(v3(0.40f, 1.45f, 0), v3(0.43f, 1.49f, 0), 0.24f, 0.22f, rgb(130, 130, 126), 14);
        break;
    case PR_EXCAVATOR:
        for (k = -1; k <= 1; k += 2) { bx(0, 0.05f, k * 1.25f, l - 2.0f, 0.65f, 0.55f, 40, 40, 42); for (i = -2; i <= 2; i++) wheel3(i * (l - 2.8f) / 4, k * 1.53f, 0.3f, 0.04f); }
        bx(-0.3f, 0.7f, 0, l - 2.4f, 0.8f, 2.4f, 244, 186, 20);
        bx(-0.1f, 1.5f, 0.6f, 1.4f, 1.1f, 1.0f, 244, 186, 20); bx(-0.1f, 1.7f, 0.6f, 1.42f, 0.7f, 0.86f, 90, 130, 160);
        bx(-1.5f, 1.5f, 0, 0.8f, 0.5f, 2.2f, 214, 160, 16);
        rod(0.4f, 1.4f, -0.5f, 1.7f, 3.4f, -0.5f, 0.18f, 244, 186, 20); rod(1.7f, 3.4f, -0.5f, 2.7f, 1.2f, -0.5f, 0.14f, 244, 186, 20);
        bx(2.65f, 0.65f, -0.5f, 0.7f, 0.55f, 0.9f, 70, 66, 60);
        break;
    case PR_TRANSFORMER:
        mb(texStone, 0, 0, 0, l - 0.4f, 0.3f, s - 0.4f, 200, 200, 196);
        bx(0, 0.3f, 0, l - 1.8f, 1.6f, s - 1.4f, 112, 130, 128);
        for (i = 0; i < 10; i++) for (k = -1; k <= 1; k += 2) bx(-(l - 2.4f) / 2 + i * (l - 2.4f) / 9, 0.5f, k * ((s - 1.4f) / 2 + 0.22f), 0.08f, 1.25f, 0.42f, 94, 112, 110);
        for (i = -1; i <= 1; i++) { cy(i * 0.9f, 1.9f, 0, 0.08f, 0.08f, 0.7f, 200, 206, 210); for (k = 0; k < 4; k++) cy(i * 0.9f, 1.95f + k * 0.15f, 0, 0.17f, 0.12f, 0.07f, 130, 66, 40); ball(i * 0.9f, 2.65f, 0, 0.07f, 0.07f, 0.07f, 200, 130, 70); }
        tube(v3(-1.2f, 2.2f, -0.5f), v3(1.2f, 2.2f, -0.5f), 0.22f, 0.22f, rgb(104, 122, 120), 12);
        bx(l / 2 - 0.9f, 1.1f, 0, 0.02f, 0.4f, 0.5f, 244, 200, 20);
        break;
    case PR_SWITCHGEAR:
        for (i = 0; i < (int)((l - 0.2f) / 0.85f); i++) {
            t = -(l - 1.1f) / 2 + i * 0.86f;
            bx(t, 0, 0, 0.84f, 2.2f, 1.3f, 190, 194, 198);
            for (k = -1; k <= 1; k += 2) {
                bx(t, 0.1f, k * 0.655f, 0.74f, 1.95f, 0.01f, 208, 212, 214);
                bx(t - 0.18f, 1.65f, k * 0.665f, 0.22f, 0.22f, 0.01f, 30, 34, 40); bx(t - 0.18f, 1.74f, k * 0.673f, 0.18f, 0.02f, 0.005f, 240, 240, 240);
                ball(t + 0.1f, 1.8f, k * 0.67f, 0.04f, 0.04f, 0.02f, 40, 220, 70); ball(t + 0.24f, 1.8f, k * 0.67f, 0.04f, 0.04f, 0.02f, 230, 40, 30);
                bx(t, 1.05f, k * 0.668f, 0.14f, 0.3f, 0.03f, 220, 40, 30); bx(t, 0.55f, k * 0.665f, 0.3f, 0.2f, 0.01f, 244, 200, 20);
            }
        }
        break;
    case PR_INSULATOR:
        mb(texStone, 0, 0, 0, 0.7f, 0.3f, 0.7f, 200, 200, 196);
        rod(0, 0.3f, 0, 0, 2.4f, 0, 0.09f, 150, 156, 166);
        for (k = 0; k < 7; k++) cy(0, 2.4f + k * 0.13f, 0, 0.2f, 0.1f, 0.08f, 120, 60, 36);
        rod(-0.8f, 3.35f, 0, 0.8f, 3.35f, 0, 0.035f, 190, 130, 80);
        break;
    case PR_DRUM:
        for (k = -1; k <= 1; k += 2) tube(v3(0, 0.6f, k * 0.45f), v3(0, 0.6f, k * 0.56f), 0.6f, 0.6f, rgb(190, 142, 86), 16);
        tube(v3(0, 0.6f, -0.45f), v3(0, 0.6f, 0.45f), 0.42f, 0.42f, rgb(34, 34, 38), 16);
        for (i = -2; i <= 2; i++) tube(v3(0, 0.6f, i * 0.16f - 0.02f), v3(0, 0.6f, i * 0.16f + 0.02f), 0.44f, 0.44f, rgb(200, 110, 50), 16);
        break;
    case PR_CORN:
        if (curMap == 35) {                                              /* Rezydencja: miskant chinski - lekka kepa: skrzyzowane paski lodyg i trojkatne klosy (kule i wzrok ich nie omijaja: zapis do capTri) */
            int n = propInterior ? 3 : 9;
            if (capOn) capPrim();
            glBegin(GL_TRIANGLES);
            for (i = 0; i < n; i++) {
                float a = hashf(i, seed) * 6.2832f, r = hashf(i, 3) * 0.4f, h = 2.9f + hashf(i, 9) * 0.8f, ca = cosf(a), sa = sinf(a);
                float bx0 = ca * r, bz0 = sa * r, tx = bx0 + ca * 0.38f, tz = bz0 + sa * 0.38f, py = h - 0.05f, qx = tx + ca * 0.12f, qz = tz + sa * 0.12f, qy = h + 0.45f, o;
                glColor3f(0.62f, 0.50f, 0.30f);
                for (o = 0; o < 2; o++) {
                    float ox = o ? 0.03f : 0, oz = o ? 0 : 0.03f;
                    CORN_TRI(bx0 - ox, 0, bz0 - oz, bx0 + ox, 0, bz0 + oz, tx + ox * 0.4f, h, tz + oz * 0.4f);
                    CORN_TRI(bx0 - ox, 0, bz0 - oz, tx + ox * 0.4f, h, tz + oz * 0.4f, tx - ox * 0.4f, h, tz - oz * 0.4f);
                }
                glColor3f(0.90f, 0.82f, 0.66f);
                CORN_TRI(tx - 0.13f, py, tz, tx + 0.13f, py, tz, qx, qy, qz);
                glColor3f(0.84f, 0.75f, 0.58f);
                CORN_TRI(tx, py, tz - 0.13f, tx, py, tz + 0.13f, qx, qy, qz);
                glColor3f(0.95f, 0.88f, 0.72f);
                CORN_TRI(tx - 0.09f, py + 0.12f, tz - 0.09f, tx + 0.09f, py + 0.12f, tz + 0.09f, qx, qy + 0.08f, qz);
            }
            glEnd();
            break;
        }
        for (i = 0; i < (int)(l / 0.3f); i++) for (k = -1; k <= 1; k++) {
            float px = -(l - 0.4f) / 2 + i * 0.3f + hashf(i, k + seed) * 0.1f, pz = k * 0.45f + hashf(k + 5, i) * 0.14f, h = 1.7f + hashf(i, k + 9) * 0.45f;
            rod(px, 0, pz, px, h, pz, 0.022f, 120, 150, 50);
            rod(px, h * 0.45f, pz, px + 0.24f, h * 0.62f, pz + 0.1f, 0.018f, 96, 150, 44); rod(px, h * 0.65f, pz, px - 0.2f, h * 0.8f, pz - 0.14f, 0.018f, 110, 160, 50);
            ball(px + 0.05f, h * 0.6f, pz, 0.045f, 0.13f, 0.045f, 238, 200, 60); ball(px, h, pz, 0.04f, 0.12f, 0.04f, 200, 180, 90);
        }
        break;
    case PR_HAY:
        mb(texHay, 0, 0, 0, 1.55f, 0.55f, 1.55f, 255, 255, 255); mb(texHay, 0.04f, 0.56f, -0.03f, 1.45f, 0.54f, 1.5f, 240, 240, 220);
        for (i = -1; i <= 1; i += 2) { bx(i * 0.4f, 0, 0, 0.05f, 0.56f, 1.58f, 150, 60, 40); bx(i * 0.4f + 0.04f, 0.56f, -0.03f, 0.05f, 0.55f, 1.53f, 150, 60, 40); }
        break;
    case PR_TRACTOR:
        for (k = -1; k <= 1; k += 2) { wheel3(-1.2f, k * 1.15f, 0.9f, 0.45f); wheel3(1.5f, k * 0.95f, 0.5f, 0.32f); bx(-1.2f, 1.75f, k * 1.15f, 1.2f, 0.12f, 0.5f, 40, 130, 50); }
        bx(0.7f, 0.65f, 0, 2.1f, 0.75f, 1.0f, 46, 140, 54); bx(-1.0f, 0.8f, 0, 1.5f, 0.5f, 1.5f, 46, 140, 54);
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) rod(-1.0f + i * 0.6f, 1.3f, k * 0.65f, -1.0f + i * 0.5f, 2.35f, k * 0.6f, 0.04f, 40, 44, 40);
        bx(-1.0f, 2.35f, 0, 1.4f, 0.1f, 1.4f, 240, 200, 30);
        rod(1.1f, 1.4f, 0.25f, 1.1f, 2.4f, 0.25f, 0.08f, 50, 50, 54); bx(1.78f, 0.9f, 0, 0.06f, 0.3f, 0.8f, 190, 196, 200);
        break;
    case PR_SHELF:
        for (i = 0; i <= (int)(l / 2); i++) { t = -(l - 0.3f) / 2 + i * (l - 0.3f) / (int)(l / 2); for (k = -1; k <= 1; k += 2) rod(t, 0, k * 0.62f, t, 2.5f, k * 0.62f, 0.035f, 70, 90, 140); }
        for (k = 0; k < 4; k++) {
            bx(0, 0.12f + k * 0.7f, 0, l - 0.2f, 0.06f, 1.35f, 220, 130, 40);
            if (k < 3) for (i = 0; i < (int)(l / 0.62f); i++) {
                float h = 0.28f + hashf(i, k + seed) * 0.28f;
                mb(texCard, -(l - 0.9f) / 2 + i * 0.62f, 0.18f + k * 0.7f, 0, 0.52f, h, 0.9f + hashf(k, i) * 0.3f, 255, 255 - (int)(hashf(i, k) * 40), 240);
            }
        }
        break;
    case PR_PARCELS:
        mb(texCard, -0.2f, 0, -0.15f, 0.9f, 0.6f, 0.9f, 255, 255, 255); mb(texCard, 0.45f, 0, 0.35f, 0.6f, 0.45f, 0.6f, 220, 220, 200);
        mb(texCard, -0.1f, 0.6f, -0.1f, 0.7f, 0.45f, 0.65f, 255, 240, 220); mb(texCard, 0.4f, 0.45f, 0.3f, 0.4f, 0.3f, 0.42f, 255, 255, 255); mb(texCard, -0.4f, 0, 0.5f, 0.5f, 0.35f, 0.4f, 240, 230, 210);
        break;
    case PR_CONVEYOR:
        for (i = 0; i <= 8; i++) { t = -(l - 0.6f) / 2 + i * (l - 0.6f) / 8; for (k = -1; k <= 1; k += 2) rod(t, 0, k * 0.55f, t, 0.7f, k * 0.55f, 0.04f, 90, 96, 106); }
        bx(0, 0.7f, 0, l - 0.3f, 0.12f, 1.3f, 40, 42, 46);
        for (k = -1; k <= 1; k += 2) bx(0, 0.74f, k * 0.68f, l - 0.3f, 0.16f, 0.07f, 240, 190, 30);
        for (i = 0; i < (int)(l / 0.35f); i++) bx(-(l - 0.6f) / 2 + i * 0.35f, 0.82f, 0, 0.05f, 0.01f, 1.25f, 90, 94, 102);
        for (i = 0; i < 5; i++) mb(texCard, -(l - 2.0f) / 2 + i * (l - 2.0f) / 4, 0.83f, hashf(i, seed) * 0.3f - 0.15f, 0.5f + hashf(i, 3) * 0.3f, 0.2f + hashf(i, 4) * 0.2f, 0.6f, 255, 255, 255);
        break;
    case PR_MAILBOX:
        cy(0, 0, 0, 0.12f, 0.1f, 0.45f, 50, 50, 54);
        bx(0, 0.45f, 0, 0.62f, 0.82f, 0.5f, 200, 30, 28); tube(v3(-0.31f, 1.27f, 0), v3(0.31f, 1.27f, 0), 0.25f, 0.25f, rgb(200, 30, 28), 14);
        for (k = -1; k <= 1; k += 2) { bx(0, 1.12f, k * 0.255f, 0.42f, 0.05f, 0.01f, 30, 20, 20); bx(0, 0.68f, k * 0.255f, 0.34f, 0.24f, 0.01f, 240, 200, 40); rod(-0.14f, 0.9f, k * 0.265f, 0, 0.76f, k * 0.265f, 0.008f, 40, 30, 20); rod(0.14f, 0.9f, k * 0.265f, 0, 0.76f, k * 0.265f, 0.008f, 40, 30, 20); }
        break;
    case PR_JUDGEBENCH:
        mb(texWood, 0, 0, 0.3f, l - 0.2f, 0.35f, s - 0.3f, 150, 110, 80);
        mb(texWood, 0, 0.35f, -0.2f, l - 0.6f, 1.05f, 0.55f, 170, 118, 80);
        mb(texWood, 0, 1.4f, -0.22f, l - 0.4f, 0.1f, 0.72f, 130, 88, 60);
        for (i = -2; i <= 2; i++) bx(i * (l - 1.4f) / 4.6f, 0.55f, -0.49f, (l - 1.4f) / 6, 0.65f, 0.02f, 96, 58, 36);
        for (i = -1; i <= 1; i++) { mb(texCloth, i * 1.6f, 0.35f, 0.55f, 0.7f, i ? 1.7f : 2.2f, 0.14f, 120, 20, 40); ball(i * 1.6f, i ? 2.1f : 2.6f, 0.55f, 0.1f, 0.1f, 0.1f, 224, 184, 60); }
        cy(0.5f, 1.5f, -0.2f, 0.12f, 0.12f, 0.04f, 90, 54, 30); rod(0.5f, 1.56f, -0.2f, 0.86f, 1.52f, -0.35f, 0.025f, 130, 84, 50); tube(v3(0.43f, 1.58f, -0.2f), v3(0.57f, 1.58f, -0.2f), 0.06f, 0.06f, rgb(100, 60, 34), 10);
        break;
    case PR_BOOKCASE:
        mb(texWood, 0, 0, 0, l - 0.3f, 0.1f, 1.5f, 130, 90, 60); mb(texWood, 0, 2.72f, 0, l - 0.2f, 0.1f, 1.6f, 130, 90, 60);
        mb(texWood, 0, 0.1f, 0, l - 0.3f, 2.62f, 0.1f, 100, 66, 44);
        for (i = -1; i <= 1; i += 2) mb(texWood, i * (l - 0.36f) / 2, 0.1f, 0, 0.1f, 2.62f, 1.5f, 140, 96, 64);
        for (k = 0; k < 5; k++) { mb(texWood, 0, 0.1f + k * 0.52f, 0, l - 0.4f, 0.05f, 1.45f, 150, 104, 70);
            books(0, 0.15f + k * 0.52f, 0.5f, l - 0.5f, seed + k * 7); books(0, 0.15f + k * 0.52f, -0.5f, l - 0.5f, seed + k * 13); }
        break;
    case PR_WELL:
        t = (s < l ? s : l) / 2 - 0.35f;
        cy(0, 0, 0, t, t, 0.9f, 164, 150, 134); cy(0, 0.9f, 0, t * 1.08f, t * 1.08f, 0.1f, 190, 180, 164); cy(0, 1.0f, 0, t * 0.78f, t * 0.78f, 0.02f, 24, 44, 60);
        for (i = -1; i <= 1; i += 2) rod(i * t * 0.9f, 0.9f, 0, i * t * 0.9f, 2.4f, 0, 0.08f, 120, 84, 52);
        rod(-t, 2.0f, 0, t, 2.0f, 0, 0.06f, 100, 70, 44); rod(0, 2.0f, 0, 0, 1.35f, 0, 0.012f, 90, 70, 40); cy(0, 1.12f, 0, 0.13f, 0.17f, 0.24f, 120, 90, 56);
        capPrim();
        for (k = -1; k <= 1; k += 2) capQuad(v3(-t * 1.2f, 2.35f, k * t), v3(t * 1.2f, 2.35f, k * t), v3(t * 1.2f, 3.0f, 0), v3(-t * 1.2f, 3.0f, 0));
        for (k = -1; k <= 1; k += 2) { glBegin(GL_QUADS); glColor3f(0.55f + k * 0.05f, 0.2f, 0.14f); glVertex3f(-t * 1.2f, 2.35f, k * t); glVertex3f(t * 1.2f, 2.35f, k * t); glVertex3f(t * 1.2f, 3.0f, 0); glVertex3f(-t * 1.2f, 3.0f, 0); glEnd(); }
        break;
    case PR_MODULE:
        t = s / 2 - 0.25f;
        bx(0, 0, 0, l - 0.4f, 0.4f, s - 0.4f, 120, 124, 136);
        tube(v3(-(l - 1.2f) / 2, 1.45f, 0), v3((l - 1.2f) / 2, 1.45f, 0), 1.35f, 1.35f, rgb(220, 224, 232), 20);
        for (i = -1; i <= 1; i += 2) { ball(i * (l - 1.2f) / 2, 1.45f, 0, 0.5f, 1.35f, 1.35f, 190, 196, 208); bx(i * 1.4f, 0.1f, 0, 0.35f, 2.75f, t * 1.5f, 170, 176, 190); }
        for (k = -1; k <= 1; k += 2) { bx(0, 0.4f, k * 1.36f, 1.1f, 1.7f, 0.1f, 90, 96, 112); ball(0, 1.6f, k * 1.42f, 0.24f, 0.24f, 0.04f, 80, 200, 240); bx(-1.4f, 1.5f, k * (t * 0.75f + 0.02f), 0.3f, 0.4f, 0.02f, 60, 110, 220); }
        rod(1.8f, 2.6f, 0, 1.8f, 4.2f, 0, 0.03f, 180, 184, 196); ball(1.8f, 4.2f, 0, 0.1f, 0.1f, 0.1f, 240, 60, 40);
        break;
    case PR_ROVER:
        for (i = -1; i <= 1; i++) for (k = -1; k <= 1; k += 2) { wheel3(i * (l - 2.2f) / 2, k * 1.2f, 0.42f, 0.34f); rod(i * (l - 2.2f) / 2, 0.42f, k * 1.1f, i * 0.8f, 0.8f, k * 0.7f, 0.05f, 150, 154, 166); }
        bx(0, 0.75f, 0, l - 2.0f, 0.45f, 1.6f, 214, 218, 226); bx(0.7f, 1.2f, 0, 1.1f, 0.4f, 1.3f, 80, 150, 190);
        bx(-1.0f, 1.2f, 0, 1.4f, 0.12f, 2.2f, 36, 54, 120); rod(-0.2f, 1.2f, 0, -0.2f, 2.5f, 0, 0.035f, 180, 184, 196);
        tube(v3(-0.2f, 2.5f, 0), v3(-0.05f, 2.62f, 0), 0.1f, 0.42f, rgb(228, 230, 236), 14);
        break;
    case PR_SOLAR:
        for (i = -1; i <= 1; i += 2) rod(i * (l - 1.8f) / 2, 0, 0, i * (l - 1.8f) / 2, 1.0f, 0, 0.06f, 150, 154, 166);
        glPushMatrix(); glTranslatef(0, 1.1f, 0); glRotatef(28, 1, 0, 0);
        capSave(); capTranslate(0, 1.1f, 0); capRotate(28, 0);
        bx(0, 0, 0, l - 0.5f, 0.07f, 1.4f, 190, 194, 204);
        for (i = 0; i < 6; i++) for (k = -1; k <= 1; k += 2) bx(-(l - 0.9f) / 2 + i * (l - 0.9f) / 5, 0.071f, k * 0.33f, (l - 1.2f) / 6, 0.005f, 0.6f, 30, 50, 130);
        glPopMatrix();
        capRestore();
        break;
    case PR_PODIUM:
        t = (s < l ? s : l) / 2 - 0.3f;
        cy(0, 0, 0, t, t * 0.8f, 0.82f, 40, 90, 200); cy(0, 0.82f, 0, t * 0.85f, t * 0.85f, 0.1f, 240, 200, 40); cy(0, 0.1f, 0, t * 0.985f, t * 0.96f, 0.12f, 220, 40, 40);
        for (i = 0; i < 10; i++) { float a = i * PI / 5; ball(sinf(a) * t * 0.9f, 0.5f, cosf(a) * t * 0.9f, 0.09f, 0.09f, 0.09f, 245, 240, 230); }
        break;
    case PR_BALL: {
        static const int c[3][3] = { {220,40,40}, {40,100,220}, {60,170,70} };
        k = seed % 3;
        ball(0, 0.6f, 0, 0.6f, 0.6f, 0.6f, c[k][0], c[k][1], c[k][2]);
        cy(0, 0.52f, 0, 0.605f, 0.605f, 0.16f, 244, 220, 60); ball(0, 1.16f, 0, 0.18f, 0.06f, 0.18f, 245, 245, 240);
        break; }
    case PR_CANNON:
        for (k = -1; k <= 1; k += 2) wheel3(-0.2f, k * 0.55f, 0.55f, 0.18f);
        tube(v3(-l * 0.28f, 0.7f, 0), v3(l * 0.28f, 1.3f, 0), 0.44f, 0.3f, rgb(54, 56, 66), 16);
        tube(v3(l * 0.26f, 1.28f, 0), v3(l * 0.30f, 1.322f, 0), 0.36f, 0.36f, rgb(214, 170, 50), 16);
        ball(-l * 0.28f, 0.7f, 0, 0.4f, 0.4f, 0.4f, 54, 56, 66);
        bx(-0.5f, 0.15f, 0, 1.2f, 0.3f, 0.7f, 150, 40, 36);
        break;
    case PR_CHIMNEY:
        for (i = 0; i < (int)(l / 2); i++) {
            t = -(l / 2) + 1.0f + i * 2.0f;
            for (k = 0; k < 12; k++) bx(t, k * 0.16f, 0, 1.2f - (k & 1) * 0.03f, 0.15f, 1.0f - (k & 1) * 0.03f, 150 + (k % 3) * 14, 70 + (k % 2) * 8, 50);
            bx(t, 1.92f, 0, 1.38f, 0.14f, 1.18f, 150, 146, 140);
            cy(t - 0.3f, 2.06f, 0, 0.16f, 0.13f, 0.4f, 90, 80, 76); cy(t + 0.3f, 2.06f, 0, 0.16f, 0.13f, 0.4f, 90, 80, 76);
            ball(t - 0.3f, 2.72f, 0.05f, 0.18f, 0.14f, 0.18f, 150, 140, 140); ball(t - 0.22f, 2.98f, 0.1f, 0.24f, 0.16f, 0.24f, 176, 166, 166);
        }
        break;
    case PR_SKYLIGHT:
        bx(0, 0, 0, l - 0.4f, 0.4f, s - 0.4f, 110, 100, 96);
        capPrim();
        for (k = -1; k <= 1; k += 2) capQuad(v3(-(l - 0.6f) / 2, 0.4f, k * (s - 0.6f) / 2), v3((l - 0.6f) / 2, 0.4f, k * (s - 0.6f) / 2),
                                             v3((l - 0.6f) / 2, 0.82f, 0), v3(-(l - 0.6f) / 2, 0.82f, 0));
        glBegin(GL_QUADS);
        for (k = -1; k <= 1; k += 2) { glColor3f(0.55f + k * 0.08f, 0.72f + k * 0.08f, 0.85f); glVertex3f(-(l - 0.6f) / 2, 0.4f, k * (s - 0.6f) / 2); glVertex3f((l - 0.6f) / 2, 0.4f, k * (s - 0.6f) / 2); glVertex3f((l - 0.6f) / 2, 0.82f, 0); glVertex3f(-(l - 0.6f) / 2, 0.82f, 0); }
        glEnd();
        for (i = 0; i <= 5; i++) { t = -(l - 0.6f) / 2 + i * (l - 0.6f) / 5; rod(t, 0.41f, -(s - 0.6f) / 2, t, 0.83f, 0, 0.025f, 60, 56, 56); rod(t, 0.83f, 0, t, 0.41f, (s - 0.6f) / 2, 0.025f, 60, 56, 56); }
        break;
    case PR_PINE:
        if (curMap == 35) cy(0, 0, 0, 0.52f, 0.40f, 2.05f, 104, 72, 50);           /* Rezydencja: gruby pien starej sosny (sr. ok. 1 m) - schowa postac, kule nie przechodza */
        else mb(texBark, 0, 0, 0, 0.34f, 2.0f, 0.34f, 255, 230, 210);
        for (i = 0; i < 5; i++) cy(0, 1.9f + i * 0.72f, 0, 1.25f - i * 0.2f, 0.12f, 1.15f, 24 + i * 5, 76 + i * 8, 40 + i * 3);
        break;
    case PR_OAK:
        cy(0, 0, 0, 0.30f, 0.22f, 2.4f, 96, 68, 44);
        for (i = 0; i < 10; i++) { float a = i * 2.4f, r = i < 3 ? 0.2f : 0.75f;
            ball(sinf(a) * r, 2.9f + (i % 4) * 0.28f, cosf(a) * r, 0.75f, 0.6f, 0.75f, 46 + (i % 3) * 18, 108 + (i % 3) * 20, 36 + (i % 2) * 10); }
        break;
    case PR_LOG:
        for (k = 0; k < 3; k++) {
            float z = k == 2 ? 0 : (k ? 0.3f : -0.3f), y = k == 2 ? 0.56f : 0.3f;
            tube(v3(-(l - 0.8f) / 2, y, z), v3((l - 0.8f) / 2, y, z), 0.29f, 0.29f, rgb(104, 74, 48), 12);
            for (i = -1; i <= 1; i += 2) tube(v3(i * (l - 0.8f) / 2, y, z), v3(i * ((l - 0.8f) / 2 + 0.02f), y, z), 0.25f, 0.25f, rgb(212, 168, 110), 12);
        }
        break;
    case PR_STUMP:
        cy(0, 0, 0, 0.52f, 0.40f, 0.55f, 100, 72, 46); cy(0, 0.55f, 0, 0.38f, 0.38f, 0.03f, 208, 166, 108); cy(0, 0.58f, 0, 0.24f, 0.24f, 0.01f, 180, 136, 84); cy(0, 0.59f, 0, 0.1f, 0.1f, 0.01f, 208, 166, 108);
        ball(0.35f, 0.12f, 0.35f, 0.07f, 0.04f, 0.07f, 220, 40, 30); cy(0.35f, 0, 0.35f, 0.025f, 0.025f, 0.12f, 240, 236, 220);
        break;
    case PR_HUNTSTAND:
        for (i = -1; i <= 1; i += 2) for (k = -1; k <= 1; k += 2) rod(i * 1.25f, 0, k * 1.25f, i * 0.85f, 3.0f, k * 0.85f, 0.09f, 130, 94, 60);
        for (k = -1; k <= 1; k += 2) { rod(-1.2f, 0.3f, k * 1.2f, 1.0f, 2.4f, k * 1.0f, 0.05f, 120, 86, 54); rod(1.2f, 0.3f, k * 1.2f, -1.0f, 2.4f, k * 1.0f, 0.05f, 120, 86, 54); }
        mb(texWood, 0, 3.0f, 0, 2.0f, 0.14f, 2.0f, 220, 180, 130);
        mb(texWood, 0, 3.14f, 0.95f, 2.0f, 1.0f, 0.1f, 200, 160, 110); mb(texWood, -0.95f, 3.14f, 0, 0.1f, 1.0f, 2.0f, 190, 150, 104); mb(texWood, 0.95f, 3.14f, 0, 0.1f, 1.0f, 2.0f, 190, 150, 104);
        cy(0, 4.5f, 0, 1.55f, 0.1f, 0.6f, 80, 62, 40);
        for (i = 0; i < 9; i++) rod(-0.3f, 0.2f + i * 0.31f, -1.35f + i * 0.045f, 0.3f, 0.2f + i * 0.31f, -1.35f + i * 0.045f, 0.035f, 150, 112, 74);
        break;
    case PR_BUSH:
        for (i = 0; i < 7; i++) ball((hashf(i, seed) - 0.5f) * 0.8f, 0.45f + hashf(i, seed + 1) * 0.45f, (hashf(i, seed + 2) - 0.5f) * 0.8f, 0.42f, 0.38f, 0.42f, 40 + i * 8, 100 + i * 9, 38);
        for (i = 0; i < 9; i++) ball((hashf(i, seed + 3) - 0.5f) * 1.2f, 0.6f + hashf(i, seed + 4) * 0.6f, (hashf(i, seed + 5) - 0.5f) * 1.2f, 0.06f, 0.06f, 0.06f, 240, 230, 120);
        break;
    case PR_SERVER:                                  /* szafa serwerowa z diodami */
        bx(0, 0, 0, l - 0.4f, 2.3f, s - 0.4f, 28, 30, 36);
        for (i = 0; i < 9; i++) {
            float y = 0.2f + i * 0.23f;
            for (t = -(l - 0.4f) / 2 + 0.12f; t < (l - 0.4f) / 2 - 0.05f; t += 0.28f) {
                bx(t + 0.08f, y, (s - 0.4f) / 2 + 0.005f, 0.22f, 0.14f, 0.01f, 52, 56, 66);
                bx(t + 0.04f, y + 0.05f, (s - 0.4f) / 2 + 0.015f, 0.03f, 0.03f, 0.01f, 60, hashf(i, (int)(t * 50) + seed) > 0.3f ? 240 : 60, 120);
                bx(t + 0.12f, y + 0.05f, -(s - 0.4f) / 2 - 0.015f, 0.03f, 0.03f, 0.01f, 240, 160, 40);
            }
        }
        break;
    case PR_ANVIL:                                   /* kowadlo na pniu */
        cy(0, 0, 0, 0.34f, 0.30f, 0.55f, 110, 74, 44);
        bx(0, 0.55f, 0, 0.36f, 0.10f, 0.26f, 56, 58, 66); bx(0, 0.65f, 0, 0.20f, 0.18f, 0.18f, 66, 68, 78); bx(0.04f, 0.83f, 0, 0.60f, 0.16f, 0.26f, 78, 82, 94);
        tube(v3(-0.26f, 0.91f, 0), v3(-0.54f, 0.93f, 0), 0.08f, 0.01f, rgb(78, 82, 94), 10);
        rod(0.36f, 0.05f, 0.30f, 0.30f, 0.75f, 0.12f, 0.025f, 140, 96, 56); bx(0.30f, 0.72f, 0.12f, 0.22f, 0.12f, 0.12f, 50, 52, 60);
        break;
    case PR_FURNACE:                                 /* piec kowalski z paleniskiem */
        bx(0, 0, 0, l - 0.4f, 1.0f, s - 0.4f, 120, 66, 48);
        bx(0, 1.0f, 0, l - 0.8f, 0.14f, s - 0.8f, 60, 40, 34);
        for (i = 0; i < 12; i++) ball((hashf(i, seed) - 0.5f) * (l - 1.2f), 1.17f, (hashf(i, seed + 1) - 0.5f) * (s - 1.2f), 0.13f, 0.08f, 0.13f, 255, 90 + (int)(hashf(i, seed + 2) * 150), 20);
        tube(v3(0, 1.75f, 0), v3(0, 2.4f, 0), (s - 0.5f) / 2, 0.22f, rgb(70, 70, 78), 4);
        rod(-(l - 0.5f) / 2, 1.0f, -(s - 0.5f) / 2, -(l - 0.5f) / 2, 1.8f, -(s - 0.5f) / 2, 0.05f, 60, 60, 66);
        rod((l - 0.5f) / 2, 1.0f, -(s - 0.5f) / 2, (l - 0.5f) / 2, 1.8f, -(s - 0.5f) / 2, 0.05f, 60, 60, 66);
        break;
    case PR_XMASTREE:                                /* choinka */
        cy(0, 0, 0, 0.20f, 0.18f, 0.5f, 110, 72, 40);
        for (i = 0; i < 4; i++) cy(0, 0.4f + i * 0.62f, 0, l * 0.36f - i * l * 0.065f, 0.06f, 0.95f, 28 + i * 6, 108 + i * 10, 56);
        for (i = 0; i < 26; i++) {
            float a = hashf(i, seed) * 2 * PI, u = hashf(i, seed + 1), rr = l * 0.34f * (1 - u * 0.85f);
            ball(sinf(a) * rr, 0.55f + u * 2.3f, cosf(a) * rr, 0.07f, 0.07f, 0.07f, i % 3 == 0 ? 230 : 240, i % 3 == 0 ? 40 : i % 3 == 1 ? 200 : 240, i % 3 == 2 ? 250 : 50);
        }
        ball(0, 3.35f, 0, 0.14f, 0.14f, 0.06f, 255, 220, 60);
        break;
    case PR_GIFTS:                                   /* stos prezentow */
        for (i = 0; i < 4; i++) {
            static const int col[4][3] = { { 200, 36, 40 }, { 36, 130, 70 }, { 40, 90, 200 }, { 220, 170, 40 } };
            float w = 0.9f - i * 0.17f, h = 0.45f - i * 0.05f, y = i == 0 ? 0 : i == 1 ? 0.45f : i == 2 ? 0.85f : 0.0f;
            float px = i == 3 ? l / 2 - 0.45f : (hashf(i, seed) - 0.5f) * 0.2f, pz = i == 3 ? s / 2 - 0.45f : (hashf(i, seed + 3) - 0.5f) * 0.2f;
            int c = (i + seed) & 3;
            bx(px, y, pz, w, h, w, col[c][0], col[c][1], col[c][2]);
            bx(px, y, pz, 0.12f, h + 0.01f, w + 0.01f, 245, 240, 230);
            bx(px, y, pz, w + 0.01f, h + 0.01f, 0.12f, 245, 240, 230);
        }
        break;
    case PR_BEEHIVE:                                 /* ul na nozkach */
        for (i = 0; i < 4; i++) bx(i & 1 ? 0.25f : -0.25f, 0, i < 2 ? -0.25f : 0.25f, 0.07f, 0.25f, 0.07f, 90, 64, 40);
        for (i = 0; i < 3; i++) bx(0, 0.25f + i * 0.28f, 0, 0.68f, 0.26f, 0.68f, (seed + i) % 3 == 0 ? 232 : 210, (seed + i) % 3 == 1 ? 190 : 160, (seed + i) % 3 == 2 ? 190 : 60);
        bx(0, 1.09f, 0, 0.80f, 0.12f, 0.80f, 150, 60, 44);
        bx(0, 0.30f, 0.345f, 0.34f, 0.05f, 0.02f, 30, 22, 14);
        for (i = 0; i < 8; i++) ball((hashf(i, seed) - 0.5f) * 1.4f, 0.4f + hashf(i, seed + 1) * 1.2f, (hashf(i, seed + 2) - 0.5f) * 1.4f, 0.04f, 0.03f, 0.03f, i & 1 ? 250 : 30, i & 1 ? 200 : 26, 20);
        break;
    case PR_FENCE:                                   /* siatka ogrodzeniowa: cokol, slupki co 2 m, trzy poprzeczki, rowne pretu */
        if (curMap == 35) break;                     /* Rezydencja: panele 2,5 m rysuje dekoracja 'F' (pola K to tylko kolizja) */
        if (0) {                                     /* dawniej: plot panelowy - spawane panele 3D w kolorze antracytu na betonowym cokole, kwadratowe slupki */
            for (i = 0; i < 14; i++) bx(0, 0.52f + i * 0.115f, 0, 1.90f, 0.018f, 0.018f, 58, 64, 70);
            for (i = 0; i < 9; i++) { t = -0.80f + i * 0.20f; bx(t, 0.40f, 0, 0.012f, 1.72f, 0.012f, 50, 56, 62); }
            bx(0, 0.34f, 0, 1.90f, 0.06f, 0.05f, 44, 48, 54); bx(0, 2.06f, 0, 1.90f, 0.06f, 0.05f, 44, 48, 54);
            bx(0, 0.92f, 0, 1.90f, 0.035f, 0.045f, 66, 72, 78); bx(0, 1.40f, 0, 1.90f, 0.035f, 0.045f, 66, 72, 78); bx(0, 1.88f, 0, 1.90f, 0.035f, 0.045f, 66, 72, 78);
            bx(0, 0, 0, 2.0f, 0.30f, 0.14f, 182, 180, 174); bx(0, 0.30f, 0, 2.0f, 0.04f, 0.17f, 150, 148, 144);
            bx(-0.98f, 0, 0, 0.09f, 2.20f, 0.09f, 40, 44, 50); bx(0.98f, 0, 0, 0.09f, 2.20f, 0.09f, 40, 44, 50);
            bx(-0.98f, 2.20f, 0, 0.12f, 0.03f, 0.12f, 30, 32, 38); bx(0.98f, 2.20f, 0, 0.12f, 0.03f, 0.12f, 30, 32, 38);
            break;
        }
        bx(0, 0, 0, 2.0f, 0.40f, 0.20f, 190, 188, 182); bx(0, 0.40f, 0, 2.0f, 0.02f, 0.24f, 150, 148, 144);
        for (i = 0; i < 10; i++) { t = -0.9f + i * 0.2f; rod(t, 0.42f, 0, t, 2.12f, 0, 0.014f, 48, 52, 58); }
        bx(0, 0.62f, 0, 2.0f, 0.05f, 0.05f, 40, 44, 50); bx(0, 1.30f, 0, 2.0f, 0.05f, 0.05f, 40, 44, 50); bx(0, 2.10f, 0, 2.0f, 0.07f, 0.07f, 40, 44, 50);
        bx(-0.97f, 0, 0, 0.10f, 2.25f, 0.10f, 34, 36, 42); bx(0.97f, 0, 0, 0.10f, 2.25f, 0.10f, 34, 36, 42);
        break;
    case PR_NET:                                     /* siatka tenisowa */
        rod(-l / 2 + 0.2f, 0, 0, -l / 2 + 0.2f, 1.12f, 0, 0.06f, 60, 64, 72);
        rod(l / 2 - 0.2f, 0, 0, l / 2 - 0.2f, 1.12f, 0, 0.06f, 60, 64, 72);
        bx(0, 1.00f, 0, l - 0.4f, 0.08f, 0.04f, 244, 244, 240);
        for (t = -l / 2 + 0.35f; t < l / 2 - 0.25f; t += 0.14f) rod(t, 0.10f, 0, t, 1.0f, 0, 0.008f, 30, 30, 34);
        for (i = 0; i < 7; i++) rod(-l / 2 + 0.2f, 0.12f + i * 0.13f, 0, l / 2 - 0.2f, 0.12f + i * 0.13f, 0, 0.008f, 30, 30, 34);
        break;
    case PR_KUBEWHEEL:                               /* wielkie koło sterowe na cokole (ster okrętu, znak klastra) */
        cy(0, 0, 0, 0.36f, 0.30f, 0.16f, 40, 52, 84); cy(0, 0.16f, 0, 0.12f, 0.12f, 1.1f, 60, 76, 120);
        cy(0, 1.30f, 0.12f, 0.15f, 0.15f, 0.10f, 70, 130, 255);
        for (i = 0; i < 7; i++) {
            float u = i * 2 * PI / 7 + 0.3f;
            rod(0, 1.35f, 0.17f, sinf(u) * 0.62f, 1.35f + cosf(u) * 0.62f, 0.17f, 0.028f, 70, 130, 255);
            ball(sinf(u) * 0.68f, 1.35f + cosf(u) * 0.68f, 0.17f, 0.055f, 0.055f, 0.055f, 70, 130, 255);
        }
        for (i = 0; i < 28; i++) {
            float u0 = i * 2 * PI / 28, u1 = (i + 1) * 2 * PI / 28;
            rod(sinf(u0) * 0.52f, 1.35f + cosf(u0) * 0.52f, 0.17f, sinf(u1) * 0.52f, 1.35f + cosf(u1) * 0.52f, 0.17f, 0.03f, 50, 108, 229);
        }
        break;
    case PR_BLACKBOARD:                              /* tablica na kółkach z wzorami kredą */
        bx(0, 0.5f, 0, l - 0.3f, 1.3f, 0.08f, 30, 56, 44);
        bx(0, 0.46f, 0.045f, l - 0.2f, 0.06f, 0.07f, 130, 96, 60);
        for (t = -l / 2 + 0.25f; t < l / 2 - 0.2f; t += 0.5f) {
            rod(t, 0.9f, 0.05f, t + 0.28f, 0.9f + (hashf((int)(t * 10), seed) - 0.5f) * 0.5f, 0.05f, 0.012f, 236, 236, 230);
            rod(t, 1.3f, 0.05f, t + 0.3f, 1.3f, 0.05f, 0.012f, 236, 236, 230);
            ball(t + 0.12f, 1.1f, 0.05f, 0.06f, 0.06f, 0.012f, 236, 236, 230);
        }
        rod(-l / 2 + 0.3f, 0, 0.0f, -l / 2 + 0.3f, 0.5f, 0, 0.03f, 140, 144, 152); rod(l / 2 - 0.3f, 0, 0.0f, l / 2 - 0.3f, 0.5f, 0, 0.03f, 140, 144, 152);
        break;
    case PR_TRIPOD:                                  /* kamera telewizyjna na statywie, z lampą */
        for (i = 0; i < 3; i++) {
            float u = i * 2 * PI / 3 + 0.4f;
            rod(0, 0.95f, 0, sinf(u) * 0.45f, 0, cosf(u) * 0.45f, 0.025f, 40, 42, 48);
        }
        bx(0, 0.95f, 0, 0.30f, 0.10f, 0.30f, 52, 54, 62);
        bx(0, 1.05f, 0, 0.55f, 0.36f, 0.34f, 38, 40, 46);
        cy(0, 1.2f, 0.28f, 0.12f, 0.14f, 0.30f, 22, 22, 28);
        ball(0, 1.23f, 0.58f, 0.10f, 0.10f, 0.02f, 80, 140, 220);
        bx(-0.1f, 1.40f, -0.05f, 0.30f, 0.10f, 0.12f, 190, 40, 50);
        rod(0.2f, 1.2f, -0.2f, 0.65f, 1.35f, -0.3f, 0.018f, 40, 42, 48);
        bx(0.65f, 1.35f, -0.3f, 0.06f, 0.22f, 0.06f, 250, 250, 246);
        break;
    case PR_PARACHUTE:                               /* spakowany spadochron z rozłożoną krawędzią czaszy */
        bx(0, 0, 0, l * 0.5f, 0.5f, s * 0.7f, 220, 60, 40);
        for (i = 0; i < 6; i++) bx(-l * 0.22f + i * l * 0.088f, 0.5f, 0, l * 0.07f, 0.1f + (i & 1) * 0.1f, s * 0.66f, i & 1 ? 250 : 40, i & 1 ? 200 : 90, i & 1 ? 40 : 200);
        bx(0, 0.0f, s * 0.36f, l * 0.52f, 0.05f, 0.04f, 40, 40, 44); bx(0, 0.25f, s * 0.35f, 0.08f, 0.04f, 0.02f, 200, 200, 206);
        rod(l * 0.26f, 0.35f, 0, l * 0.5f - 0.2f, 0.08f, s * 0.3f, 0.02f, 240, 240, 236);
        for (i = 0; i < 5; i++) ball(l * 0.34f + i * 0.14f, 0.06f, s * 0.25f - i * 0.1f, 0.30f, 0.04f, 0.2f, i & 1 ? 250 : 220, i & 1 ? 200 : 60, i & 1 ? 40 : 40);
        break;
    case PR_SHRINE:                                  /* przydrozna kapliczka z portretem papieza, swiecami i kwiatami */
        bx(0, 0, 0, 0.90f, 0.50f, 0.70f, 170, 164, 150);
        bx(0, 0.50f, -0.05f, 0.70f, 1.20f, 0.40f, 200, 194, 176);
        bx(0, 1.70f, -0.02f, 0.94f, 0.10f, 0.62f, 120, 86, 54); bx(0, 1.80f, -0.02f, 0.62f, 0.10f, 0.46f, 120, 86, 54);
        bx(0, 0.80f, 0.16f, 0.40f, 0.60f, 0.03f, 222, 184, 60); bx(0, 0.83f, 0.175f, 0.34f, 0.54f, 0.02f, 236, 228, 210);
        bx(0, 0.88f, 0.19f, 0.15f, 0.30f, 0.02f, 248, 246, 240);
        ball(0, 1.28f, 0.19f, 0.065f, 0.075f, 0.02f, 232, 190, 162); ball(0, 1.35f, 0.19f, 0.07f, 0.035f, 0.02f, 250, 250, 250);
        bx(0, 1.90f, -0.02f, 0.04f, 0.34f, 0.04f, 222, 184, 60); bx(0, 2.06f, -0.02f, 0.18f, 0.04f, 0.04f, 222, 184, 60);
        for (i = -1; i <= 1; i += 2) {
            cy(i * 0.30f, 0.50f, 0.28f, 0.035f, 0.035f, 0.20f, 240, 236, 210); ball(i * 0.30f, 0.72f, 0.28f, 0.022f, 0.040f, 0.022f, 255, 190, 50);
            ball(i * 0.16f, 0.53f, 0.30f, 0.05f, 0.04f, 0.05f, i < 0 ? 210 : 245, i < 0 ? 50 : 245, i < 0 ? 60 : 240);
        }
        break;
    case PR_DUMPSTER:                                /* zielony kontener na smieci, pokrywa uchylona, worki */
        bx(0, 0.18f, 0, l - 0.4f, 0.82f, s - 0.4f, 52, 112, 78);
        bx(0, 1.0f, -(s - 0.4f) * 0.12f, l - 0.36f, 0.06f, (s - 0.4f) * 0.60f, 40, 90, 62);
        bx(0, 0.52f, (s - 0.4f) / 2 + 0.005f, l - 0.5f, 0.08f, 0.02f, 230, 230, 226);
        for (i = -1; i <= 1; i += 2) cy(i * (l - 0.9f) / 2, 0, (s - 0.5f) / 2, 0.13f, 0.13f, 0.18f, 30, 30, 34);
        ball(0.2f, 1.10f, 0.25f, 0.27f, 0.21f, 0.25f, 24, 24, 30); ball(-0.3f, 1.08f, 0.10f, 0.21f, 0.17f, 0.19f, 230, 230, 236);
        cy(0.45f, 1.0f, 0.30f, 0.04f, 0.04f, 0.20f, 60, 100, 50);
        break;
    default:
        break;
    }
}

/* ---------------------------------------------------------------- poziomy: bloki, rampy i pomosty */
#define MAP_NODE_Y(px, pz) (nodePos((pz) * MW + (px) % MW + ((px) >= MW ? NC : 0)).y)

static void terrainQuad(V3 a, V3 b, V3 c, V3 d, float ua, float va, float ub, float vb)
{
    glTexCoord2f(ua, va); glVertex3f(a.x, a.y, a.z);
    glTexCoord2f(ub, va); glVertex3f(b.x, b.y, b.z);
    glTexCoord2f(ub, vb); glVertex3f(c.x, c.y, c.z);
    glTexCoord2f(ua, vb); glVertex3f(d.x, d.y, d.z);
}

/* pionowa scianka od (p0,low0)-(p1,low1) do (high0, high1) */
static void terrainSide(float x0, float z0, float x1, float z1, float low0, float low1, float high0, float high1, float shade)
{
    if (high0 - low0 < 0.01f && high1 - low1 < 0.01f) return;
    if (low0 > high0) low0 = high0;
    if (low1 > high1) low1 = high1;
    glColor3f(shade, shade, shade);
    glTexCoord2f(0, -low0 / 2); glVertex3f(x0, low0, z0);
    glTexCoord2f(1, -low1 / 2); glVertex3f(x1, low1, z1);
    glTexCoord2f(1, -high1 / 2); glVertex3f(x1, high1, z1);
    glTexCoord2f(0, -high0 / 2); glVertex3f(x0, high0, z0);
}

/* najwyzsza powierzchnia sasiada przy wspolnej krawedzi (mur: bez scianki, bo i tak go zaslania) */
static float besideTop(int cx, int cz, float x, float z)
{
    if (cellAt(cx, cz) == '#') return 1e9f;
    return groundAt(cx, cz, x, z);
}

/* rampa rysowana jako schody (kolizja zostaje gladka, wiec wchodzi sie plynnie) */
#define STAIRS 5
static V3 stairAt(int x, int z, int code, float a, float across, float y)     /* a: 0 dol .. 1 gora */
{
    float x0 = x * CELL, z0 = z * CELL;
    if (code <= 2) return v3(x0 + (code == 1 ? a : 1 - a) * CELL, y, z0 + across * CELL);
    return v3(x0 + across * CELL, y, z0 + (code == 3 ? a : 1 - a) * CELL);
}

static void drawStairs(const Lvl *l, int x, int z, int pass)
{
    float h0 = l->h * LU, rise = l->rise * LU, prev = h0;
    int i, e;
    for (i = 0; i <= STAIRS; i++) {
        float a0 = (float)i / STAIRS, a1 = (float)(i + 1) / STAIRS, y = i < STAIRS ? h0 + rise * (i + 0.5f) / STAIRS : h0 + rise;
        if (pass) {                                            /* podstopnica: czolo stopnia */
            V3 p = stairAt(x, z, l->ramp, a0, 0, prev), q = stairAt(x, z, l->ramp, a0, 1, prev);
            glColor3f(0.55f, 0.55f, 0.55f);
            terrainQuad(p, q, v3(q.x, y, q.z), v3(p.x, y, p.z), 0, -prev / 2, 1, -y / 2);
        }
        prev = y;
        if (i == STAIRS) break;
        if (!pass) {
            V3 p = stairAt(x, z, l->ramp, a0, 0, y), q = stairAt(x, z, l->ramp, a1, 0, y), r = stairAt(x, z, l->ramp, a1, 1, y), t = stairAt(x, z, l->ramp, a0, 1, y);
            glColor3f(0.93f, 0.93f, 0.93f);
            terrainQuad(p, q, r, t, p.x / CELL, p.z / CELL, r.x / CELL, r.z / CELL);
        } else
            for (e = 0; e < 2; e++) {                          /* boki schodow */
                V3 p = stairAt(x, z, l->ramp, a0, (float)e, 0), q = stairAt(x, z, l->ramp, a1, (float)e, 0);
                int nx = x + (l->ramp > 2 ? (e ? 1 : -1) : 0), nz = z + (l->ramp <= 2 ? (e ? 1 : -1) : 0);
                float low0 = besideTop(nx, nz, p.x, p.z), low1 = besideTop(nx, nz, q.x, q.z);
                terrainSide(p.x, p.z, q.x, q.z, low0, low1, y, y, e ? 0.72f : 0.64f);
            }
    }
}

/* ---- kafelki swiata: swiat budowany jest takze jako osobne listy kafelkow TILE x TILE pol (culling widoku i cienia) ---- */
#define TILE 8
#define TILE_MAX 256
enum { BK_ALL, BK_FLOOR, BK_BOX, BK_TERRAIN, BK_SITES, BK_PROP };
static int bakeKind = BK_ALL, bakeX0, bakeZ0, bakeX1, bakeZ1;
#define BAKE_OUT(x, z) (bakeKind != BK_ALL && ((x) < bakeX0 || (x) >= bakeX1 || (z) < bakeZ0 || (z) >= bakeZ1))
static int boxCellX(int i) { int c = (int)((boxes[i].mn.x + boxes[i].mx.x) * 0.5f / CELL); return c < 0 ? 0 : c >= MW ? MW - 1 : c; }
static int boxCellZ(int i) { int c = (int)((boxes[i].mn.z + boxes[i].mx.z) * 0.5f / CELL); return c < 0 ? 0 : c >= MH ? MH - 1 : c; }

typedef struct { GLuint list[3]; float mn[3][3], mx[3][3]; int used[3]; } WorldTile;     /* listy: 0 ściany, 1 teren+ślady, 2 rekwizyty */
static WorldTile wTile[TILE_MAX];
static int nTileX, nTileZ, tilesReady;
static GLuint tileFloor, tileSites, tileBase;
static int cullWorld = 1, cullActive;          /* cullWorld 0: cały świat jedną listą i bez odrzucania (porównanie w testach); cullActive: trwa rysowanie sceny 3D */
static float cullPl[6][4];                     /* płaszczyzny widoku ostatnio rysowanego przebiegu (kamera albo światło) */
static int cullHave, tilesSeen, tilesAll;      /* ile kafelków narysowano / ile jest (do profilera) */

/* płaszczyzny widoku z macierzy projekcji i widoku OpenGL (Gribb-Hartmann) */
#ifdef STREFA_ANDROID
static void cullFromGL(void) { cullHave = 0; }                /* Android: brak odrzucania (powłoka GL nie ma list kafelków) */
#else
static void cullFromGL(void)
{
    float P[16], V[16], M[16];
    int i, j, k, p;
    glGetFloatv(GL_PROJECTION_MATRIX, P);
    glGetFloatv(GL_MODELVIEW_MATRIX, V);
    for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) {
        float sum = 0;
        for (k = 0; k < 4; k++) sum += P[k * 4 + j] * V[i * 4 + k];
        M[i * 4 + j] = sum;
    }
    for (p = 0; p < 6; p++) {
        int ax = p >> 1;
        float sg = (p & 1) ? -1.0f : 1.0f, n;
        for (j = 0; j < 4; j++) cullPl[p][j] = M[j * 4 + 3] + sg * M[j * 4 + ax];
        n = sqrtf(cullPl[p][0] * cullPl[p][0] + cullPl[p][1] * cullPl[p][1] + cullPl[p][2] * cullPl[p][2]);
        if (n > 1e-9f) for (j = 0; j < 4; j++) cullPl[p][j] /= n;
    }
    cullHave = 1;
}
#endif

/* 1, gdy prostopadłościan może być widoczny (zachowawczo: tylko pewne odrzucenie) */
static int cullSeen(const float *mn, const float *mx)
{
    int p;
    if (!cullHave) return 1;
    for (p = 0; p < 6; p++) {
        const float *q = cullPl[p];
        float x = q[0] >= 0 ? mx[0] : mn[0], y = q[1] >= 0 ? mx[1] : mn[1], z = q[2] >= 0 ? mx[2] : mn[2];
        if (q[0] * x + q[1] * y + q[2] * z + q[3] < -0.5f) return 0;
    }
    return 1;
}
static int cullSphere(V3 c, float r)
{
    int p;
    if (!cullActive || !cullHave) return 1;
    for (p = 0; p < 6; p++)
        if (cullPl[p][0] * c.x + cullPl[p][1] * c.y + cullPl[p][2] * c.z + cullPl[p][3] < -r - 0.5f) return 0;
    return 1;
}

static void drawTerrain(const MapDef *m)
{
    static const int DX[4] = { 1, -1, 0, 0 }, DZ[4] = { 0, 0, 1, -1 };
    int x, z, e, k, pass;
    if (!m->lvl) return;
    glEnable(GL_TEXTURE_2D);
    for (pass = 0; pass < 2; pass++) {                 /* 0: wierzchy (tekstura podlogi), 1: scianki (muru) */
        glBindTexture(GL_TEXTURE_2D, pass ? texWall : texFloor);
        glBegin(GL_QUADS);
        for (z = 0; z < MH; z++)
            for (x = 0; x < MW; x++) {
                const Lvl *l = &m->lvl[z * MW + x];
                float x0 = x * CELL, z0 = z * CELL, x1 = x0 + CELL, z1 = z0 + CELL, D = deckAt(x, z);
                if (BAKE_OUT(x, z) || cellAt(x, z) == '#') continue;
                if (l->ramp) {
                    drawStairs(l, x, z, pass);
                    if (pass) {                                  /* konce schodow nad nizszym sasiadem */
                        int dx = l->ramp == 1 ? 1 : l->ramp == 2 ? -1 : 0, dz = l->ramp == 3 ? 1 : l->ramp == 4 ? -1 : 0;
                        for (e = 0; e < 2; e++) {
                            float top = l->h * LU + (e ? l->rise * LU : 0);
                            V3 p = stairAt(x, z, l->ramp, (float)e, 0, 0), q = stairAt(x, z, l->ramp, (float)e, 1, 0);
                            int nx = x + (e ? dx : -dx), nz = z + (e ? dz : -dz);
                            terrainSide(p.x, p.z, q.x, q.z, besideTop(nx, nz, p.x, p.z), besideTop(nx, nz, q.x, q.z), top, top, 0.68f);
                        }
                    }
                } else if (l->h) {
                    float a = groundAt(x, z, x0, z0), b = groundAt(x, z, x1, z0), c = groundAt(x, z, x1, z1), d = groundAt(x, z, x0, z1);
                    if (!pass) {
                        glColor3f(1, 1, 1);
                        terrainQuad(v3(x0, a, z0), v3(x1, b, z0), v3(x1, c, z1), v3(x0, d, z1), (float)x, (float)z, x + 1.0f, z + 1.0f);
                    } else {
                        terrainSide(x1, z0, x1, z1, besideTop(x + 1, z, x1, z0), besideTop(x + 1, z, x1, z1), b, c, 0.75f);
                        terrainSide(x0, z1, x0, z0, besideTop(x - 1, z, x0, z1), besideTop(x - 1, z, x0, z0), d, a, 0.62f);
                        terrainSide(x1, z1, x0, z1, besideTop(x, z + 1, x1, z1), besideTop(x, z + 1, x0, z1), c, d, 0.85f);
                        terrainSide(x0, z0, x1, z0, besideTop(x, z - 1, x0, z0), besideTop(x, z - 1, x1, z0), a, b, 0.70f);
                    }
                }
                if (D > 0) {
                    if (!pass) {
                        glColor3f(1, 1, 1);
                        terrainQuad(v3(x0, D, z0), v3(x1, D, z0), v3(x1, D, z1), v3(x0, D, z1), (float)x, (float)z, x + 1.0f, z + 1.0f);
                        glColor3f(0.42f, 0.42f, 0.42f);        /* spod */
                        terrainQuad(v3(x0, D - DECK_T, z0), v3(x1, D - DECK_T, z0), v3(x1, D - DECK_T, z1), v3(x0, D - DECK_T, z1), (float)x, (float)z, x + 1.0f, z + 1.0f);
                    } else {
                        for (e = 0; e < 4; e++) {
                            float ax = e == 0 ? x1 : e == 1 ? x0 : e == 2 ? x1 : x0, az = e == 0 ? z0 : e == 1 ? z1 : e == 2 ? z1 : z0;
                            float bx = e == 0 ? x1 : e == 1 ? x0 : e == 2 ? x0 : x1, bz = e == 0 ? z1 : e == 1 ? z0 : e == 2 ? z1 : z0;
                            if (fabsf(deckAt(x + DX[e], z + DZ[e]) - D) < 0.05f) continue;
                            terrainSide(ax, az, bx, bz, D - DECK_T, D - DECK_T, D, D, 0.55f);
                        }
                    }
                }
            }
        glEnd();
    }
    glDisable(GL_TEXTURE_2D);
    /* jasne krawedzie nad uskokiem i poprzeczne listwy na rampach: widac, gdzie sie da wejsc, a skad spada */
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            const Lvl *l = &m->lvl[z * MW + x];
            RGB8 edge = tint(col3(m->run), 0.9f);
            float x0 = x * CELL, z0 = z * CELL;
            if (BAKE_OUT(x, z) || cellAt(x, z) == '#' || curMap == 35) continue;     /* Rezydencja: bez listew krawedzi i noskow (balustrady sa dekoracjami) */
            for (e = 0; e < 4; e++) {
                float mx = x0 + 1 + DX[e], mz = z0 + 1 + DZ[e], own = groundAt(x, z, mx, mz), D = deckAt(x, z);
                int nx = x + DX[e], nz = z + DZ[e];
                if (cellAt(nx, nz) == '#') continue;
                if (!l->ramp && own - groundAt(nx, nz, mx, mz) > 0.6f && fabsf(deckAt(nx, nz) - own) > 0.3f)
                    sbox(mx - DX[e] * 0.06f, own + 0.02f, mz - DZ[e] * 0.06f, DX[e] ? 0.12f : 2.0f, 0.05f, DX[e] ? 2.0f : 0.12f, edge);
                if (D > 0 && fabsf(deckAt(nx, nz) - D) > 0.05f && D - groundAt(nx, nz, mx, mz) > 0.6f)
                    sbox(mx - DX[e] * 0.06f, D + 0.02f, mz - DZ[e] * 0.06f, DX[e] ? 0.12f : 2.0f, 0.05f, DX[e] ? 2.0f : 0.12f, edge);
            }
            if (l->ramp)                                       /* jasny nosek kazdego stopnia */
                for (k = 0; k < STAIRS; k++) {
                    float y = l->h * LU + l->rise * LU * (k + 0.5f) / STAIRS;
                    V3 p = stairAt(x, z, l->ramp, (k + 0.12f) / STAIRS, 0.5f, y);
                    if (l->ramp <= 2) sbox(p.x, y + 0.006f, p.z, 0.07f, 0.012f, 1.98f, edge);
                    else sbox(p.x, y + 0.006f, p.z, 1.98f, 0.012f, 0.07f, edge);
                }
        }
}

/* ---------------------------------------------------------------- cala mapa */
static void drawDecals(const MapDef *m)
{
    int x, z, i;
    RGB8 run = col3(m->run);
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            float x0 = x * CELL, z0 = z * CELL;
            float y = 0;
            if (BAKE_OUT(x, z) || m->row[z][x] != ',' || (m->lvl && m->lvl[z * MW + x].ramp)) continue;
            y = groundAt(x, z, x0 + 1, z0 + 1);
            if (m->floorKind == FL_ASPHALT) {                      /* przerywana linia */
                sbox(x0 + 1, y + 0.004f, z0 + 1, 0.14f, 0.006f, 1.2f, run);
            } else if (m->floorKind == FL_GRAVEL && m->wallKind == WL_ROCK) {   /* tory */
                int alongX = (x > 0 && m->row[z][x - 1] == ',') || (x < MW - 1 && m->row[z][x + 1] == ',');
                for (i = 0; i < 4; i++) {
                    if (alongX) sbox(x0 + 0.25f + i * 0.5f, y + 0.012f, z0 + 1, 0.16f, 0.02f, 1.2f, rgb(96, 70, 44));
                    else sbox(x0 + 1, y + 0.012f, z0 + 0.25f + i * 0.5f, 1.2f, 0.02f, 0.16f, rgb(96, 70, 44));
                }
                for (i = -1; i <= 1; i += 2) {
                    if (alongX) sbox(x0 + 1, y + 0.035f, z0 + 1 + i * 0.4f, 2.0f, 0.04f, 0.07f, run);
                    else sbox(x0 + 1 + i * 0.4f, y + 0.035f, z0 + 1, 0.07f, 0.04f, 2.0f, run);
                }
            } else {
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, texCloth);
                glColor3f(run.r / 255.0f, run.g / 255.0f, run.b / 255.0f);
                glBegin(GL_QUADS);
                glTexCoord2f(0, 0); glVertex3f(x0, y + 0.006f, z0);
                glTexCoord2f(0, 2); glVertex3f(x0, y + 0.006f, z0 + CELL);
                glTexCoord2f(2, 2); glVertex3f(x0 + CELL, y + 0.006f, z0 + CELL);
                glTexCoord2f(2, 0); glVertex3f(x0 + CELL, y + 0.006f, z0);
                glEnd();
                glDisable(GL_TEXTURE_2D);
            }
        }
}

/* to, co widac poza murami */
static void drawBackdrop(const MapDef *m)
{
    float cx = MW * CELL / 2, cz = MH * CELL / 2, ext = (MW > MH ? MW : MH) * CELL / 2, y = (m->flags & MF_SEA) ? -1.6f : -0.06f;
    float kx = ext / 38.0f > 1 ? ext / 38.0f : 1;       /* wieksze mapy: dalsze tlo */
    RGB8 g = (m->flags & MF_SEA) ? rgb(30, 90, 140) : tint(col3(m->fa), 0.62f);
    int i;
    if (m->flags & MF_CITY) { y = -9.0f; g = rgb(60, 52, 60); }
    glBegin(GL_QUADS);
    colorLit(g, 0.9f);
    glVertex3f(cx - 140 * kx, y, cz - 140 * kx); glVertex3f(cx - 140 * kx, y, cz + 140 * kx); glVertex3f(cx + 140 * kx, y, cz + 140 * kx); glVertex3f(cx + 140 * kx, y, cz - 140 * kx);
    glEnd();
    if (m->flags & MF_SEA)
        for (i = 0; i < 260; i++) {
            float x = cx + (hashf(i, 201) - 0.5f) * 180 * kx, z = cz + (hashf(i, 202) - 0.5f) * 180 * kx;
            if (x > -3 && x < MW * CELL + 3 && z > -3 && z < MH * CELL + 3) continue;
            sbox(x, -1.55f, z, 2.2f, 0.06f, 0.3f, rgb(190, 220, 240));
        }
    if (m->flags & (MF_CITY | MF_STARS) || m->wallKind == WL_TREELINE || m->wallKind == WL_TENEMENT)
        for (i = 0; i < 72; i++) {                    /* pierscien budynkow, drzew albo skal */
            float a = i * PI / 36, r = ext + 12 + hashf(i, 205) * 22, x = cx + sinf(a) * r, z = cz + cosf(a) * r, h = hashf(i, 206);
            if (m->flags & MF_STARS) ellipsoid(x, 0, z, 3 + h * 4, 1 + h * 4, 3 + h * 3, rgb(96, 96, 102));
            else if (m->wallKind == WL_TREELINE) tube(v3(x, 0, z), v3(x, 7 + h * 6, z), 2.6f, 0.2f, rgb(30, 70 + (int)(h * 30), 40), 8);
            else {
                float top = (m->flags & MF_CITY) ? -2 + h * 10 : 6 + h * 5;
                int k;
                sbox(x, (top - 9) / 2, z, 5, top + 9, 5, rgb(110 + (int)(h * 60), 76 + (int)(h * 40), 70));
                sbox(x, top + 0.4f, z, 5.4f, 0.8f, 5.4f, rgb(120, 60, 46));
                for (k = 0; k < 4; k++) sbox(x - sinf(a) * 2.52f, top - 1.4f - k * 1.9f, z - cosf(a) * 2.52f, fabsf(cosf(a)) * 2.4f + 0.1f, 0.8f, fabsf(sinf(a)) * 2.4f + 0.1f,
                                             hashf(i, k + 210) > 0.45f ? rgb(255, 216, 120) : rgb(50, 60, 80));
            }
        }
    if (m->flags & MF_STARS) {
        glBegin(GL_QUADS);
        for (i = 0; i < 500; i++) {
            float a = hashf(i, 221) * 2 * PI, e = 0.06f + hashf(i, 222) * 1.3f, r = 100 * kx, s = (0.12f + hashf(i, 223) * 0.2f) * kx, l = 0.5f + hashf(i, 224) * 0.5f;
            float x = cx + cosf(e) * sinf(a) * r, yy = sinf(e) * r, z = cz + cosf(e) * cosf(a) * r;
            glColor3f(l, l, l);
            glVertex3f(x - s, yy, z); glVertex3f(x, yy - s, z); glVertex3f(x + s, yy, z); glVertex3f(x, yy + s, z);
        }
        glEnd();
        ellipsoid(cx - 30 * kx, 38 * kx, cz - 70 * kx, 9 * kx, 9 * kx, 9 * kx, rgb(50, 110, 210));                 /* Ziemia */
        ellipsoid(cx - 31 * kx, 40 * kx, cz - 62.5f * kx, 4 * kx, 3 * kx, 2 * kx, rgb(70, 160, 80));
        ellipsoid(cx - 27 * kx, 35 * kx, cz - 62 * kx, 3 * kx, 2 * kx, 1.5f * kx, rgb(240, 244, 250));
    }
}

/* litera A / B z prostokatow 5x7; flat = na podlodze, inaczej pionowo (przodem do +z i -z) */
static void bigLetter(int site, float x, float y, float z, float k, int flat, RGB8 c)
{
    static const unsigned char G[2][7] = { {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30} };
    int i, j;
    for (j = 0; j < 7; j++)
        for (i = 0; i < 5; i++) {
            if (!(G[site][j] & (16 >> i))) continue;
            if (flat) sbox(x + (i - 2) * k, y, z + (j - 3) * k, k, 0.008f, k, c);
            else {
                sbox(x + (i - 2) * k, y - (j - 3) * k, z + 0.05f, k, k, 0.02f, c);
                sbox(x - (i - 2) * k, y - (j - 3) * k, z - 0.05f, k, k, 0.02f, c);
            }
        }
}

/* obrys bombsite'u, litera na podlodze i tablice nad wejsciami */
static void drawSites(const MapDef *m)
{
    int s, e;
    RGB8 yellow = rgb(240, 200, 30), black = rgb(24, 24, 26), red = rgb(190, 36, 30);
    for (s = 0; s < 2; s++) {
        float x0 = m->site[s][0] * CELL, z0 = m->site[s][1] * CELL, x1 = (m->site[s][2] + 1) * CELL, z1 = (m->site[s][3] + 1) * CELL;
        float cx = (x0 + x1) / 2, cz = (z0 + z1) / 2, t, sy = 0;
        if (m->lvl) sy = nodePos((m->site[s][1] + m->site[s][3]) / 2 * MW + (m->site[s][0] + m->site[s][2]) / 2 + (m->siteUp[s] ? NC : 0)).y;
        for (t = x0 + 0.5f; t < x1; t += 1.0f) { sbox(t, sy + 0.01f, z0 + 0.15f, 0.6f, 0.012f, 0.18f, yellow); sbox(t, sy + 0.01f, z1 - 0.15f, 0.6f, 0.012f, 0.18f, yellow); }
        for (t = z0 + 0.5f; t < z1; t += 1.0f) { sbox(x0 + 0.15f, sy + 0.01f, t, 0.18f, 0.012f, 0.6f, yellow); sbox(x1 - 0.15f, sy + 0.01f, t, 0.18f, 0.012f, 0.6f, yellow); }
        sbox(cx, sy + 0.012f, cz, 3.2f, 0.01f, 4.2f, black);
        bigLetter(s, cx, sy + 0.022f, cz, 0.5f, 1, yellow);
        for (e = 0; e < 2; e++) {
            float ex = (m->entry[s][e][0] % MW + 0.5f) * CELL, ez = (m->entry[s][e][1] + 0.5f) * CELL;
            float y = (m->wallH * MSC < 3.4f ? 2.55f : 2.8f) + (m->lvl ? MAP_NODE_Y(m->entry[s][e][0], m->entry[s][e][1]) : 0);
            sbox(ex, y, ez, 0.9f, 1.0f, 0.06f, red);
            bigLetter(s, ex, y, ez, 0.12f, 0, rgb(250, 246, 236));
        }
    }
}

static void drawDeco(const MapDef *m);
static void drawStatic(void)
{
    const MapDef *m = &mapSet[curMap];
    int i, x, z;
    int all = bakeKind == BK_ALL;
    int full = m->wallKind == WL_STAINED || m->wallKind == WL_WAINSCOT || m->wallKind == WL_TENEMENT || m->wallKind == WL_HULL ||
               m->wallKind == WL_STRIPES || m->wallKind == WL_NOISEWALL || m->wallKind == WL_TREELINE || m->wallKind == WL_MARBLE ||
               m->wallKind == WL_WOODPANEL || m->wallKind == WL_PLASTER || m->wallKind == WL_PLANKS || m->wallKind == WL_PLYWOOD;
    if (all || bakeKind == BK_FLOOR) {
        drawBackdrop(m);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texFloor);
        glColor3f(1, 1, 1);
        glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(0, 0, 0);
        glTexCoord2f(0, MH); glVertex3f(0, 0, MH * CELL);
        glTexCoord2f(MW, MH); glVertex3f(MW * CELL, 0, MH * CELL);
        glTexCoord2f(MW, 0); glVertex3f(MW * CELL, 0, 0);
        glEnd();
        if (curMap == 35 && m->lvl && texGrass) {                       /* Rezydencja: trawnik na dzialce (pola na poziomie gruntu, bez ulicy) */
            glBindTexture(GL_TEXTURE_2D, texGrass);
            glBegin(GL_QUADS);
            for (z = 9; z < 128 && z < MH; z++)                      /* wiersze dzialki i ogrodow sasiadow (1:1): bez drogi z tylu i ulicy */
                for (x = 0; x < MW; x++) {
                    float x0 = x * CELL, z0 = z * CELL;
                    if (cellAt(x, z) == '#' || m->lvl[z * MW + x].h || m->lvl[z * MW + x].ramp) continue;
                    glTexCoord2f((float)x, (float)z); glVertex3f(x0, 0.012f, z0);
                    glTexCoord2f((float)x, z + 1.0f); glVertex3f(x0, 0.012f, z0 + CELL);
                    glTexCoord2f(x + 1.0f, z + 1.0f); glVertex3f(x0 + CELL, 0.012f, z0 + CELL);
                    glTexCoord2f(x + 1.0f, (float)z); glVertex3f(x0 + CELL, 0.012f, z0);
                }
            glEnd();
        }
    }
    if (all || bakeKind == BK_BOX) {
        if (!all) { glEnable(GL_TEXTURE_2D); glColor3f(1, 1, 1); }
        glBindTexture(GL_TEXTURE_2D, texWall);
        for (i = 0; i < nbox; i++)
            if (boxes[i].tex == 0 && (all || !BAKE_OUT(boxCellX(i), boxCellZ(i)))) {
                V3 top = boxes[i].mx;
                if (!m->lvl) top.y = m->wallH * MSC;    /* kolizja zewnetrznego muru bywa wyzsza niz widok */
                drawBox(boxes[i].mn, top, 1, 1, 1, 1, full ? m->wallH * MSC : 2.0f);
            }
        glDisable(GL_TEXTURE_2D);
    }
    if (all || bakeKind == BK_TERRAIN) {
        drawTerrain(m);
        if (all) { capClear(); capOn = 1; }
        drawDecals(m);
    }
    if (all || bakeKind == BK_SITES) drawSites(m);
    if (all || bakeKind == BK_PROP) {
        if (!all) glDisable(GL_TEXTURE_2D);
        for (z = 0; z < MH; z++)
            for (x = 0; x < MW; x++) {
                char ch = m->row[z][x];
                const Slot *s;
                float w, d;
                if (!isProp(ch) || BAKE_OUT(x, z)) continue;
                s = &m->slot[propSlot(ch)];
                slotSize(s, ch, &w, &d);
                glPushMatrix();
                {
                    float y = groundAt(x, z, (x + 0.5f) * CELL, (z + 0.5f) * CELL);
                    glTranslatef(x * CELL + w / 2, y, z * CELL + d / 2);
                    capIdentity();
                    capTranslate(x * CELL + w / 2, y, z * CELL + d / 2);
                }
                if (d > w) { float t = w; w = d; d = t; glRotatef(90, 0, 1, 0); capRotate(90, 1); }
                else if (s->type == PR_FENCE) {                     /* plot: panel zawsze wzdluz linii ogrodzenia (sasiednie panele), nigdy w poprzek */
                    int alongX = (x > 0 && m->row[z][x - 1] == ch) || (x < MW - 1 && m->row[z][x + 1] == ch);
                    int alongZ = (z > 0 && m->row[z - 1][x] == ch) || (z < MH - 1 && m->row[z + 1][x] == ch);
                    if (alongZ && !alongX) { glRotatef(90, 0, 1, 0); capRotate(90, 1); }
                }
                else if ((x * 7 + z * 3) % 2 && w == d && w <= CELL) { glRotatef(90, 0, 1, 0); capRotate(90, 1); }
                {
                    int ddx, ddz, all8 = 1;
                    for (ddz = -1; ddz <= 1; ddz++) for (ddx = -1; ddx <= 1; ddx++) {
                        int nx = x + ddx, nz = z + ddz;
                        if (nx < 0 || nz < 0 || nx >= MW || nz >= MH) continue;
                        if (!isProp(m->row[nz][nx]) && m->row[nz][nx] != '#') all8 = 0;
                    }
                    propInterior = all8;
                }
                drawProp(s->type, w, d, x * 31 + z * 17 + 5);
                propInterior = 0;
                glPopMatrix();
            }
        capIdentity();                                  /* przeksztalcenie ostatniego rekwizytu nie moze przesuwac dekoracji (kule przechodzily przez sciany dzialowe i meble) */
        drawDeco(m);
    }
    if (all) { capOn = 0; capIndex(curMap); }
}


/* ---------------------------------------------------------------- dekoracje ukladu (dom: dach dwuspadowy, kominy, meble pietra) */
static void decoQuad(float s, RGB8 c, float ax, float ay, float az, float bx_, float by, float bz, float cx, float cy, float cz, float dx, float dy, float dz)
{
    glColor3f(c.r / 255.0f * s, c.g / 255.0f * s, c.b / 255.0f * s);
    glBegin(GL_QUADS);
    glVertex3f(ax, ay, az); glVertex3f(bx_, by, bz); glVertex3f(cx, cy, cz); glVertex3f(dx, dy, dz);
    glEnd();
}
/* zjezdzalnia: gorny koniec (x, y, z), szerokosc w, spadek h, dlugosc w poziomie d; wzdluz z (flaga 2: wzdluz x), flaga 8: w strone ujemna.
 * Rynna z bokami: na gorze krotki poziomy wjazd, potem pochylnia, na dole lagodne wyplaszczenie (jak prawdziwa zjezdzalnia) */
static void drawSlide(const Deco *e, RGB8 c)
{
    const int N = 14;
    int alongX = e->f & 2, i;
    float sg = (e->f & 8) ? -1.0f : 1.0f, hw = e->w / 2, wall = e->w * 0.38f, lip = e->w * 0.12f;
    RGB8 cd = rgb(c.r * 3 / 4, c.g * 3 / 4, c.b * 3 / 4);
#define SP(u, v, yy) (alongX ? e->x + sg * (u) : e->x + (v)), (yy), (alongX ? e->z + (v) : e->z + sg * (u))
    for (i = 0; i < N; i++) {
        float t0 = (float)i / N, t1 = (float)(i + 1) / N, u0 = t0 * e->d, u1 = t1 * e->d, y0, y1, k;
        /* profil: 0-0,12 poziomo, 0,12-0,8 pochylnia, 0,8-1 wyplaszczenie */
#define SY(t) (e->y - e->h * ((t) < 0.12f ? 0.0f : (t) > 0.8f ? 1.0f - 0.12f * (1.0f - ((t) - 0.8f) / 0.2f) * (1.0f - ((t) - 0.8f) / 0.2f) : 0.88f * ((t) - 0.12f) / 0.68f))
        y0 = SY(t0); y1 = SY(t1);
        k = 0.95f - 0.1f * (i & 1);
        decoQuad(k, c, SP(u0, -hw, y0), SP(u1, -hw, y1), SP(u1, hw, y1), SP(u0, hw, y0));                               /* rynna (gora) */
        decoQuad(0.6f, cd, SP(u0, -hw, y0 - lip), SP(u0, hw, y0 - lip), SP(u1, hw, y1 - lip), SP(u1, -hw, y1 - lip));     /* spod */
        for (int s = -1; s <= 1; s += 2) {
            float v = s * hw;
            decoQuad(0.85f, c, SP(u0, v, y0 - lip), SP(u1, v, y1 - lip), SP(u1, v, y1 + wall), SP(u0, v, y0 + wall));     /* burta */
            decoQuad(1.0f, c, SP(u0, v - s * lip, y0 + wall), SP(u1, v - s * lip, y1 + wall), SP(u1, v, y1 + wall), SP(u0, v, y0 + wall));   /* zaokraglona krawedz burty */
        }
#undef SY
    }
#undef SP
}
/* dach dwuspadowy: srodek (x, z), okap na wysokosci y, wymiar sciany w x i z, wzniesienie h; kalenica wzdluz z (flaga 2: wzdluz x); c1 dachowka, c2 sciana szczytu */
static void drawGable(const Deco *e, RGB8 c1, RGB8 c2)
{
    const float ov = 1.3f * MSC, th = 0.22f * MSC;               /* wymiary w skali ukladu mapy (realna: zmniejszone) */
    int alongX = e->f & 2, i, n = 12;
    float hu = (alongX ? e->d : e->w) / 2, hv = (alongX ? e->w : e->d) / 2;
    float slope = e->h / hu, ye = e->y - slope * ov, yr = e->y + e->h;
    float clip = (e->f & 32) ? e->c[3] * 0.1f : 0;                                     /* 32: druga polac ucieta (wykusz przebija dach), dlugosc ciecia w c[3] * 0,1 m */
    float U[2] = { -hu - ov, clip > 0 ? hu - clip : hu + ov }, V0 = (e->f & 8) ? -hv : -hv - ov, V1 = (e->f & 16) ? hv : hv + ov;
#define GP(u, y, v) (alongX ? e->x + (v) : e->x + (u)), (y), (alongX ? e->z + (u) : e->z + (v))
    for (i = 0; i < 2; i++) {
        float s = i ? 0.74f : 0.92f;
        float u0 = U[i], u1 = 0, ye = yr - slope * fabsf(u0);                       /* okap tej polaci (krotszy przy cieciu) */
        decoQuad(s, c1, GP(u0, ye, V0), GP(u0, ye, V1), GP(u1, yr, V1), GP(u1, yr, V0));
        decoQuad(0.80f, (e->f & 32) ? rgb(e->c[4], e->c[4], e->c[5]) : c2, GP(u0, ye - th, V0), GP(u1, yr - th, V0), GP(u1, yr - th, V1), GP(u0, ye - th, V1));          /* spod: jasny sufit poddasza */
        for (int k = 1; k < n; k++) {                                                        /* rzedy dachowek */
            float t = (float)k / n, u = u0 + (u1 - u0) * t, y = ye + (yr - ye) * t;
            decoQuad(s * 0.72f, c1, GP(u, y + 0.015f, V0), GP(u, y + 0.015f, V1), GP(u + (u1 - u0) * 0.012f, y + (yr - ye) * 0.012f + 0.015f, V1), GP(u + (u1 - u0) * 0.012f, y + (yr - ye) * 0.012f + 0.015f, V0));
        }
        if (i && clip > 0) continue;                                                       /* ucieta polac: bez deski okapowej */
        /* deska okapowa */
        sbox(alongX ? e->x : e->x + u0, ye - 0.14f * MSC, alongX ? e->z + u0 : e->z, alongX ? (V1 - V0) : 0.28f * MSC, 0.28f * MSC, alongX ? 0.28f * MSC : (V1 - V0), rgb(c1.r * 4 / 5, c1.g * 4 / 5, c1.b * 4 / 5));   /* deska okapowa w kolorze polaci (obrobka blacharska) */
    }
    for (i = 0; i < 2; i++) {                                                               /* trojkatne szczyty (8/16: bez szczytu z tej strony - dach dzielony na odcinki) */
        float v = i ? hv : -hv, s = i ? 0.86f : 0.70f;
        if (e->f & (i ? 16 : 8)) continue;
        glColor3f(c2.r / 255.0f * s, c2.g / 255.0f * s, c2.b / 255.0f * s);
        glBegin(GL_TRIANGLES);
        glVertex3f(GP(-hu, e->y, v)); glVertex3f(GP(hu, e->y, v)); glVertex3f(GP(0, yr, v));
        glEnd();
    }
    sbox(e->x, yr + 0.05f * MSC, e->z, alongX ? (V1 - V0) : 0.5f * MSC, 0.3f * MSC, alongX ? 0.5f * MSC : (V1 - V0), rgb(c1.r * 4 / 5, c1.g * 4 / 5, c1.b * 4 / 5));            /* kalenica (gasior w kolorze polaci) */
#undef GP
}
/* szyby prawdziwych okien (dekoracje z flaga 4): polprzezroczyste, po calej scenie, bez zapisu glebokosci - widac przez nie wnetrze i ogrod */
static void drawGlassDeco(void)
{
    const MapDef *m = &mapSet[curMap];
    int n, i;
    const Deco *dk = mapDeco(m, &n);
    if (!dk) return;
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glBegin(GL_QUADS);
    for (i = 0; i < n; i++) {
        const Deco *e = &dk[i];
        float x0, x1, y0, y1, z0, z1;
        if (e->k != 'B' || !((e->f & 16) || ((e->f & 4) && !glassDecoBroken(i)))) continue;   /* 16: szklana balustrada (nie do rozbicia) */
        if ((e->f & 16) && e->c[1] < 170) glColor4f(e->c[0] / 255.0f, e->c[1] / 255.0f, e->c[2] / 255.0f, 0.55f);   /* folia (tunel): kolorowa, mniej przezroczysta */
        else if (e->f & 32) glColor4f(e->c[0] / 255.0f, e->c[1] / 255.0f, e->c[2] / 255.0f, 0.85f);   /* okno dachowe: pod szyba jest polac */
        else glColor4f(0.66f, 0.82f, 0.92f, 0.28f);
        x0 = e->x - e->w / 2; x1 = e->x + e->w / 2; y0 = e->y; y1 = e->y + e->h; z0 = e->z - e->d / 2; z1 = e->z + e->d / 2;
        glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
        glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y0, z1);
        glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x0, y1, z1); glVertex3f(x0, y0, z1);
        glVertex3f(x1, y0, z0); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0);
    }
    glEnd();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
/* trampolina ogrodowa z siatka ochronna (dekoracja 'T'): x,z srodek, w promien, y mata, h gora siatki; wejscie w siatce od poludnia (+z) */
static void drawTrampolineDeco(const Deco *e)
{
    float R = e->w, H = e->h, M = e->y, X = e->x, Z = e->z;
    RGB8 frame = rgb(42, 46, 56), pad = rgb(40, 104, 196), net = rgb(40, 42, 48), foam = rgb(34, 90, 170), dark = rgb(22, 24, 30);
    int n = 16, k, q, i;
#define TD(x0, y0, z0, x1, y1, z1, r, c) tube(v3(X + (x0), y0, Z + (z0)), v3(X + (x1), y1, Z + (z1)), r, r, c, 7)
#define TC(y, r0, r1, h, c) tube(v3(X, y, Z), v3(X, (y) + (h), Z), r0, r1, c, 18)
    for (k = 0; k < 6; k++) {                                                                  /* nogi W */
        float a = k * 1.0472f, a2 = a + 0.35f;
        TD(cosf(a) * R, 0, sinf(a) * R, cosf(a) * R, M, sinf(a) * R, 0.03f, frame);
        TD(cosf(a2) * R, 0, sinf(a2) * R, cosf(a2) * R, M, sinf(a2) * R, 0.03f, frame);
        TD(cosf(a) * R, 0.02f, sinf(a) * R, cosf(a2) * R, 0.02f, sinf(a2) * R, 0.03f, frame);
    }
    TC(M - 0.08f, R + 0.04f, R + 0.04f, 0.05f, frame);
    TC(M - 0.03f, R + 0.12f, R + 0.12f, 0.05f, pad);                                          /* oslona sprezyn */
    TC(M + 0.025f, R - 0.22f, R - 0.22f, 0.012f, dark);                                       /* mata */
    for (k = 0; k < n; k++) {
        float a = k * 6.2832f / n, a2 = (k + 1) * 6.2832f / n, am = (a + a2) * 0.5f, rr = R - 0.05f;
        float px = cosf(a) * rr, pz = sinf(a) * rr, qx = cosf(a2) * rr, qz = sinf(a2) * rr;
        int door = fabsf(am - 1.5708f) < 0.25f;                                                /* wejscie od poludnia */
        if (k % 2 == 0) {                                                                      /* slupki w piance */
            TD(px, M, pz, px, H, pz, 0.025f, frame); TD(px, M + 0.05f, pz, px, H - 0.08f, pz, 0.05f, foam);
            TD(px, H, pz, px * 0.96f, H + 0.08f, pz * 0.96f, 0.025f, frame);
        }
        TD(px, H, pz, qx, H, qz, 0.022f, frame);                                               /* gorna lina */
        if (door) {                                                                            /* zamek wejscia: obramowanie otworu */
            TD(px, M + 0.06f, pz, px, H - 0.05f, pz, 0.02f, rgb(220, 220, 226)); TD(qx, M + 0.06f, qz, qx, H - 0.05f, qz, 0.02f, rgb(220, 220, 226));
            continue;
        }
        for (q = 0; q < 16; q++) { float y = M + 0.08f + q * (H - M - 0.08f) / 16.0f; TD(px, y, pz, qx, y, qz, 0.008f, net); }   /* siatka: oczka ok. 11 cm */
        for (i = 0; i < 6; i++) { float b = a + i * (a2 - a) / 6, cx = cosf(b) * rr, cz = sinf(b) * rr; TD(cx, M + 0.06f, cz, cx, H, cz, 0.008f, net); }
    }
#undef TD
#undef TC
}
/* panel ogrodzenia (dekoracja 'F'): srodek x,z, wektor panelu (w, d), wysokosc panelu h nad cokolem; slupek na poczatku panelu */
static void drawFencePanel(const Deco *e)
{
    float L = sqrtf(e->w * e->w + e->d * e->d), a, H = e->h, P = 0.25f, y0 = e->y;
    RGB8 wire = rgb(58, 64, 70), post = rgb(40, 44, 50), con = rgb(182, 180, 174);
    int i, n;
    if (L < 0.05f) return;
    a = atan2f(-e->d, e->w) * 180.0f / PI;
    glPushMatrix(); glTranslatef(e->x, 0, e->z); glRotatef(a, 0, 1, 0);
    sbox(0, y0 + P * 0.5f, 0, L, P, 0.06f, con);                                       /* cokol betonowy */
    n = (int)(L / 0.1f + 0.5f); if (n < 1) n = 1;
    for (i = 1; i < n; i++) sbox(-L * 0.5f + i * L / n, y0 + P + H * 0.5f, 0, 0.006f, H, 0.006f, wire);    /* druty pionowe co ok. 10 cm */
    for (i = 0; i <= 7; i++) sbox(0, y0 + P + 0.02f + i * (H - 0.04f) / 7.0f, 0, L, 0.006f, 0.008f, wire);
    for (i = 1; i <= 3; i++) sbox(0, y0 + P + H * i / 4.0f, 0.025f, L, 0.10f, 0.006f, wire);         /* przetloczenia V (panel 3D) */
    sbox(-L * 0.5f, y0 + (P + H + 0.08f) * 0.5f, 0, 0.06f, P + H + 0.08f, 0.06f, post);             /* slupek */
    glPopMatrix();
}
/* gesta sciana miskantow wzdluz skosnej linii (x,z srodek; w,d wektor; h wysokosc): plyta ze zdzblami po obu stronach;
 * zapisywana do sladow w ukladzie swiata (zatrzymuje kule i wzrok jak narysowano) */
static void drawMiscWall(const Deco *e, RGB8 c, RGB8 cd)
{
    const float T = 0.54f;
    float L = sqrtf(e->w * e->w + e->d * e->d), a, u;
    int k;
    if (L < 0.05f) return;
    a = atan2f(-e->d, e->w) * 180.0f / PI;
    glPushMatrix(); glTranslatef(e->x, 0, e->z); glRotatef(a, 0, 1, 0);
    capIdentity(); capTranslate(e->x, 0, e->z); capRotate(a, 1);
    sbox(0, e->y + e->h / 2, 0, L, e->h, T, c);
    for (k = 0, u = -L / 2 + 0.12f; u < L / 2 - 0.05f; u += 0.19f, k++) {       /* pasma zdzbel po obu stronach (rozne odcienie i wysokosci) */
        float hh = e->h * (0.86f + 0.06f * (k * 7 % 5)), sd = (k & 1) ? 1.0f : -1.0f;
        RGB8 cc = (k % 3) ? cd : c;
        sbox(u, e->y + hh / 2, sd * (T / 2 + 0.02f), 0.07f, hh, 0.04f, cc);
        sbox(u + 0.09f, e->y + hh * 0.47f, -sd * (T / 2 + 0.02f), 0.06f, hh * 0.94f, 0.04f, (k % 4) ? c : cd);
    }
    capIdentity();
    glPopMatrix();
}
static void drawDeco(const MapDef *m)
{
    int n, i;
    const Deco *dk = mapDeco(m, &n);
    if (!dk) return;
    glDisable(GL_TEXTURE_2D);
    for (i = 0; i < n; i++) {
        const Deco *e = &dk[i];
        RGB8 c1 = rgb(e->c[0], e->c[1], e->c[2]), c2 = rgb(e->c[3], e->c[4], e->c[5]);
        int cx = (int)(e->x / CELL), cz = (int)(e->z / CELL);
        if (cx < 0) cx = 0; if (cz < 0) cz = 0; if (cx >= MW) cx = MW - 1; if (cz >= MH) cz = MH - 1;
        if (BAKE_OUT(cx, cz)) continue;
        if ((e->f & 4) || (e->k == 'B' && (e->f & 16))) continue;   /* szyba okna / balustrady: rysowana osobno, polprzezroczysta (drawGlassDeco) */
        switch (e->k) {
        case 'B': if (!(e->f & 64)) sbox(e->x, e->y + e->h / 2, e->z, e->w, e->h, e->d, c1); break;   /* 64: sama kolizja (niewidoczna) */
        case 'T': drawTrampolineDeco(e); break;
        case 'C': tube(v3(e->x, e->y, e->z), v3(e->x, e->y + e->h, e->z), e->w, e->d, c1, 14); break;
        case 'O': ellipsoid(e->x, e->y, e->z, e->w, e->h, e->d, c1); break;
        case 'G': drawGable(e, c1, c2); break;
        case 'F': drawFencePanel(e); break;
        case 'Z': drawSlide(e, c1); break;
        case 'M': drawMiscWall(e, c1, c2); break;
        }
    }
}

static void drawCeiling(void)
{
    const MapDef *m = &mapSet[curMap];
    float h = m->wallH * MSC + lvlTop + 0.01f;
    glEnable(GL_TEXTURE_2D);
    if (m->wallKind == WL_ROCK) {
        glBindTexture(GL_TEXTURE_2D, texWall);
        glColor3f(0.55f, 0.55f, 0.55f);
    } else {                                   /* gladki sufit w stonowanym kolorze scian */
        glBindTexture(GL_TEXTURE_2D, texCloth);
        glColor3f(m->wa[0] / 330.0f, m->wa[1] / 330.0f, m->wa[2] / 330.0f);
    }
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(0, h, 0);
    glTexCoord2f(MW, 0); glVertex3f(MW * CELL, h, 0);
    glTexCoord2f(MW, MH); glVertex3f(MW * CELL, h, MH * CELL);
    glTexCoord2f(0, MH); glVertex3f(0, h, MH * CELL);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    if (m->wallKind != WL_ROCK)               /* swietlowki */
        { int x, z; for (z = 4; z < MH; z += 5) for (x = 4; x < MW; x += 5) sbox(x * CELL + 1, h - 0.04f, z * CELL + 1, 1.4f, 0.06f, 0.5f, rgb(255, 252, 232)); }
}

/* świat jeszcze raz, jako listy kafelków; obwiednie liczone zachowawczo (z zapasem), zweryfikowane testem */
static void bakeTiles(void)
{
    const MapDef *m = &mapSet[curMap];
    int tx, tz, k, i, x, z, n;
    float top = m->wallH * MSC + lvlTop + 1.0f;
    nTileX = (MW + TILE - 1) / TILE; nTileZ = (MH + TILE - 1) / TILE;
    n = nTileX * nTileZ;
    tilesReady = 0;
#ifdef STREFA_ANDROID
    return;
#endif
    if (n > TILE_MAX) return;                           /* za duża mapa: zostaje jedna lista */
    if (!tileBase) tileBase = glGenLists(TILE_MAX * 3 + 2);
    tileFloor = tileBase; tileSites = tileBase + 1;
    for (i = 0; i < n; i++) for (k = 0; k < 3; k++) wTile[i].list[k] = tileBase + 2 + i * 3 + k;
    bakeKind = BK_FLOOR; glNewList(tileFloor, GL_COMPILE); drawStatic(); glEndList();
    bakeKind = BK_SITES; glNewList(tileSites, GL_COMPILE); drawStatic(); glEndList();
    for (tz = 0; tz < nTileZ; tz++)
        for (tx = 0; tx < nTileX; tx++) {
            WorldTile *t = &wTile[tz * nTileX + tx];
            static const int KIND[3] = { BK_BOX, BK_TERRAIN, BK_PROP };
            float x0 = tx * TILE * CELL, z0 = tz * TILE * CELL, x1 = (tx + 1) * TILE * CELL, z1 = (tz + 1) * TILE * CELL;
            bakeX0 = tx * TILE; bakeX1 = bakeX0 + TILE; bakeZ0 = tz * TILE; bakeZ1 = bakeZ0 + TILE;
            memset(t->used, 0, sizeof t->used);
            for (k = 0; k < 3; k++) { t->mn[k][0] = t->mn[k][1] = t->mn[k][2] = 1e9f; t->mx[k][0] = t->mx[k][1] = t->mx[k][2] = -1e9f; }
            for (i = 0; i < nbox; i++) {                /* ściany: obwiednia sumy brył przypisanych do kafelka */
                const Box *b;
                float ty;
                if (boxes[i].tex != 0 || BAKE_OUT(boxCellX(i), boxCellZ(i))) continue;
                b = &boxes[i];
                ty = !m->lvl ? m->wallH * MSC : b->mx.y;
                if (ty < b->mx.y) ty = b->mx.y;
                t->used[0] = 1;
                if (b->mn.x < t->mn[0][0]) t->mn[0][0] = b->mn.x; if (b->mn.y < t->mn[0][1]) t->mn[0][1] = b->mn.y; if (b->mn.z < t->mn[0][2]) t->mn[0][2] = b->mn.z;
                if (b->mx.x > t->mx[0][0]) t->mx[0][0] = b->mx.x; if (ty > t->mx[0][1]) t->mx[0][1] = ty; if (b->mx.z > t->mx[0][2]) t->mx[0][2] = b->mx.z;
            }
            t->used[1] = m->lvl != NULL;                /* teren i ślady: cały zakres pól kafelka */
            for (z = bakeZ0; z < bakeZ1 && z < MH && !t->used[1]; z++) for (x = bakeX0; x < bakeX1 && x < MW; x++) if (m->row[z][x] == ',') { t->used[1] = 1; break; }
            t->mn[1][0] = x0 - 0.5f; t->mn[1][1] = -3.0f; t->mn[1][2] = z0 - 0.5f;
            t->mx[1][0] = x1 + 0.5f; t->mx[1][1] = top; t->mx[1][2] = z1 + 0.5f;
            for (z = bakeZ0; z < bakeZ1 && z < MH; z++)  /* rekwizyty: z zapasem na rozmiar i obrót */
                for (x = bakeX0; x < bakeX1 && x < MW; x++) {
                    float w, d, r;
                    const Slot *sl;
                    char ch = m->row[z][x];
                    if (!isProp(ch)) continue;
                    sl = &m->slot[propSlot(ch)];
                    slotSize(sl, ch, &w, &d);
                    r = (w > d ? w : d) * 1.2f + 3.0f;
                    t->used[2] = 1;
                    if (x * CELL - r < t->mn[2][0]) t->mn[2][0] = x * CELL - r;
                    if (z * CELL - r < t->mn[2][2]) t->mn[2][2] = z * CELL - r;
                    if (x * CELL + r + w > t->mx[2][0]) t->mx[2][0] = x * CELL + r + w;
                    if (z * CELL + r + d > t->mx[2][2]) t->mx[2][2] = z * CELL + r + d;
                    t->mn[2][1] = -3.0f; t->mx[2][1] = top + 8.0f;
                }
            {                                                   /* dekoracje: obwiednia z zapasem na okapy */
                int nd, di;
                const Deco *dk = mapDeco(m, &nd);
                for (di = 0; dk && di < nd; di++) {
                    const Deco *e = &dk[di];
                    int cx = (int)(e->x / CELL), cz = (int)(e->z / CELL);
                    float r = 3.0f + (fabsf(e->w) > fabsf(e->d) ? fabsf(e->w) : fabsf(e->d)) * (e->k == 'B' || e->k == 'G' || e->k == 'F' ? 0.5f : 1.0f);
                    if (cx < bakeX0 || cx >= bakeX1 || cz < bakeZ0 || cz >= bakeZ1) continue;
                    t->used[2] = 1;
                    if (e->x - r < t->mn[2][0]) t->mn[2][0] = e->x - r;
                    if (e->z - r < t->mn[2][2]) t->mn[2][2] = e->z - r;
                    if (e->x + r > t->mx[2][0]) t->mx[2][0] = e->x + r;
                    if (e->z + r > t->mx[2][2]) t->mx[2][2] = e->z + r;
                    t->mn[2][1] = -3.0f; if (top + 14.0f > t->mx[2][1]) t->mx[2][1] = top + 14.0f;
                }
            }
            for (k = 0; k < 3; k++) {
                bakeKind = KIND[k];
                glNewList(t->list[k], GL_COMPILE);
                drawStatic();
                glEndList();
            }
        }
    bakeKind = BK_ALL;
    tilesReady = 1;
}

/* tekstury i lista wyswietlania dla wybranej mapy */
static void loadMapGraphics(void)
{
    const MapDef *m = &mapSet[curMap];
    if (texFloor) glDeleteTextures(1, &texFloor);
    if (texWall) glDeleteTextures(1, &texWall);
    paintFloor(m->floorKind, col3(m->fa), col3(m->fb));
    texFloor = cvUpload(1);
    if (texGrass) glDeleteTextures(1, &texGrass);
    texGrass = 0;
    if (curMap == 35) { RGB8 ga = { 78, 116, 56 }, gb = { 96, 134, 64 }; paintFloor(FL_GRASS, ga, gb); texGrass = cvUpload(1); paintFloor(m->floorKind, col3(m->fa), col3(m->fb)); }
    paintWall(m->wallKind, col3(m->wa), col3(m->wb));
    texWall = cvUpload(1);
    if (!worldList) worldList = glGenLists(1);
    glNewList(worldList, GL_COMPILE);
    drawStatic();                                       /* caly swiat (i zapis do śladów po kulach) */
    glEndList();
    bakeTiles();
}
