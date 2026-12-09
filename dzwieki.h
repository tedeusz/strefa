/* dzwieki.h - odglosy strzalow. Kazda bron ma wlasny dzwiek zlozony z warstw:
 * trzask czola fali, huk, dudnienie, poglos, stuk zamka. Wszystko liczone w kodzie, bez nagran. */

typedef struct {
    float secs;                     /* dlugosc */
    float crack;                    /* ostry trzask */
    float body, cut, bodyT;         /* huk: glosnosc, filtr (Hz), zanik (s) */
    float f0, thump, thumpT;        /* dudnienie */
    float tail, tailT;              /* poglos */
    float mech;                     /* stuk zamka po tylu sekundach (0: brak) */
    float bolt;                     /* przeladowanie reczne (zamek albo pompka) po tylu sekundach */
    float loud;                     /* glosnosc 0..1 */
    int quiet;                      /* tlumik */
} GunSnd;

/* kolejnosc jak bronie od W_GLOCK do W_M249 */
static const GunSnd GUNSND[24] = {
 /* sek  trzask huk   filtr  zanik  Hz   dudn  zanik  poglos  zanik zamek  pompka glosn tlum */
 { 0.35f, 0.9f, 0.8f, 3800, 0.030f, 170, 0.5f, 0.035f, 0.16f, 0.09f, 0.045f, 0,     0.62f, 0 },   /* Glock-18 */
 { 0.42f, 0.8f, 1.0f, 2500, 0.042f, 120, 0.7f, 0.048f, 0.20f, 0.11f, 0.055f, 0,     0.68f, 0 },   /* USP .45 */
 { 0.37f, 0.9f, 0.9f, 3100, 0.034f, 140, 0.6f, 0.040f, 0.18f, 0.10f, 0.048f, 0,     0.64f, 0 },   /* P228 */
 { 0.85f, 1.0f, 1.3f, 1800, 0.075f,  82, 1.1f, 0.085f, 0.45f, 0.24f, 0.095f, 0,     0.93f, 0 },   /* Desert Eagle */
 { 0.32f, 1.2f, 0.6f, 5200, 0.022f, 230, 0.35f,0.025f, 0.15f, 0.08f, 0.040f, 0,     0.58f, 0 },   /* Five-SeveN */
 { 0.34f, 0.9f, 0.8f, 3500, 0.027f, 155, 0.5f, 0.033f, 0.15f, 0.08f, 0.038f, 0,     0.60f, 0 },   /* Dual Berettas */
 { 1.05f, 0.7f, 1.6f, 1300, 0.115f,  62, 1.2f, 0.105f, 0.50f, 0.28f, 0,      0.52f, 0.96f, 0 },   /* M3 Super 90 */
 { 0.72f, 0.8f, 1.4f, 1600, 0.090f,  70, 1.0f, 0.090f, 0.40f, 0.21f, 0.085f, 0,     0.90f, 0 },   /* XM1014 */
 { 0.22f, 0.9f, 0.9f, 3000, 0.021f, 150, 0.5f, 0.025f, 0.12f, 0.06f, 0.032f, 0,     0.55f, 0 },   /* MAC-10 */
 { 0.20f, 0.1f, 0.7f, 1000, 0.030f, 110, 0.35f,0.022f, 0.04f, 0.04f, 0.030f, 0,     0.32f, 1 },   /* TMP */
 { 0.27f, 0.8f, 0.9f, 2600, 0.028f, 130, 0.55f,0.030f, 0.13f, 0.08f, 0.038f, 0,     0.56f, 0 },   /* MP5 */
 { 0.31f, 0.7f, 1.1f, 1750, 0.036f,  98, 0.75f,0.042f, 0.15f, 0.09f, 0.045f, 0,     0.60f, 0 },   /* UMP45 */
 { 0.20f, 1.1f, 0.7f, 4700, 0.017f, 210, 0.35f,0.020f, 0.11f, 0.06f, 0.028f, 0,     0.52f, 0 },   /* P90 */
 { 0.46f, 1.0f, 1.1f, 2300, 0.046f, 105, 0.8f, 0.052f, 0.28f, 0.16f, 0.055f, 0,     0.76f, 0 },   /* Galil */
 { 0.40f, 1.1f, 0.9f, 3500, 0.037f, 138, 0.65f,0.040f, 0.25f, 0.14f, 0.048f, 0,     0.72f, 0 },   /* Famas */
 { 1.20f, 1.3f, 1.0f, 2900, 0.060f,  95, 0.8f, 0.060f, 0.45f, 0.38f, 0,      0.55f, 0.82f, 0 },   /* Scout */
 { 0.56f, 1.0f, 1.35f,1950, 0.058f,  88, 1.0f, 0.066f, 0.34f, 0.19f, 0.060f, 0,     0.85f, 0 },   /* AK-47 */
 { 0.45f, 1.2f, 1.0f, 3200, 0.040f, 128, 0.7f, 0.044f, 0.28f, 0.16f, 0.050f, 0,     0.76f, 0 },   /* M4A1 */
 { 0.47f, 1.1f, 1.1f, 2700, 0.045f, 115, 0.75f,0.050f, 0.28f, 0.16f, 0.055f, 0,     0.76f, 0 },   /* SG552 */
 { 0.47f, 1.0f, 1.0f, 3000, 0.043f, 120, 0.7f, 0.048f, 0.26f, 0.16f, 0.058f, 0,     0.74f, 0 },   /* AUG */
 { 1.85f, 1.4f, 1.6f, 1650, 0.135f,  52, 1.4f, 0.135f, 0.70f, 0.52f, 0,      0.85f, 1.00f, 0 },   /* AWP */
 { 0.88f, 1.2f, 1.3f, 2200, 0.075f,  80, 1.0f, 0.080f, 0.48f, 0.28f, 0.085f, 0,     0.90f, 0 },   /* G3SG1 */
 { 0.82f, 1.25f,1.2f, 2650, 0.064f,  92, 0.9f, 0.070f, 0.42f, 0.28f, 0.072f, 0,     0.88f, 0 },   /* SG550 */
 { 0.46f, 1.0f, 1.2f, 2100, 0.046f,  95, 0.9f, 0.052f, 0.28f, 0.14f, 0.045f, 0,     0.80f, 0 },   /* M249 */
};

