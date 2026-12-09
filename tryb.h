/* tryb.h - mecz i rundy: dwie druzyny po 5, bomba, ekonomia, zmiana stron (zasady wzorowane na CS).
 * Wlaczany w strefa.c w czesci "rozgrywka", po boty.h. */

/* ---------------------------------------------------------------- koniec rundy i ekonomia */
static void giveMoney(int id, int n)
{
    if (id == PLAYER) addMoney(n);
    else if (id >= 0) {
        bots[id].money += n;
        if (bots[id].money > MAX_MONEY) bots[id].money = MAX_MONEY;
    }
}

/* druzyna 0 = gracza, 1 = przeciwna */
static int teamOfSide(int side) { return side == playerSide ? 0 : 1; }

static void endRound(int winSide, const wchar_t *why, int objective)
{
    int win = teamOfSide(winSide), lose = 1 - win, i, bonus, star = -1;
    if (phase == PH_OVER) return;
    phase = PH_OVER;
    phaseT = OVER_TIME;
    score[win]++;
    {   /* MVP rundy: kto podlozyl (po wybuchu) lub rozbroil, inaczej najwiecej zabic, potem obrazen */
        int best = mvpHero;
        if (best < 0 || sideOf(best) != winSide || !objective)
            for (best = -1, i = 0; i <= nbots; i++) {
                int id = i == nbots ? PLAYER : i;
                if ((id == PLAYER && playerOut) || sideOf(id) != winSide) continue;
                if (best < 0 || stats[id].roundKills > stats[best].roundKills ||
                    (stats[id].roundKills == stats[best].roundKills && stats[id].roundDmg > stats[best].roundDmg)) best = id;
            }
        if (best >= 0) stats[best].mvp++;
        star = best;
        mvpHero = -1;
    }
    {   /* zapis do przebiegu meczu (Tab) */
        int ri = roundNo - 1;
        if (ri >= 0 && ri < 2 * HALF_ROUNDS) {
            roundHist[ri].side = (signed char)winSide;
            roundHist[ri].kind = objective ? (winSide == SIDE_LIGHT ? RW_DEFUSE : RW_BLAST) : (timeOut && winSide == SIDE_LIGHT ? RW_TIME : RW_ELIM);
            roundHist[ri].mvpCh = star >= 0 ? (short)(star == PLAYER ? playerChar : bots[star].ch) : -1;
            if (roundNo > roundHistN) roundHistN = roundNo;
        }
    }
    winnerSide = winSide;
    wcsncpy(winWhy, why, 95);
    bonus = 1400 + 500 * lossN[lose];
    if (bonus > 3400) bonus = 3400;
    if (lossN[lose] < 4) lossN[lose]++;
    if (lossN[win] > 0) lossN[win]--;
    for (i = 0; i <= nbots; i++) {
        int id = i == nbots ? PLAYER : i, n;
        if (id == PLAYER && playerOut) continue;
        if (sideOf(id) == winSide) n = objective ? 3500 : 3250;
        else {
            n = bonus;
            if (sideOf(id) == SIDE_DARK && bombPlanted) n += 600;      /* podlozyli, ale przegrali */
            if (sideOf(id) == SIDE_DARK && !bombPlanted && timeOut && aliveOf(id)) n = 0;   /* przeczekali runde */
        }
        giveMoney(id, n);
        if (id == PLAYER) roundIncome = n;
    }
    plantT = defuseT = 0;
    defuser = -1;
    buyMenu = BM_CLOSED;
    playerStar = !playerOut && win == 0 && star == PLAYER;
    playEnd(win == 0, playerStar);
    if (!musicOn) play(win == 0 ? S_KILL : S_HURT, 0.8f);
}

