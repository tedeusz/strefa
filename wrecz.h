/* wrecz.h - popchniecie, atak barkiem i kopniak w lezacego (wzor: GTA). Te same zasady dla gracza i botow,
 * swoich i obcych. Wlaczany w strefa.c po moveBot, przed boty.h. */

#define SHOVE_REACH 1.35f           /* zasieg reki (miedzy srodkami postaci) */
#define TACKLE_REACH 3.4f           /* najdalej, skad mozna ruszyc barkiem */
#define KICK_REACH 1.25f            /* od stop kopiacego do ciala lezacego */
#define SHOVE_T 0.36f
#define SHOVE_AT 0.12f
#define LUNGE_T 0.34f
#define LUNGE_SPEED 9.0f
#define LUNGE_STOP 0.80f            /* tyle przed ofiara atakujacy sie zatrzymuje */
#define KICK_T 0.46f
#define KICK_AT 0.20f
#define KICK_EVERY 1.0f             /* nie czesciej niz jeden kopniak na sekunde */
#define ITEM_REACH 1.80f            /* z tak bliska bot z pustym magazynkiem bije przedmiotem zawodu */
#define ITEM_T 0.55f
#define ITEM_AT 0.26f
#define SHOVE_PUSH 1.20f            /* o tyle odlatuje popchniety... */
#define TACKLE_PUSH 1.90f           /* ...i potraktowany barkiem */
#define TACKLE_DOWN (FALL_T + 0.10f + RISE_T)       /* atakujacy po nieudanym barku: pada na bok i wstaje */
#define TACKLE_UP (2.0f / 3.0f)     /* po trafieniu lezy o jedna trzecia krocej niz ofiara... */
#define TACKLE_RISE 0.50f           /* ...i zrywa sie szybciej, zeby zdazyc kopnac */

static int meleeRoll(void) { return 10 + rand() % 11; }                 /* 10-20 */
static int meleeBusy(int id) { return melee[id].act != ML_NONE; }

static V3 flatDir(V3 a, V3 b)
{
    V3 d = v3(b.x - a.x, 0, b.z - a.z);
    float l = sqrtf(d.x * d.x + d.z * d.z);
    return l > 0.001f ? mul(d, 1.0f / l) : v3(0, 0, -1);
}

static float flatLen(V3 a, V3 b) { float dx = a.x - b.x, dz = a.z - b.z; return sqrtf(dx * dx + dz * dz); }

/* odleglosc w poziomie od punktu p do ciala: stojacy to punkt, lezacy ciagnie sie od stop do glowy */
static float bodyDist(int id, V3 p, V3 *nearest)
{
    static const float AT[4] = { 0.0f, 0.55f, 1.15f, 1.65f };
    V3 base = posOf(id), best = base;
    float bd = flatLen(base, p);
    int k;
    if (lieness(id) > 0.5f) {
        V3 dir = fallDir(stun[id].kind, stun[id].yaw);
        for (k = 1; k < 4; k++) {
            V3 q = add(base, mul(dir, AT[k]));
            float d = flatLen(q, p);
            if (d < bd) { bd = d; best = q; }
        }
    }
    if (nearest) *nearest = best;
    return bd;
}

static float facingDot(float facing, V3 dir) { return sinf(facing) * dir.x - cosf(facing) * dir.z; }

static int reachable(V3 a, V3 b)
{
    return fabsf(a.y - b.y) < 0.9f && visible(add(a, v3(0, 1.1f, 0)), add(b, v3(0, 1.1f, 0))) &&
           visible(add(a, v3(0, 0.5f, 0)), add(b, v3(0, 0.5f, 0)));
}

/* przesuwa postac w poziomie, jesli nie wejdzie w przeszkode */
static void meleeShift(int id, V3 d)
{
    if (id == PLAYER) {
        float h = eye < 1.3f || stunned(PLAYER) ? 1.2f : 1.8f;
        V3 p = ppos;
        p.x += d.x;
        stepUp(&p);
        if (!overlaps(p, h)) { ppos.x = p.x; ppos.y = p.y; }
        p = ppos;
        p.z += d.z;
        stepUp(&p);
        if (!overlaps(p, h)) { ppos.z = p.z; ppos.y = p.y; }
    } else moveBot(&bots[id], d.x, d.z);
}

