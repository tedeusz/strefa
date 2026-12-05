/* glosy.h - okrzyki bojowe, krzyki bolu i odglosy smierci: kto i kiedy krzyczy. Odtwarzanie jest w czesci dzwiekowej strefa.c.
 * Okrzyki i krzyki bolu to tylko zywi; gdy ktos zginie w pol zdania, glos milknie i slychac odglos smierci. */

static void playTaunt(int ch, int line, float vol);
static void stopTaunt(void);
static void tauntVolume(float vol);
static void playOwn(int ch, int line, float vol);
static void stopOwn(void);
static void playCry(int slot, int ch, int line, float vol);
static void playDeath(int slot, int ch, int line, float vol);
static void stopCry(int slot);
static void cryVolume(int slot, float vol);

static int tauntsOn = 1, tauntWho = -1;
static float tauntT, tauntCd, tauntIdle = 6.0f;
static const wchar_t *tauntText;
static float tauntHeard;                          /* jak glosno slychac teraz mowiacego (0: za daleko) */
static unsigned short tauntUsed[NCHAR];          /* zeby kazda postac najpierw powiedziala wszystkie 10 */

#define OWN_PAUSE 5.0f                            /* przerwa po okrzyku gracza */
static float ownT, ownCd;                         /* trwa okrzyk gracza / ile jeszcze czekac */
static const wchar_t *ownText;

#define CAPTION_HOLD 5.0f                         /* tyle napis zostaje po tym, jak glos ucichnie */
static float holdT;
static int holdWho;
static const wchar_t *holdText;

/* przerwany okrzyk gracza (bol, smierc): przerwa liczy sie tak samo */
static void hushOwn(void)
{
    if (ownT > 0) { stopOwn(); ownT = 0; ownCd = OWN_PAUSE; }
}

static int nextTaunt(int ch)
{
    int k;
    if (tauntUsed[ch] == (1 << TAUNTS) - 1) tauntUsed[ch] = 0;
    do k = rand() % TAUNTS; while (tauntUsed[ch] & (1 << k));
    tauntUsed[ch] |= (unsigned short)(1 << k);
    return k;
}

static struct { int who, dead; float t, heard; const wchar_t *text; } pain[NCRY];
static signed char painLast[NCHAR], deathLast[NCHAR];     /* numer ostatniego nagrania + 1 */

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
    stopOwn();
    ownT = ownCd = 0;
    tauntT = tauntCd = 0;
    holdT = 0;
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
    k = nextTaunt(ch);
    tauntWho = id;
    tauntText = TAUNT[ch][k].text;
    tauntT = (float)TAUNT[ch][k].n / TAUNT_RATE + 0.3f;
    tauntCd = tauntT + 2.0f + frand() * 3.0f;
    tauntHeard = vol;
    playTaunt(ch, k, vol);
}

static int crying(int id);

/* okrzyk gracza pod E: jeden naraz, potem przerwa */
static void playerShout(void)
{
    int k;
    if (!tauntsOn || !aliveOf(PLAYER) || ownT > 0 || ownCd > 0 || crying(PLAYER)) return;
    k = nextTaunt(playerChar);
    ownText = TAUNT[playerChar][k].text;
    ownT = (float)TAUNT[playerChar][k].n / TAUNT_RATE;
    playOwn(playerChar, k, voiceOf(PLAYER));
}

/* wolne miejsce na glos, a gdy wszystkie zajete - najslabiej slyszalny (wlasnej smierci nic nie zagluszy) */
static int cryslot(void)
{
    int i, best = -1;
    for (i = 0; i < NCRY; i++) if (pain[i].t <= 0) return i;
    for (i = 0; i < NCRY; i++)
        if (!(pain[i].dead && pain[i].who == PLAYER) && (best < 0 || pain[i].heard < pain[best].heard)) best = i;
    return best < 0 ? 0 : best;
}

/* losowy numer nagrania, nigdy ten sam dwa razy z rzedu */
static int fresh_line(signed char *last, int n)
{
    int k;
    if (*last) { k = rand() % (n - 1); if (k >= *last - 1) k++; }
    else k = rand() % n;
    *last = (signed char)(k + 1);
    return k;
}

/* lezacy martwy: wlasny glos zawsze pelny, cudzy jak kazdy dzwiek od osoby */
static float deathVolume(int id) { return id == PLAYER ? 1.0f : loudness(posOf(id), VOICE_RANGE); }

