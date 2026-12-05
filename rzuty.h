/* rzuty.h - podnoszenie i rzucanie przedmiotow, trafienia, przewracanie i dochodzenie do siebie.
 * Wlaczany w strefa.c w czesci "rozgrywka", po walka.h. Zasady sa takie same dla gracza i botow. */

static float actorYaw(int id) { return id == PLAYER ? yaw : bots[id].yaw; }

/* w co celowac: srodek tulowia stojacego albo lezacego */
static V3 bodyAim(int id, float standY)
{
    V3 p = posOf(id);
    if (lieness(id) > 0.5f) return add(add(p, mul(fallDir(stun[id].kind, stun[id].yaw), 1.15f)), v3(0, 0.25f, 0));
    return add(p, v3(0, standY, 0));
}

/* trafienie w lezacego: nogi, tulow, glowa wzdluz kierunku upadku; *best i *group jak w rayActors */
static int rayLying(int id, V3 o, V3 d, float *best, int *group)
{
    static const float AT[3] = { 0.45f, 1.18f, 1.66f }, HALF[3] = { 0.36f, 0.32f, 0.20f };
    static const int GROUP[3] = { HG_LEGS, HG_CHEST, HG_HEAD };
    V3 p = posOf(id), dir = fallDir(stun[id].kind, stun[id].yaw);
    int k, hit = 0;
    for (k = 0; k < 3; k++) {
        V3 c = add(p, mul(dir, AT[k]));
        float t = rayBox(o, d, v3(c.x - HALF[k], p.y, c.z - HALF[k]), v3(c.x + HALF[k], p.y + 0.45f, c.z + HALF[k]));
        if (t >= 0 && t < *best) { *best = t; *group = GROUP[k]; hit = 1; }
    }
    return hit;
}

/* upadek: rodzaj losowy, ale taki, przy ktorym cialo nie wejdzie w sciane; off: o ile jeszcze sie przesunie;
 * toward != NULL: z mozliwych wybiera ten, ktory najbardziej leci w te strone */
static void knockDownFrom(int id, int dmg, V3 off, const V3 *toward)
{
    int kinds[FALL_COUNT], n = 0, k, kind;
    Stun *s = &stun[id];
    float facing = actorYaw(id);
    V3 from = add(add(posOf(id), off), v3(0, 0.4f, 0));
    if (!aliveOf(id) || stunned(id)) return;
    for (k = 0; k < FALL_COUNT; k++)
        if ((toward || k != fallLast) && rayWorld(from, fallDir(k, facing), 2.0f) >= 1.85f) kinds[n++] = k;
    if (toward && n) {
        float top = -2.0f;
        int m = 0;
        for (k = 0; k < n; k++) { V3 d = fallDir(kinds[k], facing); float v = d.x * toward->x + d.z * toward->z; if (v > top) top = v; }
        for (k = 0; k < n; k++) { V3 d = fallDir(kinds[k], facing); if (d.x * toward->x + d.z * toward->z > top - 0.05f) kinds[m++] = kinds[k]; }
        n = m;
    }
    kind = n ? kinds[rand() % n] : FALL_KNEES;
    fallLast = kind;
    s->kind = kind; s->yaw = facing; s->t = 0; s->corpse = 0; s->slide = v3(0, 0, 0);
    melee[id].act = ML_NONE;
    s->dur = 1.7f + dmg * 0.018f;                      /* mocniejsze trafienie: dluzsze dochodzenie do siebie */
    hands[id].pick = hands[id].wind = hands[id].seen = 0;
    hands[id].want = -1;
    if (defuser == id) { defuser = -1; defuseT = 0; }
    if (bombCarrier == id) plantT = 0;
    if (id == PLAYER) {
        itemArm = nadeArm = 0;
        reloadT = swingT = 0;
        zoom = rezoom = 0;
        pickT = tossT = 0;
        buyMenu = BM_CLOSED;
        recoilReset();
        knifeReset(&knife);
    } else {
        Bot *b = &bots[id];
        b->react = 0; b->target = -1; b->hide = 0; b->strafe = 0; b->burst = 0; b->flash = 0; b->running = 0; b->vel = v3(0, 0, 0); b->turnV = 0; b->aimYaw = b->yaw; b->lost = 0;
    }
}

