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
static V3 cellCenter(int cx, int cz) { return v3((cx + 0.5f) * CELL, 0, (cz + 0.5f) * CELL); }
static float flatDist(V3 a, V3 b) { float dx = a.x - b.x, dz = a.z - b.z; return sqrtf(dx * dx + dz * dz); }

/* losowe wolne pole w prostokacie (x0,z0,x1,z1 w polach) */
static V3 cellIn(const unsigned char *r)
{
    int i, x = r[0], z = r[1];
    for (i = 0; i < 80; i++) {
        x = r[0] + rand() % (r[2] - r[0] + 1);
        z = r[1] + rand() % (r[3] - r[1] + 1);
        if (walkable(x, z)) break;
    }
    return cellCenter(x, z);
}
/* czy punkt lezy na bombsite: 0 = A, 1 = B, -1 = nie */
static int siteAt(V3 p)
{
    int s, x = cellX(p), z = cellZ(p);
    for (s = 0; s < 2; s++) {
        const unsigned char *r = MAPS[curMap].site[s];
        if (x >= r[0] && x <= r[2] && z >= r[1] && z <= r[3]) return s;
    }
    return -1;
}
static V3 siteCenter(int s)
{
    const unsigned char *r = MAPS[curMap].site[s];
    return v3((r[0] + r[2] + 1) * CELL / 2, 0, (r[1] + r[3] + 1) * CELL / 2);
}
static V3 spawnCenter(int side) { return v3(MW * CELL / 2, 0, side == SIDE_DARK ? (MH - 4) * CELL : 7.0f); }

static V3 botCover(int i, V3 around, const V3 *back, float maxd);

static void botNewHold(Bot *b)
{
    const MapDef *m = &MAPS[curMap];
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
    } else {                            /* stanowiska zapisane w mapie */
        int k = rand() % 6;
        b->hold = cellCenter(m->hold[b->post][k][0], m->hold[b->post][k][1]);
    }
}

/* stanowisko z widokiem na punkt (bombe albo wejscie): przy oslonie, 4-14 m od niego, z dala od stanowisk
 * kolegow; back != NULL: po tej stronie punktu, ktora lezy blizej *back. Takie samo dla obu druzyn */
static V3 botCover(int i, V3 around, const V3 *back, float maxd)
{
    V3 best = around, aim = add(around, v3(0, 1.2f, 0));
    float bestScore = -1e9f;
    int cx = cellX(around), cz = cellZ(around), dx, dz, k;
    for (dz = -7; dz <= 7; dz++)
        for (dx = -7; dx <= 7; dx++) {
            int x = cx + dx, z = cz + dz, cover;
            V3 p;
            float d, score;
            if (!walkable(x, z)) continue;
            p = cellCenter(x, z);
            d = flatDist(p, around);
            if (d < 2.5f || d > maxd || !visible(add(p, v3(0, 1.6f, 0)), aim)) continue;
            if (back && flatDist(p, *back) > flatDist(around, *back) + 1.0f) continue;
            cover = !walkable(x + 1, z) + !walkable(x - 1, z) + !walkable(x, z + 1) + !walkable(x, z - 1);
            score = (cover > 2 ? 2 : cover) * 2.0f - fabsf(d - 8.0f) * 0.2f - flatDist(bots[i].pos, p) * 0.05f + frand() * 1.5f;
            for (k = 0; k < nbots; k++)
                if (k != i && bots[k].alive && bots[k].side == bots[i].side && flatDist(bots[k].hold, p) < 3.5f) score -= 4.0f;
            if (score > bestScore) { bestScore = score; best = p; }
        }
    return best;
}

