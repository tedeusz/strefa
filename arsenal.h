/* arsenal.h - bronie z CS 1.6: tabela parametrow (obrazenia wzorowane na CS:GO), menu zakupow (uklad CS:GO) i modele.
 * Wymaga bron.h. Uklad modelu: -z do przodu, +y w gore. */

enum { W_KNIFE, W_GLOCK, W_USP, W_P228, W_DEAGLE, W_FIVESEVEN, W_ELITE,
       W_M3, W_XM1014,
       W_MAC10, W_TMP, W_MP5, W_UMP45, W_P90,
       W_GALIL, W_FAMAS, W_SCOUT, W_AK, W_M4A1, W_SG552, W_AUG, W_AWP, W_G3SG1, W_SG550,
       W_M249,
       W_HE, W_FLASH, W_SMOKE, W_BOMB, W_COUNT };
enum { K_KNIFE, K_PISTOL, K_SHOTGUN, K_SMG, K_RIFLE, K_SNIPER, K_MG, K_GRENADE, K_BOMB };

typedef struct {
    const wchar_t *name;
    int kind, price, award;       /* cena i nagroda za eliminacje */
    float dmg;                    /* obrazenia jednej kuli (srutu) z bliska, w tulow */
    int pellets;
    float pen;                    /* jaka czesc obrazen przechodzi przez pancerz */
    float range;                  /* mnoznik co 500 jednostek CS (9,5 m) */
    float rpm;
    int automatic;
    int mag, reserve;
    int pack, packPrice;          /* dokupywanie amunicji */
    float reload;                 /* strzelby: na jeden naboj */
    float spread, moveSpread, kick, climb;
    float mobility;               /* predkosc biegu jak w CS (noz = 250) */
    int zoom;                     /* 0 brak, 1 jeden stopien, 2 snajperka */
} WeaponDef;

static const WeaponDef WEAP[W_COUNT] = {
 /* nazwa              rodzaj     cena nagr  obr  sr  pen    zasieg  rpm  aut mag rez paczka  przeład rozrzut ruch   odrzut podrzut mob zoom */
 { L"Nóż motylkowy",   K_KNIFE,      0, 1500,  40, 1, 0.850f, 1.00f,  133, 1,   0,   0,  0,   0, 0.0f, 0.000f, 0.000f, 0.00f, 0.000f, 250, 0 },
 { L"Glock-18",        K_PISTOL,   200,  300,  30, 1, 0.470f, 0.85f,  400, 0,  20, 120, 30,  20, 2.2f, 0.007f, 0.018f, 0.08f, 0.010f, 240, 0 },
 { L"USP .45",         K_PISTOL,   200,  300,  35, 1, 0.505f, 0.91f,  352, 0,  12,  24, 12,  25, 2.2f, 0.006f, 0.018f, 0.09f, 0.012f, 240, 0 },
 { L"P228",            K_PISTOL,   300,  300,  38, 1, 0.640f, 0.90f,  400, 0,  13,  26, 13,  50, 2.2f, 0.007f, 0.018f, 0.10f, 0.014f, 240, 0 },
 { L"Desert Eagle",    K_PISTOL,   700,  300,  63, 1, 0.932f, 0.81f,  267, 0,   7,  35,  7,  40, 2.2f, 0.006f, 0.045f, 0.22f, 0.036f, 230, 0 },
 { L"Five-SeveN",      K_PISTOL,   500,  300,  32, 1, 0.9115f,0.81f,  400, 0,  20, 100, 50,  50, 2.2f, 0.007f, 0.018f, 0.08f, 0.010f, 240, 0 },
 { L"Dual Berettas",   K_PISTOL,   400,  300,  40, 1, 0.625f, 0.79f,  500, 0,  30, 120, 30,  20, 3.8f, 0.012f, 0.020f, 0.07f, 0.009f, 240, 0 },
 { L"M3 Super 90",     K_SHOTGUN, 1050,  900,  26, 9, 0.500f, 0.70f,   68, 0,   8,  32,  8,  65, 0.50f,0.048f, 0.010f, 0.28f, 0.040f, 220, 0 },
 { L"XM1014",          K_SHOTGUN, 2000,  900,  20, 6, 0.800f, 0.70f,  171, 1,   7,  32,  8,  65, 0.45f,0.050f, 0.012f, 0.18f, 0.026f, 215, 0 },
 { L"MAC-10",          K_SMG,     1050,  600,  29, 1, 0.575f, 0.80f,  800, 1,  30, 100, 12,  25, 2.6f, 0.016f, 0.008f, 0.034f,0.006f, 240, 0 },
 { L"TMP",             K_SMG,     1250,  600,  26, 1, 0.600f, 0.87f,  857, 1,  30, 120, 30,  20, 2.1f, 0.013f, 0.008f, 0.028f,0.005f, 240, 0 },
 { L"MP5 Navy",        K_SMG,     1500,  600,  28, 1, 0.625f, 0.85f,  750, 1,  30, 120, 30,  20, 2.6f, 0.011f, 0.008f, 0.028f,0.005f, 235, 0 },
 { L"UMP45",           K_SMG,     1200,  600,  35, 1, 0.650f, 0.75f,  666, 1,  25, 100, 12,  25, 3.5f, 0.012f, 0.009f, 0.040f,0.006f, 230, 0 },
 { L"P90",             K_SMG,     2000,  300,  26, 1, 0.690f, 0.86f,  857, 1,  50, 100, 50,  50, 3.3f, 0.013f, 0.007f, 0.028f,0.004f, 230, 0 },
 { L"Galil",           K_RIFLE,   1800,  300,  30, 1, 0.775f, 0.98f,  666, 1,  35,  90, 30,  60, 3.0f, 0.012f, 0.034f, 0.048f,0.006f, 215, 0 },
 { L"Famas",           K_RIFLE,   2050,  300,  30, 1, 0.700f, 0.96f,  666, 1,  25,  90, 30,  60, 3.3f, 0.011f, 0.030f, 0.044f,0.005f, 220, 0 },
 { L"Scout",           K_SNIPER,  1700,  300,  88, 1, 0.850f, 0.98f,   48, 0,  10,  90, 30,  80, 3.7f, 0.040f, 0.030f, 0.20f, 0.020f, 230, 2 },
 { L"AK-47",           K_RIFLE,   2700,  300,  36, 1, 0.775f, 0.98f,  600, 1,  30,  90, 30,  80, 2.4f, 0.011f, 0.036f, 0.055f,0.007f, 215, 0 },
 { L"M4A1",            K_RIFLE,   3100,  300,  33, 1, 0.700f, 0.97f,  666, 1,  30,  90, 30,  60, 3.1f, 0.009f, 0.032f, 0.044f,0.005f, 225, 0 },
 { L"SG552",           K_RIFLE,   3000,  300,  30, 1, 0.950f, 0.98f,  600, 1,  30,  90, 30,  60, 2.8f, 0.010f, 0.034f, 0.048f,0.006f, 210, 1 },
 { L"AUG",             K_RIFLE,   3400,  300,  28, 1, 0.900f, 0.98f,  600, 1,  30,  90, 30,  60, 3.8f, 0.009f, 0.030f, 0.042f,0.005f, 220, 1 },
 { L"AWP",             K_SNIPER,  4750,  100, 115, 1, 0.975f, 0.99f,   41, 0,  10,  30, 10, 125, 3.7f, 0.065f, 0.060f, 0.34f, 0.045f, 200, 2 },
 { L"G3SG1",           K_SNIPER,  5000,  300,  80, 1, 0.825f, 0.98f,  240, 1,  20,  90, 30,  80, 4.7f, 0.040f, 0.050f, 0.14f, 0.016f, 215, 2 },
 { L"SG550",           K_SNIPER,  5000,  300,  80, 1, 0.825f, 0.98f,  240, 1,  20,  90, 30,  60, 3.1f, 0.040f, 0.050f, 0.14f, 0.016f, 215, 2 },
 { L"M249",            K_MG,      4200,  300,  35, 1, 0.800f, 0.97f,  750, 1, 100, 200, 30,  60, 5.7f, 0.018f, 0.050f, 0.042f,0.005f, 195, 0 },
 { L"Granat HE",       K_GRENADE,  300,  300,  99, 1, 0.575f, 1.00f,   60, 0,   0,   0,  0,   0, 0.0f, 0.000f, 0.000f, 0.00f, 0.000f, 245, 0 },
 { L"Granat błyskowy", K_GRENADE,  200,  300,   0, 1, 1.000f, 1.00f,   60, 0,   0,   0,  0,   0, 0.0f, 0.000f, 0.000f, 0.00f, 0.000f, 245, 0 },
 { L"Granat dymny",    K_GRENADE,  300,  300,   0, 1, 1.000f, 1.00f,   60, 0,   0,   0,  0,   0, 0.0f, 0.000f, 0.000f, 0.00f, 0.000f, 245, 0 },
 { L"Bomba",           K_BOMB,       0,    0,   0, 1, 1.000f, 1.00f,   60, 0,   0,   0,  0,   0, 0.0f, 0.000f, 0.000f, 0.00f, 0.000f, 245, 0 },
};

