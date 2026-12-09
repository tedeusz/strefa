/* ogladanie.h - ogladanie broni pod G, jak w CS: kazdy rodzaj broni ma wlasny ruch.
 * Ruch to klatki kluczowe; rysowanie jest w drawWeapon (strefa.c). */

typedef struct {
    float u;                      /* chwila: 0..1 */
    float x, y, z;                /* przesuniecie broni */
    float rx, ry, rz;             /* obrot: pochylenie, w bok (ry>0 pokazuje lewy bok), przechyl */
    float mag, act, away;         /* wysuniety magazynek, cofniety zamek, lewa reka zdjeta z broni (0..1) */
} LookKey;

#define K0(u) { u, 0, 0, 0, 0, 0, 0, 0, 0, 0 }

/* pistolety: lewy bok, prawy bok, uchylenie zamka (czy jest naboj) */
static const LookKey LOOK_PISTOL[] = { K0(0),
    { 0.16f, -0.08f, 0.050f, -0.02f,  6,  62,  18, 0, 0, 1 }, { 0.34f, -0.08f, 0.055f, -0.02f, 10,  70,  26, 0, 0, 1 },
    { 0.50f, -0.09f, 0.050f, -0.02f,  4, -28, -55, 0, 0, 1 }, { 0.64f, -0.09f, 0.050f, -0.02f,  8, -22, -62, 0, 0, 1 },
    { 0.75f, -0.07f, 0.040f, -0.01f, 14,  28,  30, 0, 0, 0 }, { 0.83f, -0.07f, 0.040f, -0.01f, 14,  28,  30, 0, 0.030f, 0 },
    { 0.90f, -0.07f, 0.040f, -0.01f, 12,  24,  24, 0, 0, 0 }, K0(1) };
/* USP, P228, Five-SeveN: bok i sprawdzenie magazynka */
static const LookKey LOOK_PISTOL_MAG[] = { K0(0),
    { 0.18f, -0.08f, 0.060f, -0.02f,  4,  66,  14, 0, 0, 1 }, { 0.36f, -0.08f, 0.060f, -0.02f,  8,  72,  20, 0, 0, 1 },
    { 0.50f, -0.08f, 0.085f, -0.02f, 16,  52, -18, 0, 0, 0 }, { 0.60f, -0.08f, 0.095f, -0.02f, 18,  56, -24, 0.40f, 0, 0 },
    { 0.74f, -0.08f, 0.095f, -0.02f, 18,  56, -24, 0.40f, 0, 0 }, { 0.82f, -0.08f, 0.080f, -0.02f, 14,  50, -18, 0, 0, 0 },
    K0(1) };
/* Desert Eagle: dwa mlynki na palcu i pokazanie boku */
static const LookKey LOOK_DEAGLE[] = { K0(0),
    { 0.12f, -0.07f, 0.030f, -0.02f,    0, 40,  0, 0, 0, 1 }, { 0.50f, -0.07f, 0.045f, -0.02f, -720, 55,  0, 0, 0, 1 },
    { 0.62f, -0.09f, 0.060f, -0.03f, -712, 74, 22, 0, 0, 1 }, { 0.82f, -0.09f, 0.060f, -0.03f, -708, 80, 28, 0, 0, 1 },
    { 1.00f, 0, 0, 0, -720, 0, 0, 0, 0, 0 } };
/* dwie Beretty: obroty obu na boki */
static const LookKey LOOK_ELITE[] = { K0(0),
    { 0.16f, -0.02f, 0.050f, -0.02f,    0, 24,  60, 0, 0, 0 }, { 0.46f, -0.02f, 0.050f, -0.02f, -360, 24,  60, 0, 0, 0 },
    { 0.64f, -0.03f, 0.060f, -0.02f, -352, 50, -30, 0, 0, 0 }, { 0.82f, -0.03f, 0.060f, -0.02f, -352, 50, -30, 0, 0, 0 },
    { 1.00f, 0, 0, 0, -360, 0, 0, 0, 0, 0 } };
/* AK-47, Galil: lewy bok, przewrot na prawy, odciagniecie suwadla */
static const LookKey LOOK_AK[] = { K0(0),
    { 0.14f, -0.12f, 0.035f, -0.03f,  4,  58,  12, 0, 0, 0 }, { 0.34f, -0.13f, 0.045f, -0.03f,  8,  66,  22, 0, 0, 0 },
    { 0.50f, -0.10f, 0.050f, -0.05f,  2,  34, -62, 0, 0, 0 }, { 0.66f, -0.10f, 0.050f, -0.05f,  6,  40, -70, 0, 0, 0 },
    { 0.74f, -0.10f, 0.050f, -0.05f,  6,  40, -70, 0, 0.045f, 0 }, { 0.82f, -0.09f, 0.045f, -0.04f,  6,  36, -55, 0, 0, 0 },
    K0(1) };
