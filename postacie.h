/* postacie.h - 48 postaci (24 ciemnych, 24 jasnych): twarze i stroje malowane w kodzie, modele 3D.
 * Uproszczone, rysunkowe figurki generowane w kodzie, nie ze zdjec. */
#define NCHAR 48
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

typedef struct { unsigned char r, g, b; } RGB8;

enum { H_NONE, H_ZUCCHETTO, H_MITRE, H_CROWN, H_TIARA, H_POLICE, H_FIRE, H_ARMY, H_GUARD, H_SAILOR, H_PILOT,
       H_NURSE, H_CHEF, H_MINER, H_HARDHAT, H_ELECTRIC, H_STRAW, H_POSTMAN, H_VEIL, H_ASTRO, H_CLOWN, H_TOPHAT, H_FOREST,
       H_HEADPHONES, H_SANTA, H_BAKER, H_BEEVEIL, H_PAINTCAP, H_HEADBAND, H_VISOR, H_HEADSET, H_BEANIE };
enum { T_CASSOCK, T_BISHOP, T_KING, T_QUEEN, T_POLICE, T_FIRE, T_CAMO, T_GUARD, T_SAILOR, T_PILOT, T_COAT, T_SCRUBS,
       T_MEDIC, T_CHEF, T_MINER, T_HIVIS, T_ELECTRIC, T_PLAID, T_POSTMAN, T_TOGA, T_NUN, T_SPACE, T_CLOWN, T_SWEEP, T_FOREST,
       T_HOODIE, T_LEATHER, T_PARTY, T_SANTA, T_BAKER, T_BEE, T_PAINTER, T_GI, T_TENNIS,
       T_SHIRT, T_KEBAB, T_TEE, T_PAULDRON, T_OVERALL, T_SUIT, T_SNIPER, T_DIY,
       T_KUBE, T_VEST, T_BLAZER, T_TESTER, T_RUNNER, T_PARA, T_DRES, T_CARD };
enum { HS_BALD, HS_SHORT, HS_LONG, HS_SIDES, HS_CROWN };      /* HS_CROWN: lysina na czubku */
enum { BE_NONE, BE_STUBBLE, BE_MOUSTACHE, BE_FULL, BE_LONG, BE_SHORT };   /* BE_SHORT: krotka przystrzyzona broda z wasami */

typedef struct {
    const wchar_t *name;
    RGB8 skin, hair, eyes, top, legs, accent;
    int hairStyle, beard, glasses, female, age, hat, torso, robe, extra; /* extra: 1 sadza, 2 klaun, 3 mocny makijaz, 4 grozne spojrzenie */
    int build;                     /* sylwetka: 0 zwykla, 1 chudy i wysoki, 2 postawny */
} CharDef;

#define SK1 {232,190,162}
#define SK2 {218,168,136}
#define SK3 {240,204,180}
#define SK4 {172,118,84}
#define SK5 {120,82,60}

static const CharDef CHARS[NCHAR] = {
 /* nazwa           skora wlosy         oczy          gora           spodnie       dodatek        wlosy    zarost       ok k wiek czapka      stroj      szata extra */
 { L"Papież",       SK1, {200,200,200}, {80,110,140}, {240,238,230}, {225,222,214}, {212,175,55},  HS_SIDES, BE_NONE,     0,0,2, H_ZUCCHETTO, T_CASSOCK, 1,0 },
 { L"Biskup",       SK2, {150,145,140}, {90,70,50},   {112,32,110},  {90,25,90},    {225,190,70},  HS_SHORT, BE_NONE,     1,0,2, H_MITRE,     T_BISHOP,  1,0 },
 { L"Król",         SK2, {120,80,45},   {70,100,120}, {160,20,30},   {110,15,25},   {240,200,60},  HS_SHORT, BE_FULL,     0,0,1, H_CROWN,     T_KING,    1,0 },
 { L"Królowa",      SK3, {150,85,35},   {70,120,90},  {40,60,150},   {35,50,130},   {235,205,90},  HS_LONG,  BE_NONE,     0,1,1, H_TIARA,     T_QUEEN,   1,0 },
 { L"Policjant",    SK1, {60,42,30},    {80,60,40},   {30,45,85},    {25,32,60},    {200,205,215}, HS_SHORT, BE_STUBBLE,  0,0,0, H_POLICE,    T_POLICE,  0,0 },
 { L"Strażak",      SK2, {90,55,30},    {80,130,150}, {45,45,52},    {40,40,46},    {230,230,60},  HS_SHORT, BE_MOUSTACHE,0,0,0, H_FIRE,      T_FIRE,    0,1 },
 { L"Żołnierz",     SK2, {45,32,22},    {75,95,60},   {88,100,58},   {76,86,50},    {50,55,35},    HS_SHORT, BE_STUBBLE,  0,0,0, H_ARMY,      T_CAMO,    0,0 },
 { L"Żul",          SK2, {112,98,80},   {110,90,70},  {66,74,92},    {44,48,58},    {80,80,88},    HS_SHORT, BE_FULL,     0,0,2, H_BEANIE,    T_DRES,    0,0, 0 },
 { L"Marynarz",     SK1, {190,140,70},  {70,120,170}, {240,240,240}, {30,40,80},    {30,60,140},   HS_SHORT, BE_NONE,     0,0,0, H_SAILOR,    T_SAILOR,  0,0 },
 { L"Pilot",        SK4, {30,24,20},    {60,40,28},   {235,238,242}, {25,30,50},    {215,175,60},  HS_SHORT, BE_NONE,     0,0,0, H_PILOT,     T_PILOT,   0,0 },
 { L"Lekarka",      SK3, {70,40,25},    {80,110,130}, {244,246,248}, {70,90,120},   {60,70,80},    HS_LONG,  BE_NONE,     1,1,1, H_NONE,      T_COAT,    0,0 },
 { L"Pielęgniarka", SK1, {200,160,90},  {80,130,160}, {90,190,185},  {75,165,160},  {240,245,245}, HS_LONG,  BE_NONE,     0,1,0, H_NURSE,     T_SCRUBS,  0,0 },
 { L"Ratownik",     SK5, {22,18,16},    {55,35,22},   {200,45,35},   {35,40,60},    {225,230,235}, HS_SHORT, BE_STUBBLE,  0,0,0, H_NONE,      T_MEDIC,   0,0 },
 { L"Kucharz",      SK2, {40,28,20},    {80,60,40},   {245,244,240}, {60,60,66},    {40,40,45},    HS_SHORT, BE_MOUSTACHE,0,0,1, H_CHEF,      T_CHEF,    0,0 },
 { L"Górnik",       SK2, {50,38,28},    {100,130,150},{50,52,58},    {42,44,48},    {235,200,40},  HS_SHORT, BE_FULL,     0,0,1, H_MINER,     T_MINER,   0,1 },
 { L"Budowlaniec",  SK1, {110,75,40},   {70,95,70},   {240,130,20},  {55,70,100},   {220,235,90},  HS_SHORT, BE_STUBBLE,  0,0,0, H_HARDHAT,   T_HIVIS,   0,0 },
 { L"Elektryk",     SK1, {75,50,32},    {80,110,140}, {40,80,160},   {35,50,90},    {240,190,30},  HS_SHORT, BE_STUBBLE,  1,0,0, H_ELECTRIC,  T_ELECTRIC,0,0 },
 { L"Rolnik",       SK2, {160,150,135}, {90,110,120}, {165,50,40},   {55,75,125},   {230,200,160}, HS_SHORT, BE_MOUSTACHE,0,0,2, H_STRAW,     T_PLAID,   0,0 },
 { L"Listonosz",    SK1, {130,90,50},   {80,100,90},  {40,70,120},   {35,45,70},    {240,200,50},  HS_SHORT, BE_NONE,     1,0,1, H_POSTMAN,   T_POSTMAN, 0,0 },
 { L"Sędzia",       SK3, {165,160,155}, {80,90,110},  {24,22,28},    {20,18,24},    {120,50,140},  HS_LONG,  BE_NONE,     1,1,2, H_NONE,      T_TOGA,    1,0 },
 { L"Zakonnica",    SK3, {90,60,40},    {90,110,90},  {28,28,32},    {24,24,28},    {240,240,236}, HS_BALD,  BE_NONE,     0,1,2, H_VEIL,      T_NUN,     1,0 },
 { L"Astronautka",  SK4, {28,20,16},    {55,35,22},   {232,234,238}, {215,218,224}, {60,100,200},  HS_SHORT, BE_NONE,     0,1,0, H_ASTRO,     T_SPACE,   0,0 },
 { L"Klaun",        SK1, {230,80,30},   {60,130,200}, {240,210,40},  {60,160,90},   {220,40,60},   HS_BALD,  BE_NONE,     0,0,0, H_CLOWN,     T_CLOWN,   0,2 },
 { L"Kominiarz",    SK2, {35,28,22},    {80,60,40},   {26,26,28},    {22,22,24},    {225,185,60},  HS_SHORT, BE_MOUSTACHE,0,0,1, H_TOPHAT,    T_SWEEP,   0,1 },
 { L"Leśnik",       SK1, {120,75,40},   {70,110,70},  {60,95,55},    {75,70,45},    {200,170,90},  HS_SHORT, BE_LONG,     0,0,1, H_FOREST,    T_FOREST,  0,0 },
 { L"Programista",  SK3, {110,76,44},   {80,110,130}, {38,40,48},    {55,68,100},   {80,220,130},  HS_SHORT, BE_STUBBLE,  1,0,0, H_HEADPHONES,T_HOODIE,  0,0 },
 { L"Thomas Blacksmither", SK2, {18,15,14}, {80,100,115}, {26,26,31},  {24,24,28},   {150,18,30},   HS_BALD,  BE_FULL,     0,0,1, H_NONE,      T_SUIT,    0,0 },
 { L"Prostytutka",  SK1, {235,200,115}, {80,130,160}, {245,120,180}, {204,24,60},   {250,250,250}, HS_LONG,  BE_NONE,     0,1,1, H_NONE,      T_PARTY,   0,3 },
 { L"Święty Mikołaj", SK3, {238,236,232}, {70,120,170}, {196,28,36}, {170,22,30},   {245,244,240}, HS_LONG,  BE_LONG,     1,0,2, H_SANTA,     T_SANTA,   0,0 },
 { L"Piekarz",      SK1, {170,110,60},  {90,80,60},   {232,214,180}, {205,200,190}, {248,246,238}, HS_SHORT, BE_MOUSTACHE,0,0,1, H_BAKER,     T_BAKER,   0,0 },
 { L"Pszczelarz",   SK2, {120,90,60},   {80,110,90},  {236,232,205}, {226,220,192}, {230,180,40},  HS_SHORT, BE_STUBBLE,  0,0,1, H_BEEVEIL,   T_BEE,     0,0 },
 { L"Malarz",       SK4, {30,22,18},    {55,35,22},   {236,236,232}, {226,226,222}, {40,120,210},  HS_SHORT, BE_STUBBLE,  0,0,0, H_PAINTCAP,  T_PAINTER, 0,0 },
 { L"Karateka",     SK1, {32,24,20},    {60,40,28},   {244,242,236}, {240,238,232}, {200,40,40},   HS_SHORT, BE_NONE,     0,0,0, H_HEADBAND,  T_GI,      0,0 },
 { L"Tenisistka",   SK2, {120,66,34},   {80,120,90},  {244,246,248}, {238,240,244}, {60,180,120},  HS_LONG,  BE_NONE,     0,1,0, H_VISOR,     T_TENNIS,  0,0 },
 { L"Michael Goat", SK3, {60,42,28},    {80,110,130}, {32,52,46},    {34,36,44},    {120,230,160}, HS_SHORT, BE_STUBBLE,  1,0,0, H_NONE,      T_HOODIE,  0,0, 1 },
 { L"Tede",         SK1, {70,50,34},    {96,130,160}, {222,230,236}, {150,138,104}, {244,176,36},  HS_SHORT, BE_STUBBLE,  0,0,1, H_NONE,      T_DIY,     0,0, 2 },
 { L"Prince",       SK2, {34,26,20},    {80,55,35},   {244,244,240}, {92,124,172},  {200,120,40},  HS_SHORT, BE_NONE,     0,0,0, H_NONE,      T_KEBAB,   0,0, 0 },
 { L"Pezet",        SK1, {44,31,22},    {90,80,60},   {28,28,34},    {40,50,76},    {226,176,60},  HS_SHORT, BE_SHORT,    0,0,1, H_NONE,      T_SNIPER,  0,0, 1 },
 { L"Stefan",       SK2, {130,110,90},  {80,100,120}, {234,230,218}, {200,196,184}, {212,175,55},  HS_SHORT, BE_MOUSTACHE,0,0,2, H_MITRE,     T_PAULDRON,0,0, 0 },
 { L"Mechanik",     SK2, {40,30,22},    {80,60,40},   {44,56,84},    {40,50,74},    {235,135,30},  HS_SHORT, BE_MOUSTACHE,0,0,1, H_POSTMAN,   T_OVERALL, 0,1, 0 },
 { L"Tomek",        SK1, {30,24,20},    {70,50,40},   {30,38,66},    {50,52,58},    {70,130,255},  HS_SHORT, BE_FULL,     0,0,1, H_NONE,      T_KUBE,    0,0, 2 },
 { L"Marek",        SK3, {140,108,58},  {90,120,150}, {178,196,220}, {70,66,60},    {78,98,84},    HS_SHORT, BE_NONE,     0,0,1, H_NONE,      T_VEST,    0,0, 1 },
 { L"Katarzyna",    SK1, {190,140,70},  {80,120,90},  {46,92,84},    {36,40,50},    {222,182,60},  HS_LONG,  BE_NONE,     0,1,1, H_NONE,      T_BLAZER,  0,0, 0 },
 { L"Krzychu",      SK2, {226,196,104}, {110,150,190},{236,126,42},  {58,76,110},   {40,150,70},   HS_SHORT, BE_STUBBLE,  0,0,1, H_NONE,      T_TESTER,  0,0, 0 },
 { L"Żona Krzycha", SK1, {96,60,36},    {90,70,50},   {34,38,50},    {30,32,40},    {214,255,60},  HS_LONG,  BE_NONE,     0,1,1, H_HEADBAND,  T_RUNNER,  0,4, 1 },
 { L"PeeDee",       SK2, {40,32,26},    {80,70,60},   {36,44,70},    {30,34,48},    {220,50,48},   HS_SHORT, BE_STUBBLE,  1,0,1, H_NONE,      T_PARA,    0,0, 1 },
 { L"Michał",       SK3, {20,18,22},    {70,50,40},   {84,98,122},   {50,52,62},    {222,182,60},  HS_SHORT, BE_NONE,     0,0,1, H_NONE,      T_CARD,    0,0, 1 },
 { L"Prezydent",    SK1, {96,84,72},    {80,100,120}, {28,34,60},    {26,30,52},    {30,60,140},   HS_SHORT, BE_NONE,     0,0,1, H_NONE,      T_SUIT,    0,0, 0 }
};

/* podzial na druzyny po ubraniach: 'c' = ciemni (ciemniejsze stroje), 'j' = jasni (jasniejsze) */
static const char CHAR_SIDE[NCHAR + 1] =
    "jccccccc"      /* Papiez j, Biskup..Straznik c */
    "jjjjjj"        /* Marynarz..Kucharz */
    "c" "j"         /* Gornik, Budowlaniec */
    "ccccc"         /* Elektryk..Zakonnica */
    "jj" "cc"       /* Astronautka, Klaun, Kominiarz, Lesnik */
    "cc" "jjjjjjj"  /* Programista..Tenisistka */
    "cjjcjc"        /* Michael Goat, Tede, Prince, Pezet, Stefan, Mechanik */
    "cjjcjc"        /* Tomek, Marek, Katarzyna, Krzychu, Zona Krzycha, PeeDee */
    "cj";           /* Michal, Prezydent */
/* Waga postaci (kg). Srednie z danych NFZ o BMI doroslych Polakow (mezczyzni 28,2, kobiety 26,9) przy typowym wzroscie: ok. 89 kg i 73 kg.
 * Klasa: H = ciezki (fizyczny mezczyzna, gorna czesc rozkladu), L = lekki (umyslowy mezczyzna i kazda kobieta, dolna czesc),
 * N = normalny (zawod niejednoznaczny, srodek rozkladu). Waga losowana raz, stale dla postaci. */
static const char CHAR_CLASS[NCHAR + 1] =
    "LLNLHHHNHL"    /* Papiez, Biskup, Krol, Krolowa, Policjant, Strazak, Zolnierz, Zul, Marynarz, Pilot */
    "LLHHHHHHHL"    /* Lekarka, Pielegniarka, Ratownik, Kucharz, Gornik, Budowlaniec, Elektryk, Rolnik, Listonosz, Sedzia */
    "LLNHHLHLHH"    /* Zakonnica, Astronautka, Klaun, Kominiarz, Lesnik, Programista, Thomas, Prostytutka, Mikolaj, Piekarz */
    "HHHLNNNNNH"    /* Pszczelarz, Malarz, Karateka, Tenisistka, Goat, Tede, Prince, Pezet, Stefan, Mechanik */
    "NNLNLNNL";     /* Tomek, Marek, Katarzyna, Krzychu, Zona Krzycha, PeeDee, Michal, Prezydent */
