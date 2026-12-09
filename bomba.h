/* bomba.h - bomba i zestaw do rozbrajania: inne na kazdej mapie (pasuja do zawodu), okienko na kod.
 * Wymaga postacie.h (sbox, tube, ellipsoid) i mapy.h. */

#define BOMB_CODE "2137"

/* ksztalty zestawow do rozbrajania */
enum { KT_BUCKET, KT_BOTTLE, KT_MUG, KT_HAMMER, KT_CROWBAR, KT_SHEARS, KT_KNIFE, KT_BROOM, KT_SAW, KT_MAGNET,
       KT_TORCH, KT_DOG, KT_CAT, KT_CANDLE, KT_WRENCH, KT_SHREDDER, KT_SMOKER, KT_RACKET, KT_SWORD, KT_PIN, KT_PICK };

typedef struct {
    const wchar_t *bomb, *kit;
    int kitShape;
    unsigned char kc[3];        /* kolor zestawu */
} BombDef;

static const BombDef BOMBS[NMAPS] = {
 /* bomba                      zestaw do rozbrajania */
 { L"Relikwiarz",              L"Młotek jubilerski",     KT_HAMMER,   {212,175,55} },
 { L"Kadzielnica",             L"Wiadro wody",           KT_BUCKET,   {70,140,220} },
 { L"Skrzynia ze skarbem",     L"Łom",                   KT_CROWBAR,  {170,30,35} },
 { L"Szkatułka z klejnotami",  L"Wytrych",               KT_PICK,     {200,200,210} },
 { L"Pudełko pączków",         L"Głodny pies",           KT_DOG,      {160,112,66} },
 { L"Gaśnica",                 L"Klucz do zaworów",      KT_WRENCH,   {180,186,196} },
 { L"Skrzynka amunicyjna",     L"Wiadro wody",           KT_BUCKET,   {96,104,70} },
 { L"Skrzynka piwa",           L"Otwieracz do kapsli",   KT_PIN,      {224,170,40} },
 { L"Torba w kratę z bazaru",  L"Nóż sprężynowy",        KT_KNIFE,    {150,150,156} },
 { L"Czarna skrzynka",         L"Magnes neodymowy",      KT_MAGNET,   {205,40,40} },
 { L"Walizka lekarska",        L"Skalpel",               KT_KNIFE,    {215,220,228} },
 { L"Autoklaw",                L"Klucz nastawny",        KT_WRENCH,   {200,80,60} },
 { L"Defibrylator",            L"Butelka wody",          KT_BOTTLE,   {110,180,240} },
 { L"Szybkowar",               L"Wiadro z lodem",        KT_BUCKET,   {200,225,240} },
 { L"Wiązka dynamitu",         L"Nożyce do lontu",       KT_SHEARS,   {60,60,66} },
 { L"Skrzynka narzędziowa",    L"Łom",                   KT_CROWBAR,  {240,180,30} },
 { L"Akumulator",              L"Izolowane szczypce",    KT_SHEARS,   {230,190,20} },
 { L"Bańka z mlekiem",         L"Kot",                   KT_CAT,      {220,130,50} },
 { L"Paczka pocztowa",         L"Nożyk do paczek",       KT_KNIFE,    {240,190,30} },
 { L"Teczka z aktami",         L"Niszczarka",            KT_SHREDDER, {90,94,104} },
 { L"Wielka księga",           L"Świeca",                KT_CANDLE,   {235,228,200} },
 { L"Kapsuła z próbkami",      L"Przecinak laserowy",    KT_TORCH,    {60,200,120} },
 { L"Pajac w pudełku",         L"Szpilka",               KT_PIN,      {220,40,60} },
 { L"Wiadro sadzy",            L"Miotła",                KT_BROOM,    {180,150,90} },
 { L"Budka lęgowa",            L"Piła",                  KT_SAW,      {230,110,30} },
 { L"Laptop",                  L"Kubek kawy",            KT_MUG,      {240,240,236} },
 { L"Kowadło",                 L"Palnik acetylenowy",    KT_TORCH,    {200,60,40} },
 { L"Torebka",                 L"Nożyczki",              KT_SHEARS,   {200,60,140} },
 { L"Prezent",                 L"Rózga",                 KT_BROOM,    {110,74,40} },
 { L"Bochenek chleba",         L"Nóż do chleba",         KT_KNIFE,    {150,100,60} },
 { L"Ul",                      L"Podkurzacz",            KT_SMOKER,   {160,170,184} },
 { L"Wiadro farby",            L"Rozpuszczalnik",        KT_BOTTLE,   {230,190,40} },
 { L"Bęben taiko",             L"Bambusowy miecz",       KT_SWORD,    {200,170,100} },
 { L"Torba tenisowa",          L"Rakieta",               KT_RACKET,   {40,120,220} },
 { L"Ekspres do kawy",         L"Odkamieniacz",          KT_BOTTLE,   {110,200,120} },
 { L"Falownik",                L"Szczypce izolowane",    KT_SHEARS,   {244,176,36} },
 { L"Rożen z kebabem",         L"Nóż do kebaba",         KT_KNIFE,    {40,40,46} },
 { L"Boombox",                 L"Młotek",                KT_HAMMER,   {150,156,168} },
 { L"Hełm rycerski",           L"Otwieracz do konserw",  KT_SHEARS,   {200,40,40} },
 { L"Opona",                   L"Wielki gwóźdź",         KT_PIN,      {150,156,168} },
 { L"Zasilacz awaryjny UPS",   L"Klucz imbusowy",        KT_WRENCH,   {70,130,255} },
 { L"Liczydło",                L"Cyrkiel",               KT_PICK,     {236,228,200} },
 { L"Dyktafon",                L"Nożyczki redaktora",    KT_SHEARS,   {200,50,60} },
 { L"Kega z piwem",            L"Młotek do szpuntu",     KT_HAMMER,   {230,172,52} },
 { L"Plecak biegacza",         L"Agrafka",               KT_PIN,      {214,255,60} },
 { L"Plecak spadochronowy",    L"Nożyk do linek",        KT_KNIFE,    {220,60,40} },
 { L"Kremówka",                L"Widelczyk",             KT_PIN,      {252,244,200} },
 { L"Kasetka z pieczęcią",     L"Klucz do kasetki",      KT_PICK,     {222,184,60} }
};

/* ---------------------------------------------------------------- okienko z kodem */
/* segmenty cyfry: gora, prawy gorny, prawy dolny, dol, lewy dolny, lewy gorny, srodek */
static int segmentsOf(char c)
{
    static const int mask[10] = { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F };
    return c >= '0' && c <= '9' ? mask[c - '0'] : 0x40;      /* '-' = sama kreska */
}
static void segRect(int s, float *x, float *y, float *w, float *h)
{
    /* cyfra w prostokacie 1 x 2, y rosnie w dol */
    static const float r[7][4] = {
        {0.12f,0.00f,0.76f,0.16f}, {0.84f,0.08f,0.16f,0.88f}, {0.84f,1.04f,0.16f,0.88f}, {0.12f,1.84f,0.76f,0.16f},
        {0.00f,1.04f,0.16f,0.88f}, {0.00f,0.08f,0.16f,0.88f}, {0.12f,0.92f,0.76f,0.16f} };
    *x = r[s][0]; *y = r[s][1]; *w = r[s][2]; *h = r[s][3];
}

static void quad3(V3 a, V3 b, V3 c, V3 d)
{
    glVertex3f(a.x, a.y, a.z); glVertex3f(b.x, b.y, b.z); glVertex3f(c.x, c.y, c.z); glVertex3f(d.x, d.y, d.z);
}