static int isGun(int w) { return w > W_KNIFE && w < W_HE; }

/* Celnosc w ruchu jak w CS:GO (wartosci broni z zestawien plikow gry, w tysiecznych radiana):
 * rozrzut w biegu, w skoku, tuz po ladowaniu i czas (s), w ktorym kara po ladowaniu spada do 10%.
 * Bronie z CS 1.6 bez odpowiednika dostaja dane najblizszej (P228 = P250, M3 = Nova, Scout = SSG 08 itd.). */
static const float MOVEACC[W_COUNT][4] = {
    { 0, 0, 0, 0.3f },
    { 17.6f, 95.5f, 10.7f, 0.20f }, { 20.3f, 100.9f, 22, 0.35f }, { 31.1f, 104.1f, 24, 0.345f }, { 54.3f, 146.2f, 84.1f, 0.81f },
    { 51.1f, 100.8f, 22, 0.20f }, { 26.9f, 167.4f, 63.7f, 0.525f },
    { 75.8f, 165.3f, 40, 0.46f }, { 81.0f, 175.8f, 42, 0.507f },
    { 27.9f, 47.2f, 12, 0.40f }, { 38.6f, 28.0f, 8, 0.258f }, { 30.5f, 70.2f, 17, 0.437f }, { 43.2f, 51.7f, 13, 0.35f }, { 45.7f, 104.7f, 29.3f, 0.372f },
    { 132.9f, 159.2f, 33, 0.30f }, { 103.8f, 114.8f, 25, 0.25f }, { 155.4f, 37.7f, 8, 0.142f }, { 182.1f, 147.8f, 33.6f, 0.368f },
    { 143.4f, 102.8f, 21.7f, 0.339f }, { 140.3f, 113.3f, 25, 0.453f }, { 145.3f, 115.8f, 26, 0.43f }, { 257.5f, 214.8f, 105.6f, 0.345f },
    { 176.6f, 179.9f, 83.0f, 0.544f }, { 176.6f, 179.9f, 83.0f, 0.544f },
    { 166.0f, 289.2f, 60, 0.603f },
    { 0, 0, 0, 0.3f }, { 0, 0, 0, 0.3f }, { 0, 0, 0, 0.3f }, { 0, 0, 0, 0.3f },
};
#define ACC_FREE 0.34f             /* do 34% predkosci biegu z ta bronia strzela sie jak stojac */
#define ACC_FRICTION 5.2f          /* hamowanie jak sv_friction: z biegu do pelnej celnosci w ok. 0,2 s */

/* rozrzut (radiany) od biegu z predkoscia speed (m/s); cichy chod narasta liniowo, bieg od razu mocno */
static float moveCone(int w, float speed, int walking)
{
    float top = 5.8f * WEAP[w].mobility / 250.0f, f;
    if (!isGun(w)) return 0;
    f = clampf((speed - top * ACC_FREE) / (top * (0.95f - ACC_FREE)), 0, 1);
    if (!walking && f > 0) f = powf(f, 0.25f);
    return f * MOVEACC[w][0] / 1000.0f;
}
static int isPrimary(int w) { return w >= W_M3 && w < W_HE; }
static int isNade(int w) { return w >= W_HE && w <= W_SMOKE; }
static int isPistol(int w) { return w >= W_GLOCK && w <= W_ELITE; }

/* ---------------------------------------------------------------- obrazenia */
enum { HG_HEAD, HG_CHEST, HG_STOMACH, HG_LEGS };
static const float HG_MULT[4] = { 4.0f, 1.0f, 1.25f, 0.75f };
static const wchar_t *HG_NAME[4] = { L"głowa", L"tułów", L"brzuch", L"nogi" };

/* czy trafione miejsce chroni pancerz: glowe tylko helm, nog nic */
static int armorCovers(int group, float armor, int helmet)
{
    if (armor <= 0 || group == HG_LEGS) return 0;
    return group == HG_HEAD ? helmet : 1;
}