#define KG_LIGHT 55.0f              /* waga, od ktorej (i nizej) obrazenia rzutem sa najmniejsze, a zasieg najwiekszy */
#define KG_HEAVY 115.0f             /* i od ktorej sa najwieksze obrazenia, a zasieg najmniejszy */
static float charKg(int ch)
{
    static float kg[NCHAR];
    static int ready;
    if (!ready) {
        int i;
        unsigned seed = 20260207u;
        ready = 1;
        for (i = 0; i < NCHAR; i++) {
            float lo, hi, p, z, mean, sd;
            int fem = CHARS[i].female;
            switch (CHAR_CLASS[i]) { case 'H': lo = 0.65f; hi = 0.92f; break; case 'L': lo = 0.12f; hi = 0.38f; break; default: lo = 0.42f; hi = 0.58f; }
            seed = seed * 1664525u + 1013904223u;
            p = lo + (hi - lo) * (float)((seed >> 8) & 0xFFFF) / 65535.0f;
            z = 4.91f * (powf(p, 0.14f) - powf(1.0f - p, 0.14f));        /* przyblizony kwantyl rozkladu normalnego */
            mean = fem ? 73.0f : 89.0f; sd = fem ? 13.0f : 14.0f;
            kg[i] = floorf(mean + z * sd + 0.5f);
            if (kg[i] < 48.0f) kg[i] = 48.0f;
            if (kg[i] > KG_HEAVY) kg[i] = KG_HEAVY;
        }
    }
    return kg[ch];
}
/* 0 = lekki ... 1 = ciezki */
static float charHeft(int ch) { float f = (charKg(ch) - KG_LIGHT) / (KG_HEAVY - KG_LIGHT); return f < 0 ? 0 : f > 1 ? 1 : f; }

static int isDark(int ch) { return CHAR_SIDE[ch] == 'c'; }

static GLuint faceTex[NCHAR], torsoTex[NCHAR];

/* ------------------------------------------------------------ malowanie tekstur */
static float cv[256 * 256 * 3];
static int cvSize = 256;

static float hashf(int x, int y)
{
    unsigned h = (unsigned)x * 374761393u + (unsigned)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return (float)((h ^ (h >> 16)) & 1023) / 1023.0f;
}
static void cvPix(int x, int y, RGB8 c, float a)
{
    float *p;
    if (x < 0 || y < 0 || x >= cvSize || y >= cvSize || a <= 0) return;
    if (a > 1) a = 1;
    p = &cv[(y * cvSize + x) * 3];
    p[0] += (c.r - p[0]) * a; p[1] += (c.g - p[1]) * a; p[2] += (c.b - p[2]) * a;
}
static void cvRect(int x0, int y0, int x1, int y1, RGB8 c, float a)
{
    int x, y;
    for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) cvPix(x, y, c, a);
}
/* elipsa z miekka krawedzia: soft = czesc promienia, na ktorej zanika */
static void cvEll(float cx, float cy, float rx, float ry, RGB8 c, float a, float soft)
{
    int x, y;
    for (y = (int)(cy - ry - 1); y <= (int)(cy + ry + 1); y++)
        for (x = (int)(cx - rx - 1); x <= (int)(cx + rx + 1); x++) {
            float dx = (x - cx) / rx, dy = (y - cy) / ry, d = sqrtf(dx * dx + dy * dy);
            if (d > 1) continue;
            cvPix(x, y, c, a * (soft > 0 ? clampf((1 - d) / soft, 0, 1) : 1));
        }
}
/* luk/kreska: krzywa kwadratowa przez trzy punkty */
static void cvCurve(float x0, float y0, float xm, float ym, float x1, float y1, float w, RGB8 c, float a)
{
    int i;
    for (i = 0; i <= 60; i++) {
        float t = i / 60.0f, u = 1 - t;
        float x = u * u * x0 + 2 * u * t * xm + t * t * x1;
        float y = u * u * y0 + 2 * u * t * ym + t * t * y1;
        cvEll(x, y, w, w, c, a, 0.5f);
    }
}
static void cvNoise(float amount)
{
    int x, y, k;
    for (y = 0; y < cvSize; y++)
        for (x = 0; x < cvSize; x++) {
            float n = (hashf(x, y) - 0.5f) * amount;
            for (k = 0; k < 3; k++) cv[(y * cvSize + x) * 3 + k] = clampf(cv[(y * cvSize + x) * 3 + k] + n, 0, 255);
        }
}
static void cvFill(RGB8 c, int size) { cvSize = size; cvRect(0, 0, size, size, c, 1); }
static RGB8 tint(RGB8 c, float f)
{
    RGB8 o;
    o.r = (unsigned char)clampf(c.r * f, 0, 255);
    o.g = (unsigned char)clampf(c.g * f, 0, 255);
    o.b = (unsigned char)clampf(c.b * f, 0, 255);
    return o;
}
static RGB8 rgb(int r, int g, int b) { RGB8 c; c.r = (unsigned char)r; c.g = (unsigned char)g; c.b = (unsigned char)b; return c; }

/* wysyla plotno do GL razem z mipmapami */
static GLuint cvUpload(int repeat)
{
    static unsigned char px[256 * 256 * 3];
    GLuint id;
    int size = cvSize, level = 0, i, x, y, k;
    for (i = 0; i < size * size * 3; i++) px[i] = (unsigned char)clampf(cv[i], 0, 255);
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    for (;;) {
        glTexImage2D(GL_TEXTURE_2D, level++, GL_RGB, size, size, 0, GL_RGB, GL_UNSIGNED_BYTE, px);
        if (size == 1) break;
        size /= 2;
        for (y = 0; y < size; y++)
            for (x = 0; x < size; x++)
                for (k = 0; k < 3; k++)
                    px[(y * size + x) * 3 + k] = (unsigned char)((px[((2 * y) * size * 2 + 2 * x) * 3 + k] + px[((2 * y) * size * 2 + 2 * x + 1) * 3 + k] +
                        px[((2 * y + 1) * size * 2 + 2 * x) * 3 + k] + px[((2 * y + 1) * size * 2 + 2 * x + 1) * 3 + k]) / 4);
    }
    return id;
}

static void paintHair(const CharDef *c)
{
    int x, y;
    if (c->hairStyle == HS_BALD) return;
    for (y = 0; y < 256; y++)
        for (x = 0; x < 256; x++) {
            float nx = (x - 128) / 128.0f, edge = (float)hashf(x / 2, y / 6) * 9;
            float line = 46 + nx * nx * 70 + edge;
            int on = 0;
            if (c->female) line = 50 + nx * nx * 95 + edge + (nx > 0 ? 8 * nx : 0);
            if (c->hairStyle == HS_SIDES) on = fabsf(nx) > 0.72f + edge * 0.006f && y > 60 && y < 160;
            else {
                on = y < line;
                if (c->hairStyle == HS_LONG && fabsf(nx) > 0.74f - (y > 200 ? 0.08f : 0) + edge * 0.004f) on = 1;
                if ((c->hairStyle == HS_SHORT || c->hairStyle == HS_CROWN) && fabsf(nx) > 0.82f && y < 135) on = 1;
            }
            if (on) cvPix(x, y, tint(c->hair, 0.7f + 0.65f * hashf(x, y / 9)), 0.96f);
        }
}

static void paintEyeHD(const CharDef *c, int side, float ex);
static int paintHD;           /* 1: tekstura twarzy do glowy 2.0 (bez namalowanych oczu i cieni, bo daje je geometria i shader) */
static void paintFace(const CharDef *c)
{
    RGB8 skin = c->skin, dark = tint(c->skin, 0.62f), lip, brow = tint(c->hair, 0.7f), white = rgb(238, 236, 232), black = rgb(28, 18, 14);
    int side, i, x, y;
    cvFill(skin, 256);
    if (c->extra == 2) { skin = rgb(244, 242, 238); cvFill(skin, 256); dark = rgb(190, 190, 195); }
    /* swiatlo i modelowanie */
    if (!paintHD)
        for (y = 0; y < 256; y++)
            for (x = 0; x < 256; x++) {
                float dx = (x - 128) / 128.0f, dy = (y - 120) / 140.0f, d = dx * dx + dy * dy;
                cvPix(x, y, dark, clampf((d - 0.25f) * 0.75f, 0, 0.8f));
            }
    if (!paintHD) cvEll(128, 70, 70, 34, tint(skin, 1.14f), 0.55f, 0.8f);
    for (side = -1; side <= 1; side += 2) {
        float ex = 128 + side * 37.0f;
        if (c->extra != 2) cvEll(128 + side * 58.0f, 152, 28, 22, rgb(205, 105, 90), c->female ? 0.32f : 0.18f, 0.9f);
        if (paintHD != 2) cvEll(ex, 117, 28, 19, dark, 0.45f, 0.7f);                  /* oczodol (w glowie MakeHuman daje go geometria) */
        if (!paintHD) {
            cvEll(ex, 119, 16, 8.5f, white, 1, 0.25f);
            cvEll(ex, 119, 7.2f, 7.8f, c->eyes, 1, 0.15f);
            cvEll(ex, 119, 3.2f, 3.4f, black, 1, 0.2f);
            cvEll(ex + 2.4f, 116.5f, 1.8f, 1.8f, rgb(255, 255, 255), 0.95f, 0.3f);
            cvCurve(ex - 17, 119, ex, 105, ex + 17, 118, c->female ? 2.2f : 1.6f, black, c->female ? 0.95f : 0.7f);
            cvCurve(ex - 14, 122, ex, 131, ex + 14, 122, 1.0f, dark, 0.7f);
            cvCurve(ex - 17, 110, ex, 99, ex + 17, 109, 1.4f, dark, 0.45f);              /* zalamanie powieki */
            cvCurve(ex - side * 21.0f, 101, ex + side * 2.0f, c->female ? 86 : 91, ex + side * 22.0f, c->female ? 99 : 100,
                    c->female ? 2.4f : 4.2f, brow, 0.88f);
        } else if (paintHD != 2) paintEyeHD(c, side, ex);
        if (c->age >= 1) cvCurve(128 + side * 20.0f, 154, 128 + side * 39.0f, 168, 128 + side * 40.0f, 194, 1.6f, dark, 0.3f + 0.2f * c->age);
        if (c->age >= 2) {
            for (i = -1; i <= 1; i++) cvCurve(ex + side * 19.0f, 119 + i * 4, ex + side * 28.0f, 119 + i * 8, ex + side * 33.0f, 120 + i * 12, 0.8f, dark, 0.6f);
            cvCurve(ex - 14, 132, ex, 139, ex + 14, 131, 1.0f, dark, 0.5f);
        }
        if (paintHD != 2) {
            cvEll(128 + side * 9.0f, 158, 5.5f, 3.4f, rgb(80, 40, 30), 0.85f, 0.5f);     /* nozdrza */
            cvCurve(128 + side * 9.0f, 116, 128 + side * 7.0f, 138, 128 + side * 16.0f, 154, 3.0f, dark, 0.22f);
        }
    }
    if (!paintHD) cvEll(128, 138, 5, 24, tint(skin, 1.16f), 0.6f, 0.8f);
    if (paintHD != 2) cvCurve(112, 156, 128, 168, 144, 156, 1.6f, dark, 0.55f);
    if (c->age >= 1)
        for (i = 0; i < (c->age >= 2 ? 3 : 1); i++) cvCurve(82, 80 - i * 9, 128, 73 - i * 9, 174, 80 - i * 9, 0.9f, dark, 0.42f);
    /* usta */
    lip = c->extra == 3 ? rgb(206, 24, 52) : c->female ? rgb(172, 62, 70) : tint(rgb(178, 102, 94), c->skin.r < 190 ? 0.72f : 1.0f);
    if (paintHD != 2) {
        cvEll(128, 184.5f, 30, 4.5f, tint(lip, 0.86f), 0.9f, 0.45f);
        cvEll(128, 191, 27, 5.5f, lip, 0.85f, 0.55f);
        cvEll(128, 192, 13, 2.6f, tint(lip, 1.3f), 0.45f, 0.8f);
        cvCurve(95, 185, 128, 191, 161, 185, 1.1f, rgb(80, 34, 32), 0.9f);
        cvEll(128, 208, 22, 7, dark, 0.35f, 0.9f);
        cvEll(128, 228, 30, 14, tint(skin, 1.1f), 0.4f, 0.9f);
    }
    /* zarost */
    if (c->beard == BE_STUBBLE)
        for (y = 158; y < 244; y++)
            for (x = 56; x < 200; x++) {
                float dx = (x - 128) / 72.0f, dy = (y - 206) / 44.0f;
                if (dx * dx + dy * dy < 1 && hashf(x, y) > 0.62f && !(abs(x - 128) < 24 && abs(y - 188) < 10)) cvPix(x, y, tint(c->hair, 0.8f), 0.42f);
            }
    if (!paintHD && (c->beard == BE_FULL || c->beard == BE_LONG)) {
        for (y = 150; y < 256; y++)
            for (x = 30; x < 226; x++) {
                float nx = (x - 128) / 90.0f, top = 188 - nx * nx * 48 + hashf(x / 2, y / 5) * 8;
                int mouth = (x - 128) * (x - 128) / 625.0f + (y - 189) * (y - 189) / 90.0f < 1;
                if (y > top && fabsf(nx) < 1 && !mouth && (c->beard == BE_LONG || y < 250 - nx * nx * 20))
                    cvPix(x, y, tint(c->hair, 0.65f + 0.7f * hashf(x, y / 7)), 0.95f);
            }
    }
    if (!paintHD && c->beard == BE_SHORT)
        for (y = 164; y < 240; y++)
            for (x = 48; x < 208; x++) {
                float nx = (x - 128) / 76.0f, top = 194 - nx * nx * 40 + hashf(x / 2, y / 5) * 5;
                int mouth = (x - 128) * (x - 128) / 625.0f + (y - 189) * (y - 189) / 90.0f < 1;
                if (y > top && fabsf(nx) < 1 && !mouth && y < 238 - nx * nx * 28)
                    cvPix(x, y, tint(c->hair, 0.7f + 0.6f * hashf(x, y / 3)), 0.82f);
            }
    if (!paintHD && c->beard >= BE_MOUSTACHE)
        for (side = -1; side <= 1; side += 2) {
            cvCurve(128, 174, 128 + side * 17.0f, 170, 128 + side * 34.0f, 188, 4.6f, c->hair, 0.95f);
            for (i = 0; i < 3; i++) cvCurve(128 + side * 3.0f, 172 + i * 3, 128 + side * 18.0f, 170 + i * 3, 128 + side * 30.0f, 184 + i * 3, 0.7f, tint(c->hair, 0.55f), 0.7f);
        }
    if (!paintHD) paintHair(c);                  /* w glowie 2.0 wlosy i zarost to powloka z geometrii (twarz.h) */
    if (c->extra == 4 && paintHD != 2)            /* grozne spojrzenie: przymruzone oczy, brwi sciagniete ku srodkowi */
        for (side = -1; side <= 1; side += 2) {
            float ex = 128 + side * 37.0f;
            cvEll(ex, 111, 20, 6.5f, dark, 0.96f, 0.15f);
            cvCurve(ex - 18, 117, ex, 112, ex + 18, 117, 2.4f, black, 0.9f);
            cvCurve(ex + side * 25.0f, 89, ex + side * 2.0f, 97, ex - side * 22.0f, 110, 6.0f, brow, 0.97f);
            cvCurve(128 + side * 5.0f, 90, 128 + side * 8.0f, 100, 128 + side * 7.0f, 108, 1.4f, dark, 0.8f);
        }
    if (c->extra == 3)            /* cienie do powiek */
        for (side = -1; side <= 1; side += 2) cvEll(128 + side * 37.0f, 106, 20, 8, rgb(140, 80, 190), 0.55f, 0.8f);
    if (c->extra == 1) {          /* sadza / pyl */
        for (i = 0; i < 26; i++)
            cvEll(40 + hashf(i, 3) * 176, 60 + hashf(i, 7) * 170, 7 + hashf(i, 11) * 18, 5 + hashf(i, 13) * 11, black, 0.30f, 0.9f);
    }
    if (c->extra == 2) {          /* klaun */
        RGB8 red = rgb(215, 30, 45), blue = rgb(40, 90, 200);
        for (side = -1; side <= 1; side += 2) {
            cvCurve(128 + side * 37.0f, 82, 128 + side * 35.0f, 96, 128 + side * 37.0f, 106, 4, blue, 0.95f);
            cvCurve(128 + side * 37.0f, 134, 128 + side * 39.0f, 144, 128 + side * 37.0f, 154, 4, blue, 0.95f);
            cvEll(128 + side * 64.0f, 164, 16, 16, red, 0.85f, 0.3f);
        }
        cvCurve(82, 180, 128, 232, 174, 180, 9, red, 0.95f);
        cvCurve(94, 188, 128, 214, 162, 188, 3, white, 0.95f);
    }
    if (c->glasses && !paintHD) {                /* w glowie 2.0 okulary to geometria (twarz.h) */
        RGB8 frame = rgb(30, 30, 34);
        for (side = -1; side <= 1; side += 2) {
            float ex = 128 + side * 37.0f;
            cvEll(ex, 119, 24, 17, rgb(190, 215, 235), 0.16f, 0);
            cvCurve(ex - 24, 119, ex - 24, 99, ex, 101, 2, frame, 1);
            cvCurve(ex, 101, ex + 24, 99, ex + 24, 119, 2, frame, 1);
            cvCurve(ex + 24, 119, ex + 23, 138, ex, 137, 2, frame, 1);
            cvCurve(ex, 137, ex - 23, 138, ex - 24, 119, 2, frame, 1);
            cvCurve(ex + side * 24.0f, 114, ex + side * 50.0f, 112, ex + side * 66.0f, 118, 1.8f, frame, 0.9f);
        }
        cvCurve(104, 114, 128, 108, 152, 114, 1.8f, frame, 1);
    }
    cvNoise(11);
}