/* ---------------------------------------------------------------- bomba */
static V3 spotAhead(V3 p, float dir)
{
    V3 q = v3(p.x + sinf(dir) * 0.75f, 0, p.z - cosf(dir) * 0.75f);
    float y = terrainSupport(p, 0.1f, p.y + 0.1f);
    q.y = terrainSupport(q, 0.1f, p.y + 0.1f);
    return walkable(cellX(q), cellZ(q)) && fabsf(q.y - y) < 0.4f && !overlaps(q, 0.5f) ? q : v3(p.x, y, p.z);
}

static void dropBomb(V3 at)
{
    if (bombState != BOMB_CARRIED) return;
    bombState = BOMB_DROPPED;
    bombCarrier = -1;
    bombPos = v3(at.x, terrainSupport(at, 0.1f, at.y + 0.1f), at.z);
    if (!walkable(cellX(bombPos), cellZ(bombPos))) {         /* np. nosiciel zginal na skrzyni */
        int j;
        for (j = 0; j < 4; j++) {
            int x = cellX(at) + (j == 0) - (j == 1), z = cellZ(at) + (j == 2) - (j == 3);
            if (walkable(x, z)) { bombPos = nodePos(z * MW + x + (nodeAt(at) >= NC && navFree[z * MW + x + NC] ? NC : 0)); break; }
        }
    }
    plantT = 0;
    if (playerSide == SIDE_DARK) say(L"Bomba upuszczona!");
}

static void plantBomb(int who)
{
    V3 p = posOf(who);
    float dir = who == PLAYER ? yaw : bots[who].yaw;
    bombSite = siteAt(p);
    if (bombSite < 0) { plantT = 0; return; }
    bombState = BOMB_PLANTED;
    planter = who;
    bombPos = spotAhead(p, dir);
    bombYaw = dir;
    bombT = BOMB_TIME;
    bombPlanted = 1;
    bombCarrier = -1;
    plantT = 0;
    beepT = 0.5f;
    beepGap = 0.5f;                       /* pierwszy blysk od razu */
    giveMoney(who, 300);
    {
        wchar_t t[96];
        swprintf(t, 96, L"Bomba (%ls) podłożona na %lc!", BOMBS[curMap].bomb, bombSite ? L'B' : L'A');
        say(t);
    }
    playAt(bombPos, S_BANG, 0.35f);
    playSky(SKY_PLANTED);
    if (who == PLAYER) { selectWeapon(bestGun()); lastWeapon = W_KNIFE; }
}

/* przesuwa melodie po rundzie (i tyle samo wydluza przerwe), gdy cos innego ma najpierw wybrzmiec */
static void roundTailAfter(float s)
{
    if (phase != PH_OVER) return;
    phaseT = OVER_TIME + s;
    if (jinKind == JIN_END) jinPos = -(int)((JIN_DELAY + s) * RATE);
}

static void defuseDone(int who)
{
    bombState = BOMB_DEFUSED;
    defuser = -1; defuseT = 0;
    giveMoney(who, 300);
    say(L"Bomba rozbrojona!");
    mvpHero = who;
    endRound(SIDE_LIGHT, L"Bomba rozbrojona", 1);
    playSky(SKY_DEFUSED);
    roundTailAfter(2.5f);                   /* melodia po rundzie dopiero po glosie */
}

/* obrazenia maleja z odlegloscia (krzywa Gaussa); mury ich nie zatrzymuja, kamizelka polowi */
static float blastDamage(float d, int armored)
{
    float sig = BLAST_RADIUS / 3.0f, dmg;
    if (d > BLAST_RADIUS) return 0;
    dmg = BLAST_DAMAGE * expf(-d * d / (2 * sig * sig));
    return floorf(armored ? dmg * 0.5f : dmg);
}

