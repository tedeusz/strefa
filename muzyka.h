/* muzyka.h - delikatna muzyka w tle, inna na kazdej mapie. Petle 8 taktow skladane w kodzie:
 * akordy, bas, melodia, lekkie bebny i odglosy otoczenia. Wlasne kompozycje, losowane raz na mape. */

enum { SC_DUR, SC_MOLL, SC_DOR, SC_PENT, SC_PMOLL, SC_JAP, SC_ARAB, SC_LID };
enum { IN_NONE, IN_ORGAN, IN_STRINGS, IN_SOFT, IN_BELL, IN_PLUCK, IN_FLUTE, IN_ACCORD, IN_BOX, IN_MARIMBA, IN_SYNTH, IN_BRASS };
enum { DR_NONE, DR_HEART, DR_MARCH, DR_TAIKO, DR_TECHNO, DR_BRUSH, DR_ANVIL, DR_SHAKER, DR_BEAT };
enum { AM_NONE, AM_WIND, AM_BIRDS, AM_WAVES, AM_HUM, AM_RAIN, AM_CRICKETS, AM_KEYS, AM_BEES, AM_BUBBLES, AM_CROWD,
       AM_SIREN, AM_RADIO, AM_SLEIGH, AM_DRIPS, AM_CLOCK, AM_FIRE, AM_TRAFFIC };

typedef struct {
    int root, scale, bpm;           /* root: numer nuty MIDI */
    signed char prog[4];            /* stopnie akordow, po 2 takty */
    int pad, lead, bass, drums, amb;
    int dens;                       /* ile procent miejsc w melodii ma nute */
} Music;