/* panel z wyswietlaczem i klawiatura w plaszczyznie XY, przodem do +z; entered = ile cyfr wpisano */
static void drawKeypad(int entered, int led)
{
    int i, s;
    sbox(0, 0, -0.012f, 0.20f, 0.19f, 0.022f, rgb(34, 36, 42));
    sbox(0, 0.052f, 0.000f, 0.17f, 0.058f, 0.004f, rgb(18, 40, 26));
    glBegin(GL_QUADS);
    for (i = 0; i < 4; i++) {
        char ch = i < entered ? BOMB_CODE[i] : '-';
        float x0 = -0.070f + i * 0.037f, y0 = 0.073f, k = 0.021f;
        glColor3f(0.35f, 1.0f, 0.45f);
        for (s = 0; s < 7; s++) {
            float x, y, w, h;
            if (!(segmentsOf(ch) & (1 << s))) continue;
            segRect(s, &x, &y, &w, &h);
            quad3(v3(x0 + x * k, y0 - y * k, 0.0035f), v3(x0 + x * k, y0 - (y + h) * k, 0.0035f),
                  v3(x0 + (x + w) * k, y0 - (y + h) * k, 0.0035f), v3(x0 + (x + w) * k, y0 - y * k, 0.0035f));
        }
    }
    glEnd();
    for (i = 0; i < 12; i++)
        sbox(-0.045f + (i % 3) * 0.045f, 0.000f - (i / 3) * 0.024f, 0.002f, 0.034f, 0.018f, 0.010f, rgb(196, 200, 206));
    ellipsoid(0.083f, 0.082f, 0.004f, 0.009f, 0.009f, 0.007f, led ? rgb(255, 40, 30) : rgb(90, 20, 16));
}

/* ---------------------------------------------------------------- modele bomb (stoja na y = 0, ok. 0,5 m) */
#define BX(x, y, z, w, h, d, r, g, b) sbox(x, (y) + (h) / 2.0f, z, w, h, d, rgb(r, g, b))
#define CY(x, y, z, r0, r1, h, r, g, b) tube(v3(x, y, z), v3(x, (y) + (h), z), r0, r1, rgb(r, g, b), 14)
#define EL(x, y, z, rx, ry, rz, r, g, b) ellipsoid(x, y, z, rx, ry, rz, rgb(r, g, b))
#define ROD(x0, y0, z0, x1, y1, z1, rad, r, g, b) tube(v3(x0, y0, z0), v3(x1, y1, z1), rad, rad, rgb(r, g, b), 8)