static void explodeBomb(void)
{
    int i, k;
    bombState = BOMB_EXPLODED;
    mvpHero = planter;
    endRound(SIDE_DARK, L"Bomba wybuchła", 1);
    nukeT = 1.6f;
    destBlast(bombPos, 600.0f, 6.0f);
    playAt(bombPos, S_NUKE, 1.0f);              /* slychac wszedzie, ale wiadomo skad */
    for (k = 0; k < 10; k++) spawnParts(add(bombPos, v3(frand() * 3 - 1.5f, 0.4f + frand() * 2, frand() * 3 - 1.5f)), 1.0f, 0.45f + frand() * 0.4f, 0.1f, 20);
    for (i = 0; i <= nbots; i++) {
        int id = i == nbots ? PLAYER : i;
        float *arm, dmg;
        if (!aliveOf(id)) continue;
        arm = id == PLAYER ? &armor : &bots[id].armor;
        dmg = blastDamage(len(sub(posOf(id), bombPos)), *arm > 0);
        if (dmg < 1) continue;
        if (*arm > 0) *arm = clampf(*arm - dmg * 0.4f, 0, 100);
        if (id == PLAYER) { blastTaken = (int)dmg; dmgFlash = 0.5f; hurtFrom(bombPos, dmg, -1); }
        woundBlast(id, add(bombPos, v3(0, 0.4f, 0)), dmg);
        applyDamage(id, dmg, -1, W_BOMB, 0);
    }
}

/* ---------------------------------------------------------------- zakupy botow */
static void botBuy(Bot *b)
{
    int rifle = b->side == SIDE_DARK ? W_AK : W_M4A1, cheap = b->side == SIDE_DARK ? W_GALIL : W_FAMAS;
    int pistols = roundNo == 1 || roundNo == HALF_ROUNDS + 1;
#define BUYIT(w) do { b->money -= WEAP[w].price; b->pri = (w); } while (0)
    if (!pistols && b->pri < 0) {
        if (b->money >= 5750 && rand() % 6 == 0) BUYIT(W_AWP);
        else if (b->money >= WEAP[rifle].price + 650) BUYIT(rifle);
        else if (b->money >= WEAP[cheap].price + 650 && rand() % 2) BUYIT(cheap);
        else if (b->money >= WEAP[W_MP5].price + 650 && rand() % 3 == 0) BUYIT(W_MP5);
        else if (b->money >= 1700 && rand() % 4 == 0 && b->sec != W_DEAGLE) { b->money -= WEAP[W_DEAGLE].price; b->sec = W_DEAGLE; }
    }
#undef BUYIT
    if (b->armor < 100 || !b->helmet) {
        if (b->money >= 1000 && !pistols) { b->money -= 1000; b->armor = 100; b->helmet = 1; }
        else if (b->money >= 650 && b->armor < 100) { b->money -= 650; b->armor = 100; }
    }
    if (b->side == SIDE_LIGHT && !b->kit && b->money >= KIT_PRICE) { b->money -= KIT_PRICE; b->kit = 1; }
    if (b->side == SIDE_LIGHT && !b->smoke && b->money >= WEAP[W_SMOKE].price) { b->money -= WEAP[W_SMOKE].price; b->smoke = 1; }
    if (b->side == SIDE_DARK && !b->smoke && b->money >= WEAP[W_SMOKE].price + 200 && rand() % 100 < 70) { b->money -= WEAP[W_SMOKE].price; b->smoke = 1; }   /* Ciemni: dym na podkladanie bomby i na snajpera */
}

/* ---------------------------------------------------------------- runda */
static void defaultGear(int id)
{
    if (id == PLAYER) {
        armor = 0; helmet = 0; pkit = 0;
        priW = -1; secW = playerSide == SIDE_DARK ? W_GLOCK : W_USP;
        memset(nade, 0, sizeof(nade));
        memset(mag, 0, sizeof(mag));
        memset(res, 0, sizeof(res));
        mag[secW] = WEAP[secW].mag; res[secW] = WEAP[secW].reserve;
    } else {
        Bot *b = &bots[id];
        b->armor = 0; b->helmet = 0; b->kit = 0; b->smoke = 0;
        b->pri = -1; b->sec = b->side == SIDE_DARK ? W_GLOCK : W_USP;
    }
}

