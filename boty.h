/* boty.h - sztuczna inteligencja obu druzyn: ruch, walka, podkladanie, obrona i rozbrajanie.
 * Wlaczany w strefa.c w czesci "rozgrywka", przed tryb.h. */

static void plantBomb(int who);
static void defuseDone(int who);

#define NDIFF 4                      /* dziecko, latwy, normalny, trudny */
static const float REACT_T[NDIFF] = { 1.30f, 0.70f, 0.42f, 0.23f };
static const float FIRE_T[NDIFF] = { 0.85f, 0.52f, 0.32f, 0.21f };      /* pojedyncze strzaly */
static const float PAUSE_T[NDIFF] = { 1.20f, 0.70f, 0.42f, 0.26f };     /* przerwa miedzy seriami z broni automatycznej */
static const float AIM_ACC[NDIFF] = { 0.16f, 0.36f, 0.55f, 0.76f };
static const float AIM_HEAD[NDIFF] = { 0.02f, 0.06f, 0.12f, 0.22f };
static const int BURST_MIN[NDIFF] = { 1, 2, 3, 3 };                     /* seria: od tylu strzalow... */
static const int BURST_VAR[NDIFF] = { 2, 2, 3, 3 };                     /* ...i tyle mozliwych dlugosci */

static int cellX(V3 p) { return (int)(p.x / CELL); }
static int cellZ(V3 p) { return (int)(p.z / CELL); }
/* srodek pola; w danych mapy cx >= MW oznacza pomost nad polem cx - MW */
static V3 cellCenter(int cx, int cz) { return nodePos(cz * MW + cx % MW + (cx >= MW ? NC : 0)); }
static float flatDist(V3 a, V3 b) { float dx = a.x - b.x, dz = a.z - b.z; return sqrtf(dx * dx + dz * dz); }

/* wysokosc, na ktorej lezy bombsite (na mapach z poziomami moga byc jeden nad drugim) */
static float siteY(int s)
{
    const MapDef *m = &mapSet[curMap];
    const unsigned char *r = m->site[s];
    if (!m->lvl) return 0;
    return nodePos((r[1] + r[3]) / 2 * MW + (r[0] + r[2]) / 2 + (m->siteUp[s] ? NC : 0)).y;
}
/* czy punkt lezy na bombsite: 0 = A, 1 = B, -1 = nie */
static int siteAt(V3 p)
{
    int s, x = cellX(p), z = cellZ(p);
    for (s = 0; s < 2; s++) {
        const unsigned char *r = mapSet[curMap].site[s];
        if (x >= r[0] && x <= r[2] && z >= r[1] && z <= r[3] && (!mapSet[curMap].lvl || fabsf(p.y - siteY(s)) < (curMap == 35 ? 2.2f : 1.6f))) return s;   /* Rezydencja: bombe mozna podlozyc tez na pomostach domku zabaw (1,5 m nad gruntem) */
    }
    return -1;
}
static V3 siteCenter(int s)
{
    const unsigned char *r = mapSet[curMap].site[s];
    return v3((r[0] + r[2] + 1) * CELL / 2, siteY(s), (r[1] + r[3] + 1) * CELL / 2);
}
static V3 spawnCenter(int side)
{
    V3 sum = v3(0, 0, 0);
    int c, n = 0;
    if (!mapSet[curMap].lvl) return v3(MW * CELL / 2, 0, side == SIDE_DARK ? (MH - 4) * CELL : 7.0f);
    for (c = 0; c < NC; c++)
        if (cellAt(c % MW, c / MW) == (side == SIDE_DARK ? 'T' : 'J')) { sum = add(sum, nodePos(spawnNode(c))); n++; }
    return n ? mul(sum, 1.0f / n) : sum;
}

static V3 botCover(int i, V3 around, const V3 *back, float maxd);
static void navDistAll(int s, int *d);

static void botNewHold(Bot *b)
{
    const MapDef *m = &mapSet[curMap];
    b->via = -1;                                       /* nowe stanowisko: najkrotsza droga */
    if (b->side == SIDE_LIGHT && b->angler) {          /* trzyma kat: przy oslonie, z widokiem na jedno wejscie */
        int e = rand() % 2;
        V3 entry = b->post > 1 ? cellCenter(m->mid[0], m->mid[1]) : cellCenter(m->entry[b->post][e][0], m->entry[b->post][e][1]);
        V3 back = b->post > 1 ? spawnCenter(SIDE_LIGHT) : siteCenter(b->post);
        b->angle = entry;
        b->hold = botCover((int)(b - bots), entry, &back, 14.0f);
        b->lookT = 0;
        if (flatDist(b->hold, entry) > 0.5f) return;
    }
    if (b->post > 1) {                  /* srodek mapy */
        int k = rand() % 6;
        b->hold = cellCenter(m->midhold[k][0], m->midhold[k][1]);
    } else {                            /* stanowiska zapisane w mapie: wolne (koledzy nie stoja tam ani obok) */
        int k, t, best = rand() % 6;
        float bs = -1e9f;
        for (t = 0; t < 6; t++) {
            V3 h = cellCenter(m->hold[b->post][t][0], m->hold[b->post][t][1]);
            float sc = frand() * 2.0f;
            for (k = 0; k < nbots; k++)
                if (&bots[k] != b && bots[k].alive && bots[k].side == b->side) {
                    float dh = flatDist(bots[k].hold, h);
                    if (dh < 4.0f) sc -= 6.0f - dh;
                }
            if (sc > bs) { bs = sc; best = t; }
        }
        b->hold = cellCenter(m->hold[b->post][best][0], m->hold[b->post][best][1]);
    }
}

/* stanowisko z widokiem na punkt (bombe albo wejscie): przy oslonie, 4-14 m od niego, z dala od stanowisk
 * kolegow; back != NULL: po tej stronie punktu, ktora lezy blizej *back. Takie samo dla obu druzyn */
static V3 botCover(int i, V3 around, const V3 *back, float maxd)
{
    static int reach[NNODEMAX];
    V3 best = around, aim = add(around, v3(0, 1.2f, 0));
    float bestScore = -1e9f;
    int cx = cellX(around), cz = cellZ(around), dx, dz, k;
    {                                                  /* tylko pola, do ktorych bot dojdzie (zamkniete fragmenty mapy, np. mostek, odpadaja) */
        int st = nodeAt(bots[i].pos), j, cnt = 0;
        if (!navFree[st]) for (j = 0; j < 4; j++) if (navFree[st + (j == 0) - (j == 1) + ((j == 2) - (j == 3)) * MW]) { st += (j == 0) - (j == 1) + ((j == 2) - (j == 3)) * MW; break; }
        navDistAll(st, reach);
        for (j = 0; j < NNODE && cnt < 50; j++) if (reach[j] >= 0) cnt++;
        if (cnt < 50) for (j = 0; j < NNODE; j++) reach[j] = 0;       /* nie wiadomo, skad idzie: bez tego warunku */
    }
    for (dz = -7; dz <= 7; dz++)
        for (dx = -7; dx <= 7; dx++) {
            int x = cx + dx, z = cz + dz, cover, n, lay;
            V3 p;
            float d, score;
            if (x < 0 || z < 0 || x >= MW || z >= MH) continue;
            for (lay = 0; lay < 2; lay++) {
            n = z * MW + x + lay * NC;
            if (!navFree[n] || reach[n] < 0) continue;
            p = nodePos(n);
            d = flatDist(p, around);
            if (d < 2.5f || d > maxd) continue;
            if (back && flatDist(p, *back) > flatDist(around, *back) + 1.0f) continue;
            cover = (navLink[n][0] < 0) + (navLink[n][1] < 0) + (navLink[n][2] < 0) + (navLink[n][3] < 0);
            score = (cover > 2 ? 2 : cover) * 2.0f - fabsf(d - 8.0f) * 0.2f - flatDist(bots[i].pos, p) * 0.05f + frand() * 1.5f;
            for (k = 0; k < nbots; k++) {                  /* koledzy: nie to samo miejsce i nie z tego samego kierunku (rozstawienie wokol punktu) */
                float dh, ax, az, bx2, bz2, la, lb;
                if (k == i || !bots[k].alive || bots[k].side != bots[i].side) continue;
                dh = flatDist(bots[k].hold, p);
                if (dh < 6.0f) score -= 2.0f + 5.0f * (1.0f - dh / 6.0f) + (dh < 2.5f ? 8.0f : 0.0f);
                if (flatDist(bots[k].pos, p) < 2.0f) score -= 2.0f;
                ax = p.x - around.x; az = p.z - around.z; bx2 = bots[k].hold.x - around.x; bz2 = bots[k].hold.z - around.z;
                la = sqrtf(ax * ax + az * az); lb = sqrtf(bx2 * bx2 + bz2 * bz2);
                if (lb > 2.0f && lb < maxd + 4.0f && (ax * bx2 + az * bz2) / (la * lb + 1e-3f) > 0.82f) score -= 2.5f;
            }
            /* widocznosc (dopiero tu): kosztowny test promieniem tylko dla kandydatow, ktorzy wygraliby ocene */
            if (score > bestScore && visible(add(p, v3(0, 1.6f, 0)), aim)) { bestScore = score; best = p; }
            }
        }
    return best;
}

/* odleglosci po siatce drogi (w polach) od wezla s do wszystkich (-1: nieosiagalny) */
static void navDistAll(int s, int *d)
{
    static int q[NNODEMAX];
    int head = 0, tail = 0, i, c;
    for (i = 0; i < NNODE; i++) d[i] = -1;
    if (s < 0 || s >= NNODE) return;
    d[s] = 0; q[tail++] = s;
    while (head < tail) {
        c = q[head++];
        for (i = 0; i < 4; i++) {
            int m = navLink[c][i];
            if (m < 0 || d[m] >= 0) continue;
            d[m] = d[c] + 1;
            q[tail++] = m;
        }
    }
}

static int viaCount[3];
static int bombRunner = -1, bombRunnerState = -1;      /* kto idzie po lezaca bombe / rozbraja (bombRunnerFor) */
static int botVariety = 1;                               /* 0: dawne zachowanie (testy porownawcze) */                                  /* licznik (testy): ile razy wybrano droge prosta, bezpieczna, z flanki */

/* inna droga niz najkrotsza: wezel posredni, przez ktory droga jest o 15-80% dluzsza. Tryb 1 (bezpieczniej):
 * jak najdalej od strony wroga; tryb 2 (zaskoczenie): jak najdalej w bok od prostej drogi. Koledzy nie biora
 * tego samego przejscia, wiec druzyna rozchodzi sie po mapie. Losowosc: za kazdym razem troche inaczej. */