static void knockDown(int id, int dmg) { knockDownFrom(id, dmg, v3(0, 0, 0), NULL); }

/* atakujacy barkiem laduje na boku (w poprzek ataku, zeby nie lezec na ofierze) i musi wstac */
static void knockDownAside(int id, float downFor)
{
    V3 from = add(posOf(id), v3(0, 0.4f, 0));
    float facing = actorYaw(id);
    int left, right;
    if (!aliveOf(id) || stunned(id)) return;
    knockDownFrom(id, 0, v3(0, 0, 0), NULL);
    left = rayWorld(from, fallDir(FALL_LEFT, facing), 2.0f) >= 1.85f;
    right = rayWorld(from, fallDir(FALL_RIGHT, facing), 2.0f) >= 1.85f;
    stun[id].kind = left && (!right || rand() & 1) ? FALL_LEFT : right ? FALL_RIGHT : FALL_BACK;
    stun[id].dur = downFor;
}

static void updateStuns(float dt)
{
    int id;
    for (id = 0; id <= MAX_BOTS; id++) {
        Stun *s = &stun[id];
        float before = s->t;
        if (s->dur <= 0 || !aliveOf(id)) continue;
        s->t += dt;
        if (before < FALL_T && s->t >= FALL_T) {       /* cialo uderza o ziemie */
            if (id == PLAYER) play(S_THUD, 0.8f);
            else soundAt(posOf(id), S_THUD, 0.8f, VOICE_RANGE);
        }
        if (s->t >= s->dur) {
            s->dur = 0;
            if (id == PLAYER) { deployT = 0.3f; if (shootCool < 0.3f) shootCool = 0.3f; }
        }
    }
}

/* nowa runda: przedmioty w losowych miejscach, wszyscy stoja i maja puste rece */
static void itemsReset(void)
{
    int i, tries, n = 0;
    memset(ground, 0, sizeof(ground));
    memset(thrown, 0, sizeof(thrown));
    memset(stun, 0, sizeof(stun));
    woundsReset();
    memset(melee, 0, sizeof(melee));
    memset(hands, 0, sizeof(hands));
    for (i = 0; i <= MAX_BOTS; i++) { hands[i].held = hands[i].want = -1; hands[i].keen = frand() < 0.6f; }
    itemOut = itemArm = 0;
    pickT = tossT = noteT = praiseT = 0;
    for (tries = 0; tries < 4000 && n < ITEMS_PER_ROUND; tries++) {
        int x = 1 + rand() % (MW - 2), z = 1 + rand() % (MH - 2), k, taken = 0;
        char c = cellAt(x, z);
        V3 p;
        if (c != '.' && c != ',') continue;
        p = v3((x + 0.5f) * CELL + (frand() - 0.5f) * 0.8f, 0, (z + 0.5f) * CELL + (frand() - 0.5f) * 0.8f);
        if (overlaps(p, 0.4f)) continue;
        for (k = 0; k < MAX_ITEMS; k++)
            if (ground[k].on && (ground[k].p.x - p.x) * (ground[k].p.x - p.x) + (ground[k].p.z - p.z) * (ground[k].p.z - p.z) < 30.0f) taken = 1;
        if (taken) continue;
        itemToGround(n % ITEM_KINDS, p);
        n++;
    }
}

/* ------------------------------------------------------------ rzut i lot */
static float throwSpeed(int kind)
{
    float s = 17.0f - itemDef(kind)->kg;
    return s < 9.0f ? 9.0f : s;
}

static void launch(int kind, int from, V3 start, V3 vel)
{
    int i;
    for (i = 0; i < MAX_ITEMS; i++) if (!thrown[i].live) break;
    if (i == MAX_ITEMS) { itemToGround(kind, v3(start.x, 0, start.z)); return; }
    thrown[i].live = 1; thrown[i].hot = 1;
    thrown[i].kind = kind; thrown[i].from = from;
    thrown[i].p = start; thrown[i].v = vel;
    thrown[i].spin = 0; thrown[i].age = 0;
}