/* wolne pola spawnu danej strony, w losowej kolejnosci */
static int spawnCells(int side, V3 *out, int max)
{
    int x, z, n = 0, i;
    char want = side == SIDE_DARK ? 'T' : 'J';
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++)
            if (cellAt(x, z) == want && n < max) out[n++] = nodePos(spawnNode(z * MW + x));
    for (i = n - 1; i > 0; i--) { int j = rand() % (i + 1); V3 t = out[i]; out[i] = out[j]; out[j] = t; }
    return n;
}

static int matchPoint;                            /* komus brakuje jednego punktu: czeka dramatyczny odglos */

static void startRound(void)
{
    V3 sp[2][8];
    int ns[2], used[2] = { 0, 0 }, i, carriers[12], nc = 0, keep[MAX_BOTS + 1];
    wchar_t t[128];
    for (i = 0; i <= MAX_BOTS; i++)            /* kto przezyl, zabiera przedmiot do rzucania na nastepna runde */
        keep[i] = (i == PLAYER ? !pdead && !playerOut : i < nbots && bots[i].alive) ? hands[i].held : -1;
    hushTaunts();
    statsRound();
    planter = mvpHero = -1;
    ns[0] = spawnCells(SIDE_DARK, sp[0], 8);
    ns[1] = spawnCells(SIDE_LIGHT, sp[1], 8);

    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        if (!b->alive) defaultGear(i);
        if (b->sec < 0) b->sec = b->side == SIDE_DARK ? W_GLOCK : W_USP;
        b->pos = sp[b->side][used[b->side]++ % ns[b->side]];
        b->yaw = b->side == SIDE_DARK ? 0 : PI;
        b->hp = 100; b->alive = 1; b->dead = 0;
        b->react = b->cool = b->think = b->flash = b->blind = b->hunt = b->seen = b->strafe = 0;
        b->shots = 0; b->target = -1;
        b->aimYaw = b->yaw; b->turnV = 0; b->lost = 0; b->vel = v3(0, 0, 0);
        b->rotTo = 0; b->rotWait = b->seeBomb = 0;
        b->lad = 0;
    }
    onLadder = -1; ladK = 0; ladCool = 0;
    doorsReset();
    bombCallReset();
    if (!playerOut) {
        if (pdead) defaultGear(PLAYER);
        ppos = sp[playerSide][used[playerSide]++ % ns[playerSide]];
        pdead = 0;
    } else pdead = 1;
    {                                                           /* znacznik 'Q' w dekoracjach mapy (Rezydencja): dokladnie jeden losowy Jasny (bot albo gracz) startuje przed tylna furtka */
        int nd, k;
        const Deco *dk = mapDeco(&mapSet[curMap], &nd);
        for (k = 0; dk && k < nd; k++) {
            int cand[MAX_BOTS + 1], nn = 0, pick, cell;
            if (dk[k].k != 'Q') continue;
            cell = (int)(dk[k].z / CELL) * MW + (int)(dk[k].x / CELL);
            for (i = 0; i < nbots; i++) if (bots[i].side == SIDE_LIGHT) cand[nn++] = i;
            if (!playerOut && playerSide == SIDE_LIGHT) cand[nn++] = PLAYER;
            if (nn) {
                V3 q = nodePos(spawnNode(cell));
                pick = cand[rand() % nn];
                if (pick == PLAYER) ppos = q; else bots[pick].pos = q;
                for (i = 0; i < nbots; i++) bots[i].detour = 0;
                {                                               /* 1-2 inne boty Jasnych ida na lewo (punkt 'W'), reszta najkrotsza droga */
                    int want = 1 + rand() % 2, got = 0, tries;
                    for (tries = 0; tries < 40 && got < want; tries++) {
                        int c2 = cand[rand() % nn];
                        if (c2 == pick || c2 == PLAYER || bots[c2].detour) continue;
                        bots[c2].detour = 1; got++;
                    }
                }
            }
            break;
        }
    }
    yaw = playerSide == SIDE_DARK ? 0 : PI;
    pitch = 0; pvy = 0; php = 100; eye = EYE_STAND; onGround = 1; airDuck = airSlow = 0; duckT = 0;
    recoil = shootCool = reloadT = dmgFlash = hitMark = 0;
    aimPendYaw = aimPendPitch = shakeT = deafT = 0;
    memset(hurtMark, 0, sizeof(hurtMark));
    recoilReset();
    flashT = whiteT = popT = hitT = throwT = boomT = roundT = nukeT = 0;
    buyMenu = BM_CLOSED; zoom = rezoom = 0; nadeArm = 0;
    memset(flying, 0, sizeof(flying));
    memset(clouds, 0, sizeof(clouds));
    memset(tracers, 0, sizeof(tracers));
    clearHoles();
    lookT = 0;
    { int n = 0; for (i = 0; i <= MAX_BOTS; i++) n += keep[i] >= 0; itemsReset(n); }
    handRoll();                                 /* kazdy dostaje na te runde jeden z pieciu przedmiotow zawodu */
    memset(nRoundKills, 0, sizeof(nRoundKills));
    for (i = 0; i <= MAX_BOTS; i++) hands[i].held = keep[i];
    lootReset();
    deadCamT = 0; deadCamHitT = -1; joyT = 0;
    memset(parts, 0, sizeof(parts));
    memset(feed, 0, sizeof(feed));
    memcpy(lastBought, bought, sizeof(bought)); nLastBought = nBought; nBought = 0;
    if (secW < 0) {                            /* bez pistoletu na starcie dostaje sie domyslny */
        secW = playerSide == SIDE_DARK ? W_GLOCK : W_USP;
        giveGun(secW);
    }
    weapon = bestGun();
    lastWeapon = priW >= 0 ? secW : W_KNIFE;
    if (priW >= 0) giveGun(priW);              /* pelna amunicja co runde, jak w CS:GO */
    giveGun(secW);
    deployT = 0.3f; swingT = 0;
    knifeReset(&knife);

    /* bomba trafia do losowego ciemnego */
    for (i = 0; i < nbots; i++) if (bots[i].side == SIDE_DARK) carriers[nc++] = i;
    if (playerSide == SIDE_DARK && !playerOut) carriers[nc++] = PLAYER;
    bombState = BOMB_CARRIED;
    bombCarrier = nc ? carriers[rand() % nc] : -1;
    bombSite = -1; bombPlanted = 0; timeOut = 0;
    plantT = defuseT = 0; defuser = -1; codeShown = 0;
    blastTaken = 0; roundIncome = 0; spectate = 0; specAuto = 1;

    phase = PH_FREEZE;
    phaseT = freezeT = FREEZE_TIME;
    playStart(curMap);
    matchPoint = score[0] == WIN_ROUNDS - 1 || score[1] == WIN_ROUNDS - 1;
    dramaStop();
    for (i = 0; i < nbots; i++) botBuy(&bots[i]);
    botPlanRound();
