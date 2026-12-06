/* lupy.h - bron i granaty lezace na ziemi: wyrzucanie (G), podnoszenie (samo do pustego miejsca albo E)
 * i to, co zostaje po poleglym. Wlaczany w strefa.c po rzuty.h; typy i tablica sa w przedmioty.h. */

/* najlepsza posiadana bron gracza; gdy nie ma zadnej palnej - noz */
static int bestGun(void) { return priW >= 0 ? priW : secW >= 0 ? secW : W_KNIFE; }

static void lootReset(void) { memset(drops, 0, sizeof(drops)); }

/* czy w tym miejscu juz cos lezy */
static int spotTaken(V3 q, float gap)
{
    int i;
    for (i = 0; i < MAX_DROPS; i++) if (drops[i].on && flatDist(drops[i].p, q) < gap) return 1;
    for (i = 0; i < MAX_ITEMS; i++) if (ground[i].on && flatDist(ground[i].p, q) < gap) return 1;
    return bombState == BOMB_DROPPED && flatDist(bombPos, q) < gap;
}

/* czy da sie tam polozyc i dojsc od strony 'from' (nie za sciana, nie w skrzyni) */
static int spotFree(V3 from, V3 q)
{
    V3 a = v3(from.x, from.y + 0.9f, from.z), d = v3(q.x - from.x, 0, q.z - from.z);
    float l = sqrtf(d.x * d.x + d.z * d.z);
    if (!walkable((int)(q.x / CELL), (int)(q.z / CELL)) || overlaps(q, 0.4f) || (lvlNow() && fabsf(q.y - from.y) > 1.0f)) return 0;
    return l < 0.05f || rayWorld(a, mul(d, 1.0f / l), l + 0.2f) >= l + 0.15f;
}

/* wolne miejsce wokol ciala: nie na ciele (od stop wzdluz 'body') i nie na innej rzeczy */
static V3 lootSpot(V3 c, V3 body, float start)
{
    static const float RING[5] = { 0.75f, 1.05f, 1.40f, 1.80f, 2.25f }, GAP[3] = { 0.60f, 0.45f, 0.28f };
    int g, r, k;
    for (g = 0; g < 3; g++)
        for (r = 0; r < 5; r++)
            for (k = 0; k < 14; k++) {
                float a = start + k * 2 * PI / 14 + r * 0.23f, t, dx, dz;
                V3 q = v3(c.x + sinf(a) * RING[r], 0, c.z - cosf(a) * RING[r]);
                q.y = terrainSupport(q, 0.1f, c.y + 0.4f);
                t = clampf((q.x - c.x) * body.x + (q.z - c.z) * body.z, 0, 1.7f);
                dx = q.x - (c.x + body.x * t); dz = q.z - (c.z + body.z * t);
                if (dx * dx + dz * dz < 0.42f * 0.42f) continue;
                if (spotFree(c, q) && !spotTaken(q, GAP[g])) return q;
            }
    return v3(c.x, terrainSupport(c, 0.1f, c.y + 0.4f), c.z);
}

static void addDrop(int w, int mag_, int res_, V3 start, V3 target, int dropper)
{
    static int next;
    int i;
    for (i = 0; i < MAX_DROPS; i++) if (!drops[i].on) break;
    if (i == MAX_DROPS) i = next++ % MAX_DROPS;
    drops[i].on = 1; drops[i].w = w; drops[i].mag = mag_; drops[i].res = res_;
    drops[i].a = start; drops[i].p = target; drops[i].t = 0;
    drops[i].yaw = frand() * 360;
    drops[i].from = dropper; drops[i].armed = dropper < 0;
}

/* gdzie teraz widac rzecz (leci lukiem z reki na ziemie) */
static V3 dropPos(const Drop *d)
{
    float u = clampf(d->t / DROP_FLY, 0, 1);
    V3 p = add(d->a, mul(sub(d->p, d->a), u));
    p.y += sinf(u * PI) * 0.35f;
    return p;
}

/* poleglemu wypada: najmocniejsza bron, granaty z kieszeni i rzecz do rzucania - wokol ciala, osobno */
static void dropLoot(int id)
{
    if (netOn) return;                 /* w sieci nic nie wypada */
    V3 c = posOf(id), hand = v3(c.x, c.y + 1.0f, c.z);
    float facing = actorYaw(id), start = frand() * 2 * PI;
    V3 body = stun[id].corpse ? fallDir(stun[id].kind, stun[id].yaw) : v3(-sinf(facing), 0, cosf(facing));
    int t, k;
    if (id == PLAYER) {
        int w = priW >= 0 ? priW : secW;
        if (w >= 0) {
            addDrop(w, mag[w], res[w], hand, lootSpot(c, body, start), -1);
            if (w == priW) priW = -1; else secW = -1;
        }
        for (t = 0; t < 3; t++) {
            for (k = 0; k < nade[t]; k++) addDrop(W_HE + t, 0, 0, hand, lootSpot(c, body, start + 1.9f + t + k), -1);
            nade[t] = 0;
        }
    } else {
        int w = bots[id].pri >= 0 ? bots[id].pri : bots[id].sec, left = WEAP[w].mag - bots[id].shots;
        addDrop(w, left < 1 ? 1 : left, WEAP[w].reserve, hand, lootSpot(c, body, start), -1);
        if (bots[id].smoke) addDrop(W_SMOKE, 0, 0, hand, lootSpot(c, body, start + 1.9f), -1);
        bots[id].smoke = 0;
    }
    if (hands[id].held >= 0) {
        itemLay(hands[id].held, lootSpot(c, body, start + 3.6f));
        hands[id].held = -1;
    }
    if (id == PLAYER ? pkit : bots[id].kit) {
        addDrop(DROP_KIT, 0, 0, hand, lootSpot(c, body, start + 5.0f), -1);
        if (id == PLAYER) pkit = 0;
        else bots[id].kit = 0;
    }
}

