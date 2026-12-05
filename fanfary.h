/* fanfary.h - muzyka na start rundy (w klimacie mapy, akcent w chwili startu) oraz po rundzie:
 * wesole melodie po wygranej, smutne po przegranej i wlasny hymn, gdy gracz jest MVP.
 * Wszystko skladane w kodzie. Cudze melodie tylko z domeny publicznej; fanfara, hymn MVP i muzyka startu sa wlasne.
 * Wlaczany w strefa.c po muzyka.h. */

enum { JIN_NONE, JIN_START, JIN_END };
enum { NWIN = 10, NLOSE = 10, TUNE_MVP = NWIN + NLOSE, NTUNE };
enum { TD_NONE, TD_MARCH, TD_GALOP, TD_DIRGE, TD_ROCK };
#define TUNE_MAX 5.45f          /* najdluzsza melodia po rundzie, s */
#define JIN_DELAY 0.25f

/* nuty: "C4:1" (nuta, oktawa, dlugosc w jednostkach tempa), "C4+E4:2" akord, "R:1" pauza */
typedef struct { const wchar_t *name; int bpm, lead, drums; const char *mel, *low; } Tune;

static const Tune TUNES[NTUNE] = {
 /* ---- wygrana ---- */
 { L"Fanfara", 132, IN_BRASS, TD_MARCH,
   "G4:.33 G4:.33 G4:.34 C5:1.5 G4:.5 C5:.5 E5:1.5 C5:.5 E5:.5 G5:2 R:.5 E5:.5 G5:.5 C6:2.5",
   "R:1 C3+G3:2.5 C3+E3:2.5 G2+D3:2.5 G2:1 C3+G3+E4:2.5" },
 { L"Marsz weselny (Wagner)", 104, IN_BRASS, TD_NONE,
   "C5:1 F5:.75 F5:.25 F5:2 C5:1 G5:.75 E5:.25 F5:2 F4+A4+C5+F5:1.5",
   "R:1 F3+A3+C4:3 R:1 C3+G3+A#3:1 F3+A3+C4:2 F2+C3:1.5" },
 { L"Sto lat", 176, IN_ACCORD, TD_MARCH,
   "G5:1 E5:1 G5:1 E5:1 G5:.5 A5:.5 G5:.5 F5:.5 E5:1 F5:1 F5:1 D5:1 F5:1 D5:1 F5:.5 G5:.5 F5:.5 E5:.5 D5:1 E5:1",
   "C3+G3:4 C3+E3:2 G2+D3:2 G2+D3:4 G2+B2:2 C3+E3:2" },
 { L"For He's a Jolly Good Fellow", 270, IN_BRASS, TD_NONE,
   "G4:1 E5:2 E5:1 E5:2 D5:1 E5:2 F5:1 E5:2 E5:1 D5:2 D5:1 D5:2 C5:1 D5:2 E5:1 C5:3",
   "R:1 C3+G3:6 C3+E3:3 C3+G3:3 G2+D3:6 G2+B2:3 C3+E3:3" },
 { L"Oda do radości (Beethoven)", 172, IN_BRASS, TD_MARCH,
   "E5:1 E5:1 F5:1 G5:1 G5:1 F5:1 E5:1 D5:1 C5:1 C5:1 D5:1 E5:1 E5:1.5 D5:.5 D5:2",
   "C3+G3:4 G2+D3:4 C3+E3:4 C3+G3:2 G2+D3:2" },
 { L"Wilhelm Tell (Rossini)", 140, IN_BRASS, TD_GALOP,
   "B4:.25 B4:.25 B4:.5 B4:.25 B4:.25 B4:.5 B4:.25 B4:.25 E5:.5 F#5:.5 G#5:.5 "
   "B4:.25 B4:.25 B4:.5 B4:.25 B4:.25 B4:.5 B4:.25 B4:.25 G#5:.5 F#5:.5 D#5:.5 "
   "B4:.25 B4:.25 B4:.5 B4:.25 B4:.25 B4:.5 B4:.25 B4:.25 E5:.5 F#5:.5 G#5:.5 E5+G#5+B5:1",
   "E3+G#3:2 E3+G#3:2 E3+G#3:2 B2+D#3:2 E3+G#3:2 E3+G#3:2 E2+B2:1" },
 { L"Kankan (Offenbach)", 176, IN_ACCORD, TD_GALOP,
   "C5:2 D5:.5 F5:.5 E5:.5 D5:.5 G5:1 G5:1 G5:.5 A5:.5 E5:.5 F5:.5 D5:1 D5:1 D5:.5 F5:.5 E5:.5 D5:.5 "
   "C5:.5 C6:.5 B5:.5 A5:.5 G5:.5 F5:.5 E5:.5 D5:.5",
   "C3+E3:2 G2+D3:2 C3+E3:2 C3+E3:2 G2+D3:2 G2+D3:2 C3+E3:2 G2+D3:2" },
 { L"Eine kleine Nachtmusik (Mozart)", 170, IN_ACCORD, TD_NONE,
   "G5:1 R:.5 D5:.5 G5:1 R:.5 D5:.5 G5:.5 D5:.5 G5:.5 B5:.5 D6:1 R:1 "
   "C6:1 R:.5 A5:.5 C6:1 R:.5 A5:.5 C6:.5 A5:.5 F#5:.5 A5:.5 D5:1 R:1",
   "G3:1 R:.5 D3:.5 G3:1 R:.5 D3:.5 G3:.5 D3:.5 G3:.5 B3:.5 D4:1 R:1 "
   "C4:1 R:.5 A3:.5 C4:1 R:.5 A3:.5 C4:.5 A3:.5 F#3:.5 A3:.5 D3:1 R:1" },
 { L"When the Saints", 250, IN_BRASS, TD_MARCH,
   "C5:1 E5:1 F5:1 G5:5 C5:1 E5:1 F5:1 G5:2 E5:2 C5:2 E5:2 D5:4",
   "R:3 C3+G3:4 R:4 C3+E3:4 C3+G3:4 G2+D3+B3:4" },
 { L"Alleluja (Händel)", 120, IN_ORGAN, TD_NONE,
   "D5:1.5 A4:.5 B4:.5 A4:1 R:.5 D5:1.5 A4:.5 B4:.5 A4:1 R:.5 D4+F#4+A4+D5:3",
   "D3+F#3:2 G2+D3:.5 D3+F#3:1.5 D3+F#3:2 G2+D3:.5 D3+F#3:1.5 D2+A2+D3:3" },
 /* ---- przegrana ---- */
 { L"Marsz żałobny (Chopin)", 88, IN_BRASS, TD_DIRGE,
   "A#3:1 A#3:.75 A#3:.25 A#3:2 C#4:1 C4:.75 C4:.25 A#3:.75 A#3:.25 A3:.75 A#3:.25",
   "A#1+F2+A#2:1 F#2+C#3:1 A#1+F2+A#2:1 F#2+C#3:1 A#1+F2+A#2:1 F#2+C#3:1 A#1+F2+A#2:1 F#2+C#3:1" },
 { L"Taps (sygnał pożegnalny)", 86, IN_BRASS, TD_NONE,
   "G4:.75 G4:.25 C5:3 G4:.75 C5:.25 E5:3",
   "" },
 { L"Sonata księżycowa (Beethoven)", 66, IN_PLUCK, TD_NONE,
   "G#3:.33 C#4:.33 E4:.34 G#3:.33 C#4:.33 E4:.34 G#3:.33 C#4:.33 E4:.34 G#3:.33 C#4:.33 E4:.34 "
   "G#3:.33 C#4:.33 E4:.34 G#3:.33 C#4:.33 E4:.34",
   "C#2+C#3:4 B1+B2:2" },
 { L"Preludium e-moll (Chopin)", 86, IN_FLUTE, TD_NONE,
   "B4:3 C5:1 B4:3 C5:1",
   "G3+B3+E4:.5 G3+B3+E4:.5 G3+B3+E4:.5 G3+B3+E4:.5 G3+B3+E4:.5 G3+B3+E4:.5 G3+B3+E4:.5 G3+B3+E4:.5 "
   "F#3+A3+E4:.5 F#3+A3+E4:.5 F#3+A3+E4:.5 F#3+A3+E4:.5 F3+A3+E4:.5 F3+A3+E4:.5 F3+A3+D#4:.5 F3+A3+D#4:.5" },
 { L"Jezioro łabędzie (Czajkowski)", 150, IN_FLUTE, TD_NONE,
   "F#5:2 B4:.5 C#5:.5 D5:.5 E5:.5 F#5:1.5 D5:.5 F#5:1.5 D5:.5 F#5:1.5 B4:.5 D5:.5 B4:.5 G4:.5 D5:.5 B4:2",
   "B2+D3+F#3:4 B2+D3+F#3:4 G2+B2+D3:4 B2+D3+F#3:2" },
 { L"Frère Jacques w moll (Mahler)", 172, IN_FLUTE, TD_DIRGE,
   "D4:1 E4:1 F4:1 D4:1 D4:1 E4:1 F4:1 D4:1 F4:1 G4:1 A4:2 F4:1 G4:1 A4:2",
   "D2:2 A2:2 D2:2 A2:2 D2:2 A2:2 D2:2 A2:2" },
 { L"VII symfonia, cz. 2 (Beethoven)", 132, IN_ACCORD, TD_NONE,
   "E4:1 E4:.5 E4:.5 E4:1 E4:1 E4:1 E4:.5 E4:.5 E4:1 E4:1 G#4:1 G#4:.5 G#4:.5 G#4:1 G#4:1",
   "A2+C4:1 E3+A3:.5 E3+A3:.5 A2+C4:1 A2+C4:1 A2+C4:1 E3+A3:.5 E3+A3:.5 A2+C4:1 A2+C4:1 "
   "E2+D4:1 E3+B3:.5 E3+B3:.5 E2+D4:1 E2+D4:1" },
 { L"Toccata d-moll (Bach)", 140, IN_ORGAN, TD_NONE,
   "A5:.25 G5:.25 A5:2 R:.5 G5:.25 F5:.25 E5:.25 D5:.25 C#5:1 D5:2 R:.5 A4:.25 G4:.25 A4:1.5 E4:.5 F4:.5 C#4:.5 D4:1.5",
   "" },
 { L"Greensleeves", 180, IN_FLUTE, TD_NONE,
   "A4:1 C5:2 D5:1 E5:1.5 F5:.5 E5:1 D5:2 B4:1 G4:1.5 A4:.5 B4:1 C5:3",
   "R:1 A2+E3+C4:6 G2+D3+B3:6 A2+E3:3" },
 { L"Smutny puzon", 80, IN_NONE, TD_NONE,          /* wah-wah: osobny syntezator nizej */
   "A#3:1 A3:1 G#3:1 G3:3.4",
   "" },
 /* ---- MVP gracza (wlasny hymn) ---- */
 { L"Hymn mistrza", 128, IN_BRASS, TD_ROCK,
   "D5:.5 R:.25 D5:.25 F#5:.5 A5:1 R:.5 G5:.5 F#5:.5 G5:.5 B5:1.5 R:.25 A5:.25 B5:.5 C#6:.5 D6:3",
   "D2:.5 D3:.5 D2:.5 D3:.5 D2:.5 D3:.5 G2:.5 G3:.5 G2:.5 G3:.5 G2:.5 G3:.5 A2:.5 A3:.5 D2+A2+D3:3" },
};

