/* boty.h - sztuczna inteligencja obu druzyn: ruch, walka, podkladanie, obrona i rozbrajanie.
 * Wlaczany w strefa.c w czesci "rozgrywka", przed tryb.h. */

static void plantBomb(int who);
static void defuseDone(int who);

static const float REACT_T[3] = { 0.55f, 0.32f, 0.20f };     /* latwy, sredni, trudny */
static const float FIRE_T[3] = { 0.40f, 0.26f, 0.18f };
static const float AIM_ACC[3] = { 0.46f, 0.64f, 0.78f };
static const float AIM_HEAD[3] = { 0.08f, 0.15f, 0.24f };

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

static V3 botCover(int i, V3 around, const V3 *back);

static void botNewHold(Bot *b)
{
    const MapDef *m = &MAPS[curMap];
    if (b->side == SIDE_LIGHT && b->angler) {          /* trzyma kat: przy oslonie, z widokiem na jedno wejscie */
        int e = rand() % 2;
        V3 entry = b->post > 1 ? cellCenter(m->mid[0], m->mid[1]) : cellCenter(m->entry[b->post][e][0], m->entry[b->post][e][1]);
        V3 back = b->post > 1 ? spawnCenter(SIDE_LIGHT) : siteCenter(b->post);
        b->angle = entry;
        b->hold = botCover((int)(b - bots), entry, &back);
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
static V3 botCover(int i, V3 around, const V3 *back)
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
            if (d < 3.5f || d > 14.0f || !visible(add(p, v3(0, 1.6f, 0)), aim)) continue;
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
        to = add(posOf(id), v3(0, id == PLAYER ? eye - 0.1f : 1.45f, 0));
        d = len(sub(to, from));
        if (d >= best) continue;
        diff = atan2f(to.x - from.x, -(to.z - from.z)) - b->yaw;
        while (diff > PI) diff -= 2 * PI;
        while (diff < -PI) diff += 2 * PI;
        if (!(b->hunt > 0 || b->target == id || fabsf(diff) < 1.25f || d < 5)) continue;
        if (!visible(from, to) || smoked(from, to)) continue;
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
    V3 from = add(b->pos, v3(0, 1.6f, 0)), to = add(posOf(target), v3(0, target == PLAYER ? eye - 0.1f : 1.2f, 0)), muzzle, aim;
    float dist = len(sub(to, from)), reach, chance, interval, volume;
    b->yaw = atan2f(to.x - from.x, -(to.z - from.z));
    b->react += dt;
    if (b->react <= REACT_T[difficulty] || b->cool > 0) return;
    if (friendInLine(i, target)) return;
    interval = FIRE_T[difficulty];
    if (60.0f / WEAP[w].rpm > interval) interval = 60.0f / WEAP[w].rpm;
    if (kind == K_SNIPER && interval < 1.4f) interval = 1.4f;
    if (kind == K_PISTOL) interval *= 1.15f;
    b->cool = interval * (0.7f + frand() * 0.6f);
    if (++b->shots >= WEAP[w].mag / (kind == K_SHOTGUN ? 1 : 2)) { b->shots = 0; b->cool = 2.2f; b->reload = 1; }      /* przeladowanie */
    b->flash = 0.07f;
    reach = kind == K_SNIPER ? 90.0f : kind == K_SHOTGUN ? 18.0f : kind == K_RIFLE || kind == K_MG ? 44.0f : kind == K_SMG ? 34.0f : 32.0f;
    chance = AIM_ACC[difficulty] * clampf(1.2f - dist / reach, 0.08f, 1.0f);
    if (kind == K_SNIPER) chance *= 1.35f;
    if (target == PLAYER && eye < 1.3f) chance *= 0.75f;
    volume = clampf(8.0f / (flatDist(b->pos, listener()) + 0.1f), 0.08f, 0.7f);
    play(kind == K_SNIPER ? S_SNIPER : S_ENEMY, volume);
    muzzle = add(b->pos, v3(sinf(b->yaw) * 0.95f + cosf(b->yaw) * 0.16f, 1.25f, -cosf(b->yaw) * 0.95f + sinf(b->yaw) * 0.16f));
    aim = to;
    if (frand() < chance) {
        float roll = frand();
        int group = roll < AIM_HEAD[difficulty] ? HG_HEAD : roll < 0.65f ? HG_CHEST : roll < 0.82f ? HG_STOMACH : HG_LEGS;
        int pellets = WEAP[w].pellets > 1 ? 1 + (int)(frand() * WEAP[w].pellets * clampf(1.0f - dist / 22.0f, 0.1f, 0.8f)) : 1;
        float raw = WEAP[w].dmg * powf(WEAP[w].range, dist / 9.525f) * HG_MULT[group] * pellets;
        hurtActor(target, raw, group, i, w);
    } else aim = add(aim, v3(frand() - 0.5f, frand() * 0.6f - 0.2f, frand() - 0.5f));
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
    p = b->pos;
    moveBot(b, dx / d * step, dz / d * step);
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
        d = flatDist(bots[i].pos, p) + (preferKit && !bots[i].kit ? 14.0f : 0.0f);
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
            if (b->stage != 3) { b->stage = 3; b->post = bombSite; b->hold = botCover(i, bombPos, NULL); b->lookT = 0; }
            if (botWalk(b, b->hold, speed, dt)) botGuard(b, dt);
            return;
        }
        if (bombState == BOMB_DROPPED) {                  /* reszta nie stoi w miejscu: oslania lezaca bombe */
            if (b->stage != 4) { b->stage = 4; b->hold = botCover(i, bombPos, NULL); b->lookT = 0; }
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
        float need = b->kit ? DEFUSE_KIT : DEFUSE_TIME;
        int mine = defuser < 0 && nearestBot(SIDE_LIGHT, bombPos, 1) == i;
        if (bombT < 4.5f && !(mine && bombT > need)) { if (flatDist(b->pos, bombPos) < 28.0f) botWalk(b, spawnCenter(SIDE_LIGHT), 5.0f, dt); return; }
        if (mine) {
            if (flatDist(b->pos, bombPos) < 1.5f || botWalk(b, bombPos, 4.8f, dt)) {
                if (flatDist(b->pos, bombPos) < 1.8f) { defuser = i; defuseT = 0; codeShown = 0; noise(b->pos, SIDE_LIGHT); }
            }
            return;
        }
        if (b->stage != 3) { b->stage = 3; b->post = bombSite; b->hold = botCover(i, bombPos, NULL); b->lookT = 0; }
        if (botWalk(b, b->hold, speed, dt)) botGuard(b, dt);
        return;
    }
    if (alertSite >= 0 && alertT > (b->anchor ? 9.0f : 2.5f) && b->post != alertSite && !(b->anchor && b->post < 2)) {
        b->post = alertSite;
        botNewHold(b);
    }
    if (botWalk(b, b->hold, speed, dt)) botGuard(b, dt);
}