/* oko i brew na teksturze glowy 2.0: linia rzes dokladnie na krawedzi otworu rzezbionego w geometrii (twarz.h), brew z pojedynczych wlosow */
static void paintEyeHD(const CharDef *c, int side, float ex)
{
    RGB8 black = rgb(28, 18, 14), dark = tint(c->skin, 0.62f), brow = tint(c->hair, 0.7f), lash = c->female ? black : tint(c->hair, 0.45f);
    float hh = (c->extra == 4 ? 0.55f : 1.0f) * 5.1f * 0.9f, a = 14.7f * 0.9f, hl = 3.3f * 0.9f, px = 0, py = 0;
    float p0x = ex - side * 21.0f, p0y = 101, p1x = ex + side * 2.0f, p1y = c->female ? 86.0f : 91.0f, p2x = ex + side * 22.0f, p2y = c->female ? 99.0f : 100.0f;
    int k, n = c->female ? 34 : 64;
    for (k = 0; k <= 18; k++) {                                       /* gorna krawedz */
        float f = 3.14159f * k / 18.0f, s = powf(sinf(f), 2.1f), x = ex - cosf(f) * a, y = 119 - hh * s;
        if (k) cvCurve(px, py, (px + x) * 0.5f, (py + y) * 0.5f, x, y, c->female ? 2.6f : 1.9f, black, 0.92f);
        px = x; py = y;
    }
    for (k = 0; k <= 14; k++) {                                       /* dolna krawedz, delikatna */
        float f = 3.14159f * k / 14.0f, s = powf(sinf(f), 2.1f), x = ex - cosf(f) * a, y = 119 + hl * s;
        if (k) cvCurve(px, py, (px + x) * 0.5f, (py + y) * 0.5f, x, y, 1.1f, dark, 0.5f);
        px = x; py = y;
    }
    for (k = 1; k < (c->female ? 15 : 10); k++) {                     /* rzesy */
        float f = 3.14159f * k / (c->female ? 15.0f : 10.0f), s = powf(sinf(f), 2.1f), x = ex - cosf(f) * a, y = 119 - hh * s;
        float nxv = -cosf(f) / a + side * 0.02f, nyv = -sinf(f) / hh, l = sqrtf(nxv * nxv + nyv * nyv), len = (c->female ? 5.5f : 2.8f) * (0.7f + 0.6f * hashf(k, side + 3));
        nxv /= l; nyv /= l;
        cvCurve(x, y, x + nxv * len * 0.5f + side * 0.6f, y + nyv * len * 0.5f, x + nxv * len + side * 1.4f, y + nyv * len, 0.9f, lash, 0.8f);
    }
    cvCurve(ex - 17, 108, ex, 98, ex + 17, 107, 1.6f, dark, 0.32f);   /* fald powieki */
    for (k = 0; k < n; k++) {                                         /* brew: pojedyncze wlosy od wewnatrz ku skroni */
        float t = (k + hashf(k, 5 + side) * 0.8f) / n, u = 1.0f - t, x = u * u * p0x + 2 * u * t * p1x + t * t * p2x, y = u * u * p0y + 2 * u * t * p1y + t * t * p2y;
        float tx = 2 * u * (p1x - p0x) + 2 * t * (p2x - p1x), ty = 2 * u * (p1y - p0y) + 2 * t * (p2y - p1y), tl = sqrtf(tx * tx + ty * ty);
        float ang = (1.15f - 0.95f * t) * (c->female ? 0.6f : 1.0f), ca = cosf(ang), sa = sinf(ang), dx, dy, th = c->female ? 2.6f : 5.2f;
        tx /= tl; ty /= tl;
        dx = tx * ca + 0 * sa; dy = ty * ca - sa;                      /* styczna odchylona ku gorze */
        y += (hashf(k, 11 + side) - 0.5f) * th * 2; x += (hashf(k, 17 + side) - 0.5f) * 2;
        cvCurve(x, y, x + dx * 3.0f, y + dy * 3.0f, x + dx * 6.5f, y + dy * 6.5f, 0.95f, tint(brow, 0.75f + 0.5f * hashf(k, 23)), 0.8f);
    }
}

/* mini font 5x7 tylko dla liter na mundurach */
static void cvWord(int x, int y, const char *s, int scale, RGB8 c)
{
    static const char *letters = "POLICJA";
    static const unsigned char glyph[7][7] = {
        {30,17,17,30,16,16,16}, {14,17,17,17,17,17,14}, {16,16,16,16,16,16,31}, {14,4,4,4,4,4,14},
        {14,17,16,16,16,17,14}, {7,2,2,2,2,18,12}, {14,17,17,31,17,17,17} };
    for (; *s; s++, x += 6 * scale) {
        const char *p = strchr(letters, *s);
        int i, j;
        if (!p) continue;
        for (j = 0; j < 7; j++)
            for (i = 0; i < 5; i++)
                if (glyph[p - letters][j] & (16 >> i)) cvRect(x + i * scale, y + j * scale, x + (i + 1) * scale, y + (j + 1) * scale, c, 1);
    }
}

static void cvButtons(int x, int y0, int y1, int step, RGB8 c)
{
    int y;
    for (y = y0; y <= y1; y += step) {
        cvEll((float)x + 1, (float)y + 1, 4, 4, rgb(0, 0, 0), 0.35f, 0.4f);
        cvEll((float)x, (float)y, 3.5f, 3.5f, c, 1, 0.2f);
        cvEll((float)x - 1, (float)y - 1, 1.2f, 1.2f, rgb(255, 255, 255), 0.6f, 0.3f);
    }
}
static void cvBand(int y, int h, RGB8 c) { cvRect(0, y, 128, y + h, c, 1); }