#define NMUSIC 48
/* kolejnosc jak mapy w mapy.h */
static const Music MUSIC[NMUSIC] = {
 { 50, SC_MOLL, 58, { 0, 5, 3, 4 }, IN_ORGAN,   IN_BELL,    0, DR_NONE,   AM_NONE,     28 },  /* Bazylika */
 { 48, SC_DOR,  54, { 0, 3, 6, 0 }, IN_ORGAN,   IN_SOFT,    0, DR_NONE,   AM_NONE,     35 },  /* Katedra */
 { 55, SC_DUR,  84, { 0, 3, 4, 0 }, IN_STRINGS, IN_PLUCK,   1, DR_MARCH,  AM_NONE,     55 },  /* Zamek krolewski */
 { 57, SC_DUR,  72, { 0, 4, 5, 3 }, IN_STRINGS, IN_FLUTE,   0, DR_NONE,   AM_BIRDS,    50 },  /* Ogrody palacowe */
 { 45, SC_MOLL, 90, { 0, 0, 5, 4 }, IN_STRINGS, IN_SYNTH,   1, DR_BRUSH,  AM_RADIO,    25 },  /* Komisariat */
 { 47, SC_MOLL, 96, { 0, 5, 6, 4 }, IN_STRINGS, IN_BRASS,   1, DR_HEART,  AM_SIREN,    22 },  /* Remiza */
 { 43, SC_MOLL, 92, { 0, 3, 0, 4 }, IN_STRINGS, IN_BRASS,   1, DR_MARCH,  AM_WIND,     22 },  /* Baza wojskowa */
 { 43, SC_MOLL, 84, { 0, 5, 3, 4 }, IN_SOFT,    IN_ACCORD,  1, DR_BRUSH,  AM_TRAFFIC,  40 },  /* Skwer pod sklepem */
 { 41, SC_MOLL, 88, { 0, 3, 5, 4 }, IN_SYNTH,   IN_PLUCK,   1, DR_HEART,  AM_TRAFFIC,  45 },  /* Rynek w Brudnowie (szemrana okolica) */
 { 60, SC_LID,  76, { 0, 1, 0, 4 }, IN_SOFT,    IN_BELL,    0, DR_NONE,   AM_WIND,     25 },  /* Lotnisko */
 { 57, SC_MOLL, 66, { 0, 5, 2, 4 }, IN_SOFT,    IN_BOX,     0, DR_HEART,  AM_HUM,      30 },  /* Szpital */
 { 60, SC_DUR,  70, { 0, 5, 3, 4 }, IN_SOFT,    IN_MARIMBA, 0, DR_NONE,   AM_CLOCK,    35 },  /* Przychodnia */
 { 45, SC_MOLL,104, { 0, 0, 5, 6 }, IN_STRINGS, IN_SYNTH,   1, DR_HEART,  AM_TRAFFIC,  20 },  /* Wypadek na drodze */
 { 55, SC_DUR, 108, { 0, 4, 1, 4 }, IN_SOFT,    IN_MARIMBA, 1, DR_SHAKER, AM_BUBBLES,  60 },  /* Kuchnia */
 { 38, SC_PMOLL,62, { 0, 3, 0, 2 }, IN_SOFT,    IN_PLUCK,   0, DR_HEART,  AM_DRIPS,    22 },  /* Kopalnia */
 { 45, SC_DOR,  98, { 0, 3, 0, 6 }, IN_SOFT,    IN_SYNTH,   1, DR_ANVIL,  AM_TRAFFIC,  35 },  /* Plac budowy */
 { 40, SC_MOLL, 80, { 0, 1, 0, 6 }, IN_SOFT,    IN_SYNTH,   1, DR_NONE,   AM_HUM,      25 },  /* Rozdzielnia */
 { 55, SC_PENT, 88, { 0, 3, 4, 0 }, IN_SOFT,    IN_FLUTE,   1, DR_SHAKER, AM_CRICKETS, 50 },  /* Gospodarstwo */
 { 53, SC_DUR, 102, { 0, 5, 1, 4 }, IN_SOFT,    IN_PLUCK,   1, DR_BRUSH,  AM_CLOCK,    55 },  /* Sortownia */
 { 46, SC_MOLL, 68, { 0, 3, 4, 0 }, IN_STRINGS, IN_PLUCK,   1, DR_NONE,   AM_CLOCK,    35 },  /* Sad */
 { 50, SC_DOR,  52, { 0, 6, 3, 0 }, IN_ORGAN,   IN_FLUTE,   0, DR_NONE,   AM_BIRDS,    28 },  /* Klasztor */
 { 52, SC_LID,  60, { 0, 1, 4, 1 }, IN_SOFT,    IN_BELL,    0, DR_NONE,   AM_RADIO,    22 },  /* Baza ksiezycowa */
 { 60, SC_DUR, 116, { 0, 4, 4, 0 }, IN_SOFT,    IN_ACCORD,  1, DR_BRUSH,  AM_CROWD,    75 },  /* Cyrk */
 { 52, SC_MOLL, 74, { 0, 5, 3, 4 }, IN_STRINGS, IN_ACCORD,  1, DR_NONE,   AM_WIND,     38 },  /* Dachy kamienic */
 { 50, SC_PMOLL,64, { 0, 2, 3, 0 }, IN_SOFT,    IN_FLUTE,   0, DR_NONE,   AM_BIRDS,    35 },  /* Las */
 { 45, SC_MOLL,110, { 0, 5, 2, 6 }, IN_SOFT,    IN_SYNTH,   1, DR_TECHNO, AM_HUM,      55 },  /* Serwerownia */
 { 43, SC_MOLL, 80, { 0, 0, 3, 4 }, IN_STRINGS, IN_PLUCK,   1, DR_ANVIL,  AM_FIRE,     28 },  /* Kuznia */
 { 49, SC_MOLL,100, { 0, 5, 6, 4 }, IN_STRINGS, IN_SYNTH,   1, DR_TECHNO, AM_RAIN,     45 },  /* Dzielnica neonow */
 { 60, SC_DUR,  90, { 0, 3, 4, 0 }, IN_STRINGS, IN_BOX,     1, DR_NONE,   AM_SLEIGH,   65 },  /* Wioska Mikolaja */
 { 57, SC_DUR,  78, { 0, 5, 3, 4 }, IN_SOFT,    IN_PLUCK,   1, DR_BRUSH,  AM_FIRE,     45 },  /* Piekarnia */
 { 55, SC_PENT, 76, { 0, 3, 0, 4 }, IN_SOFT,    IN_FLUTE,   0, DR_NONE,   AM_BEES,     45 },  /* Pasieka */
 { 50, SC_DOR,  94, { 0, 3, 0, 4 }, IN_SOFT,    IN_MARIMBA, 1, DR_SHAKER, AM_TRAFFIC,  42 },  /* Kamienica w remoncie */
 { 50, SC_JAP,  66, { 0, 3, 0, 1 }, IN_SOFT,    IN_PLUCK,   0, DR_TAIKO,  AM_WIND,     38 },  /* Dojo */
 { 57, SC_DUR, 112, { 0, 4, 5, 3 }, IN_SOFT,    IN_MARIMBA, 1, DR_SHAKER, AM_CROWD,    50 },  /* Korty tenisowe */
 { 53, SC_LID,  86, { 0, 1, 5, 4 }, IN_SOFT,    IN_BOX,     1, DR_BRUSH,  AM_KEYS,     35 },  /* Open space */
 { 50, SC_DUR,  80, { 0, 3, 4, 0 }, IN_SOFT,    IN_PLUCK,   0, DR_BRUSH,  AM_BIRDS,    32 },  /* Domowa elektrownia */
 { 52, SC_ARAB, 96, { 0, 1, 0, 6 }, IN_SOFT,    IN_PLUCK,   1, DR_SHAKER, AM_FIRE,     62 },  /* Bar z kebabem */
 { 45, SC_PMOLL,86, { 0, 2, 3, 1 }, IN_STRINGS, IN_PLUCK,   1, DR_BEAT,   AM_TRAFFIC,  32 },  /* Osiedle */
 { 41, SC_DOR,  72, { 0, 6, 3, 4 }, IN_STRINGS, IN_BRASS,   0, DR_TAIKO,  AM_NONE,     28 },  /* Zbrojownia */
 { 43, SC_PMOLL,104,{ 0, 0, 3, 2 }, IN_SOFT,    IN_SYNTH,   1, DR_BEAT,   AM_HUM,      30 },  /* Warsztat */
 { 47, SC_LID, 118, { 0, 1, 4, 5 }, IN_SOFT,    IN_MARIMBA, 1, DR_TECHNO, AM_HUM,      45 },  /* Klaster Kubernetesa */
 { 57, SC_DUR,  70, { 0, 3, 4, 0 }, IN_STRINGS, IN_PLUCK,   0, DR_NONE,   AM_CLOCK,    30 },  /* Katedra matematyki */
 { 53, SC_DOR,  96, { 0, 3, 0, 4 }, IN_SOFT,    IN_BOX,     1, DR_BRUSH,  AM_KEYS,     40 },  /* Redakcja */
 { 52, SC_PENT,104, { 0, 3, 4, 0 }, IN_SOFT,    IN_ACCORD,  1, DR_SHAKER, AM_CROWD,    55 },  /* Pub po wdrozeniu */
 { 57, SC_DUR, 124, { 0, 4, 5, 3 }, IN_SOFT,    IN_MARIMBA, 1, DR_SHAKER, AM_BIRDS,    55 },  /* Park biegowy */
 { 55, SC_DUR, 100, { 0, 5, 3, 4 }, IN_STRINGS, IN_BRASS,   1, DR_MARCH,  AM_WIND,     40 },  /* Ladowisko skoczkow */
 { 55, SC_DUR,  66, { 0, 3, 4, 0 }, IN_ORGAN,   IN_BELL,    0, DR_NONE,   AM_BIRDS,    30 },  /* Wadowice */
 { 48, SC_DOR,  76, { 0, 4, 3, 0 }, IN_STRINGS, IN_BRASS,   0, DR_MARCH,  AM_NONE,     28 }   /* Palac Prezydencki */
};

