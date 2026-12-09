/* profil.h - wbudowany profiler (F8): czas CPU kazdej fazy klatki (ms), czas klatki, przycinki (>20, >33, >50 ms)
 * i czas karty graficznej (zapytania GL_TIME_ELAPSED) osobno dla cienia, sceny i obrobki. Nakladka w prawym gornym rogu;
 * co 5 s dopisuje wiersz do strefa-profil.txt (obok gry), zeby dalo sie przeslac wyniki. Wylaczony nic nie kosztuje (jedno porownanie).
 * Makra PROF_B/PROF_E (CPU) i PROF_GB/PROF_GE (GPU) sa uzywane w strefa.c i r2.h. */
#ifndef PROFIL_H
#define PROFIL_H
#ifndef STREFA_WERSJA
#define STREFA_WERSJA L""
#endif
#if defined(STREFA_R2) && !defined(STREFA_ANDROID)
#define PF_R2 1
static int r2Q, r2Ok;                    /* pelne definicje w r2.h */
#endif
enum { PF_INPUT, PF_PLAYER, PF_BOTS, PF_ROUND, PF_EFFECTS, PF_AUDIO, PF_RENDER, PF_SHADOW, PF_SCENE, PF_POST, PF_HUD, PF_SWAP, PF_IDLE, PF_N };
static const wchar_t *pfName[PF_N] = { L"wejście", L"gracz", L"boty", L"runda", L"efekty", L"dźwięk", L"rysowanie", L"cień", L"scena", L"obróbka", L"HUD", L"swap", L"uśpienie" };
static const char *pfNameA[PF_N] = { "wejscie", "gracz", "boty", "runda", "efekty", "dzwiek", "rysowanie", "cien", "scena", "obrobka", "HUD", "swap", "uspienie" };
#define PFG_N 3                                         /* GPU: 0 cien, 1 scena, 2 obrobka (bloom, SSAO, FXAA) */
static const wchar_t *pfGName[PFG_N] = { L"cień", L"scena", L"obróbka" };

typedef struct {
    double sum[PF_N], mx[PF_N], gsum[PFG_N], gmx[PFG_N], fsum, fmx, t;
    int frames, s20, s33, s50, gn[PFG_N];
} ProfWin;

static int classicMode;                    /* pelna definicja pozniej w strefa.c */
static int profOn;
static double pfT0[PF_N], pfAcc[PF_N], pfFreq;
static ProfWin pfCur, pfShow, pfLog;
static int pfLogSec, pfHaveShow, pfHeader;

#ifdef STREFA_ANDROID
static double profNow(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1000.0 + (double)t.tv_nsec / 1.0e6;
}
static double pfGAcc[PFG_N];                       /* GPU: na Androidzie bez pomiaru, tablice dla wspolnego kodu */
static int pfGCnt[PFG_N];
#else
static double profNow(void)
{
    LARGE_INTEGER t;
    if (pfFreq == 0) { LARGE_INTEGER f; QueryPerformanceFrequency(&f); pfFreq = (double)f.QuadPart / 1000.0; }
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart / pfFreq;
}
#endif
#define PROF_B(p) do { if (profOn) pfT0[p] = profNow(); } while (0)
#define PROF_E(p) do { if (profOn) pfAcc[p] += profNow() - pfT0[p]; } while (0)

/* ---- GPU */
#ifndef STREFA_ANDROID
#define PF_TIME_ELAPSED 0x88BF
#define PF_QUERY_RESULT 0x8866
#define PF_QUERY_AVAILABLE 0x8867
#ifdef _WIN32
#define PF_PROC(n) ((void *)wglGetProcAddress(n))
#else
#include <GL/glx.h>
#define PF_PROC(n) ((void *)glXGetProcAddressARB((const GLubyte *)(n)))
#endif
static void (*pfGenQ)(int, unsigned *);
static void (*pfBeginQ)(unsigned, unsigned);
static void (*pfEndQ)(unsigned);
static void (*pfGetQ64)(unsigned, unsigned, unsigned long long *);
static void (*pfGetQiv)(unsigned, unsigned, int *);
static unsigned pfQ[PFG_N][4];
static int pfQBusy[PFG_N][4], pfQCur[PFG_N], pfQOpen[PFG_N], pfGpuOk = -1;
static double pfGAcc[PFG_N];
static int pfGCnt[PFG_N];