static void paintTorso(const CharDef *c)
{
    RGB8 a = c->accent, d = tint(c->top, 0.7f), l = tint(c->top, 1.25f), white = rgb(240, 240, 236), black = rgb(20, 20, 24);
    RGB8 gold = rgb(222, 182, 60), silver = rgb(206, 212, 222), skin = c->skin;
    int x, y, i;
    cvFill(c->top, 128);
    /* faldy materialu */
    for (y = 0; y < 128; y++)
        for (x = 0; x < 128; x++)
            cvPix(x, y, d, clampf(0.22f * sinf(x * 0.21f + sinf(y * 0.05f) * 2) + fabsf(x - 64) / 260.0f - 0.04f, 0, 0.5f));
    switch (c->torso) {
    case T_CASSOCK: case T_BISHOP:
        cvButtons(64, 40, 124, 11, c->torso == T_BISHOP ? rgb(190, 40, 60) : silver);
        cvCurve(30, 0, 38, 44, 64, 52, 1.6f, gold, 1);  cvCurve(98, 0, 90, 44, 64, 52, 1.6f, gold, 1);
        cvRect(60, 48, 68, 80, gold, 1); cvRect(52, 55, 76, 63, gold, 1);
        cvEll(64, 59, 3, 3, rgb(150, 20, 40), 1, 0.2f);
        cvBand(0, 8, c->torso == T_BISHOP ? white : tint(c->top, 0.92f));
        cvBand(104, 12, c->torso == T_BISHOP ? tint(c->top, 1.45f) : tint(c->top, 0.86f));
        break;
    case T_KING:
        cvRect(0, 0, 128, 26, white, 1);
        cvRect(52, 26, 76, 128, white, 1);
        for (i = 0; i < 34; i++) cvEll((float)(i * 37 % 124 + 2), (float)(i * 11 % 22 + 3), 1.8f, 3, black, 1, 0.3f);
        for (i = 0; i < 9; i++) cvEll(64 + (i & 1 ? 5.0f : -5.0f), 32.0f + i * 11, 1.8f, 3, black, 1, 0.3f);
        cvCurve(22, 22, 64, 78, 106, 22, 3, gold, 1);
        cvEll(64, 54, 8, 8, gold, 1, 0.1f); cvEll(64, 54, 4, 4, rgb(30, 90, 200), 1, 0.2f);
        cvBand(102, 7, gold);
        break;
    case T_QUEEN:
        cvEll(64, 0, 30, 26, skin, 1, 0.05f);
        cvCurve(34, 4, 64, 38, 94, 4, 2.4f, gold, 1);
        for (i = 0; i <= 6; i++) cvEll(44.0f + i * 6.7f, 16 + 9 * sinf(PI * i / 6.0f), 2.6f, 2.6f, white, 1, 0.3f);
        cvEll(64, 33, 4.5f, 6, rgb(210, 30, 60), 1, 0.2f);
        cvBand(74, 9, gold);
        for (i = 0; i < 24; i++) cvEll((float)(i * 29 % 122 + 3), (float)(90 + i * 7 % 34), 1.7f, 1.7f, a, 0.9f, 0.3f);
        break;
    case T_POLICE: case T_GUARD:
        cvRect(62, 0, 66, 100, d, 1); cvButtons(64, 14, 92, 18, silver);
        cvCurve(44, 0, 54, 14, 64, 20, 3, d, 1); cvCurve(84, 0, 74, 14, 64, 20, 3, d, 1);
        cvRect(2, 2, 24, 10, black, 1); cvRect(104, 2, 126, 10, black, 1);
        for (i = 0; i < 2; i++) { cvRect(14 + i * 66, 38, 48 + i * 66, 42, d, 1); cvRect(14 + i * 66, 42, 48 + i * 66, 62, tint(c->top, 0.88f), 1); }
        cvEll(31, 33, 8, 9, silver, 1, 0.15f); cvEll(31, 33, 3.5f, 4, rgb(40, 60, 140), 1, 0.2f);
        if (c->torso == T_POLICE) { cvRect(40, 66, 90, 80, white, 1); cvWord(44, 70, "POLICJA", 1, black); }
        else { cvBand(66, 7, a); cvBand(75, 4, silver); }
        cvBand(100, 10, black); cvRect(56, 99, 72, 111, silver, 1); cvRect(60, 102, 68, 108, black, 1);
        break;
    case T_FIRE:
        cvBand(48, 7, a); cvBand(55, 5, silver); cvBand(60, 7, a);
        cvBand(104, 7, a); cvBand(111, 4, silver);
        cvRect(62, 0, 66, 128, black, 1);
        for (i = 0; i < 4; i++) cvRect(52, 10 + i * 27, 76, 17 + i * 27, tint(silver, 0.7f), 1);
        cvEll(30, 26, 11, 9, rgb(200, 40, 30), 1, 0.15f); cvEll(30, 26, 5, 4, gold, 1, 0.2f);
        break;
    case T_CAMO:
        for (i = 0; i < 90; i++) {
            RGB8 cc = i % 3 == 0 ? rgb(52, 62, 34) : (i % 3 == 1 ? rgb(130, 118, 78) : rgb(60, 48, 32));
            cvEll(hashf(i, 1) * 128, hashf(i, 2) * 128, 5 + hashf(i, 3) * 13, 4 + hashf(i, 4) * 7, cc, 0.92f, 0.1f);
        }
        for (i = 0; i < 2; i++) {
            cvRect(18 + i * 18 * 3, 0, 30 + i * 18 * 3, 88, rgb(62, 66, 42), 0.95f);        /* szelki */
            cvRect(14 + i * 56, 66, 58 + i * 56, 96, rgb(70, 74, 46), 0.97f);               /* ladownice */
            cvRect(14 + i * 56, 66, 58 + i * 56, 72, rgb(48, 52, 32), 1);
        }
        cvBand(100, 9, rgb(48, 50, 32));
        break;
    case T_SAILOR:
        for (y = 20; y < 128; y += 14) cvRect(0, y, 128, y + 6, a, 1);
        for (i = 0; i < 40; i++) { cvRect(64 - 36 + i * 36 / 40 - 8, i, 64 - 36 + i * 36 / 40 + 10, i + 1, a, 1);
                                   cvRect(64 + 36 - i * 36 / 40 - 10, i, 64 + 36 - i * 36 / 40 + 8, i + 1, a, 1); }
        cvCurve(36, 2, 50, 22, 64, 40, 1.2f, white, 1); cvCurve(92, 2, 78, 22, 64, 40, 1.2f, white, 1);
        cvEll(64, 48, 7, 10, black, 1, 0.1f);
        break;
    case T_PILOT:
        for (i = 0; i < 24; i++) cvRect(64 - 14 + i / 2, i, 64 + 14 - i / 2, i + 1, rgb(215, 218, 224), 1);
        cvRect(59, 6, 69, 82, black, 1); cvRect(58, 52, 70, 55, gold, 1);
        for (i = 0; i < 4; i++) { cvRect(3, 3 + i * 6, 27, 6 + i * 6, gold, 1); cvRect(101, 3 + i * 6, 125, 6 + i * 6, gold, 1); }
        cvCurve(18, 38, 30, 33, 42, 38, 3, gold, 1); cvEll(30, 40, 4, 4, gold, 1, 0.1f);
        cvRect(82, 38, 108, 56, d, 0.6f); cvBand(104, 8, rgb(25, 30, 50));
        break;
    case T_COAT:
        for (i = 0; i < 52; i++) cvRect(64 - 20 + i * 20 / 52, i, 64 + 20 - i * 20 / 52, i + 1, rgb(90, 140, 190), 1);
        cvCurve(42, 0, 46, 34, 64, 54, 2.2f, d, 1); cvCurve(86, 0, 82, 34, 64, 54, 2.2f, d, 1);
        cvRect(63, 52, 65, 128, d, 1); cvButtons(58, 64, 112, 18, silver);
        cvCurve(40, 2, 36, 60, 58, 66, 2.4f, black, 1); cvCurve(88, 2, 92, 50, 84, 62, 2.4f, black, 1);
        cvEll(60, 68, 7, 7, silver, 1, 0.1f);
        cvRect(80, 74, 108, 78, d, 1); cvRect(88, 62, 91, 76, rgb(40, 60, 160), 1); cvRect(94, 64, 97, 76, rgb(190, 40, 40), 1);
        break;
    case T_SCRUBS:
        for (i = 0; i < 34; i++) cvRect(64 - 18 + i * 18 / 34, i, 64 + 18 - i * 18 / 34, i + 1, skin, 1);
        cvCurve(45, 0, 54, 20, 64, 36, 2, d, 1); cvCurve(83, 0, 74, 20, 64, 36, 2, d, 1);
        cvRect(22, 78, 56, 104, d, 0.6f); cvRect(72, 78, 106, 104, d, 0.6f);
        cvRect(86, 34, 104, 52, white, 1); cvRect(93, 37, 97, 49, rgb(40, 160, 90), 1); cvRect(89, 41, 101, 45, rgb(40, 160, 90), 1);
        break;
    case T_MEDIC:
        cvRect(62, 0, 66, 128, black, 0.8f);
        cvBand(56, 6, a); cvBand(66, 6, a); cvBand(108, 6, a);
        cvRect(24, 20, 44, 40, white, 1); cvRect(31, 23, 37, 37, rgb(30, 80, 190), 1); cvRect(27, 27, 41, 33, rgb(30, 80, 190), 1);
        cvRect(78, 24, 108, 34, white, 1); cvBand(92, 8, black);
        break;
    case T_CHEF:
        cvCurve(40, 0, 52, 16, 64, 20, 2, a, 1); cvCurve(88, 0, 76, 16, 64, 20, 2, a, 1);
        cvCurve(88, 6, 90, 60, 82, 100, 1.4f, d, 1);
        cvButtons(48, 30, 92, 15, a); cvButtons(80, 30, 92, 15, a);
        cvBand(100, 28, rgb(228, 228, 222)); cvBand(99, 4, tint(a, 1.4f));
        break;
    case T_MINER:
        cvRect(62, 0, 66, 100, black, 1);
        cvBand(44, 6, a); cvBand(52, 3, silver); cvBand(98, 10, black);
        for (i = 0; i < 5; i++) cvRect(8 + i * 26, 96, 22 + i * 26, 112, rgb(70, 60, 40), 1);
        for (i = 0; i < 22; i++) cvEll(hashf(i, 5) * 128, hashf(i, 6) * 128, 6 + hashf(i, 8) * 12, 5, black, 0.35f, 0.8f);
        break;
    case T_HIVIS:
        cvRect(48, 0, 80, 128, rgb(70, 90, 130), 1);
        cvRect(22, 0, 36, 128, a, 1); cvRect(92, 0, 106, 128, a, 1);
        cvRect(25, 0, 33, 128, silver, 1); cvRect(95, 0, 103, 128, silver, 1);
        cvRect(0, 70, 48, 78, silver, 1); cvRect(80, 70, 128, 78, silver, 1);
        cvButtons(64, 16, 112, 24, silver);
        break;
    case T_ELECTRIC:
        cvRect(61, 0, 67, 128, rgb(70, 76, 88), 1);
        cvRect(0, 0, 128, 18, rgb(60, 64, 72), 1);
        for (i = 0; i < 2; i++) { cvRect(14 + i * 66, 36, 48 + i * 66, 40, a, 1); cvRect(14 + i * 66, 40, 48 + i * 66, 66, d, 1); }
        cvRect(22, 28, 26, 46, rgb(200, 40, 30), 1); cvRect(32, 30, 36, 46, a, 1);
        for (i = 0; i < 9; i++) cvRect(97 - i / 2, 44 + i, 103 - i / 2, 45 + i, a, 1);   /* blyskawica */
        for (i = 0; i < 9; i++) cvRect(98 - i / 2, 52 + i, 101 - i / 2, 53 + i, a, 1);
        cvBand(96, 12, black);
        for (i = 0; i < 4; i++) cvRect(18 + i * 26, 94, 32 + i * 26, 114, rgb(50, 42, 30), 1);
        break;
    case T_PLAID:
        for (x = 0; x < 128; x += 20) { cvRect(x, 0, x + 8, 128, black, 0.32f); cvRect(x + 12, 0, x + 14, 128, white, 0.35f); }
        for (y = 0; y < 128; y += 20) { cvBand(y, 1, white); cvRect(0, y + 2, 128, y + 10, black, 0.3f); }
        cvButtons(64, 12, 68, 18, white);
        cvRect(30, 0, 44, 74, rgb(55, 75, 125), 1); cvRect(84, 0, 98, 74, rgb(55, 75, 125), 1);
        cvRect(30, 70, 98, 128, rgb(55, 75, 125), 1); cvRect(46, 82, 82, 104, rgb(45, 62, 105), 1);
        cvButtons(37, 74, 74, 9, gold); cvButtons(91, 74, 74, 9, gold);
        break;
    case T_POSTMAN:
        cvRect(62, 0, 66, 100, d, 1); cvButtons(64, 16, 90, 18, gold);
        cvBand(0, 7, a);
        for (i = 0; i < 128; i++) cvRect(10 + i * 100 / 128, i, 22 + i * 100 / 128, i + 1, rgb(110, 72, 40), 1);  /* pas torby */
        cvRect(74, 86, 126, 126, rgb(130, 86, 46), 1); cvRect(74, 86, 126, 100, rgb(100, 66, 36), 1);
        cvRect(22, 34, 46, 50, white, 1); cvCurve(22, 34, 34, 46, 46, 34, 1, black, 1);
        break;
    case T_TOGA:
        for (i = 0; i < 48; i++) { cvRect(34 + i * 24 / 48, i, 48 + i * 24 / 48, i + 1, a, 1); cvRect(80 - i * 24 / 48, i, 94 - i * 24 / 48, i + 1, a, 1); }
        cvRect(56, 8, 72, 60, a, 1);
        for (i = 0; i < 5; i++) cvCurve(56.0f + i * 4, 18, 57.0f + i * 4, 40, 55.0f + i * 4.6f, 60, 0.7f, tint(a, 0.6f), 1);
        for (i = 0; i <= 12; i++) cvEll(18 + i * 7.7f, 12 + 62 * sinf(PI * i / 12.0f), 3.5f, 3.5f, gold, 1, 0.2f);
        cvEll(64, 82, 11, 11, gold, 1, 0.1f); cvEll(64, 82, 6, 6, tint(gold, 0.7f), 1, 0.2f);
        break;
    case T_NUN:
        cvEll(64, -6, 46, 40, a, 1, 0.03f);
        cvCurve(46, 34, 56, 58, 64, 62, 0.8f, black, 1); cvCurve(82, 34, 72, 58, 64, 62, 0.8f, black, 1);
        cvRect(61, 52, 67, 84, silver, 1); cvRect(54, 59, 74, 65, silver, 1);
        cvBand(98, 5, rgb(120, 100, 70));
        break;
    case T_SPACE:
        for (y = 20; y < 128; y += 26) cvBand(y, 2, d);
        cvRect(34, 36, 94, 74, rgb(150, 158, 170), 1); cvRect(40, 42, 66, 58, rgb(40, 60, 70), 1);
        for (i = 0; i < 3; i++) cvEll(74.0f + i * 7, 46, 2.6f, 2.6f, i == 0 ? rgb(220, 50, 40) : (i == 1 ? gold : rgb(60, 190, 90)), 1, 0.1f);
        cvButtons(48, 66, 66, 9, silver); cvButtons(80, 66, 66, 9, silver);
        cvEll(24, 18, 11, 11, a, 1, 0.05f); cvEll(24, 18, 4, 4, white, 1, 0.1f);
        cvCurve(40, 72, 30, 100, 54, 112, 3, a, 1); cvCurve(88, 72, 100, 96, 76, 112, 3, rgb(200, 60, 40), 1);
        cvBand(110, 8, a);
        break;
    case T_CLOWN:
        for (i = 0; i < 22; i++)
            cvEll((float)(i * 47 % 124 + 2), (float)(i * 31 % 120 + 4), 9, 9, i % 3 == 0 ? a : (i % 3 == 1 ? rgb(40, 90, 200) : rgb(50, 170, 90)), 1, 0.05f);
        for (i = 0; i < 7; i++) cvEll(10.0f + i * 18, 4, 11, 13, white, 1, 0.1f);
        cvEll(64, 46, 11, 11, a, 1, 0.1f); cvEll(64, 78, 11, 11, a, 1, 0.1f); cvEll(64, 110, 11, 11, a, 1, 0.1f);
        break;
    case T_SWEEP:
        cvCurve(36, 0, 46, 30, 62, 48, 3, tint(c->top, 2.2f), 1); cvCurve(92, 0, 82, 30, 66, 48, 3, tint(c->top, 2.2f), 1);
        cvButtons(48, 44, 96, 17, gold); cvButtons(80, 44, 96, 17, gold);
        cvBand(98, 9, rgb(90, 80, 60)); cvRect(54, 96, 74, 110, gold, 1);
        for (i = 0; i < 40; i++) cvEll(14 + (float)(i % 8) * 1.2f + (i / 8) * 1.0f, 20.0f + i * 2, 5, 5, black, 1, 0.3f);  /* zwinieta lina */
        break;
    case T_DIY:                                                 /* koszulka majsterkowicza: slonce z piorunem, kieszen z narzedziami */
        cvCurve(46, 0, 64, 18, 82, 0, 4, d, 1);
        for (i = 0; i < 8; i++) { float u = i * PI / 4; cvCurve(64 + cosf(u) * 22, 48 + sinf(u) * 22, 64 + cosf(u) * 26, 48 + sinf(u) * 26, 64 + cosf(u) * 31, 48 + sinf(u) * 31, 3.5f, a, 1); }
        cvEll(64, 48, 18, 18, a, 1, 0.05f);
        cvCurve(69, 32, 64, 40, 58, 49, 4, black, 1); cvCurve(58, 49, 64, 49, 70, 48, 4, black, 1); cvCurve(70, 48, 64, 57, 58, 66, 3, black, 1);   /* piorun */
        cvRect(82, 72, 108, 100, tint(c->top, 0.84f), 1); cvRect(82, 72, 108, 74, d, 1);
        cvRect(87, 62, 90, 74, rgb(214, 40, 40), 1); cvRect(94, 58, 97, 74, rgb(40, 90, 200), 1); cvRect(101, 65, 104, 74, black, 1);   /* wkretaki */
        cvBand(108, 11, rgb(110, 74, 40)); cvRect(58, 107, 70, 120, silver, 1); cvRect(22, 104, 42, 126, rgb(92, 62, 34), 1);          /* pas z sakwa */
        break;
    case T_SHIRT:                                               /* koszula z kolnierzykiem */
        cvEll(64, 0, 13, 14, skin, 1, 0.05f);
        cvCurve(46, 0, 50, 20, 63, 17, 5, l, 1); cvCurve(82, 0, 78, 20, 65, 17, 5, l, 1);
        cvRect(62, 17, 66, 108, d, 1); cvButtons(64, 26, 96, 16, white);
        cvRect(24, 40, 46, 42, d, 1); cvRect(24, 42, 25, 62, d, 1); cvRect(45, 42, 46, 62, d, 1); cvRect(24, 62, 46, 63, d, 1);
        cvBand(108, 7, black); cvRect(58, 107, 70, 116, silver, 1);
        break;
    case T_KEBAB:                                               /* biala koszulka z narysowanym kebabem */
        cvCurve(48, 0, 64, 18, 80, 0, 3, d, 1);
        for (i = 0; i < 40; i++) cvCurve(44, 62, 64, 62, 84 - i * 0.2f, 62, 1, rgb(214, 164, 92), 0);
        cvEll(64, 74, 24, 30, rgb(222, 172, 96), 1, 0.05f);                       /* pita */
        cvRect(36, 40, 92, 66, c->top, 1);
        for (i = 0; i < 9; i++) cvEll(46.0f + i * 4.6f, 62.0f - (i % 3) * 5, 7, 6, rgb(120, 66, 34), 1, 0.1f);   /* mieso */
        for (i = 0; i < 6; i++) cvEll(47.0f + i * 7, 66.0f - (i & 1) * 4, 6, 3.5f, rgb(90, 170, 50), 1, 0.15f);  /* salata */
        for (i = 0; i < 3; i++) cvEll(51.0f + i * 13, 56.0f + (i & 1) * 4, 4.5f, 4.5f, rgb(214, 44, 34), 1, 0.1f); /* pomidor */
        cvCurve(48, 54, 56, 44, 66, 52, 2, rgb(150, 80, 150), 1); cvCurve(66, 50, 76, 42, 82, 54, 2, rgb(150, 80, 150), 1);
        cvCurve(44, 66, 64, 58, 84, 66, 2.5f, rgb(240, 236, 220), 1);             /* sos */
        cvCurve(40, 68, 64, 74, 88, 68, 2, rgb(170, 120, 60), 1);
        cvCurve(40, 68, 42, 100, 64, 104, 2, rgb(170, 120, 60), 1); cvCurve(88, 68, 86, 100, 64, 104, 2, rgb(170, 120, 60), 1);
        break;
    case T_TEE:                                                 /* zwykla koszulka */
        cvCurve(46, 0, 64, 20, 82, 0, 4, l, 1);
        cvRect(26, 46, 102, 48, a, 0.5f);
        cvBand(110, 6, black);
        break;
    case T_PAULDRON:                                            /* koszulka, pas naramiennika i lancuch z krzyzem */
        cvCurve(46, 0, 64, 18, 82, 0, 4, d, 1);
        cvCurve(104, 4, 70, 54, 22, 108, 8, rgb(110, 74, 40), 1);                 /* rzemien */
        cvCurve(40, 2, 44, 44, 64, 58, 3, gold, 1); cvCurve(88, 2, 84, 44, 64, 58, 3, gold, 1);
        cvBand(108, 8, rgb(110, 74, 40)); cvRect(56, 106, 72, 118, gold, 1);
        break;
    case T_OVERALL:                                             /* kombinezon roboczy */
        cvRect(62, 0, 66, 128, d, 1); cvButtons(64, 14, 60, 15, silver);
        cvCurve(40, 0, 52, 20, 62, 22, 4, l, 1); cvCurve(88, 0, 76, 20, 66, 22, 4, l, 1);
        cvRect(14, 38, 46, 42, a, 1); cvRect(14, 42, 46, 62, tint(c->top, 0.86f), 1);
        cvRect(24, 28, 28, 46, silver, 1); cvEll(26, 27, 5, 5, silver, 1, 0.1f); cvEll(26, 23, 2.5f, 3, c->top, 1, 0.1f);
        cvBand(78, 6, a); cvBand(102, 9, black);
        for (i = 0; i < 9; i++) cvEll((float)(18 + i * 41 % 96), (float)(64 + i * 23 % 56), 5.0f + i % 3 * 2, 4, black, 0.4f, 0.8f);
        break;
    case T_HOODIE:                                              /* bluza programisty z ">_" */
        cvCurve(30, 0, 40, 34, 64, 36, 6, d, 1); cvCurve(98, 0, 88, 34, 64, 36, 6, d, 1);
        cvCurve(54, 32, 52, 52, 54, 70, 1.4f, white, 1); cvCurve(74, 32, 76, 52, 74, 70, 1.4f, white, 1);
        cvCurve(40, 52, 48, 58, 56, 62, 3, a, 1); cvCurve(56, 62, 48, 66, 40, 72, 3, a, 1);
        cvRect(66, 70, 90, 76, a, 1);
        cvCurve(24, 126, 34, 90, 64, 90, 1.4f, black, 1); cvCurve(104, 126, 94, 90, 64, 90, 1.4f, black, 1);
        break;
    case T_SUIT:                                                /* ciemny garnitur, biala koszula, krwisty krawat */
        for (i = 0; i < 74; i++) cvRect(64 - 23 + i * 22 / 74, i, 64 + 23 - i * 22 / 74, i + 1, white, 1);
        cvCurve(41, 0, 44, 30, 62, 74, 6, tint(c->top, 1.9f), 1); cvCurve(87, 0, 84, 30, 66, 74, 6, tint(c->top, 1.9f), 1);   /* klapy */
        cvCurve(50, 0, 56, 12, 63, 14, 4, rgb(214, 214, 210), 1); cvCurve(78, 0, 72, 12, 65, 14, 4, rgb(214, 214, 210), 1); /* kolnierzyk */
        cvRect(59, 10, 69, 20, tint(a, 0.8f), 1);                                                       /* wezel */
        for (i = 20; i < 82; i++) { int w = i < 72 ? 4 + (i - 20) * 4 / 52 : 8 - (i - 72) * 8 / 10; cvRect(64 - w, i, 64 + w, i + 1, a, 1); }
        for (i = 26; i < 70; i += 12) cvCurve(58, (float)i + 6, 64, (float)i + 3, 70, (float)i, 1.2f, tint(a, 1.5f), 1);
        cvRect(23, 40, 40, 43, white, 1);                                                               /* poszetka */
        cvButtons(64, 90, 112, 16, rgb(70, 70, 78));
        cvRect(20, 94, 44, 96, d, 1); cvRect(84, 94, 108, 96, d, 1);
        break;
    case T_SNIPER: {                                            /* czarna koszulka: wlasny wzor - karabin snajperski i celownik */
        RGB8 red = rgb(214, 40, 40);
        cvCurve(46, 0, 64, 20, 82, 0, 4, l, 1);
        for (i = 0; i < 64; i++) {                                                                       /* kolko celownika */
            float u = i * PI / 32;
            cvEll(64 + cosf(u) * 30, 42 + sinf(u) * 30, 1.8f, 1.8f, red, 1, 0.2f);
        }
        cvRect(63, 4, 65, 26, red, 1); cvRect(63, 60, 65, 80, red, 1); cvRect(26, 41, 40, 43, red, 1); cvRect(90, 41, 102, 43, red, 1);
        cvRect(16, 42, 40, 52, a, 1); cvRect(16, 52, 24, 60, a, 1);                                      /* kolba */
        cvRect(40, 40, 76, 49, a, 1); cvRect(52, 49, 58, 62, a, 1); cvRect(66, 49, 71, 57, a, 1);        /* komora, chwyt, magazynek */
        cvRect(76, 42, 112, 45, a, 1); cvRect(106, 41, 114, 46, a, 1);                                   /* lufa */
        cvRect(44, 30, 74, 36, a, 1); cvRect(40, 28, 46, 38, a, 1); cvRect(72, 29, 78, 37, a, 1); cvRect(52, 36, 55, 40, a, 1); cvRect(64, 36, 67, 40, a, 1);  /* luneta */
        break; }
    case T_LEATHER:                                             /* skorzana kurtka */
        for (i = 0; i < 70; i++) cvRect(64 - 20 + i * 20 / 70, i, 64 + 20 - i * 20 / 70, i + 1, rgb(110, 112, 120), 1);
        cvCurve(40, 0, 36, 30, 52, 38, 5, tint(c->top, 1.7f), 1); cvCurve(88, 0, 92, 30, 76, 38, 5, tint(c->top, 1.7f), 1);
        cvRect(63, 70, 65, 128, a, 1);
        cvCurve(20, 40, 24, 80, 20, 120, 2, tint(c->top, 1.9f), 0.7f);
        cvCurve(30, 86, 40, 82, 50, 78, 1.4f, a, 1); cvCurve(98, 86, 88, 82, 78, 78, 1.4f, a, 1);
        cvBand(108, 10, black); cvRect(56, 107, 72, 119, a, 1); cvRect(60, 110, 68, 116, black, 1);
        break;
    case T_PARTY:                                               /* stroj roboczy: gorset sznurowany, gola talia, rozpiete futerko, obroza */
        cvRect(40, 0, 88, 128, skin, 1);
        cvRect(42, 30, 86, 98, rgb(26, 20, 26), 1);                                              /* gorset */
        cvEll(53, 31, 11, 7, rgb(26, 20, 26), 1, 0.05f); cvEll(75, 31, 11, 7, rgb(26, 20, 26), 1, 0.05f);
        for (i = 0; i < 6; i++) { cvCurve(57, 42 + i * 9, 64, 47 + i * 9, 71, 51 + i * 9, 1.8f, rgb(228, 36, 66), 1); cvCurve(71, 42 + i * 9, 64, 47 + i * 9, 57, 51 + i * 9, 1.8f, rgb(228, 36, 66), 1); }
        cvRect(42, 96, 86, 99, rgb(228, 36, 66), 1);
        cvEll(64, 110, 2.6f, 2.6f, gold, 1, 0.1f);                                               /* kolczyk w pepku */
        for (i = 0; i < 300; i++) {
            float fx = (i & 1 ? 2 : 90) + hashf(i, 41) * 36, fy = hashf(i, 42) * 92;
            cvEll(fx, fy, 4, 4, tint(c->top, 0.85f + 0.35f * hashf(i, 43)), 0.9f, 0.6f);
        }
        cvRect(50, 0, 78, 4, rgb(26, 20, 26), 1); cvEll(64, 6, 2.6f, 3.4f, gold, 1, 0.1f);       /* obroza */
        cvBand(117, 8, gold);
        break;
    case T_SANTA:
        cvRect(56, 0, 72, 128, a, 1); cvBand(0, 12, a); cvBand(116, 12, a);
        cvButtons(64, 26, 80, 18, gold);
        cvBand(90, 16, black); cvRect(50, 87, 78, 109, gold, 1); cvRect(57, 92, 71, 104, black, 1);
        break;
    case T_BAKER:
        cvCurve(40, 0, 46, 20, 44, 40, 3, c->accent, 1); cvCurve(88, 0, 82, 20, 84, 40, 3, c->accent, 1);
        cvRect(32, 40, 96, 128, a, 1);
        cvRect(44, 76, 84, 100, tint(a, 0.9f), 1);
        cvButtons(64, 10, 34, 12, rgb(150, 110, 70));
        for (i = 0; i < 18; i++) cvEll(24 + hashf(i, 51) * 80, 40 + hashf(i, 52) * 84, 3 + hashf(i, 53) * 8, 3 + hashf(i, 54) * 5, white, 0.75f, 0.9f);
        cvEll(78, 62, 9, 6, rgb(190, 130, 60), 1, 0.2f);
        break;
    case T_BEE:
        cvRect(62, 0, 66, 128, rgb(130, 124, 100), 1);
        cvBand(98, 8, rgb(150, 130, 80));
        for (i = 0; i < 2; i++) cvRect(18 + i * 60, 62, 50 + i * 60, 90, tint(c->top, 0.9f), 1);
        cvEll(30, 32, 10, 8, a, 1, 0.1f); cvRect(26, 24, 29, 40, black, 1); cvRect(33, 24, 36, 40, black, 1);
        cvEll(25, 24, 5, 4, white, 0.9f, 0.3f); cvEll(36, 24, 5, 4, white, 0.9f, 0.3f);
        break;
    case T_PAINTER:
        cvRect(0, 0, 128, 40, rgb(222, 224, 226), 1);
        cvRect(28, 0, 40, 56, c->top, 1); cvRect(88, 0, 100, 56, c->top, 1); cvRect(28, 40, 100, 128, c->top, 1);
        cvRect(46, 54, 82, 76, tint(c->top, 0.9f), 1);
        cvButtons(34, 52, 52, 9, silver); cvButtons(94, 52, 52, 9, silver);
        for (i = 0; i < 24; i++) {
            RGB8 pc = i % 4 == 0 ? a : i % 4 == 1 ? rgb(220, 60, 50) : i % 4 == 2 ? rgb(240, 190, 30) : rgb(60, 170, 90);
            cvEll(20 + hashf(i, 61) * 88, 40 + hashf(i, 62) * 84, 2 + hashf(i, 63) * 7, 2 + hashf(i, 64) * 6, pc, 0.92f, 0.2f);
        }
        break;
    case T_GI:
        for (i = 0; i < 40; i++) cvRect(64 - 18 + i * 18 / 40, i, 64 + 18 - i * 18 / 40, i + 1, skin, 1);
        cvCurve(40, 0, 56, 50, 88, 96, 4, tint(c->top, 0.82f), 1); cvCurve(88, 0, 76, 34, 58, 50, 4, tint(c->top, 0.82f), 1);
        cvBand(92, 12, black); cvRect(58, 90, 70, 106, black, 1);
        cvCurve(62, 102, 54, 114, 50, 128, 3.5f, black, 1); cvCurve(66, 102, 74, 114, 78, 128, 3.5f, black, 1);
        cvEll(94, 34, 9, 9, a, 1, 0.1f);
        break;
    case T_TENNIS:
        for (i = 0; i < 30; i++) cvRect(64 - 14 + i * 14 / 30, i, 64 + 14 - i * 14 / 30, i + 1, skin, 1);
        cvCurve(40, 0, 52, 18, 64, 30, 3.5f, a, 1); cvCurve(88, 0, 76, 18, 64, 30, 3.5f, a, 1);
        cvButtons(64, 38, 56, 9, silver);
        cvBand(66, 6, a); cvBand(75, 3, rgb(30, 60, 140));
        cvEll(96, 40, 8, 8, rgb(210, 230, 60), 1, 0.1f); cvCurve(90, 36, 96, 42, 102, 36, 0.8f, white, 1);
        cvBand(100, 4, d);
        break;
    case T_KUBE:                                                /* bluza administratora: kolo sterowe klastra, kangurka */
        cvCurve(30, 0, 40, 34, 64, 36, 6, d, 1); cvCurve(98, 0, 88, 34, 64, 36, 6, d, 1);
        cvCurve(54, 32, 52, 50, 54, 66, 1.4f, white, 1); cvCurve(74, 32, 76, 50, 74, 66, 1.4f, white, 1);
        cvEll(64, 84, 15, 15, a, 1, 0.05f); cvEll(64, 84, 11, 11, c->top, 1, 0.05f);
        for (i = 0; i < 7; i++) { float u = i * 2 * PI / 7; cvCurve(64, 84, 64 + cosf(u) * 9, 84 + sinf(u) * 9, 64 + cosf(u) * 16, 84 + sinf(u) * 16, 2.4f, a, 1); }
        cvEll(64, 84, 4, 4, a, 1, 0.05f);
        cvCurve(24, 126, 34, 106, 64, 106, 1.4f, black, 1); cvCurve(104, 126, 94, 106, 64, 106, 1.4f, black, 1);
        break;
    case T_VEST:                                                /* kamizelka z dzianiny na koszuli, sigma na piersi */
        cvRect(26, 0, 102, 128, a, 1);
        for (i = 0; i < 44; i++) cvRect(64 - 20 + i * 20 / 44, i, 64 + 20 - i * 20 / 44, i + 1, c->top, 1);
        cvCurve(44, 0, 50, 30, 64, 44, 2, d, 1); cvCurve(84, 0, 78, 30, 64, 44, 2, d, 1);
        for (x = -100; x < 140; x += 18) for (y = 50; y < 128; y++) {
            int px = x + y, qx = x + 128 - y;
            if (px >= 28 && px <= 100) cvRect(px, y, px + 1, y + 1, tint(a, 0.72f), 0.55f);
            if (qx >= 28 && qx <= 100) cvRect(qx, y, qx + 1, y + 1, tint(a, 1.3f), 0.4f);
        }
        cvRect(42, 56, 86, 88, a, 1);
        cvCurve(72, 60, 54, 60, 54, 60, 2, rgb(236, 228, 200), 1); cvCurve(54, 60, 64, 72, 54, 84, 2, rgb(236, 228, 200), 1);
        cvCurve(54, 84, 72, 84, 72, 84, 2, rgb(236, 228, 200), 1); cvCurve(72, 60, 72, 64, 72, 64, 2, rgb(236, 228, 200), 1);
        cvCurve(72, 84, 72, 79, 72, 79, 2, rgb(236, 228, 200), 1);
        cvRect(14, 0, 26, 128, c->top, 1); cvRect(102, 0, 114, 128, c->top, 1);
        break;
    case T_BLAZER:                                              /* zakiet, bluzka, smycz z identyfikatorem prasowym, lapka na klapie */
        for (i = 0; i < 58; i++) cvRect(64 - 16 + i * 16 / 58, i, 64 + 16 - i * 16 / 58, i + 1, white, 1);
        cvCurve(40, 0, 44, 34, 62, 60, 3, d, 1); cvCurve(88, 0, 84, 34, 66, 60, 3, d, 1);
        cvCurve(64, 60, 64, 94, 64, 128, 1.4f, d, 1); cvEll(62, 72, 3, 3, silver, 1, 0.1f);
        cvCurve(50, 0, 52, 50, 64, 76, 1.8f, rgb(200, 50, 60), 1); cvCurve(78, 0, 76, 50, 64, 76, 1.8f, rgb(200, 50, 60), 1);
        cvRect(55, 76, 73, 100, white, 1); cvRect(55, 76, 73, 80, rgb(200, 50, 60), 1);
        cvEll(64, 88, 4, 4, rgb(120, 140, 200), 1, 0.1f); cvRect(58, 94, 70, 95, black, 1); cvRect(60, 97, 68, 98, black, 1);
        cvEll(94, 40, 3.6f, 3, a, 1, 0.1f); cvEll(90, 35, 1.6f, 1.6f, a, 1, 0.1f); cvEll(94, 34, 1.6f, 1.6f, a, 1, 0.1f); cvEll(98, 35, 1.6f, 1.6f, a, 1, 0.1f);
        cvRect(86, 82, 108, 86, d, 1);
        break;
    case T_TESTER:                                              /* koszulka testera: biedronka-bug, zielony ptaszek */
        cvCurve(46, 0, 64, 20, 82, 0, 4, l, 1);
        for (i = -1; i <= 1; i += 2) for (x = 0; x < 3; x++) {
            cvCurve(64 + i * 10, 56 + x * 9, 64 + i * 17, 54 + x * 9, 64 + i * 22, 58 + x * 10, 1.4f, black, 1);
            cvCurve(64 + i * 3, 38, 64 + i * 8, 30, 64 + i * 12, 31, 1.2f, black, 1);
        }
        cvEll(64, 66, 12, 17, a, 1, 0.05f); cvEll(64, 46, 7, 6, black, 1, 0.05f); cvRect(63, 50, 65, 82, black, 1);
        cvEll(58, 62, 3, 3, black, 1, 0.1f); cvEll(70, 72, 3, 3, black, 1, 0.1f); cvEll(58, 76, 2.4f, 2.4f, black, 1, 0.1f);
        cvCurve(86, 96, 92, 106, 106, 84, 4, a, 1);
        cvRect(30, 106, 62, 110, white, 0.75f);
        cvBand(120, 6, black);
        break;
    case T_RUNNER:                                              /* kurtka do biegania: odblaski, suwak, numer startowy */
        cvCurve(34, 0, 64, 18, 94, 0, 6, d, 1);
        cvRect(63, 0, 65, 128, silver, 1);
        cvBand(36, 3, a); cvBand(100, 3, a);
        cvCurve(30, 0, 38, 60, 36, 128, 3, a, 1); cvCurve(98, 0, 90, 60, 92, 128, 3, a, 1);
        cvRect(70, 46, 100, 78, white, 1); cvRect(70, 46, 100, 51, rgb(200, 40, 40), 1);
        cvRect(76, 56, 80, 72, black, 1); cvRect(84, 56, 96, 59, black, 1); cvRect(84, 56, 87, 72, black, 1); cvRect(84, 69, 96, 72, black, 1); cvRect(93, 56, 96, 72, black, 1);
        for (i = 0; i < 4; i++) cvEll(72.0f + (i & 1) * 26, 48.0f + (i >> 1) * 28, 1.2f, 1.2f, silver, 1, 0.1f);
        cvEll(34, 98, 6, 6, silver, 1, 0.1f); cvEll(34, 98, 4.4f, 4.4f, black, 1, 0.1f);
        break;
    case T_PARA:                                                /* kombinezon spadochroniarza: uprzaz, wysokosciomierz */
        cvRect(0, 0, 18, 128, a, 1); cvRect(110, 0, 128, 128, a, 1);
        cvRect(63, 0, 65, 128, d, 1);
        cvCurve(44, 0, 48, 54, 54, 128, 5.5f, black, 1); cvCurve(84, 0, 80, 54, 74, 128, 5.5f, black, 1);
        cvRect(46, 42, 82, 47, black, 1); cvRect(60, 39, 68, 50, silver, 1); cvRect(62, 41, 66, 48, black, 1);
        cvEll(98, 66, 10, 10, silver, 1, 0.05f); cvEll(98, 66, 8, 8, black, 1, 0.05f);
        cvCurve(98, 66, 98, 60, 98, 58, 1.2f, white, 1); cvCurve(98, 66, 102, 68, 104, 69, 1.2f, a, 1);
        cvBand(108, 10, black); cvRect(58, 106, 70, 120, silver, 1);
        cvRect(22, 66, 40, 86, d, 1); cvRect(22, 66, 40, 69, a, 1);
        break;
    case T_DRES:                                                /* sprany dres: biale pasy, plamy, rozpiety suwak */
        cvRect(63, 0, 65, 128, d, 1);
        cvCurve(34, 0, 64, 16, 94, 0, 6, d, 1);
        cvRect(18, 0, 22, 128, white, 0.8f); cvRect(106, 0, 110, 128, white, 0.8f);
        cvEll(82, 68, 10, 7, tint(c->top, 0.55f), 0.55f, 0.3f); cvEll(44, 104, 8, 6, tint(c->top, 0.6f), 0.5f, 0.3f);
        cvEll(58, 40, 5, 4, rgb(150, 120, 60), 0.4f, 0.3f);
        cvRect(84, 88, 108, 92, d, 1); cvRect(20, 88, 44, 92, d, 1);
        cvBand(120, 8, tint(c->top, 0.8f));
        break;
    case T_CARD:                                                /* kardigan na bialej koszuli, znaczek, dlugopis w kieszeni */
        for (i = 0; i < 50; i++) cvRect(64 - 14 + i * 14 / 50, i, 64 + 14 - i * 14 / 50, i + 1, white, 1);
        cvCurve(42, 0, 46, 34, 62, 56, 3, d, 1); cvCurve(86, 0, 82, 34, 66, 56, 3, d, 1);
        cvRect(63, 54, 65, 128, d, 1); cvButtons(60, 62, 120, 14, tint(c->top, 0.6f));
        cvEll(90, 40, 3.6f, 3.6f, gold, 1, 0.1f); cvRect(89, 37, 91, 43, white, 1); cvRect(87, 39, 93, 41, white, 1);
        cvRect(24, 84, 46, 106, tint(c->top, 0.85f), 1); cvRect(30, 78, 32, 92, rgb(200, 40, 40), 1);
        break;
    default: /* T_FOREST */
        cvRect(62, 0, 66, 100, d, 1); cvButtons(64, 16, 90, 18, a);
        for (i = 0; i < 18; i++) { cvRect(40 + i, i, 50 + i, i + 1, l, 1); cvRect(78 - i, i, 88 - i, i + 1, l, 1); }
        for (i = 0; i < 2; i++) { cvRect(14 + i * 66, 42, 48 + i * 66, 66, tint(c->top, 0.85f), 1); cvRect(14 + i * 66, 40, 48 + i * 66, 47, d, 1); }
        cvEll(31, 28, 6, 10, a, 1, 0.15f);
        cvBand(100, 9, rgb(80, 56, 32)); cvRect(56, 99, 72, 110, a, 1);
        break;
    }
    cvNoise(14);
}

