/* rzuty.h - podnoszenie i rzucanie przedmiotow, trafienia, przewracanie i dochodzenie do siebie.
 * Wlaczany w strefa.c w czesci "rozgrywka", po walka.h. Zasady sa takie same dla gracza i botow. */

static void bodyLetGo(void);                   /* ciala.h */
static void destReset(void);                   /* niszcz.h */
static int destSweep(V3 p, V3 dir, float len_, float dmg, int from, int pad);
static void bodiesReset(void);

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
    if (id == PLAYER) bodyLetGo();                     /* przewrocony upuszcza niesione ciało */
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
    s->kind = kind; s->yaw = facing; s->t = 0; s->corpse = 0; s->slide = v3(0, 0, 0); s->rise = RISE_T;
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

/* silny wybuch HE (od 1/3 obrazen granatu) przewraca i oglusza: bez dodatkowych obrazen, tak jak po uderzeniu przedmiotem (tekst, losowy czas,
 * w tym czasie mozna oberwac); gracz slyszy wszystko stlumione, az wstanie i jeszcze chwile, zaleznie od obrazen */
static void blastStun(int id, float dmg, V3 o)
{
    V3 p = posOf(id), away = v3(p.x - o.x, 0, p.z - o.z);
    float l = sqrtf(away.x * away.x + away.z * away.z);
    if (!aliveOf(id) || stunned(id)) return;
    away = l > 0.05f ? v3(away.x / l, 0, away.z / l) : v3(0, 0, 0);
    knockDownFrom(id, (int)dmg, v3(0, 0, 0), l > 0.05f ? &away : NULL);
    if (!stunned(id)) return;
    stun[id].dur = 1.9f + frand() * 1.5f + dmg * 0.02f;                /* losowy czas, dluzszy przy mocniejszym wybuchu */
    if (id == PLAYER) {
        deafDur = stun[id].dur + 0.8f + dmg * 0.03f;
        deafT = deafDur;
        say(L"Ogłuszył cię wybuch granatu!");
    }
}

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

/* ------------------------------------------------------------ rozmieszczenie na runde */
static short itemSteps[2][NNODEMAX];           /* ile krokow drogi do kazdego wezla od startu: 0 Ciemni, 1 Jasni */
static unsigned char itemUsed[NNODEMAX];       /* okolica miejsc z poprzedniej rundy */

static void spawnSteps(char from, short *d)
{
    static int q[NNODEMAX];
    int head = 0, tail = 0, i;
    for (i = 0; i < NNODE; i++) {
        d[i] = -1;
        if (i < NC && cellAt(i % MW, i / MW) == from) { int s = spawnNode(i); d[s] = 0; q[tail++] = s; }
    }
    while (head < tail) {
        int c = q[head++];
        for (i = 0; i < 4; i++) {
            int m = navLink[c][i];
            if (m < 0 || d[m] >= 0) continue;
            d[m] = (short)(d[c] + 1);
            q[tail++] = m;
        }
    }
}

/* losowy punkt w polu c: wolny i co najmniej sqrt(gap) m od innych przedmiotow i punktu 'other' */
static int itemSpot(int c, float gap, const V3 *other, V3 *out)
{
    V3 p = nodePos(c);
    int k;
    p.x += (frand() - 0.5f) * 0.8f; p.z += (frand() - 0.5f) * 0.8f;
    p.y = terrainSupport(p, 0.1f, p.y + 0.2f);
    if (overlaps(p, 0.4f)) return 0;
    if (other && (other->x - p.x) * (other->x - p.x) + (other->z - p.z) * (other->z - p.z) < gap) return 0;
    for (k = 0; k < MAX_ITEMS; k++)
        if (ground[k].on && (ground[k].p.x - p.x) * (ground[k].p.x - p.x) + (ground[k].p.z - p.z) * (ground[k].p.z - p.z) < gap) return 0;
    *out = p;
    return 1;
}