/* jak daleko da sie kogos pchnac w strone dir; *wall = 1, gdy po drodze jest sciana albo trwala budowla */
static float pushPath(int id, V3 dir, float dist, int *wall)
{
    V3 p0 = posOf(id);
    float s, got = 0;
    *wall = 0;
    for (s = 0.1f; s <= dist + 0.001f; s += 0.1f) {
        V3 p = add(p0, mul(dir, s));
        stepUp(&p);
        if (overlaps(p, 1.2f)) { *wall = 1; break; }
        if (!walkable((int)(p.x / CELL), (int)(p.z / CELL))) break;
        got = s;
    }
    return got;
}

/* co mozna zrobic: kopniak w lezacego, atak barkiem (w ruchu w jego strone) albo popchniecie.
 * move: kierunek biegu (NULL, gdy stoi albo skrada sie). enemyOnly: boty nie zaczepiaja swoich. */
static int meleeOption(int id, float facing, const V3 *move, int *victim, int enemyOnly)
{
    V3 me = posOf(id);
    float best;
    int k, act = ML_NONE;
    if (!aliveOf(id) || stunned(id) || phase == PH_FREEZE) return ML_NONE;
    best = KICK_REACH;
    for (k = 0; k <= MAX_BOTS; k++) {                       /* lezacy pod nogami */
        V3 near_;
        float d;
        if (k == id || (k != PLAYER && k >= nbots) || !aliveOf(k) || !stunned(k) || lieness(k) < 0.5f) continue;
        if (enemyOnly && sideOf(k) == sideOf(id)) continue;
        d = bodyDist(k, me, &near_);
        if (d > best || (d > 0.25f && facingDot(facing, flatDir(me, near_)) < 0.35f) || !reachable(me, posOf(k))) continue;
        best = d; *victim = k; act = ML_KICK;
    }
    if (act) return act;
    if (move) {
        best = TACKLE_REACH;
        for (k = 0; k <= MAX_BOTS; k++) {
            float d;
            if (k == id || (k != PLAYER && k >= nbots) || !aliveOf(k) || stunned(k)) continue;
            if (enemyOnly && sideOf(k) == sideOf(id)) continue;
            d = flatLen(me, posOf(k));
            if (d > best || d < 0.9f || facingDot(atan2f(move->x, -move->z), flatDir(me, posOf(k))) < 0.85f || !reachable(me, posOf(k))) continue;
            best = d; *victim = k; act = ML_LUNGE;
        }
        if (act) return act;
    }
    best = SHOVE_REACH;
    for (k = 0; k <= MAX_BOTS; k++) {
        float d;
        if (k == id || (k != PLAYER && k >= nbots) || !aliveOf(k) || stunned(k)) continue;
        if (enemyOnly && sideOf(k) == sideOf(id)) continue;
        d = flatLen(me, posOf(k));
        if (d > best || facingDot(facing, flatDir(me, posOf(k))) < 0.72f || !reachable(me, posOf(k))) continue;
        best = d; *victim = k; act = ML_SHOVE;
    }
    return act;
}

static void meleeStart(int id, int act, int victim)
{
    Melee *m = &melee[id];
    m->act = act; m->victim = victim; m->t = 0; m->done = 0;
    m->cool = act == ML_KICK ? KICK_EVERY : act == ML_SHOVE ? 0.9f : 1.2f;
    if (id == PLAYER) {
        if (act == ML_LUNGE) yaw = atan2f(posOf(victim).x - ppos.x, -(posOf(victim).z - ppos.z));
        itemArm = nadeArm = 0;
        reloadT = swingT = 0;
        zoom = rezoom = 0;
        buyMenu = BM_CLOSED;
        if (shootCool < 0.5f) shootCool = 0.5f;
        play(S_SLASH, 0.6f);
    } else {
        Bot *b = &bots[id];
        b->strafe = 0; b->burst = 0;
        if (b->cool < 0.5f) b->cool = 0.5f;
        {
            V3 near_;
            bodyDist(victim, b->pos, &near_);
            b->aimYaw = atan2f(near_.x - b->pos.x, -(near_.z - b->pos.z));
        }
        soundAt(b->pos, S_SLASH, 0.8f, VOICE_RANGE);
    }
}