static void initCharacters(void)
{
    int i;
    for (i = 0; i < NCHAR; i++) {
        paintFace(&CHARS[i]);
        faceTex[i] = cvUpload(0);
        paintTorso(&CHARS[i]);
        torsoTex[i] = cvUpload(0);
    }
}

/* ------------------------------------------------------------ bryly */
static float lightAt(float nx, float ny, float nz)
{
    float d = nx * 0.35f + ny * 0.70f - nz * 0.62f;
    return 0.58f + 0.46f * (d > 0 ? d : 0);
}
static void colorLit(RGB8 c, float s) { glColor3f(clampf(c.r / 255.0f * s, 0, 1), clampf(c.g / 255.0f * s, 0, 1), clampf(c.b / 255.0f * s, 0, 1)); }

/* ------------------------------------------------------------ pamięć podręczna brył
 * Elipsoidy, rury i pudełka postaci, przedmiotów i rekwizytów mają co klatkę te same parametry (poza nimi ruszają
 * się tylko macierze), więc po drugim takim samym wywołaniu bryła ląduje w liście wyświetlania i dalej jest już
 * tylko wywoływana: ten sam obraz, a procesor nie wysyła co klatkę dziesiątek tysięcy wierzchołków. Bryły, które co
 * klatkę wyglądają inaczej (np. rękaw między ruchomymi punktami), nigdy się nie powtarzają i nie trafiają do pamięci. */