static void itemPlace(int kind, int c, V3 p)
{
    int x, z;
    itemToGround(kind, p);
    for (z = c % NC / MW - 1; z <= c % NC / MW + 1; z++)
        for (x = c % NC % MW - 1; x <= c % NC % MW + 1; x++)
            if (x >= 0 && z >= 0 && x < MW && z < MH) itemUsed[z * MW + x] = itemUsed[z * MW + x + NC] = 1;
}

/* Rozklada 'want' przedmiotow w losowych miejscach, nie tam gdzie przed chwila. Ida parami: drugi lezy
   tak daleko od Jasnych jak pierwszy od Ciemnych (i odwrotnie), wiec zadna druzyna nie ma blizej. */
static void itemsScatter(int want)
{
    static const struct { int tol; float gap; int fresh_; } PASS[5] = { { 1, 30, 1 }, { 2, 30, 1 }, { 3, 30, 0 }, { 6, 16, 0 }, { NNODEMAX, 1, 0 } };
    static int cand[NNODEMAX];
    unsigned char prev[NNODEMAX];
    int n = 0, i, j, pass, pairs = want / 2, odd = want & 1, kind = rand() % ITEM_KINDS;
    const short *a = itemSteps[0], *b = itemSteps[1];
    memcpy(prev, itemUsed, sizeof(prev));
    memset(itemUsed, 0, sizeof(itemUsed));
    spawnSteps('T', itemSteps[0]);
    spawnSteps('J', itemSteps[1]);
    for (i = 0; i < NNODE; i++) {
        char c = navFree[i] ? cellAt(i % NC % MW, i % NC / MW) : '#';
        if ((c == '.' || c == ',') && a[i] >= 0 && b[i] >= 0) cand[n++] = i;
    }
    for (i = n - 1; i > 0; i--) { int k = rand() % (i + 1), t = cand[i]; cand[i] = cand[k]; cand[k] = t; }
    for (pass = 0; pass < 5; pass++) {
        for (i = 0; i < n && pairs > 0; i++) {
            int p = cand[i];
            V3 at, to;
            if ((PASS[pass].fresh_ && prev[p]) || !itemSpot(p, PASS[pass].gap, NULL, &at)) continue;
            for (j = 0; j < n; j++) {
                int q = cand[j];
                if (q == p || (PASS[pass].fresh_ && prev[q]) || abs(a[q] - b[p]) > PASS[pass].tol || abs(b[q] - a[p]) > PASS[pass].tol) continue;
                if (!itemSpot(q, PASS[pass].gap, &at, &to)) continue;
                itemPlace(kind % ITEM_KINDS, p, at);
                itemPlace(kind % ITEM_KINDS, q, to);        /* w parze ten sam rodzaj */
                kind++; pairs--;
                break;
            }
        }
        for (i = 0; i < n && odd; i++) {                    /* nieparzysty lezy posrodku */
            int p = cand[i];
            V3 at;
            if ((PASS[pass].fresh_ && prev[p]) || abs(a[p] - b[p]) > PASS[pass].tol || !itemSpot(p, PASS[pass].gap, NULL, &at)) continue;
            itemPlace(kind % ITEM_KINDS, p, at);
            odd = 0;
        }
    }
}

/* nowa runda: wszyscy stoja i maja puste rece. Na mapie nigdy nie ma wiecej niz ITEMS_PER_ROUND przedmiotow:
   te przeniesione w rekach z poprzedniej rundy (carried) tez sie licza. W trakcie rundy zaden nie przybywa. */
static void itemsReset(int carried)
{
    int i;
    memset(ground, 0, sizeof(ground));
    memset(thrown, 0, sizeof(thrown));
    memset(stun, 0, sizeof(stun));
    woundsReset();
    memset(melee, 0, sizeof(melee));
    memset(hands, 0, sizeof(hands));
    for (i = 0; i <= MAX_BOTS; i++) { hands[i].held = hands[i].want = -1; hands[i].keen = frand() < 0.6f; }
    itemOut = itemArm = 0;
    bodiesReset();
    pickT = tossT = noteT = praiseT = 0;
    destReset();
    itemsScatter(carried < ITEMS_PER_ROUND ? ITEMS_PER_ROUND - carried : 0);
}