/* stan odtwarzania; probki dopisuje mixSample w strefa.c */
static const short *jin;
static int jinLen, jinPos, jinKind, jinTune = -1;
static short *tuneBuf[NTUNE];
static int tuneLen[NTUNE];

/* jeden token "nuta[+nuta]:dlugosc"; zwraca liczbe nut (0 = pauza), -1 na koncu */
static int tuneToken(const char **p, float *hz, float *units)
{
    static const int SEMI[7] = { 9, 11, 0, 2, 4, 5, 7 };      /* A B C D E F G */
    const char *s = *p;
    int n = 0;
    while (*s == ' ') s++;
    if (!*s) return -1;
    if (*s == 'R') s++;
    else
        for (;;) {
            int semi = SEMI[*s++ - 'A'];
            if (*s == '#') { semi++; s++; }
            if (n < 6) hz[n++] = hzOf(12 * (*s - '0' + 1) + semi);
            s++;
            if (*s != '+') break;
            s++;
        }
    s++;                                                       /* dwukropek */
    *units = (float)strtod(s, (char **)&s);
    *p = s;
    return n;
}

static float tuneUnits(const char *p)
{
    float hz[6], u, sum = 0;
    while (tuneToken(&p, hz, &u) >= 0) sum += u;
    return sum;
}