/* wyrzut lekko do przodu; gdy przed nosem jest sciana, blizej albo obok */
static void tossAhead(int w, int mag_, int res_)
{
    static const float DIST[5] = { 2.0f, 1.7f, 1.4f, 1.1f, 0.8f }, SIDE[3] = { 0.0f, 0.35f, -0.35f };
    V3 hand = v3(ppos.x, ppos.y + eye - 0.35f, ppos.z), q;
    int g, i, k;
    for (g = 0; g < 2; g++)
        for (i = 0; i < 5; i++)
            for (k = 0; k < 3; k++) {
                float a = yaw + SIDE[k];
                q = v3(ppos.x + sinf(a) * DIST[i], 0, ppos.z - cosf(a) * DIST[i]);
                q.y = terrainSupport(q, 0.1f, ppos.y + 0.4f);
                if (spotFree(ppos, q) && !spotTaken(q, g ? 0.1f : 0.45f)) { addDrop(w, mag_, res_, hand, q, PLAYER); return; }
            }
    addDrop(w, mag_, res_, hand, lootSpot(ppos, v3(0, 0, 0), yaw), PLAYER);
}

/* G: wyrzuca bron albo granat trzymany w rece; noza nie mozna */
static void playerDropGun(void)
{
    int w = weapon;
    if (isGun(w) && (w == priW || w == secW)) {
        tossAhead(w, mag[w], res[w]);
        if (w == priW) priW = -1; else secW = -1;
    } else if (isNade(w)) {
        if (nadeArm || throwT > 0 || nade[w - W_HE] <= 0) return;
        tossAhead(w, 0, 0);
        if (--nade[w - W_HE] > 0) { play(S_SLASH, 0.35f); return; }
    } else {
        if (w == W_KNIFE) say(L"Broni zawodowej nie wyrzucisz");
        return;
    }
    lookT = 0;
    selectWeapon(bestGun());
    lastWeapon = W_KNIFE;
    play(S_SLASH, 0.35f);
}

static int wantsDrop(int id, int w)
{
    if (w == DROP_KIT)                       /* w trakcie rozbrajania nic sie nie zmienia */
        return (id == PLAYER ? playerSide : bots[id].side) == SIDE_LIGHT && defuser != id && !(id == PLAYER ? pkit : bots[id].kit);
    if (id != PLAYER) return isPrimary(w) && bots[id].pri < 0;
    if (isNade(w)) return nade[w - W_HE] < NADE_MAX[w - W_HE];
    return isPrimary(w) ? priW < 0 : secW < 0;
}

/* bierze rzecz z ziemi (miejsce na nia musi byc wolne) */
static void takeDrop(int id, int i, int chosen)
{
    Drop d = drops[i];
    drops[i].on = 0;
    if (d.w == DROP_KIT) {
        if (id == PLAYER) {
            wchar_t t[64];
            pkit = 1;
            swprintf(t, 64, L"Podniesiono: %ls", BOMBS[curMap].kit);
            say(t);
            play(S_RELOAD, 0.7f);
        } else {
            bots[id].kit = 1;
            soundAt(bots[id].pos, S_RELOAD, 0.8f, VOICE_RANGE);
        }
        return;
    }
    if (id != PLAYER) {
        int used = WEAP[d.w].mag - d.mag;
        bots[id].pri = d.w;
        bots[id].shots = used > 0 ? used : 0;
        soundAt(bots[id].pos, S_RELOAD, 0.8f, VOICE_RANGE);
        return;
    }
    if (isNade(d.w)) nade[d.w - W_HE]++;
    else {
        if (isPrimary(d.w)) priW = d.w; else secW = d.w;
        mag[d.w] = d.mag; res[d.w] = d.res;
        if (chosen) { if (weapon == d.w) weapon = W_KNIFE; selectWeapon(d.w); }
        else if (!itemOut && !nadeArm && throwT <= 0 && defuser != PLAYER &&
                 (weapon == W_KNIFE || (isPrimary(d.w) && isPistol(weapon)))) selectWeapon(d.w);
    }
    {
        wchar_t t[64];
        swprintf(t, 64, L"Podniesiono: %ls", WEAP[d.w].name);
        say(t);
    }
    play(S_RELOAD, 0.7f);
}

