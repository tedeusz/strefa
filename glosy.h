/* glosy.h - okrzyki bojowe: kto i kiedy krzyczy. Odtwarzanie jest w czesci dzwiekowej strefa.c.
 * Krzyczec moze tylko zywa postac; gdy zginie w pol zdania, glos milknie. */

static void playTaunt(int ch, int line, float vol);
static void stopTaunt(void);
static void tauntVolume(float vol);

static int tauntsOn = 1, tauntWho = -1;
static float tauntT, tauntCd, tauntIdle = 6.0f;
static const wchar_t *tauntText;
static float tauntHeard;                          /* jak glosno slychac teraz mowiacego (0: za daleko) */
static unsigned short tauntUsed[NCHAR];          /* zeby kazda postac najpierw powiedziala wszystkie 10 */

static void hushTaunts(void)
{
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
    if (!tauntsOn || tauntT > 0 || (!force && tauntCd > 0) || !aliveOf(id)) return;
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

static void updateTaunts(float dt, int live)
{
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