/* puzon z tlumikiem: pila przez filtr, ktory sie otwiera i zamyka; ostatnia nuta drzy i opada */
static void addWah(float *b, int len, float at, float dur, float hz, float amp, int last)
{
    int from = (int)(at * RATE), n = (int)(dur * RATE), i;
    float ph = 0, lp = 0, lp2 = 0;
    for (i = 0; i < n && from + i < len; i++) {
        float t = (float)i / RATE, u = t / dur, f = hz, open, env, saw;
        if (last) f *= 1.0f + 0.035f * sinf(2 * PI * 5.5f * t) * clampf(u * 2, 0, 1) - 0.07f * clampf((u - 0.6f) * 2.5f, 0, 1);
        ph += f / RATE;
        if (ph >= 1) ph -= 1;
        saw = 2 * ph - 1;
        open = last ? 0.07f + 0.10f * (0.5f + 0.5f * sinf(2 * PI * 5.5f * t)) : 0.04f + 0.22f * sinf(PI * clampf(u, 0, 1));
        lp += (saw - lp) * open;
        lp2 += (lp - lp2) * open;
        env = clampf(t * 25, 0, 1) * clampf((dur - t) * (last ? 3 : 14), 0, 1);
        b[from + i] += lp2 * env * amp * 2.2f;
    }
}