/* plan na runde: ciemni wybieraja bombsite i droge, jasni dziela sie na A, B i srodek */
static void botPlanRound(void)
{
    int i, nLight = 0, posts[6] = { 0, 1, 0, 1, 2, 0 };
    darkSite = rand() % 2;
    alertSite = -1; alertT = 0;
    for (i = 4; i > 0; i--) { int j = rand() % (i + 1), t = posts[i]; posts[i] = posts[j]; posts[j] = t; }
    if (playerSide == SIDE_LIGHT && !playerOut) { posts[0] = 0; posts[1] = 1; posts[2] = rand() % 2; posts[3] = 1 - posts[2]; }
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        b->stage = 0;
        b->route = rand() % 2;
        if (b->side == SIDE_DARK) {
            b->post = darkSite;
            if (i != bombCarrier && rand() % 100 < 18) b->post = 1 - darkSite;       /* ktos czasem idzie osobno */
        } else {
            b->post = posts[nLight % 6];
            b->anchor = nLight < 2;
            b->angler = frand() < 0.65f;
            nLight++;
        }
        botNewHold(b);
        b->goal = b->hold;
        b->lookT = 0;
        b->off = v3(frand() * 0.8f - 0.4f, 0, frand() * 0.8f - 0.4f);
    }
}

/* ktos strzela: przeciwnicy w poblizu to slysza */
static void noise(V3 at, int side)
{
    int i;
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
        return;
    }
}

static int botGun(const Bot *b) { return b->pri >= 0 ? b->pri : b->sec; }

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
    b->yaw = atan2f(to.x - from.x, -(to.z - from.z));
    b->react += dt;
    if (b->react <= REACT_T[difficulty] || b->cool > 0) return;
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
    if (lieness(target) > 0.5f) chance *= 0.85f;                          /* lezacy to mniejszy cel */
    soundAt(b->pos, S_GUN + w - W_GLOCK, 0.75f, GUN_RANGE);
    muzzle = add(b->pos, v3(sinf(b->yaw) * 0.95f + cosf(b->yaw) * 0.16f, 1.25f, -cosf(b->yaw) * 0.95f + sinf(b->yaw) * 0.16f));
    aim = to;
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

/* krok w strone punktu goal; zwraca 1, gdy bot juz tam stoi */
static int botWalk(Bot *b, V3 goal, float speed, float dt)
{
    int sx = cellX(b->pos), sz = cellZ(b->pos), gx = cellX(goal), gz = cellZ(goal), nx, nz, j;
    float dx, dz, d, step;
    V3 p;
    if (!walkable(gx, gz)) {                  /* np. cel stoi na skrzyni: idz na sasiednie pole */
        for (j = 0; j < 4; j++) {
            int ox = gx + (j == 0) - (j == 1), oz = gz + (j == 2) - (j == 3);
            if (walkable(ox, oz)) { gx = ox; gz = oz; goal = cellCenter(ox, oz); break; }
        }
        if (j == 4) return 1;
    }
    if (sx == gx && sz == gz) {
        dx = goal.x - b->pos.x; dz = goal.z - b->pos.z;
        if (sqrtf(dx * dx + dz * dz) < 0.35f) return 1;
    } else {
        if (!pathNext(sx, sz, gx, gz, &nx, &nz)) return 1;
        p = add(cellCenter(nx, nz), b->off);
        dx = p.x - b->pos.x; dz = p.z - b->pos.z;
    }
    d = sqrtf(dx * dx + dz * dz);
    if (d < 0.01f) return 0;
    step = speed * dt < d ? speed * dt : d;
    b->yaw = atan2f(dx, -dz);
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
        V3 c = cellCenter(sx, sz);
        dx = c.x - b->pos.x; dz = c.z - b->pos.z; d = sqrtf(dx * dx + dz * dz);
        if (d > 0.05f) moveBot(b, dx / d * step, dz / d * step);
        b->off = v3(0, 0, 0);
    }
    b->walk += dt * speed * 2.4f;
    return 0;
}

/* dlugosc drogi w polach (najwyzej max + 1) */
static int pathSteps(int sx, int sz, int gx, int gz, int max)
{
    int n = 0, nx, nz;
    while ((sx != gx || sz != gz) && n <= max) {
        if (!pathNext(sx, sz, gx, gz, &nx, &nz)) return max + 1;
        sx = nx; sz = nz; n++;
    }
    return n;
}

