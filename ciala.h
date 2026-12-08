/* ciala.h - martwe ciala: E podnosi, G kladzie obok, lewy i prawy przycisk rzucaja jak granat (ale o polowe blizej).
 * Rzucone ciało leci jak bryla (grawitacja, odbicia od scian, podlogi i sufitu), a kto oberwie (swoj albo obcy),
 * traci 50-100 zdrowia i jest ogluszony tak samo jak po kazdym innym przedmiocie. Po upadku ciało lezy jak kazde poległe.
 * Wlaczany w strefa.c po wrecz.h, przed boty.h. */

static void armThrow(int *arm);                       /* strefa.c */
static void drawArm(V3 elbow, V3 hand);

enum { BD_NONE, BD_LIFT, BD_CARRY, BD_FLY, BD_LAND };

/* pozycja ciala: srodek ciezkosci c, kierunek yaw, nachylenie th (obrot wokol osi X modelu), skret ro (wokol osi wzdluz ciala).
 * Lezace na plecach: th = 90, ro = 0, glowa w strone (-sin yaw, 0, cos yaw). */
typedef struct {
    int st, hot, from, bounces, dhit;
    float t, yaw, th, ro, wth, wro, yawTo;
    V3 c, v, c0;
    float yaw0, ro0;
    float tgtTh, tgtRo;
} Body;

#define BODY_COM 0.90f              /* wysokosc srodka stojacej postaci */
#define BODY_LAY 0.17f              /* wysokosc osi lezacego ciala nad ziemia */
#define LIFT_T 1.05f                /* podnoszenie */
#define BODY_G 14.0f
#define BODY_DMG_MIN 40.0f          /* obrazenia rzuconym ciałem: najlżejsza postać 40, najcięższa 120 (+- losowo) */
#define BODY_DMG_MAX 120.0f
#define BODY_SLOW 0.25f             /* najciezsza postac leci z predkoscia o tyle mniejsza (zasieg ok. 0,56 maksymalnego) */
#define BODY_HALF 0.50f             /* o tyle krocej leci niz granat na tym samym poziomie (zasieg jest proporcjonalny do kwadratu predkosci) */

static Body body[MAX_BOTS];
static int carryId = -1;            /* kogo niesie gracz */
static int bodyArm;                 /* zamach: 1 lewy (mocno), 2 prawy (slabo), 3 oba (srednio) */
static float liftT, windK, bodyDip, bodyNoteT;

static int bodyBlocked(V3 c) { return overlaps(v3(c.x, c.y - 0.12f, c.z), 0.3f); }

static float angDiff(float a, float b)
{
    float d = fmodf(b - a, 360.0f);
    if (d > 180) d -= 360;
    if (d < -180) d += 360;
    return d;
}
static float angDiffR(float a, float b)       /* to samo w radianach */
{
    float d = fmodf(b - a, 2 * PI);
    if (d > PI) d -= 2 * PI;
    if (d < -PI) d += 2 * PI;
    return d;
}

static void bodiesReset(void)
{
    memset(body, 0, sizeof(body));
    carryId = -1; bodyArm = 0; liftT = windK = bodyDip = bodyNoteT = 0;
}

/* przerysowane polozenie lezacego (albo padajacego) ciala do modelu: pos to stopy, wiec srodek jest 0.9 nad nimi */
static void bodySync(int i)
{
    Body *b = &body[i];
    bots[i].pos = v3(b->c.x, b->c.y - BODY_COM, b->c.z);
    bots[i].yaw = b->yaw;
}

/* poleglego bota w polu "body": z pozy lezacej (stun) albo z domyslnego upadku na plecy */
static void bodyFromCorpse(int i, Body *b)
{
    int kind = stun[i].corpse ? stun[i].kind : FALL_BACK;
    float facing = stun[i].corpse ? stun[i].yaw : bots[i].yaw;
    V3 h = fallDir(kind, facing);
    int down = kind == FALL_FACE || kind == FALL_KNEES;
    memset(b, 0, sizeof *b);
    b->yaw = atan2f(-h.x, h.z);
    b->th = 90; b->ro = down ? 180.0f : 0.0f;
    b->c = v3(bots[i].pos.x + h.x * 0.9f, bots[i].pos.y + BODY_LAY, bots[i].pos.z + h.z * 0.9f);
}