/* skutki ciosu: komunikaty, dzwieki, obrazenia i fragi jak przy trafieniu przedmiotem */
static void meleeHurt(int from, int victim, int dmg, const wchar_t *how, int wall)
{
    V3 at = add(posOf(victim), v3(0, 0.9f, 0));
    int mate = from == PLAYER && sideOf(victim) == playerSide;
    if (victim == PLAYER) {
        V3 src = posOf(from);
        dmgFlash = 0.4f;
        hurtFrom(src, (float)dmg, from);
        play(S_HURT, 0.7f);
        play(S_THUD, 1.0f);
    } else soundAt(at, S_THUD, 1.0f, VOICE_RANGE);
    if (from == PLAYER) {
        hitMark = 0.15f;
        swprintf(hitText, 64, L"-%d  %ls%ls%ls", dmg, how, wall ? L" o ścianę" : L"", mate ? L"  SWÓJ!" : L"");
        hitT = 1.6f;
        play(S_HIT, 0.5f);
    }
    spawnParts(at, 0.8f, 0.1f, 0.1f, wall ? 12 : 5);
    thrownName = how; thrownDef = NULL;
    {
        int low = lieness(victim) > 0.5f;                     /* lezacy: kopniak z gory */
        V3 src = add(posOf(from), v3(0, low ? 1.0f : 1.25f, 0)), to;
        if (low) { bodyDist(victim, posOf(from), &to); to.y = posOf(victim).y + 0.25f; }
        else to = add(posOf(victim), v3(frand() * 0.3f - 0.15f, 1.05f + frand() * 0.35f, frand() * 0.3f - 0.15f));
        woundHit(victim, src, norm(sub(to, src)), -1, (float)(wall ? dmg / 2 : dmg) + 8.0f, WK_BLUNT);
        if (wall) {                                            /* druga strona uderzyla o sciane */
            V3 way = flatDir(posOf(from), posOf(victim)), back = add(add(posOf(victim), mul(way, 1.2f)), v3(0, 1.2f, 0));
            woundHit(victim, back, norm(sub(add(posOf(victim), v3(0, 1.15f, 0)), back)), -1, (float)dmg / 2 + 8.0f, WK_BLUNT);
        }
    }
    applyDamage(victim, (float)dmg, from, W_THROWN, 0);
    cryOut(victim);
}

/* przewraca w strone pchniecia (popchniecie i atak barkiem), z dodatkiem za uderzenie o sciane */
static void meleeStrike(int from, int victim, float push, const wchar_t *how)
{
    V3 dir = flatDir(posOf(from), posOf(victim));
    int wall, dmg = meleeRoll();
    float got = pushPath(victim, dir, push, &wall);
    if (wall) dmg += meleeRoll();
    knockDownFrom(victim, dmg, mul(dir, got), &dir);
    stun[victim].slide = mul(dir, got);
    meleeHurt(from, victim, dmg, how, wall);
}