#ifndef STREFA_ANDROID
#define SHAPE_SLOTS 16384
typedef struct { unsigned long long key, seen; GLuint list; } ShapeSlot;
static ShapeSlot shapeSlot[SHAPE_SLOTS];
static unsigned long long shapeKey(int kind, const float *f, int n, RGB8 c, int extra)
{
    unsigned long long h = 1469598103934665603ULL ^ (unsigned long long)kind;
    int i;
    for (i = 0; i < n; i++) { unsigned u; memcpy(&u, &f[i], 4); h = (h ^ u) * 1099511628211ULL; h ^= h >> 29; }
    h = (h ^ ((unsigned long long)c.r | (unsigned long long)c.g << 8 | (unsigned long long)c.b << 16 | (unsigned long long)extra << 24)) * 1099511628211ULL;
    return h ? h : 1;
}
/* 1: narysowane z listy; 2: rysuj teraz i zapisz (trzeba potem SHAPE_END); 0: rysuj zwyczajnie */
static int shapeUse(unsigned long long key)
{
    ShapeSlot *e = &shapeSlot[key % SHAPE_SLOTS];
    if (listBuild || capOn) return 0;
    if (e->list && e->key == key) { glCallList(e->list); return 1; }
    if (e->seen != key) { e->seen = key; return 0; }
    if (e->list) glDeleteLists(e->list, 1); else e->list = glGenLists(1);
    e->key = key;
    glNewList(e->list, GL_COMPILE_AND_EXECUTE);
    return 2;
}
#define SHAPE_END(r) do { if ((r) == 2) glEndList(); } while (0)
#else
#define shapeKey(k, f, n, c, e) 0ULL
#define shapeUse(k) 0
#define SHAPE_END(r) ((void)(r))
#endif

static void ellipsoid(float cx, float cy, float cz, float rx, float ry, float rz, RGB8 c)
{
    int i, j, k, sr;
    if (gunDry) return;
    { float f[6] = { cx, cy, cz, rx, ry, rz }; sr = shapeUse(shapeKey(1, f, 6, c, 0)); }
    if (sr == 1) return;
    if (capOn) {                                     /* zapis dla sladow po kulach */
        capPrim();
        for (j = 0; j < 8; j++)
            for (i = 0; i < 12; i++) {
                V3 q[4];
                for (k = 0; k < 4; k++) {
                    float a = -PI / 2 + PI * (j + (k >> 1)) / 8.0f, b = 2 * PI * (i + (k == 1 || k == 2)) / 12.0f;
                    q[k] = v3(cx + cosf(a) * sinf(b) * rx, cy + sinf(a) * ry, cz - cosf(a) * cosf(b) * rz);
                }
                capQuad(q[0], q[1], q[2], q[3]);
            }
    }
    for (j = 0; j < 8; j++) {
        glBegin(GL_QUAD_STRIP);
        for (i = 0; i <= 12; i++)
            for (k = 0; k < 2; k++) {
                float a = -PI / 2 + PI * (j + k) / 8.0f, b = 2 * PI * i / 12.0f;
                float nx = cosf(a) * sinf(b), ny = sinf(a), nz = -cosf(a) * cosf(b);
                colorLit(c, lightAt(nx, ny, nz));
                glVertex3f(cx + nx * rx, cy + ny * ry, cz + nz * rz);
            }
        glEnd();
    }
    SHAPE_END(sr);
}

/* sciety stozek miedzy dwoma punktami */
static void tube(V3 a, V3 b, float r0, float r1, RGB8 c, int seg)
{
    V3 axis = norm(sub(b, a)), up = fabsf(axis.y) < 0.9f ? v3(0, 1, 0) : v3(1, 0, 0), u, w;
    int i, e, sr;
    if (gunDry) return;
    { float f[8] = { a.x, a.y, a.z, b.x, b.y, b.z, r0, r1 }; sr = shapeUse(shapeKey(2, f, 8, c, seg)); }
    if (sr == 1) return;
    u = norm(v3(up.y * axis.z - up.z * axis.y, up.z * axis.x - up.x * axis.z, up.x * axis.y - up.y * axis.x));
    w = v3(axis.y * u.z - axis.z * u.y, axis.z * u.x - axis.x * u.z, axis.x * u.y - axis.y * u.x);
    if (capOn) {
        capPrim();
        for (i = 0; i < seg; i++) {
            float t0 = 2 * PI * i / seg, t1 = 2 * PI * (i + 1) / seg;
            V3 n0 = add(mul(u, cosf(t0)), mul(w, sinf(t0))), n1 = add(mul(u, cosf(t1)), mul(w, sinf(t1)));
            capQuad(add(a, mul(n0, r0)), add(b, mul(n0, r1)), add(b, mul(n1, r1)), add(a, mul(n1, r0)));
            capTri(a, add(a, mul(n0, r0)), add(a, mul(n1, r0)));
            capTri(b, add(b, mul(n1, r1)), add(b, mul(n0, r1)));
        }
    }
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= seg; i++) {
        float t = 2 * PI * i / seg;
        V3 n = add(mul(u, cosf(t)), mul(w, sinf(t)));
        V3 p = add(a, mul(n, r0)), q = add(b, mul(n, r1));
        colorLit(c, lightAt(n.x, n.y, n.z));
        glVertex3f(p.x, p.y, p.z);
        glVertex3f(q.x, q.y, q.z);
    }
    glEnd();
    for (e = 0; e < 2; e++) {
        V3 o = e ? b : a;
        float r = e ? r1 : r0, s = e ? 1.0f : -1.0f;
        glBegin(GL_TRIANGLE_FAN);
        colorLit(c, lightAt(axis.x * s, axis.y * s, axis.z * s));
        glVertex3f(o.x, o.y, o.z);
        for (i = 0; i <= seg; i++) {
            float t = 2 * PI * i / seg;
            V3 p = add(o, mul(add(mul(u, cosf(t)), mul(w, sinf(t))), r));
            glVertex3f(p.x, p.y, p.z);
        }
        glEnd();
    }
    SHAPE_END(sr);
}

static void sbox(float x, float y, float z, float w, float h, float d, RGB8 c)
{
    float x0 = x - w / 2, x1 = x + w / 2, y0 = y - h / 2, y1 = y + h / 2, z0 = z - d / 2, z1 = z + d / 2;
    int sr;
    if (gunDry) return;
    { float f[6] = { x, y, z, w, h, d }; sr = shapeUse(shapeKey(3, f, 6, c, 0)); }
    if (sr == 1) return;
    capBox(x0, y0, z0, x1, y1, z1);
    glBegin(GL_QUADS);
    colorLit(c, lightAt(0, 1, 0));  glVertex3f(x0, y1, z0); glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0);
    colorLit(c, lightAt(0, -1, 0)); glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0); glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);
    colorLit(c, lightAt(0, 0, 1));  glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
    colorLit(c, lightAt(0, 0, -1)); glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
    colorLit(c, lightAt(1, 0, 0));  glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
    colorLit(c, lightAt(-1, 0, 0)); glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
    glEnd();
    SHAPE_END(sr);
}

#define HEAD_Y 1.655f
static void headVertex(const CharDef *c, float lat, float lon, int textured)
{
    float nx = cosf(lat) * sinf(lon), ny = sinf(lat), nz = -cosf(lat) * cosf(lon);
    float jaw = ny < 0 ? 1.0f + ny * 0.22f : 1.0f;      /* zwezenie ku brodzie */
    float s = lightAt(nx, ny, nz);
    if (textured) {
        s = clampf(s * 1.05f, 0, 1);
        glColor3f(s, s, s);
        glTexCoord2f(0.5f - nx * 0.5f, 0.5f - ny * 0.5f);
    } else {
        RGB8 back = c->hairStyle == HS_BALD || (c->hairStyle == HS_SIDES && ny > 0.25f) ? c->skin : c->hair;
        colorLit(back, s);
    }
    glVertex3f(nx * 0.145f * jaw, HEAD_Y + ny * 0.19f, nz * 0.155f * jaw);
}

#ifdef R2_BUILD
static int drawFaceHD(int id);                   /* twarz.h: glowa 2.0 (rzezbiona, oczy, wlosy) */
#endif
static void drawHead(int id)
{
    const CharDef *c = &CHARS[id];
    RGB8 skin = c->extra == 2 ? rgb(244, 242, 238) : c->skin;
    int i, j, pass;
#ifdef R2_BUILD
    if (r2Hd && drawFaceHD(id)) return;
#endif
    for (pass = 0; pass < 2; pass++) {      /* 0: przod z twarza, 1: tyl */
        if (pass == 0) { glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, faceTex[id]); }
        for (j = 0; j < 14; j++) {
            float a0 = -PI / 2 + PI * j / 14.0f, a1 = -PI / 2 + PI * (j + 1) / 14.0f;
            glBegin(GL_QUAD_STRIP);
            for (i = 0; i <= 10; i++) {
                float lon = (pass == 0 ? -PI * 0.55f : PI * 0.45f) + (pass == 0 ? PI * 1.1f : PI * 1.1f) * i / 10.0f;
                if (pass == 1) lon = PI * 0.55f + PI * 0.9f * i / 10.0f;
                headVertex(c, a0, lon, pass == 0);
                headVertex(c, a1, lon, pass == 0);
            }
            glEnd();
        }
        if (pass == 0) glDisable(GL_TEXTURE_2D);
    }
    ellipsoid(0, HEAD_Y - 0.022f, -0.150f, 0.019f, 0.036f, 0.022f, c->extra == 2 ? rgb(220, 25, 40) : tint(skin, 0.98f));  /* nos */
    if (c->extra == 2) ellipsoid(0, HEAD_Y - 0.025f, -0.162f, 0.034f, 0.034f, 0.034f, rgb(225, 25, 40));
    if (c->hat != H_VEIL && c->hairStyle != HS_LONG) {
        ellipsoid(-0.146f, HEAD_Y, 0.005f, 0.018f, 0.040f, 0.028f, skin);
        ellipsoid(0.146f, HEAD_Y, 0.005f, 0.018f, 0.040f, 0.028f, skin);
    }
    if (c->hairStyle == HS_LONG) {
        ellipsoid(0, HEAD_Y - 0.06f, 0.075f, 0.165f, 0.22f, 0.095f, c->hair);
        ellipsoid(-0.138f, HEAD_Y - 0.09f, 0.025f, 0.040f, 0.15f, 0.055f, c->hair);
        ellipsoid(0.138f, HEAD_Y - 0.09f, 0.025f, 0.040f, 0.15f, 0.055f, c->hair);
    }
    if (c->hairStyle == HS_SHORT || c->hairStyle == HS_LONG || c->hairStyle == HS_CROWN) ellipsoid(0, HEAD_Y + 0.10f, 0.022f, 0.140f, 0.105f, 0.135f, c->hair);
    if (c->hairStyle == HS_CROWN) ellipsoid(0, HEAD_Y + 0.189f, 0.032f, 0.090f, 0.026f, 0.088f, tint(skin, 1.03f));
    if (c->beard == BE_LONG) ellipsoid(0, HEAD_Y - 0.19f, -0.085f, 0.075f, 0.10f, 0.045f, tint(c->hair, 0.95f));
}