#ifdef STREFA_ANDROID
    swprintf(t, 128, bombCarrier == PLAYER ? L"Runda %d  -  masz bombę" : L"Runda %d", roundNo);
#else
    swprintf(t, 128, bombCarrier == PLAYER ? L"Runda %d  -  masz bombę (klawisz 5)" : L"Runda %d", roundNo);
#endif
    {                                            /* i przypomnienie, co wypadlo pod klawiszem 3 */
        size_t l = wcslen(t);
        swprintf(t + l, 128 - l, L"   ·   %ls (%+d%%)", handDef(PLAYER)->name, handPercent(playerChar, handKind[PLAYER]));
    }
    say(t);
    state = ST_PLAY;
}

/* postacie botow: bez powtorek, po 5 z puli swojej strony */
static void dealTeams(void)
{
    int pool[2][NCHAR], n[2] = { 0, 0 }, take[2] = { 0, 0 }, i, s;
    for (i = 0; i < NCHAR; i++) {
        if (i == playerChar && !playerOut) continue;
        s = isDark(i) ? SIDE_DARK : SIDE_LIGHT;
        pool[s][n[s]++] = i;
    }
    for (s = 0; s < 2; s++)
        for (i = n[s] - 1; i > 0; i--) { int j = rand() % (i + 1), t = pool[s][i]; pool[s][i] = pool[s][j]; pool[s][j] = t; }
    nbots = 9 + playerOut;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        int kills = b->kills, deaths = b->deaths;
        memset(b, 0, sizeof(*b));
        b->kills = kills; b->deaths = deaths;
        b->side = i < 4 + playerOut ? playerSide : 1 - playerSide;
        b->ch = pool[b->side][take[b->side]++];
        b->money = START_MONEY;
        defaultGear(i);
        b->alive = 1;
    }
}