/* gdzie lezy glowa dla danej pozy (th, ro dopasowane do +-90 i 0/180) */
static V3 bodyHead(const Body *b, float th, float ro)
{
    float s = sinf(b->yaw), c = cosf(b->yaw);
    V3 localZ = v3(-s, 0, c), localNegZ = v3(s, 0, -c);
    (void)ro;
    return th > 0 ? localZ : localNegZ;
}

/* odleglosc (w poziomie) od gracza do najblizszego punktu lezacego ciala; -1 gdy nie lezy */
static float corpseDist(int i, V3 from)
{
    Body tmp;
    V3 h;
    float best = 1e9f;
    int k;
    if (bots[i].alive || body[i].st != BD_NONE) return -1;
    if (!stun[i].corpse && bots[i].dead < 0.9f) return -1;            /* jeszcze pada */
    bodyFromCorpse(i, &tmp);
    h = bodyHead(&tmp, 90, 0);
    for (k = 0; k < 6; k++) {
        V3 q = add(tmp.c, mul(h, (k - 2.5f) * 0.34f));
        float d = flatDist(q, from);
        if (d < best) best = d;
    }
    if (fabsf(tmp.c.y - from.y - BODY_LAY) > 1.4f) return -1;
    return best;
}

/* ciało w zasiegu reki gracza; *dist: odleglosc */
static int bodyNear(float *dist)
{
    int i, best = -1;
    float bd = 1.25f;
    if (netOn || pdead || stunned(PLAYER) || carryId >= 0 || defuser == PLAYER) return -1;
    for (i = 0; i < nbots; i++) {
        float d = corpseDist(i, ppos), ang;
        V3 q;
        if (d < 0 || d >= bd) continue;
        q = bots[i].pos;
        if (d > 0.7f) {                                           /* nie za plecami */
            Body tmp;
            bodyFromCorpse(i, &tmp);
            q = tmp.c;
            ang = atan2f(q.x - ppos.x, -(q.z - ppos.z)) - yaw;
            while (ang > PI) ang -= 2 * PI;
            while (ang < -PI) ang += 2 * PI;
            if (fabsf(ang) > 1.5f) continue;
        }
        best = i; bd = d;
    }
    if (dist) *dist = bd;
    return best;
}

/* E: bron, przedmiot albo ciało - to, co blizej */
static void reachFor3(int *gun, int *item, int *bd)
{
    float dl = 1e9f, db = 1e9f;
    reachFor(gun, item);
    *bd = bodyNear(&db);
    if (*gun >= 0) dl = flatDist(drops[*gun].p, ppos);
    if (*item >= 0) dl = flatDist(ground[*item].p, ppos);
    if (*bd >= 0 && (dl > 1e8f || db < dl)) { *gun = *item = -1; } else *bd = -1;
}

/* gdzie trzyma sie ciało: w poprzek, na wyciagnietych rekach tuz przed soba; przy zamachu cofa sie i idzie w gore */
static void holdPose(V3 *c, float *yw)
{
    float fx = sinf(yaw), fz = -cosf(yaw), fwd = 1.06f - 0.46f * windK, rw;
    V3 eyeP = v3(ppos.x, ppos.y + eye, ppos.z);
    rw = rayWorld(v3(eyeP.x, eyeP.y - 0.35f, eyeP.z), v3(fx, 0, fz), fwd + 0.55f);
    if (rw < fwd + 0.55f) { fwd = rw - 0.55f; if (fwd < 0.15f) fwd = 0.15f; }
    *c = v3(ppos.x + fx * fwd, ppos.y + eye - 0.54f + 0.42f * windK + 0.012f * sinf(bobT * 1.1f), ppos.z + fz * fwd);
    *yw = yaw + PI / 2;
}

static void bodyStartLift(int i)
{
    Body *b = &body[i];
    bodyFromCorpse(i, b);
    stun[i].corpse = 0;
    b->st = BD_LIFT; b->t = 0; b->c0 = b->c; b->yaw0 = b->yaw; b->ro0 = b->ro;
    carryId = i; liftT = LIFT_T; bodyArm = 0; windK = 0;
    itemOut = itemArm = nadeArm = 0;
    reloadT = swingT = 0; zoom = rezoom = 0;
    putAwayItem();
    soundAt(b->c, S_RELOAD, 0.8f, VOICE_RANGE);
    {
        wchar_t t[96];
        swprintf(t, 96, L"Podnosisz: %ls", nameOf(i));
        say(t);
    }
    bodySync(i);
}