static void addTuneDrums(float *b, int len, int kind, float secs, float beat)
{
    float t;
    int k = 0;
    if (kind == TD_NONE) return;
    for (t = 0; t < secs - 0.05f; t += beat / 2, k++) {
        switch (kind) {
        case TD_MARCH:
            addHit(b, len, t, 200, 180, 0.2f, 0.7f, 0.3f, 0.03f, k % 2 ? 0.05f : 0.10f);
            if (k % 4 == 0) addHit(b, len, t, 110, 55, 1, 0, 0.1f, 0.09f, 0.30f);
            break;
        case TD_GALOP:
            if (k % 2 == 0) addHit(b, len, t, 120, 55, 1, 0, 0.1f, 0.07f, 0.26f);
            else addHit(b, len, t, 190, 170, 0.3f, 0.8f, 0.3f, 0.035f, 0.14f);
            break;
        case TD_DIRGE:
            if (k % 4 == 0) addHit(b, len, t, 80, 40, 1, 0.1f, 0.1f, 0.18f, 0.30f);
            break;
        case TD_ROCK:
            addHit(b, len, t, 0, 0, 0, 1, 0.85f, 0.018f, 0.08f);
            if (k % 2 == 0) addHit(b, len, t, 130, 48, 1, 0, 0.1f, 0.10f, 0.40f);
            if (k % 4 == 2) addHit(b, len, t, 190, 170, 0.35f, 0.8f, 0.3f, 0.09f, 0.34f);
            break;
        }
    }
}

static void addLine(float *b, int len, const char *p, float unit, int instr, float amp, int doubled)
{
    float hz[6], u, at = 0;
    int n, i;
    while ((n = tuneToken(&p, hz, &u)) >= 0) {
        for (i = 0; i < n; i++) {
            addNote(b, len, at, u * unit * 0.94f, hz[i], instr, amp / (n > 2 ? 1.6f : 1.0f));
            if (doubled) addNote(b, len, at, u * unit * 0.94f, hz[i] * 0.5f, IN_ACCORD, amp * 0.35f);
        }
        at += u * unit;
    }
}

static short *toShorts(float *b, int len, float peakTo)
{
    short *out = (short *)malloc(len * sizeof(short));
    float peak = 0.001f;
    int i;
    for (i = 0; i < len; i++) if (fabsf(b[i]) > peak) peak = fabsf(b[i]);
    for (i = 0; i < len; i++) out[i] = (short)(b[i] / peak * peakTo);
    return out;
}