static void pfGpuInit(void)
{
    int s;
    pfGenQ = (void (*)(int, unsigned *))PF_PROC("glGenQueries");
    pfBeginQ = (void (*)(unsigned, unsigned))PF_PROC("glBeginQuery");
    pfEndQ = (void (*)(unsigned))PF_PROC("glEndQuery");
    pfGetQ64 = (void (*)(unsigned, unsigned, unsigned long long *))PF_PROC("glGetQueryObjectui64v");
    pfGetQiv = (void (*)(unsigned, unsigned, int *))PF_PROC("glGetQueryObjectiv");
    pfGpuOk = pfGenQ && pfBeginQ && pfEndQ && pfGetQ64 && pfGetQiv ? 1 : 0;
    if (pfGpuOk) for (s = 0; s < PFG_N; s++) pfGenQ(4, pfQ[s]);
}
static void profGpuB(int s)
{
    int i;
    if (!profOn || pfGpuOk <= 0) return;
    i = pfQCur[s];
    if (pfQBusy[s][i] || pfQOpen[s]) return;                 /* poprzedni wynik jeszcze nie odebrany: pomijamy pomiar tej klatki */
    pfBeginQ(PF_TIME_ELAPSED, pfQ[s][i]);
    pfQOpen[s] = 1;
}
static void profGpuE(int s)
{
    if (!profOn || pfGpuOk <= 0 || !pfQOpen[s]) return;
    pfEndQ(PF_TIME_ELAPSED);
    pfQBusy[s][pfQCur[s]] = 1;
    pfQCur[s] = (pfQCur[s] + 1) & 3;
    pfQOpen[s] = 0;
}
static void profGpuPoll(void)
{
    int s, i;
    if (pfGpuOk <= 0) return;
    for (s = 0; s < PFG_N; s++)
        for (i = 0; i < 4; i++)
            if (pfQBusy[s][i]) {
                int ready = 0;
                pfGetQiv(pfQ[s][i], PF_QUERY_AVAILABLE, &ready);
                if (ready) {
                    unsigned long long ns = 0;
                    pfGetQ64(pfQ[s][i], PF_QUERY_RESULT, &ns);
                    pfGAcc[s] += (double)ns / 1e6; pfGCnt[s]++;
                    pfQBusy[s][i] = 0;
                }
            }
}
#define PROF_GB(s) profGpuB(s)
#define PROF_GE(s) profGpuE(s)
#else
#define PROF_GB(s) ((void)0)
#define PROF_GE(s) ((void)0)
static void profGpuPoll(void) {}
static int pfGpuOk;
#endif

static void pfMerge(ProfWin *a, const ProfWin *b)
{
    int i;
    for (i = 0; i < PF_N; i++) { a->sum[i] += b->sum[i]; if (b->mx[i] > a->mx[i]) a->mx[i] = b->mx[i]; }
    for (i = 0; i < PFG_N; i++) { a->gsum[i] += b->gsum[i]; a->gn[i] += b->gn[i]; if (b->gmx[i] > a->gmx[i]) a->gmx[i] = b->gmx[i]; }
    a->fsum += b->fsum; if (b->fmx > a->fmx) a->fmx = b->fmx;
    a->frames += b->frames; a->s20 += b->s20; a->s33 += b->s33; a->s50 += b->s50; a->t += b->t;
}