/* ciało odlatuje z rak: p - skad, v - predkosc, hot - czy rani */
static void bodyRelease(int i, V3 v, int hot, float wth, float wro, int tumble)
{
    Body *b = &body[i];
    b->st = BD_FLY; b->t = 0; b->v = v; b->hot = hot; b->from = PLAYER; b->bounces = 0; b->dhit = 0;
    b->wth = wth; b->wro = wro; b->yawTo = tumble ? yaw : b->yaw;
    if (bodyBlocked(b->c)) b->c = v3(ppos.x, ppos.y + 1.0f, ppos.z);      /* z rak w sciane: zaczyna tam, gdzie stoi gracz */
    bodySync(i);
}

/* w razie czego (przewrocony, zabity) ciało wypada z rak pod nogi */
static void bodyLetGo(void)
{
    int i = carryId;
    if (i < 0) return;
    {
        float yw;
        V3 c;
        holdPose(&c, &yw);
        if (body[i].st == BD_CARRY) { body[i].c = c; body[i].yaw = yw; body[i].th = 90; body[i].ro = 0; }
    }
    bodyRelease(i, v3(0, 0.6f, 0), 0, 0, 0, 0);
    carryId = -1; bodyArm = 0; liftT = 0; windK = 0; bodyDip = 0;
}

/* G: poloz ciało przed soba (blisko, bez obrazen) */
static void bodyDrop(void)
{
    int i = carryId;
    Body *b;
    float fx = sinf(yaw), fz = -cosf(yaw), T = 0.46f, dist = 1.15f;
    V3 target;
    if (i < 0 || body[i].st != BD_CARRY) return;
    b = &body[i];
    for (; dist > 0.35f; dist -= 0.2f) {                          /* skracaj, gdy przed nosem sciana */
        target = v3(ppos.x + fx * dist, ppos.y, ppos.z + fz * dist);
        if (!overlaps(v3(target.x, target.y + 0.1f, target.z), 0.4f) &&
            rayWorld(v3(ppos.x, ppos.y + 0.8f, ppos.z), v3(fx, 0, fz), dist + 0.6f) > dist + 0.5f) break;
    }
    target = v3(ppos.x + fx * dist, ppos.y, ppos.z + fz * dist);
    bodyRelease(i, v3((target.x - b->c.x) / T, (BODY_LAY + 0.04f - b->c.y + 0.5f * BODY_G * T * T) / T, (target.z - b->c.z) / T), 0, 0, 0, 0);
    carryId = -1; bodyArm = 0; windK = 0;
    shootCool = 0.4f;
    play(S_SLASH, 0.4f);
}

/* obrazenia ciala zaleza od wagi postaci: lekka mniej, ciezka wiecej, normalna w srodku, z losowym odchyleniem */
static int bodyDmg(int ch)
{
    float d = BODY_DMG_MIN + (BODY_DMG_MAX - BODY_DMG_MIN) * charHeft(ch) + (float)(rand() % 17 - 8);
    return (int)(d < 30.0f ? 30.0f : d > BODY_DMG_MAX ? BODY_DMG_MAX : d);
}

/* rzut: predkosci jak granatu (mocno 24, srednio 16, slabo 7), ale zasieg o polowe mniejszy, wiec predkosc / pierwiastek z 2 */
static void bodyThrow(int mode)
{
    int i = carryId;
    Body *b;
    V3 d = dirFrom(yaw, clampf(pitch + (mode == 2 ? 0.05f : 0.12f), -1.5f, 1.5f));
    float sp = (mode == 2 ? 7.0f : mode == 3 ? 16.0f : 16.0f * THROW_FAR) * sqrtf(BODY_HALF);
    float dir = rand() & 1 ? 1.0f : -1.0f;
    if (i < 0 || body[i].st != BD_CARRY) return;
    b = &body[i];
    sp *= (1.0f - BODY_SLOW * charHeft(bots[i].ch)) * throwBoost(0);
    bodyRelease(i, mul(d, sp), 1, -dir * (420.0f + frand() * 260.0f), dir * (80.0f + frand() * 240.0f), 1);
    b->yawTo = yaw;
    carryId = -1; bodyArm = 0; windK = 0;
    shootCool = 0.6f; throwT = 0.35f;
    play(S_SLASH, 0.6f);
    soundAt(b->c, S_SLASH, 0.5f, VOICE_RANGE);
}

