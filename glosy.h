/* glosy.h - okrzyki bojowe, krzyki bolu i odglosy smierci: kto i kiedy krzyczy. Odtwarzanie jest w czesci dzwiekowej strefa.c.
 * Okrzyki i krzyki bolu to tylko zywi; gdy ktos zginie w pol zdania, glos milknie i slychac odglos smierci.
 * Kazda uslyszana kwestia trafia na liste na ekranie (jak czat w CS). Tu tez podziekowania za pomszczenie. */

static void playTaunt(int ch, int line, float vol);
static void stopTaunt(void);
static void tauntVolume(float vol);
static void playOwn(int ch, int line, float vol);
static void stopOwn(void);
static void playCry(int slot, int ch, int line, float vol);
static void playDeath(int slot, int ch, int line, float vol);
static void stopCry(int slot);
static void cryVolume(int slot, float vol);
static void playThanks(int ch, int line, float vol);
static void stopThanks(void);
static void playWarn(int ch, int kind, float vol);
static void stopWarn(void);
static void warnVolume(float vol);
static float deathVoiceLeft(int id);

static int tauntsOn = 1, tauntWho = -1;
static float tauntT, tauntCd, tauntIdle = 6.0f;
static const wchar_t *tauntText;
static float tauntHeard;                          /* jak glosno slychac teraz mowiacego (0: za daleko) */
static unsigned short tauntUsed[NCHAR];          /* zeby kazda postac najpierw powiedziala wszystkie 10 */

#define OWN_PAUSE 5.0f                            /* przerwa po okrzyku gracza */
static float ownT, ownCd;                         /* trwa okrzyk gracza / ile jeszcze czekac */
static const wchar_t *ownText;

/* lista wypowiedzi: nowa nie nadpisuje poprzednich, tylko dochodzi na dole (0: najstarsza) */
#define CHAT_MAX 7
#define CHAT_TIME 12.0f                           /* tyle linia wisi na ekranie */
static struct { wchar_t name[32], text[128]; int side, who; const wchar_t *line; float t; } chat[CHAT_MAX];
static int chatN;

static void chatClear(void) { chatN = 0; }

static void chatAdd(int who, const wchar_t *line, int to)      /* to >= 0: do kogo (podziekowanie) */
{
    if (chatN == CHAT_MAX) { memmove(&chat[0], &chat[1], sizeof(chat[0]) * (CHAT_MAX - 1)); chatN--; }
    wcsncpy(chat[chatN].name, nameOf(who), 31); chat[chatN].name[31] = 0;
    if (to >= 0) swprintf(chat[chatN].text, 128, L"%ls  (dla: %ls)", line, nameOf(to));
    else { wcsncpy(chat[chatN].text, line, 127); chat[chatN].text[127] = 0; }
    chat[chatN].side = sideOf(who);
    chat[chatN].who = who;
    chat[chatN].line = line;
    chat[chatN].t = CHAT_TIME;
    chatN++;
}

static void chatTick(float dt)
{
    int i, k = 0;
    for (i = 0; i < chatN; i++) {
        chat[i].t -= dt;
        if (chat[i].t > 0) { if (k != i) chat[k] = chat[i]; k++; }
    }
    chatN = k;
}

/* podziekowanie: ktos zginal, w ciagu 5 s kolega zalatwil jego zabojce i poleglemu przypadla za to asysta.
 * Czeka, az ucichna inne glosy, akcenty i strzaly, zeby na nic nie wchodzilo. */
#define THX_MIN 1.2f                            /* najwczesniej tyle po pomszczeniu */
#define THX_QUIET 0.6f                          /* tyle musi byc cicho */
#define THX_SHOTS 0.8f                          /* tyle bez wystrzalow i wybuchow... */
#define THX_SHOTS_MAX 6.0f                      /* ...ale po tym czasie strzaly juz nie wstrzymuja */
#define THX_PATIENCE 12.0f                      /* dluzej nie czeka: zostaje sam napis */
#define AVENGE_TIME 5.0f
static struct { int by; float t; } slain[MAX_BOTS + 1];      /* kto go zabil i ile jeszcze czasu na pomszczenie */
static int thxWho = -1, thxTo;                               /* czekajace podziekowanie: kto komu */
static float thxWait, thxT;

static float thxQuiet, shotAgo = 10.0f;                      /* od kiedy cicho; ile temu padl strzal */
static int thxLine, thxHeld;                                 /* ktore zdanie; czy melodia po rundzie juz przesunieta */
static void roundTailAfter(float s);