static void botPickVia(int i, V3 goal, int mode)
{
    static int dA[NNODEMAX], dB[NNODEMAX];
    Bot *b = &bots[i];
    int s = nodeAt(b->pos), g = nodeAt(goal), n, k, best = -1, direct;
    V3 enemy = spawnCenter(b->side == SIDE_DARK ? SIDE_LIGHT : SIDE_DARK), sp = b->pos;
    float bestScore = -1e9f, sx = goal.x - sp.x, sz = goal.z - sp.z, sl = sqrtf(sx * sx + sz * sz) + 1e-3f;
    b->via = -1; b->viaMode = 0;
    if (mode == 0) { viaCount[0]++; return; }
    navDistAll(s, dA);
    navDistAll(g, dB);
    direct = dA[g];
    if (direct < 18) { viaCount[0]++; return; }          /* blisko: nie ma czego obchodzic */
    for (n = 0; n < NNODE; n++) {
        float score, lat, ex, ez;
        V3 p;
        int tot;
        if (!navFree[n] || dA[n] < 0 || dB[n] < 0) continue;
        tot = dA[n] + dB[n];
        if (tot < direct * 1.15f + 3 || tot > direct * (mode == 2 ? 2.1f : 1.8f) + 6) continue;
        if (dA[n] < direct / 4 || dB[n] < direct / 5) continue;
        if (dB[n] > direct * 0.85f) continue;                /* posredni musi przyblizac do celu (bez spaceru wzdluz ulicy przed jedyna brama) */
        p = nodePos(n);
        ex = p.x - sp.x; ez = p.z - sp.z;
        lat = fabsf(ex * sz - ez * sx) / sl;                 /* odsuniecie w bok od prostej drogi */
        if (mode == 1) score = flatDist(p, enemy) * 0.35f + lat * 0.15f - (tot - direct) * 0.05f;
        else score = lat * 0.6f - (tot - direct) * 0.035f;
        score += frand() * 4.0f;
        for (k = 0; k < nbots; k++)
            if (k != i && bots[k].side == b->side && bots[k].via >= 0) {
                float dv = flatDist(nodePos(bots[k].via), p);
                if (dv < 10.0f) score -= 4.0f + 6.0f * (1.0f - dv / 10.0f);
            }
        if (score > bestScore) { bestScore = score; best = n; }
    }
    if (best < 0) { viaCount[0]++; return; }
    b->via = best; b->viaMode = mode;
    viaCount[mode]++;
}

/* droga przez wezel posredni: zwraca 1, gdy bot jeszcze do niego idzie (wtedy nie idzie dalej do celu) */
static int botGo(int i, V3 goal, float speed, float dt, int urgent, int reroute);
static int botViaStep(int i, float speed, float dt, int urgent)
{
    Bot *b = &bots[i];
    V3 w;
    if (b->via < 0) return 0;
    if (urgent) { b->via = -1; return 0; }              /* koniec czasu albo bomba: najkrotsza droga */
    w = nodePos(b->via);
    if ((flatDist(b->pos, w) < 2.0f && fabsf(b->pos.y - w.y) < 1.5f) || botGo(i, w, speed, dt, 0, 0)) {
        b->via = -1;
        if (b->viaSkip && b->stage == 0) b->stage = 1;     /* inna linia natarcia: dalej prosto do wejscia, nie wraca na wspolna droge */
        b->viaSkip = 0;
        return 0;
    }
    return 1;
}

/* plan na runde: ciemni wybieraja bombsite i droge, jasni dziela sie na A, B i srodek */
static void botPlanRound(void)
{
    int i, nLight = 0, posts[6] = { 0, 1, 0, 1, 2, 0 };
    darkSite = rand() % 2;
    siteNoise[0] = siteNoise[1] = playerFought = 0;
    memset(spotT, 0, sizeof(spotT));
    memset(smokedEntry, 0, sizeof(smokedEntry));
    {                                                  /* taktyka Jasnych na runde: zwykle rozstawienie, mocniej jeden bombsite albo wyjscie do przodu */
        float r = frand();
        if (!botVariety) r = 0;
        lightPlan = r < 0.50f ? LP_SPLIT : r < 0.65f ? LP_STACK_A : r < 0.80f ? LP_STACK_B : LP_PUSH;
        if (lightPlan == LP_STACK_A || lightPlan == LP_STACK_B) {
            int s = lightPlan == LP_STACK_A ? 0 : 1;
            posts[0] = s; posts[1] = s; posts[2] = 1 - s; posts[3] = s; posts[4] = 2; posts[5] = s;
        }
    }
    for (i = 4; i > 0; i--) { int j = rand() % (i + 1), t = posts[i]; posts[i] = posts[j]; posts[j] = t; }
    if (playerSide == SIDE_LIGHT && !playerOut) { posts[0] = 0; posts[1] = 1; posts[2] = rand() % 2; posts[3] = 1 - posts[2]; }
    for (i = 0; i < nbots; i++) bots[i].via = -1;
    bombRunner = bombRunnerState = -1;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        b->stage = 0;
        b->route = rand() % 2;
        b->cloud = b->cloudDo = b->aid = 0;
        b->aidT = b->rotT = 0;
        if (b->side == SIDE_DARK) {
            b->post = darkSite;
            if (i != bombCarrier && rand() % 100 < 18) b->post = 1 - darkSite;       /* ktos czasem idzie osobno */
        } else {
            b->post = posts[nLight % 6];
            b->anchor = nLight < 2;
            b->angler = frand() < 0.65f;
            nLight++;
        }
        b->push = 0;
        botNewHold(b);
        b->goal = b->hold;
        b->lookT = 0;
        b->off = v3(frand() * 0.8f - 0.4f, 0, frand() * 0.8f - 0.4f);
    }
    if (lightPlan == LP_PUSH) {                         /* 1-2 Jasnych wychodzi naprzod: zasadzka przy drodze Ciemnych, potem wraca na swoje */
        int want = 1 + rand() % 2, got = 0, tries;
        for (tries = 0; tries < 30 && got < want; tries++) {
            Bot *b = &bots[rand() % nbots];
            const MapDef *m = &mapSet[curMap];
            V3 way, back;
            int s = rand() % 2, r = rand() % 2;
            if (b->side != SIDE_LIGHT || b->push || !b->alive) continue;
            way = cellCenter(m->way[s][r][0], m->way[s][r][1]);
            back = spawnCenter(SIDE_LIGHT);
            b->push = 1; b->angler = 1; b->angle = way;
            b->hold = botCover((int)(b - bots), way, &back, 12.0f);
            b->goal = b->hold;
            got++;
        }
    }
    for (i = 0; i < nbots; i++) {                       /* droga: czesc idzie dluzej, ale bezpieczniej, czesc z flanki */
        Bot *b = &bots[i];
        float r = frand();
        int mode;
        if (!botVariety) r = 0;
        b->viaSkip = 0;
        if (b->side == SIDE_LIGHT) mode = r < 0.35f ? 0 : r < 0.65f ? 1 : 2;
        else if (i == bombCarrier) mode = r < 0.45f ? 0 : r < 0.80f ? 1 : 2;
        else mode = r < 0.25f ? 0 : r < 0.60f ? 1 : 2;
        if (b->side == SIDE_LIGHT) botPickVia(i, b->hold, mode);
        else {                                         /* Ciemni: obejscie do punktu drogi; gdy ten lezy tuz przy starcie - do wejscia na bombsite (inaczej wszyscy szli jedna sciezka) */
            const MapDef *m = &mapSet[curMap];
            botPickVia(i, cellCenter(m->way[b->post][b->route][0], m->way[b->post][b->route][1]), mode);
            if (b->via < 0 && mode) {                      /* punkt drogi tuz przy starcie (Rezydencja): obejscie liczone do wejscia */
                viaCount[0]--;
                botPickVia(i, cellCenter(m->entry[b->post][b->route][0], m->entry[b->post][b->route][1]), mode);
                b->viaSkip = b->via >= 0;
            }
        }
    }
}

/* ---------------------------------------------------------------- co dzieje sie przy bombsite'ach */
#define SITE_NEAR 22.0f
static int siteNear(V3 p)
{
    float a = flatDist(p, siteCenter(0)), b = flatDist(p, siteCenter(1));
    if (lvlNow()) {                              /* przy dwoch pietrach liczy sie tez wysokosc */
        a += 2.0f * fabsf(p.y - siteCenter(0).y);
        b += 2.0f * fabsf(p.y - siteCenter(1).y);
    }
    if (a > SITE_NEAR && b > SITE_NEAR) return -1;
    return a <= b ? 0 : 1;
}
static void siteSound(V3 at)
{
    int s = siteNear(at);
    if (s >= 0) siteNoise[s] = 4.0f;
}
static void siteSpot(int id)
{
    int s = siteNear(posOf(id));
    if (s >= 0) { spotT[id] = 5.0f; spotSite[id] = s; }
}
static int siteCount(int s)
{
    int id, n = 0;
    for (id = 0; id <= MAX_BOTS; id++)
        if (spotT[id] > 0 && spotSite[id] == s && aliveOf(id)) n++;
    return n;
}
static int siteQuiet(int s) { return !siteCount(s) && siteNoise[s] <= 0; }

/* ktos strzela: przeciwnicy w poblizu to slysza */
static void noise(V3 at, int side)
{
    int i;
    shotAgo = 0;
    siteSound(at);
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        if (!b->alive || b->side == side || flatDist(b->pos, at) > 20) continue;
        b->hunt = 3.0f + frand();
        b->last = at;
    }
}

/* namiar dla kolegow w poblizu (obie druzyny tak samo) */
static void callOut(int i, V3 at)
{
    int k;
    for (k = 0; k < nbots; k++) {
        Bot *b = &bots[k];
        if (k == i || !b->alive || b->side != bots[i].side || b->target >= 0 || flatDist(b->pos, bots[i].pos) > 24) continue;
        if (b->hunt < 3.0f) b->hunt = 3.0f;
        b->last = at;
    }
}

/* czy ten przeciwnik biegnie albo skacze (kucanie i cichy chod nie robia halasu); za sciana slychac slabiej */
static V3 earPrev;
static int playerRunning;
static void listenSteps(int i)
{
    Bot *b = &bots[i];
    int k;
    if (b->target >= 0 || b->hunt > 1.0f) return;
    for (k = 0; k <= nbots; k++) {
        int id = k == nbots ? PLAYER : k;
        if (!aliveOf(id) || sideOf(id) == b->side || !(id == PLAYER ? playerRunning : bots[id].running)) continue;
        {
            float d = flatDist(b->pos, posOf(id));
            if (d > 12.0f || (d > 8.0f && !visible(add(b->pos, v3(0, 1.6f, 0)), add(posOf(id), v3(0, 1.0f, 0))))) continue;
        }
        b->hunt = 2.0f;
        b->last = posOf(id);
        if (b->side == SIDE_LIGHT) siteSound(posOf(id));
        return;
    }
}

static int botGun(const Bot *b) { return b->pri >= 0 ? b->pri : b->sec; }

static float wrapAngle(float a)
{
    while (a > PI) a -= 2 * PI;
    while (a < -PI) a += 2 * PI;
    return a;
}

/* najblizszy widoczny przeciwnik albo -1 */
static int botLook(int i)
{
    Bot *b = &bots[i];
    V3 from = add(b->pos, v3(0, 1.6f, 0));
    float best = 55.0f;
    int k, found = -1;
    for (k = 0; k <= nbots; k++) {
        int id = k == nbots ? PLAYER : k;
        V3 to;
        float d, diff;
        if (id == i || !aliveOf(id) || sideOf(id) == b->side) continue;
        to = bodyAim(id, id == PLAYER ? eye - 0.1f : 1.45f);
        d = len(sub(to, from));
        if (d >= best) continue;
        diff = atan2f(to.x - from.x, -(to.z - from.z)) - b->yaw;
        while (diff > PI) diff -= 2 * PI;
        while (diff < -PI) diff += 2 * PI;
        if (!(b->hunt > 0 || b->target == id || fabsf(diff) < 1.25f || d < 5)) continue;
        if (!canShoot(from, to) || smoked(from, to)) continue;
        best = d; found = id;
    }
    return found;
}