/* trafienie: 50-100, ogluszenie i upadek jak po przedmiocie (a przy ogluszonym nic wiecej) */
static void bodyHit(int i, int victim, V3 at)
{
    Body *b = &body[i];
    int dmg = bodyDmg(bots[i].ch), from = b->from, mate;
    if (b->bounces > 0 || b->dhit > 0) dmg = dmg * 3 / 4 > 1 ? dmg * 3 / 4 : 1;     /* po odbiciu uderza słabiej, ale wciąż rani */
    V3 way = len(b->v) > 0.1f ? norm(b->v) : v3(0, 0, -1);
    if (victim == PLAYER) {
        dmgFlash = 0.5f;
        hurtFrom(from == PLAYER ? at : posOf(from), (float)dmg, from);
        play(S_HURT, 0.7f);
        play(S_THUD, 1.0f);
    } else soundAt(at, S_THUD, 1.0f, VOICE_RANGE);
    mate = from == PLAYER && victim != PLAYER && bots[victim].side == playerSide;
    if (from == PLAYER) {
        hitMark = 0.15f;
        if (mate) swprintf(hitText, 64, L"-%d  Ciało  SWÓJ!", dmg);
        else swprintf(hitText, 64, L"-%d  Ciało!", dmg);
        hitT = 1.6f;
        play(S_HIT, 0.5f);
    }
    spawnParts(at, 0.95f, 0.85f, 0.4f, 12);
    thrownName = L"Ciało"; thrownDef = NULL;
    woundHit(victim, sub(at, mul(way, 0.8f)), way, -1, (float)dmg, WK_BLUNT);
    knockDown(victim, dmg);
    applyDamage(victim, (float)dmg, from, W_THROWN, 0);
    cryOut(victim);
    b->hot = 0;
    b->v = v3(b->v.x * -0.20f, 2.2f, b->v.z * -0.20f);
    b->wth *= 0.6f;
}

/* kogo ciało zahacza w tej chwili (nie rzucajacego) */
static int bodyTouches(int i)
{
    const Body *b = &body[i];
    int k;
    for (k = 0; k <= nbots; k++) {
        int id = k == nbots ? PLAYER : k;
        V3 p;
        float top;
        if (id == b->from || !aliveOf(id)) continue;
        p = posOf(id);
        if (lieness(id) > 0.5f) {
            V3 a = bodyAim(id, 0.9f);
            if (len(sub(a, b->c)) < 0.85f) return id;
            continue;
        }
        top = id == PLAYER ? eye + 0.2f : 1.86f;
        if (flatDist(p, b->c) < 0.62f && b->c.y > p.y - 0.15f && b->c.y < p.y + top + 0.15f) return id;
    }
    return -1;
}


static float bodyFloor(V3 c)
{
    return lvlNow() ? terrainSupport(c, 0.25f, c.y) : 0.0f;
}

/* kolejny wybor pozy leżącej: najblizsza z (th = +-90, ro = 0/180) */
static void bodyPickTargets(Body *b)
{
    b->tgtTh = fabsf(angDiff(b->th, 90)) <= fabsf(angDiff(b->th, -90)) ? 90.0f : -90.0f;
    b->tgtRo = fabsf(angDiff(b->ro, 0)) <= fabsf(angDiff(b->ro, 180)) ? 0.0f : 180.0f;
}

/* ciało lezy "po staremu": poległy bot w pozie plecy albo twarz, wzdluz kierunku glowy */
static void bodyFinish(int i)
{
    Body *b = &body[i];
    V3 h = bodyHead(b, b->tgtTh, b->tgtRo);
    int faceDown = (b->tgtTh > 0) == (b->tgtRo > 90);
    float facing = faceDown ? b->yaw + PI : b->yaw;                  /* FALL_FACE: glowa w strone f; FALL_BACK: od f */
    if (b->tgtTh < 0) facing = faceDown ? b->yaw : b->yaw + PI;
    stun[i].corpse = 1; stun[i].dur = 0; stun[i].t = 0;
    stun[i].kind = faceDown ? FALL_FACE : FALL_BACK;
    stun[i].yaw = facing;
    bots[i].pos = v3(b->c.x - h.x * 0.9f, b->c.y - BODY_LAY, b->c.z - h.z * 0.9f);
    bots[i].yaw = facing;
    bots[i].dead = 1.0f;
    b->st = BD_NONE;
    soundAt(b->c, S_THUD, 0.5f, VOICE_RANGE);
}