static void drawHat(int id)
{
    const CharDef *c = &CHARS[id];
    RGB8 gold = rgb(228, 188, 55), black = rgb(22, 22, 26), white = rgb(242, 242, 238), a = c->accent;
    float y = HEAD_Y + 0.13f;     /* linia czola */
    int i;
    switch (c->hat) {
    case H_ZUCCHETTO:
        ellipsoid(0, HEAD_Y + 0.155f, 0.012f, 0.108f, 0.058f, 0.112f, white);
        break;
    case H_MITRE:
        for (i = 0; i < 2; i++) {
            float z = i ? 0.055f : -0.075f, s = i ? 1.0f : -1.0f;
            RGB8 m = rgb(240, 232, 210);
            glBegin(GL_POLYGON);
            colorLit(m, lightAt(0, 0.2f, s));
            glVertex3f(-0.125f, y + 0.015f, z); glVertex3f(0.125f, y + 0.015f, z); glVertex3f(0.135f, y + 0.19f, z);
            glVertex3f(0, y + 0.34f, z * 0.2f); glVertex3f(-0.135f, y + 0.19f, z);
            glEnd();
        }
        tube(v3(0, y - 0.005f, -0.005f), v3(0, y + 0.06f, -0.005f), 0.135f, 0.130f, gold, 14);
        sbox(0, y + 0.15f, -0.078f, 0.030f, 0.17f, 0.012f, gold);
        sbox(0, y + 0.17f, -0.080f, 0.115f, 0.030f, 0.012f, gold);
        break;
    case H_CROWN: case H_TIARA: {
        float r = c->hat == H_CROWN ? 0.125f : 0.105f, h = c->hat == H_CROWN ? 0.075f : 0.035f, base = c->hat == H_CROWN ? y + 0.035f : y + 0.055f;
        tube(v3(0, base, 0), v3(0, base + h, 0), r, r * 1.08f, gold, 16);
        for (i = 0; i < 8; i++) {
            float t = 2 * PI * i / 8.0f, px = sinf(t) * r, pz = -cosf(t) * r;
            float tall = c->hat == H_CROWN ? 0.065f : (i == 0 ? 0.075f : 0.035f);
            tube(v3(px, base + h, pz), v3(px * 1.08f, base + h + tall, pz * 1.08f), 0.022f, 0.003f, gold, 6);
            ellipsoid(px * 1.08f, base + h + tall, pz * 1.08f, 0.012f, 0.012f, 0.012f, c->hat == H_CROWN ? rgb(190, 20, 45) : white);
            ellipsoid(px * 1.05f, base + h * 0.5f, pz * 1.05f, 0.014f, 0.014f, 0.014f, i & 1 ? rgb(40, 90, 210) : rgb(200, 25, 50));
        }
        break; }
    case H_POLICE: case H_GUARD: case H_PILOT: case H_POSTMAN: {
        RGB8 cap = c->hat == H_PILOT ? rgb(240, 240, 244) : c->hat == H_GUARD ? rgb(35, 42, 58) : tint(c->top, 0.85f);
        tube(v3(0, y - 0.005f, 0.005f), v3(0, y + 0.055f, 0.005f), 0.135f, 0.138f, c->hat == H_GUARD ? a : black, 16);
        tube(v3(0, y + 0.055f, 0.005f), v3(0, y + 0.11f, 0.005f), 0.140f, 0.165f, cap, 16);
        ellipsoid(0, y + 0.11f, 0.005f, 0.165f, 0.030f, 0.165f, cap);
        sbox(0, y + 0.002f, -0.165f, 0.17f, 0.016f, 0.085f, black);
        ellipsoid(0, y + 0.057f, -0.150f, 0.028f, 0.030f, 0.012f, c->hat == H_POLICE || c->hat == H_GUARD ? rgb(210, 214, 222) : gold);
        break; }
    case H_SAILOR:
        tube(v3(0, y, 0), v3(0, y + 0.045f, 0), 0.128f, 0.128f, rgb(30, 60, 140), 16);
        tube(v3(0, y + 0.045f, 0), v3(0, y + 0.085f, 0), 0.135f, 0.17f, white, 16);
        sbox(-0.04f, y - 0.06f, 0.15f, 0.025f, 0.16f, 0.01f, black); sbox(0.04f, y - 0.06f, 0.15f, 0.025f, 0.16f, 0.01f, black);
        break;
    case H_FIRE:
        ellipsoid(0, y - 0.005f, 0.008f, 0.172f, 0.140f, 0.182f, rgb(205, 35, 25));
        sbox(0, y + 0.13f, 0.01f, 0.030f, 0.035f, 0.27f, rgb(228, 228, 232));
        tube(v3(0, y - 0.012f, 0.008f), v3(0, y + 0.012f, 0.008f), 0.185f, 0.180f, rgb(228, 228, 232), 16);
        ellipsoid(0, y + 0.060f, -0.168f, 0.035f, 0.040f, 0.012f, gold);
        break;
    case H_ARMY:
        ellipsoid(0, y - 0.005f, 0.008f, 0.172f, 0.125f, 0.180f, rgb(76, 90, 52));
        tube(v3(0, y - 0.018f, 0.008f), v3(0, y + 0.018f, 0.008f), 0.176f, 0.172f, rgb(56, 64, 38), 16);
        for (i = 0; i < 5; i++) ellipsoid(-0.09f + i * 0.045f, y + 0.07f + (i & 1) * 0.025f, -0.12f, 0.035f, 0.02f, 0.03f, i & 1 ? rgb(50, 58, 34) : rgb(122, 110, 72));
        break;
    case H_NURSE:
        sbox(0, y + 0.075f, -0.035f, 0.19f, 0.065f, 0.12f, white);
        sbox(0, y + 0.078f, -0.097f, 0.018f, 0.045f, 0.006f, rgb(40, 160, 90));
        sbox(0, y + 0.078f, -0.097f, 0.045f, 0.018f, 0.006f, rgb(40, 160, 90));
        break;
    case H_CHEF:
        tube(v3(0, y, 0), v3(0, y + 0.18f, 0), 0.128f, 0.135f, white, 16);
        ellipsoid(0, y + 0.21f, 0, 0.175f, 0.085f, 0.175f, white);
        for (i = 0; i < 6; i++) ellipsoid(sinf(i * 1.05f) * 0.09f, y + 0.235f, cosf(i * 1.05f) * 0.09f, 0.085f, 0.07f, 0.085f, white);
        break;
    case H_MINER: case H_HARDHAT: case H_ELECTRIC: {
        RGB8 h = c->hat == H_MINER ? rgb(40, 42, 48) : c->hat == H_HARDHAT ? rgb(245, 200, 25) : rgb(235, 236, 240);
        ellipsoid(0, y + 0.002f, 0.005f, 0.162f, 0.125f, 0.172f, h);
        tube(v3(0, y - 0.008f, 0.005f), v3(0, y + 0.012f, 0.005f), 0.182f, 0.176f, h, 16);
        sbox(0, y + 0.122f, 0.005f, 0.045f, 0.018f, 0.24f, tint(h, 0.88f));
        if (c->hat == H_MINER) {
            tube(v3(0, y + 0.065f, -0.145f), v3(0, y + 0.065f, -0.195f), 0.035f, 0.045f, rgb(190, 192, 200), 10);
            ellipsoid(0, y + 0.065f, -0.198f, 0.035f, 0.035f, 0.01f, rgb(255, 250, 180));
        }
        if (c->hat == H_ELECTRIC) {      /* uniesiona przylbica */
            sbox(0, y + 0.09f, -0.168f, 0.26f, 0.10f, 0.012f, rgb(120, 170, 190));
            sbox(0, y + 0.035f, -0.172f, 0.28f, 0.016f, 0.016f, rgb(240, 190, 30));
        }
        break; }
    case H_STRAW: case H_FOREST: {
        RGB8 h = c->hat == H_STRAW ? rgb(222, 190, 105) : rgb(55, 82, 48);
        tube(v3(0, y + 0.005f, 0), v3(0, y + 0.022f, 0), 0.265f, 0.255f, h, 18);
        tube(v3(0, y + 0.022f, 0), v3(0, y + 0.12f, 0), 0.138f, 0.105f, tint(h, 1.06f), 16);
        tube(v3(0, y + 0.025f, 0), v3(0, y + 0.055f, 0), 0.141f, 0.135f, c->hat == H_STRAW ? rgb(160, 50, 40) : rgb(120, 90, 50), 16);
        if (c->hat == H_FOREST) tube(v3(0.12f, y + 0.05f, 0), v3(0.19f, y + 0.20f, 0.05f), 0.018f, 0.004f, rgb(190, 150, 80), 6);
        break; }
    case H_VEIL:
        ellipsoid(0, HEAD_Y + 0.07f, 0.035f, 0.182f, 0.155f, 0.165f, black);
        sbox(-0.163f, HEAD_Y - 0.07f, 0.035f, 0.045f, 0.32f, 0.15f, black);
        sbox(0.163f, HEAD_Y - 0.07f, 0.035f, 0.045f, 0.32f, 0.15f, black);
        sbox(0, HEAD_Y - 0.08f, 0.13f, 0.34f, 0.36f, 0.04f, black);
        tube(v3(0, y + 0.004f, -0.098f), v3(0, y + 0.040f, -0.092f), 0.075f, 0.068f, white, 12);
        sbox(0, y + 0.018f, -0.135f, 0.24f, 0.042f, 0.035f, white);
        break;
    case H_ASTRO:
        tube(v3(0, 1.43f, 0), v3(0, 1.49f, 0), 0.23f, 0.21f, rgb(190, 195, 205), 18);
        ellipsoid(0, HEAD_Y + 0.03f, 0.08f, 0.235f, 0.245f, 0.17f, white);
        ellipsoid(0, HEAD_Y + 0.205f, -0.02f, 0.18f, 0.07f, 0.19f, white);
        sbox(-0.215f, HEAD_Y, -0.03f, 0.045f, 0.34f, 0.15f, white);
        sbox(0.215f, HEAD_Y, -0.03f, 0.045f, 0.34f, 0.15f, white);
        sbox(0, HEAD_Y + 0.205f, -0.185f, 0.27f, 0.045f, 0.04f, gold);   /* podniesiona oslona */
        break;
    case H_CLOWN:
        for (i = 0; i < 9; i++) {
            float t = PI * 0.35f + PI * 1.3f * i / 8.0f;
            ellipsoid(sinf(t) * 0.165f, HEAD_Y + 0.07f + (i % 2) * 0.03f, -cosf(t) * 0.12f, 0.075f, 0.075f, 0.075f, c->hair);
        }
        tube(v3(0.03f, y + 0.04f, 0), v3(0.07f, y + 0.20f, 0), 0.07f, 0.005f, rgb(40, 90, 200), 12);
        ellipsoid(0.07f, y + 0.20f, 0, 0.025f, 0.025f, 0.025f, rgb(240, 210, 40));
        break;
    case H_TOPHAT:
        tube(v3(0, y + 0.012f, 0), v3(0, y + 0.030f, 0), 0.20f, 0.195f, black, 18);
        tube(v3(0, y + 0.030f, 0), v3(0, y + 0.25f, 0), 0.128f, 0.140f, black, 16);
        tube(v3(0, y + 0.035f, 0), v3(0, y + 0.075f, 0), 0.131f, 0.133f, rgb(70, 70, 76), 16);
        break;
    case H_HEADPHONES:
        tube(v3(-0.155f, HEAD_Y, 0.01f), v3(-0.13f, HEAD_Y + 0.17f, 0.01f), 0.016f, 0.016f, black, 8);
        tube(v3(0.155f, HEAD_Y, 0.01f), v3(0.13f, HEAD_Y + 0.17f, 0.01f), 0.016f, 0.016f, black, 8);
        tube(v3(-0.13f, HEAD_Y + 0.17f, 0.01f), v3(0, HEAD_Y + 0.215f, 0.01f), 0.016f, 0.016f, black, 8);
        tube(v3(0.13f, HEAD_Y + 0.17f, 0.01f), v3(0, HEAD_Y + 0.215f, 0.01f), 0.016f, 0.016f, black, 8);
        for (i = -1; i <= 1; i += 2) {
            ellipsoid(i * 0.162f, HEAD_Y, 0.008f, 0.032f, 0.062f, 0.052f, black);
            ellipsoid(i * 0.192f, HEAD_Y, 0.008f, 0.008f, 0.030f, 0.026f, a);
        }
        break;
    case H_HEADSET: {      /* niebieskie bezprzewodowe sluchawki z mikrofonem na wysiegniku */
        RGB8 band = tint(a, 0.8f);
        tube(v3(-0.157f, HEAD_Y, 0.01f), v3(-0.132f, HEAD_Y + 0.175f, 0.01f), 0.020f, 0.020f, band, 8);
        tube(v3(0.157f, HEAD_Y, 0.01f), v3(0.132f, HEAD_Y + 0.175f, 0.01f), 0.020f, 0.020f, band, 8);
        tube(v3(-0.132f, HEAD_Y + 0.175f, 0.01f), v3(0, HEAD_Y + 0.222f, 0.01f), 0.020f, 0.020f, band, 8);
        tube(v3(0.132f, HEAD_Y + 0.175f, 0.01f), v3(0, HEAD_Y + 0.222f, 0.01f), 0.020f, 0.020f, band, 8);
        for (i = -1; i <= 1; i += 2) {
            ellipsoid(i * 0.166f, HEAD_Y, 0.008f, 0.040f, 0.072f, 0.060f, a);
            ellipsoid(i * 0.200f, HEAD_Y, 0.008f, 0.010f, 0.036f, 0.030f, tint(a, 1.35f));
        }
        tube(v3(-0.185f, HEAD_Y - 0.03f, -0.01f), v3(-0.14f, HEAD_Y - 0.11f, -0.12f), 0.011f, 0.011f, band, 6);
        tube(v3(-0.14f, HEAD_Y - 0.11f, -0.12f), v3(-0.065f, HEAD_Y - 0.115f, -0.17f), 0.011f, 0.011f, band, 6);
        ellipsoid(-0.056f, HEAD_Y - 0.115f, -0.174f, 0.024f, 0.017f, 0.017f, black);
        break; }
    case H_SANTA:
        tube(v3(0, y - 0.006f, 0.005f), v3(0, y + 0.045f, 0.005f), 0.158f, 0.152f, white, 18);
        tube(v3(0, y + 0.045f, 0.005f), v3(0.07f, y + 0.17f, 0.02f), 0.140f, 0.075f, rgb(196, 28, 36), 16);
        tube(v3(0.07f, y + 0.17f, 0.02f), v3(0.20f, y + 0.13f, 0.03f), 0.075f, 0.020f, rgb(196, 28, 36), 12);
        ellipsoid(0.215f, y + 0.12f, 0.03f, 0.048f, 0.048f, 0.048f, white);
        break;
    case H_BAKER:
        tube(v3(0, y, 0), v3(0, y + 0.065f, 0), 0.134f, 0.140f, rgb(240, 238, 228), 16);
        ellipsoid(0.01f, y + 0.08f, 0, 0.165f, 0.052f, 0.165f, white);
        break;
    case H_BEEVEIL: {
        RGB8 h = rgb(224, 206, 150), mesh = rgb(40, 40, 40);
        tube(v3(0, y + 0.03f, 0), v3(0, y + 0.048f, 0), 0.27f, 0.26f, h, 18);
        tube(v3(0, y + 0.048f, 0), v3(0, y + 0.13f, 0), 0.14f, 0.11f, tint(h, 1.05f), 16);
        for (i = 0; i < 13; i++) {                      /* siatka */
            float t = -2.2f + i * 4.4f / 12.0f, px = sinf(t) * 0.225f, pz = -cosf(t) * 0.225f;
            tube(v3(px, y + 0.03f, pz), v3(px * 0.86f, 1.45f, pz * 0.86f), 0.0022f, 0.0022f, mesh, 4);
        }
        break; }
    case H_PAINTCAP:
        glBegin(GL_TRIANGLES);
        for (i = 0; i < 4; i++) {
            float t0 = PI / 2 * i, t1 = PI / 2 * (i + 1);
            colorLit(white, 0.8f + 0.07f * i);
            glVertex3f(sinf(t0) * 0.18f, y + 0.015f, cosf(t0) * 0.18f); glVertex3f(sinf(t1) * 0.18f, y + 0.015f, cosf(t1) * 0.18f); glVertex3f(0, y + 0.17f, 0);
        }
        glEnd();
        break;
    case H_BEANIE:
        tube(v3(0, y - 0.012f, 0.004f), v3(0, y + 0.040f, 0.004f), 0.158f, 0.154f, tint(a, 1.25f), 18);
        ellipsoid(0, y + 0.045f, 0.004f, 0.152f, 0.090f, 0.152f, a);
        break;
    case H_HEADBAND:
        tube(v3(0, y - 0.008f, 0.004f), v3(0, y + 0.030f, 0.004f), 0.146f, 0.142f, a, 18);
        tube(v3(0.02f, y + 0.01f, 0.145f), v3(0.07f, y - 0.14f, 0.19f), 0.016f, 0.010f, a, 6);
        tube(v3(-0.02f, y + 0.01f, 0.145f), v3(-0.05f, y - 0.16f, 0.18f), 0.016f, 0.010f, a, 6);
        break;
    case H_VISOR:
        tube(v3(0, y - 0.004f, 0.004f), v3(0, y + 0.036f, 0.004f), 0.148f, 0.145f, white, 18);
        sbox(0, y + 0.004f, -0.175f, 0.20f, 0.012f, 0.095f, a);
        break;
    default: break;
    }
}

/* tulow z tekstura z przodu */
static void drawTorso(int id)
{
    const CharDef *c = &CHARS[id];
    float yb = 0.84f, yt = 1.43f, wb = 0.215f, wt = 0.275f, zf = -0.145f, zbk = 0.135f;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, torsoTex[id]);
    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glTexCoord2f(0, 0); glVertex3f(wt, yt, zf);
    glTexCoord2f(1, 0); glVertex3f(-wt, yt, zf);
    glColor3f(0.86f, 0.86f, 0.86f);
    glTexCoord2f(1, 1); glVertex3f(-wb, yb, zf);
    glTexCoord2f(0, 1); glVertex3f(wb, yb, zf);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_QUADS);
    colorLit(c->top, lightAt(0, 0, 1));  glVertex3f(-wt, yt, zbk); glVertex3f(wt, yt, zbk); glVertex3f(wb, yb, zbk); glVertex3f(-wb, yb, zbk);
    colorLit(c->top, lightAt(1, 0, 0));  glVertex3f(wt, yt, zf); glVertex3f(wt, yt, zbk); glVertex3f(wb, yb, zbk); glVertex3f(wb, yb, zf);
    colorLit(c->top, lightAt(-1, 0, 0)); glVertex3f(-wt, yt, zf); glVertex3f(-wb, yb, zf); glVertex3f(-wb, yb, zbk); glVertex3f(-wt, yt, zbk);
    colorLit(c->top, lightAt(0, 1, 0));  glVertex3f(-wt, yt, zf); glVertex3f(-wt, yt, zbk); glVertex3f(wt, yt, zbk); glVertex3f(wt, yt, zf);
    colorLit(c->top, 0.5f);              glVertex3f(-wb, yb, zf); glVertex3f(wb, yb, zf); glVertex3f(wb, yb, zbk); glVertex3f(-wb, yb, zbk);
    glEnd();
    tube(v3(0, 1.40f, 0), v3(0, 1.52f, 0), 0.062f, 0.058f, c->extra == 2 ? rgb(244, 242, 238) : c->skin, 10);   /* szyja */
}

/* naramiennik na lewym barku i duzy krzyz na lancuchu */
static void drawExtras(int id)
{
    const CharDef *c = &CHARS[id];
    RGB8 steel = rgb(168, 176, 190), gold = rgb(228, 188, 55);
    int i;
    if (c->torso == T_PARTY) {                          /* puchaty kolnierz futerka i kolczyki kola */
        for (i = 0; i < 18; i++) {
            float t = i * 2 * PI / 18;
            if (sinf(t) < -0.62f) continue;             /* z przodu rozpiete */
            ellipsoid(cosf(t) * 0.215f, 1.415f - 0.015f * (i & 1), sinf(t) * 0.140f, 0.062f, 0.050f, 0.056f, tint(c->top, 0.95f + 0.2f * (i & 1)));
        }
        for (i = 0; i < 20; i++) {
            float t = i * 2 * PI / 10; int side = i < 10 ? -1 : 1;
            ellipsoid(side * 0.150f, 1.585f + sinf(t) * 0.032f, -0.015f + cosf(t) * 0.032f, 0.007f, 0.007f, 0.007f, gold);
        }
        return;
    }
    if (c->torso != T_PAULDRON) return;
    ellipsoid(-0.272f, 1.395f, 0, 0.125f, 0.088f, 0.140f, steel);
    for (i = 0; i < 2; i++) ellipsoid(-0.298f - i * 0.012f, 1.335f - i * 0.052f, 0, 0.098f, 0.045f, 0.118f, tint(steel, 0.9f - i * 0.08f));
    ellipsoid(-0.275f, 1.462f, -0.06f, 0.024f, 0.024f, 0.024f, gold);
    sbox(0, 1.13f, -0.168f, 0.040f, 0.230f, 0.020f, gold);
    sbox(0, 1.175f, -0.169f, 0.140f, 0.040f, 0.022f, gold);
    ellipsoid(0, 1.175f, -0.185f, 0.017f, 0.017f, 0.010f, rgb(190, 30, 45));
}

/* skala sylwetki (tylko wyglad; pole trafienia jest takie samo dla wszystkich) */
static void buildScale(int build, float *x, float *y, float *z)
{
    *x = build == 1 ? 0.84f : build == 2 ? 1.19f : 1.0f;
    *y = build == 1 ? 1.045f : build == 2 ? 1.02f : 1.0f;
    *z = build == 1 ? 0.88f : build == 2 ? 1.24f : 1.0f;
}

/* glowa z czapka; przy innej sylwetce zachowuje prawie naturalne proporcje */
static void faceBlood(int level, float t);          /* w miniatura.h */
#include "rany.h"

static void drawHeadScaled(int id)
{
    float x, y, z;
    buildScale(CHARS[id].build, &x, &y, &z);
    glPushMatrix();
    glScalef(1.0f / sqrtf(x), 1, 1.0f / sqrtf(z));
    drawHead(id);
    if (bloodLook) faceBlood(bloodLook, 2.0f);
    woundsOn(&CHARS[id], WP_HEAD);
    drawHat(id);
    glPopMatrix();
}

/* popiersie: do portretow */
static void drawBust(int id)
{
    const CharDef *c = &CHARS[id];
    float x, y, z;
    buildScale(c->build, &x, &y, &z);
    glPushMatrix();
    glScalef(x, 1, z);
    drawTorso(id);
    ellipsoid(-0.275f, 1.37f, 0, 0.075f, 0.075f, 0.105f, c->top);
    ellipsoid(0.275f, 1.37f, 0, 0.075f, 0.075f, 0.105f, c->top);
    drawExtras(id);
    drawHeadScaled(id);
    glPopMatrix();
}