/* nigdy dwoch przedmiotow w jednym miejscu: spadajacy, rzucony czy odlozony laduje obok lezacego */
#define ITEM_APART 0.9f
static int itemThere(V3 p)
{
    int k;
    for (k = 0; k < MAX_ITEMS; k++)
        if (ground[k].on && fabsf(ground[k].p.y - p.y) < 1.0f &&
            (ground[k].p.x - p.x) * (ground[k].p.x - p.x) + (ground[k].p.z - p.z) * (ground[k].p.z - p.z) < ITEM_APART * ITEM_APART) return 1;
    return 0;
}

static void itemLay(int kind, V3 p)
{
    float r;
    int a;
    if (itemThere(p))
        for (r = ITEM_APART; r <= 8.0f; r += 0.45f)
            for (a = 0; a < 12; a++) {
                float an = a * PI / 6 + r;
                V3 q = v3(p.x + sinf(an) * r, p.y, p.z + cosf(an) * r);
                if (q.x < 0 || q.z < 0 || q.x > MW * CELL || q.z > MH * CELL) continue;
                if (q.y > 0.05f && !solidAt(v3(q.x, q.y - 0.1f, q.z))) q.y = pointFloor(q);       /* obok skrzyni: na ziemie */
                if (overlaps(q, 0.4f) || itemThere(q) || !visible(add(p, v3(0, 0.5f, 0)), add(q, v3(0, 0.5f, 0)))) continue;
                itemToGround(kind, q);
                return;
            }
    itemToGround(kind, p);
}

/* ------------------------------------------------------------ rzut i lot */
/* mnoznik predkosci rzutu przedmiotu wg trybu (1 mocno, 2 slabo, 3 srednio); 2.8.2: referencyjny zasieg o 33% mniejszy niz w 2.8.1 (tam 1,42), wartosci dobrane pomiarem. Ciala (ciala.h) bez zmian */
static float ITEM_THROW_K[4] = { 1.0f, 1.06f, 0.96f, 1.03f };    /* [tryb]: 1 mocno, 2 slabo, 3 srednio */
static float throwSpeed(int kind)
{
    float s = 17.0f - itemDef(kind)->kg;
    return (s < 9.0f ? 9.0f : s);
}

static void launch(int kind, int from, V3 start, V3 vel)
{
    int i;
    for (i = 0; i < MAX_ITEMS; i++) if (!thrown[i].live) break;
    if (i == MAX_ITEMS) { itemLay(kind, v3(start.x, pointFloor(start), start.z)); return; }
    thrown[i].live = 1; thrown[i].hot = 1; thrown[i].bounces = thrown[i].dhit = 0;
    thrown[i].kind = kind; thrown[i].from = from;
    thrown[i].p = start; thrown[i].v = vel;
    thrown[i].spin = 0; thrown[i].age = 0; thrown[i].safe = start;
}