static void pfWriteLog(void)
{
    FILE *f = fopen("strefa-profil.txt", "a");
    const ProfWin *w = &pfLog;
    int i;
    if (!f) return;
    if (!pfHeader) {
        const char *r = (const char *)glGetString(GL_RENDERER), *v = (const char *)glGetString(GL_VERSION);
        #ifdef PF_R2
        fprintf(f, "# Strefa %ls | karta: %s | GL %s | jakosc grafiki 2.0: %d (F9) | okno %dx%d\n", STREFA_WERSJA, r ? r : "?", v ? v : "?", r2Ok ? r2Q : -1, winW, winH);
#else
        fprintf(f, "# Strefa %ls | karta: %s | GL %s | grafika klasyczna | okno %dx%d\n", STREFA_WERSJA, r ? r : "?", v ? v : "?", winW, winH);
#endif
        fprintf(f, "# mapa tryb mapa-nr | kl/s | czas klatki sr/maks ms | klatki >20/>33/>50 ms | CPU sr/maks ms: fazy | GPU sr ms\n");
        pfHeader = 1;
    }
    fprintf(f, "%s %d | %.0f | %.1f/%.1f | %d/%d/%d |", classicMode ? "klasyczny" : "szybki", curMap, w->frames * 1000.0 / (w->t > 1 ? w->t : 1),
            w->fsum / (w->frames ? w->frames : 1), w->fmx, w->s20, w->s33, w->s50);
    for (i = 0; i < PF_N; i++) fprintf(f, " %s %.2f/%.1f", pfNameA[i], w->sum[i] / (w->frames ? w->frames : 1), w->mx[i]);
    fprintf(f, " |");
    for (i = 0; i < PFG_N; i++) fprintf(f, " gpu%d %.2f", i, w->gn[i] ? w->gsum[i] / w->gn[i] : 0.0);
    fprintf(f, "\n");
    fclose(f);
}

/* raz na klatke, na jej koncu; rawMs: prawdziwy czas klatki (przed obcieciem dt) */
static void profFrame(double rawMs)
{
    int i;
    if (!profOn) return;
    profGpuPoll();
    for (i = 0; i < PF_N; i++) { pfCur.sum[i] += pfAcc[i]; if (pfAcc[i] > pfCur.mx[i]) pfCur.mx[i] = pfAcc[i]; pfAcc[i] = 0; }
    for (i = 0; i < PFG_N; i++) { pfCur.gsum[i] += pfGAcc[i]; pfCur.gn[i] += pfGCnt[i]; if (pfGAcc[i] > pfCur.gmx[i]) pfCur.gmx[i] = pfGAcc[i]; pfGAcc[i] = 0; pfGCnt[i] = 0; }
    pfCur.fsum += rawMs; if (rawMs > pfCur.fmx) pfCur.fmx = rawMs;
    pfCur.frames++; pfCur.t += rawMs;
    if (rawMs > 20.0) pfCur.s20++;
    if (rawMs > 33.4) pfCur.s33++;
    if (rawMs > 50.0) pfCur.s50++;
    if (pfCur.t >= 1000.0) {
        pfShow = pfCur; pfHaveShow = 1;
        pfMerge(&pfLog, &pfCur);
        memset(&pfCur, 0, sizeof pfCur);
        if (++pfLogSec >= 5) { pfWriteLog(); memset(&pfLog, 0, sizeof pfLog); pfLogSec = 0; }
    }
}

static void profToggle(void)
{
    profOn = !profOn;
    memset(&pfCur, 0, sizeof pfCur); memset(&pfShow, 0, sizeof pfShow); memset(&pfLog, 0, sizeof pfLog);
    memset(pfAcc, 0, sizeof pfAcc); pfLogSec = 0; pfHaveShow = 0;
#ifndef STREFA_ANDROID
    if (profOn && pfGpuOk < 0) pfGpuInit();
    if (profOn) { int s, i; for (s = 0; s < PFG_N; s++) { pfQOpen[s] = 0; for (i = 0; i < 4; i++) pfQBusy[s][i] = 0; pfGAcc[s] = 0; pfGCnt[s] = 0; } }
#endif
}
#endif