static unsigned musicSeed;
static float mrand(void)
{
    musicSeed = musicSeed * 1103515245u + 12345u;
    return (float)((musicSeed >> 16) & 32767) / 32767.0f;
}

static int midiOf(const Music *m, int degree)
{
    static const signed char SC[8][8] = {
        { 7, 0, 2, 4, 5, 7, 9, 11 }, { 7, 0, 2, 3, 5, 7, 8, 10 }, { 7, 0, 2, 3, 5, 7, 9, 10 }, { 5, 0, 2, 4, 7, 9 },
        { 5, 0, 3, 5, 7, 10 }, { 5, 0, 1, 5, 7, 8 }, { 7, 0, 1, 4, 5, 7, 8, 10 }, { 7, 0, 2, 4, 6, 7, 9, 11 } };
    int len = SC[m->scale][0], oct = 0;
    while (degree < 0) { degree += len; oct--; }
    while (degree >= len) { degree -= len; oct++; }
    return m->root + 12 * oct + SC[m->scale][1 + degree];
}
static float hzOf(int midi) { return 440.0f * powf(2.0f, (midi - 69) / 12.0f); }

/* jedna nuta dopisana do petli (to, co wystaje, zawija sie na poczatek) */
static void addNote(float *b, int len, float at, float dur, float hz, int instr, float amp)
{
    int from = (int)(at * RATE), i, n, per = 0, k = 0;
    float att = 0.01f, rel = 0.12f, ring = 0, ph = 0, lp = 0, ks[600];
    if (instr == IN_NONE) return;
    if (instr == IN_ORGAN) { att = 0.18f; rel = 0.45f; }
    else if (instr == IN_STRINGS) { att = 0.55f; rel = 0.70f; }
    else if (instr == IN_SOFT) { att = 0.35f; rel = 0.60f; }
    else if (instr == IN_FLUTE) { att = 0.08f; rel = 0.18f; }
    else if (instr == IN_ACCORD || instr == IN_BRASS) { att = 0.06f; rel = 0.14f; }
    else if (instr == IN_BELL) ring = 1.1f;
    else if (instr == IN_BOX) ring = 0.55f;
    else if (instr == IN_MARIMBA) ring = 0.22f;
    else if (instr == IN_SYNTH) ring = 0.35f;
    else if (instr == IN_PLUCK) {
        ring = 0.9f;
        per = (int)(RATE / hz);
        if (per > 600) per = 600;
        if (per < 4) per = 4;
        for (i = 0; i < per; i++) ks[i] = mrand() * 2 - 1;
    }
    n = (int)((ring > 0 ? (dur > ring * 2.5f ? dur : ring * 2.5f) : dur + rel) * RATE);
    for (i = 0; i < n; i++) {
        float t = (float)i / RATE, env, s = 0, w;
        env = t < att ? t / att : 1.0f;
        if (ring > 0) env *= expf(-t / ring);
        else if (t > dur) env *= clampf(1.0f - (t - dur) / rel, 0, 1);
        if (i > n - 200) env *= (n - i) / 200.0f;
        ph += 2 * PI * hz / RATE;
        if (ph > 2 * PI * 64) ph -= 2 * PI * 64;
        w = ph;
        switch (instr) {
        case IN_ORGAN:   s = sinf(w) + 0.5f * sinf(2 * w) + 0.22f * sinf(3 * w) + 0.12f * sinf(4 * w); s *= 0.55f; break;
        case IN_STRINGS: s = sinf(w) + 0.45f * sinf(2 * w * 1.003f) + 0.28f * sinf(3 * w * 0.997f) + sinf(w * 1.006f) * 0.6f;
                         s *= 0.45f; break;
        case IN_SOFT:    s = sinf(w) + 0.18f * sinf(2 * w) + 0.35f * sinf(w * 1.004f); s *= 0.7f; break;
        case IN_BELL:    s = sinf(w) + 0.45f * sinf(2.76f * w) * expf(-t * 4) + 0.2f * sinf(5.4f * w) * expf(-t * 9); break;
        case IN_PLUCK: {
            float v = ks[k], nx = ks[(k + 1) % per];
            ks[k] = (v + nx) * 0.497f;
            k = (k + 1) % per;
            s = v * 1.3f;
            env = i > n - 200 ? (n - i) / 200.0f : 1.0f;
        } break;
        case IN_FLUTE:   lp += ((mrand() * 2 - 1) - lp) * 0.25f;
                         s = sinf(w + 0.35f * sinf(2 * PI * 5.2f * t) * clampf(t * 2, 0, 1)) + 0.12f * sinf(2 * w) + lp * 0.12f; break;
        case IN_ACCORD:  s = sinf(w) + 0.5f * sinf(3 * w) + 0.28f * sinf(5 * w) + 0.5f * sinf(2 * w * 1.005f); s *= 0.45f; break;
        case IN_BOX:     s = sinf(2 * w) + 0.3f * sinf(5.02f * w) * expf(-t * 6); break;
        case IN_MARIMBA: s = sinf(w) + 0.35f * sinf(4 * w) * expf(-t * 18); break;
        case IN_SYNTH:   s = sinf(w) > 0 ? 0.6f : -0.6f; lp += (s - lp) * 0.16f; s = lp; break;
        case IN_BRASS:   s = sinf(w) + 0.5f * sinf(2 * w) + 0.34f * sinf(3 * w) + 0.2f * sinf(4 * w) * clampf(t * 8, 0, 1);
                         s *= 0.5f; break;
        }
        b[(from + i) % len] += s * env * amp;
    }
}