/* wszystkie trwajace ciosy; wolane co klatke */
static void updateMelee(float dt)
{
    int id, k;
    for (id = 0; id <= MAX_BOTS; id++) {
        Melee *m = &melee[id];
        int v = m->victim;
        float before;
        if (id != PLAYER && id >= nbots) continue;
        if (m->cool > 0) m->cool -= dt;
        if (!m->act) continue;
        if (!aliveOf(id) || stunned(id)) { m->act = ML_NONE; continue; }            /* przerwany */
        before = m->t;
        m->t += dt;
        if (m->act == ML_SHOVE) {
            if (!m->done && m->t >= SHOVE_AT) {
                m->done = 1;
                if (aliveOf(v) && !stunned(v) && flatLen(posOf(id), posOf(v)) < SHOVE_REACH + 0.35f) meleeStrike(id, v, SHOVE_PUSH, L"popchnięcie");
            }
            if (m->t >= SHOVE_T) m->act = ML_NONE;
        } else if (m->act == ML_ITEM) {
            if (before < ITEM_AT && m->t >= ITEM_AT && aliveOf(v) && flatLen(posOf(id), posOf(v)) < ITEM_REACH + 0.3f && reachable(posOf(id), posOf(v))) {
                float theirs = v == PLAYER ? yaw : bots[v].yaw;
                int behind = facingDot(theirs, flatDir(posOf(id), posOf(v))) > 0.4f;       /* jak nozem: w plecy mocniej */
                hurtActor(v, handDmg(id, behind ? 90.0f : WEAP[W_KNIFE].dmg), HG_CHEST, id, W_KNIFE);
                soundAt(add(posOf(v), v3(0, 1.1f, 0)), handWound(id) == WK_CUT ? S_HIT : S_THUD, 0.9f, VOICE_RANGE);
            }
            if (m->t >= ITEM_T) m->act = ML_NONE;
        } else if (m->act == ML_KICK) {
            if (before < KICK_AT && m->t >= KICK_AT && aliveOf(v) && lieness(v) > 0.3f && bodyDist(v, posOf(id), NULL) < KICK_REACH + 0.3f)
                meleeHurt(id, v, meleeRoll(), L"kopniak", 0);
            if (m->t >= KICK_T) m->act = ML_NONE;
        } else {                                                     /* atak barkiem: doskok */
            float d = aliveOf(v) ? flatLen(posOf(id), posOf(v)) : 0;
            if (aliveOf(v) && d > LUNGE_STOP) {
                float step = LUNGE_SPEED * dt;
                if (step > d - LUNGE_STOP) step = d - LUNGE_STOP;
                meleeShift(id, mul(flatDir(posOf(id), posOf(v)), step));
            }
            d = aliveOf(v) ? flatLen(posOf(id), posOf(v)) : 99.0f;
            if (m->t >= LUNGE_T || d <= LUNGE_STOP + 0.05f) {
                int felled = 0;
                if (d < 1.35f && !stunned(v)) {
                    meleeStrike(id, v, TACKLE_PUSH, L"atak barkiem");
                    felled = aliveOf(v) && stunned(v);
                }
                m->act = ML_NONE;
                knockDownAside(id, felled ? stun[v].dur * TACKLE_UP : TACKLE_DOWN);   /* sam tez laduje na ziemi i musi wstac */
                if (felled && stunned(id)) {
                    stun[id].rise = TACKLE_RISE;
                    stun[id].slide = stun[v].slide;                  /* leci za ofiara: laduje i wstaje tuz przy niej */
                }
            }
        }
    }
    for (id = 0; id <= MAX_BOTS; id++) {                    /* popchniety jeszcze chwile leci */
        float l = len(stun[id].slide), step;
        if (l < 0.01f || (id != PLAYER && id >= nbots) || !aliveOf(id) || !stunned(id)) continue;
        step = l < 5.0f * dt ? l : 5.0f * dt;
        meleeShift(id, mul(stun[id].slide, step / l));
        stun[id].slide = mul(stun[id].slide, (l - step) / l);
    }
    /* nikt nie stoi w lezacym ciele: stojacych delikatnie odsuwa na bok */
    for (id = 0; id <= MAX_BOTS; id++) {
        if ((id != PLAYER && id >= nbots) || !aliveOf(id) || stunned(id)) continue;
        for (k = 0; k <= MAX_BOTS; k++) {
            V3 near_;
            float d;
            if (k == id || (k != PLAYER && k >= nbots) || !aliveOf(k) || !stunned(k)) continue;
            d = bodyDist(k, posOf(id), &near_);
            if (d < 0.70f) meleeShift(id, mul(flatDir(near_, posOf(id)), (0.70f - d) < 3.0f * dt ? 0.70f - d : 3.0f * dt));
        }
    }
}
