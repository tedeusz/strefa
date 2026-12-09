/* przestrzen.h - dzwiek przestrzenny pod sluchawki: skad dochodzi odglos.
 * Model glowy jako kuli (Woodworth, Brown-Duda): do dalszego ucha dzwiek dociera pozniej (do ok. 0,65 ms),
 * ciszej i bez wysokich tonow. Przod od tylu odrozniaja barwa i glosnosc: przed soba jasniej, za plecami
 * glucho. Sciana i odleglosc tez przytlumiaja. Wylacznie obrobka probek, bez wiedzy o grze. */

#define SPAT_HIST 32                          /* musi pomiescic najwieksze opoznienie miedzy uszami */
#define SPAT_BASE 8.0f                        /* opoznienie obu uszu na wprost: cala liczba probek, bez utraty tonow */
#define HEAD_RADIUS 0.0875f
#define SOUND_SPEED 343.0f
#define HEAD_BETA (2.0f * SOUND_SPEED / HEAD_RADIUS)
#define HEAD_K (2.0f * RATE)
#define SPAT_SMOOTH 0.004f                    /* dochodzenie do nowych ustawien: ok. 11 ms, bez trzaskow */

typedef struct {
    float g, delay, alpha;                    /* glosnosc, opoznienie (w probkach), wysokie tony (cien glowy) */
} Ear;

typedef struct {
    Ear now[2], aim[2];                       /* 0: lewe, 1: prawe */
    float lp, lpAim, pres, presAim;           /* wspolne przytlumienie; podbicie "z przodu" */
    float lz, hz;                             /* stan filtrow wspolnych */
    float hist[SPAT_HIST], x1[2], y1[2];
    int h, started;
} Spat;

/* az: kat wzgledem patrzenia (0 przed soba, +pi/2 z prawej); dist w metrach; wall: czy cos zaslania */
static void spatAim(Spat *s, float az, float dist, int wall)
{
    float near_ = dist < 1.2f ? dist / 1.2f : 1.0f;          /* tuz przy glowie kierunek zanika */
    float lat = sinf(az) * near_, ahead = cosf(az);
    float back = (0.15f - ahead) / 1.15f, front = ahead > 0 ? ahead * near_ : 0;
    float far_ = dist < 40.0f ? dist / 40.0f : 1.0f, fc;
    int e;
    back = back < 0 ? 0 : back > 1 ? near_ : back * near_;
    for (e = 0; e < 2; e++) {
        float side = e ? lat : -lat;                          /* >0: to ucho jest od strony zrodla */
        float c = cosf(az - (e ? 1.0f : -1.0f) * 1.745f);      /* uszy pod katem +-100 stopni */
        float th, tau, centre, a = HEAD_RADIUS / SOUND_SPEED;
        Ear *m = &s->aim[e];
        c = c > 1 ? 1 : c < -1 ? -1 : c;
        th = acosf(c);
        tau = th < 1.5708f ? -a * cosf(th) : a * (th - 1.5708f);
        centre = a * 0.1745f;                                 /* opoznienie dla zrodla na wprost */
        m->delay = SPAT_BASE + (tau - centre) * near_ * RATE;
        m->g = (1.0f + (side > 0 ? 0.20f : 0.50f) * side) * (1.0f - 0.25f * back);
        m->alpha = 1.0f + (side > 0 ? 0.80f : 0.85f) * side;
    }
    fc = 10500.0f * (1.0f - 0.84f * back) * (1.0f - 0.35f * far_) * (wall ? 0.20f : 1.0f);
    if (fc < 500.0f) fc = 500.0f;
    s->lpAim = 1.0f - expf(-2.0f * 3.14159265f * fc / RATE);
    s->presAim = wall ? 0.0f : 0.80f * front * (1.0f - 0.5f * far_);
    if (!s->started) {                                        /* nowy dzwiek: od razu na miejscu */
        s->started = 1;
        s->now[0] = s->aim[0];
        s->now[1] = s->aim[1];
        s->lp = s->lpAim;
        s->pres = s->presAim;
    }
}

/* jedna probka zrodla: dopisuje ja do lewego i prawego kanalu */
static void spatRun(Spat *s, float x, float *l, float *r)
{
    const float presA = 0.51f;                                /* granica ok. 2,5 kHz przy 22050 Hz */
    float norm = 1.0f / (HEAD_BETA + HEAD_K), a1 = (HEAD_BETA - HEAD_K) * norm;
    int e;
    s->lp += (s->lpAim - s->lp) * SPAT_SMOOTH;
    s->pres += (s->presAim - s->pres) * SPAT_SMOOTH;
    s->hz += (x - s->hz) * presA;
    x += s->pres * (x - s->hz);
    s->lz += (x - s->lz) * s->lp;
    s->hist[s->h & (SPAT_HIST - 1)] = s->lz;
    for (e = 0; e < 2; e++) {
        Ear *n = &s->now[e];
        float v, y, f, p0, p1, p2, p3;
        int k;
        n->g += (s->aim[e].g - n->g) * SPAT_SMOOTH;
        n->delay += (s->aim[e].delay - n->delay) * SPAT_SMOOTH;
        n->alpha += (s->aim[e].alpha - n->alpha) * SPAT_SMOOTH;
        k = (int)n->delay;
        f = n->delay - k;
        p0 = s->hist[(s->h - k + 1) & (SPAT_HIST - 1)];       /* gladka interpolacja miedzy probkami */
        p1 = s->hist[(s->h - k) & (SPAT_HIST - 1)];
        p2 = s->hist[(s->h - k - 1) & (SPAT_HIST - 1)];
        p3 = s->hist[(s->h - k - 2) & (SPAT_HIST - 1)];
        v = p1 + 0.5f * f * (p2 - p0 + f * (2 * p0 - 5 * p1 + 4 * p2 - p3 + f * (3 * (p1 - p2) + p3 - p0)));
        y = (HEAD_BETA + n->alpha * HEAD_K) * norm * v + (HEAD_BETA - n->alpha * HEAD_K) * norm * s->x1[e] - a1 * s->y1[e];
        s->x1[e] = v;
        s->y1[e] = y;
        *(e ? r : l) += y * n->g;
    }
    s->h = (s->h + 1) & (SPAT_HIST - 1);
}