/* uderzenie perkusji: ton opadajacy z f0 plus szum */
static void addHit(float *b, int len, float at, float f0, float f1, float tone, float noise, float hp, float decay, float amp)
{
    int from = (int)(at * RATE), n = (int)(decay * 5 * RATE), i;
    float ph = 0, lp = 0;
    for (i = 0; i < n; i++) {
        float t = (float)i / RATE, x = mrand() * 2 - 1, env = expf(-t / decay);
        if (i > n - 100) env *= (n - i) / 100.0f;
        ph += 2 * PI * (f1 + (f0 - f1) * expf(-t / 0.03f)) / RATE;
        lp += (x - lp) * hp;
        b[(from + i) % len] += (sinf(ph) * tone + (x - lp) * noise) * env * amp;
    }
}

static void addDrums(float *b, int len, int kind, float beat)
{
    int bar, k;
    for (bar = 0; bar < 8; bar++) {
        float t = bar * 4 * beat;
        switch (kind) {
        case DR_HEART:
            addHit(b, len, t, 90, 45, 1, 0, 0.1f, 0.08f, 0.45f);
            addHit(b, len, t + beat * 0.45f, 80, 40, 1, 0, 0.1f, 0.07f, 0.30f);
            break;
        case DR_MARCH:
            for (k = 0; k < 8; k++) addHit(b, len, t + k * beat / 2, 200, 180, 0.2f, 0.7f, 0.3f, 0.035f, k % 4 == 0 ? 0.20f : 0.09f);
            addHit(b, len, t + 7.5f * beat / 2, 200, 180, 0.2f, 0.7f, 0.3f, 0.03f, 0.08f);
            addHit(b, len, t, 110, 55, 1, 0, 0.1f, 0.10f, 0.30f);
            break;
        case DR_TAIKO:
            addHit(b, len, t, 120, 58, 1, 0.2f, 0.05f, 0.22f, 0.55f);
            addHit(b, len, t + 2.5f * beat, 110, 58, 1, 0.2f, 0.05f, 0.18f, 0.30f);
            if (bar % 2) addHit(b, len, t + 3.5f * beat, 150, 80, 1, 0.3f, 0.1f, 0.12f, 0.28f);
            break;
        case DR_TECHNO:
            for (k = 0; k < 4; k++) {
                addHit(b, len, t + k * beat, 130, 48, 1, 0, 0.1f, 0.07f, 0.36f);
                addHit(b, len, t + (k + 0.5f) * beat, 0, 0, 0, 1, 0.8f, 0.018f, 0.10f);
            }
            break;
        case DR_BRUSH:
            addHit(b, len, t, 100, 55, 1, 0, 0.1f, 0.08f, 0.24f);
            addHit(b, len, t + 2 * beat, 100, 55, 1, 0, 0.1f, 0.08f, 0.18f);
            addHit(b, len, t + beat, 0, 0, 0, 1, 0.45f, 0.07f, 0.09f);
            addHit(b, len, t + 3 * beat, 0, 0, 0, 1, 0.45f, 0.07f, 0.09f);
            break;
        case DR_ANVIL:
            addHit(b, len, t, 100, 50, 1, 0.1f, 0.1f, 0.10f, 0.34f);
            addNote(b, len, t + beat, 0.1f, 1870, IN_BELL, 0.05f);
            addNote(b, len, t + 3 * beat, 0.1f, bar % 2 ? 1660 : 1870, IN_BELL, 0.045f);
            break;
        case DR_SHAKER:
            for (k = 0; k < 8; k++) addHit(b, len, t + k * beat / 2, 0, 0, 0, 1, 0.75f, 0.022f, k % 2 ? 0.085f : 0.045f);
            break;
        case DR_BEAT:
            addHit(b, len, t, 120, 46, 1, 0, 0.1f, 0.11f, 0.42f);
            addHit(b, len, t + 2.5f * beat, 120, 46, 1, 0, 0.1f, 0.10f, 0.32f);
            addHit(b, len, t + beat, 190, 170, 0.35f, 0.8f, 0.3f, 0.055f, 0.17f);
            addHit(b, len, t + 3 * beat, 190, 170, 0.35f, 0.8f, 0.3f, 0.055f, 0.17f);
            for (k = 0; k < 8; k++) addHit(b, len, t + k * beat / 2, 0, 0, 0, 1, 0.85f, 0.014f, 0.05f);
            break;
        }
    }
}