/* M4A1, Famas, G3SG1, SG550: bok i sprawdzenie magazynka */
static const LookKey LOOK_M4[] = { K0(0),
    { 0.15f, -0.12f, 0.050f, -0.03f,  3,  62,  10, 0, 0, 0 }, { 0.36f, -0.12f, 0.055f, -0.03f,  6,  68,  18, 0, 0, 0 },
    { 0.48f, -0.10f, 0.085f, -0.05f,  6,  48, -28, 0, 0, 0 }, { 0.58f, -0.10f, 0.095f, -0.05f,  8,  52, -36, 0.30f, 0, 0 },
    { 0.74f, -0.10f, 0.095f, -0.05f,  8,  52, -36, 0.30f, 0, 0 }, { 0.82f, -0.10f, 0.080f, -0.04f,  6,  46, -28, 0, 0, 0 },
    { 0.90f, -0.07f, 0.050f, -0.03f,  4,  20,  10, 0, 0.040f, 0 }, K0(1) };
/* SG552, AUG: rzut oka przez lunete, potem bok */
static const LookKey LOOK_SCOPED[] = { K0(0),
    { 0.18f, -0.120f, 0.050f, -0.07f, -2,  15,  14, 0, 0, 0 }, { 0.40f, -0.125f, 0.056f, -0.07f, -2,  18,  18, 0, 0, 0 },
    { 0.56f, -0.12f, 0.040f, -0.03f,  6,  64,  24, 0, 0, 0 }, { 0.80f, -0.12f, 0.045f, -0.03f,  8,  70,  30, 0, 0, 0 },
    K0(1) };
/* AWP, Scout: dlugi bok, spojrzenie na lunete z gory, przeladowanie zamka */
static const LookKey LOOK_BOLT[] = { K0(0),
    { 0.16f, -0.15f, 0.040f, -0.08f,  2,  70,   8, 0, 0, 0 }, { 0.38f, -0.15f, 0.045f, -0.08f,  4,  76,  14, 0, 0, 0 },
    { 0.54f, -0.11f, 0.010f, -0.05f, 30,  42,  30, 0, 0, 0 }, { 0.68f, -0.11f, 0.010f, -0.05f, 32,  44,  34, 0, 0, 0 },
    { 0.78f, -0.09f, 0.040f, -0.04f,  8,  30, -45, 0, 0, 0 }, { 0.86f, -0.09f, 0.040f, -0.04f,  8,  30, -45, 0, 0.045f, 0 },
    { 0.93f, -0.07f, 0.030f, -0.02f,  5,  20, -25, 0, 0, 0 }, K0(1) };
/* strzelby: bok, obrot spodem (okno ladowania), pompka */
static const LookKey LOOK_SHOTGUN[] = { K0(0),
    { 0.16f, -0.12f, 0.040f, -0.04f,  4,  60,  12, 0, 0, 0 }, { 0.36f, -0.12f, 0.045f, -0.04f,  6,  66,  18, 0, 0, 0 },
    { 0.52f, -0.10f, 0.080f, -0.05f,  8,  38, 100, 0, 0, 0 }, { 0.68f, -0.10f, 0.080f, -0.05f,  8,  40, 108, 0, 0, 0 },
    { 0.80f, -0.07f, 0.030f, -0.02f, 10,  18,   8, 0, 0, 0 }, { 0.86f, -0.07f, 0.030f, -0.02f, 10,  18,   8, 0, 0.030f, 0 },
    { 0.92f, -0.07f, 0.030f, -0.02f, 10,  18,   8, 0, 0, 0 }, K0(1) };
/* MP5, UMP45, TMP: szybki obrot na oba boki i magazynek */
static const LookKey LOOK_SMG[] = { K0(0),
    { 0.14f, -0.11f, 0.050f, -0.03f,  4,  58,  16, 0, 0, 0 }, { 0.30f, -0.11f, 0.055f, -0.03f,  6,  64,  22, 0, 0, 0 },
    { 0.46f, -0.09f, 0.050f, -0.04f,  0,  30, -75, 0, 0, 0 }, { 0.58f, -0.09f, 0.050f, -0.04f,  2,  34, -80, 0, 0, 0 },
    { 0.70f, -0.10f, 0.090f, -0.04f,  8,  50, -30, 0.32f, 0, 0 }, { 0.82f, -0.10f, 0.085f, -0.04f,  8,  46, -24, 0, 0, 0 },
    K0(1) };
/* MAC-10: lewa reka zostaje, bron kreci sie w dloni */
static const LookKey LOOK_MAC10[] = { K0(0),
    { 0.16f, -0.09f, 0.050f, -0.03f,  0,  50,    0, 0, 0, 1 }, { 0.48f, -0.09f, 0.060f, -0.03f,  0,  60,  360, 0, 0, 1 },
    { 0.64f, -0.09f, 0.055f, -0.03f,  8,  72,  378, 0, 0, 1 }, { 0.84f, -0.09f, 0.055f, -0.03f,  8,  74,  382, 0, 0, 1 },
    { 1.00f, 0, 0, 0, 0, 0, 360, 0, 0, 0 } };
