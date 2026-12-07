/* kroki.h - odglosy krokow, skoku i ladowania. Podloze i poglos sa inne na kazdej mapie. Wszystko liczone w kodzie. */

enum { SF_STONE, SF_TILE, SF_WOOD, SF_METAL, SF_GRASS, SF_GRAVEL, SF_SNOW, SF_SAND, SF_CARPET, SF_WET, SF_CONCRETE,
       SF_ASPHALT, SF_DUST, SF_LEAVES, SF_COUNT };

typedef struct {
    float thudHz, thud, thudT;      /* gluche uderzenie: czestotliwosc, glosnosc, zanik (s) */
    float lp, hp, noise, noiseT;    /* szelest/stuk: pasmo (Hz), glosnosc, zanik */
    float grain;                    /* drobne trzaski: zwir, liscie, snieg */
    float ringHz, ring, ringT;      /* dzwieczenie: kafle, drewno, blacha */
} Surface;

static const Surface SURF[SF_COUNT] = {
 /*            Hz   dudn  zanik   gora  dol   szum  zanik  ziarna dzwHz  dzw   zanik */
 /* kamien */ { 120, 0.55f, 0.018f, 5200, 700,  0.90f, 0.012f, 0.00f, 1900, 0.10f, 0.010f },
 /* kafle */  { 150, 0.45f, 0.014f, 7000, 1200, 0.80f, 0.009f, 0.00f, 2900, 0.22f, 0.014f },
 /* drewno */ {  95, 0.90f, 0.032f, 2600, 200,  0.55f, 0.016f, 0.00f,  340, 0.45f, 0.040f },
 /* metal */  { 130, 0.50f, 0.022f, 4500, 500,  0.60f, 0.012f, 0.00f,  780, 0.55f, 0.075f },
 /* trawa */  {  80, 0.35f, 0.024f, 3400, 900,  0.55f, 0.055f, 0.25f,    0, 0.00f, 0.000f },
 /* zwir */   {  90, 0.30f, 0.020f, 6000, 800,  0.45f, 0.060f, 1.00f,    0, 0.00f, 0.000f },
 /* snieg */  {  70, 0.40f, 0.035f, 2200, 400,  0.70f, 0.075f, 0.55f,    0, 0.00f, 0.000f },
 /* piasek */ {  75, 0.45f, 0.028f, 1700, 250,  0.80f, 0.065f, 0.15f,    0, 0.00f, 0.000f },
 /* dywan */  {  85, 0.90f, 0.026f,  900, 60,   0.50f, 0.022f, 0.00f,    0, 0.00f, 0.000f },
 /* mokro */  {  90, 0.45f, 0.020f, 4000, 600,  0.85f, 0.080f, 0.30f, 1100, 0.12f, 0.030f },
 /* beton */  { 105, 0.70f, 0.020f, 3600, 350,  0.75f, 0.016f, 0.05f,    0, 0.00f, 0.000f },
 /* asfalt */ { 100, 0.55f, 0.018f, 4200, 600,  0.75f, 0.022f, 0.20f,    0, 0.00f, 0.000f },
 /* pyl */    {  60, 0.80f, 0.050f, 1200, 80,   0.55f, 0.090f, 0.20f,    0, 0.00f, 0.000f },
 /* liscie */ {  75, 0.30f, 0.022f, 6500, 1300, 0.55f, 0.085f, 0.80f,    0, 0.00f, 0.000f },
};

typedef struct { unsigned char surf, echo; } FootDef;    /* echo: poglos 0..100 */

/* kolejnosc jak mapy w mapy.h */
static const FootDef FOOT[NMAPS] = {
 { SF_STONE, 60 }, { SF_STONE, 75 }, { SF_STONE, 40 }, { SF_GRAVEL, 0 }, { SF_TILE, 22 },         /* Bazylika .. Komisariat */
 { SF_CONCRETE, 35 }, { SF_GRAVEL, 0 }, { SF_CONCRETE, 10 }, { SF_WOOD, 0 }, { SF_ASPHALT, 5 },       /* Remiza .. Lotnisko */
 { SF_TILE, 30 }, { SF_TILE, 18 }, { SF_ASPHALT, 0 }, { SF_TILE, 14 }, { SF_GRAVEL, 70 },         /* Szpital .. Kopalnia */
 { SF_GRAVEL, 0 }, { SF_METAL, 30 }, { SF_GRASS, 0 }, { SF_CONCRETE, 40 }, { SF_WOOD, 35 },       /* Plac budowy .. Sad */
 { SF_STONE, 50 }, { SF_DUST, 5 }, { SF_SAND, 0 }, { SF_METAL, 0 }, { SF_LEAVES, 0 },             /* Klasztor .. Las */
 { SF_METAL, 15 }, { SF_STONE, 25 }, { SF_WET, 8 }, { SF_SNOW, 0 }, { SF_WOOD, 14 },              /* Serwerownia .. Piekarnia */
 { SF_GRASS, 0 }, { SF_WOOD, 32 }, { SF_CARPET, 20 }, { SF_SAND, 0 }, { SF_CARPET, 6 },           /* Pasieka .. Open space */
 { SF_CONCRETE, 8 }, { SF_TILE, 10 }, { SF_CONCRETE, 6 }, { SF_STONE, 45 }, { SF_CONCRETE, 28 },    /* Studio .. Warsztat */
 { SF_TILE, 22 }, { SF_WOOD, 30 }, { SF_CARPET, 14 }, { SF_WOOD, 26 }, { SF_ASPHALT, 4 }, { SF_GRASS, 0 },    /* Klaster .. Ladowisko */
 { SF_STONE, 28 }, { SF_STONE, 40 },                                                                  /* Wadowice, Palac */
};

