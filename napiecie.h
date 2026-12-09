/* napiecie.h - ostatnie 10 sekund rundy dla Ciemnych (muzyka przyspiesza, serce, werbel i uderzenie w chwili zero)
 * oraz dramatyczny odglos na starcie rundy, gdy ktorejs druzynie brakuje jednego punktu do wygranej.
 * Wszystko skladane w kodzie, wlasne. Wlaczany w strefa.c po fanfary.h; miksuje mixSample(). */

#define DRAMA_FROM 10.0f                      /* tyle sekund przed koncem czasu */
#define DRAMA_LEN 12.6f                       /* z wybrzmieniem uderzenia */
#define STING_LEN 5.0f

static short *dramaBuf, *stingBuf;
static int dramaLen, dramaPos, dramaOn, stingLen, stingPos, stingOn, stingMap = -1;

/* ton z przestrajaniem od f0 do f1; shape: 0 sinus, 1 prostokat, 2 pila; trem: drzenie glosnosci (Hz) */
static void addTone(float *b, int len, float at, float dur, float f0, float f1, int shape, float trem, float amp)
{
    int from = (int)(at * RATE), n = (int)(dur * RATE), i;
    float ph = 0, lp = 0;
    for (i = 0; i < n && from + i < len; i++) {
        float u = (float)i / n, t = (float)i / RATE, s, env = clampf(t * 40, 0, 1) * clampf((dur - t) * 12, 0, 1);
        ph += (f0 + (f1 - f0) * u) / RATE;
        ph -= floorf(ph);
        s = shape == 0 ? sinf(2 * PI * ph) : shape == 1 ? (ph < 0.5f ? 0.6f : -0.6f) : 2 * ph - 1;
        lp += (s - lp) * (shape ? 0.35f : 1.0f);
        if (trem > 0) env *= 0.6f + 0.4f * sinf(2 * PI * trem * t);
        b[from + i] += lp * env * amp;
    }
}

/* szum, ktory narasta i rozjasnia sie (peak: w ktorej czesci czasu jest najglosniej) */
static void addRush(float *b, int len, float at, float dur, float peak, float amp)
{
    int from = (int)(at * RATE), n = (int)(dur * RATE), i;
    float lp = 0;
    for (i = 0; i < n && from + i < len; i++) {
        float u = (float)i / n, env = u < peak ? (u / peak) * (u / peak) : clampf((1 - u) / (1 - peak + 0.001f), 0, 1);
        lp += ((mrand() * 2 - 1) - lp) * (0.02f + 0.45f * env);
        b[from + i] += lp * env * amp;
    }
}

static short *finishBuf(float *b, int len)
{
    short *out = (short *)malloc(len * sizeof(short));
    float peak = 0.001f;
    int i;
    for (i = 0; i < len; i++) if (fabsf(b[i]) > peak) peak = fabsf(b[i]);
    for (i = 0; i < len; i++) out[i] = (short)(b[i] / peak * 26000.0f * clampf((float)(len - i) / (0.2f * RATE), 0, 1));
    free(b);
    return out;
}