/* czy ktos ze swoich stoi na linii strzalu (ogien do swoich jest wlaczony, wiec bot wstrzymuje ogien) */
static int friendInLine(int i, int target)
{
    V3 a = bots[i].pos, b = posOf(target);
    float dx = b.x - a.x, dz = b.z - a.z, l = sqrtf(dx * dx + dz * dz);
    int k;
    if (l < 0.5f) return 0;
    for (k = 0; k <= nbots; k++) {
        int id = k == nbots ? PLAYER : k;
        float px, pz, t;
        if (id == i || !aliveOf(id) || sideOf(id) != bots[i].side) continue;
        px = posOf(id).x - a.x; pz = posOf(id).z - a.z;
        t = (px * dx + pz * dz) / l;
        if (t > 0.1f && t < l - 0.4f && fabsf(px * dz - pz * dx) / l < 0.40f) return 1;
    }
    return 0;
}

static void botShoot(int i, int target, float dt)
{
    Bot *b = &bots[i];
    int w = botGun(b), kind = WEAP[w].kind;
    V3 from = add(b->pos, v3(0, 1.6f, 0)), to = bodyAim(target, target == PLAYER ? eye - 0.1f : 1.2f), muzzle, aim;
    float dist = len(sub(to, from)), reach, chance, interval;
    b->aimYaw = atan2f(to.x - from.x, -(to.z - from.z));
    b->react += dt;
    if (b->react <= REACT_T[difficulty] || b->cool > 0) return;
    if (fabsf(wrapAngle(b->aimYaw - b->yaw)) > 0.30f) return;             /* najpierw musi sie obrocic */
    if (friendInLine(i, target)) return;
    if (WEAP[w].automatic && kind != K_SNIPER && kind != K_SHOTGUN) {      /* serie po kilka strzalow, jak gracz */
        if (b->burst <= 0) b->burst = BURST_MIN[difficulty] + rand() % BURST_VAR[difficulty];
        b->cool = --b->burst > 0 ? 60.0f / WEAP[w].rpm * 1.1f : PAUSE_T[difficulty] * (0.7f + frand() * 0.6f);
    } else {
        interval = FIRE_T[difficulty];
        if (60.0f / WEAP[w].rpm > interval) interval = 60.0f / WEAP[w].rpm;
        if (kind == K_SNIPER && interval < 1.25f) interval = 1.25f;
        b->cool = interval * (0.7f + frand() * 0.6f);
    }
    if (++b->shots >= (kind == K_SHOTGUN || kind == K_SNIPER ? WEAP[w].mag : WEAP[w].mag * 3 / 4)) { b->shots = 0; b->cool = 2.2f; b->reload = 1; }      /* przeladowanie */
    b->flash = 0.07f;
    reach = kind == K_SNIPER ? 90.0f : kind == K_SHOTGUN ? 18.0f : kind == K_RIFLE || kind == K_MG ? 44.0f : kind == K_SMG ? 34.0f : 32.0f;
    chance = AIM_ACC[difficulty] * clampf(1.3f - dist / (reach * 1.35f), 0.15f, 1.0f);
    if (b->burst > 0 && b->burst < 3) chance *= 0.85f;                    /* odrzut w dalszej czesci serii */
    if (kind == K_SNIPER) chance *= 1.35f;
    if (target == PLAYER && eye < 1.3f) chance *= 0.75f;
    {   /* boty podlegaja tej samej karze za strzelanie w ruchu co gracz */
        float v = len(b->vel), wide = moveCone(w, v, v < 3.0f) * dist;
        if (wide > 0.35f) chance *= 0.35f / wide;                 /* tyle rozrzutu miesci jeszcze sylwetka */
    }
    if (lieness(target) > 0.5f) chance *= 0.85f;                          /* lezacy to mniejszy cel */
    soundAt(b->pos, S_GUN + w - W_GLOCK, 0.75f, GUN_RANGE);
    muzzle = add(b->pos, v3(sinf(b->aimYaw) * 0.95f + cosf(b->aimYaw) * 0.16f, 1.25f, -cosf(b->aimYaw) * 0.95f + sinf(b->aimYaw) * 0.16f));
    aim = to;
    {   /* przedmiot na linii strzalu przyjmuje kule zamiast celu */
        V3 dd = norm(sub(to, from));
        float dl = dist;
        int di = destRay(from, dd, &dl);
        if (di >= 0) {
            destDamage(di, (float)WEAP[w].dmg, add(from, mul(dd, dl)), dd, i);
            addTracer(muzzle, add(from, mul(dd, dl)));
            noise(b->pos, b->side);
            return;
        }
    }
    if (frand() < chance) {
        float roll = frand();
        int group = roll < AIM_HEAD[difficulty] ? HG_HEAD : roll < 0.65f ? HG_CHEST : roll < 0.82f ? HG_STOMACH : HG_LEGS;
        int pellets = WEAP[w].pellets > 1 ? 1 + (int)(frand() * WEAP[w].pellets * clampf(1.0f - dist / 22.0f, 0.1f, 0.8f)) : 1;
        float raw = WEAP[w].dmg * powf(WEAP[w].range, dist / 9.525f) * HG_MULT[group] * pellets;
        hurtActor(target, raw, group, i, w);
    } else {                                    /* pudlo: kula leci dalej i zostawia slad */
        V3 eyes = add(b->pos, v3(0, 1.4f, 0)), d;
        float far0;
        aim = add(aim, v3(frand() - 0.5f, frand() * 0.6f - 0.2f, frand() - 0.5f));
        d = norm(sub(aim, eyes));
        far0 = rayShot(eyes, d, 100);
        if (far0 < 99) {
            aim = add(eyes, mul(d, far0));
            markShot(eyes, d, far0, holeSize(w));
        }
    }
    addTracer(muzzle, aim);
    noise(b->pos, b->side);
}

#define LOOK_AHEAD 7                /* tyle pol drogi bot moze sciac po prostej */

/* czy od a do c da sie przejsc prosto, z zapasem na szerokosc bota */
static int straightWay(V3 a, V3 c)
{
    float dx = c.x - a.x, dz = c.z - a.z, l = sqrtf(dx * dx + dz * dz), t, o, y = a.y;
    if (l < 0.05f) return 1;
    dx /= l; dz /= l;
    for (t = 0.3f; t <= l; t += 0.3f) {
        V3 p = v3(a.x + dx * t, 0, a.z + dz * t);
        if (lvlNow()) {                                  /* bez skakania z krawedzi i przez sciane stopnia */
            float f = terrainSupport(p, RADIUS, y + STEP_UP), f0 = terrainSupport(p, 0.02f, y + STEP_UP);
            if (fabsf(f - y) > STEP_UP || fabsf(f0 - y) > STEP_UP) return 0;       /* srodek stopy nie moze wisiec nad urwiskiem */
            y = p.y = f;
        }
        for (o = -0.45f; o <= 0.45f; o += 0.45f)
            if (!walkable(cellX(v3(p.x - dz * o, 0, p.z + dx * o)), cellZ(v3(p.x - dz * o, 0, p.z + dx * o)))) return 0;
        if (overlaps(p, 1.8f)) return 0;
    }
    return !lvlNow() || fabsf(c.y - y) <= STEP_UP + 0.5f;
}

/* krok w strone punktu goal; zwraca 1, gdy bot juz tam stoi */
static int botWalk(Bot *b, V3 goal, float speed, float dt)
{
    int s = nodeAt(b->pos), g = nodeAt(goal), j;
    float dx, dz, d, step;
    V3 p;
    if (!navFree[g]) {                        /* np. cel stoi na skrzyni: idz na sasiednie pole */
        for (j = 0; j < 4; j++) {
            int ox = g % NC % MW + (j == 0) - (j == 1), oz = g % NC / MW + (j == 2) - (j == 3), o = oz * MW + ox + nodeLayer(g) * NC;
            if (ox >= 0 && oz >= 0 && ox < MW && oz < MH && navFree[o]) { g = o; goal = nodePos(o); break; }
        }
        if (j == 4) return 1;
    }
    if (!navFree[s] && s != g) {              /* stoi na polu poza siatka drogi (zepchniety na mebel, latarnie, rog): najpierw na najblizsze wolne pole */
        int bx = s % NC % MW, bz = s % NC / MW, best = -1, r, ox, oz;
        float bd = 1e9f;
        for (r = 1; r <= 3 && best < 0; r++)
            for (oz = bz - r; oz <= bz + r; oz++)
                for (ox = bx - r; ox <= bx + r; ox++) {
                    int o = oz * MW + ox + nodeLayer(s) * NC;
                    float dd;
                    if (ox < 0 || oz < 0 || ox >= MW || oz >= MH || !navFree[o]) continue;
                    dd = flatDist(nodePos(o), b->pos);
                    if (dd < bd) { bd = dd; best = o; }
                }
        if (best >= 0) {
            p = nodePos(best);
            dx = p.x - b->pos.x; dz = p.z - b->pos.z;
            if (sqrtf(dx * dx + dz * dz) < 0.05f) dx = 0.05f;
            goto stepIt;
        }
    }
    if (s == g) {
        dx = goal.x - b->pos.x; dz = goal.z - b->pos.z;
        d = sqrtf(dx * dx + dz * dz);
        if (d < 0.35f) return 1;
        if (d < 1.3f)                                                   /* na miejscu stoi ktos inny: staje obok, zamiast krazyc wokol niego */
            for (j = 0; j <= nbots; j++) {
                int id = j == nbots ? PLAYER : j;
                if (id != (int)(b - bots) && aliveOf(id) && flatDist(posOf(id), goal) < 0.8f) return 1;
            }
        if (speed > 1.0f + d * 4.0f) speed = 1.0f + d * 4.0f;              /* dochodzi spokojnie */
    } else {
        int path[LOOK_AHEAD], k, n = pathAhead(s, g, path, LOOK_AHEAD), li, up;
        if (!n) return 1;
        if (ladderStep(s, path[0], &li, &up)) {            /* nastepny krok to drabina: podejdz do jej stop (albo krawedzi) i wejdz */
            V3 base = ladderBase(li, up);
            if (flatDist(b->pos, base) < 0.28f && fabsf(b->pos.y - base.y) < 0.7f) { botLadderOn(b, li, up); return 0; }
            p = base;
        } else {
            p = doorSnap(add(nodePos(path[0]), b->off));
            for (k = 1; k < n; k++) {                      /* bez zygzakow po siatce */
                V3 far1 = doorSnap(path[k] == g ? goal : add(nodePos(path[k]), b->off));
                if (!straightWay(b->pos, far1)) break;
                p = far1;
            }
        }
        dx = p.x - b->pos.x; dz = p.z - b->pos.z;
    }
stepIt:
    d = sqrtf(dx * dx + dz * dz);
    if (d < 0.01f) return 0;
    step = speed * dt < d ? speed * dt : d;
    b->aimYaw = atan2f(dx, -dz);
    dx /= d; dz /= d;
    for (j = 0; j <= nbots; j++) {                       /* ktos na drodze: obejdz go z prawej */
        int id = j == nbots ? PLAYER : j;
        float ox, oz, od;
        if (id == (int)(b - bots) || !aliveOf(id)) continue;
        ox = posOf(id).x - b->pos.x; oz = posOf(id).z - b->pos.z; od = sqrtf(ox * ox + oz * oz);
        if (od > 0.01f && od < 1.3f && (ox * dx + oz * dz) / od > 0.5f) {
            float nx2 = dx - dz * 0.9f, nz2 = dz + dx * 0.9f, nl = sqrtf(nx2 * nx2 + nz2 * nz2);
            dx = nx2 / nl; dz = nz2 / nl;
            break;
        }
    }
    b->walkT += dt;                                      /* prawie nie posuwa sie naprzod: odskocz w bok */
    if (b->walkT >= 0.5f) {
        if (b->walkT < 0.8f && flatDist(b->walkFrom, b->pos) < speed * 0.12f) {
            b->dodge = 0.35f;
            b->dodgeDir = rand() & 1 ? 1.0f : -1.0f;
            b->off = v3(0, 0, 0);
        }
        b->walkT = 0;
        b->walkFrom = b->pos;
    }
    if (b->dodge > 0) {
        float sx2 = -dz * b->dodgeDir - dx * 0.3f, sz2 = dx * b->dodgeDir - dz * 0.3f;
        b->dodge -= dt;
        dx = sx2; dz = sz2;
    }
    p = b->pos;
    moveBot(b, dx * step, dz * step);
    if (flatDist(p, b->pos) < step * 0.3f) {              /* zahaczyl o rog: wroc na srodek pola */
        V3 c = nodePos(s);
        dx = c.x - b->pos.x; dz = c.z - b->pos.z; d = sqrtf(dx * dx + dz * dz);
        if (d > 0.05f) moveBot(b, dx / d * step, dz / d * step);
        b->off = v3(0, 0, 0);
    }
    return 0;
}