static void itemHit(int victim, ThrownItem *it, V3 at)
{
    const ItemDef *d = itemDef(it->kind);
    int dmg = itemDamage(d), from = it->from, mate;
    if (victim == PLAYER) {
        V3 src = posOf(from);
        dmgFlash = 0.4f;
        hitFromYaw = atan2f(src.x - ppos.x, -(src.z - ppos.z));
        play(S_HURT, 0.7f);
        play(S_THUD, 1.0f);
    } else soundAt(at, S_THUD, 1.0f, VOICE_RANGE);
    mate = from == PLAYER && bots[victim].side == playerSide;
    if (from == PLAYER) {
        hitMark = 0.15f;
        if (mate) {
            swprintf(hitText, 64, L"-%d  %ls  SWÓJ!", dmg, d->name);
            hitT = 1.6f;
            play(S_HIT, 0.5f);
        }
    }
    spawnParts(at, 0.95f, 0.85f, 0.4f, 10);
    if (d->sharp >= 2) spawnParts(at, 0.8f, 0.1f, 0.1f, 8);
    thrownName = d->name;
    {
        V3 way = len(it->v) > 0.1f ? norm(it->v) : norm(sub(add(posOf(victim), v3(0, 1.0f, 0)), posOf(from)));
        woundHit(victim, sub(at, mul(way, 0.8f)), way, -1, (float)dmg, d->sharp >= 2 ? WK_CUT : WK_BLUNT);
    }
    knockDown(victim, dmg);
    applyDamage(victim, (float)dmg, from, W_THROWN, 0);
    cryOut(victim);                                   /* krzyk (tylko gdy przezyl) */
    if (from == PLAYER && !mate) {                    /* pochwala: fanfarka z brawami i okienko z przedmiotem */
        praiseKind = it->kind;
        praiseKill = !aliveOf(victim);
        praiseT = PRAISE_TIME;
        hitT = 0;
        play(praiseKill || dmg >= 60 ? S_BRAVO : S_PRAISE, 0.9f);
    }
}

/* kogo przedmiot trafia na odcinku p -> p + dir * len (nie rzucajacego) */
static int itemTouches(const ThrownItem *it, V3 dir, float len_)
{
    int k, found = -1;
    float best = len_;
    for (k = 0; k <= nbots; k++) {
        int id = k == nbots ? PLAYER : k, group;
        V3 p;
        float t, top;
        if (id == it->from || !aliveOf(id)) continue;
        if (lieness(id) > 0.5f) {
            if (rayLying(id, it->p, dir, &best, &group)) found = id;
            continue;
        }
        p = posOf(id);
        top = id == PLAYER ? eye + 0.2f : 1.86f;
        t = rayBox(it->p, dir, v3(p.x - 0.40f, p.y, p.z - 0.40f), v3(p.x + 0.40f, p.y + top, p.z + 0.40f));
        if (t >= 0 && t <= best) { best = t; found = id; }
    }
    return found;
}

static void updateItems(float dt)
{
    int i, k;
    updateStuns(dt);
    if (pickT > 0) pickT -= dt;
    if (tossT > 0) tossT -= dt;
    if (noteT > 0) noteT -= dt;
    for (i = 0; i < MAX_ITEMS; i++) {
        ThrownItem *it = &thrown[i];
        int resting = 0;
        if (!it->live) continue;
        it->age += dt;
        for (k = 0; k < 4; k++) {
            float h = dt / 4, speed;
            V3 p;
            it->v.y -= 14.0f * h;
            speed = len(it->v);
            if (it->hot && speed > 3.5f && h > 0) {
                int victim = itemTouches(it, mul(it->v, 1.0f / speed), speed * h);
                if (victim >= 0) {
                    it->hot = 0;
                    itemHit(victim, it, it->p);
                    it->v = v3(it->v.x * -0.12f, 1.5f, it->v.z * -0.12f);
                }
            }
            p = it->p; p.x += it->v.x * h;
            if (solidAt(p)) { it->v.x *= -0.30f; play(S_CLICK, loudness(it->p, VOICE_RANGE) * 0.5f); } else it->p.x = p.x;
            p = it->p; p.z += it->v.z * h;
            if (solidAt(p)) { it->v.z *= -0.30f; play(S_CLICK, loudness(it->p, VOICE_RANGE) * 0.5f); } else it->p.z = p.z;
            p = it->p; p.y += it->v.y * h;
            if (p.y < 0.08f || solidAt(p)) {
                if (it->v.y < -2.5f) soundAt(it->p, S_THUD, 0.35f, VOICE_RANGE);
                if (fabsf(it->v.y) < 1.6f && it->v.y <= 0) resting = 1;        /* od sufitu nie zostaje w powietrzu */
                it->v.y *= -0.25f;
                it->v.x *= 0.60f; it->v.z *= 0.60f;
                it->hot = 0;
            } else it->p.y = p.y;
        }
        it->spin += dt * len(it->v) * 70;
        if ((resting && len(it->v) < 1.5f) || it->age > 6.0f) {
            V3 p = it->p;
            p.y -= 0.08f;
            if (p.y < 0 || !solidAt(v3(p.x, p.y - 0.05f, p.z))) p.y = 0;
            it->live = 0;
            itemToGround(it->kind, p);
        }
    }
}