static void bodyStep(int i, float dt)
{
    Body *b = &body[i];
    int k;
    b->t += dt;
    for (k = 0; k < 4; k++) {
        float h = dt / 4, fl;
        V3 p;
        b->v.y -= BODY_G * h;
        if (b->hot && len(b->v) > 3.0f) {
            int victim = bodyTouches(i);
            if (victim >= 0) bodyHit(i, victim, b->c);
            else if (b->dhit == 0 && destSweep(b->c, norm(b->v), len(b->v) * h + 0.35f, (float)bodyDmg(bots[i].ch), b->from, 0) >= 0) {
                b->dhit++;
                b->v = v3(b->v.x * -0.25f, 2.0f, b->v.z * -0.25f);
                b->wth *= 0.6f;
            }
        }
        p = b->c; p.x += b->v.x * h;
        if (bodyBlocked(p)) { b->bounces++; b->v.x *= -0.42f; b->v.z *= 0.85f; b->wth *= -0.6f; b->wro *= 0.8f; if (fabsf(b->v.x) > 1.5f) soundAt(b->c, S_THUD, 0.45f, VOICE_RANGE); }
        else b->c.x = p.x;
        p = b->c; p.z += b->v.z * h;
        if (bodyBlocked(p)) { b->bounces++; b->v.z *= -0.42f; b->v.x *= 0.85f; b->wth *= -0.6f; b->wro *= 0.8f; if (fabsf(b->v.z) > 1.5f) soundAt(b->c, S_THUD, 0.45f, VOICE_RANGE); }
        else b->c.z = p.z;
        p = b->c; p.y += b->v.y * h;
        fl = bodyFloor(p);
        if (p.y - BODY_LAY < fl || bodyBlocked(p)) {
            if (b->v.y > 0) {                                   /* sufit albo spod skrzyni */
                b->v.y *= -0.3f;
            } else {
                if (bodyBlocked(p)) p.y = b->c.y;
                else p.y = fl + BODY_LAY;
                b->c.y = p.y;
                if (b->v.y < -2.2f) { soundAt(b->c, S_THUD, clampf(-b->v.y / 9.0f, 0.3f, 1.0f), VOICE_RANGE); spawnParts(add(b->c, v3(0, -0.15f, 0)), 0.65f, 0.6f, 0.5f, 6); }
                if (b->v.y < -1.6f) {
                    b->v.y *= -0.30f; b->v.x *= 0.62f; b->v.z *= 0.62f; b->wth *= 0.55f; b->wro *= 0.55f; b->bounces++;
                } else {
                    b->v.y = 0;
                    b->v.x *= expf(-5.0f * h); b->v.z *= expf(-5.0f * h);
                    if (len(v3(b->v.x, 0, b->v.z)) < 1.6f && b->st == BD_FLY) { b->st = BD_LAND; b->t = 0; bodyPickTargets(b); }
                }
            }
        } else b->c.y = p.y;
    }
    if (b->st == BD_FLY) {
        float hs = sqrtf(b->v.x * b->v.x + b->v.z * b->v.z);
        if (b->hot && b->bounces == 0 && hs > 2.0f) b->yawTo = atan2f(b->v.x, -b->v.z);
        b->yaw += angDiffR(b->yaw, b->yawTo) * clampf(dt * 10.0f, 0, 1);
        b->th += b->wth * dt;
        b->ro += b->wro * dt;
        if (b->t > 4.5f) { b->st = BD_LAND; b->t = 0; bodyPickTargets(b); }
    }
    if (b->st == BD_LAND) {                                        /* opada na ziemie i uklada sie w poze lezaca */
        float k2 = clampf(dt * 11.0f, 0, 1);
        b->th += angDiff(b->th, b->tgtTh) * k2;
        b->ro += angDiff(b->ro, b->tgtRo) * k2;
        b->v.x *= expf(-4.0f * dt); b->v.z *= expf(-4.0f * dt);
        if (b->t >= 0.30f) bodyFinish(i);
    }
    if (b->st != BD_NONE) bodySync(i);
}