/* obrazenia jednej kuli z odleglosci dist metrow */
static float hitDamage(int w, int group, float dist, float armor, int helmet)
{
    float d = WEAP[w].dmg * powf(WEAP[w].range, dist / 9.525f) * HG_MULT[group];
    if (armorCovers(group, armor, helmet)) d *= WEAP[w].pen;
    return floorf(d + 0.001f);
}

/* ---------------------------------------------------------------- menu zakupow (uklad cyfr jak w CS 1.6) */
enum { IT_KEVLAR = W_COUNT, IT_VESTHELM, IT_KIT, IT_NONE };
enum { BM_CLOSED, BM_MAIN, BM_PISTOLS, BM_HEAVY, BM_SMGS, BM_RIFLES, BM_GEAR, BM_NADES };
#define BUY_SLOTS 6

static const wchar_t *BUY_MAIN[6] = { L"Pistolety", L"Ciężka broń", L"Pistolety maszynowe", L"Karabiny", L"Wyposażenie", L"Granaty" };
static const wchar_t *SIDE_NAME[2] = { L"Ciemni", L"Jaśni" };

/* pozycje podmenu pod tymi samymi cyframi co w CS:GO; [0] sklep ciemnych, [1] jasnych;
 * X = miejsce broni, ktorej w grze nie ma. Odpowiedniki: P228=P250, TMP=MP9, M3=Nova, MP5=MP7,
 * Scout=SSG 08, SG552=SG 553, SG550=SCAR-20. */
#define X IT_NONE
static const int BUY_LIST[2][6][BUY_SLOTS] = {
    { { W_GLOCK, W_ELITE, W_P228, X, W_DEAGLE, X },
      { W_M3, W_XM1014, X, W_M249, X, X },
      { W_MAC10, W_MP5, W_UMP45, W_P90, X, X },
      { W_GALIL, W_AK, W_SCOUT, W_SG552, W_AWP, W_G3SG1 },
      { IT_KEVLAR, IT_VESTHELM, X, X, X, X },
      { X, X, W_FLASH, W_HE, W_SMOKE, X } },
    { { W_USP, W_ELITE, W_P228, W_FIVESEVEN, W_DEAGLE, X },
      { W_M3, W_XM1014, X, W_M249, X, X },
      { W_TMP, W_MP5, W_UMP45, W_P90, X, X },
      { W_FAMAS, W_M4A1, W_SCOUT, W_AUG, W_AWP, W_SG550 },
      { IT_KEVLAR, IT_VESTHELM, X, IT_KIT, X, X },
      { X, X, W_FLASH, W_HE, W_SMOKE, X } },
};
#undef X

/* ---------------------------------------------------------------- modele */
typedef struct { float muzzleY, muzzleZ, rearZ, foreY, foreZ; } GunPose;

/* teksturowany prostopadloscian z kolorem (srodek, wymiary) */
static void gbox(GLuint tex, int r, int g, int b, float cx, float cy, float cz, float w, float h, float d)
{
    float x0 = cx - w / 2, x1 = cx + w / 2, y0 = cy - h / 2, y1 = cy + h / 2, z0 = cz - d / 2, z1 = cz + d / 2;
    float k = 6.0f, uw = w * k, uh = h * k, ud = d * k, o = cz * k;
    float cr = r / 255.0f, cg = g / 255.0f, cb = b / 255.0f;
    if (gunDry) return;
#define TV(u, v, x, y, z) glTexCoord2f(u, v); glVertex3f(x, y, z)
#define SH(s) glColor3f(cr * s, cg * s, cb * s)
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glBegin(GL_QUADS);
    SH(1.00f); TV(o, 0, x0, y1, z0); TV(o + ud, 0, x0, y1, z1); TV(o + ud, uw, x1, y1, z1); TV(o, uw, x1, y1, z0);
    SH(0.45f); TV(o, 0, x0, y0, z0); TV(o, uw, x1, y0, z0); TV(o + ud, uw, x1, y0, z1); TV(o + ud, 0, x0, y0, z1);
    SH(0.70f); TV(0, 0, x0, y0, z1); TV(uw, 0, x1, y0, z1); TV(uw, uh, x1, y1, z1); TV(0, uh, x0, y1, z1);
    SH(0.55f); TV(0, 0, x1, y0, z0); TV(uw, 0, x0, y0, z0); TV(uw, uh, x0, y1, z0); TV(0, uh, x1, y1, z0);
    SH(0.80f); TV(o + ud, 0, x1, y0, z1); TV(o, 0, x1, y0, z0); TV(o, uh, x1, y1, z0); TV(o + ud, uh, x1, y1, z1);
    SH(0.88f); TV(o, 0, x0, y0, z0); TV(o + ud, 0, x0, y0, z1); TV(o + ud, uh, x0, y1, z1); TV(o, uh, x0, y1, z0);
    glEnd();
    glDisable(GL_TEXTURE_2D);
#undef TV
#undef SH
}
static void gboxRot(GLuint tex, int r, int g, int b, float cx, float cy, float cz, float w, float h, float d, float deg)
{
    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glRotatef(deg, 1, 0, 0);
    gbox(tex, r, g, b, 0, 0, 0, w, h, d);
    glPopMatrix();
}