/* chowa sie: najblizsze pole, ktorego nie widac z miejsca zagrozenia */
static void botHide(int i, V3 threat)
{
    Bot *b = &bots[i];
    V3 from = add(threat, v3(0, 1.6f, 0)), best = b->pos;
    float bd = 1e9f;
    int cx = cellX(b->pos), cz = cellZ(b->pos), dx, dz;
    for (dz = -3; dz <= 3; dz++)
        for (dx = -3; dx <= 3; dx++) {
            V3 p;
            float d;
            if (!walkable(cx + dx, cz + dz)) continue;
            p = cellCenter(cx + dx, cz + dz);
            d = flatDist(b->pos, p);
            if (d >= bd || visible(from, add(p, v3(0, 1.5f, 0))) || pathSteps(cx, cz, cx + dx, cz + dz, 5) > 5) continue;
            best = p; bd = d;
        }
    if (bd > 1e8f) return;
    b->hidePos = best;
    b->hide = 1.2f + frand() * 1.6f;
}

static void faceTo(Bot *b, V3 p, float dt)
{
    float diff = atan2f(p.x - b->pos.x, -(p.z - b->pos.z)) - b->yaw;
    while (diff > PI) diff -= 2 * PI;
    while (diff < -PI) diff += 2 * PI;
    b->yaw += clampf(diff, -6.0f * dt, 6.0f * dt);
}