static void updateDrops(float dt)
{
    int i, k;
    for (i = 0; i < MAX_DROPS; i++) {
        Drop *d = &drops[i];
        if (!d->on) continue;
        d->t += dt;
        if (d->t < DROP_FLY) continue;
        /* wlasna wyrzucona rzecz nie wraca sama, dopoki sie od niej nie odejdzie */
        if (!d->armed && (!aliveOf(d->from) || flatDist(posOf(d->from), d->p) > 1.2f)) d->armed = 1;
        for (k = -1; k < nbots; k++) {
            int id = k < 0 ? PLAYER : k;
            if (!aliveOf(id) || stunned(id) || (!d->armed && d->from == id)) continue;
            if (flatDist(posOf(id), d->p) > 0.85f || fabsf(posOf(id).y - d->p.y) > 1.3f || !wantsDrop(id, d->w)) continue;
            takeDrop(id, i, 0);
            break;
        }
    }
}

/* bron w zasiegu reki gracza (tak samo jak przedmioty) */
static int gunNear(void)
{
    int i, best = -1;
    float bd = 1.7f;
    if (pdead || stunned(PLAYER)) return -1;
    for (i = 0; i < MAX_DROPS; i++) {
        float dx, dz, d, ang;
        if (!drops[i].on || drops[i].t < DROP_FLY || fabsf(drops[i].p.y - ppos.y) > 1.3f) continue;
        if (drops[i].w == DROP_KIT && !wantsDrop(PLAYER, DROP_KIT)) continue;    /* nie dla Ciemnych ani drugi */
        dx = drops[i].p.x - ppos.x; dz = drops[i].p.z - ppos.z; d = sqrtf(dx * dx + dz * dz);
        if (d >= bd) continue;
        ang = atan2f(dx, -dz) - yaw;
        while (ang > PI) ang -= 2 * PI;
        while (ang < -PI) ang += 2 * PI;
        if (d > 0.9f && fabsf(ang) > 1.1f) continue;
        best = i; bd = d;
    }
    return best;
}

/* zestaw w zasiegu reki, ktorego ten gracz nie moze wziac (Ciemny albo ma juz wlasny) */
static int kitRefused(void)
{
    int i;
    if (pdead || stunned(PLAYER) || wantsDrop(PLAYER, DROP_KIT) || defuser == PLAYER) return 0;
    for (i = 0; i < MAX_DROPS; i++) {
        float dx, dz, d, ang;
        if (!drops[i].on || drops[i].w != DROP_KIT || drops[i].t < DROP_FLY || fabsf(drops[i].p.y - ppos.y) > 1.3f) continue;
        dx = drops[i].p.x - ppos.x; dz = drops[i].p.z - ppos.z; d = sqrtf(dx * dx + dz * dz);
        if (d >= 1.7f) continue;
        ang = atan2f(dx, -dz) - yaw;
        while (ang > PI) ang -= 2 * PI;
        while (ang < -PI) ang += 2 * PI;
        if (d > 0.9f && fabsf(ang) > 1.1f) continue;
        return 1;
    }
    return 0;
}

static void sayKitRefused(void)
{
    wchar_t t[96];
    if (playerSide == SIDE_LIGHT) swprintf(t, 96, L"Masz już zestaw do rozbrajania");
    else swprintf(t, 96, L"%ls: zestaw do rozbrajania, tylko dla Jasnych", BOMBS[curMap].kit);
    say(t);
}

/* co wezmie E: bron albo przedmiot, to co blizej */
static void reachFor(int *gun, int *item)
{
    *gun = gunNear();
    *item = itemNear();
    if (*gun >= 0 && *item >= 0) {
        if (flatDist(drops[*gun].p, ppos) <= flatDist(ground[*item].p, ppos)) *item = -1;
        else *gun = -1;
    }
}

/* E przy broni: gdy miejsce zajete, stara leci do przodu, a nowa trafia do reki */
static void playerGrabGun(int i)
{
    int w = drops[i].w;
    if (w == DROP_KIT) takeDrop(PLAYER, i, 1);
    else if (isNade(w)) {
        if (!wantsDrop(PLAYER, w)) { say(L"Nie uniesiesz więcej takich granatów"); return; }
        takeDrop(PLAYER, i, 1);
    } else {
        Drop d = drops[i];
        int old = isPrimary(w) ? priW : secW;
        drops[i].on = 0;
        if (old >= 0) {
            tossAhead(old, mag[old], res[old]);
            if (isPrimary(w)) priW = -1; else secW = -1;
            if (weapon == old) weapon = W_KNIFE;
        }
        for (i = 0; i < MAX_DROPS; i++) if (!drops[i].on) break;
        if (i == MAX_DROPS) return;
        drops[i] = d;
        takeDrop(PLAYER, i, 1);
        lastWeapon = W_KNIFE;
    }
}