static void thanksQueue(int who, int to) { thxWho = who; thxTo = to; thxWait = thxQuiet = 0; thxLine = rand() % THANKS; thxHeld = 0; }

static void thanksReset(void)
{
    stopThanks();
    thxWho = -1;
    thxT = 0;
    memset(slain, 0, sizeof(slain));
}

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
    thanksReset();
    tauntWho = -1;
    tauntIdle = 3.0f + frand() * 4.0f;
}

/* okrzyk slychac jak kroki: ciszej z odlegloscia, za sciana o 33% slabiej */
static float voiceOf(int id)
{
    return 0.95f * loudness(posOf(id), VOICE_RANGE);          /* wlasny glos: odleglosc zero */
}

/* okrzyk "widze bombe": Jasny bot zobaczyl nosiciela albo lezaca bombe. Jeden limit czasu na cala druzyne:
 * nastepny okrzyk najwczesniej po BOMB_CALL_GAP s. Lezaca bombe oglasza sie tylko raz (do podniesienia). */
#define BOMB_CALL_GAP 30.0f
#define WARN_RADIO_VOL 0.85f
static int warnWho = -1, warnPend = -1, warnKind, bombCalledDrop, warnDead, warnPlayKind;
static float warnT, warnWait, bombCallCd;

static void bombCallReset(void) { warnWho = warnPend = -1; warnT = warnWait = bombCallCd = 0; bombCalledDrop = warnDead = 0; stopWarn(); }

static int warnBusy(void)
{
    return tauntT > 0 || ownT > 0 || thxWho >= 0 || thxT > 0 || sky.on || warnT > 0;
}

static void warnPlay(int id, int kind)
{
    int ch = id == PLAYER ? playerChar : bots[id].ch, lost = kind == BMB_LOST, joy = kind == BMB_JOY;     /* BMB_LOST mowi juz martwy: "bomba lezy" */
    float vol;
    if (!tauntsOn || (!lost && !joy && (!aliveOf(id) || crying(id)))) return;
    if (sideOf(id) != playerSide) return;                      /* radio druzyny: przeciwnik tego nie slyszy */
    vol = joy ? 0.95f : WARN_RADIO_VOL;                                      /* radio: tak samo glosno wszedzie, bez odleglosci i scian */
    warnWho = id;
    warnDead = lost || joy; warnPlayKind = kind;
    warnT = (float)SEEBOMB[ch][kind].n / TAUNT_RATE + 0.3f;
    playWarn(ch, kind, vol);
    chatAdd(id, SEEBOMB[ch][kind].text, -1);
}

/* wola Jasny (bot albo gracz); kind: SEE_ANY, SEE_A, SEE_B. Zwraca 0, gdy limit czasu jeszcze nie minal (nic sie nie dzieje) */
static int bombCall(int id, int kind)
{
    if (bombCallCd > 0 || (bombState == BOMB_DROPPED && bombCalledDrop)) return 0;
    if (warnPend >= 0 && warnKind == BMB_LOST) return 0;       /* "bomba lezy" po smierci jest wazniejsze */
    bombCallCd = BOMB_CALL_GAP;
    if (bombState == BOMB_DROPPED) bombCalledDrop = 1;
    if (warnBusy()) { warnPend = id; warnKind = kind; warnWait = 0; } else warnPlay(id, kind);
    return 1;
}

/* okrzyk o wlasnej bombie: BMB_PICK podniosl lezaca, BMB_THROW wyrzucil, BMB_LOST zginal z nia (mowi po swoim okrzyku smierci) */
static void bombSay(int id, int kind)
{
    if (kind != BMB_LOST && warnPend >= 0 && warnKind == BMB_LOST) return;
    if (kind == BMB_LOST || kind == BMB_JOY || warnBusy()) { warnPend = id; warnKind = kind; warnWait = 0; }
    else warnPlay(id, kind);
}