static void bombBody(int id)
{
    int i;
    switch (id) {
    case 0:  /* relikwiarz */
        BX(0, 0, 0, 0.44f, 0.05f, 0.30f, 150, 110, 40); BX(0, 0.05f, 0, 0.36f, 0.24f, 0.22f, 222, 182, 60);
        for (i = -1; i <= 1; i += 2) { CY(i * 0.18f, 0.05f, 0.11f, 0.016f, 0.016f, 0.28f, 240, 205, 90); EL(i * 0.09f, 0.19f, 0.112f, 0.03f, 0.04f, 0.012f, 180, 30, 50); }
        BX(0, 0.29f, 0, 0.30f, 0.06f, 0.18f, 240, 205, 90); BX(0, 0.35f, 0, 0.03f, 0.14f, 0.03f, 240, 205, 90); BX(0, 0.42f, 0, 0.10f, 0.03f, 0.03f, 240, 205, 90);
        break;
    case 1:  /* kadzielnica */
        CY(0, 0, 0, 0.12f, 0.07f, 0.07f, 200, 170, 80); EL(0, 0.18f, 0, 0.17f, 0.12f, 0.17f, 222, 190, 90);
        CY(0, 0.26f, 0, 0.12f, 0.02f, 0.14f, 200, 170, 80);
        for (i = 0; i < 3; i++) { float a = i * 2.1f; ROD(sinf(a) * 0.16f, 0.2f, cosf(a) * 0.16f, 0, 0.52f, 0, 0.006f, 180, 180, 190); }
        for (i = 0; i < 4; i++) EL(sinf(i * 2.3f) * 0.04f, 0.46f + i * 0.07f, 0, 0.03f + i * 0.008f, 0.025f, 0.03f, 190, 190, 196);
        break;
    case 2:  /* skrzynia ze skarbem */
        BX(0, 0, 0, 0.50f, 0.22f, 0.30f, 120, 78, 40); ROD(-0.25f, 0.22f, 0, 0.25f, 0.22f, 0, 0.14f, 104, 66, 34);
        for (i = -1; i <= 1; i++) BX(i * 0.17f, 0, 0, 0.035f, 0.30f, 0.32f, 190, 160, 70);
        for (i = 0; i < 7; i++) EL(-0.27f + i * 0.09f, 0.02f, 0.18f + (i & 1) * 0.03f, 0.025f, 0.012f, 0.025f, 240, 200, 60);
        break;
    case 3:  /* szkatulka */
        BX(0, 0.03f, 0, 0.38f, 0.17f, 0.26f, 120, 30, 60); BX(0, 0.20f, 0, 0.40f, 0.04f, 0.28f, 220, 185, 80);
        for (i = 0; i < 4; i++) EL(i < 2 ? -0.17f : 0.17f, 0.02f, i & 1 ? -0.11f : 0.11f, 0.025f, 0.03f, 0.025f, 220, 185, 80);
        for (i = 0; i < 6; i++) EL(-0.12f + i * 0.048f, 0.26f + (i & 1) * 0.015f, 0, 0.028f, 0.032f, 0.028f, i % 3 == 0 ? 220 : 60, i % 3 == 1 ? 200 : 60, i % 3 == 2 ? 220 : 80);
        break;
    case 4:  /* paczki */
        BX(0, 0, 0, 0.48f, 0.08f, 0.36f, 240, 150, 180); BX(0, 0.08f, -0.19f, 0.48f, 0.30f, 0.015f, 244, 170, 196);
        for (i = 0; i < 6; i++) {
            float x = -0.14f + (i % 3) * 0.14f, z = i < 3 ? -0.08f : 0.08f;
            EL(x, 0.10f, z, 0.062f, 0.032f, 0.062f, 214, 150, 80); EL(x, 0.122f, z, 0.050f, 0.016f, 0.050f, i & 1 ? 240 : 90, i & 1 ? 90 : 50, i & 1 ? 140 : 30);
            EL(x, 0.135f, z, 0.016f, 0.008f, 0.016f, 120, 80, 50);
        }
        break;
    case 5:  /* gasnica */
        CY(0, 0, 0, 0.12f, 0.12f, 0.40f, 200, 30, 26); EL(0, 0.40f, 0, 0.12f, 0.06f, 0.12f, 200, 30, 26); CY(0, 0.43f, 0, 0.035f, 0.035f, 0.07f, 40, 40, 44);
        BX(0.05f, 0.49f, 0, 0.14f, 0.025f, 0.04f, 40, 40, 44); ROD(-0.03f, 0.47f, 0, -0.14f, 0.40f, 0.08f, 0.016f, 24, 24, 26); ROD(-0.14f, 0.40f, 0.08f, -0.13f, 0.16f, 0.12f, 0.016f, 24, 24, 26);
        BX(0, 0.18f, 0.118f, 0.12f, 0.13f, 0.01f, 240, 236, 220);
        break;
    case 6:  /* skrzynka amunicyjna */
        BX(0, 0, 0, 0.50f, 0.26f, 0.26f, 84, 96, 52); BX(0, 0.26f, 0, 0.52f, 0.04f, 0.28f, 68, 78, 42);
        ROD(-0.12f, 0.33f, 0, 0.12f, 0.33f, 0, 0.012f, 40, 44, 30); BX(0, 0.10f, 0.132f, 0.30f, 0.04f, 0.005f, 230, 200, 60);
        for (i = 0; i < 4; i++) { CY(-0.16f + i * 0.05f, 0.30f, 0.07f, 0.016f, 0.016f, 0.07f, 200, 160, 70); EL(-0.16f + i * 0.05f, 0.37f, 0.07f, 0.014f, 0.03f, 0.014f, 170, 110, 60); }
        break;
    case 7:  /* skrzynka piwa */
        BX(0, 0, 0, 0.42f, 0.05f, 0.30f, 224, 170, 40);
        BX(-0.20f, 0.05f, 0, 0.02f, 0.22f, 0.30f, 224, 170, 40); BX(0.20f, 0.05f, 0, 0.02f, 0.22f, 0.30f, 224, 170, 40);
        BX(0, 0.05f, -0.14f, 0.42f, 0.22f, 0.02f, 214, 160, 36); BX(0, 0.05f, 0.14f, 0.42f, 0.22f, 0.02f, 214, 160, 36);
        for (i = 0; i < 8; i++) {
            float x = -0.14f + (i % 4) * 0.093f, z = i < 4 ? -0.065f : 0.065f;
            CY(x, 0.05f, z, 0.032f, 0.030f, 0.24f, 70, 120, 50); CY(x, 0.29f, z, 0.014f, 0.012f, 0.07f, 70, 120, 50); EL(x, 0.37f, z, 0.017f, 0.007f, 0.017f, 222, 184, 60);
        }
        break;
    case 8:  /* torba w krate z bazaru (Rynek w Brudnowie) */
        BX(0, 0, 0, 0.46f, 0.30f, 0.24f, 196, 196, 200);
        for (i = 0; i < 4; i++) { BX(-0.17f + i * 0.115f, 0.002f, 0, 0.045f, 0.298f, 0.244f, 40, 70, 160); BX(0, 0.03f + i * 0.075f, 0, 0.464f, 0.03f, 0.244f, 190, 40, 40); }
        BX(0, 0.30f, 0, 0.44f, 0.012f, 0.012f, 30, 30, 34);                          /* zamek blyskawiczny */
        for (i = -1; i <= 1; i += 2) { ROD(-0.10f, 0.30f, i * 0.10f, -0.06f, 0.40f, i * 0.10f, 0.012f, 40, 70, 160); ROD(-0.06f, 0.40f, i * 0.10f, 0.06f, 0.40f, i * 0.10f, 0.012f, 40, 70, 160); ROD(0.06f, 0.40f, i * 0.10f, 0.10f, 0.30f, i * 0.10f, 0.012f, 40, 70, 160); }
        break;
    case 9:  /* czarna skrzynka (naprawde pomaranczowa) */
        BX(0, 0, 0, 0.46f, 0.22f, 0.24f, 240, 110, 20); CY(0.17f, 0.22f, 0, 0.055f, 0.055f, 0.12f, 240, 110, 20);
        for (i = -1; i <= 1; i += 2) BX(i * 0.11f, 0.005f, 0, 0.03f, 0.225f, 0.245f, 240, 240, 236);
        BX(-0.05f, 0.22f, 0, 0.18f, 0.03f, 0.16f, 40, 40, 44);
        break;
    case 10: /* walizka lekarska */
        BX(0, 0, 0, 0.46f, 0.28f, 0.18f, 60, 36, 24); BX(0, 0.28f, 0, 0.40f, 0.05f, 0.10f, 80, 50, 32);
        ROD(-0.09f, 0.33f, 0, -0.06f, 0.40f, 0, 0.014f, 30, 20, 16); ROD(-0.06f, 0.40f, 0, 0.06f, 0.40f, 0, 0.014f, 30, 20, 16); ROD(0.06f, 0.40f, 0, 0.09f, 0.33f, 0, 0.014f, 30, 20, 16);
        BX(-0.14f, 0.08f, 0.092f, 0.10f, 0.10f, 0.006f, 240, 240, 236); BX(-0.14f, 0.115f, 0.096f, 0.07f, 0.025f, 0.004f, 200, 30, 30); BX(-0.14f, 0.095f, 0.096f, 0.025f, 0.07f, 0.004f, 200, 30, 30);
        break;
    case 11: /* autoklaw */
        BX(0, 0, 0, 0.44f, 0.06f, 0.30f, 150, 158, 170); ROD(-0.20f, 0.20f, 0, 0.20f, 0.20f, 0, 0.15f, 214, 220, 228);
        ROD(0.20f, 0.20f, 0, 0.235f, 0.20f, 0, 0.12f, 90, 96, 110); BX(-0.10f, 0.34f, 0, 0.10f, 0.05f, 0.08f, 60, 66, 80); EL(0.08f, 0.37f, 0, 0.04f, 0.04f, 0.02f, 240, 240, 236);
        break;
    case 12: /* defibrylator */
        BX(0, 0, 0, 0.44f, 0.26f, 0.22f, 240, 190, 20); BX(0, 0.26f, 0, 0.40f, 0.03f, 0.18f, 60, 60, 66);
        BX(-0.10f, 0.29f, 0, 0.12f, 0.06f, 0.14f, 200, 40, 30); BX(0.10f, 0.29f, 0, 0.12f, 0.06f, 0.14f, 200, 40, 30);
        ROD(-0.22f, 0.10f, 0.08f, -0.28f, 0.03f, 0.14f, 0.012f, 24, 24, 26); BX(0.12f, 0.08f, 0.112f, 0.11f, 0.11f, 0.006f, 30, 90, 60);
        break;
    case 13: /* szybkowar */
        CY(0, 0, 0, 0.17f, 0.18f, 0.24f, 190, 196, 206); CY(0, 0.24f, 0, 0.19f, 0.19f, 0.03f, 150, 156, 168); EL(0, 0.27f, 0, 0.17f, 0.05f, 0.17f, 190, 196, 206);
        CY(0, 0.30f, 0, 0.03f, 0.025f, 0.07f, 40, 40, 44); BX(-0.25f, 0.24f, 0, 0.14f, 0.035f, 0.05f, 30, 30, 34); BX(0.25f, 0.24f, 0, 0.14f, 0.035f, 0.05f, 30, 30, 34);
        for (i = 0; i < 4; i++) EL(sinf(i * 1.9f) * 0.05f, 0.42f + i * 0.07f, 0, 0.03f + i * 0.01f, 0.03f, 0.03f, 236, 240, 244);
        break;
    case 14: /* dynamit */
        for (i = 0; i < 6; i++) {
            float x = i < 3 ? -0.09f + i * 0.09f : i < 5 ? -0.045f + (i - 3) * 0.09f : 0.0f, y = i < 3 ? 0.045f : i < 5 ? 0.12f : 0.195f;
            ROD(x, y, -0.18f, x, y, 0.14f, 0.043f, 200, 36, 30); ROD(x, y, 0.14f, x, y, 0.15f, 0.025f, 230, 200, 160);
        }
        BX(0, 0.0f, -0.08f, 0.28f, 0.17f, 0.04f, 40, 36, 30); BX(0, 0.0f, 0.06f, 0.28f, 0.17f, 0.04f, 40, 36, 30);
        ROD(0, 0.20f, -0.18f, 0.08f, 0.34f, -0.22f, 0.007f, 220, 210, 180); EL(0.08f, 0.35f, -0.22f, 0.025f, 0.025f, 0.025f, 255, 190, 40);
        break;
    case 15: /* skrzynka narzedziowa */
        BX(0, 0, 0, 0.50f, 0.20f, 0.24f, 196, 40, 34); BX(0, 0.20f, 0, 0.52f, 0.07f, 0.26f, 170, 30, 28);
        ROD(-0.12f, 0.27f, 0, -0.12f, 0.35f, 0, 0.012f, 40, 40, 44); ROD(-0.12f, 0.35f, 0, 0.12f, 0.35f, 0, 0.014f, 40, 40, 44); ROD(0.12f, 0.35f, 0, 0.12f, 0.27f, 0, 0.012f, 40, 40, 44);
        BX(-0.14f, 0.16f, 0.125f, 0.05f, 0.08f, 0.01f, 200, 204, 212); BX(0.14f, 0.16f, 0.125f, 0.05f, 0.08f, 0.01f, 200, 204, 212);
        break;
    case 16: /* akumulator */
        BX(0, 0, 0, 0.46f, 0.28f, 0.22f, 30, 32, 40); BX(0, 0.28f, 0, 0.46f, 0.03f, 0.22f, 60, 64, 76); BX(0, 0.08f, 0.112f, 0.40f, 0.10f, 0.005f, 240, 190, 30);
        CY(-0.15f, 0.31f, 0, 0.028f, 0.028f, 0.06f, 200, 40, 30); CY(0.15f, 0.31f, 0, 0.028f, 0.028f, 0.06f, 40, 70, 190);
        ROD(-0.15f, 0.36f, 0, -0.04f, 0.46f, 0.06f, 0.012f, 200, 40, 30); ROD(0.15f, 0.36f, 0, 0.04f, 0.46f, 0.06f, 0.012f, 30, 30, 34);
        break;
    case 17: /* banka mleka */
        CY(0, 0, 0, 0.15f, 0.15f, 0.28f, 190, 196, 204); CY(0, 0.28f, 0, 0.15f, 0.08f, 0.08f, 180, 186, 196); CY(0, 0.36f, 0, 0.08f, 0.08f, 0.07f, 190, 196, 204); CY(0, 0.43f, 0, 0.10f, 0.09f, 0.035f, 150, 156, 168);
        ROD(-0.15f, 0.24f, 0, -0.17f, 0.36f, 0, 0.012f, 120, 126, 140); ROD(0.15f, 0.24f, 0, 0.17f, 0.36f, 0, 0.012f, 120, 126, 140);
        break;
    case 18: /* paczka */
        BX(0, 0, 0, 0.46f, 0.28f, 0.34f, 180, 134, 82); BX(0, 0.281f, 0, 0.06f, 0.004f, 0.342f, 220, 200, 150); BX(0, 0, 0.171f, 0.06f, 0.28f, 0.004f, 220, 200, 150);
        BX(-0.13f, 0.14f, 0.173f, 0.14f, 0.09f, 0.002f, 240, 240, 236); BX(0.15f, 0.20f, 0.173f, 0.07f, 0.05f, 0.002f, 200, 40, 30);
        break;
    case 19: /* teczka z aktami */
        BX(0, 0, 0, 0.50f, 0.30f, 0.12f, 40, 26, 22); BX(0, 0.30f, 0, 0.18f, 0.05f, 0.04f, 30, 20, 16);
        for (i = 0; i < 4; i++) BX(-0.15f + i * 0.09f, 0.30f, (i & 1) * 0.02f - 0.01f, 0.08f, 0.05f + (i % 3) * 0.02f, 0.006f, 240, 236, 220);
        BX(-0.14f, 0.20f, 0.062f, 0.05f, 0.06f, 0.006f, 210, 176, 70); BX(0.14f, 0.20f, 0.062f, 0.05f, 0.06f, 0.006f, 210, 176, 70);
        break;
    case 20: /* wielka ksiega */
        BX(0, 0, 0, 0.44f, 0.03f, 0.34f, 110, 34, 30); BX(0.01f, 0.03f, 0, 0.40f, 0.10f, 0.31f, 236, 226, 196); BX(0, 0.13f, 0, 0.44f, 0.03f, 0.34f, 130, 40, 34);
        BX(-0.21f, 0, 0, 0.04f, 0.16f, 0.34f, 100, 30, 28); BX(0.02f, 0.161f, 0, 0.04f, 0.005f, 0.18f, 220, 185, 80); BX(0.02f, 0.161f, -0.03f, 0.11f, 0.005f, 0.04f, 220, 185, 80);
        break;
    case 21: /* kapsula z probkami */
        BX(0, 0, 0, 0.36f, 0.06f, 0.26f, 120, 126, 140); CY(0, 0.06f, 0, 0.12f, 0.12f, 0.08f, 214, 220, 228); CY(0, 0.14f, 0, 0.09f, 0.09f, 0.20f, 90, 230, 160);
        CY(0, 0.34f, 0, 0.12f, 0.12f, 0.07f, 214, 220, 228); EL(0, 0.41f, 0, 0.12f, 0.05f, 0.12f, 200, 206, 216);
        for (i = 0; i < 4; i++) { float a = i * PI / 2; ROD(sinf(a) * 0.11f, 0.10f, cosf(a) * 0.11f, sinf(a) * 0.11f, 0.36f, cosf(a) * 0.11f, 0.01f, 150, 156, 170); }
        break;
    case 22: /* pajac w pudelku */
        BX(0, 0, 0, 0.30f, 0.24f, 0.30f, 40, 90, 200); BX(0, 0.08f, 0.152f, 0.10f, 0.10f, 0.004f, 240, 210, 40); BX(-0.22f, 0.22f, 0, 0.13f, 0.02f, 0.30f, 220, 40, 60);
        for (i = 0; i < 5; i++) CY(0, 0.24f + i * 0.03f, 0, 0.06f, 0.06f, 0.012f, 190, 194, 204);
        EL(0, 0.46f, 0, 0.08f, 0.08f, 0.08f, 244, 240, 236); EL(0, 0.455f, 0.08f, 0.022f, 0.022f, 0.022f, 220, 30, 40);
        EL(-0.07f, 0.50f, 0, 0.04f, 0.04f, 0.04f, 230, 80, 30); EL(0.07f, 0.50f, 0, 0.04f, 0.04f, 0.04f, 230, 80, 30); CY(0, 0.52f, 0, 0.05f, 0.004f, 0.12f, 60, 170, 90);
        break;
    case 23: /* wiadro sadzy */
        CY(0, 0, 0, 0.13f, 0.17f, 0.30f, 110, 114, 124); CY(0, 0.29f, 0, 0.175f, 0.175f, 0.025f, 80, 84, 94);
        EL(0, 0.31f, 0, 0.15f, 0.07f, 0.15f, 24, 22, 22);
        ROD(-0.17f, 0.30f, 0, -0.08f, 0.46f, 0, 0.007f, 60, 62, 70); ROD(-0.08f, 0.46f, 0, 0.08f, 0.46f, 0, 0.007f, 60, 62, 70); ROD(0.08f, 0.46f, 0, 0.17f, 0.30f, 0, 0.007f, 60, 62, 70);
        break;
    case 24: /* budka legowa */
        BX(0, 0, 0, 0.26f, 0.34f, 0.24f, 150, 106, 62); EL(0, 0.22f, 0.121f, 0.045f, 0.045f, 0.006f, 30, 20, 14); ROD(0, 0.13f, 0.12f, 0, 0.13f, 0.19f, 0.012f, 100, 70, 40);
        ROD(-0.18f, 0.33f, 0, 0.0f, 0.47f, 0, 0.0f, 100, 64, 36);
        for (i = 0; i < 6; i++) { BX(-0.14f + i * 0.026f, 0.335f + i * 0.021f, 0, 0.06f, 0.03f, 0.28f, 100, 64, 36); BX(0.14f - i * 0.026f, 0.335f + i * 0.021f, 0, 0.06f, 0.03f, 0.28f, 100, 64, 36); }
        break;
    case 25: /* laptop */
        BX(0, 0, 0.05f, 0.48f, 0.03f, 0.32f, 60, 64, 74); for (i = 0; i < 24; i++) BX(-0.17f + (i % 8) * 0.048f, 0.03f, -0.02f + (i / 8) * 0.05f, 0.038f, 0.006f, 0.038f, 30, 32, 38);
        BX(0, 0.02f, -0.12f, 0.48f, 0.32f, 0.02f, 60, 64, 74); BX(0, 0.04f, -0.108f, 0.44f, 0.28f, 0.004f, 12, 26, 20);
        for (i = 0; i < 6; i++) BX(-0.12f + (i % 3) * 0.04f, 0.27f - i * 0.036f, -0.104f, 0.16f - (i % 3) * 0.03f, 0.012f, 0.002f, 60, 220, 120);
        break;
    case 26: /* kowadlo */
        BX(0, 0, 0, 0.30f, 0.07f, 0.22f, 52, 54, 62); BX(0, 0.07f, 0, 0.16f, 0.14f, 0.12f, 62, 64, 74); BX(0.02f, 0.21f, 0, 0.40f, 0.11f, 0.18f, 74, 78, 90);
        tube(v3(-0.18f, 0.28f, 0), v3(-0.34f, 0.30f, 0), 0.055f, 0.008f, rgb(74, 78, 90), 10); BX(0.02f, 0.32f, 0, 0.40f, 0.012f, 0.18f, 150, 156, 168);
        break;
    case 27: /* torebka */
        BX(0, 0, 0, 0.40f, 0.22f, 0.16f, 206, 30, 90); BX(0, 0.20f, 0, 0.36f, 0.05f, 0.12f, 180, 24, 76); EL(0, 0.19f, 0.085f, 0.03f, 0.03f, 0.012f, 240, 205, 90);
        ROD(-0.12f, 0.25f, 0, -0.07f, 0.40f, 0, 0.012f, 240, 205, 90); ROD(-0.07f, 0.40f, 0, 0.07f, 0.40f, 0, 0.012f, 240, 205, 90); ROD(0.07f, 0.40f, 0, 0.12f, 0.25f, 0, 0.012f, 240, 205, 90);
        break;
    case 28: /* prezent */
        BX(0, 0, 0, 0.36f, 0.30f, 0.36f, 40, 130, 70); BX(0, 0, 0, 0.07f, 0.302f, 0.366f, 220, 40, 40); BX(0, 0, 0, 0.366f, 0.302f, 0.07f, 220, 40, 40);
        for (i = 0; i < 4; i++) { float a = i * PI / 2 + 0.78f; EL(sinf(a) * 0.07f, 0.34f, cosf(a) * 0.07f, 0.065f, 0.032f, 0.065f, 236, 60, 50); }
        EL(0, 0.34f, 0, 0.035f, 0.035f, 0.035f, 220, 40, 40);
        break;
    case 29: /* bochenek chleba */
        BX(0, 0, 0, 0.52f, 0.03f, 0.30f, 160, 120, 80); EL(0, 0.12f, 0, 0.23f, 0.12f, 0.13f, 196, 128, 56);
        for (i = -1; i <= 1; i++) ROD(i * 0.11f - 0.04f, 0.235f, -0.05f, i * 0.11f + 0.04f, 0.235f, 0.05f, 0.012f, 238, 200, 130);
        break;
    case 30: /* ul */
        for (i = 0; i < 5; i++) EL(0, 0.06f + i * 0.085f, 0, 0.20f - (i > 2 ? (i - 2) * 0.045f : 0), 0.058f, 0.20f - (i > 2 ? (i - 2) * 0.045f : 0), i & 1 ? 216 : 196, i & 1 ? 168 : 146, 66);
        EL(0, 0.09f, 0.19f, 0.045f, 0.035f, 0.02f, 40, 28, 14);
        for (i = 0; i < 5; i++) { float a = i * 1.4f; EL(sinf(a) * 0.27f, 0.20f + i * 0.07f, cosf(a) * 0.22f, 0.022f, 0.016f, 0.016f, i & 1 ? 250 : 40, i & 1 ? 200 : 34, 20); }
        break;
    case 31: /* wiadro farby */
        CY(0, 0, 0, 0.16f, 0.17f, 0.30f, 214, 218, 224); CY(0, 0.29f, 0, 0.175f, 0.175f, 0.02f, 150, 156, 168); CY(0, 0.30f, 0, 0.155f, 0.155f, 0.012f, 40, 120, 220);
        for (i = 0; i < 5; i++) { float a = i * 1.3f - 0.6f; BX(sinf(a) * 0.170f, 0.20f - (i % 3) * 0.04f, cosf(a) * 0.170f, 0.025f, 0.10f + (i % 3) * 0.04f, 0.012f, 40, 120, 220); }
        ROD(-0.06f, 0.30f, -0.04f, 0.12f, 0.48f, 0.02f, 0.012f, 170, 120, 70);
        break;
    case 32: /* beben taiko */
        BX(-0.13f, 0, 0, 0.05f, 0.14f, 0.22f, 90, 56, 30); BX(0.13f, 0, 0, 0.05f, 0.14f, 0.22f, 90, 56, 30);
        ROD(-0.20f, 0.26f, 0, 0.20f, 0.26f, 0, 0.16f, 160, 40, 30); ROD(-0.215f, 0.26f, 0, -0.20f, 0.26f, 0, 0.17f, 232, 214, 176); ROD(0.20f, 0.26f, 0, 0.215f, 0.26f, 0, 0.17f, 232, 214, 176);
        for (i = 0; i < 8; i++) EL(i < 4 ? -0.17f : 0.17f, 0.26f + sinf(i * PI / 2) * 0.155f, cosf(i * PI / 2) * 0.155f, 0.018f, 0.018f, 0.018f, 40, 34, 30);
        break;
    case 33: /* torba tenisowa */
        ROD(-0.24f, 0.13f, 0, 0.24f, 0.13f, 0, 0.13f, 30, 110, 200); ROD(-0.10f, 0.13f, 0, -0.03f, 0.13f, 0, 0.132f, 240, 240, 236);
        ROD(-0.10f, 0.26f, 0, -0.05f, 0.34f, 0, 0.012f, 30, 30, 34); ROD(-0.05f, 0.34f, 0, 0.06f, 0.34f, 0, 0.012f, 30, 30, 34); ROD(0.06f, 0.34f, 0, 0.11f, 0.26f, 0, 0.012f, 30, 30, 34);
        EL(0.20f, 0.04f, 0.17f, 0.042f, 0.042f, 0.042f, 210, 232, 60); EL(0.11f, 0.04f, 0.20f, 0.042f, 0.042f, 0.042f, 210, 232, 60);
        break;
    case 34: /* ekspres do kawy */
        BX(0, 0, 0, 0.36f, 0.05f, 0.28f, 40, 40, 46); BX(0, 0.05f, -0.08f, 0.34f, 0.30f, 0.10f, 190, 194, 204); BX(0, 0.35f, -0.02f, 0.36f, 0.12f, 0.24f, 40, 40, 46);
        CY(0, 0.30f, 0.05f, 0.025f, 0.020f, 0.05f, 190, 194, 204); CY(0, 0.05f, 0.05f, 0.055f, 0.065f, 0.10f, 240, 240, 236); CY(0, 0.14f, 0.05f, 0.055f, 0.055f, 0.012f, 86, 50, 28);
        for (i = -1; i <= 1; i++) EL(i * 0.08f, 0.41f, 0.101f, 0.022f, 0.022f, 0.012f, i ? 200 : 220, i ? 204 : 50, i ? 210 : 40);
        break;
    case 35: /* falownik: obudowa z wyswietlaczem, diodami, radiatorem i przewodami */
        BX(0, 0, 0, 0.44f, 0.34f, 0.18f, 226, 230, 236); BX(0, 0.34f, 0, 0.44f, 0.05f, 0.18f, 244, 176, 36);
        BX(0, 0.19f, 0.092f, 0.22f, 0.10f, 0.006f, 24, 34, 50); BX(-0.02f, 0.23f, 0.096f, 0.12f, 0.016f, 0.002f, 110, 230, 255);
        BX(-0.045f, 0.205f, 0.096f, 0.07f, 0.012f, 0.002f, 110, 230, 255);
        for (i = -1; i <= 1; i++) EL(i * 0.05f, 0.13f, 0.092f, 0.015f, 0.015f, 0.008f, i < 0 ? 60 : i ? 220 : 240, i < 0 ? 220 : i ? 50 : 190, i < 0 ? 90 : 40);
        for (i = 0; i < 6; i++) BX(-0.25f, 0.04f + i * 0.05f, 0, 0.06f, 0.022f, 0.16f, 120, 124, 134);
        CY(-0.10f, -0.05f, 0.04f, 0.022f, 0.022f, 0.05f, 40, 40, 46); CY(0.10f, -0.05f, 0.04f, 0.022f, 0.022f, 0.05f, 200, 40, 36);
        ROD(-0.10f, -0.05f, 0.04f, -0.24f, 0.0f, 0.12f, 0.012f, 30, 30, 34); ROD(0.10f, -0.05f, 0.04f, 0.24f, 0.0f, 0.12f, 0.012f, 200, 40, 36);
        break;
    case 36: /* rozen z kebabem */
        BX(0, 0, 0, 0.40f, 0.05f, 0.30f, 150, 156, 168); ROD(0, 0.05f, -0.02f, 0, 0.56f, -0.02f, 0.012f, 200, 204, 214);
        CY(0, 0.09f, -0.02f, 0.09f, 0.15f, 0.24f, 150, 84, 40); CY(0, 0.33f, -0.02f, 0.15f, 0.10f, 0.13f, 168, 96, 46);
        for (i = 0; i < 10; i++) { float a = i * 1.9f; EL(sinf(a) * 0.125f, 0.15f + i * 0.028f, -0.02f + cosf(a) * 0.125f, 0.035f, 0.018f, 0.035f, i & 1 ? 120 : 190, i & 1 ? 62 : 112, 30); }
        EL(0, 0.50f, -0.02f, 0.05f, 0.04f, 0.05f, 214, 44, 34);
        break;
    case 37: /* boombox */
        BX(0, 0, 0, 0.56f, 0.28f, 0.16f, 52, 54, 62);
        for (i = -1; i <= 1; i += 2) { EL(i * 0.17f, 0.14f, 0.080f, 0.095f, 0.095f, 0.016f, 190, 194, 204); EL(i * 0.17f, 0.14f, 0.092f, 0.060f, 0.060f, 0.014f, 24, 24, 28); }
        BX(0, 0.17f, 0.082f, 0.10f, 0.07f, 0.006f, 120, 200, 140); BX(0, 0.07f, 0.082f, 0.10f, 0.05f, 0.006f, 230, 90, 40);
        ROD(-0.22f, 0.28f, 0, -0.18f, 0.36f, 0, 0.014f, 200, 204, 214); ROD(-0.18f, 0.36f, 0, 0.18f, 0.36f, 0, 0.014f, 200, 204, 214); ROD(0.18f, 0.36f, 0, 0.22f, 0.28f, 0, 0.014f, 200, 204, 214);
        break;
    case 38: /* helm rycerski */
        CY(0, 0, 0, 0.235f, 0.20f, 0.05f, 130, 136, 150); CY(0, 0.04f, 0, 0.20f, 0.20f, 0.20f, 168, 176, 190); EL(0, 0.24f, 0, 0.20f, 0.13f, 0.20f, 182, 190, 204);
        BX(0, 0.19f, 0.185f, 0.30f, 0.030f, 0.035f, 16, 16, 20); BX(0, 0.05f, 0.195f, 0.030f, 0.14f, 0.025f, 212, 175, 55);
        for (i = -3; i <= 3; i += 2) BX(i * 0.032f, 0.09f, 0.196f, 0.016f, 0.07f, 0.012f, 30, 30, 36);
        for (i = 0; i < 6; i++) EL(0, 0.39f + i * 0.014f - (i * i) * 0.005f, 0.06f - i * 0.055f, 0.030f, 0.055f, 0.050f, 196, 34, 40);
        break;
    case 39: /* opona */
        for (i = 0; i < 18; i++) { float a = i * 2 * PI / 18; EL(sinf(a) * 0.19f, 0.26f + cosf(a) * 0.19f, 0, 0.068f, 0.068f, 0.075f, 30, 30, 34); }
        EL(0, 0.26f, 0, 0.135f, 0.135f, 0.040f, 170, 176, 188); EL(0, 0.26f, 0.04f, 0.045f, 0.045f, 0.020f, 90, 94, 104);
        break;
    case 40: /* zasilacz awaryjny UPS */
        BX(0, 0, 0, 0.40f, 0.26f, 0.30f, 40, 44, 54); BX(0, 0.26f, 0, 0.36f, 0.02f, 0.26f, 56, 60, 72);
        BX(0.03f, 0.17f, 0.152f, 0.14f, 0.05f, 0.006f, 90, 190, 120);
        for (i = 0; i < 4; i++) EL(-0.14f, 0.06f + i * 0.045f, 0.154f, 0.012f, 0.012f, 0.006f, i < 2 ? 60 : 230, i < 2 ? 220 : 180, i < 2 ? 90 : 40);
        for (i = 0; i < 3; i++) BX(-0.02f + i * 0.07f, 0.04f, 0.152f, 0.05f, 0.05f, 0.008f, 20, 20, 24);
        ROD(0.20f, 0.10f, 0.0f, 0.32f, 0.02f, 0.10f, 0.012f, 30, 30, 34);
        break;
    case 41: /* liczydlo */
        BX(0, 0, 0, 0.44f, 0.04f, 0.30f, 120, 86, 54);
        BX(-0.20f, 0.04f, 0, 0.03f, 0.34f, 0.06f, 130, 92, 58); BX(0.20f, 0.04f, 0, 0.03f, 0.34f, 0.06f, 130, 92, 58);
        BX(0, 0.04f, 0, 0.43f, 0.03f, 0.06f, 130, 92, 58); BX(0, 0.35f, 0, 0.43f, 0.03f, 0.06f, 130, 92, 58);
        for (i = 0; i < 6; i++) {
            int j;
            float y = 0.09f + i * 0.047f;
            ROD(-0.19f, y, 0, 0.19f, y, 0, 0.006f, 70, 70, 76);
            for (j = 0; j < 7; j++) EL(-0.16f + j * 0.052f + (j > i ? 0.03f : 0), y, 0, 0.020f, 0.021f, 0.022f, i & 1 ? 210 : 150, i & 1 ? 60 : 40, i & 1 ? 40 : 50);
        }
        break;
    case 42: /* dyktafon */
        BX(0, 0, 0, 0.44f, 0.14f, 0.30f, 44, 46, 54); BX(0, 0.14f, -0.02f, 0.36f, 0.02f, 0.22f, 70, 74, 86);
        CY(-0.10f, 0.16f, -0.02f, 0.075f, 0.075f, 0.02f, 200, 204, 214); CY(0.10f, 0.16f, -0.02f, 0.075f, 0.075f, 0.02f, 200, 204, 214);
        CY(-0.10f, 0.18f, -0.02f, 0.025f, 0.025f, 0.01f, 30, 30, 34); CY(0.10f, 0.18f, -0.02f, 0.025f, 0.025f, 0.01f, 30, 30, 34);
        EL(0.15f, 0.08f, 0.152f, 0.025f, 0.025f, 0.01f, 220, 40, 50); BX(-0.16f, 0.05f, 0.152f, 0.14f, 0.06f, 0.006f, 20, 20, 24);
        ROD(-0.20f, 0.14f, 0.0f, -0.20f, 0.30f, 0.0f, 0.012f, 120, 124, 134); EL(-0.20f, 0.31f, 0, 0.035f, 0.045f, 0.035f, 30, 30, 34);
        break;
    case 43: /* kega z piwem */
        CY(0, 0, 0, 0.19f, 0.19f, 0.32f, 190, 196, 206);
        for (i = 0; i < 3; i++) CY(0, 0.04f + i * 0.12f, 0, 0.196f, 0.196f, 0.025f, 120, 126, 138);
        CY(0, 0.32f, 0, 0.15f, 0.15f, 0.03f, 150, 156, 168); CY(0, 0.35f, 0, 0.04f, 0.04f, 0.04f, 30, 30, 34);
        BX(0, 0.12f, 0.185f, 0.12f, 0.10f, 0.012f, 230, 172, 52);
        ROD(0, 0.28f, 0.17f, 0, 0.28f, 0.26f, 0.016f, 200, 160, 50); ROD(0, 0.28f, 0.26f, 0, 0.20f, 0.26f, 0.016f, 200, 160, 50);
        break;
    case 44: /* plecak biegacza */
        BX(0, 0, 0, 0.30f, 0.38f, 0.16f, 36, 40, 52); EL(0, 0.38f, 0, 0.15f, 0.04f, 0.08f, 36, 40, 52);
        BX(0, 0.08f, 0.082f, 0.24f, 0.14f, 0.04f, 44, 50, 64); BX(0, 0.24f, 0.082f, 0.30f, 0.025f, 0.012f, 214, 255, 60);
        for (i = -1; i <= 1; i += 2) { CY(i * 0.19f, 0.04f, 0.02f, 0.035f, 0.035f, 0.20f, 60, 180, 230); CY(i * 0.19f, 0.24f, 0.02f, 0.020f, 0.020f, 0.04f, 240, 240, 236); ROD(i * 0.09f, 0.36f, -0.02f, i * 0.12f, 0.04f, 0.10f, 0.014f, 214, 255, 60); }
        break;
    case 45: /* plecak spadochronowy */
        BX(0, 0, 0, 0.38f, 0.46f, 0.22f, 220, 60, 40); BX(0, 0.12f, 0.112f, 0.38f, 0.04f, 0.006f, 250, 200, 40); BX(0, 0.30f, 0.112f, 0.38f, 0.04f, 0.006f, 40, 90, 200);
        for (i = -1; i <= 1; i += 2) BX(i * 0.10f, 0.0f, 0.114f, 0.035f, 0.46f, 0.008f, 30, 30, 34);
        EL(0, 0.48f, 0, 0.09f, 0.07f, 0.09f, 250, 200, 40);
        ROD(0.14f, 0.34f, 0.11f, 0.24f, 0.20f, 0.20f, 0.008f, 240, 240, 236); EL(0.25f, 0.19f, 0.21f, 0.03f, 0.03f, 0.014f, 220, 40, 40);
        break;
    case 46: /* kremowka */
        BX(0, 0, 0, 0.44f, 0.05f, 0.30f, 236, 214, 150); BX(0, 0.05f, 0, 0.42f, 0.10f, 0.28f, 252, 244, 200);
        BX(0, 0.15f, 0, 0.44f, 0.05f, 0.30f, 236, 214, 150); BX(0, 0.20f, 0, 0.40f, 0.012f, 0.26f, 252, 252, 250);
        BX(0, 0.212f, 0, 0.40f, 0.004f, 0.05f, 232, 200, 80);
        BX(0, 0.214f, 0, 0.05f, 0.004f, 0.20f, 232, 200, 80);
        for (i = -1; i <= 1; i += 2) EL(i * 0.16f, 0.085f, 0.145f, 0.05f, 0.04f, 0.012f, 252, 244, 200);
        break;
    case 47: /* kasetka z pieczecia */
        BX(0, 0, 0, 0.44f, 0.20f, 0.30f, 86, 56, 36); BX(0, 0.20f, 0, 0.44f, 0.04f, 0.30f, 110, 72, 44);
        BX(0, 0.12f, 0.152f, 0.06f, 0.07f, 0.006f, 222, 184, 60);
        BX(-0.06f, 0.24f, 0, 0.05f, 0.005f, 0.30f, 230, 230, 226); BX(-0.01f, 0.24f, 0, 0.05f, 0.005f, 0.30f, 200, 30, 40);
        CY(0.10f, 0.24f, 0, 0.07f, 0.07f, 0.03f, 222, 184, 60); EL(0.10f, 0.275f, 0, 0.04f, 0.012f, 0.04f, 240, 205, 90);
        break;
    default:
        break;
    }
}