/* stojacy bot rozglada sie po wejsciach */
static void botGuard(Bot *b, float dt)
{
    const MapDef *m = &MAPS[curMap];
    b->lookT -= dt;
    if (b->lookT <= 0) {
        int s = b->post > 1 ? rand() % 2 : b->post;
        b->lookT = 1.5f + frand() * 2.5f;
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
static int nearestBot(int side, V3 p, int preferKit)
{
    int i, best = -1;
    float bd = 1e9f;
    for (i = 0; i < nbots; i++) {
        float d;
        if (!bots[i].alive || bots[i].side != side) continue;
        d = flatDist(bots[i].pos, p) + (preferKit && !bots[i].kit ? 14.0f : 0.0f) + (stunned(i) ? 12.0f : 0.0f);
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}

static void botObjective(int i, float dt)
{
    Bot *b = &bots[i];
    const MapDef *m = &MAPS[curMap];
    float speed = 4.4f;
    if (b->side == SIDE_DARK) {
        if (bombState == BOMB_DROPPED && nearestBot(SIDE_DARK, bombPos, 0) == i) { botWalk(b, bombPos, speed, dt); return; }
        if (bombState == BOMB_PLANTED) {
            if (bombT < 9.0f && !(defuser >= 0 && bombT > 4.5f) && flatDist(b->pos, bombPos) < 28.0f) { botWalk(b, spawnCenter(SIDE_DARK), 5.0f, dt); return; }
            if (b->stage != 3) { b->stage = 3; b->post = bombSite; b->hold = botCover(i, bombPos, NULL, 14.0f); b->lookT = 0; }
            if (botWalk(b, b->hold, speed, dt)) botGuard(b, dt);
            return;
        }
        if (bombState == BOMB_DROPPED) {                  /* reszta nie stoi w miejscu: oslania lezaca bombe */
            if (b->stage != 4) { b->stage = 4; b->hold = botCover(i, bombPos, NULL, 14.0f); b->lookT = 0; }
            if (botWalk(b, b->hold, speed, dt)) botGuard(b, dt);
            return;
        }
        if (bombState != BOMB_CARRIED) { botGuard(b, dt); return; }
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
        if (b->stage == 0) {
            if (botWalk(b, cellCenter(m->way[b->post][b->route][0], m->way[b->post][b->route][1]), speed, dt) ||
                flatDist(b->pos, cellCenter(m->way[b->post][b->route][0], m->way[b->post][b->route][1])) < 2.0f) b->stage = 1;
        } else if (b->stage == 1) {
            if (botWalk(b, cellCenter(m->entry[b->post][b->route][0], m->entry[b->post][b->route][1]), speed, dt) ||
                flatDist(b->pos, cellCenter(m->entry[b->post][b->route][0], m->entry[b->post][b->route][1])) < 2.0f) b->stage = 2;
        } else if (botWalk(b, b->hold, speed, dt)) {
            if (i == bombCarrier) {
                if (siteAt(b->pos) >= 0) { plantT = 0.001f; codeShown = 0; noise(b->pos, SIDE_DARK); }
                else botNewHold(b);
            } else botGuard(b, dt);
        }
        return;
    }
    /* jasni */
    if (bombState == BOMB_PLANTED) {
        float need = b->kit ? DEFUSE_KIT : DEFUSE_TIME, d = flatDist(b->pos, bombPos);
        int mine = defuser < 0 && (nearestBot(SIDE_LIGHT, bombPos, 1) == i || d < 4.0f);   /* kto jest przy bombie, ten rozbraja */
        if (bombT < 4.5f && !(mine && bombT > need)) { if (d < 28.0f) botWalk(b, spawnCenter(SIDE_LIGHT), 5.0f, dt); return; }
        if (mine) {
            if (d < 1.5f || botWalk(b, bombPos, 5.2f, dt)) {
                if (flatDist(b->pos, bombPos) < 1.8f) { defuser = i; defuseT = 0; codeShown = 0; noise(b->pos, SIDE_LIGHT); soundAt(b->pos, S_DEFUSE, 1.0f, VOICE_RANGE); }
            }
            return;
        }
        if (b->stage != 3) { b->stage = 3; b->post = bombSite; b->hold = botCover(i, bombPos, NULL, 8.0f); b->lookT = 0; }
        if (botWalk(b, b->hold, 5.2f, dt)) botGuard(b, dt);         /* reszta biegnie z nim i oslania */
        return;
    }
    if (alertSite >= 0 && alertT > (b->anchor ? 5.0f : 1.5f) && b->post != alertSite && !(b->anchor && b->post < 2)) {
        b->post = alertSite;
        botNewHold(b);
    }
    if (botWalk(b, b->hold, speed, dt)) {
        botGuard(b, dt);
        if (b->moveT <= 0) b->moveT = 8.0f + frand() * 9.0f;
        else if ((b->moveT -= dt) <= 0) { botNewHold(b); b->moveT = 0; }        /* co jakis czas zmienia miejsce */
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
    T = flat / throwSpeed(kind);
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
    T = flatDist(from, to) / throwSpeed(kind);
    if (T < 0.08f) T = 0.08f;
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
        faceTo(b, h->aim, dt * 3);
        h->wind -= dt;
        if (h->wind <= 0) botToss(i);
        return 1;
    }
    if (h->held >= 0) {
        if (target >= 0 && phase == PH_LIVE && h->cool <= 0 && h->seen > 0.05f) {
            float d = flatDist(b->pos, posOf(target));
            if (d > 2.0f && d < 12.0f && !friendInLine(i, target)) {
                if (frand() < 0.85f) { h->wind = WIND_T; h->aim = bodyAim(target, target == PLAYER ? eye - 0.4f : 1.2f); b->yaw = atan2f(h->aim.x - b->pos.x, -(h->aim.z - b->pos.z)); return 1; }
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
            if (!ground[k].on || ground[k].p.y > 0.1f) continue;
            d = flatDist(b->pos, ground[k].p);
            if (d < bd && visible(add(b->pos, v3(0, 1.6f, 0)), add(ground[k].p, v3(0, 0.15f, 0))) &&
                pathSteps(cellX(b->pos), cellZ(b->pos), cellX(ground[k].p), cellZ(ground[k].p), 3) <= 3) { bd = d; h->want = k; h->wantT = 0; }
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

static void updateBots(float dt)
{
    int i, j;
    if (alertSite >= 0) alertT += dt;
    playerRunning = dt > 0 && !pdead && flatDist(earPrev, ppos) / dt > 3.5f && flatDist(earPrev, ppos) < 1.0f;
    earPrev = ppos;
    if (jumpLoud > 0 && !pdead) playerRunning = 1;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        int target, heard;
        V3 start = b->pos;
        if (b->flash > 0) b->flash -= dt;
        if (b->seen > 0) b->seen -= dt;
        if (!b->alive) { if (b->dead < 1) b->dead += dt * 3; continue; }
        if (phase == PH_FREEZE) continue;
        if (stunned(i)) { b->target = -1; b->react = 0; b->running = 0; b->still = 0; continue; }     /* przewrocony: nic nie robi */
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
        if (target >= 0 && b->target < 0) callOut(i, posOf(target));       /* mowi swoim, gdzie widzi wroga */
        b->target = target;
        if (target >= 0) {
            V3 tp = posOf(target);
            b->last = tp;
            b->hunt = 4.0f;
            if (target != PLAYER && (b->side == playerSide || playerOut)) bots[target].seen = 1.0f;     /* widoczny na radarze */
            if (b->side == SIDE_LIGHT && bombState != BOMB_PLANTED) {
                int s;
                for (s = 0; s < 2; s++)
                    if (flatDist(tp, siteCenter(s)) < 22.0f && alertSite != s) { alertSite = s; alertT = 0; }
            }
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
        b->reload = 0;
        b->lasthp = b->hp;
        if (heard) b->hide = 0;
        if (botItems(i, target, dt)) {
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
            if (blocked || WEAP[botGun(b)].kind != K_SNIPER) {  /* ruch w bok: w walce i zeby ominac kolege */
                b->think -= dt;
                if (b->think <= 0) { int r = rand() % 5; b->think = 0.25f + frand() * 0.55f; b->strafe = r == 0 ? 0.0f : r < 3 ? -1.0f : 1.0f; }
                if (blocked && b->strafe == 0) b->strafe = i & 1 ? 1.0f : -1.0f;
                V3 before = b->pos;
                moveBot(b, cosf(b->yaw) * b->strafe * 2.4f * dt, sinf(b->yaw) * b->strafe * 2.4f * dt);
                if (b->strafe != 0) {
                    b->walk += dt * 6;
                    if (flatDist(before, b->pos) < 1.0f * dt) { b->strafe = -b->strafe; b->think = 0.4f; }
                }
            }
        } else if (heard && aliveOf(defuser)) {
            if (defuseT >= b->peek) botWalk(b, posOf(defuser), 4.8f, dt);
            else faceTo(b, bombPos, dt);                /* czeka, czy to nie fake */
        } else if (b->hunt > 0 && bombState != BOMB_PLANTED && i != bombCarrier && !(b->side == SIDE_LIGHT && b->angler) && flatDist(b->pos, b->last) < 13.0f && flatDist(b->pos, b->last) > 2.0f) {
            botWalk(b, b->last, 3.6f, dt);
        } else botObjective(i, dt);

        for (j = 0; j <= nbots; j++) {                         /* nie wchodza w siebie ani w gracza */
            int id = j == nbots ? PLAYER : j;
            float dx, dz, d;
            if (id == i || !aliveOf(id)) continue;
            dx = b->pos.x - posOf(id).x; dz = b->pos.z - posOf(id).z;
            d = sqrtf(dx * dx + dz * dz);
            if (d > 0.01f && d < 0.75f) moveBot(b, (dx - dz * 0.7f) / d * 1.8f * dt, (dz + dx * 0.7f) / d * 1.8f * dt);
        }
        b->still = flatDist(start, b->pos) < 0.002f ? b->still + dt : 0;
        b->running = dt > 0 && flatDist(start, b->pos) / dt > 3.5f;
        if (dt > 0 && flatDist(start, b->pos) / dt > 3.0f) {          /* slychac kroki: swoich i obcych */
            b->stride += flatDist(start, b->pos);
            if (b->stride >= 1.7f) { b->stride = 0; footAt(b->pos, S_FOOT + rand() % 4, 1.0f); }
        }
    }
}