static void updateWarn(float dt)
{
    if (bombCallCd > 0) bombCallCd -= dt;
    if (bombState != BOMB_DROPPED) bombCalledDrop = 0;      /* podniesiona: nastepny upadek znow sie liczy */
    if (warnT > 0) {
        warnT -= dt;
        if (warnWho < 0 || (!warnDead && !aliveOf(warnWho))) { stopWarn(); warnT = 0; }
        else warnVolume(warnPlayKind == BMB_JOY ? 0.95f : WARN_RADIO_VOL);
    }
    if (warnPend >= 0) {                                     /* poczekal, az ktos skonczy mowic */
        warnWait += dt;
        if ((warnKind != BMB_LOST && warnKind != BMB_JOY && !aliveOf(warnPend)) || warnWait > (warnKind == BMB_LOST || warnKind == BMB_JOY ? 7.0f : 3.0f)) warnPend = -1;
        else if (!warnBusy() && ((warnKind != BMB_LOST && warnKind != BMB_JOY) || deathVoiceLeft(warnPend) <= 0)) { warnPlay(warnPend, warnKind); warnPend = -1; }
    }
}

/* force: po zabiciu przeciwnika nie trzeba czekac na przerwe, byle nikt wlasnie nie mowil */
static void shout(int id, int force)
{
    int ch, k;
    float vol;
    if (!tauntsOn || tauntT > 0 || (!force && tauntCd > 0) || !aliveOf(id) || crying(id)) return;
    if (thxWho >= 0 || thxT > 0) return;                      /* nikt nie wchodzi w podziekowanie */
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
    chatAdd(id, tauntText, -1);
}

static int crying(int id);

/* okrzyk gracza pod E: jeden naraz, potem przerwa */
static void playerShout(void)
{
    int k;
    if (!tauntsOn || !aliveOf(PLAYER) || ownT > 0 || ownCd > 0 || crying(PLAYER) || thxT > 0) return;
    k = nextTaunt(playerChar);
    ownText = TAUNT[playerChar][k].text;
    ownT = (float)TAUNT[playerChar][k].n / TAUNT_RATE;
    playOwn(playerChar, k, voiceOf(PLAYER));
    chatAdd(PLAYER, ownText, -1);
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
/* ile jeszcze potrwa glos smierci tej osoby (0: nie gra) */
static float deathVoiceLeft(int id)
{
    int c;
    for (c = 0; c < NCRY; c++) if (pain[c].t > 0 && pain[c].dead && pain[c].who == id) return pain[c].t;
    return 0;
}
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
    chatAdd(id, pain[slot].text, -1);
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
    chatAdd(id, pain[slot].text, -1);
}

/* czy teraz mowi albo gra cos, na co podziekowanie by weszlo */
static int thanksBlocked(void)
{
    return tauntT > 0 || ownT > 0 || crying(-1) || sky.on || musicCue() ||
           (shotAgo < THX_SHOTS && thxWait < THX_SHOTS_MAX && phase != PH_OVER);
}

/* podziekowanie slyszy tylko druzyna dziekujacego (jak radio) */
static void updateThanks(float dt)
{
    int i, ch;
    float len_;
    for (i = 0; i <= MAX_BOTS; i++) if (slain[i].t > 0) slain[i].t -= dt;
    if (shotAgo < 10.0f) shotAgo += dt;
    if (thxT > 0) { thxT -= dt; return; }
    if (thxWho < 0) return;
    if (!tauntsOn || sideOf(thxWho) != playerSide) { thxWho = -1; return; }
    ch = thxWho == PLAYER ? playerChar : bots[thxWho].ch;
    len_ = (float)THANK[ch][thxLine].n / TAUNT_RATE;
    if (phase == PH_OVER && !thxHeld) {                      /* koniec rundy: melodia poczeka, az padnie "dziekuje" */
        float busy = THX_MIN;
        for (i = 0; i < NCRY; i++) if (pain[i].t > busy) busy = pain[i].t;
        if (sky.on && busy < 2.8f) busy = 2.8f;
        if (tauntT > busy) busy = tauntT;
        roundTailAfter(busy + THX_QUIET + len_ + 0.3f);
        thxHeld = 1;
    }
    thxWait += dt;
    thxQuiet = thanksBlocked() ? 0 : thxQuiet + dt;
    if (thxWait >= THX_MIN && thxQuiet >= THX_QUIET) {
        playThanks(ch, thxLine, 0.95f);
        thxT = len_ + 0.3f;
    } else if (thxWait < THX_PATIENCE) return;
    chatAdd(thxWho, THANK[ch][thxLine].text, thxTo);
    thxWho = -1;
}

static void updateTaunts(float dt, int live)
{
    int c;
    chatTick(dt);
    updateThanks(dt);
    updateWarn(dt);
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