/* czesci wspolne */
static void pBarrel(float y, float z0, float z1, float rad) { tube(v3(0, y, z0), v3(0, y, z1), rad, rad, GUNMETAL, 10); }
static void pGrip(GLuint tex, int r, int g, int b)             /* chwyt i spust w stalym miejscu */
{
    gboxRot(tex, r, g, b, 0, -0.085f, 0.068f, 0.034f, 0.105f, 0.045f, -17);
    sbox(0, -0.066f, -0.005f, 0.006f, 0.006f, 0.072f, DARKMETAL);
    sbox(0, -0.050f, -0.040f, 0.006f, 0.034f, 0.006f, DARKMETAL);
    tboxRot(texSteel, 0, -0.045f, 0.002f, 0.007f, 0.030f, 0.008f, -14);
}
static void pMag(float z, float lenm, float tilt, float drop, int r, int g, int b)
{
    if (drop >= 0.5f) return;
    glPushMatrix();
    glTranslatef(0, -0.030f - drop, z);
    glRotatef(tilt, 1, 0, 0);
    gbox(texHandle, r, g, b, 0, -lenm / 2, 0, 0.030f, lenm, 0.052f);
    sbox(0, -lenm - 0.003f, 0, 0.036f, 0.008f, 0.058f, DARKMETAL);
    glPopMatrix();
}
static void pCurvedMag(float z, int n, float drop, int r, int g, int b)
{
    float y = -0.040f, a = 4;
    int i;
    if (drop >= 0.5f) return;
    for (i = 0; i < n; i++) {
        a += 6.0f;
        glPushMatrix();
        glTranslatef(0, y - drop, z);
        glRotatef(a, 1, 0, 0);
        gbox(texHandle, r, g, b, 0, -0.016f, 0, 0.030f, 0.036f, 0.056f);
        glPopMatrix();
        y -= 0.031f * cosf(a * PI / 180);
        z -= 0.031f * sinf(a * PI / 180);
    }
}
static void pScope(float y, float zc, float lenm, float rad)
{
    float z0 = zc + lenm / 2, z1 = zc - lenm / 2;
    tube(v3(0, y, z0), v3(0, y, z1), rad * 0.72f, rad * 0.72f, DARKMETAL, 12);
    tube(v3(0, y, z0), v3(0, y, z0 - 0.045f), rad, rad, DARKMETAL, 12);
    tube(v3(0, y, z1 + 0.055f), v3(0, y, z1), rad * 1.1f, rad * 1.2f, DARKMETAL, 12);
    tube(v3(0, y, z0 + 0.001f), v3(0, y, z0 + 0.003f), rad * 0.8f, rad * 0.8f, rgb(60, 110, 170), 12);
    tube(v3(0, y, zc), v3(0, y + rad * 1.25f, zc), rad * 0.4f, rad * 0.4f, GUNMETAL, 8);
    sbox(0, y - rad - 0.006f, zc + lenm * 0.2f, 0.016f, 0.022f, 0.020f, GUNMETAL);
    sbox(0, y - rad - 0.006f, zc - lenm * 0.2f, 0.016f, 0.022f, 0.020f, GUNMETAL);
}
static void pSights(float zf, float zr, float y)
{
    sbox(0, y + 0.014f, zf, 0.005f, 0.030f, 0.008f, DARKMETAL);
    sbox(-0.010f, y + 0.008f, zr, 0.007f, 0.018f, 0.012f, DARKMETAL);
    sbox(0.010f, y + 0.008f, zr, 0.007f, 0.018f, 0.012f, DARKMETAL);
}
static void pStock(GLuint tex, int r, int g, int b, float z0, float lenm)     /* pelna kolba */
{
    int i;
    for (i = 0; i < 4; i++) {
        float t = i / 3.0f;
        gbox(tex, r, g, b, 0, -0.008f - t * 0.034f, z0 + lenm * (i + 0.5f) / 4, 0.036f, 0.050f + t * 0.044f, lenm / 4 + 0.004f);
    }
    sbox(0, -0.042f, z0 + lenm + 0.006f, 0.042f, 0.100f, 0.012f, DARKMETAL);
}
static void pWireStock(float z0, float lenm)
{
    tube(v3(0, 0.012f, z0), v3(0, 0.006f, z0 + lenm), 0.0065f, 0.0065f, GUNMETAL, 6);
    tube(v3(0, -0.028f, z0), v3(0, -0.068f, z0 + lenm), 0.0065f, 0.0065f, GUNMETAL, 6);
    sbox(0, -0.030f, z0 + lenm + 0.004f, 0.026f, 0.100f, 0.012f, DARKMETAL);
}
static void pBipod(float z, float y)
{
    int s;
    for (s = -1; s <= 1; s += 2) tube(v3(s * 0.012f, y, z), v3(s * 0.020f, y - 0.022f, z + 0.120f), 0.0055f, 0.0055f, DARKMETAL, 6);
}

/* pistolet: dlugosc zamka, wysokosc, kolor zamka i szkieletu */
static void pistol(float lenm, float h, int sr, int sg, int sb, GLuint ft, int fr, int fg, int fb, float slide, float magDrop)
{
    float zc = 0.062f - lenm / 2;
    gbox(texHandle, sr, sg, sb, 0, 0.028f, zc + slide, 0.040f, h, lenm);
    gbox(texSerr, 255, 255, 255, 0, 0.028f, 0.030f + slide, 0.042f, h - 0.006f, 0.044f);
    sbox(0, 0.032f + h / 2, 0.062f - lenm + 0.012f + slide, 0.007f, 0.012f, 0.012f, DARKMETAL);
    sbox(0, 0.032f + h / 2, 0.048f + slide, 0.024f, 0.012f, 0.012f, DARKMETAL);
    tube(v3(0, 0.028f, 0.062f - lenm), v3(0, 0.028f, 0.062f - lenm - 0.014f), 0.0085f, 0.0085f, DARKMETAL, 10);
    gbox(ft, fr, fg, fb, 0, -0.004f, zc + 0.012f, 0.037f, 0.026f, lenm - 0.026f);
    gboxRot(ft, fr, fg, fb, 0, -0.068f, 0.038f, 0.038f, 0.116f, 0.056f, -17);
    if (magDrop < 0.5f) gboxRot(texPoly, 255, 255, 255, 0, -0.130f - magDrop, 0.058f, 0.042f, 0.014f, 0.064f, -17);
    sbox(0, -0.050f, -0.030f, 0.008f, 0.007f, 0.068f, DARKMETAL);
    sbox(0, -0.033f, -0.062f, 0.008f, 0.034f, 0.007f, DARKMETAL);
    tboxRot(texSteel, 0, -0.032f, -0.020f, 0.008f, 0.028f, 0.008f, -12);
}

#include "bron3d.h"
static void grenadeModel(int w)
{
#ifdef R2_BUILD
    if (r2Hd && b3Has(w)) { b3Draw(w, 0, 0); return; }
#endif
    if (w == W_HE) {
        ellipsoid(0, 0, 0, 0.040f, 0.048f, 0.040f, rgb(84, 104, 52));
        tube(v3(0, 0.040f, 0), v3(0, 0.066f, 0), 0.016f, 0.014f, rgb(150, 154, 160), 10);
        tube(v3(0, -0.006f, 0), v3(0, 0.006f, 0), 0.0405f, 0.0405f, rgb(60, 76, 40), 12);
    } else {
        RGB8 body = w == W_FLASH ? rgb(150, 156, 164) : rgb(70, 92, 66);
        tube(v3(0, -0.050f, 0), v3(0, 0.040f, 0), 0.030f, 0.030f, body, 12);
        tube(v3(0, 0.040f, 0), v3(0, 0.064f, 0), 0.016f, 0.014f, rgb(150, 154, 160), 10);
        tube(v3(0, 0.002f, 0), v3(0, 0.022f, 0), 0.0308f, 0.0308f, w == W_FLASH ? rgb(40, 60, 150) : rgb(230, 200, 50), 12);
        if (w == W_FLASH) {
            int i;
            for (i = 0; i < 8; i++) sbox(sinf(i * PI / 4) * 0.0295f, -0.026f, cosf(i * PI / 4) * 0.0295f, 0.008f, 0.012f, 0.008f, DARKMETAL);
        }
    }
    sbox(0, 0.040f, 0.026f, 0.010f, 0.050f, 0.005f, rgb(180, 184, 190));     /* lyzka */
    tube(v3(-0.012f, 0.070f, 0), v3(0.012f, 0.070f, 0), 0.010f, 0.010f, rgb(210, 180, 80), 8);
}