/* P90: pochylenie do siebie, zeby zajrzec w magazynek na grzbiecie */
static const LookKey LOOK_P90[] = { K0(0),
    { 0.18f, -0.12f, 0.030f, -0.03f, 36,  52,  10, 0, 0, 0 }, { 0.42f, -0.12f, 0.030f, -0.03f, 44,  58,  12, 0, 0, 0 },
    { 0.58f, -0.10f, 0.060f, -0.04f,  4,  36, -70, 0, 0, 0 }, { 0.72f, -0.10f, 0.060f, -0.04f,  4,  38, -74, 0, 0, 0 },
    { 0.84f, -0.08f, 0.040f, -0.02f, 10,  24,   0, 0, 0.030f, 0 }, K0(1) };
/* M249: ciezko i powoli, oglada skrzynke z tasma i klepie ja dlonia */
static const LookKey LOOK_MG[] = { K0(0),
    { 0.22f, -0.12f, 0.025f, -0.04f,  2,  50,  14, 0, 0, 0 }, { 0.42f, -0.12f, 0.045f, -0.04f, -8,  56,  30, 0, 0, 0 },
    { 0.56f, -0.11f, 0.070f, -0.04f, -6,  40,  46, 0, 0, 0 }, { 0.64f, -0.11f, 0.070f, -0.04f, -6,  40,  46, 0.25f, 0, 0 },
    { 0.70f, -0.11f, 0.070f, -0.04f, -6,  40,  46, 0, 0, 0 }, { 0.84f, -0.07f, 0.020f, -0.02f, 16,  18,  -8, 0, 0.040f, 0 },
    K0(1) };

static float lookT, lookDur;          /* ile jeszcze trwa ogladanie / cale */
static int lookW;

static const LookKey *lookKeys(int w, float *dur)
{
    switch (w) {
    case W_GLOCK: *dur = 3.0f; return LOOK_PISTOL;
    case W_USP: case W_P228: case W_FIVESEVEN: *dur = 3.2f; return LOOK_PISTOL_MAG;
    case W_DEAGLE: *dur = 3.2f; return LOOK_DEAGLE;
    case W_ELITE: *dur = 2.8f; return LOOK_ELITE;
    case W_M3: case W_XM1014: *dur = 3.8f; return LOOK_SHOTGUN;
    case W_MAC10: *dur = 2.8f; return LOOK_MAC10;
    case W_P90: *dur = 3.4f; return LOOK_P90;
    case W_TMP: case W_MP5: case W_UMP45: *dur = 3.4f; return LOOK_SMG;
    case W_AK: case W_GALIL: *dur = 4.0f; return LOOK_AK;
    case W_M4A1: case W_FAMAS: case W_G3SG1: case W_SG550: *dur = 4.0f; return LOOK_M4;
    case W_SG552: case W_AUG: *dur = 3.6f; return LOOK_SCOPED;
    case W_AWP: case W_SCOUT: *dur = 4.4f; return LOOK_BOLT;
    case W_M249: *dur = 4.6f; return LOOK_MG;
    default: *dur = 1.8f; return 0;                  /* granaty: podrzut, liczony osobno */
    }
}

/* ustawienie w chwili u (0..1), lagodnie miedzy klatkami */
static LookKey lookPose(int w, float u)
{
    LookKey o = K0(0);
    float dur, s;
    const LookKey *k = lookKeys(w, &dur), *a, *b;
    int i;
    if (!k || u <= 0 || u >= 1) return o;
    for (i = 1; k[i].u < u; i++) { }
    a = &k[i - 1]; b = &k[i];
    s = (u - a->u) / (b->u - a->u);
    s = s * s * (3 - 2 * s);
#define MIXK(f) o.f = a->f + (b->f - a->f) * s
    MIXK(x); MIXK(y); MIXK(z); MIXK(rx); MIXK(ry); MIXK(rz); MIXK(mag); MIXK(act); MIXK(away);
#undef MIXK
    o.u = u;
    return o;
}

/* gdzie po obrocie znajdzie sie punkt broni (te same kroki co w rysowaniu) */
static V3 lookPoint(const LookKey *k, V3 pivot, V3 p)
{
    float x = p.x - pivot.x, y = p.y - pivot.y, z = p.z - pivot.z, c, s, t;
    c = cosf(k->rz * PI / 180); s = sinf(k->rz * PI / 180); t = x * c - y * s; y = x * s + y * c; x = t;
    c = cosf(k->rx * PI / 180); s = sinf(k->rx * PI / 180); t = y * c - z * s; z = y * s + z * c; y = t;
    c = cosf(k->ry * PI / 180); s = sinf(k->ry * PI / 180); t = x * c + z * s; z = -x * s + z * c; x = t;
    return v3(x + pivot.x + k->x, y + pivot.y + k->y, z + pivot.z + k->z);
}

static void lookApply(const LookKey *k, V3 pivot)
{
    glTranslatef(k->x + pivot.x, k->y + pivot.y, k->z + pivot.z);
    glRotatef(k->ry, 0, 1, 0);
    glRotatef(k->rx, 1, 0, 0);
    glRotatef(k->rz, 0, 0, 1);
    glTranslatef(-pivot.x, -pivot.y, -pivot.z);
}