static void updateBots(float dt)
{
    int i, j;
    if (alertSite >= 0) alertT += dt;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        int target, heard;
        V3 start = b->pos;
        if (b->flash > 0) b->flash -= dt;
        if (b->seen > 0) b->seen -= dt;
        if (!b->alive) { if (b->dead < 1) b->dead += dt * 3; continue; }
        if (phase == PH_FREEZE) continue;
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
        target = botLook(i);
        if (heard && aliveOf(defuser) && visible(add(b->pos, v3(0, 1.6f, 0)), add(posOf(defuser), v3(0, 1.2f, 0))) &&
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
            if (target >= 0 && flatDist(b->pos, posOf(target)) < 24.0f && bombT > need - defuseT + 3.0f) { defuser = -1; defuseT = 0; }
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
        if (b->hide <= 0 && !heard && !(b->side == SIDE_LIGHT && bombState == BOMB_PLANTED && bombT < 22.0f) &&
            !(b->side == SIDE_DARK && bombState != BOMB_PLANTED && phaseT < 25.0f)) {
            if ((b->reload && frand() < 0.65f) || (b->hp < b->lasthp && b->hp < 60.0f && frand() < 0.45f))
                botHide(i, target >= 0 ? posOf(target) : b->last);
        }
        b->reload = 0;
        b->lasthp = b->hp;
        if (heard) b->hide = 0;
        if (b->hide > 0) {                                     /* za oslona: strzela, jesli jeszcze widzi */
            int there;
            b->hide -= dt;
            there = botWalk(b, b->hidePos, 4.4f, dt);
            if (target >= 0) botShoot(i, target, dt);
            else if (there) faceTo(b, b->last, dt);
        } else if (target >= 0) {
            botShoot(i, target, dt);
            int blocked = friendInLine(i, target);
            if (blocked || WEAP[botGun(b)].kind != K_SNIPER) {  /* ruch w bok: w walce i zeby ominac kolege */
                b->think -= dt;
                if (b->think <= 0) { b->think = 0.4f + frand() * 0.8f; b->strafe = (float)(rand() % 3 - 1); }
                if (blocked && b->strafe == 0) b->strafe = i & 1 ? 1.0f : -1.0f;
                moveBot(b, cosf(b->yaw) * b->strafe * 1.5f * dt, sinf(b->yaw) * b->strafe * 1.5f * dt);
                if (b->strafe != 0) b->walk += dt * 6;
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
            if (d > 0.01f && d < 0.75f) moveBot(b, dx / d * dt, dz / d * dt);
        }
        b->still = flatDist(start, b->pos) < 0.002f ? b->still + dt : 0;
    }
}