/* dlugosc drogi w polach (najwyzej max + 1) */
static int pathSteps(int s, int g, int max)
{
    int n = 0, next;
    while (s != g && n <= max) {
        if (!pathNext(s, g, &next)) return max + 1;
        s = next; n++;
    }
    return n;
}

/* chowa sie: najblizsze pole, ktorego nie widac z miejsca zagrozenia */
static void botHide(int i, V3 threat)
{
    Bot *b = &bots[i];
    V3 from = add(threat, v3(0, 1.6f, 0)), best = b->pos;
    float bd = 1e9f;
    int cx = cellX(b->pos), cz = cellZ(b->pos), dx, dz, lay;
    for (dz = -3; dz <= 3; dz++)
        for (dx = -3; dx <= 3; dx++)
            for (lay = 0; lay < 2; lay++) {
                int x = cx + dx, z = cz + dz, n = z * MW + x + lay * NC;
                V3 p;
                float d;
                if (x < 0 || z < 0 || x >= MW || z >= MH || !navFree[n]) continue;
                p = nodePos(n);
                d = flatDist(b->pos, p);
                if (d >= bd || visible(from, add(p, v3(0, 1.5f, 0))) || pathSteps(nodeAt(b->pos), n, 5) > 5) continue;
                best = p; bd = d;
            }
    if (bd > 1e8f) return;
    b->hidePos = best;
    b->hide = 1.2f + frand() * 1.6f;
}

static void faceTo(Bot *b, V3 p, float dt)
{
    (void)dt;
    b->aimYaw = atan2f(p.x - b->pos.x, -(p.z - b->pos.z));
}

/* stojacy bot rozglada sie po wejsciach */
static void botGuard(Bot *b, float dt)
{
    const MapDef *m = &mapSet[curMap];
    b->lookT -= dt;
    if (b->lookT <= 0) {
        int s = b->post > 1 ? rand() % 2 : b->post;
        b->lookT = 2.5f + frand() * 3.0f;
        if (bombState == BOMB_PLANTED || bombState == BOMB_DROPPED) {          /* pilnuje bomby i wejsc obok */
            int site = siteAt(bombPos);
            b->look = site < 0 || rand() % 2 ? bombPos : cellCenter(m->entry[site][rand() % 2][0], m->entry[site][rand() % 2][1]);
        } else if (b->side == SIDE_LIGHT && b->angler && frand() < 0.85f) {
            b->lookT = 4.0f + frand() * 4.0f;
            b->look = b->angle;                            /* trzyma swoj kat */
        } else if (b->side == SIDE_LIGHT) {
            if (b->post > 1) b->look = frand() < 0.7f ? cellCenter(m->mid[0], m->mid[1]) : cellCenter(m->entry[s][1][0], m->entry[s][1][1]);
            else b->look = cellCenter(m->entry[s][rand() % 2][0], m->entry[s][rand() % 2][1]);
        } else {
            int r = rand() % 3;
            b->look = r == 2 ? spawnCenter(SIDE_LIGHT) : cellCenter(m->entry[s][r][0], m->entry[s][r][1]);
        }
    }
    /* trzymajacy kat nie odwraca sie na halas zza sciany */
    if (b->hunt > 0 && (!(b->side == SIDE_LIGHT && b->angler) || visible(add(b->pos, v3(0, 1.6f, 0)), add(b->last, v3(0, 1.2f, 0)))))
        faceTo(b, b->last, dt);
    else faceTo(b, b->look, dt);
}

/* kto z zywych jest najblizej punktu (dla bomby lezacej i rozbrajania) */
/* odleglosc z poprawka na pietro: na mapach z bombsite'ami jeden nad drugim (Nuke) bot pod bomba nie jest przy niej */
static float distH(V3 a, V3 b) { return flatDist(a, b) + (lvlNow() ? 2.5f * fabsf(a.y - b.y) : 0.0f); }