/* poczatek polowy: nowe sklady, pieniadze od nowa */
static void startHalf(void)
{
    playerSide = isDark(playerChar) ? SIDE_DARK : SIDE_LIGHT;
    money = START_MONEY;
    defaultGear(PLAYER);
    pdead = 0;
    nBought = nLastBought = 0;
    lossN[0] = lossN[1] = 1;
    dealTeams();
    halftime = 0;
    { int i; for (i = 0; i <= MAX_BOTS; i++) hands[i].held = -1; }      /* nowa polowa: puste rece */
    startRound();
}

static void newGame(void)
{
    int i;
    for (i = 0; i < MAX_BOTS; i++) bots[i].kills = bots[i].deaths = 0;
    pkills = pdeaths = 0; kills = headshots = 0;
    statsReset();
    score[0] = score[1] = 0;
    roundNo = 1;
    chatClear();
    startHalf();
}

static void nextRound(void)
{
    if (score[0] >= WIN_ROUNDS || score[1] >= WIN_ROUNDS || roundNo >= 2 * HALF_ROUNDS) {
        state = ST_END;
        return;
    }
    if (roundNo == HALF_ROUNDS) {                    /* zmiana stron: wybor postaci z drugiej druzyny */
        int i, s;
        roundNo++;
        halftime = 1;
        s = 1 - playerSide;
        for (i = 0; i < NCHAR; i++)
            if ((isDark(i) ? SIDE_DARK : SIDE_LIGHT) == s) break;
        playerSide = s;
        playerChar = i;
        if (playerOut) { startHalf(); return; }
        state = ST_SELECT;
        return;
    }
    roundNo++;
    startRound();
}