static void makeDrama(void)
{
    int len = (int)(DRAMA_LEN * RATE), k;
    float *b = (float *)calloc(len, sizeof(float)), t;
    musicSeed = 4242u;
    for (t = 0; t < 9.75f; ) {                              /* serce coraz szybciej */
        float u = t / DRAMA_FROM, iv = 1.0f - 0.72f * u;
        addHit(b, len, t, 90, 45, 1, 0, 0.1f, 0.08f, 0.30f + 0.35f * u);
        addHit(b, len, t + iv * 0.32f, 80, 40, 1, 0, 0.1f, 0.07f, 0.20f + 0.25f * u);
        t += iv;
    }
    for (t = 0, k = 0; t < 9.8f; t += t < 7 ? 0.5f : 0.25f, k++)       /* zegar */
        addHit(b, len, t, k % 2 ? 2100.0f : 2600.0f, k % 2 ? 2100.0f : 2600.0f, 0.5f, 0.5f, 0.7f, 0.006f, 0.10f + 0.012f * t);
    for (k = 0; k < 8; k++) {                               /* smyczki co pol tonu w gore */
        float hz = 110.0f * powf(2.0f, k / 12.0f), at = k * 1.25f;
        addNote(b, len, at, 1.3f, hz, IN_STRINGS, 0.040f + 0.012f * k);
        addNote(b, len, at, 1.3f, hz * 1.0595f, IN_STRINGS, 0.025f + 0.010f * k);
    }
    for (t = 5.0f; t < 9.9f; t += 0.125f)                   /* nerwowe powtarzane nuty */
        addNote(b, len, t, 0.07f, 440.0f * powf(2.0f, (float)(int)((t - 5) / 1.25f) / 12.0f), IN_SYNTH, 0.015f + 0.011f * (t - 5));
    for (t = 6.0f; t < 9.9f; t += 1.0f / (9.0f + 5.0f * (t - 6)))      /* werbel */
        addHit(b, len, t, 200, 180, 0.2f, 0.8f, 0.3f, 0.028f, 0.05f + 0.07f * (t - 6));
    addRush(b, len, 7.0f, 2.95f, 0.99f, 0.55f);
    addHit(b, len, DRAMA_FROM, 130, 30, 1, 0.1f, 0.05f, 0.45f, 1.25f);           /* chwila zero */
    addHit(b, len, DRAMA_FROM, 0, 0, 0, 1, 0.85f, 0.35f, 0.45f);
    addNote(b, len, DRAMA_FROM, 1.4f, 55.0f, IN_BRASS, 0.34f);
    addNote(b, len, DRAMA_FROM, 1.4f, 110.0f, IN_BRASS, 0.28f);
    addNote(b, len, DRAMA_FROM, 1.4f, 130.8f, IN_BRASS, 0.20f);
    addNote(b, len, DRAMA_FROM, 1.4f, 164.8f, IN_BRASS, 0.16f);
    dramaBuf = finishBuf(b, len);
    dramaLen = len;
}

/* charakterystyczny odglos miejsca (zawodu); kolejnosc jak mapy */
enum { SG_BELLS, SG_FANFARE, SG_NATURE, SG_SIREN, SG_HORN, SG_JET, SG_MONITOR, SG_POTS, SG_METAL, SG_ELECTRIC,
       SG_KNOCK, SG_CIRCUS, SG_SLEIGH, SG_BEES, SG_GONG, SG_WHISTLE, SG_ALARM, SG_BASS };
static const unsigned char STING_OF[NMUSIC] = {
    SG_BELLS, SG_BELLS, SG_FANFARE, SG_NATURE, SG_SIREN, SG_SIREN, SG_FANFARE, SG_BELLS, SG_HORN, SG_JET,
    SG_MONITOR, SG_MONITOR, SG_SIREN, SG_POTS, SG_METAL, SG_METAL, SG_ELECTRIC, SG_NATURE, SG_KNOCK, SG_KNOCK,
    SG_BELLS, SG_JET, SG_CIRCUS, SG_NATURE, SG_NATURE, SG_ELECTRIC, SG_METAL, SG_ELECTRIC, SG_SLEIGH, SG_POTS,
    SG_BEES, SG_METAL, SG_GONG, SG_WHISTLE, SG_ALARM, SG_BASS, SG_POTS, SG_ALARM, SG_METAL, SG_METAL
};