/* cala postac, stopy w (0,0,0), twarza w strone -z; bron rysuje wywolujacy */
/* szydercze pozy po smierci gracza: 0 pokazuje palcem i rechocze, 1 gra na nosie, 2 taniec zwyciezcy, 3 "pa, pa" */
#define MOCKS 4
static int mockPose = -1;
static float mockT;
static int mockHitPart = -1, mockHitSide;       /* szydzacy dostal: czesc ciala (WP_*) i strona (+1 prawa, -1 lewa, 0 srodek) */
static float mockHit, mockHitBack;              /* sila reakcji 0..1; 1: trafiony od tylu */

/* rece trafionego: ranna zwisa, druga lapie sie za ranę; brzuch i tulow: obie na brzuchu; glowa: obie przy glowie; nogi: rece w bok; wybuch: w gore */
static void hitArm(int s, V3 *el, V3 *hd)
{
    V3 te, th;
    int part = mockHitPart;
    if (part == WP_HEAD) { te = v3(s * 0.30f, 1.38f, -0.12f); th = v3(s * 0.12f, 1.60f, -0.20f); }
    else if (part >= WP_UPARM_R && part <= WP_FORE_L) {
        int mine = (part == WP_UPARM_R || part == WP_FORE_R) == (s > 0);
        if (mine) { te = v3(s * 0.34f, 0.98f, -0.05f); th = v3(s * 0.30f, 0.70f, -0.08f); }
        else { te = v3(-s * 0.24f, 1.10f, -0.12f); th = v3(-s * 0.12f, 1.20f, -0.30f); }
    } else if (part >= WP_THIGH_R) { te = v3(s * 0.44f, 1.30f, -0.04f); th = v3(s * 0.62f, 1.36f, -0.04f); }
    else { te = v3(s * 0.26f, 1.08f, -0.10f); th = v3(s * 0.06f, 1.00f, -0.24f); }
    *el = add(mul(*el, 1 - mockHit), mul(te, mockHit));
    *hd = add(mul(*hd, 1 - mockHit), mul(th, mockHit));
}

/* lokcie i dlonie; s = +1 prawa reka postaci. Postac patrzy w strone -z, czyli na ogladajacego. */
static void mockArm(int s, V3 *el, V3 *hd)
{
    float t = mockT;
    switch (mockPose) {
    case 0:
        if (s > 0) { *el = v3(0.36f, 1.36f, -0.28f); *hd = v3(0.24f + 0.02f * sinf(t * 13), 1.47f + 0.04f * sinf(t * 13), -0.60f); }
        else { *el = v3(-0.42f, 1.10f, -0.06f); *hd = v3(-0.08f + 0.03f * sinf(t * 15), 1.03f, -0.26f); }
        break;
    case 1:                                             /* kciuk przy nosie, druga dlon przed pierwsza */
        if (s > 0) { *el = v3(0.34f, 1.36f, -0.18f); *hd = v3(0.035f, 1.63f, -0.25f); }
        else { *el = v3(-0.30f, 1.34f, -0.28f); *hd = v3(-0.035f, 1.62f, -0.43f); }
        break;
    case 2: {
        float up = sinf(t * 9.0f + (s > 0 ? 0.0f : PI));
        *el = v3(s * 0.48f, 1.44f + 0.05f * up, -0.06f);
        *hd = v3(s * (0.40f - 0.05f * up), 1.76f + 0.16f * up, -0.12f);
        break;
    }
    default:
        if (s > 0) { *el = v3(0.47f, 1.40f, -0.08f); *hd = v3(0.44f + 0.15f * sinf(t * 10), 1.76f, -0.14f); }
        else { *el = v3(-0.52f, 1.12f, 0.02f); *hd = v3(-0.22f, 0.98f, -0.08f); }
        break;
    }
}

/* palce: wyciagniety wskazujacy albo rozczapierzona, machajaca dlon */
static void mockFingers(int s, V3 hd, RGB8 skin)
{
    int k;
    if (mockPose == 0 && s > 0) {
        ellipsoid(hd.x, hd.y, hd.z, 0.065f, 0.065f, 0.065f, skin);
        tube(hd, add(hd, v3(-0.09f, 0.05f, -0.14f)), 0.024f, 0.019f, skin, 6);
    }
    if (mockPose == 1 || (mockPose == 3 && s > 0))
        for (k = 0; k < 4; k++) {
            float wave = mockPose == 1 ? 0.025f * sinf(mockT * 16 + k * 1.3f) : 0.0f, side = (k - 1.5f) * 0.032f;
            if (mockPose == 1) tube(hd, add(hd, v3(side * 0.4f, 0.035f + k * 0.022f, -0.06f + wave)), 0.013f, 0.010f, skin, 5);
            else tube(hd, add(hd, v3(side, 0.11f, -0.01f)), 0.013f, 0.010f, skin, 5);
        }
}

/* nogi w stroju roboczym: kabaretki do polowy uda i lakierowane kozaki na platformie */
static void partyLeg(const CharDef *c, V3 hip, V3 knee, V3 foot)
{
    RGB8 net = rgb(58, 34, 38), boot = rgb(34, 24, 32), shine = rgb(150, 120, 150);
    V3 top = add(knee, mul(sub(hip, knee), 0.30f));
    int i;
    tube(hip, top, 0.100f, 0.090f, c->skin, 10);
    for (i = 0; i < 4; i++) {                                    /* oczka siatki: na ukos w obie strony */
        V3 u = add(hip, mul(sub(top, hip), i / 4.0f)), v = add(hip, mul(sub(top, hip), (i + 1) / 4.0f));
        float r = 0.102f - i * 0.003f;
        int k;
        for (k = 0; k < 8; k++) {
            float t = k * 0.7854f, e = t + 0.7854f;
            tube(add(u, v3(cosf(t) * r, 0, sinf(t) * r)), add(v, v3(cosf(e) * r, 0, sinf(e) * r)), 0.004f, 0.004f, net, 3);
            tube(add(u, v3(cosf(e) * r, 0, sinf(e) * r)), add(v, v3(cosf(t) * r, 0, sinf(t) * r)), 0.004f, 0.004f, net, 3);
        }
    }
    tube(top, knee, 0.098f, 0.086f, boot, 10);
    tube(knee, foot, 0.086f, 0.066f, boot, 10);
    tube(top, add(top, mul(sub(knee, top), 0.10f)), 0.104f, 0.102f, rgb(228, 36, 66), 10);
    tube(add(knee, v3(0.03f, 0, -0.084f)), add(foot, v3(0.02f, 0.05f, -0.064f)), 0.008f, 0.006f, shine, 5);
}

static void drawCharacter(int id, float walk, int armsForward)
{
    const CharDef *c = &CHARS[id];
    float swing = sinf(walk) * 0.24f;
    RGB8 shoe = rgb(28, 24, 22), hand = c->extra == 2 ? rgb(244, 242, 238) : c->skin;
    int s;
    float bx, by, bz;
    if (c->torso == T_SPACE || c->torso == T_FIRE) shoe = rgb(60, 62, 70);
    buildScale(c->build, &bx, &by, &bz);
    glPushMatrix();
    glScalef(bx, by, bz);
    for (s = -1; s <= 1; s += 2) {
        float f = swing * s + sprawl * (s > 0 ? -0.22f : 0.18f);
        if (climbK > 0 && !c->robe) {                    /* wspinaczka: nogi na zmiane unosza sie na szczebel */
            float lift = fmaxf(0.0f, sinf(climbPh + (s > 0 ? 0.0f : PI))) * climbK;
            V3 knee = v3(s * 0.135f, 0.50f + 0.12f * lift, -0.10f - 0.30f * lift), foot = v3(s * 0.14f, 0.09f + 0.34f * lift, -0.16f - 0.20f * lift);
            if (c->torso == T_PARTY) partyLeg(c, v3(s * 0.12f, 0.86f, 0), knee, foot);
            else { tube(v3(s * 0.12f, 0.86f, 0), knee, 0.105f, 0.080f, c->legs, 10); tube(knee, foot, 0.080f, 0.062f, c->legs, 10); }
            woundsOnLimb(c, s > 0 ? WP_THIGH_R : WP_THIGH_L, v3(s * 0.12f, 0.86f, 0), knee, 0.105f, 0.080f);
            woundsOnLimb(c, s > 0 ? WP_SHIN_R : WP_SHIN_L, knee, foot, 0.080f, 0.062f);
            ellipsoid(foot.x, foot.y, foot.z - 0.04f, 0.075f, 0.058f, 0.13f, shoe);
            continue;
        }
        if (kickLeg > 0 && s > 0) {                     /* kopniak prawa noga */
            V3 knee = add(mul(v3(0.135f, 0.46f, f * 0.45f), 1 - kickLeg), mul(v3(0.13f, 0.66f, -0.42f), kickLeg));
            V3 foot = add(mul(v3(0.14f, 0.09f, f), 1 - kickLeg), mul(v3(0.12f, 0.42f, -0.86f), kickLeg));
            if (c->torso == T_PARTY) partyLeg(c, v3(s * 0.12f, 0.86f, 0), knee, foot);
            else { tube(v3(s * 0.12f, 0.86f, 0), knee, 0.105f, 0.080f, c->legs, 10); tube(knee, foot, 0.080f, 0.062f, c->legs, 10); }
            woundsOnLimb(c, WP_THIGH_R, v3(s * 0.12f, 0.86f, 0), knee, 0.105f, 0.080f);
            woundsOnLimb(c, WP_SHIN_R, knee, foot, 0.080f, 0.062f);
            ellipsoid(foot.x, foot.y, foot.z - 0.04f, 0.075f, 0.075f, 0.12f, shoe);
            continue;
        }
        if (!c->robe) {
            if (c->torso == T_PARTY) partyLeg(c, v3(s * 0.12f, 0.86f, 0), v3(s * 0.135f, 0.46f, f * 0.45f), v3(s * 0.14f, 0.09f, f));
            else {
                tube(v3(s * 0.12f, 0.86f, 0), v3(s * 0.135f, 0.46f, f * 0.45f), 0.105f, 0.080f, c->legs, 10);
                tube(v3(s * 0.135f, 0.46f, f * 0.45f), v3(s * 0.14f, 0.09f, f), 0.080f, 0.062f, c->legs, 10);
            }
            woundsOnLimb(c, s > 0 ? WP_THIGH_R : WP_THIGH_L, v3(s * 0.12f, 0.86f, 0), v3(s * 0.135f, 0.46f, f * 0.45f), 0.105f, 0.080f);
            woundsOnLimb(c, s > 0 ? WP_SHIN_R : WP_SHIN_L, v3(s * 0.135f, 0.46f, f * 0.45f), v3(s * 0.14f, 0.09f, f), 0.080f, 0.062f);
        }
        ellipsoid(s * 0.14f, 0.055f, (c->robe ? f * 0.6f - 0.10f : f - 0.045f), 0.075f, 0.058f, 0.13f, shoe);
        if (c->torso == T_PARTY) {                       /* platforma i szpila */
            sbox(s * 0.14f, 0.012f, f - 0.11f, 0.12f, 0.05f, 0.11f, rgb(228, 36, 66));
            sbox(s * 0.14f, 0.012f, f + 0.065f, 0.030f, 0.065f, 0.030f, rgb(228, 36, 66));
        }
    }
    if (c->torso == T_PARTY) {                           /* krotka spodniczka ze zlotym paskiem */
        tube(v3(0, 0.93f, 0), v3(0, 0.70f, 0), 0.195f, 0.232f, c->legs, 16);
        tube(v3(0, 0.935f, 0), v3(0, 0.900f, 0), 0.200f, 0.202f, rgb(228, 188, 55), 16);
    }
    if (c->robe) {
        float flare = c->torso == T_QUEEN || c->torso == T_KING ? 0.37f : 0.29f;
        tube(v3(0, 0.88f, 0), v3(0, 0.06f, 0), 0.205f, flare, c->legs, 16);
        tube(v3(0, 0.12f, 0), v3(0, 0.07f, 0), flare, flare + 0.006f, c->torso == T_KING ? rgb(240, 238, 232) : c->torso == T_QUEEN ? c->accent : tint(c->legs, 0.8f), 16);
        sbox(0, 0.48f, -0.265f, 0.045f, 0.74f, 0.012f, c->torso == T_CASSOCK || c->torso == T_BISHOP || c->torso == T_TOGA || c->torso == T_QUEEN ? c->accent : tint(c->legs, 0.85f));
        woundsOnLimb(c, WP_SKIRT, v3(0, 0.88f, 0), v3(0, 0.06f, 0), 0.205f, flare);
    }
    if (c->torso == T_KING) sbox(0, 0.80f, 0.20f, 0.60f, 1.28f, 0.04f, rgb(150, 18, 35));     /* plaszcz */
    drawTorso(id);
    if (c->torso == T_SANTA) ellipsoid(0, 1.00f, -0.07f, 0.23f, 0.19f, 0.16f, c->top);     /* brzuszek */
    drawExtras(id);
    woundsOn(c, WP_TORSO);
    woundsOn(c, WP_BELLY);
    if (mockPose >= 0) {                                    /* glowa odrzucona w smiechu albo kiwajaca sie */
        glPushMatrix();
        glTranslatef(0, 1.50f, 0);
        if (mockPose == 0) glRotatef((11 + 7 * sinf(mockT * 15)) * (1 - mockHit), 1, 0, 0);
        else glRotatef(12 * sinf(mockT * (mockPose == 2 ? 4.5f : 6.0f)) * (1 - mockHit), 0, 0, 1);
        if (mockHit > 0) glRotatef(mockHitPart == WP_HEAD ? (mockHitBack > 0.5f ? -34.0f : 40.0f) * mockHit : 10.0f * mockHit, 1, 0, 0);   /* glowa: szarpniecie od ciosu */
        glTranslatef(0, -1.50f, 0);
        drawHeadScaled(id);
        glPopMatrix();
    } else drawHeadScaled(id);
    for (s = -1; s <= 1; s += 2) {
        V3 sh = v3(s * 0.285f, 1.36f, 0), el, hd;
        if (armsForward) {
            el = s > 0 ? v3(0.30f, 1.10f, -0.05f) : v3(-0.17f, 1.12f, -0.28f);
            hd = s > 0 ? v3(0.16f, 1.17f, -0.26f) : v3(0.12f, 1.19f, -0.55f);
        } else {
            el = v3(s * 0.34f, 1.07f, -swing * s * 0.3f);
            hd = v3(s * 0.35f, 0.80f, -swing * s * 0.6f);
        }
        if (sprawl > 0) {                               /* rece rozrzucone przy upadku */
            el = add(mul(el, 1 - sprawl), mul(v3(s * 0.55f, 1.42f + s * 0.08f, 0.02f), sprawl));
            hd = add(mul(hd, 1 - sprawl), mul(v3(s * 0.72f, 1.62f + s * 0.18f, 0.00f), sprawl));
        }
        if (throwArm > 0 && s > 0) {                    /* reka w zamachu nad barkiem */
            el = add(mul(el, 1 - throwArm), mul(v3(0.40f, 1.55f, 0.08f), throwArm));
            hd = add(mul(hd, 1 - throwArm), mul(v3(0.36f, 1.82f, 0.16f), throwArm));
        }
        if (climbK > 0) {                               /* rece na szczeblach: na zmiane wyzej i nizej */
            float up = 0.5f + 0.5f * sinf(climbPh + (s > 0 ? PI : 0.0f));
            el = add(mul(el, 1 - climbK), mul(v3(s * 0.30f, 1.45f + 0.08f * up, -0.16f), climbK));
            hd = add(mul(hd, 1 - climbK), mul(v3(s * 0.20f, 1.66f + 0.20f * up, -0.34f), climbK));
        }
        if (pushArm > 0) {                              /* obie rece pchaja przed siebie */
            el = add(mul(el, 1 - pushArm), mul(v3(s * 0.24f, 1.30f, -0.28f), pushArm));
            hd = add(mul(hd, 1 - pushArm), mul(v3(s * 0.15f, 1.34f, -0.62f), pushArm));
        }
        if (mockPose >= 0) { mockArm(s, &el, &hd); if (mockHit > 0) hitArm(s, &el, &hd); mockFingers(s, hd, hand); }
        ellipsoid(sh.x, sh.y, sh.z, 0.082f, 0.082f, 0.095f, c->top);
        tube(sh, el, 0.075f, 0.062f, c->top, 8);
        tube(el, hd, 0.062f, 0.046f, c->torso == T_KEBAB || c->torso == T_TEE || c->torso == T_PAULDRON || c->torso == T_SNIPER || c->torso == T_DIY || c->torso == T_TESTER ? hand : c->top, 8);   /* krotki rekaw */
        ellipsoid(hd.x, hd.y, hd.z, 0.048f, 0.048f, 0.055f, c->torso == T_SPACE ? rgb(150, 155, 165) : hand);
        woundsOnLimb(c, s > 0 ? WP_UPARM_R : WP_UPARM_L, sh, el, 0.075f, 0.062f);
        woundsOnLimb(c, s > 0 ? WP_FORE_R : WP_FORE_L, el, hd, 0.062f, 0.046f);
    }
    glPopMatrix();
}