/* melodia po rundzie (liczona raz i zostaje w pamieci) */
static void makeTune(int id)
{
    const Tune *t = &TUNES[id];
    float unit = 60.0f / t->bpm, secs, *b;
    int len, room, i;
    if (unit * tuneUnits(t->mel) > TUNE_MAX) unit = TUNE_MAX / tuneUnits(t->mel);     /* musi sie zmiescic w przerwie */
    secs = tuneUnits(t->mel) * unit;
    len = (int)((secs + 0.28f) * RATE);
    room = len + 3 * RATE;                          /* zapas, zeby wybrzmienia sie nie zawijaly */
    if (tuneBuf[id]) return;
    b = (float *)calloc(room, sizeof(float));
    musicSeed = 4001u + (unsigned)id;
    if (t->lead == IN_NONE) {
        float hz[6], u, at = 0;
        const char *p = t->mel;
        while (tuneToken(&p, hz, &u) >= 0) {
            addWah(b, room, at, u * unit * 0.96f, hz[0], 0.5f, u > 2);
            at += u * unit;
        }
    } else addLine(b, room, t->mel, unit, t->lead, id == TUNE_MVP ? 0.50f : 0.30f, t->lead == IN_BRASS);
    addLine(b, room, t->low, unit, IN_SOFT, 0.11f, 0);
    addTuneDrums(b, room, t->drums, secs, unit * (t->bpm > 200 ? 2.0f : 1.0f));
    for (i = len - RATE / 4; i < room; i++) b[i] *= clampf((float)(len - i) / (RATE * 0.25f), 0, 1);
    tuneBuf[id] = toShorts(b, len, 26000.0f);
    tuneLen[id] = len;
    free(b);
}

/* muzyka startu: dokladnie tyle, ile trwa odliczanie, potem akcent "ruszamy" i wybrzmienie.
   Tonacja, akordy i instrument z muzyki mapy; kowadlo, taiko i dzwonki tam, gdzie pasuja. */
#define START_TAIL 1.5f
static short *startBuf;
static int startLen, startMap = -1;