static void addSignature(float *b, int len, int kind)
{
    int i;
    float t;
    switch (kind) {
    case SG_BELLS:
        for (i = 0; i < 3; i++) { addNote(b, len, 0.15f + i * 0.9f, 0.1f, 196, IN_BELL, 0.42f); addNote(b, len, 0.15f + i * 0.9f, 0.1f, 392, IN_BELL, 0.16f); }
        break;
    case SG_FANFARE:
        for (i = 0; i < 3; i++) addNote(b, len, 0.15f + i * 0.22f, 0.15f, 392, IN_BRASS, 0.34f);
        addNote(b, len, 0.9f, 1.3f, 523.3f, IN_BRASS, 0.32f);
        addNote(b, len, 0.9f, 1.3f, 622.3f, IN_BRASS, 0.22f);
        break;
    case SG_NATURE:                                          /* kruki i wiatr */
        addRush(b, len, 0.0f, 3.6f, 0.4f, 0.8f);
        for (i = 0; i < 4; i++) { t = 0.5f + i * 0.55f + (i > 1 ? 0.35f : 0); addTone(b, len, t, 0.24f, 720, 470, 2, 55, 0.30f); }
        break;
    case SG_SIREN:
        for (i = 0; i < 2; i++) { addTone(b, len, 0.1f + i * 1.5f, 0.75f, 600, 1300, 1, 0, 0.17f); addTone(b, len, 0.85f + i * 1.5f, 0.75f, 1300, 600, 1, 0, 0.17f); }
        break;
    case SG_HORN:
        for (i = 0; i < 2; i++) { addTone(b, len, 0.15f + i * 1.6f, 1.25f, 87, 87, 2, 0, 0.30f); addTone(b, len, 0.15f + i * 1.6f, 1.25f, 110, 110, 2, 0, 0.22f); }
        break;
    case SG_JET:
        addRush(b, len, 0.0f, 3.8f, 0.55f, 1.5f);
        addTone(b, len, 0.3f, 3.0f, 300, 1500, 0, 0, 0.07f);
        break;
    case SG_MONITOR: {
        static const float AT[6] = { 0.0f, 0.42f, 0.78f, 1.08f, 1.32f, 1.50f };
        for (i = 0; i < 6; i++) addTone(b, len, AT[i], 0.09f, 880, 880, 0, 0, 0.26f);
        addTone(b, len, 1.75f, 1.8f, 880, 880, 0, 0, 0.22f);
        break;
    }
    case SG_POTS:
        for (i = 0; i < 5; i++) {
            t = 0.1f + i * 0.36f;
            addHit(b, len, t, 520, 515, 1, 0.1f, 0.5f, 0.10f, 0.34f);
            addHit(b, len, t, 1370, 1360, 1, 0, 0.5f, 0.08f, 0.22f);
            addHit(b, len, t + 0.01f, 2210, 2200, 1, 0, 0.5f, 0.05f, 0.18f);
        }
        break;
    case SG_METAL:
        for (i = 0; i < 4; i++) {
            addNote(b, len, 0.15f + i * 0.55f, 0.1f, i % 2 ? 1660.0f : 1870.0f, IN_BELL, 0.24f);
            addHit(b, len, 0.15f + i * 0.55f, 300, 160, 0.6f, 0.8f, 0.4f, 0.03f, 0.55f);
        }
        break;
    case SG_ELECTRIC:
        addTone(b, len, 0.1f, 0.30f, 100, 100, 2, 47, 0.34f);
        addTone(b, len, 0.6f, 0.22f, 100, 100, 2, 61, 0.34f);
        addTone(b, len, 1.1f, 1.6f, 100, 50, 2, 33, 0.34f);
        for (t = 0.1f; t < 2.6f; t += 0.03f + mrand() * 0.14f) addHit(b, len, t, 0, 0, 0, 1, 0.9f, 0.004f, 0.25f * mrand());
        break;
    case SG_KNOCK:
        for (i = 0; i < 3; i++) { addHit(b, len, 0.15f + i * 0.45f, 330, 150, 1, 0.6f, 0.2f, 0.035f, 0.9f); addHit(b, len, 0.27f + i * 0.45f, 300, 150, 1, 0.3f, 0.2f, 0.04f, 0.18f); }
        break;
    case SG_CIRCUS:
        addTone(b, len, 0.0f, 1.1f, 1500, 280, 0, 7, 0.34f);
        for (t = 0.1f; t < 1.1f; t += 0.055f) addHit(b, len, t, 200, 180, 0.2f, 0.7f, 0.3f, 0.03f, 0.10f + 0.12f * t);
        addHit(b, len, 1.15f, 0, 0, 0, 1, 0.85f, 0.35f, 0.5f);
        break;
    case SG_SLEIGH:
        for (t = 0.0f; t < 2.8f; t += 0.17f)
            for (i = 0; i < 3; i++) addHit(b, len, t + i * 0.015f, 3100 + i * 640.0f, 3100 + i * 640.0f, 1, 0.15f, 0.8f, 0.05f, 0.09f);
        addNote(b, len, 0.3f, 0.1f, 523.3f, IN_BELL, 0.2f);
        addNote(b, len, 1.1f, 0.1f, 392.0f, IN_BELL, 0.2f);
        addNote(b, len, 1.9f, 0.1f, 311.1f, IN_BELL, 0.24f);
        break;
    case SG_BEES:
        for (i = 0; i < 3; i++) addTone(b, len, 0.0f + i * 0.2f, 3.2f - i * 0.2f, 196 + i * 11.0f, 262 + i * 17.0f, 2, 6.0f + i, 0.13f);
        break;
    case SG_GONG: {
        static const float P[5] = { 1.0f, 1.48f, 2.41f, 2.98f, 3.9f };
        int from = (int)(0.9f * RATE), n = len - from, k;
        for (k = 0; k < n; k++) {
            float u = (float)k / RATE, s = 0;
            for (i = 0; i < 5; i++) s += sinf(2 * PI * 98 * P[i] * u + i) * expf(-u * (0.8f + 0.35f * i));
            b[from + k] += s * 0.22f * clampf(u * 60, 0, 1);
        }
        break;
    }
    case SG_WHISTLE:
        addTone(b, len, 0.15f, 0.45f, 2300, 2300, 0, 31, 0.26f);
        addTone(b, len, 0.85f, 1.2f, 2300, 2250, 0, 31, 0.28f);
        addRush(b, len, 0.0f, 3.4f, 0.5f, 0.5f);             /* trybuny */
        break;
    case SG_ALARM:
        for (i = 0; i < 12; i++) addTone(b, len, 0.1f + i * 0.24f, 0.22f, i % 2 ? 950.0f : 700.0f, i % 2 ? 950.0f : 700.0f, 1, 0, 0.14f);
        break;
    case SG_BASS:
        addRush(b, len, 0.0f, 0.9f, 0.98f, 0.8f);
        addTone(b, len, 0.9f, 2.4f, 180, 32, 0, 0, 0.75f);
        break;
    }
}

