/* glosy.h - okrzyki bojowe i krzyki bolu: kto i kiedy krzyczy. Odtwarzanie jest w czesci dzwiekowej strefa.c.
 * Krzyczec moze tylko zywa postac; gdy zginie w pol zdania, glos milknie. */

static void playTaunt(int ch, int line, float vol);
static void stopTaunt(void);
static void tauntVolume(float vol);
static void playCry(int slot, int ch, int line, float vol);
static void stopCry(int slot);
static void cryVolume(int slot, float vol);

static int tauntsOn = 1, tauntWho = -1;
static float tauntT, tauntCd, tauntIdle = 6.0f;
static const wchar_t *tauntText;
static float tauntHeard;                          /* jak glosno slychac teraz mowiacego (0: za daleko) */
static unsigned short tauntUsed[NCHAR];          /* zeby kazda postac najpierw powiedziala wszystkie 10 */

static struct { int who; float t, heard; const wchar_t *text; } pain[NCRY];
static signed char painLast[NCHAR];                  /* numer ostatniego krzyku + 1 */

/* czy ta osoba (albo ktokolwiek, gdy id < 0) wlasnie krzyczy z bolu */
static int crying(int id)
{
    int i;
    for (i = 0; i < NCRY; i++) if (pain[i].t > 0 && (id < 0 || pain[i].who == id)) return 1;
    return 0;
}

static void hushPain(int id)
{
    int i;
    for (i = 0; i < NCRY; i++)
        if (pain[i].t > 0 && (id < 0 || pain[i].who == id)) { stopCry(i); pain[i].t = 0; }
}

static void hushTaunts(void)
{
    hushPain(-1);
    stopTaunt();
    tauntT = tauntCd = 0;
    tauntWho = -1;
    tauntIdle = 3.0f + frand() * 4.0f;
}

/* okrzyk slychac jak kroki: ciszej z odlegloscia, za sciana o 33% slabiej */
static float voiceOf(int id)
{
    return 0.95f * loudness(posOf(id), VOICE_RANGE);          /* wlasny glos: odleglosc zero */
}

/* force: po zabiciu przeciwnika nie trzeba czekac na przerwe, byle nikt wlasnie nie mowil */
static void shout(int id, int force)
{
    int ch, k;
    float vol;
    if (!tauntsOn || tauntT > 0 || (!force && tauntCd > 0) || !aliveOf(id) || crying(id)) return;
    vol = voiceOf(id);
    if (vol <= 0) return;                                     /* poza zasiegiem sluchu */
    ch = id == PLAYER ? playerChar : bots[id].ch;
    if (tauntUsed[ch] == (1 << TAUNTS) - 1) tauntUsed[ch] = 0;
    do k = rand() % TAUNTS; while (tauntUsed[ch] & (1 << k));
    tauntUsed[ch] |= (unsigned short)(1 << k);
    tauntWho = id;
    tauntText = TAUNT[ch][k].text;
    tauntT = (float)TAUNT[ch][k].n / TAUNT_RATE + 0.3f;
    tauntCd = tauntT + 2.0f + frand() * 3.0f;
    tauntHeard = vol;
    playTaunt(ch, k, vol);
}

/* krzyk po trafieniu przedmiotem; slychac tak samo jak okrzyki. Tylko zywy. */
static void cryOut(int id)
{
    int i, ch, k, slot = 0;
    float vol;
    if (!tauntsOn || !aliveOf(id)) return;
    if (tauntWho == id && tauntT > 0) { stopTaunt(); tauntT = 0; }     /* przerywa wlasny docinek */
    hushPain(id);
    vol = loudness(posOf(id), VOICE_RANGE);
    if (vol <= 0) return;
    for (i = 1; i < NCRY; i++) if (pain[i].t < pain[slot].t) slot = i;
    ch = id == PLAYER ? playerChar : bots[id].ch;
    if (painLast[ch]) { k = rand() % (PAINS - 1); if (k >= painLast[ch] - 1) k++; }
    else k = rand() % PAINS;                          /* nigdy dwa razy z rzedu ten sam */
    painLast[ch] = (signed char)(k + 1);
    pain[slot].who = id;
    pain[slot].text = PAIN[ch][k].text;
    pain[slot].t = (float)PAIN[ch][k].n / TAUNT_RATE + 0.3f;
    pain[slot].heard = vol;
    playCry(slot, ch, k, vol);
}

/* czyj napis pokazac: najswiezszy slyszalny krzyk, a gdy nikt nie krzyczy - okrzyk bojowy */
static const wchar_t *voiceCaption(int *who)
{
    int i, best = -1;
    for (i = 0; i < NCRY; i++)
        if (pain[i].t > 0.3f && pain[i].heard > 0 && aliveOf(pain[i].who) && (best < 0 || pain[i].t > pain[best].t)) best = i;
    if (best >= 0) { *who = pain[best].who; return pain[best].text; }
    if (tauntT > 0.3f && tauntHeard > 0 && tauntText && aliveOf(tauntWho)) { *who = tauntWho; return tauntText; }
    return NULL;
}

static void updateTaunts(float dt, int live)
{
    int c;
    for (c = 0; c < NCRY; c++) {
        if (pain[c].t <= 0) continue;
        pain[c].t -= dt;
        if (!aliveOf(pain[c].who)) { stopCry(c); pain[c].t = 0; }
        else cryVolume(c, pain[c].heard = loudness(posOf(pain[c].who), VOICE_RANGE));
    }
    if (tauntT > 0) {
        tauntT -= dt;
        if (!aliveOf(tauntWho)) { stopTaunt(); tauntT = 0; }
        else tauntVolume(tauntHeard = voiceOf(tauntWho));     /* mowiacy sie porusza */
    }
    if (tauntCd > 0) tauntCd -= dt;
    if (!live) return;
    tauntIdle -= dt;
    if (tauntIdle <= 0 && tauntCd <= 0) {                    /* ktos z zywych odzywa sie sam z siebie */
        int alive[MAX_BOTS + 1], n = 0, i;
        for (i = 0; i <= nbots; i++) {
            int id = i == nbots ? PLAYER : i;
            if (aliveOf(id) && voiceOf(id) > 0) alive[n++] = id;
        }
        if (n) shout(alive[rand() % n], 0);
        tauntIdle = 4.0f + frand() * 7.0f;
    }
}