static int nearestBot(int side, V3 p, int preferKit)
{
    int i, best = -1;
    float bd = 1e9f;
    for (i = 0; i < nbots; i++) {
        float d;
        if (!bots[i].alive || bots[i].side != side) continue;
        d = distH(bots[i].pos, p) + (preferKit && !bots[i].kit ? 14.0f : 0.0f) + (stunned(i) ? 12.0f : 0.0f);
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}

/* ---------------------------------------------------------------- dym na drodze */
enum { SM_PUSH = 1, SM_WAIT, SM_AROUND };
#define SM_RISK 33                       /* tyle procent szans, ze bot wejdzie w dym */

static int cloudAt(V3 p, float margin)
{
    int k;
    for (k = 0; k < MAX_CLOUDS; k++)
        if (clouds[k].t > 0 && cloudRadius(&clouds[k]) > 0.8f && flatDist(p, clouds[k].p) < cloudRadius(&clouds[k]) + margin) return k;
    return -1;
}
/* chmura na najblizszych krokach drogi do celu albo -1; kto juz jest w dymie, idzie dalej */
static int smokeAhead(const Bot *b, V3 goal)
{
    int s = nodeAt(b->pos), g = nodeAt(goal), next, n, k;
    if (cloudAt(b->pos, -0.2f) >= 0) return -1;
    for (n = 0; n < 3 && s != g; n++) {
        if (!pathNext(s, g, &next)) break;
        s = next;
        k = cloudAt(nodePos(s), 0.3f);
        if (k >= 0) return k;
    }
    return -1;
}
/* idzie do celu; przed dymem raz na chmure decyduje: ryzykuje, czeka albo (reroute) szuka innego wejscia.
 * urgent: czas goni, przechodzi. Zwraca 1, gdy bot stoi juz u celu. */
static int botGo(int i, V3 goal, float speed, float dt, int urgent, int reroute)
{
    Bot *b = &bots[i];
    int k = urgent ? -1 : smokeAhead(b, goal);
    if (k >= 0) {
        if (b->cloud != clouds[k].id) {
            b->cloud = clouds[k].id;
            b->cloudDo = rand() % 100 < SM_RISK ? SM_PUSH : reroute && rand() % 2 ? SM_AROUND : SM_WAIT;
            if (b->cloudDo == SM_AROUND) {
                if (b->stage < 2) { b->route = 1 - b->route; b->stage = 0; }        /* druga droga na ten sam bombsite */
                else botNewHold(b);
                return 0;
            }
        }
        if (b->cloudDo != SM_PUSH) {                  /* czeka przed dymem, celujac w niego */
            faceTo(b, clouds[k].p, dt);
            return 0;
        }
    }
    return botWalk(b, goal, speed, dt);
}

/* najdluzszy lot, przy ktorym luk (grawitacja 14) miesci sie pod sufitem */
static float underCeiling(float fromY, float dy, float T)
{
    float room = lobCeilY() - 0.2f - fromY, vmax, disc, most;
    if (room > 100.0f) return T;
    vmax = room > 0 ? sqrtf(28.0f * room) : 0;
    disc = vmax * vmax - 28.0f * dy;
    if (disc < 0) return T;
    most = (vmax + sqrtf(disc)) / 14.0f;
    return most > 0.08f && most < T ? most : T;
}

/* ---------------------------------------------------------------- dym obroncow na wejscie */
/* najdalsze widoczne pole na drodze do wejscia, nie dalej niz 7 m od niego */
static int smokeSpot(const Bot *b, V3 entry, V3 *out)
{
    int s = nodeAt(b->pos), g = nodeAt(entry), next, n, found = 0;
    V3 eyes = add(b->pos, v3(0, 1.6f, 0));
    for (n = 0; n < 14 && s != g; n++) {
        V3 p;
        float d;
        if (!pathNext(s, g, &next)) break;
        s = next;
        p = nodePos(s);
        d = flatDist(b->pos, p);
        if (d < 4.5f || d > 20.0f || flatDist(p, entry) > 7.0f || !visible(eyes, add(p, v3(0, 1.0f, 0)))) continue;
        *out = p; found = 1;
    }
    return found;
}
/* obronca slyszy albo widzi przeciwnika przy swoim bombsite: zaslania wejscie od tej strony */
static void botSmoke(int i, int target)
{
    Bot *b = &bots[i];
    const MapDef *m = &mapSet[curMap];
    int s = b->post, e, k, n, id;
    V3 threat, from, to, d, fwd;
    float T;
    if (!b->smoke || b->side != SIDE_LIGHT || s > 1 || phase != PH_LIVE || bombState != BOMB_CARRIED || siteQuiet(s) ||
        hands[i].wind > 0 || hands[i].pick > 0 || (target >= 0 && flatDist(b->pos, posOf(target)) < 9.0f)) return;
    threat = b->last;
    for (id = 0; id <= MAX_BOTS; id++)
        if (spotT[id] > 0 && spotSite[id] == s && aliveOf(id)) { threat = posOf(id); break; }
    e = flatDist(threat, cellCenter(m->entry[s][0][0], m->entry[s][0][1])) <
        flatDist(threat, cellCenter(m->entry[s][1][0], m->entry[s][1][1])) ? 0 : 1;
    for (n = 0; n < 2; n++, e = 1 - e) {
        if (smokedEntry[s][e] > 0 || !smokeSpot(b, cellCenter(m->entry[s][e][0], m->entry[s][e][1]), &to)) continue;
        for (k = 0; k < MAX_NADES; k++)
            if (!flying[k].live) break;
        if (k == MAX_NADES) return;
        fwd = norm(v3(to.x - b->pos.x, 0, to.z - b->pos.z));
        from = add(add(b->pos, v3(0, 1.55f, 0)), mul(fwd, 0.35f));
        to.y += 0.1f;
        d = sub(to, from);
        T = underCeiling(from.y, d.y, clampf(flatDist(from, to) / 13.0f, 0.35f, 1.4f));
        flying[k].live = 1; flying[k].type = 2;
        flying[k].p = from;
        flying[k].v = v3(d.x / T, d.y / T + 7.0f * T, d.z / T);       /* grawitacja granatu: 14 */
        flying[k].fuse = T + 0.1f;
        flying[k].spin = 0;
        b->smoke = 0;
        b->aimYaw = atan2f(fwd.x, -fwd.z);
        if (b->cool < 0.8f) b->cool = 0.8f;
        smokedEntry[s][e] = SMOKE_TIME + 3.0f;
        soundAt(b->pos, S_SLASH, 0.7f, VOICE_RANGE);
        return;
    }
}

static int coverSmokes[2];                              /* licznik (testy): dym pod podkladanie, dym na snajpera */
/* rzut dymnego w punkt (luk pod sufitem); 1, gdy rzucil */
static int botThrowSmokeAt(int i, V3 to)
{
    Bot *b = &bots[i];
    V3 from, d, fwd;
    float T;
    int k;
    for (k = 0; k < MAX_NADES; k++)
        if (!flying[k].live) break;
    if (k == MAX_NADES) return 0;
    fwd = norm(v3(to.x - b->pos.x, 0, to.z - b->pos.z));
    from = add(add(b->pos, v3(0, 1.55f, 0)), mul(fwd, 0.35f));
    to.y += 0.1f;
    d = sub(to, from);
    T = underCeiling(from.y, d.y, clampf(flatDist(from, to) / 13.0f, 0.35f, 1.4f));
    flying[k].live = 1; flying[k].type = 2;
    flying[k].p = from;
    flying[k].v = v3(d.x / T, d.y / T + 7.0f * T, d.z / T);
    flying[k].fuse = T + 0.1f;
    flying[k].spin = 0;
    b->smoke = 0;
    b->aimYaw = atan2f(fwd.x, -fwd.z);
    if (b->cool < 0.8f) b->cool = 0.8f;
    soundAt(b->pos, S_SLASH, 0.7f, VOICE_RANGE);
    return 1;
}
/* czy przeciwnik (bot albo gracz) trzyma karabin snajperski */
static int holdsSniper(int id)
{
    if (id == PLAYER) return WEAP[weapon].kind == K_SNIPER;
    return bots[id].pri >= 0 && WEAP[bots[id].pri].kind == K_SNIPER;
}
/* wspolpraca dymem: (1) Ciemni pod ostrzalem przy podkladaniu - dym na miejsce podkladania (nosiciel sam albo kolega obok niego),
 * nosiciel podklada w chmurze; (2) kazdy pod ogniem snajpera z daleka - dym w pol drogi, odcina mu widok */
/* 25% szansy: kazdy bot losuje raz na runde dla kazdego z dwoch przypadkow, czy w ogole uzyje dymu taktycznie */
static int coverRollRound[16][2], coverRollOk[16][2];
static int coverAllowed(int i, int k)
{
    int key = roundNo * 4 + 1 + (int)(phase == PH_LIVE);
    if (i < 0 || i >= 16) return 0;
    if (coverRollRound[i][k] != key) { coverRollRound[i][k] = key; coverRollOk[i][k] = rand() % 100 < 25; }
    return coverRollOk[i][k];
}
static void botCoverSmoke(int i, int target, int hit)
{
    Bot *b = &bots[i];
    V3 threat, spot;
    int have = target >= 0 || hit, c;
    if (!b->smoke || phase != PH_LIVE || hands[i].wind > 0 || hands[i].pick > 0 || !have) return;
    threat = target >= 0 ? posOf(target) : b->last;
    if (b->side == SIDE_DARK && bombState == BOMB_CARRIED && (c = bombCarrier) >= 0 && aliveOf(c)) {
        V3 cp = posOf(c);
        int carrierFire = c == i ? have : (c != PLAYER && (bots[c].target >= 0 || bots[c].hide > 0));
        if (carrierFire && siteNear(cp) >= 0 && flatDist(cp, siteCenter(siteNear(cp))) < 9.0f && flatDist(b->pos, cp) < 12.0f && coverAllowed(i, 0)) {
            V3 dir = norm(v3(threat.x - cp.x, 0, threat.z - cp.z));
            spot = add(cp, mul(dir, 1.2f));
            if (cloudAt(spot, 1.5f) < 0 && botThrowSmokeAt(i, spot)) { coverSmokes[0]++; return; }
        }
    }
    if (target >= 0 && holdsSniper(target) && flatDist(b->pos, threat) > 18.0f && coverAllowed(i, 1)) {
        V3 dir = sub(threat, b->pos);
        float dd = flatDist(b->pos, threat), go = dd * 0.4f < 16.0f ? dd * 0.4f : 16.0f;
        dir = norm(v3(dir.x, 0, dir.z));
        spot = add(b->pos, mul(dir, go));
        spot.y = b->pos.y;
        if (cloudAt(spot, 2.0f) < 0 && botThrowSmokeAt(i, spot)) coverSmokes[1]++;
    }
}

/* ---------------------------------------------------------------- rotacja obroncow */
/* na moim bombsite cisza i nikogo, a na drugim walka i przeciwnicy na radarze: przenosze sie tam */
static void botRotate(int i, float dt)
{
    Bot *b = &bots[i];
    int o, to = -1, last;
    if (b->rotT < 0) { b->rotT += dt; return; }            /* dopiero co zmienil bombsite: nie zawraca od razu */
    if (b->side != SIDE_LIGHT || bombState == BOMB_PLANTED || (b->post < 2 && !siteQuiet(b->post))) { b->rotT = 0; return; }
    for (o = 0; o < 2; o++) {
        int n = siteCount(o);
        if (o == b->post || !n || (siteNoise[o] <= 0 && n < 2)) continue;     /* jeden cichy zwiadowca to za malo */
        if (to < 0 || n > siteCount(to)) to = o;
    }
    if (to < 0) { b->rotT = 0; return; }
    last = b->anchor && b->post < 2;                   /* pilnujacy bombsite rusza ostatni i tylko na wiekszy atak */
    b->rotT += dt;
    if (b->rotT < (last ? 2.5f : 0.6f) || (last && siteCount(to) < 2)) return;
    b->post = to;
    b->rotT = -6.0f;
    b->hunt = 0;
    botNewHold(b);
}

/* ---------------------------------------------------------------- "widze bombe" */
/* czy Jasny bot i widzi teraz nosiciela bomby albo lezaca bombe */
static int botSeesBomb(int i)
{
    Bot *b = &bots[i];
    V3 from = add(b->pos, v3(0, 1.6f, 0)), to;
    float d, diff;
    if (bombState == BOMB_CARRIED) {
        if (bombCarrier < 0 || !aliveOf(bombCarrier)) return 0;
        to = bodyAim(bombCarrier, bombCarrier == PLAYER ? eye - 0.1f : 1.45f);
    } else if (bombState == BOMB_DROPPED) to = add(bombPos, v3(0, 0.4f, 0));
    else return 0;
    d = len(sub(to, from));
    if (d > 45.0f) return 0;
    diff = wrapAngle(atan2f(to.x - from.x, -(to.z - from.z)) - b->yaw);
    if (!(fabsf(diff) < 1.25f || d < 5.0f)) return 0;
    return canShoot(from, to) && !smoked(from, to);
}

/* na ktorym bombsite jest bomba: -1, gdy nie na zadnym. Tak, gdy lezy tuz przy nim albo jest na prostej drodze do niego
 * i ma do niego mniej niz polowe drogi, jaka ma od spawnu Ciemnych. */
static int bombSiteAt(V3 p)
{
    int s, best = -1;
    float bd = 1e9f;
    V3 sp = spawnCenter(SIDE_DARK);
    for (s = 0; s < 2; s++) {
        V3 c = siteCenter(s);
        float d = flatDist(p, c), full = flatDist(sp, c);
        int near_ = siteAt(p) == s || d < 8.0f, onWay = d < 0.5f * full && straightWay(p, c);
        if ((near_ || onWay) && d < bd) { bd = d; best = s; }
    }
    return best;
}

/* Jasny (bot albo gracz) widzi bombe dluzej niz chwile: woła (limit czasu jest wspolny dla druzyny) i podaje bombsite, jesli
 * wiadomo, ktory. Koledzy ida na ten bombsite (gdy nie wiadomo ktory: na najblizszy bombie, bez pilnujacych drugiego).
 * Kto walczy albo pomaga koledze, zmieni miejsce dopiero po walce (zob. botObjective), zeby nie dac sie zabic w plecy. */
static void bombSighted(int who)
{
    int k, s, named;
    V3 at = bombState == BOMB_CARRIED ? posOf(bombCarrier) : bombPos;
    s = bombSiteAt(at);
    named = s >= 0;
    if (!bombCall(who, !named ? SEE_ANY : s == 0 ? SEE_A : SEE_B)) return;
    if (!named) s = flatDist(at, siteCenter(0)) <= flatDist(at, siteCenter(1)) ? 0 : 1;
    for (k = 0; k < nbots; k++) {
        Bot *o = &bots[k];
        if (!o->alive || o->side != SIDE_LIGHT || (o->anchor && !named) || o->post == s) continue;
        o->rotTo = s + 1; o->rotWait = 0;
    }
}

static int bombWatchOpen(void)
{
    return phase == PH_LIVE && (bombState == BOMB_CARRIED || bombState == BOMB_DROPPED) && bombCallCd <= 0 &&
           !(bombState == BOMB_DROPPED && bombCalledDrop);
}

static void botBombWatch(int i, float dt)
{
    Bot *b = &bots[i];
    if (b->side != SIDE_LIGHT || !bombWatchOpen() || !botSeesBomb(i)) { b->seeBomb = 0; return; }
    b->seeBomb += dt;
    if (b->seeBomb < 0.35f) return;                          /* chwila na rozpoznanie */
    b->seeBomb = 0;
    bombSighted(i);
}

/* to samo dla grajacego Jasnego: kiedy bomba jest w jego polu widzenia, okrzyk idzie sam, jego glosem */
static void playerBombWatch(float dt)
{
    static float seen;
    V3 from, to;
    float d, diff;
    if (playerSide != SIDE_LIGHT || pdead || playerOut || whiteT > 0 || !bombWatchOpen()) { seen = 0; return; }
    if (bombState == BOMB_CARRIED) {
        if (bombCarrier < 0 || !aliveOf(bombCarrier)) { seen = 0; return; }
        to = bodyAim(bombCarrier, bombCarrier == PLAYER ? eye - 0.1f : 1.45f);
    } else to = add(bombPos, v3(0, 0.4f, 0));
    from = add(ppos, v3(0, eye, 0));
    d = len(sub(to, from));
    diff = wrapAngle(atan2f(to.x - from.x, -(to.z - from.z)) - yaw);
    if (d > 45.0f || fabsf(diff) > 0.75f || !canShoot(from, to) || smoked(from, to)) { seen = 0; return; }
    seen += dt;
    if (seen < 0.35f) return;
    seen = 0;
    bombSighted(PLAYER);
}

/* ---------------------------------------------------------------- pomoc koledze */
/* Bezczynny bot blisko strzelajacego kolegi czasem idzie mu pomoc, czasem chowa sie za oslone.
 * Nie dotyczy pilnujacych bomby ani niosacego ja. Zwraca 1, gdy bot jest tym zajety. */
static int botAid(int i, float dt)
{
    Bot *b = &bots[i];
    int k, mate = -1;
    float bd = 16.0f;
    if (b->aidT > 0) b->aidT -= dt;
    if (i == bombCarrier || stunned(i) || (b->side == SIDE_DARK && (bombState == BOMB_PLANTED || bombState == BOMB_DROPPED)) ||
        (b->side == SIDE_LIGHT && bombState == BOMB_PLANTED)) { b->aid = 0; return 0; }
    for (k = 0; k <= MAX_BOTS; k++) {
        float d;
        if (k == i || (k != PLAYER && k >= nbots) || !aliveOf(k) || sideOf(k) != b->side) continue;
        if (k == PLAYER ? playerFought <= 0 : bots[k].target < 0 || !aliveOf(bots[k].target)) continue;
        d = flatDist(b->pos, posOf(k));
        if (d < bd) { bd = d; mate = k; }
    }
    if (b->aid && b->aidT <= 0) {                      /* decyzja trzyma sie, poki kolega walczy (bez przeskakiwania) */
        if (mate < 0) b->aid = 0;
        else {
            b->aidT = 2.5f + frand() * 1.5f;
            if (b->aid == 2) { botHide(i, mate == PLAYER ? posOf(mate) : posOf(bots[mate].target)); if (b->hide > 0) b->hide = b->aidT; }
        }
    }
    if (!b->aid) {
        V3 enemy;
        if (mate < 0 || pathSteps(nodeAt(b->pos), nodeAt(posOf(mate)), 10) > 10) return 0;
        enemy = mate == PLAYER ? posOf(mate) : posOf(bots[mate].target);
        b->aidPos = enemy;
        b->aidT = 2.5f + frand() * 1.5f;
        b->aid = rand() % 100 < (b->hp < 40.0f ? 30 : 68) ? 1 : 2;
        if (b->aid == 2) { botHide(i, enemy); if (b->hide > 0) b->hide = b->aidT; }
        else { b->last = enemy; if (b->hunt < b->aidT) b->hunt = b->aidT; }
    }
    if (b->aid != 1) return 0;                        /* chowanie robi zwykla obsluga oslony */
    if (mate >= 0 && mate != PLAYER) b->aidPos = posOf(bots[mate].target);
    botGo(i, b->aidPos, 4.4f, dt, 0, 0);
    return 1;
}

/* kto idzie po lezaca bombe (Ciemni) albo ja rozbraja (Jasni): wybor trwa, dopoki ten bot zyje - wczesniej "najblizszy" zmienial sie
 * co chwile i boty tanczyly w miejscu, a reszta pchala sie w to samo miejsce. Odleglosc po drodze, nie w linii prostej.
 * Bomba lezaca tam, gdzie boty nie dojda (np. mostek domku zabaw), przesuwa sie na najblizsze osiagalne pole. */
static int bombRunnerFor(int side)
{
    static int d[NNODEMAX];
    int k, best = -1, bn;
    float bs = 1e9f;
    if (bombRunnerState == bombState && bombRunner >= 0 && bombRunner < nbots && bots[bombRunner].alive && bots[bombRunner].side == side)
        return bombRunner;
    bombRunnerState = bombState;
    bn = nodeAt(bombPos);
    navDistAll(bn, d);
    if (bombState == BOMB_DROPPED) {
        int any = 0;
        for (k = 0; k < nbots; k++) if (bots[k].alive && bots[k].side == side && d[nodeAt(bots[k].pos)] >= 0) any = 1;
        for (k = 0; k < nbots && (!any || !navFree[bn]); k++) {        /* nieosiagalna: przesun na najblizsze pole, do ktorego dojdzie zywy Ciemny */
            static int e[NNODEMAX];
            int r, x0 = cellX(bombPos), z0 = cellZ(bombPos), ox, oz, got = -1;
            float gd = 1e9f;
            if (!bots[k].alive || bots[k].side != side) continue;
            navDistAll(nodeAt(bots[k].pos), e);
            for (r = 1; r < 30 && got < 0; r++)
                for (oz = z0 - r; oz <= z0 + r; oz++)
                    for (ox = x0 - r; ox <= x0 + r; ox++) {
                        int l, n;
                        if (ox < 0 || oz < 0 || ox >= MW || oz >= MH) continue;
                        for (l = 0; l < (lvlNow() ? 2 : 1); l++) {
                            float dd;
                            n = oz * MW + ox + l * NC;
                            if (!navFree[n] || e[n] < 0) continue;
                            dd = flatDist(nodePos(n), bombPos) + 2.5f * fabsf(nodePos(n).y - bombPos.y);
                            if (dd < gd) { gd = dd; got = n; }
                        }
                    }
            if (got >= 0) { bombPos = nodePos(got); bn = got; navDistAll(bn, d); }
            break;
        }
    }
    for (k = 0; k < nbots; k++) {
        float s;
        int n;
        if (!bots[k].alive || bots[k].side != side || stunned(k)) continue;
        n = d[nodeAt(bots[k].pos)];
        s = n < 0 ? 1000.0f + flatDist(bots[k].pos, bombPos) : (float)n;
        if (side == SIDE_LIGHT && bots[k].kit) s *= 0.75f;
        if (s < bs) { bs = s; best = k; }
    }
    bombRunner = best;
    return best;
}

/* stanowisko przy lezacej / podlozonej bombie: kazdy pilnuje czego innego (bomby z bliska, jednego albo drugiego wejscia na
 * bombsite, bomby z daleka), zamiast wszyscy pchac sie w to samo miejsce przy bombie */
static V3 botBombHold(int i, float nearD)
{
    const MapDef *m = &mapSet[curMap];
    int k, r = 0, site = siteAt(bombPos);
    for (k = 0; k < i; k++) if (bots[k].alive && bots[k].side == bots[i].side) r++;
    r = (r + (int)(bombPos.x * 3.0f)) % 4;
    if (site >= 0 && (r == 1 || r == 2)) {
        V3 entry = cellCenter(m->entry[site][r - 1][0], m->entry[site][r - 1][1]), h = botCover(i, entry, &bombPos, 12.0f);
        if (flatDist(h, entry) > 0.5f) return h;
    }
    return botCover(i, bombPos, NULL, r == 3 ? nearD + 6.0f : nearD);
}

static void botObjective(int i, float dt)
{
    Bot *b = &bots[i];
    const MapDef *m = &mapSet[curMap];
    float speed = 4.4f;
    if (b->side == SIDE_DARK) {
        if (bombState == BOMB_DROPPED && nearestBot(SIDE_DARK, bombPos, 0) != PLAYER && bombRunnerFor(SIDE_DARK) == i) { botGo(i, bombPos, speed, dt, phaseT < 30.0f, 0); return; }
        if (bombState == BOMB_PLANTED) {
            if (bombT < 9.0f && !(defuser >= 0 && bombT > 4.5f) && flatDist(b->pos, bombPos) < 28.0f) { botWalk(b, spawnCenter(SIDE_DARK), 5.0f, dt); return; }
            if (b->stage != 3) { b->stage = 3; b->post = bombSite; b->hold = botBombHold(i, 14.0f); b->lookT = 0; }
            if (botWalk(b, b->hold, speed, dt)) botGuard(b, dt);
            return;
        }
        if (bombState == BOMB_DROPPED) {                  /* reszta nie stoi w miejscu: oslania lezaca bombe */
            if (b->stage != 4) { b->stage = 4; b->hold = botBombHold(i, 12.0f); b->lookT = 0; }
            if (botWalk(b, b->hold, speed, dt)) botGuard(b, dt);
            return;
        }
        if (bombState != BOMB_CARRIED) { botGuard(b, dt); return; }
        if (b->stage == 4 && siteNear(b->pos) >= 0) {       /* reszta, ktora oslaniala lezaca bombe przy bombsite: zostaje i pilnuje go */
            b->post = siteNear(b->pos); b->stage = 2; botNewHold(b);
        }
        if (b->stage == 4) {                              /* bomba podniesiona: wracaja do natarcia */
            b->stage = flatDist(b->pos, cellCenter(m->way[b->post][b->route][0], m->way[b->post][b->route][1])) <
                       flatDist(b->pos, cellCenter(m->entry[b->post][b->route][0], m->entry[b->post][b->route][1])) ? 0 : 1;
            botNewHold(b);
        }
        /* wszyscy za nosicielem, gdy to gracz podejdzie pod bombsite albo konczy sie czas */
        if (i != bombCarrier && (phaseT < 45.0f || bombCarrier == PLAYER)) {
            int s = bombCarrier == PLAYER ? -1 : bots[bombCarrier].post, k;
            if (bombCarrier == PLAYER)
                for (k = 0; k < 2; k++) if (flatDist(ppos, siteCenter(k)) < 18.0f) s = k;
            if (s >= 0 && b->post != s) { b->post = s; b->stage = 0; botNewHold(b); }
        }
        {
            int hurry = i == bombCarrier ? phaseT < 30.0f : phaseT < 20.0f;
            if (b->stage == 0 && botViaStep(i, speed, dt, hurry)) {}
            else if (b->stage == 0) {
                V3 way = cellCenter(m->way[b->post][b->route][0], m->way[b->post][b->route][1]);
                if (botGo(i, way, speed, dt, hurry, 1) || (flatDist(b->pos, way) < 2.0f && fabsf(b->pos.y - way.y) < 1.5f)) b->stage = 1;
            } else if (b->stage == 1) {
                V3 in = cellCenter(m->entry[b->post][b->route][0], m->entry[b->post][b->route][1]);
                if (botGo(i, in, speed, dt, hurry, 1) || (flatDist(b->pos, in) < 2.0f && fabsf(b->pos.y - in.y) < 1.5f)) b->stage = 2;
            } else if (botGo(i, b->hold, speed, dt, hurry, 1)) {
                if (i == bombCarrier) {
                    if (siteAt(b->pos) >= 0) { plantT = 0.001f; codeShown = 0; noise(b->pos, SIDE_DARK); }
                    else botNewHold(b);
                } else botGuard(b, dt);
            }
        }
        return;
    }
    /* jasni */
    if (bombState == BOMB_PLANTED) {
        float need = b->kit ? DEFUSE_KIT : DEFUSE_TIME, d = distH(b->pos, bombPos);
        int mine = defuser < 0 && ((nearestBot(SIDE_LIGHT, bombPos, 1) != PLAYER && bombRunnerFor(SIDE_LIGHT) == i) || d < 4.0f);   /* jeden wyznaczony (albo kto jest przy bombie) rozbraja */
        if (bombT < 4.5f && !(mine && bombT > need)) { if (d < 28.0f) botWalk(b, spawnCenter(SIDE_LIGHT), 5.0f, dt); return; }
        if (mine) {
            if (d < 1.5f || botGo(i, bombPos, 5.2f, dt, bombT < need + 12.0f, 0)) {
                if (flatDist(b->pos, bombPos) < 1.8f && fabsf(b->pos.y - bombPos.y) < 1.3f) { defuser = i; defuseT = 0; codeShown = 0; noise(b->pos, SIDE_LIGHT); soundAt(b->pos, S_DEFUSE, 1.0f, VOICE_RANGE); }
            }
            return;
        }
        if (b->stage != 3) { b->stage = 3; b->post = bombSite; b->hold = botBombHold(i, 11.0f); b->lookT = 0; }
        if (botGo(i, b->hold, 5.2f, dt, 0, 0)) botGuard(b, dt);         /* reszta biegnie z nim i oslania */
        return;
    }
    if (b->rotTo) {                                     /* kolega zawolal "widze bombe": idzie w tamta strone (tu jest wolny, nie walczy) */
        int s = b->rotTo - 1;
        b->rotTo = 0;
        if (b->post != s) { b->post = s; b->rotT = -6.0f; b->hunt = 0; botNewHold(b); }
    }
    if (b->detour) {                                    /* czesc Jasnych rusza inna droga: najpierw do punktu 'W' (np. Rezydencja: na zachod od garazu) */
        int nd, k;
        const Deco *dk = mapDeco(&mapSet[curMap], &nd);
        for (k = 0; dk && k < nd; k++) if (dk[k].k == 'W') break;
        if (!dk || k >= nd) b->detour = 0;
        else {
            V3 w = cellCenter((int)(dk[k].x / CELL), (int)(dk[k].z / CELL));
            if (botGo(i, w, speed, dt, 0, 1) || flatDist(b->pos, w) < 1.5f) b->detour = 0;
            return;
        }
    }
    botRotate(i, dt);
    if (botViaStep(i, speed, dt, 0)) return;
    if (botGo(i, b->hold, speed, dt, 0, 0)) {
        botGuard(b, dt);
        if (b->moveT <= 0) b->moveT = 8.0f + frand() * 9.0f;
        else if ((b->moveT -= dt) <= 0) {                                       /* co jakis czas zmienia miejsce */
            if (b->push) { b->push = 0; b->angler = frand() < 0.65f; b->moveT = 0; }   /* po zasadzce wraca na swoj bombsite */
            botNewHold(b); b->moveT = 0;
        }
    }
}

#define WIND_T 0.35f                /* tyle trwa zamach: widac, co sie szykuje */

/* rzut bota w upatrzony punkt: luk jak z reki, blad zalezy od poziomu trudnosci */
static void botToss(int i)
{
    Bot *b = &bots[i];
    Hands *h = &hands[i];
    V3 from = add(b->pos, v3(0, 1.55f, 0)), to = h->aim, d;
    float flat, T, err;
    int kind = h->held;
    if (kind < 0) return;
    flat = flatDist(from, to);
    T = flat / (throwSpeed(kind) * THROW_FAR);
    if (b->target >= 0 && aliveOf(b->target)) {          /* z poprawka na ruch celu w czasie zamachu */
        V3 now = bodyAim(b->target, b->target == PLAYER ? eye - 0.4f : 1.2f), vel = mul(sub(now, h->aim), 1.0f / WIND_T);
        vel.y = 0;
        if (len(vel) > 6.0f) vel = v3(0, 0, 0);
        to = add(now, mul(vel, T * AIM_ACC[difficulty]));
    }
    flat = flatDist(from, to);
    err = (1.0f - AIM_ACC[difficulty]) * 0.14f * flat;
    to.x += (frand() - 0.5f) * 2 * err; to.z += (frand() - 0.5f) * 2 * err;
    to.y += (frand() - 0.5f) * err;
    d = sub(to, from);
    T = flatDist(from, to) / (throwSpeed(kind) * THROW_FAR);
    if (T < 0.08f) T = 0.08f;
    T = underCeiling(from.y, d.y, T);
    launch(kind, i, add(from, mul(norm(v3(d.x, 0, d.z)), 0.35f)), v3(d.x / T, d.y / T + 7.0f * T, d.z / T));
    h->held = -1;
    h->cool = 1.0f;
    soundAt(b->pos, S_SLASH, 0.7f, VOICE_RANGE);
}

/* przedmioty u bota; zwraca 1, gdy jest tym zajety (nie strzela i nie idzie dalej wlasnym planem) */
static int botItems(int i, int target, float dt)
{
    Bot *b = &bots[i];
    Hands *h = &hands[i];
    int k;
    if (h->cool > 0) h->cool -= dt;
    h->seen = target >= 0 ? h->seen + dt : 0;
    if (h->pick > 0) { h->pick -= dt; return 1; }
    if (h->wind > 0) {
        faceTo(b, h->aim, dt);
        h->wind -= dt;
        if (h->wind <= 0) botToss(i);
        return 1;
    }
    if (h->held >= 0) {
        if (target >= 0 && phase == PH_LIVE && h->cool <= 0 && h->seen > 0.05f) {
            float d = flatDist(b->pos, posOf(target));
            if (d > 2.0f && d < 20.0f && !friendInLine(i, target)) {
                if (frand() < 0.85f) { h->wind = WIND_T; h->aim = bodyAim(target, target == PLAYER ? eye - 0.4f : 1.2f); b->aimYaw = atan2f(h->aim.x - b->pos.x, -(h->aim.z - b->pos.z)); return 1; }
                h->cool = 0.8f;
            }
        }
        return 0;
    }
    /* schyla sie po cos tylko w spokoju i gdy nie goni go czas */
    if (!h->keen || target >= 0 || b->hunt > 0 || i == bombCarrier ||
        (b->side == SIDE_LIGHT && bombState == BOMB_PLANTED) || (bombState != BOMB_PLANTED && phaseT < 40.0f)) { h->want = -1; return 0; }
    if (h->want >= 0 && !ground[h->want].on) h->want = -1;
    if (h->want < 0) {
        float bd = 4.5f;
        for (k = 0; k < MAX_ITEMS; k++) {
            float d;
            if (!ground[k].on || ground[k].p.y - terrainSupport(ground[k].p, 0.1f, ground[k].p.y + 0.05f) > 0.1f) continue;
            d = flatDist(b->pos, ground[k].p);
            if (d < bd && visible(add(b->pos, v3(0, 1.6f, 0)), add(ground[k].p, v3(0, 0.15f, 0))) &&
                pathSteps(nodeAt(b->pos), nodeAt(ground[k].p), 3) <= 3) { bd = d; h->want = k; h->wantT = 0; }
        }
        if (h->want < 0) return 0;
    }
    if (flatDist(b->pos, ground[h->want].p) < 0.9f) {
        h->held = ground[h->want].kind;
        ground[h->want].on = 0;
        h->want = -1;
        h->pick = PICK_ANIM;
        soundAt(b->pos, S_CLICK, 0.8f, VOICE_RANGE);
        return 1;
    }
    if (botWalk(b, ground[h->want].p, 4.4f, dt) || (h->wantT += dt) > 3.0f) { h->want = -1; h->keen = 0; }
    return 1;
}

/* ruch w walce jak w CS: zatrzymuje sie, strzela serie, miedzy seriami robi krok w bok (raz w lewo, raz w prawo).
 * Z bliska z pistoletem, SMG albo strzelba rusza sie wiecej. Snajper rusza sie tylko, gdy kolega jest na linii. */
static void botStep(int i, int target, int blocked, float dt)
{
    Bot *b = &bots[i];
    int kind = WEAP[botGun(b)].kind, nimble;
    V3 before;
    nimble = kind != K_RIFLE && kind != K_SNIPER && kind != K_MG && flatDist(b->pos, posOf(target)) < 8.0f;
    b->think -= dt;
    if (blocked && b->strafe == 0) {
        b->strafe = i & 1 ? 1.0f : -1.0f;
        b->think = 0.45f;
    } else if (b->think <= 0) {
        if (b->strafe != 0) {                                      /* koniec kroku: stoi i strzela */
            b->strafe = 0;
            b->think = nimble ? 0.25f + frand() * 0.3f : 0.9f + frand() * 0.9f;
        } else if (kind != K_SNIPER && b->burst <= 0) {            /* seria skonczona: zmienia miejsce */
            b->side1 = b->side1 > 0 ? -1.0f : 1.0f;
            b->strafe = b->side1;
            b->think = 0.30f + frand() * 0.30f;
            if (!nimble && b->cool < b->think + 0.08f) b->cool = b->think + 0.08f;    /* nie strzela w biegu */
        }
    }
    if (b->strafe == 0) return;
    before = b->pos;
    moveBot(b, cosf(b->aimYaw) * b->strafe * 2.6f * dt, sinf(b->aimYaw) * b->strafe * 2.6f * dt);
    if (flatDist(before, b->pos) < 1.0f * dt) { b->strafe = -b->strafe; b->side1 = b->strafe; b->think = 0.4f; }
}

/* wygladza to, czego bot chce: rozpedzanie i hamowanie zamiast skokow, obrot z przyspieszeniem */
#define BOT_ACCEL 28.0f             /* m/s2: od zera do biegu w ok. 0,16 s */
static void botSmooth(int i, V3 from, float dt)
{
    Bot *b = &bots[i];
    V3 want, dv, start;
    float l, diff, rate, goal, step;
    if (dt <= 0) return;
    want = v3((b->pos.x - from.x) / dt, 0, (b->pos.z - from.z) / dt);
    l = len(want);
    if (l > 7.0f) want = mul(want, 7.0f / l);
    dv = sub(want, b->vel);
    l = len(dv);
    if (l > BOT_ACCEL * dt) dv = mul(dv, BOT_ACCEL * dt / l);
    b->vel = add(b->vel, dv);
    b->vel.y = 0;
    if (len(b->vel) < 0.05f) b->vel = v3(0, 0, 0);
    b->pos.x = from.x; b->pos.z = from.z;
    start = b->pos;
    moveBot(b, b->vel.x * dt, b->vel.z * dt);
    if (fabsf(b->pos.x - start.x) < fabsf(b->vel.x * dt) * 0.5f) b->vel.x = 0;       /* sciana: nie napiera */
    if (fabsf(b->pos.z - start.z) < fabsf(b->vel.z * dt) * 0.5f) b->vel.z = 0;

    diff = wrapAngle(b->aimYaw - b->yaw);
    rate = b->target >= 0 || hands[i].wind > 0 ? 13.0f : 5.0f;          /* rad/s: w walce szybki zwrot */
    goal = clampf(diff * (b->target >= 0 ? 16.0f : 7.0f), -rate, rate);
    b->turnV += clampf(goal - b->turnV, -90.0f * dt, 90.0f * dt);
    step = b->turnV * dt;
    if (step * diff > 0 && fabsf(step) >= fabsf(diff)) { step = diff; b->turnV = 0; }
    b->yaw = wrapAngle(b->yaw + step);
}

/* bot wrecz: tylko przeciwnikow; kopnie lezacego pod nogami, popchnie tego, kto podszedl, czasem rusza barkiem */
static int botMelee(int i, int target, float dt)
{
    Bot *b = &bots[i];
    Melee *m = &melee[i];
    V3 toward;
    int v = -1, act, charge = 0;
    if (m->act) return 1;
    if (phase == PH_FREEZE || m->cool > 0 || hands[i].wind > 0 || hands[i].pick > 0 || defuser == i || (bombCarrier == i && plantT > 0)) return 0;
    if ((m->pause -= dt) > 0) return 0;
    m->pause = 0.3f;
    /* przeladowuje, a wrog stoi tuz przed nim: siega po bron reczna swojego zawodu */
    if (target >= 0 && b->shots == 0 && b->cool > 0.6f && flatDist(b->pos, posOf(target)) < ITEM_REACH &&
        facingDot(b->yaw, flatDir(b->pos, posOf(target))) > 0.7f && reachable(b->pos, posOf(target))) {
        meleeStart(i, ML_ITEM, target);
        soundAt(b->pos, S_SLASH, 0.7f, VOICE_RANGE);
        return 1;
    }
    if (target >= 0) {
        float d = flatDist(b->pos, posOf(target));
        if (d > 1.6f && d < TACKLE_REACH) { toward = flatDir(b->pos, posOf(target)); charge = 1; }
    }
    act = meleeOption(i, b->yaw, charge ? &toward : NULL, &v, 1);
    if (!act) return 0;
    if (rand() % 100 >= (act == ML_KICK ? (target >= 0 && target != v ? 10 : 45) : act == ML_SHOVE ? 40 : 6)) {
        m->pause = act == ML_LUNGE ? 0.6f : 1.0f;
        return 0;
    }
    meleeStart(i, act, v);
    return 1;
}

static void updateBots(float dt)
{
    V3 from[MAX_BOTS];
    char climbed[MAX_BOTS];
    int i, j;
    for (i = 0; i < 2; i++) { if (siteNoise[i] > 0) siteNoise[i] -= dt; if (smokedEntry[i][0] > 0) smokedEntry[i][0] -= dt; if (smokedEntry[i][1] > 0) smokedEntry[i][1] -= dt; }
    for (i = 0; i <= MAX_BOTS; i++) if (spotT[i] > 0) spotT[i] -= dt;
    if (playerFought > 0) playerFought -= dt;
    if (playerSide == SIDE_LIGHT && !pdead && !playerOut && whiteT <= 0)      /* to, co widzi gracz, tez trafia na radar */
        for (i = 0; i < nbots; i++) {
            V3 me = add(ppos, v3(0, eye, 0)), to;
            float diff;
            if (!bots[i].alive || bots[i].side != SIDE_DARK) continue;
            to = bodyAim(i, 1.45f);
            diff = atan2f(to.x - me.x, -(to.z - me.z)) - yaw;
            while (diff > PI) diff -= 2 * PI;
            while (diff < -PI) diff += 2 * PI;
            if (fabsf(diff) < 0.75f && canShoot(me, to) && !smoked(me, to)) { siteSpot(i); bots[i].seen = 1.0f; }
        }
    playerBombWatch(dt);
    playerRunning = dt > 0 && !pdead && flatDist(earPrev, ppos) / dt > 3.5f && flatDist(earPrev, ppos) < 1.0f;
    earPrev = ppos;
    if (jumpLoud > 0 && !pdead) playerRunning = 1;
    botsSettle(dt);
    doorsUpdate(dt);
    for (i = 0; i < nbots; i++) { from[i] = bots[i].pos; climbed[i] = 0; }
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        int target, heard;
        if (b->flash > 0) b->flash -= dt;
        if (b->seen > 0) b->seen -= dt;
        if (!b->alive) { if (b->dead < 1) b->dead += dt * 3; continue; }
        if (phase == PH_FREEZE) continue;
        if (stunned(i)) { b->lad = 0; b->target = -1; b->react = 0; b->running = 0; b->still = 0; continue; }     /* przewrocony: nic nie robi */
        if (b->lad) { botClimb(b, dt); climbed[i] = 1; b->running = 0; b->still = 0; b->vel = v3(0, 0, 0); continue; }        /* wisi na drabinie */
        if (b->cool > 0) b->cool -= dt;
        if (b->hunt > 0) b->hunt -= dt;
        if (b->blind > 0) { b->blind -= dt; b->target = -1; b->react = 0; continue; }       /* oslepiony stoi */
        /* slychac rozbrajanie: ciemni wychodza na rozbrajajacego; to moze byc fake, wiec czasem chwile czekaja */
        heard = b->side == SIDE_DARK && bombState == BOMB_PLANTED && defuser >= 0 && flatDist(b->pos, bombPos) < 30.0f &&
                bombT > DEFUSE_KIT - defuseT;           /* za pozno na rozbrojenie: nie ma po co isc w wybuch */
        if (!heard) b->peek = 0;
        else {
            if (b->peek == 0) b->peek = frand() < 0.4f ? 0.01f : 0.8f + frand() * 1.7f;
            if (b->hunt < 0.5f) b->hunt = 0.5f;
            b->last = bombPos;
        }
        listenSteps(i);
        target = botLook(i);
        if (heard && aliveOf(defuser) && canShoot(add(b->pos, v3(0, 1.6f, 0)), add(posOf(defuser), v3(0, 1.2f, 0))) &&
            !smoked(add(b->pos, v3(0, 1.6f, 0)), add(posOf(defuser), v3(0, 1.2f, 0)))) target = defuser;
        if (target != b->target) {
            b->react = target >= 0 && b->target >= 0 ? REACT_T[difficulty] * 0.5f : 0;
            if (target >= 0 && b->target < 0 && b->still > 0.7f) {          /* trzymal kat: reaguje szybciej */
                float diff = atan2f(posOf(target).x - b->pos.x, -(posOf(target).z - b->pos.z)) - b->yaw;
                while (diff > PI) diff -= 2 * PI;
                while (diff < -PI) diff += 2 * PI;
                if (fabsf(diff) < 0.4f) b->react = REACT_T[difficulty] * 0.55f;
            }
        }
        botBombWatch(i, dt);
        if (b->rotTo && (b->rotWait += dt) > 25.0f) b->rotTo = 0;     /* nieaktualne */
        if (target >= 0 && b->target < 0) callOut(i, posOf(target));       /* mowi swoim, gdzie widzi wroga */
        b->target = target;
        if (b->lost > 0) b->lost -= dt;
        if (target >= 0) {
            V3 tp = posOf(target);
            b->lost = 0.7f;
            b->last = tp;
            b->hunt = 4.0f;
            if (target != PLAYER && (b->side == playerSide || playerOut)) bots[target].seen = 1.0f;     /* widoczny na radarze */
            if (b->side == SIDE_LIGHT) siteSpot(target);
        }
        if (defuser == i) {                                    /* rozbraja */
            float need = b->kit ? DEFUSE_KIT : DEFUSE_TIME;
            if (target >= 0 && flatDist(b->pos, posOf(target)) < 18.0f && defuseT < need * 0.4f && bombT > need + 9.0f) { defuser = -1; defuseT = 0; }
            else {
                faceTo(b, bombPos, dt);
                if (phase == PH_LIVE && bombState == BOMB_PLANTED) {
                    defuseT += dt;
                    if (defuseT >= need) defuseDone(i);
                }
                continue;
            }
        }
        if (bombCarrier == i && plantT > 0) {                  /* podklada */
            if (target >= 0 && flatDist(b->pos, posOf(target)) < 20.0f && !(phaseT < PLANT_TIME + 1.0f)) plantT = 0;
            else {
                if (phase == PH_LIVE) {
                    plantT += dt;
                    if (plantT >= PLANT_TIME) plantBomb(i);
                }
                continue;
            }
        }
        /* czasem chowa sie za oslone: przy przeladowaniu albo gdy mocno oberwie (nie, gdy goni czas) */
        if (b->side == SIDE_LIGHT && bombState == BOMB_PLANTED) b->hide = 0;
        if (b->hide <= 0 && !heard && !(b->side == SIDE_LIGHT && bombState == BOMB_PLANTED) &&
            !(b->side == SIDE_DARK && bombState != BOMB_PLANTED && phaseT < 25.0f)) {
            if ((b->reload && frand() < 0.65f) || (b->hp < b->lasthp && b->hp < 60.0f && frand() < 0.45f))
                botHide(i, target >= 0 ? posOf(target) : b->last);
        }
        {
            int hitNow = b->hp < b->lasthp;
            b->reload = 0;
            b->lasthp = b->hp;
            if (heard) b->hide = 0;
            botSmoke(i, target);
            botCoverSmoke(i, target, hitNow);
        }
        if (botMelee(i, target, dt)) {
            /* walczy wrecz */
        } else if (botItems(i, target, dt)) {
            /* podnosi cos albo rzuca */
        } else if (b->hide > 0) {                                     /* za oslona: strzela, jesli jeszcze widzi */
            int there;
            b->hide -= dt;
            there = botWalk(b, b->hidePos, 4.4f, dt);
            if (target >= 0) botShoot(i, target, dt);
            else if (there) faceTo(b, b->last, dt);
        } else if (target >= 0 && b->side == SIDE_LIGHT && bombState == BOMB_PLANTED && flatDist(b->pos, bombPos) > 3.0f &&
                   bombT < (b->kit ? DEFUSE_KIT : DEFUSE_TIME) + flatDist(b->pos, bombPos) / 4.5f + 14.0f && bombT > 4.5f) {
            botWalk(b, bombPos, 4.2f, dt);                      /* czas goni: pcha sie do bomby, strzelajac */
            botShoot(i, target, dt);
        } else if (target >= 0) {
            botShoot(i, target, dt);
            int blocked = friendInLine(i, target);
            botStep(i, target, blocked, dt);
        } else if (heard && aliveOf(defuser)) {
            if (defuseT >= b->peek) botWalk(b, posOf(defuser), 4.8f, dt);
            else faceTo(b, bombPos, dt);                /* czeka, czy to nie fake */
        } else if (botAid(i, dt)) {
            /* idzie pomoc koledze */
        } else if (b->lost > 0 && bombState == BOMB_CARRIED && phaseT > 25.0f && i != bombCarrier) {
            faceTo(b, b->last, dt);                       /* nie odwraca sie od razu: czeka, czy wrog wyjdzie */
        } else if (b->hunt > 0 && bombState != BOMB_PLANTED && i != bombCarrier && !(b->side == SIDE_LIGHT && b->angler) && flatDist(b->pos, b->last) < 13.0f && flatDist(b->pos, b->last) > 2.0f) {
            botGo(i, b->last, 3.0f, dt, 0, 0);                /* na odglos podchodzi cicho, jak z Shiftem */
        } else botObjective(i, dt);

        for (j = 0; j <= nbots; j++) {                         /* nie wchodza w siebie ani w gracza */
            int id = j == nbots ? PLAYER : j;
            float dx, dz, d;
            if (id == i || !aliveOf(id)) continue;
            dx = b->pos.x - posOf(id).x; dz = b->pos.z - posOf(id).z;
            d = sqrtf(dx * dx + dz * dz);
            if (d > 0.01f && d < 0.75f) moveBot(b, (dx - dz * 0.7f) / d * 1.8f * dt, (dz + dx * 0.7f) / d * 1.8f * dt);
        }
    }
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        V3 start = from[i];
        float gone;
        if (!b->alive || phase == PH_FREEZE) { b->vel = v3(0, 0, 0); b->turnV = 0; continue; }
        if (stunned(i) || b->blind > 0) { b->vel = v3(0, 0, 0); b->turnV = 0; b->running = 0; b->still = 0; continue; }
        if (climbed[i]) { climbed[i] = 0; b->vel = v3(0, 0, 0); b->turnV = 0; continue; }     /* ruszal sie po drabinie (takze zeszedl z niej w tej klatce): rusza go tylko botClimb, bo wygladzanie ruchu cofalo go na pozycje sprzed klatki */
        if (defuser == i || (bombCarrier == i && plantT > 0)) b->vel = v3(0, 0, 0);
        botSmooth(i, start, dt);
        gone = flatDist(start, b->pos);
        b->walk += gone * 2.4f;
        b->still = gone < 0.002f ? b->still + dt : 0;
        b->running = dt > 0 && gone / dt > 3.5f;
        if (dt > 0 && gone / dt > 3.1f) {                        /* slychac kroki: swoich i obcych */
            b->stride += gone;
            if (b->stride >= 1.7f) { b->stride = 0; footAt(b->pos, S_FOOT + rand() % 4, 1.0f); }
        }
    }
}