static float lpk(float hz) { return 1.0f - expf(-2 * PI * hz / RATE); }

/* metaliczny stuk (zamek, pompka) */
static void addClick(float *b, int n, float at, float amp, float hz)
{
    int i, from = (int)(at * RATE);
    float lp = 0;
    for (i = from; i < n && i < from + RATE / 25; i++) {
        float t = (float)(i - from) / RATE, x = frand() * 2 - 1;
        lp += (x - lp) * 0.5f;
        b[i] += amp * ((x - lp) * expf(-t / 0.003f) + 0.6f * sinf(2 * PI * hz * t) * expf(-t / 0.006f)
                       + 0.35f * sinf(2 * PI * hz * 1.71f * t) * expf(-t / 0.004f));
    }
}

static short *makeGun(const GunSnd *g, int *len)
{
    int n = (int)(g->secs * RATE), i;
    float *b = (float *)calloc(n, sizeof(float)), *echo = (float *)calloc(n, sizeof(float)), peak = 0.001f;
    float hp = 0, b1 = 0, b2 = 0, t1 = 0, e1 = 0, ph = 0, a = lpk(g->cut), at = lpk(g->cut * 0.4f);
    short *out = (short *)malloc(n * sizeof(short));
    for (i = 0; i < n; i++) {
        float t = (float)i / RATE, x = frand() * 2 - 1, s, f;
        hp += (x - hp) * lpk(1800);
        s = (x - hp) * expf(-t / (g->quiet ? 0.012f : 0.0035f)) * g->crack * 1.7f;
        b1 += (x - b1) * a;
        b2 += (b1 - b2) * a;
        s += b2 * expf(-t / g->bodyT) * g->body * 2.6f;
        f = g->f0 * (1.0f + 1.6f * expf(-t / 0.012f));
        ph += 2 * PI * f / RATE;
        s += sinf(ph) * expf(-t / g->thumpT) * g->thump;
        s = tanhf(s * 1.7f);                                    /* przesterowanie jak przy glosnym wystrzale */
        t1 += (x - t1) * at;
        b[i] = s + t1 * (1.0f - expf(-t / 0.02f)) * expf(-t / g->tailT) * g->tail * 1.4f;
    }
    for (i = 0; i < n; i++) {                                   /* odbicia od scian */
        static const float DEL[3] = { 0.063f, 0.137f, 0.229f }, GAIN[3] = { 0.30f, 0.18f, 0.11f };
        int k;
        float s = 0;
        for (k = 0; k < 3; k++) {
            int j = i - (int)(DEL[k] * RATE);
            if (j >= 0) s += b[j] * GAIN[k];
        }
        e1 += (s - e1) * lpk(1600);
        echo[i] = e1 * (g->quiet ? 0.3f : 1.0f);
    }
    for (i = 0; i < n; i++) b[i] += echo[i];
    if (g->mech > 0) addClick(b, n, g->mech, 0.16f, 2300);
    if (g->bolt > 0) {
        addClick(b, n, g->bolt, 0.30f, 1500);
        addClick(b, n, g->bolt + 0.09f, 0.22f, 2100);
        addClick(b, n, g->bolt + 0.26f, 0.34f, 1250);
    }
    for (i = 0; i < n; i++) if (fabsf(b[i]) > peak) peak = fabsf(b[i]);
    for (i = 0; i < n; i++) {
        float fade = i > n - RATE / 40 ? (float)(n - i) / (RATE / 40) : 1.0f;
        out[i] = (short)(b[i] / peak * g->loud * 30000.0f * fade);
    }
    free(b);
    free(echo);
    *len = n;
    return out;
}