#define FOOT_STEPS 4                      /* warianty kroku; po nich skok (4) i ladowanie (5) */

/* jedno postawienie stopy od chwili "at", dopisane do bufora */
static void addFoot(float *b, int n, float at, float amp, const Surface *s, float pitch)
{
    int i, from = (int)(at * RATE);
    float lp = 0, low = 0, ph = 0, ph2 = 0, g = 0;
    float a = 1.0f - expf(-2 * PI * s->lp / RATE), c = 1.0f - expf(-2 * PI * s->hp / RATE);
    for (i = from; i < n; i++) {
        float t = (float)(i - from) / RATE, x = frand() * 2 - 1, v, band;
        float rise = t < 0.004f ? t / 0.004f : 1.0f;
        lp += (x - lp) * a;
        low += (lp - low) * c;
        band = lp - low;
        ph += 2 * PI * s->thudHz * pitch / RATE;
        v = sinf(ph) * expf(-t / s->thudT) * s->thud;
        v += band * expf(-t / s->noiseT) * s->noise * 1.6f;
        if (s->grain > 0) {
            if (frand() < 0.012f) g = 0.5f + frand();                 /* nowe ziarnko */
            v += band * g * expf(-t / (s->noiseT * 1.4f)) * s->grain * 2.4f;
            g *= 0.93f;
        }
        if (s->ring > 0) {
            ph2 += 2 * PI * s->ringHz * pitch / RATE;
            v += (sinf(ph2) + 0.5f * sinf(ph2 * 1.58f)) * expf(-t / s->ringT) * s->ring * 0.6f;
        }
        b[i] += v * rise * amp;
    }
}

/* variant: 0..3 kroki, 4 wybicie, 5 ladowanie; zwraca bufor (do zwolnienia) */
static short *makeFoot(int map, int variant, int *len)
{
    const FootDef *f = &FOOT[map % 40];
    const Surface *s = &SURF[f->surf];
    float pitch = (0.90f + 0.025f * (float)((map * 7) % 9)) * (1.0f + 0.04f * (float)(variant % FOOT_STEPS - 1));
    float secs = 0.24f + f->echo * 0.0030f + (variant == 5 ? 0.10f : 0), peak = 0.001f, e = 0, loud;
    int n = (int)(secs * RATE), i, k;
    float *b = (float *)calloc(n, sizeof(float)), *dry = (float *)malloc(n * sizeof(float));
    short *out = (short *)malloc(n * sizeof(short));
    if (variant == 4) {                       /* wybicie: szurniecie i krotki wydech */
        addFoot(b, n, 0.0f, 0.8f, s, pitch * 1.15f);
        for (i = 0; i < n; i++) {
            float t = (float)i / RATE;
            e += ((frand() * 2 - 1) - e) * 0.10f;
            if (t < 0.16f) b[i] += e * sinf(PI * t / 0.16f) * 0.9f;
        }
    } else if (variant == 5) {                /* ladowanie: obie stopy, mocniej */
        addFoot(b, n, 0.0f, 1.0f, s, pitch * 0.80f);
        addFoot(b, n, 0.035f, 0.8f, s, pitch * 0.72f);
    } else {                                  /* krok: pieta i palce */
        addFoot(b, n, 0.0f, 1.0f, s, pitch);
        addFoot(b, n, 0.045f + 0.006f * variant, 0.45f, s, pitch * 1.18f);
    }
    memcpy(dry, b, n * sizeof(float));
    for (k = 0; k < 3; k++) {                 /* poglos pomieszczenia */
        static const float DEL[3] = { 0.047f, 0.101f, 0.173f }, GAIN[3] = { 0.55f, 0.38f, 0.26f };
        int d = (int)(DEL[k] * RATE);
        for (i = d; i < n; i++) b[i] += dry[i - d] * GAIN[k] * f->echo / 100.0f;
    }
    for (i = 0; i < n; i++) if (fabsf(b[i]) > peak) peak = fabsf(b[i]);
    loud = variant == 5 ? 26000.0f : variant == 4 ? 18000.0f : 20000.0f;
    for (i = 0; i < n; i++) {
        float fade = i > n - RATE / 50 ? (float)(n - i) / (RATE / 50) : 1.0f;
        out[i] = (short)(b[i] / peak * loud * fade);
    }
    free(b);
    free(dry);
    *len = n;
    return out;
}