/* bomba z panelem na kod; front panelu patrzy w +z */
static void drawBombProp(int id, int entered, int led)
{
    bombBody(id);
    glPushMatrix();
    glTranslatef(0, 0.105f, 0.255f);
    glRotatef(-28, 1, 0, 0);
    drawKeypad(entered, led);
    glPopMatrix();
    ROD(-0.07f, 0.10f, 0.23f, -0.09f, 0.18f, 0.08f, 0.008f, 200, 40, 30);     /* przewody */
    ROD(0.07f, 0.10f, 0.23f, 0.09f, 0.18f, 0.08f, 0.008f, 40, 90, 200);
}

static void drawKitProp(int id);

/* zestaw przytroczony na plecach: ciemny stelaz, paski przez ramiona i przedmiot z mapy (postac patrzy w -z) */
static void drawBackKit(int map, int ch)
{
    const CharDef *c = &CHARS[ch];
    float x, y, z, back;
    RGB8 strap = rgb(38, 36, 34);
    int s;
    buildScale(c->build, &x, &y, &z);
    back = 0.135f * z + (c->torso == T_KING ? 0.09f : 0.0f);        /* krol ma plaszcz */
    sbox(0, 1.15f, back + 0.022f, 0.32f * x, 0.36f, 0.04f, strap);
    for (s = -1; s <= 1; s += 2) {
        float sx2 = s * 0.14f * x;                               /* przez bark: plecy, gora, piers */
        V3 a = v3(sx2, 1.28f, back + 0.01f), b = v3(sx2, 1.455f, back), d = v3(sx2, 1.455f, -0.165f * z), e = v3(sx2 * 0.85f, 1.12f, -0.165f * z);
        tube(a, b, 0.022f, 0.022f, strap, 6);
        tube(b, d, 0.022f, 0.022f, strap, 6);
        tube(d, e, 0.022f, 0.022f, strap, 6);
    }
    glPushMatrix();
    glTranslatef(0, 1.16f, back + 0.13f);
    glRotatef(32, 0, 0, 1);                       /* na ukos, zeby bylo go dobrze widac */
    glRotatef(90, 0, 1, 0);
    glScalef(1.75f, 1.75f, 1.75f);
    drawKitProp(map);
    glPopMatrix();
}