/* kazda klatka: podnoszone, niesione i lecace ciala */
static void updateBodies(float dt)
{
    int i;
    for (i = 0; i < nbots; i++) {
        Body *b = &body[i];
        if (b->st == BD_NONE) continue;
        if (bots[i].alive) { b->st = BD_NONE; if (carryId == i) carryId = -1; continue; }
        if (b->st == BD_LIFT) {
            V3 c;
            float yw, u, s;
            b->t += dt;
            u = clampf(b->t / LIFT_T, 0, 1);
            s = u * u * (3 - 2 * u);
            holdPose(&c, &yw);
            b->c = add(add(mul(b->c0, 1 - s), mul(c, s)), v3(0, 0.32f * sinf(u * PI), 0));
            b->yaw = b->yaw0 + angDiffR(b->yaw0, yw) * s;
            b->th = 90;
            b->ro = b->ro0 * (1 - s);
            bodyDip = sinf(u * PI);
            if (u >= 1) { b->st = BD_CARRY; bodyDip = 0; liftT = 0; }
            bodySync(i);
        } else if (b->st == BD_CARRY) {
            V3 c;
            float yw;
            holdPose(&c, &yw);
            b->c = c; b->yaw = yw;
            b->th = 90 + 3.0f * sinf(bobT * 0.8f); b->ro = 0;
            bodySync(i);
        } else bodyStep(i, dt);
    }
    if (liftT > 0) liftT -= dt;
}

/* gracz niesie ciało: nic poza G, rzutem i chodzeniem */
static void playerBodyUpdate(float dt, int frozen)
{
    int i = carryId;
    if (i < 0) return;
    if (pressed['1'] || pressed['2'] || pressed['3'] || pressed['4'] || pressed['5'] || pressed['6'] || pressed['R'] || wheel) {
        say(L"Niesiesz ciało: G - połóż, lewy lub prawy przycisk - rzuć");
    }
    if (body[i].st == BD_CARRY) {
        if (pressed['G']) { bodyDrop(); return; }
        if (bodyArm || (!frozen && shootCool <= 0)) armThrow(&bodyArm);
        if (bodyArm && !mouseDown && !mouseDownR) { bodyThrow(bodyArm); return; }
    }
    windK += ((bodyArm ? 1.0f : 0.0f) - windK) * clampf(dt * 10.0f, 0, 1);
    if (shootCool > 0) shootCool -= dt;
}

/* pozy do rysowania (wolane z drawBots): nachylenie wokol srodka ciezkosci */
static int bodyPose(int i)
{
    const Body *b = &body[i];
    if (b->st == BD_NONE) return 0;
    glTranslatef(0, BODY_COM, 0);
    glRotatef(b->th, 1, 0, 0);
    glRotatef(b->ro, 0, 1, 0);
    glTranslatef(0, -BODY_COM, 0);
    return 1;
}

/* rece gracza pod niesionym cialem */
static void drawCarryArms(void)
{
    int i = carryId;
    V3 eyeP, right, fwd, left, c;
    float yw, wind = windK;
    if (i < 0 || (body[i].st != BD_CARRY && body[i].st != BD_LIFT)) return;
    holdPose(&c, &yw);
    c = body[i].c;
    eyeP = v3(ppos.x, ppos.y + eye, ppos.z);
    fwd = v3(sinf(yaw), 0, -cosf(yaw));
    right = v3(cosf(yaw), 0, sinf(yaw));
    left = mul(right, -1);
    (void)left;
    {
        int side;
        for (side = -1; side <= 1; side += 2) {
            V3 hand = add(add(c, mul(right, 0.34f * side)), v3(0, -0.10f - 0.02f * wind, 0));
            V3 shoulder = add(add(eyeP, mul(right, 0.20f * side)), v3(0, -0.34f, 0));
            V3 elbow = add(add(add(shoulder, mul(right, 0.10f * side)), mul(fwd, 0.18f)), v3(0, -0.22f, 0));
            drawArm(elbow, hand);
            drawArm(shoulder, elbow);
        }
    }
}
