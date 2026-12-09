/* wyniki.h - statystyki meczu jak w tabeli CS2 i kolejnosc w tabeli.
 * Uczestnicy: 0..MAX_BOTS-1 to boty, PLAYER to gracz. Statystyki naleza do miejsca w druzynie. */

#define ASSIST_DMG 41.0f          /* tyle obrazen zadanych ofierze daje asyste (jak w CS) */

typedef struct {
    float dmg, ud;                /* obrazenia zadane przeciwnikom; w tym granatami */
    int assists, hsk, ef, mvp;    /* asysty, zabicia w glowe, oslepieni przeciwnicy, najlepszy w rundzie */
    int roundKills;
    float roundDmg;
} Stat;

static Stat stats[MAX_BOTS + 1];
static float dealt[MAX_BOTS + 1][MAX_BOTS + 1];   /* [kto][komu] obrazenia w tej rundzie */
static int flashedBy[MAX_BOTS + 1];
static int planter = -1, mvpHero = -1;             /* kto podlozyl; bohater rozstrzygniecia */
static int playerStar;                              /* gracz byl MVP skonczonej rundy */

/* przebieg meczu: jak rozstrzygnieto kazda runde i kto byl w niej MVP (tabela pod Tab) */
enum { RW_ELIM, RW_BLAST, RW_DEFUSE, RW_TIME };      /* eliminacja, wybuch bomby, rozbrojenie, koniec czasu */
typedef struct { signed char side, kind; short mvpCh; } RoundRec;     /* side: kto wygral (SIDE_*), -1: jeszcze nie rozegrana; mvpCh: postac MVP albo -1 */
static RoundRec roundHist[2 * HALF_ROUNDS + 1];
static int roundHistN;                                  /* ile rund juz zapisano (numer ostatniej) */

static void statsReset(void) { memset(stats, 0, sizeof(stats)); memset(roundHist, 0, sizeof(roundHist)); roundHistN = 0; }

static void statsRound(void)
{
    int i;
    for (i = 0; i <= MAX_BOTS; i++) { stats[i].roundKills = 0; stats[i].roundDmg = 0; flashedBy[i] = -1; }
    memset(dealt, 0, sizeof(dealt));
}

/* obrazenia przeciwnika (tylko tyle, ile mial zdrowia) */
static void statsDamage(int from, int id, float d, int he)
{
    stats[from].dmg += d;
    stats[from].roundDmg += d;
    if (he) stats[from].ud += d;
    dealt[from][id] += d;
}

/* przeciwnik zabity: asysta dla tego, kto go najmocniej poranil albo oslepil */
static int statsKill(int from, int id, int head, int blind)
{
    int i, best = -1;
    stats[from].roundKills++;
    if (head) stats[from].hsk++;
    for (i = 0; i <= MAX_BOTS; i++)
        if (i != from && dealt[i][id] >= ASSIST_DMG && (best < 0 || dealt[i][id] > dealt[best][id])) best = i;
    if (best < 0 && blind && flashedBy[id] >= 0 && flashedBy[id] != from) best = flashedBy[id];
    if (best >= 0) stats[best].assists++;
    return best;
}

/* czy a stoi w tabeli wyzej niz b: obrazenia, potem zabicia, potem mniej zgonow */
static int statsBetter(int a, int b, int ka, int kb, int da, int db)
{
    int x = (int)stats[a].dmg, y = (int)stats[b].dmg;
    if (x != y) return x > y;
    if (ka != kb) return ka > kb;
    return da < db;
}