/* ------------------------------------------------------------ gracz */
/* lezacy przedmiot w zasiegu reki: przed graczem albo pod nogami */
static int itemNear(void)
{
    int i, best = -1;
    float bd = 1.7f;
    if (pdead || stunned(PLAYER)) return -1;
    for (i = 0; i < MAX_ITEMS; i++) {
        float dx, dz, d, ang;
        if (!ground[i].on || fabsf(ground[i].p.y - ppos.y) > 1.3f) continue;
        dx = ground[i].p.x - ppos.x; dz = ground[i].p.z - ppos.z; d = sqrtf(dx * dx + dz * dz);
        if (d >= bd) continue;
        ang = atan2f(dx, -dz) - yaw;
        while (ang > PI) ang -= 2 * PI;
        while (ang < -PI) ang += 2 * PI;
        if (d > 0.9f && fabsf(ang) > 1.1f) continue;
        best = i; bd = d;
    }
    return best;
}

static void takeOutItem(void)
{
    if (hands[PLAYER].held < 0 || itemOut) return;
    itemOut = 1;
    itemArm = nadeArm = 0;
    reloadT = swingT = 0;
    zoom = rezoom = 0;
    recoilReset();
    deployT = 0.3f;
}

static void putAwayItem(void)
{
    if (!itemOut) return;
    itemOut = itemArm = 0;
    deployT = 0.3f;
    if (shootCool < 0.3f) shootCool = 0.3f;
}

static void playerPickup(int g)
{
    int old = hands[PLAYER].held;
    V3 at = ground[g].p;
    hands[PLAYER].held = ground[g].kind;
    ground[g].on = 0;
    if (old >= 0) itemToGround(old, at);            /* rece sa jedne: poprzedni zostaje na ziemi */
    itemOut = 0;
    takeOutItem();
    pickT = PICK_ANIM;
    noteT = 2.2f;
    play(S_CLICK, 0.8f);
    play(S_BUY, 0.35f);
}

static void playerDropItem(void)
{
    V3 q = v3(ppos.x + sinf(yaw) * 0.9f, ppos.y, ppos.z - cosf(yaw) * 0.9f);
    if (hands[PLAYER].held < 0) return;
    if (overlaps(q, 0.4f)) q = ppos;
    itemToGround(hands[PLAYER].held, q);
    hands[PLAYER].held = -1;
    putAwayItem();
    play(S_CLICK, 0.5f);
}

static void playerThrow(int mode)        /* 1 mocno, 2 slabo, 3 srednio */
{
    V3 d = dirFrom(yaw, clampf(pitch + (mode == 2 ? 0.05f : 0.09f), -1.5f, 1.5f));
    V3 eyes = add(ppos, v3(0, eye - 0.1f, 0)), start = add(eyes, mul(d, 0.35f));
    int kind = hands[PLAYER].held;
    if (kind < 0) return;
    if (solidAt(start)) start = eyes;
    launch(kind, PLAYER, start, mul(d, mode == 2 ? 7.5f : mode == 3 ? throwSpeed(kind) : throwSpeed(kind) * THROW_FAR));
    hands[PLAYER].held = -1;
    itemOut = itemArm = 0;
    tossT = TOSS_ANIM;
    deployT = 0.3f;
    shootCool = 0.45f;
    play(S_SLASH, 0.7f);
}