/* zestaw do rozbrajania: srodek w (0,0,0), ok. 0,3 m, "ostrzem" w -z */
static void drawKitProp(int id)
{
    const BombDef *b = &BOMBS[id];
    RGB8 c = rgb(b->kc[0], b->kc[1], b->kc[2]);
    int i;
#define CC(dim) c
    switch (b->kitShape) {
    case KT_BUCKET:
        tube(v3(0, -0.09f, 0), v3(0, 0.09f, 0), 0.075f, 0.098f, c, 14); CY(0, 0.075f, 0, 0.086f, 0.086f, 0.018f, 170, 215, 245);
        ROD(-0.095f, 0.08f, 0, 0, 0.18f, 0, 0.006f, 60, 62, 70); ROD(0, 0.18f, 0, 0.095f, 0.08f, 0, 0.006f, 60, 62, 70);
        break;
    case KT_BOTTLE:
        tube(v3(0, -0.12f, 0), v3(0, 0.07f, 0), 0.055f, 0.055f, c, 12); tube(v3(0, 0.07f, 0), v3(0, 0.12f, 0), 0.055f, 0.022f, c, 12);
        CY(0, 0.12f, 0, 0.022f, 0.022f, 0.03f, 220, 40, 40); CY(0, -0.06f, 0, 0.057f, 0.057f, 0.08f, 240, 240, 236);
        break;
    case KT_MUG:
        tube(v3(0, -0.07f, 0), v3(0, 0.07f, 0), 0.065f, 0.070f, c, 14); CY(0, 0.062f, 0, 0.060f, 0.060f, 0.012f, 86, 50, 28);
        ROD(0.065f, 0.045f, 0, 0.115f, 0.02f, 0, 0.012f, 220, 220, 216); ROD(0.115f, 0.02f, 0, 0.065f, -0.04f, 0, 0.012f, 220, 220, 216);
        for (i = 0; i < 3; i++) EL(sinf(i * 2.0f) * 0.02f, 0.11f + i * 0.045f, 0, 0.018f, 0.016f, 0.018f, 235, 235, 238);
        break;
    case KT_HAMMER:
        ROD(0, -0.04f, 0.14f, 0, 0.02f, -0.10f, 0.016f, 150, 100, 56); tube(v3(-0.06f, 0.025f, -0.11f), v3(0.06f, 0.025f, -0.11f), 0.032f, 0.032f, c, 10);
        break;
    case KT_CROWBAR:
        tube(v3(0, -0.04f, 0.17f), v3(0, 0.01f, -0.13f), 0.014f, 0.014f, c, 8); tube(v3(0, 0.01f, -0.13f), v3(0, 0.07f, -0.17f), 0.014f, 0.012f, c, 8);
        tube(v3(0, 0.07f, -0.17f), v3(0, 0.07f, -0.12f), 0.012f, 0.004f, c, 8);
        break;
    case KT_SHEARS:
        tube(v3(-0.012f, 0, 0.02f), v3(0.035f, 0, -0.15f), 0.012f, 0.003f, rgb(200, 206, 214), 8); tube(v3(0.012f, 0, 0.02f), v3(-0.035f, 0, -0.15f), 0.012f, 0.003f, rgb(200, 206, 214), 8);
        tube(v3(-0.012f, 0, 0.02f), v3(-0.05f, 0, 0.13f), 0.016f, 0.016f, c, 8); tube(v3(0.012f, 0, 0.02f), v3(0.05f, 0, 0.13f), 0.016f, 0.016f, c, 8);
        EL(0, 0.01f, 0.02f, 0.014f, 0.014f, 0.014f, 90, 94, 104);
        break;
    case KT_KNIFE:
        tube(v3(0, 0, 0.12f), v3(0, 0, 0.0f), 0.020f, 0.018f, c, 8); sbox(0, 0.004f, -0.08f, 0.008f, 0.036f, 0.16f, rgb(214, 220, 230));
        break;
    case KT_BROOM:
        ROD(0, -0.02f, 0.20f, 0, 0.02f, -0.06f, 0.014f, 140, 96, 52);
        for (i = 0; i < 11; i++) ROD(0, 0.015f, -0.05f, (i - 5) * 0.018f, 0.02f + (i % 3) * 0.015f, -0.20f, 0.005f, c.r, c.g, c.b);
        break;
    case KT_SAW:
        sbox(0, -0.01f, 0.09f, 0.045f, 0.09f, 0.09f, c); sbox(0, 0.0f, -0.07f, 0.008f, 0.075f, 0.24f, rgb(206, 212, 222));
        for (i = 0; i < 10; i++) tube(v3(0, -0.037f, 0.03f - i * 0.023f), v3(0, -0.062f, 0.02f - i * 0.023f), 0.006f, 0.001f, rgb(150, 156, 168), 5);
        break;
    case KT_MAGNET:
        for (i = -1; i <= 1; i += 2) { sbox(i * 0.055f, 0, -0.04f, 0.05f, 0.045f, 0.14f, c); sbox(i * 0.055f, 0, -0.13f, 0.05f, 0.047f, 0.045f, rgb(214, 220, 230)); }
        sbox(0, 0, 0.05f, 0.16f, 0.045f, 0.05f, c);
        break;
    case KT_TORCH:
        tube(v3(0, -0.05f, 0.12f), v3(0, 0, 0.02f), 0.040f, 0.040f, c, 12); ROD(0, 0, 0.02f, 0, 0.02f, -0.10f, 0.014f, 200, 170, 90);
        tube(v3(0, 0.02f, -0.10f), v3(0, 0.025f, -0.21f), 0.018f, 0.002f, rgb(80, 190, 255), 8);
        break;
    case KT_DOG: case KT_CAT: {
        float k = b->kitShape == KT_DOG ? 1.0f : 0.82f;
        EL(0, 0, 0.04f, 0.07f * k, 0.062f * k, 0.12f * k, c.r, c.g, c.b); EL(0, 0.07f * k, -0.09f * k, 0.065f * k, 0.060f * k, 0.060f * k, c.r, c.g, c.b);
        for (i = 0; i < 4; i++) ROD((i & 1 ? 0.045f : -0.045f) * k, -0.03f, (i < 2 ? -0.02f : 0.11f) * k, (i & 1 ? 0.05f : -0.05f) * k, -0.12f, (i < 2 ? -0.03f : 0.12f) * k, 0.018f * k, c.r, c.g, c.b);
        if (b->kitShape == KT_DOG) { EL(-0.065f, 0.07f, -0.08f, 0.022f, 0.050f, 0.025f, 100, 66, 36); EL(0.065f, 0.07f, -0.08f, 0.022f, 0.050f, 0.025f, 100, 66, 36); EL(0, 0.055f, -0.145f, 0.032f, 0.026f, 0.030f, 200, 160, 110); EL(0, 0.03f, -0.17f, 0.014f, 0.006f, 0.02f, 230, 90, 110); }
        else for (i = -1; i <= 1; i += 2) tube(v3(i * 0.032f, 0.095f, -0.07f), v3(i * 0.042f, 0.15f, -0.07f), 0.022f, 0.001f, c, 6);
        EL(-0.022f * k, 0.085f * k, -0.143f * k, 0.008f, 0.008f, 0.006f, 20, 16, 14); EL(0.022f * k, 0.085f * k, -0.143f * k, 0.008f, 0.008f, 0.006f, 20, 16, 14);
        EL(0, 0.066f * k, -0.153f * (b->kitShape == KT_DOG ? 1.14f : 0.98f) * k, 0.012f, 0.009f, 0.008f, 30, 20, 18);
        tube(v3(0, 0.02f, 0.15f * k), v3(0.02f, 0.14f * k, 0.19f * k), 0.018f, 0.006f, c, 6);
        break; }
    case KT_CANDLE:
        CY(0, -0.12f, 0, 0.065f, 0.065f, 0.018f, 190, 150, 60); CY(0, -0.10f, 0, 0.030f, 0.028f, 0.18f, c.r, c.g, c.b);
        EL(0, 0.11f, 0, 0.018f, 0.034f, 0.018f, 255, 180, 40); EL(0, 0.10f, 0, 0.009f, 0.018f, 0.009f, 255, 244, 180);
        break;
    case KT_WRENCH:
        tube(v3(0, 0, 0.16f), v3(0, 0, -0.08f), 0.016f, 0.016f, c, 8);
        sbox(-0.032f, 0, -0.12f, 0.022f, 0.026f, 0.08f, c); sbox(0.032f, 0, -0.12f, 0.022f, 0.026f, 0.08f, c); sbox(0, 0, -0.085f, 0.085f, 0.028f, 0.03f, c);
        break;
    case KT_SHREDDER:
        sbox(0, -0.05f, 0, 0.18f, 0.12f, 0.12f, c); sbox(0, 0.03f, 0, 0.20f, 0.04f, 0.14f, rgb(40, 42, 48)); sbox(0, 0.095f, 0, 0.12f, 0.09f, 0.004f, rgb(244, 244, 240));
        for (i = 0; i < 5; i++) sbox(-0.06f + i * 0.03f, -0.06f - (i & 1) * 0.02f, 0.064f, 0.012f, 0.09f, 0.003f, rgb(244, 244, 240));
        break;
    case KT_SMOKER:
        CY(0, -0.10f, 0, 0.055f, 0.055f, 0.14f, c.r, c.g, c.b); tube(v3(0, 0.04f, 0), v3(0, 0.09f, -0.06f), 0.055f, 0.016f, c, 12);
        sbox(0, -0.04f, 0.085f, 0.07f, 0.11f, 0.05f, rgb(150, 100, 54));
        for (i = 0; i < 4; i++) EL(sinf(i * 1.7f) * 0.025f, 0.12f + i * 0.04f, -0.08f - i * 0.025f, 0.022f + i * 0.006f, 0.022f, 0.022f, 206, 206, 212);
        break;
    case KT_RACKET:
        ROD(0, 0, 0.17f, 0, 0, 0.04f, 0.018f, 30, 30, 34);
        for (i = 0; i < 16; i++) {
            float a0 = i * PI / 8, a1 = (i + 1) * PI / 8;
            tube(v3(sinf(a0) * 0.085f, 0, -0.08f + cosf(a0) * 0.12f), v3(sinf(a1) * 0.085f, 0, -0.08f + cosf(a1) * 0.12f), 0.010f, 0.010f, c, 6);
        }
        for (i = -2; i <= 2; i++) { ROD(i * 0.030f, 0, -0.18f, i * 0.030f, 0, 0.02f, 0.0022f, 236, 236, 232); ROD(-0.075f, 0, -0.08f + i * 0.038f, 0.075f, 0, -0.08f + i * 0.038f, 0.0022f, 236, 236, 232); }
        break;
    case KT_SWORD:
        ROD(0, 0, 0.18f, 0, 0, 0.08f, 0.018f, 240, 236, 224); CY(0, -0.004f, 0.075f, 0.035f, 0.035f, 0.008f, 80, 54, 30);
        tube(v3(0, 0, 0.07f), v3(0, 0.02f, -0.22f), 0.018f, 0.013f, c, 8);
        break;
    case KT_PIN:
        ROD(0, 0, 0.08f, 0, 0, -0.14f, 0.004f, 220, 226, 236); EL(0, 0, 0.095f, 0.030f, 0.030f, 0.030f, c.r, c.g, c.b);
        break;
    default: /* KT_PICK: wytrych */
        ROD(0, 0, 0.12f, 0, 0, 0.02f, 0.016f, 40, 40, 44); ROD(0, 0, 0.02f, 0, 0, -0.14f, 0.005f, c.r, c.g, c.b); ROD(0, 0, -0.14f, 0, 0.025f, -0.155f, 0.005f, c.r, c.g, c.b);
        ROD(0.035f, -0.02f, 0.12f, 0.02f, -0.02f, -0.10f, 0.005f, c.r, c.g, c.b);
        break;
    }
#undef CC
}
#undef BX
#undef CY
#undef EL
#undef ROD