/* stary model z bryl (tylko gdy brak modelu z Blendera) */
static GunPose drawGunOld(int w, float magDrop, float slide)
{
    GunPose p = { 0.004f, -0.50f, 0.37f, -0.050f, -0.235f };
    int i;
    switch (w) {
    /* ------------------------------------------------ pistolety */
    case W_GLOCK:
        drawGlock(slide, magDrop);
        p.muzzleY = 0.028f; p.muzzleZ = -0.19f; p.rearZ = 0.09f;
        break;
    case W_USP:
        pistol(0.230f, 0.042f, 96, 100, 110, texPoly, 255, 255, 255, slide, magDrop);
        sbox(0, -0.020f, -0.110f, 0.026f, 0.008f, 0.080f, DARKMETAL);
        p.muzzleY = 0.028f; p.muzzleZ = -0.19f; p.rearZ = 0.09f;
        break;
    case W_P228:
        pistol(0.185f, 0.040f, 150, 154, 164, texPoly, 255, 255, 255, slide, magDrop);
        p.muzzleY = 0.028f; p.muzzleZ = -0.15f; p.rearZ = 0.09f;
        break;
    case W_DEAGLE:
        pistol(0.265f, 0.054f, 255, 255, 255, texHandle, 190, 192, 200, slide, magDrop);
        gbox(texHandle, 235, 238, 245, 0, 0.062f, -0.110f, 0.022f, 0.016f, 0.180f);
        for (i = 0; i < 4; i++) sbox(0, 0.071f, -0.060f - i * 0.036f, 0.024f, 0.003f, 0.012f, DARKMETAL);
        gboxRot(texPoly, 255, 255, 255, 0, -0.068f, 0.040f, 0.042f, 0.100f, 0.050f, -17);
        p.muzzleY = 0.032f; p.muzzleZ = -0.23f; p.rearZ = 0.09f;
        break;
    case W_FIVESEVEN:
        pistol(0.215f, 0.040f, 108, 100, 82, texHandle, 168, 148, 108, slide, magDrop);
        p.muzzleY = 0.028f; p.muzzleZ = -0.18f; p.rearZ = 0.09f;
        break;
    case W_ELITE:                      /* jeden z pary; drugi dorysowuje wywolujacy */
        pistol(0.220f, 0.038f, 190, 194, 204, texPoly, 255, 255, 255, slide, magDrop);
        for (i = -1; i <= 1; i += 2) gboxRot(texWood, 255, 255, 255, i * 0.020f, -0.068f, 0.038f, 0.004f, 0.092f, 0.044f, -17);   /* okladki */
        tube(v3(0, 0.046f, -0.040f), v3(0, 0.046f, -0.175f), 0.006f, 0.006f, rgb(200, 204, 214), 8);
        p.muzzleY = 0.028f; p.muzzleZ = -0.18f; p.rearZ = 0.09f;
        break;
    /* ------------------------------------------------ strzelby */
    case W_M3:
        gbox(texSteel, 255, 255, 255, 0, 0.000f, -0.010f, 0.048f, 0.070f, 0.250f);
        pBarrel(0.020f, -0.130f, -0.560f, 0.0125f);
        pBarrel(-0.016f, -0.130f, -0.500f, 0.0140f);
        gbox(texPoly, 255, 255, 255, 0, -0.018f, -0.280f + slide * 2.2f, 0.048f, 0.046f, 0.130f);
        for (i = 0; i < 5; i++) sbox(0, -0.018f, -0.330f + slide * 2.2f + i * 0.025f, 0.051f, 0.048f, 0.006f, DARKMETAL);
        pGrip(texPoly, 255, 255, 255);
        pStock(texPoly, 255, 255, 255, 0.115f, 0.250f);
        pSights(-0.550f, 0.060f, 0.032f);
        p.muzzleY = 0.020f; p.muzzleZ = -0.57f; p.foreZ = -0.28f + slide * 2.2f; p.foreY = -0.052f;
        break;
    case W_XM1014:
        gbox(texHandle, 90, 94, 102, 0, 0.002f, -0.020f, 0.050f, 0.074f, 0.260f);
        pBarrel(0.022f, -0.140f, -0.520f, 0.0130f);
        pBarrel(-0.014f, -0.140f, -0.500f, 0.0150f);
        gbox(texPoly, 255, 255, 255, 0, -0.012f, -0.245f, 0.056f, 0.052f, 0.190f);
        sbox(0, 0.045f, -0.030f, 0.030f, 0.010f, 0.200f, DARKMETAL);
        pGrip(texPoly, 255, 255, 255);
        pStock(texPoly, 255, 255, 255, 0.110f, 0.220f);
        pSights(-0.500f, 0.050f, 0.048f);
        p.muzzleY = 0.022f; p.muzzleZ = -0.53f; p.foreZ = -0.26f; p.foreY = -0.048f;
        break;
    /* ------------------------------------------------ pistolety maszynowe */
    case W_MAC10:
        gbox(texSteel, 255, 255, 255, 0, 0.006f, 0.000f, 0.056f, 0.066f, 0.220f);
        pBarrel(0.012f, -0.110f, -0.175f, 0.0150f);
        pGrip(texSteel, 200, 200, 205);
        pMag(0.075f, 0.185f, -17, magDrop, 90, 94, 100);
        sbox(0, 0.050f, -0.040f + slide, 0.012f, 0.020f, 0.016f, GUNMETAL);
        pSights(-0.095f, 0.090f, 0.038f);
        pWireStock(0.110f, 0.100f);
        tube(v3(0, -0.020f, -0.100f), v3(0, -0.075f, -0.105f), 0.007f, 0.007f, rgb(70, 60, 40), 6);
        p.muzzleY = 0.012f; p.muzzleZ = -0.185f; p.rearZ = 0.22f; p.foreZ = -0.095f; p.foreY = -0.050f;
        break;
    case W_TMP:
        gbox(texPoly, 255, 255, 255, 0, 0.002f, -0.020f, 0.048f, 0.072f, 0.230f);
        tube(v3(0, 0.008f, -0.135f), v3(0, 0.008f, -0.330f), 0.0220f, 0.0220f, DARKMETAL, 12);
        for (i = 0; i < 5; i++) tube(v3(0, 0.008f, -0.170f - i * 0.035f), v3(0, 0.008f, -0.176f - i * 0.035f), 0.0232f, 0.0232f, GUNMETAL, 12);
        pGrip(texPoly, 255, 255, 255);
        pMag(0.070f, 0.175f, -15, magDrop, 80, 84, 92);
        gboxRot(texPoly, 255, 255, 255, 0, -0.070f, -0.095f, 0.030f, 0.080f, 0.034f, 6);
        pSights(-0.120f, 0.080f, 0.038f);
        p.muzzleY = 0.008f; p.muzzleZ = -0.34f; p.rearZ = 0.10f; p.foreZ = -0.095f; p.foreY = -0.065f;
        break;
    case W_MP5:
        gbox(texSteel, 255, 255, 255, 0, 0.004f, -0.020f, 0.046f, 0.062f, 0.280f);
        tube(v3(0, 0.040f, -0.040f), v3(0, 0.040f, -0.320f), 0.0130f, 0.0130f, GUNMETAL, 10);
        gbox(texPoly, 255, 255, 255, 0, -0.010f, -0.230f, 0.054f, 0.050f, 0.140f);
        pBarrel(0.004f, -0.300f, -0.390f, 0.0100f);
        pGrip(texPoly, 255, 255, 255);
        pCurvedMag(-0.085f, 6, magDrop, 110, 114, 122);
        pStock(texPoly, 255, 255, 255, 0.120f, 0.190f);
        tube(v3(-0.012f, 0.052f, -0.320f), v3(0.012f, 0.052f, -0.320f), 0.018f, 0.018f, DARKMETAL, 10);
        tube(v3(-0.012f, 0.050f, 0.070f), v3(0.012f, 0.050f, 0.070f), 0.016f, 0.016f, DARKMETAL, 10);
        tube(v3(-0.020f, 0.040f, -0.200f + slide), v3(-0.044f, 0.042f, -0.200f + slide), 0.006f, 0.008f, GUNMETAL, 8);
        p.muzzleZ = -0.40f; p.rearZ = 0.32f; p.foreZ = -0.23f;
        break;
    case W_UMP45:
        gbox(texPoly, 255, 255, 255, 0, 0.004f, -0.040f, 0.052f, 0.072f, 0.300f);
        gbox(texPoly, 220, 220, 225, 0, -0.014f, -0.240f, 0.050f, 0.040f, 0.110f);
        sbox(0, 0.045f, -0.060f, 0.026f, 0.010f, 0.240f, DARKMETAL);
        pBarrel(0.006f, -0.190f, -0.360f, 0.0120f);
        pGrip(texPoly, 255, 255, 255);
        pMag(-0.090f, 0.185f, 6, magDrop, 70, 74, 80);
        pWireStock(0.110f, 0.200f);
        pSights(-0.180f, 0.070f, 0.048f);
        p.muzzleY = 0.006f; p.muzzleZ = -0.37f; p.rearZ = 0.32f; p.foreZ = -0.22f;
        break;
    case W_P90:
        gbox(texPoly, 255, 255, 255, 0, -0.008f, 0.050f, 0.056f, 0.084f, 0.380f);
        gbox(texPoly, 255, 255, 255, 0, -0.026f, -0.150f, 0.050f, 0.060f, 0.080f);
        gboxRot(texPoly, 255, 255, 255, 0, -0.064f, 0.200f, 0.052f, 0.050f, 0.110f, -20);
        if (magDrop < 0.5f) gbox(texHandle, 190, 170, 120, 0, 0.046f + magDrop * 0.3f, 0.040f, 0.036f, 0.024f, 0.280f);    /* magazynek na gorze */
        sbox(0, 0.078f, -0.080f, 0.028f, 0.030f, 0.060f, DARKMETAL);
        sbox(0, 0.098f, -0.080f, 0.006f, 0.008f, 0.006f, rgb(230, 60, 40));
        pBarrel(0.004f, -0.140f, -0.250f, 0.0110f);
        pGrip(texPoly, 255, 255, 255);
        gboxRot(texPoly, 255, 255, 255, 0, -0.080f, -0.085f, 0.030f, 0.070f, 0.030f, 10);
        p.muzzleZ = -0.26f; p.rearZ = 0.25f; p.foreZ = -0.085f; p.foreY = -0.075f;
        break;
    /* ------------------------------------------------ karabiny */
    case W_AK:
        drawAK(magDrop, slide);
        p.muzzleZ = -0.60f;
        break;
    case W_GALIL:
        gbox(texSteel, 255, 255, 255, 0, 0.000f, -0.020f, 0.052f, 0.068f, 0.300f);
        gbox(texSteel, 230, 230, 235, 0, 0.042f, 0.010f, 0.038f, 0.018f, 0.220f);
        gbox(texPoly, 255, 255, 255, 0, -0.014f, -0.250f, 0.060f, 0.060f, 0.170f);
        for (i = 0; i < 4; i++) sbox(0, -0.014f, -0.310f + i * 0.036f, 0.063f, 0.016f, 0.014f, DARKMETAL);
        tube(v3(0, 0.038f, -0.320f), v3(0, 0.038f, -0.440f), 0.0120f, 0.0120f, GUNMETAL, 10);
        pBarrel(0.004f, -0.330f, -0.560f, 0.0105f);
        pBarrel(0.004f, -0.550f, -0.600f, 0.0150f);
        pSights(-0.510f, 0.040f, 0.040f);
        pGrip(texPoly, 255, 255, 255);
        pCurvedMag(-0.085f, 7, magDrop, 70, 74, 80);
        pWireStock(0.130f, 0.230f);
        tube(v3(0.026f, 0.020f, -0.040f + slide), v3(0.060f, 0.026f, -0.040f + slide), 0.006f, 0.008f, GUNMETAL, 8);
        p.muzzleZ = -0.61f; p.foreZ = -0.25f;
        break;
    case W_FAMAS:
        gbox(texPoly, 255, 255, 255, 0, -0.004f, 0.060f, 0.052f, 0.086f, 0.420f);
        gbox(texPoly, 220, 224, 230, 0, -0.012f, -0.220f, 0.048f, 0.058f, 0.160f);
        tube(v3(0, 0.040f, -0.170f), v3(0, 0.096f, -0.100f), 0.009f, 0.009f, DARKMETAL, 6);   /* dlugi uchwyt */
        tube(v3(0, 0.096f, -0.100f), v3(0, 0.096f, 0.120f), 0.010f, 0.010f, DARKMETAL, 6);
        tube(v3(0, 0.096f, 0.120f), v3(0, 0.040f, 0.180f), 0.009f, 0.009f, DARKMETAL, 6);
        pBarrel(0.004f, -0.290f, -0.440f, 0.0100f);
        pBarrel(0.004f, -0.420f, -0.460f, 0.0150f);
        pGrip(texPoly, 255, 255, 255);
        pMag(0.170f, 0.140f, 6, magDrop, 100, 104, 112);
        sbox(0, -0.052f, 0.280f, 0.050f, 0.040f, 0.030f, DARKMETAL);
        p.muzzleZ = -0.47f; p.rearZ = 0.28f; p.foreZ = -0.21f;
        break;
    case W_M4A1:
        gbox(texSteel, 255, 255, 255, 0, 0.000f, -0.010f, 0.046f, 0.068f, 0.260f);
        tube(v3(0, 0.004f, -0.140f), v3(0, 0.004f, -0.360f), 0.0300f, 0.0280f, rgb(40, 41, 45), 12);
        for (i = 0; i < 7; i++) tube(v3(0, 0.004f, -0.170f - i * 0.028f), v3(0, 0.004f, -0.180f - i * 0.028f), 0.0315f, 0.0315f, DARKMETAL, 12);
        pBarrel(0.004f, -0.360f, -0.540f, 0.0095f);
        pBarrel(0.004f, -0.540f, -0.590f, 0.0140f);
        sbox(0, 0.040f, -0.390f, 0.012f, 0.060f, 0.018f, DARKMETAL);                          /* muszka */
        sbox(0, 0.070f, -0.390f, 0.004f, 0.022f, 0.004f, DARKMETAL);
        tube(v3(0, 0.034f, -0.090f), v3(0, 0.078f, -0.065f), 0.008f, 0.008f, DARKMETAL, 6);   /* uchwyt */
        tube(v3(0, 0.078f, -0.065f), v3(0, 0.078f, 0.060f), 0.009f, 0.009f, DARKMETAL, 6);
        tube(v3(0, 0.078f, 0.060f), v3(0, 0.034f, 0.085f), 0.008f, 0.008f, DARKMETAL, 6);
        pGrip(texPoly, 255, 255, 255);
        pCurvedMag(-0.080f, 5, magDrop, 120, 124, 132);
        tube(v3(0, 0.004f, 0.120f), v3(0, 0.004f, 0.260f), 0.0190f, 0.0190f, GUNMETAL, 10);   /* kolba teleskopowa */
        gbox(texPoly, 255, 255, 255, 0, -0.022f, 0.285f, 0.040f, 0.090f, 0.100f);
        gbox(texPoly, 255, 255, 255, 0, -0.004f, 0.205f, 0.036f, 0.044f, 0.070f);
        p.muzzleZ = -0.60f; p.rearZ = 0.34f; p.foreZ = -0.24f;
        break;
    case W_SG552:
        gbox(texSteel, 255, 255, 255, 0, 0.000f, -0.020f, 0.050f, 0.070f, 0.280f);
        gbox(texHandle, 120, 140, 96, 0, -0.008f, -0.230f, 0.058f, 0.058f, 0.140f);
        pBarrel(0.004f, -0.300f, -0.430f, 0.0105f);
        pBarrel(0.004f, -0.420f, -0.460f, 0.0150f);
        pScope(0.072f, -0.020f, 0.170f, 0.022f);
        pGrip(texHandle, 120, 140, 96);
        pCurvedMag(-0.082f, 6, magDrop, 190, 170, 120);
        pWireStock(0.120f, 0.210f);
        sbox(0, 0.030f, -0.300f, 0.012f, 0.040f, 0.014f, DARKMETAL);
        p.muzzleZ = -0.47f; p.rearZ = 0.34f; p.foreZ = -0.23f;
        break;
    case W_AUG:
        gbox(texHandle, 118, 142, 90, 0, -0.012f, 0.100f, 0.052f, 0.092f, 0.340f);
        gbox(texHandle, 118, 142, 90, 0, -0.004f, -0.130f, 0.046f, 0.060f, 0.140f);
        pScope(0.072f, -0.030f, 0.190f, 0.024f);
        pBarrel(0.004f, -0.190f, -0.470f, 0.0100f);
        pBarrel(0.004f, -0.450f, -0.495f, 0.0140f);
        gboxRot(texHandle, 100, 124, 76, 0, -0.072f, -0.150f, 0.026f, 0.100f, 0.026f, 4);     /* przedni chwyt */
        pGrip(texHandle, 118, 142, 90);
        gbox(texHandle, 118, 142, 90, 0, -0.078f, 0.010f, 0.014f, 0.012f, 0.100f);
        pCurvedMag(0.175f, 5, magDrop, 130, 134, 140);
        sbox(0, -0.020f, 0.276f, 0.056f, 0.108f, 0.016f, DARKMETAL);
        p.muzzleZ = -0.50f; p.rearZ = 0.29f; p.foreZ = -0.15f; p.foreY = -0.075f;
        break;
    /* ------------------------------------------------ snajperki */
    case W_SCOUT:
        gbox(texHandle, 130, 134, 120, 0, -0.012f, -0.080f, 0.040f, 0.048f, 0.320f);
        gbox(texSteel, 255, 255, 255, 0, 0.018f, -0.030f, 0.034f, 0.030f, 0.230f);
        pBarrel(0.016f, -0.140f, -0.640f, 0.0090f);
        pScope(0.068f, -0.040f, 0.230f, 0.021f);
        pGrip(texHandle, 130, 134, 120);
        pMag(-0.075f, 0.070f, 0, magDrop, 90, 94, 100);
        pStock(texHandle, 130, 134, 120, 0.085f, 0.270f);
        tube(v3(0.018f, 0.018f, 0.040f + slide * 2), v3(0.052f, -0.006f, 0.050f + slide * 2), 0.005f, 0.009f, GUNMETAL, 8);
        p.muzzleY = 0.016f; p.muzzleZ = -0.65f; p.foreZ = -0.20f;
        break;
    case W_AWP:
        gbox(texHandle, 92, 128, 68, 0, -0.010f, -0.080f, 0.058f, 0.068f, 0.380f);
        gbox(texSteel, 255, 255, 255, 0, 0.032f, -0.030f, 0.040f, 0.030f, 0.260f);
        pBarrel(0.026f, -0.160f, -0.660f, 0.0135f);
        gbox(texSteel, 255, 255, 255, 0, 0.026f, -0.690f, 0.040f, 0.034f, 0.070f);
        pScope(0.094f, -0.040f, 0.300f, 0.030f);
        pGrip(texHandle, 92, 128, 68);
        pMag(-0.085f, 0.085f, 0, magDrop, 90, 94, 100);
        gbox(texHandle, 92, 128, 68, 0, 0.006f, 0.200f, 0.052f, 0.052f, 0.200f);     /* kolba z otworem */
        gbox(texHandle, 92, 128, 68, 0, -0.078f, 0.210f, 0.046f, 0.040f, 0.190f);
        gbox(texHandle, 92, 128, 68, 0, -0.036f, 0.315f, 0.052f, 0.130f, 0.056f);
        sbox(0, -0.036f, 0.348f, 0.054f, 0.136f, 0.012f, DARKMETAL);
        tube(v3(0.022f, 0.032f, 0.050f + slide * 2), v3(0.062f, 0.002f, 0.060f + slide * 2), 0.006f, 0.011f, GUNMETAL, 8);
        pBipod(-0.380f, -0.040f);
        p.muzzleY = 0.026f; p.muzzleZ = -0.73f; p.foreZ = -0.23f; p.foreY = -0.058f;
        break;
    case W_G3SG1:
        gbox(texSteel, 255, 255, 255, 0, 0.006f, -0.040f, 0.046f, 0.066f, 0.340f);
        gbox(texPoly, 255, 255, 255, 0, -0.012f, -0.290f, 0.056f, 0.060f, 0.170f);
        tube(v3(0, 0.038f, -0.200f), v3(0, 0.038f, -0.420f), 0.0120f, 0.0120f, GUNMETAL, 10);
        pBarrel(0.006f, -0.370f, -0.620f, 0.0100f);
        pBarrel(0.006f, -0.600f, -0.650f, 0.0140f);
        pScope(0.084f, -0.030f, 0.250f, 0.027f);
        pGrip(texPoly, 255, 255, 255);
        pMag(-0.085f, 0.130f, 4, magDrop, 70, 74, 80);
        pStock(texPoly, 255, 255, 255, 0.125f, 0.240f);
        pBipod(-0.370f, -0.036f);
        p.muzzleY = 0.006f; p.muzzleZ = -0.66f; p.rearZ = 0.38f; p.foreZ = -0.28f;
        break;
    case W_SG550:
        gbox(texSteel, 255, 255, 255, 0, 0.000f, -0.030f, 0.050f, 0.070f, 0.310f);
        gbox(texHandle, 120, 140, 96, 0, -0.008f, -0.280f, 0.058f, 0.060f, 0.190f);
        for (i = 0; i < 4; i++) sbox(0, -0.008f, -0.350f + i * 0.045f, 0.061f, 0.018f, 0.016f, DARKMETAL);
        pBarrel(0.004f, -0.370f, -0.640f, 0.0105f);
        pBarrel(0.004f, -0.620f, -0.670f, 0.0150f);
        pScope(0.078f, -0.030f, 0.240f, 0.026f);
        pGrip(texHandle, 120, 140, 96);
        pCurvedMag(-0.090f, 4, magDrop, 190, 170, 120);
        pWireStock(0.125f, 0.240f);
        sbox(0, 0.020f, 0.250f, 0.034f, 0.022f, 0.110f, DARKMETAL);
        pBipod(-0.360f, -0.034f);
        p.muzzleZ = -0.68f; p.rearZ = 0.38f; p.foreZ = -0.27f;
        break;
    /* ------------------------------------------------ karabin maszynowy */
    case W_M249:
        gbox(texSteel, 255, 255, 255, 0, 0.002f, -0.030f, 0.062f, 0.078f, 0.320f);
        gbox(texSteel, 230, 230, 235, 0, 0.046f, -0.040f, 0.052f, 0.018f, 0.220f);
        gbox(texPoly, 255, 255, 255, 0, -0.014f, -0.260f, 0.064f, 0.052f, 0.140f);
        pBarrel(0.010f, -0.190f, -0.600f, 0.0135f);
        pBarrel(-0.016f, -0.300f, -0.440f, 0.0090f);
        pBarrel(0.010f, -0.580f, -0.630f, 0.0170f);
        tube(v3(0, 0.040f, -0.250f), v3(0, 0.092f, -0.230f), 0.006f, 0.006f, DARKMETAL, 6);
        tube(v3(0, 0.092f, -0.230f), v3(0, 0.092f, -0.120f), 0.010f, 0.010f, DARKMETAL, 6);
        pSights(-0.560f, 0.080f, 0.048f);
        if (magDrop < 0.5f) {                        /* skrzynka z tasma */
            gbox(texHandle, 96, 112, 70, -0.012f, -0.092f - magDrop, -0.085f, 0.082f, 0.095f, 0.115f);
            for (i = 0; i < 6; i++) sbox(-0.048f + i * 0.004f, -0.030f + i * 0.008f, -0.085f, 0.008f, 0.012f, 0.050f, rgb(200, 160, 60));
        }
        pGrip(texPoly, 255, 255, 255);
        pStock(texPoly, 255, 255, 255, 0.130f, 0.220f);
        pBipod(-0.430f, -0.030f);
        p.muzzleY = 0.010f; p.muzzleZ = -0.64f; p.foreZ = -0.26f; p.foreY = -0.052f;
        break;
    case W_HE: case W_FLASH: case W_SMOKE:
        grenadeModel(w);
        p.muzzleZ = -0.06f; p.rearZ = 0.06f;
        break;
    default:
        break;
    }
    return p;
}

#ifdef R2_BUILD
static GunPose b3Pose[W_COUNT]; static unsigned char b3PoseOk[W_COUNT];
#endif
/* rysuje bron i podaje, gdzie jest wylot lufy i lewa reka; slide: cofniecie zamka */
static GunPose drawGun(int w, float magDrop, float slide)
{
#ifdef R2_BUILD
    if (r2Hd && b3Has(w)) {
        GunPose p;
        if (!b3PoseOk[w]) { gunDry = 1; b3Pose[w] = drawGunOld(w, 0, 0); gunDry = 0; b3PoseOk[w] = 1; }
        p = b3Pose[w];
        if (w == W_M3) p.foreZ += slide * 2.2f;
        b3Draw(w, magDrop, slide);
        return p;
    }
#endif
    return drawGunOld(w, magDrop, slide);
}