static void makeStart(int map)
{
    const Music *m = &MUSIC[map % NMUSIC];
    int bpm = m->bpm >= 90 ? 144 : 120, beats = (int)(FREEZE_TIME * bpm / 60.0f + 0.5f), bars = beats / 4;
    int len = (int)((FREEZE_TIME + START_TAIL) * RATE), room = len + 3 * RATE, hit = (int)(FREEZE_TIME * RATE);
    int lead = m->lead == IN_ORGAN || m->lead == IN_STRINGS || m->lead == IN_SOFT ? IN_ACCORD : m->lead;
    float beat = FREEZE_TIME / beats, *b = (float *)calloc(room, sizeof(float)), peakA = 0.001f, peakB = 0.001f;
    int motif[8], i, k, e;
    if (map == startMap) { free(b); return; }
    if (!startBuf) startBuf = (short *)malloc(len * sizeof(short));
    startLen = len;
    musicSeed = 104729u * (unsigned)(map + 1);
    motif[0] = 7;
    for (i = 1; i < 8; i++) motif[i] = 7 + (int)(mrand() * 6) - 1;
    for (e = 0; e < beats * 2; e++) {                           /* osemki az do startu */
        float at = e * beat / 2, grow = 0.55f + 0.45f * at / FREEZE_TIME;
        int bar = e / 8, d = m->prog[bar % 4], last = bar == bars - 1, gap = e >= beats * 2 - 1;
        if (bar == bars - 1) d = 4;                             /* ostatni takt: dominanta, czeka na rozwiazanie */
        if (gap) break;                                         /* chwila ciszy przed akcentem */
        addNote(b, room, at, beat * 0.4f, hzOf(midiOf(m, e % 4 == 3 ? d + 4 : d) - 12), IN_SYNTH, 0.17f * grow);
        if (e % 2 == 0) addHit(b, room, at, 130, 48, 1, 0, 0.1f, 0.08f, 0.34f * grow);
        if (m->drums == DR_TAIKO && e % 4 == 3) addHit(b, room, at, 120, 58, 1, 0.2f, 0.05f, 0.18f, 0.35f * grow);
        if (m->drums == DR_ANVIL && e % 4 == 2) addNote(b, room, at, 0.1f, 1870, IN_BELL, 0.07f * grow);
        if (m->amb == AM_SLEIGH) for (k = 0; k < 3; k++) addHit(b, room, at + k * 0.012f, 3100 + k * 640, 3100 + k * 640, 1, 0.15f, 0.8f, 0.04f, 0.04f);
        if (bar >= 1) addHit(b, room, at, 0, 0, 0, 1, 0.85f, 0.016f, 0.07f * grow);
        if (bar >= 2 && e % 4 == 2) addHit(b, room, at, 190, 170, 0.35f, 0.8f, 0.3f, 0.06f, 0.24f * grow);
        if (e % 8 == 0 && bar >= 1)                             /* uderzenia akordem na poczatku taktu */
            for (k = 0; k < 3; k++) addNote(b, room, at, beat * 1.5f, hzOf(midiOf(m, d + 2 * k)), IN_BRASS, 0.075f * grow);
        if (bar >= 1 && !last && (bar >= 3 || e % 8 != 3))      /* motyw mapy */
            addNote(b, room, at, beat * 0.42f, hzOf(midiOf(m, motif[e % 8] + (bar >= 3 ? d : 0))), lead, 0.19f * grow);
        if (last) {                                             /* werbel gestnieje, melodia idzie w gore */
            float u = (e % 8) / 8.0f;
            addHit(b, room, at, 200, 180, 0.2f, 0.8f, 0.3f, 0.035f, 0.14f + 0.22f * u);
            addHit(b, room, at + beat / 4, 200, 180, 0.2f, 0.8f, 0.3f, 0.035f, 0.14f + 0.22f * u);
            addNote(b, room, at, beat * 0.42f, hzOf(midiOf(m, 4 + e % 8)), lead, 0.22f);
        }
    }
    for (i = 0; i < hit; i++) if (fabsf(b[i]) > peakA) peakA = fabsf(b[i]);
    for (i = 0; i < room; i++) b[i] *= 0.52f / peakA;           /* rozbieg o polowe ciszej niz akcent */
    {
        float *a = (float *)calloc(room, sizeof(float)), at = FREEZE_TIME;
        addHit(a, room, at, 95, 34, 1, 0.1f, 0.1f, 0.34f, 1.0f);                  /* kociol */
        addHit(a, room, at, 0, 0, 0, 1, 0.6f, 0.42f, 0.55f);                      /* talerz */
        for (k = 0; k < 3; k++) {
            addNote(a, room, at, 0.9f, hzOf(midiOf(m, 2 * k)), IN_ACCORD, 0.30f);
            addNote(a, room, at, 0.9f, hzOf(midiOf(m, 2 * k) + 12), lead, 0.24f);
        }
        addNote(a, room, at, 0.9f, hzOf(midiOf(m, 0) - 24), IN_SYNTH, 0.35f);
        for (i = 0; i < room; i++) if (fabsf(a[i]) > peakB) peakB = fabsf(a[i]);
        for (i = 0; i < room; i++) b[i] += a[i] / peakB;
        free(a);
    }
    for (i = 0; i < len; i++)
        startBuf[i] = (short)(clampf(b[i], -1, 1) * 30000.0f * clampf((float)(len - i) / (RATE * 0.4f), 0, 1));
    startMap = map;
    free(b);
}

static void playStart(int map)
{
    makeStart(map);
    jin = startBuf;
    jinLen = startLen;
    jinPos = 0;
    jinKind = JIN_START;
}

/* po rundzie: losowa z puli (nie ta sama co poprzednio), a dla MVP gracza hymn */
static void playEnd(int won, int mvp)
{
    static int last[2] = { -1, -1 };
    int id = TUNE_MVP;
    if (!(won && mvp)) {
        int side = won ? 0 : 1, n = won ? NWIN : NLOSE, k;
        k = last[side] < 0 ? rand() % n : (last[side] + 1 + rand() % (n - 1)) % n;
        last[side] = k;
        id = (won ? 0 : NWIN) + k;
    }
    makeTune(id);
    jinTune = id;
    jin = tuneBuf[id];
    jinLen = tuneLen[id];
    jinPos = -(int)(JIN_DELAY * RATE);                  /* najpierw slychac ostatni strzal albo wybuch */
    jinKind = JIN_END;
}

static void stopJingle(void) { jin = 0; jinKind = JIN_NONE; }

/* muzyka startu trzyma sie odliczania: left = ile sekund zostalo */
static void syncStart(float left)
{
    int want = (int)((FREEZE_TIME - left) * RATE);
    if (jinKind != JIN_START || !jin) return;
    if (want - jinPos > RATE / 4 || jinPos - want > RATE / 4) jinPos = want;
}