static void itemHit(int victim, ThrownItem *it, V3 at)
{
    const ItemDef *d = itemDef(it->kind);
    int dmg = itemDamage(d), from = it->from, mate;
    if (it->bounces > 0 || it->dhit > 0) dmg = dmg * 3 / 4 > 1 ? dmg * 3 / 4 : 1;       /* po odbiciu uderza słabiej, ale wciąż rani */
    if (victim == PLAYER) {
        V3 src = posOf(from);
        dmgFlash = 0.4f;
        hurtFrom(src, (float)dmg, from);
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
    thrownName = d->name; thrownDef = d;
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

/* gdzie postawic przedmiot, jesli lezalby w scianie albo na jej szczycie (nieosiagalnie): najblizsze wolne miejsce na ziemi */
static V3 itemFreeSpot(V3 p)
{
    int r, a;
    V3 q = v3(p.x, pointFloor(p), p.z);
    if (!overlaps(q, 0.3f)) return q;
    for (r = 1; r <= 100; r++)
        for (a = 0; a < 16; a++) {
            V3 c = v3(p.x + cosf(a * PI / 8) * r * 0.4f, 0, p.z + sinf(a * PI / 8) * r * 0.4f);
            if (c.x < 0.5f || c.z < 0.5f || c.x > MW * CELL - 0.5f || c.z > MH * CELL - 0.5f) continue;
            c.y = pointFloor(c);
            if (!overlaps(c, 0.3f)) return c;
        }
    return q;
}

static int insideWall(V3 p)
{
    int i;
    for (i = 0; i < nbox; i++) {
        const Box *b = &boxes[i];
        if (b->tex == 0 && p.x > b->mn.x && p.x < b->mx.x && p.y > b->mn.y && p.y < b->mx.y && p.z > b->mn.z && p.z < b->mx.z) return 1;
    }
    return 0;
}

/* czy punkt jest tuz nad szczytem sciany (bryla tex 0)? wtedy zwraca kierunek w strone najblizszej krawedzi */
static int onWallTop(V3 p, V3 *out)
{
    int i;
    for (i = 0; i < nbox; i++) {
        const Box *b = &boxes[i];
        float dl, dr, df, db, m;
        if (b->tex != 0 || p.x < b->mn.x || p.x > b->mx.x || p.z < b->mn.z || p.z > b->mx.z || fabsf(p.y - b->mx.y) > 0.3f) continue;
        dl = p.x - b->mn.x; dr = b->mx.x - p.x; df = p.z - b->mn.z; db = b->mx.z - p.z;
        m = dl; *out = v3(-1, 0, 0);
        if (dr < m) { m = dr; *out = v3(1, 0, 0); }
        if (df < m) { m = df; *out = v3(0, 0, -1); }
        if (db < m) { m = db; *out = v3(0, 0, 1); }
        return 1;
    }
    return 0;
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
        int resting = 0, nsub;
        if (!it->live) continue;
        it->age += dt;
        {   /* szybki przedmiot nie moze przeskoczyc cienkiej przeszkody (np. skrzydla drzwi): krok najwyzej ok. 4 cm, takze przy skoku czasu klatki */
            float sp0 = len(it->v) * dt / 0.04f;
            nsub = sp0 > 4.0f ? (sp0 > 40.0f ? 40 : (int)sp0 + 1) : 4;
        }
        for (k = 0; k < nsub; k++) {
            float h = dt / nsub, speed;
            V3 p;
            it->v.y -= 14.0f * h;
            speed = len(it->v);
            if (it->hot && speed > 3.5f && h > 0) {
                int victim = itemTouches(it, mul(it->v, 1.0f / speed), speed * h);
                if (victim < 0 && it->dhit == 0) {                 /* rekwizyt rozbija raz; odbity przedmiot leci dalej i może jeszcze kogoś trafić */
                    const ItemDef *def = itemDef(it->kind);
                    if (destSweep(it->p, mul(it->v, 1.0f / speed), speed * h, (float)itemDamage(def) + def->kg * 6.0f, it->from, 0) >= 0) {
                        it->dhit++;
                        it->v = v3(it->v.x * -0.25f, 1.6f, it->v.z * -0.25f);
                    }
                }
                if (victim >= 0) {
                    it->hot = 0;
                    itemHit(victim, it, it->p);
                    it->v = v3(it->v.x * -0.12f, 1.5f, it->v.z * -0.12f);
                }
            }
            p = it->p; p.x += it->v.x * h;
            if (solidAt(p)) { it->v.x *= -0.30f; it->bounces++; soundAt(it->p, S_CLICK, 0.5f, VOICE_RANGE); } else it->p.x = p.x;
            p = it->p; p.z += it->v.z * h;
            if (solidAt(p)) { it->v.z *= -0.30f; it->bounces++; soundAt(it->p, S_CLICK, 0.5f, VOICE_RANGE); } else it->p.z = p.z;
            p = it->p; p.y += it->v.y * h;
            if (p.y < 0.08f || terrainPoint(v3(p.x, p.y - 0.08f, p.z)) || solidAt(p)) {
                if (it->v.y < -2.5f) soundAt(it->p, S_THUD, 0.35f, VOICE_RANGE);
                if (fabsf(it->v.y) < 1.6f && it->v.y <= 0) resting = 1;        /* od sufitu nie zostaje w powietrzu */
                it->v.y *= -0.25f;
                it->v.x *= 0.60f; it->v.z *= 0.60f;
                it->bounces++;                                                   /* wciąż rani, dopóki leci dość szybko (hot gaśnie po trafieniu) */
                if (resting) {                                                   /* na szczycie sciany nie zostaje: stacza sie ku krawedzi */
                    V3 out;
                    if (onWallTop(it->p, &out)) { resting = 0; it->v = v3(out.x * 4.0f, 1.0f, out.z * 4.0f); }
                }
            } else it->p.y = p.y;
        }
        if (solidAt(it->p)) { it->p = it->safe; it->v = mul(it->v, 0.3f); }               /* wciaz w scianie (zamknieta bryla, drzwi): wroc na ostatnie dobre miejsce */
        else it->safe = it->p;
        it->spin += dt * len(it->v) * 70;
        if ((resting && len(it->v) < 1.5f) || it->age > 6.0f) {
            V3 p = it->p;
            p.y -= 0.08f;
            if (p.y < 0 || !solidAt(v3(p.x, p.y - 0.05f, p.z))) p.y = pointFloor(it->p);
            { V3 q; if (onWallTop(p, &q) || insideWall(add(p, v3(0, 0.1f, 0)))) p = itemFreeSpot(p); }
            it->live = 0;
            itemLay(it->kind, p);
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
    noteT = 2.2f; noteTook = 0;             /* wyjety z kieszeni: te same statystyki co po podniesieniu */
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
    int old = hands[PLAYER].held, kind = ground[g].kind;
    if (old >= 0) {                                 /* rece sa jedne: poprzedni odkladasz za siebie */
        V3 q = v3(ppos.x - sinf(yaw) * 0.9f, ppos.y, ppos.z + cosf(yaw) * 0.9f);
        if (overlaps(q, 0.4f)) q = ppos;
        itemLay(old, q);                            /* podnoszony jeszcze lezy, wiec nie trafi na jego miejsce */
    }
    hands[PLAYER].held = kind;
    ground[g].on = 0;
    itemOut = 0;
    takeOutItem();
    pickT = PICK_ANIM;
    noteT = 2.2f; noteTook = 1;
    play(S_CLICK, 0.8f);
    play(S_BUY, 0.35f);
}

static void playerDropItem(void)
{
    V3 q = v3(ppos.x + sinf(yaw) * 0.9f, ppos.y, ppos.z - cosf(yaw) * 0.9f);
    if (hands[PLAYER].held < 0) return;
    if (overlaps(q, 0.4f)) q = ppos;
    itemLay(hands[PLAYER].held, q);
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
    launch(kind, PLAYER, start, mul(d, (mode == 2 ? 7.5f : mode == 3 ? throwSpeed(kind) : throwSpeed(kind) * THROW_FAR) * ITEM_THROW_K[mode] * throwBoost(1)));
    hands[PLAYER].held = -1;
    itemOut = itemArm = 0;
    tossT = TOSS_ANIM;
    deployT = 0.3f;
    shootCool = 0.45f;
    play(S_SLASH, 0.7f);
}