static void deathCry(int id)
{
    int ch, k, slot;
    float vol;
    if (!tauntsOn) return;
    vol = deathVolume(id);
    if (vol <= 0) return;
    slot = cryslot();
    if (pain[slot].t > 0 && pain[slot].heard > vol) return;      /* wszystko zajete glosniejszymi */
    ch = id == PLAYER ? playerChar : bots[id].ch;
    k = fresh_line(&deathLast[ch], DEATHS);
    stopCry(slot);
    pain[slot].who = id;
    pain[slot].dead = 1;
    pain[slot].text = DEATH[ch][k].text;
    pain[slot].t = (float)DEATH[ch][k].n / TAUNT_RATE + 0.3f;
    pain[slot].heard = vol;
    playDeath(slot, ch, k, vol);
}

/* krzyk po trafieniu przedmiotem; slychac tak samo jak okrzyki. Tylko zywy. */
static void cryOut(int id)
{
    int ch, k, slot;
    float vol;
    if (!tauntsOn || !aliveOf(id)) return;
    if (tauntWho == id && tauntT > 0) { stopTaunt(); tauntT = 0; }     /* przerywa wlasny docinek */
    if (id == PLAYER) hushOwn();
    hushPain(id);
    vol = loudness(posOf(id), VOICE_RANGE);
    if (vol <= 0) return;
    slot = cryslot();
    ch = id == PLAYER ? playerChar : bots[id].ch;
    k = fresh_line(&painLast[ch], PAINS);
    stopCry(slot);
    pain[slot].who = id;
    pain[slot].dead = 0;
    pain[slot].text = PAIN[ch][k].text;
    pain[slot].t = (float)PAIN[ch][k].n / TAUNT_RATE + 0.3f;
    pain[slot].heard = vol;
    playCry(slot, ch, k, vol);
}

/* czyj napis pokazac: najswiezszy slyszalny krzyk, a gdy nikt nie krzyczy - okrzyk bojowy */
static const wchar_t *voiceCaption(int *who)
{
    int i, best = -1;
    if (ownT > 0 && aliveOf(PLAYER)) { *who = PLAYER; return ownText; }
    for (i = 0; i < NCRY; i++)
        if (pain[i].t > 0.3f && pain[i].heard > 0 && (pain[i].dead || aliveOf(pain[i].who)) && (best < 0 || pain[i].t > pain[best].t)) best = i;
    if (best >= 0) { *who = pain[best].who; return pain[best].text; }
    if (tauntT > 0.3f && tauntHeard > 0 && tauntText && aliveOf(tauntWho)) { *who = tauntWho; return tauntText; }
    return NULL;
}

/* napis na ekranie: trwajacy glos, a po nim ostatni jeszcze przez CAPTION_HOLD; nowy zastepuje go od razu */
static const wchar_t *shownCaption(int *who)
{
    const wchar_t *now = voiceCaption(who);
    if (now) return now;
    if (holdT <= 0) return NULL;
    *who = holdWho;
    return holdText;
}

static void keepCaption(float dt)
{
    int who = 0;
    const wchar_t *now = voiceCaption(&who);
    if (now) { holdText = now; holdWho = who; holdT = CAPTION_HOLD; }
    else if (holdT > 0) holdT -= dt;
}

static void updateTaunts(float dt, int live)
{
    int c;
    keepCaption(dt);
    if (ownT > 0) {
        ownT -= dt;
        if (ownT <= 0 || !aliveOf(PLAYER)) { ownT = 0.001f; hushOwn(); }
    } else if (ownCd > 0) ownCd -= dt;
    for (c = 0; c < NCRY; c++) {
        if (pain[c].t <= 0) continue;
        pain[c].t -= dt;
        if (pain[c].dead) cryVolume(c, pain[c].heard = deathVolume(pain[c].who));
        else if (!aliveOf(pain[c].who)) { stopCry(c); pain[c].t = 0; }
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
    if (tauntIdle <= 0 && tauntCd <= 0) {                    /* ktorys z zywych botow odzywa sie sam z siebie */
        int alive[MAX_BOTS + 1], n = 0, i;
        for (i = 0; i < nbots; i++)
            if (aliveOf(i) && voiceOf(i) > 0) alive[n++] = i;
        if (n) shout(alive[rand() % n], 0);
        tauntIdle = 4.0f + frand() * 7.0f;
    }
}