static void updateRound(float dt)
{
    int i, alive[2] = { 0, 0 };
    updateTaunts(dt, phase == PH_LIVE);
    updateItems(dt);
    updateBodies(dt);
    updateDest(dt);
    updateMelee(dt);
    updateDrops(dt);
    /* ostatnie sekundy czasu na podlozenie: dramatyczna muzyka dla Ciemnych, uderzenie w chwili zero */
    dramaSync(phase == PH_LIVE && bombState != BOMB_PLANTED && playerSide == SIDE_DARK && !playerOut && phaseT <= DRAMA_FROM && phaseT > 0,
              phase == PH_OVER && timeOut, phaseT);
    if (phase == PH_FREEZE) {
        phaseT -= dt;
        freezeT = phaseT;
        syncStart(phaseT > 0 ? phaseT : 0);
        if (matchPoint && FREEZE_TIME - phaseT >= 1.0f) { matchPoint = 0; playSting(curMap); }     /* w 1. sekundzie rundy */
        if (phaseT <= 0) { phase = PH_LIVE; phaseT = ROUND_TIME; freezeT = 0; roundT = 0; }
        return;
    }
    if (nukeT > 0) nukeT -= dt;
    if (phase == PH_OVER) {
        phaseT -= dt;
        if (phaseT <= 0) nextRound();
        return;
    }
    roundT += dt;

    /* podniesienie lezacej bomby */
    if (bombState == BOMB_DROPPED) {
        if (dropDelay > 0) dropDelay -= dt;
        for (i = 0; i <= nbots; i++) {
            int id = i == nbots ? PLAYER : i;
            if (!aliveOf(id) || stunned(id) || sideOf(id) != SIDE_DARK || flatDist(posOf(id), bombPos) > 1.1f || fabsf(posOf(id).y - bombPos.y) > 1.3f) continue;
            if (id == PLAYER && dropDelay > 0) continue;
            bombState = BOMB_CARRIED;
            bombCarrier = id;
#ifdef STREFA_ANDROID
            if (id == PLAYER) say(L"Masz bombę");
#else
            if (id == PLAYER) say(L"Masz bombę (klawisz 5)");
#endif
            else {
                Bot *pb = &bots[id];
                int sn = siteNear(pb->pos);
                if (sn >= 0) {                               /* podniesiona przy bombsite: zostaje i podklada, zamiast wracac trasa natarcia od poczatku */
                    pb->post = sn; pb->stage = 2; pb->lookT = 0;
                    if (siteAt(pb->pos) >= 0) pb->hold = pb->pos;
                    else botNewHold(pb);
                } else { pb->stage = 0; botNewHold(pb); }
            }
            bombSay(id, BMB_PICK);
            break;
        }
    }

    for (i = 0; i <= nbots; i++) {
        int id = i == nbots ? PLAYER : i;
        if (aliveOf(id)) alive[sideOf(id)]++;
    }
    if (bombState == BOMB_PLANTED) {
        float before = bombT;
        bombT -= dt;
        beepT -= dt;
        if (beepT <= 0 && bombT > 0) {
            beepT = beepGap = 0.12f + 0.9f * clampf(bombT / BOMB_TIME, 0, 1);
            playAt(bombPos, S_BEEP, clampf(9.0f / (flatDist(listener(), bombPos) + 1.0f), 0.18f, 0.8f));
        }
        if (before > 10 && bombT <= 10) say(L"10 sekund!");
        if (bombT <= 0) explodeBomb();
        else if (alive[SIDE_LIGHT] == 0) endRound(SIDE_DARK, L"Wszyscy jaśni wyeliminowani", 0);
    } else {
        phaseT -= dt;
        if (alive[SIDE_DARK] == 0) endRound(SIDE_LIGHT, L"Wszyscy ciemni wyeliminowani", 0);
        else if (alive[SIDE_LIGHT] == 0) endRound(SIDE_DARK, L"Wszyscy jaśni wyeliminowani", 0);
        else if (phaseT <= 0) { phaseT = 0; timeOut = 1; endRound(SIDE_LIGHT, L"Czas minął", 0); if (dramaOn) roundTailAfter(1.8f); }
    }
    /* cyfry kodu przy podkladaniu i rozbrajaniu */
    {
        float u = 0;
        int n;
        if (plantT > 0) u = plantT / PLANT_TIME;
        else if (defuser >= 0) u = defuseT / (defuser == PLAYER ? (pkit ? DEFUSE_KIT : DEFUSE_TIME) : (bots[defuser].kit ? DEFUSE_KIT : DEFUSE_TIME));
        n = (int)(u * 4.6f);
        if (n > 4) n = 4;
        if (n > codeShown && (plantT > 0 || defuser >= 0)) {
            V3 at = plantT > 0 ? posOf(bombCarrier) : bombPos;
            soundAt(at, S_KEY, 0.8f, VOICE_RANGE);
        }
        codeShown = n;
    }
}