static void addAmbient(float *b, int len, int kind)
{
    float secs = (float)len / RATE, t;
    int i, k;
    float lp = 0, lp2 = 0;
    switch (kind) {
    case AM_WIND: case AM_WAVES: case AM_RAIN: case AM_CROWD: case AM_TRAFFIC: case AM_BEES: case AM_HUM:
        for (i = 0; i < len; i++) {
            float x = mrand() * 2 - 1, p = (float)i / len, s = 0;
            float edge = clampf((p < 0.5f ? p : 1 - p) * secs / 0.4f, 0, 1);        /* bez trzasku na zapetleniu */
            t = (float)i / RATE;
            if (kind == AM_WIND)   { lp += (x - lp) * 0.04f; s = lp * (0.55f + 0.45f * sinf(2 * PI * 3 * p)) * 0.55f; }
            if (kind == AM_WAVES)  { lp += (x - lp) * 0.10f; s = lp * powf(0.5f - 0.5f * cosf(2 * PI * 5 * p), 2) * 0.6f; }
            if (kind == AM_RAIN)   { lp += (x - lp) * 0.6f; s = (x - lp) * 0.10f; }
            if (kind == AM_CROWD)  { lp += (x - lp) * 0.10f; lp2 += (lp - lp2) * 0.02f;
                                     s = (lp - lp2) * (0.6f + 0.4f * sinf(t * 7.3f) * sinf(t * 3.1f)) * 0.45f; }
            if (kind == AM_TRAFFIC){ lp += (x - lp) * 0.015f; s = lp * (0.7f + 0.3f * sinf(2 * PI * 4 * p)) * 1.0f; }
            if (kind == AM_BEES)   { float w = 2 * PI * 212 * t + 5 * sinf(t * 6.1f);
                                     s = (sinf(w) + 0.5f * sinf(2 * w) + 0.3f * sinf(3 * w)) * 0.045f * (0.5f + 0.5f * sinf(2 * PI * 6 * p)); }
            if (kind == AM_HUM)    s = (sinf(2 * PI * 50 * t) + 0.6f * sinf(2 * PI * 100 * t) + 0.25f * sinf(2 * PI * 150 * t)) * 0.075f;
            b[i] += s * edge;
        }
        break;
    default: break;
    }
    for (k = 0, t = mrand() * 1.5f; t < secs - 1.0f; k++) {        /* pojedyncze odglosy */
        float step = 2.0f;
        switch (kind) {
        case AM_BIRDS:
            for (i = 0; i < 2 + (int)(mrand() * 4); i++)
                addHit(b, len, t + i * 0.12f, 3600 + mrand() * 1600, 2300 + mrand() * 900, 1, 0, 0.1f, 0.03f, 0.09f);
            step = 1.2f + mrand() * 3; break;
        case AM_CRICKETS:
            for (i = 0; i < 4; i++) addHit(b, len, t + i * 0.045f, 4300, 4300, 1, 0, 0.1f, 0.012f, 0.05f);
            step = 0.45f + mrand() * 0.5f; break;
        case AM_KEYS:     addHit(b, len, t, 1800, 900, 0.3f, 0.7f, 0.6f, 0.006f, 0.12f); step = mrand() < 0.8f ? 0.09f + mrand() * 0.12f : 1.0f + mrand() * 2; break;
        case AM_BUBBLES:  addHit(b, len, t, 220 + mrand() * 300, 700 + mrand() * 500, 1, 0, 0.1f, 0.03f, 0.07f); step = 0.1f + mrand() * 0.6f; break;
        case AM_DRIPS:    addHit(b, len, t, 900, 1700 + mrand() * 600, 1, 0, 0.1f, 0.04f, 0.11f);
                          addHit(b, len, t + 0.23f, 900, 1700, 1, 0, 0.1f, 0.04f, 0.035f); step = 1.0f + mrand() * 2.5f; break;
        case AM_CLOCK:    addHit(b, len, t, k % 2 ? 2100 : 2600, k % 2 ? 2100 : 2600, 0.5f, 0.5f, 0.7f, 0.006f, 0.09f); step = 0.5f; break;
        case AM_FIRE:     addHit(b, len, t, 600, 300, 0.2f, 1, 0.4f, 0.004f + mrand() * 0.006f, 0.04f + mrand() * 0.10f); step = 0.03f + mrand() * 0.22f; break;
        case AM_SLEIGH:
            for (i = 0; i < 3; i++) addHit(b, len, t + i * 0.015f, 3100 + i * 640, 3100 + i * 640, 1, 0.15f, 0.8f, 0.05f, 0.035f);
            step = 60.0f / 90.0f / 2; break;
        case AM_SIREN:    for (i = 0; i < 8; i++) addNote(b, len, t + i * 0.55f, 0.5f, i % 2 ? 585 : 440, IN_FLUTE, 0.045f); step = 11 + mrand() * 6; break;
        case AM_RADIO:    for (i = 0; i < 3; i++) addNote(b, len, t + i * 0.09f, 0.05f, 1400 + 300 * (int)(mrand() * 3), IN_SOFT, 0.05f);
                          addHit(b, len, t + 0.4f, 0, 0, 0, 1, 0.5f, 0.07f, 0.06f); step = 4 + mrand() * 6; break;
        case AM_TRAFFIC:  if (mrand() < 0.5f) addNote(b, len, t, 0.25f, 370, IN_ACCORD, 0.03f); step = 6 + mrand() * 6; break;
        default:          step = secs; break;
        }
        t += step;
    }
}