/* kotly, akord i temat w brzmieniu i skali danej mapy, do tego odglos miejsca */
static void makeSting(int map)
{
    const Music *m = &MUSIC[map % NMUSIC];
    int len = (int)(STING_LEN * RATE), instr = m->pad == IN_ORGAN ? IN_ORGAN : m->lead == IN_BRASS ? IN_BRASS : IN_STRINGS;
    float *b = (float *)calloc(len, sizeof(float)), t, root = hzOf(m->root - 12);
    if (map == stingMap) { free(b); return; }
    free(stingBuf);
    musicSeed = 31u + (unsigned)map;
    for (t = 0; t < 0.88f; t += 0.07f) addHit(b, len, t, 110, 70, 1, 0.1f, 0.1f, 0.09f, 0.10f + 0.32f * t);
    addHit(b, len, 0.9f, 120, 38, 1, 0.1f, 0.05f, 0.35f, 0.9f);
    addNote(b, len, 0.9f, 1.9f, root, instr, 0.20f);
    addNote(b, len, 0.9f, 1.9f, root * 1.1892f, instr, 0.14f);            /* mala tercja: groznie */
    addNote(b, len, 0.9f, 1.9f, root * 1.4142f, instr, 0.12f);            /* tryton */
    addNote(b, len, 0.9f, 0.30f, hzOf(midiOf(m, 4)), m->lead, 0.24f);
    addNote(b, len, 1.25f, 0.30f, hzOf(midiOf(m, 2)), m->lead, 0.24f);
    addNote(b, len, 1.6f, 0.9f, hzOf(midiOf(m, 0)), m->lead, 0.26f);
    addSignature(b, len, STING_OF[map % NMUSIC]);
    stingBuf = finishBuf(b, len);
    stingLen = len;
    stingMap = map;
}

static void playSting(int map)
{
    makeSting(map);
    stingPos = 0;
    stingOn = 1;
}

static void dramaStop(void) { dramaOn = stingOn = 0; }

/* 'on': trwaja ostatnie sekundy czasu rundy; 'tail': czas wlasnie sie skonczyl i uderzenie ma wybrzmiec */
static void dramaSync(int on, int tail, float left)
{
    if (on && !dramaOn) {
        if (!dramaBuf) makeDrama();
        dramaPos = (int)((DRAMA_FROM - clampf(left, 0, DRAMA_FROM)) * RATE);
        dramaOn = 1;
    } else if (!on && !tail) dramaOn = 0;
}

/* 0..1: jak daleko w ostatnich sekundach (przyspiesza muzyke mapy) */
static float dramaPush(void) { return dramaOn ? clampf((float)dramaPos / (DRAMA_FROM * RATE), 0, 1) : 0; }