/* petla dla mapy; zwraca bufor (do zwolnienia) i jego dlugosc */
static short *makeMusic(int map, int *outLen)
{
    const Music *m = &MUSIC[map % NMUSIC];
    float beat = 60.0f / m->bpm, bar = 4 * beat, peak = 0.001f, mel[4][8];
    int len = (int)(8 * bar * RATE), i, c, k, step, deg = 7;
    float *b = (float *)calloc(len, sizeof(float));
    short *out = (short *)malloc(len * sizeof(short));
    musicSeed = 7919u * (unsigned)(map + 1);
    for (c = 0; c < 4; c++) {                                       /* akordy i bas */
        int d = m->prog[c];
        float at = c * 2 * bar;
        for (k = 0; k < 3; k++) addNote(b, len, at, 2 * bar, hzOf(midiOf(m, d + 2 * k)), m->pad, 0.105f);
        addNote(b, len, at, 2 * bar, hzOf(midiOf(m, d) - 12), IN_SOFT, 0.10f);
        if (m->bass)
            for (k = 0; k < 8; k++)
                if (k % 2 == 0 || mrand() < 0.3f)
                    addNote(b, len, at + k * beat, beat * 0.8f, hzOf(midiOf(m, k % 4 == 2 ? d + 4 : d) - 12), IN_MARIMBA, 0.17f);
    }
    for (c = 0; c < 4; c++)                                         /* temat: 4 miejsca na takt, powtarzany */
        for (k = 0; k < 8; k++) {
            mel[c][k] = -100;
            if ((int)(mrand() * 100) < (k % 2 ? m->dens * 2 / 3 : m->dens)) {
                deg += (int)(mrand() * 5) - 2;
                if (deg < 4) deg += 2;
                if (deg > 12) deg -= 2;
                mel[c][k] = (float)deg;
            }
        }
    for (i = 0; i < 8; i++)
        for (step = 0; step < 8; step++) {
            int d = (int)mel[i % 4][step];
            if (d < -50) continue;
            if (step % 4 == 0) {                                    /* mocna czesc taktu: skladnik akordu */
                int chord = m->prog[i / 2], rel = ((d - chord) % 7 + 7) % 7;
                if (rel % 2) d--;
            }
            if (i == 7 && step > 4) continue;                       /* oddech przed powtorka */
            addNote(b, len, i * bar + step * beat / 2, beat * (step % 2 ? 0.45f : 0.9f), hzOf(midiOf(m, d)), m->lead,
                    m->lead == IN_FLUTE || m->lead == IN_BOX ? 0.13f : 0.15f);
        }
    addDrums(b, len, m->drums, beat);
    addAmbient(b, len, m->amb);
    for (i = 0; i < len; i++) if (fabsf(b[i]) > peak) peak = fabsf(b[i]);
    for (i = 0; i < len; i++) out[i] = (short)(b[i] / peak * 24000.0f);
    free(b);
    *outLen = len;
    return out;
}
