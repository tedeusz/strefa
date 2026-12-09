/* walka.h - zakupy (pieniadze, uklad klawiszy CS:GO, F3/F4) i granaty.
 * Wlaczany w strefa.c w czesci "rozgrywka", po damageBot(). */


/* ---------------------------------------------------------------- zakupy */
static const wchar_t *weaponName(int w) { return w == W_BOMB ? BOMBS[curMap].bomb : w == W_KNIFE ? handDef(PLAYER)->name : WEAP[w].name; }

static const wchar_t *itemName(int it)
{
    static wchar_t kit[64];
    if (it == IT_KIT) { swprintf(kit, 64, L"Zestaw: %ls", BOMBS[curMap].kit); return kit; }
    return it == IT_KEVLAR ? L"Kamizelka" : it == IT_VESTHELM ? L"Kamizelka i hełm" : WEAP[it].name;
}

static int itemPrice(int it)
{
    if (it == IT_KIT) return KIT_PRICE;
    if (it == IT_KEVLAR) return 650;
    if (it == IT_VESTHELM) return armor >= 100 && !helmet ? 350 : helmet && armor < 100 ? 650 : 1000;
    return WEAP[it].price;
}

static const int NADE_MAX[3] = { 1, 2, 1 };       /* HE, blyskowe, dymny */

/* strefa zakupow: okolica wlasnego spawnu */
static int inBuyZone(void)
{
    if (netOn) return 1;
    int x, z;
    char want = playerSide == SIDE_DARK ? 'T' : 'J';
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++)
            if (cellAt(x, z) == want) {
                float dx = (x + 0.5f) * CELL - ppos.x, dz = (z + 0.5f) * CELL - ppos.z;
                if (dx * dx + dz * dz < 49.0f) return 1;
            }
    if (playerSide == SIDE_LIGHT) {                     /* drugi start Jasnych (znacznik 'Q', Rezydencja: przed tylna furtka) tez jest strefa zakupow */
        int nd, k;
        const Deco *dk = mapDeco(&mapSet[curMap], &nd);
        for (k = 0; dk && k < nd; k++) {
            float dx, dz;
            if (dk[k].k != 'Q') continue;
            dx = dk[k].x - ppos.x; dz = dk[k].z - ppos.z;
            if (dx * dx + dz * dz < 49.0f) return 1;
        }
    }
    return 0;
}

static int buyTimeLeft(void)
{
    if (netOn) return netBuyOpen() ? 1 : -1;
    if (phase == PH_FREEZE) return (int)ceilf(phaseT + BUY_TIME);
    if (phase == PH_LIVE && roundT <= BUY_TIME) return (int)ceilf(BUY_TIME - roundT);
    return -1;
}

static int canShop(void)
{
    if (netOn) { if (!netBuyOpen()) { say(L"Czas na zmianę broni minął (kilka sekund po odrodzeniu)"); return 0; } return 1; }
    if (pdead) return 0;
    if (buyTimeLeft() < 0) { say(L"Czas na zakupy minął"); return 0; }
    if (!inBuyZone()) { say(L"Jesteś poza strefą zakupów"); return 0; }
    return 1;
}

static void giveGun(int w)
{
    mag[w] = WEAP[w].mag;
    res[w] = WEAP[w].reserve;
}

static void selectWeapon(int w)
{
    itemOut = itemArm = 0;
    if (w == weapon) { deployT = 0.3f; return; }
    lastWeapon = weapon;
    weapon = w;
    nadeArm = 0;
    reloadT = 0;
    swingT = 0;
    zoom = rezoom = 0;
    recoilReset();
    shootCool = 0.35f;
    deployT = 0.3f;
    if (netOn) netSendWeapon(w);
    if (w == W_KNIFE) {
        knifeReset(&knife);
        knifeStart(&knife, KN_DRAW);
        shootCool = 0.6f;
    }
}

static int owns(int w)
{
    if (w < 0) return 0;
    if (w == W_KNIFE) return 1;
    if (w == W_BOMB) return bombCarrier == PLAYER && bombState == BOMB_CARRIED;
    if (isNade(w)) return nade[w - W_HE] > 0;
    return w == priW || w == secW;
}

/* zwraca 1, gdy kupiono */
static int buy(int it)
{
    int price = netOn ? 0 : itemPrice(it);
    if (!canShop()) return 0;
    if (netOn && it >= W_HE) { say(L"W grze sieciowej tylko bronie palne"); return 0; }
    if (it == IT_KEVLAR && armor >= 100) { say(L"Masz już kamizelkę"); return 0; }
    if (it == IT_VESTHELM && armor >= 100 && helmet) { say(L"Masz już kamizelkę i hełm"); return 0; }
    if (it == IT_KIT && pkit) { say(L"Masz już zestaw do rozbrajania"); return 0; }
    if (isNade(it) && nade[it - W_HE] >= NADE_MAX[it - W_HE]) { say(L"Nie uniesiesz więcej takich granatów"); return 0; }
    if (it < W_HE && owns(it)) { say(L"Masz już tę broń"); return 0; }
    if (money < price) { say(L"Za mało pieniędzy"); return 0; }
    addMoney(-price);
    if (it == IT_KEVLAR) armor = 100;
    else if (it == IT_VESTHELM) { armor = 100; helmet = 1; }
    else if (it == IT_KIT) pkit = 1;
    else if (isNade(it)) nade[it - W_HE]++;
    else {
        int old = isPrimary(it) ? priW : secW;
        if (isPrimary(it)) priW = it; else secW = it;
        giveGun(it);
        if (weapon == old) weapon = it;         /* stara bron przepada */
        if (lastWeapon == old) lastWeapon = it;
        selectWeapon(it);
        if (netOn) netSendPick(it);
    }
    if (nBought < 16) bought[nBought++] = it;
    play(S_BUY, 0.7f);
    return 1;
}

static void autoBuy(void)
{
    if (!canShop()) return;
    if (priW < 0) {
        int a = buySide ? W_M4A1 : W_AK, b = buySide ? W_FAMAS : W_GALIL;
        if (money >= WEAP[a].price) buy(a);
        else if (money >= WEAP[b].price) buy(b);
        else if (money >= WEAP[W_MP5].price) buy(W_MP5);
    }
    if (!(armor >= 100 && helmet)) {
        if (money >= itemPrice(IT_VESTHELM)) buy(IT_VESTHELM);
        else if (armor < 100 && money >= itemPrice(IT_KEVLAR)) buy(IT_KEVLAR);
    }
    if (playerSide == SIDE_LIGHT && !pkit && money >= KIT_PRICE) buy(IT_KIT);
    if (!nade[0] && money >= WEAP[W_HE].price) buy(W_HE);
}

static void reBuy(void)
{
    int i, n = nLastBought, list[16];
    if (!canShop()) return;
    if (!n) { say(L"Nie ma czego powtórzyć z poprzedniej rundy"); return; }
    memcpy(list, lastBought, sizeof(list));
    for (i = 0; i < n; i++) {
        int it = list[i];
        /* rzeczy, ktore przetrwaly runde, pomijamy po cichu */
        if ((it < W_HE && owns(it)) || (it == IT_KEVLAR && armor >= 100) || (it == IT_VESTHELM && armor >= 100 && helmet) || (it == IT_KIT && pkit)) continue;
        if (isNade(it) && nade[it - W_HE] >= NADE_MAX[it - W_HE]) continue;
        buy(it);
    }
}

static int digitPressed(void)
{
    int d;
    for (d = 0; d <= 9; d++)
        if (pressed['0' + d] || pressed[VK_NUMPAD0 + d]) return d;
    return -1;
}

/* klawisze zakupow jak w CS:GO (B, grupa, pozycja; F3 autozakup, F4 powtorka); zuzyte cyfry nie przelaczaja broni */
static void buyInput(void)
{
    int d = digitPressed();
    buySide = playerSide;
    if (pressed['B']) { if (buyMenu) buyMenu = BM_CLOSED; else if (canShop()) buyMenu = BM_MAIN; }
    if (pressed[VK_F3]) autoBuy();
    if (pressed[VK_F4]) reBuy();
    if (!buyMenu) return;
    if (buyTimeLeft() < 0) { buyMenu = BM_CLOSED; say(L"Czas na zakupy minął"); return; }
    if (!inBuyZone()) { buyMenu = BM_CLOSED; return; }
    if (d < 0) return;
    {
        int k;
        for (k = 0; k <= 9; k++) pressed['0' + k] = pressed[VK_NUMPAD0 + k] = 0;
    }
    if (d == 0) { buyMenu = BM_CLOSED; return; }
    if (buyMenu == BM_MAIN) {
        if (d <= 6) buyMenu = BM_PISTOLS + d - 1;
        return;
    }
    {
        const int *list = BUY_LIST[buySide][buyMenu - BM_PISTOLS];
        if (d <= BUY_SLOTS && list[d - 1] != IT_NONE) { buy(list[d - 1]); buyMenu = BM_CLOSED; }
    }
}

/* ---------------------------------------------------------------- granaty */
/* czy odcinek a-b przechodzi przez dym */
static float cloudRadius(const Cloud *c)
{
    return 2.5f * clampf((SMOKE_TIME - c->t) / 1.2f, 0, 1) * clampf(c->t / 2.0f, 0, 1);
}
static int smoked(V3 a, V3 b)
{
    int i;
    for (i = 0; i < MAX_CLOUDS; i++) {
        V3 ab, c;
        float t, l2, r;
        if (clouds[i].t <= 0) continue;
        r = cloudRadius(&clouds[i]);
        c = add(clouds[i].p, v3(0, 1.1f, 0));
        ab = sub(b, a);
        l2 = ab.x * ab.x + ab.y * ab.y + ab.z * ab.z;
        t = l2 > 0 ? clampf(((c.x - a.x) * ab.x + (c.y - a.y) * ab.y + (c.z - a.z) * ab.z) / l2, 0, 1) : 0;
        if (len(sub(add(a, mul(ab, t)), c)) < r) return 1;
    }
    return 0;
}

/* mnoznik predkosci rzutu granatu wg trybu (1 mocno, 2 slabo, 3 srednio). 2.8.2: referencyjny zasieg o 33% mniejszy niz w 2.8.1 (tam 1,41 dla wszystkich);
 * zasieg rosnie z predkoscia inaczej w kazdym rzucie (odbicia, wysokosc reki), wiec kazdy tryb ma wlasna wartosc dobrana pomiarem */
static float NADE_THROW_K[4] = { 1.0f, 1.06f, 1.0f, 1.04f };    /* [tryb]: 1 mocno, 2 slabo, 3 srednio */
static void throwNade(int mode)          /* 1 mocno, 2 slabo, 3 srednio */
{
    int type = weapon - W_HE, i;
    V3 d = dirFrom(yaw, clampf(pitch + (mode == 2 ? 0.05f : 0.12f), -1.5f, 1.5f));
    if (type < 0 || type > 2 || nade[type] <= 0) return;
    for (i = 0; i < MAX_NADES; i++)
        if (!flying[i].live) break;
    if (i == MAX_NADES) return;
    flying[i].live = 1;
    flying[i].type = type;
    flying[i].p = add(ppos, v3(0, eye - 0.1f, 0));
    flying[i].v = mul(d, (mode == 2 ? 7.0f : mode == 3 ? 16.0f : 16.0f * THROW_FAR) * NADE_THROW_K[mode] * throwBoost(1));
    flying[i].fuse = type == 2 ? 2.0f : 1.6f;
    flying[i].spin = 0;
    nade[type]--;
    shootCool = 0.6f;
    throwT = 0.35f;
    play(S_SLASH, 0.5f);
}

static int solidAt(V3 p)
{
    int i;
    if (p.y > lobCeilY() - 0.05f || terrainPoint(p)) return 1;   /* granaty i przedmioty odbijaja sie od sufitu (takze wirtualnego) i terenu */
    if (p.x < 0.05f || p.z < 0.05f || p.x > MW * CELL - 0.05f || p.z > MH * CELL - 0.05f) return 1;      /* nigdy poza mapa */
    for (i = 0; i < nbox; i++) {
        const Box *b = &boxes[i];
        if (p.x > b->mn.x - 0.05f && p.x < b->mx.x + 0.05f && p.y > b->mn.y - 0.05f && (b->tex == 0 || p.y < b->mx.y + 0.05f) &&
            p.z > b->mn.z - 0.05f && p.z < b->mx.z + 0.05f) return 1;          /* sciany (tex 0) siegaja dla rzutow az do sufitu: nic nie przelatuje nad murem */
    }
    return 0;
}

static void explodeHE(V3 at)
{
    V3 o = add(at, v3(0, 0.3f, 0));
    float sig = 6.7f / 3.0f, d;
    int i;
    boomPos = o;
    boomT = 0.25f;
    soundAt(o, S_BOOM, 1.0f, GUN_RANGE);
    for (i = 0; i < 4; i++) spawnParts(o, 1.0f, 0.55f + i * 0.1f, 0.15f, 14);
    destBlast(o, WEAP[W_HE].dmg * 2.4f, 2.6f);
    for (i = 0; i < nbots && state == ST_PLAY; i++) {
        Bot *b = &bots[i];
        V3 chest = lieness(i) > 0.5f ? add(b->pos, v3(0, 0.3f, 0)) : add(b->pos, v3(0, 1.1f, 0));
        float dmg;
        if (!b->alive) continue;                               /* granat rani tez swoich */
        d = len(sub(chest, o));
        if (d > 6.7f || !visible(o, chest)) continue;
        dmg = throughArmor(b, W_HE, WEAP[W_HE].dmg * expf(-d * d / (2 * sig * sig)), HG_CHEST);
        if (dmg >= 1) {
            woundBlast(i, o, dmg); damageBot(i, dmg, HG_CHEST, chest, W_HE);
            if (bots[i].alive && dmg >= WEAP[W_HE].dmg / 3.0f) blastStun(i, dmg, o);
        }
    }
    {
        V3 me = add(ppos, v3(0, 1.1f, 0));
        d = len(sub(me, o));
        if (d <= 6.7f && visible(o, me) && state == ST_PLAY && !pdead) {
            float dmg = WEAP[W_HE].dmg * expf(-d * d / (2 * sig * sig));
            if (armor > 0) {
                float through = dmg * WEAP[W_HE].pen;
                armor = clampf(armor - (dmg - through) * 0.5f, 0, 100);
                dmg = through;
            }
            if (dmg >= 1) {
                dmgFlash = 0.4f;
                hurtFrom(o, dmg, -1);
                blastShake(o, dmg);
                play(S_HURT, 0.7f);
                woundBlast(PLAYER, o, dmg);
                applyDamage(PLAYER, floorf(dmg), -1, W_HE, 0);
                if (!pdead && dmg >= WEAP[W_HE].dmg / 3.0f) blastStun(PLAYER, dmg, o);
            }
        }
    }
    noise(at, playerSide);
}

static void popFlash(V3 at)
{
    V3 o = add(at, v3(0, 0.2f, 0)), me = add(ppos, v3(0, eye, 0));
    int i;
    soundAt(o, S_BANG, 0.9f, GUN_RANGE);
    spawnParts(o, 1, 1, 1, 20);
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        V3 head = add(b->pos, v3(0, 1.6f, 0));
        V3 to = sub(o, head);
        float d = len(to), face;
        if (!b->alive || d > 22 || !visible(o, head) || smoked(o, head)) continue;
        face = d > 0.01f ? (sinf(b->yaw) * to.x - cosf(b->yaw) * to.z) / d : 1;
        b->blind = (face > 0 ? 4.0f : 1.8f) * clampf(1.25f - d / 28.0f, 0.3f, 1.0f);
        if (b->side != playerSide) { stats[PLAYER].ef++; flashedBy[i] = PLAYER; }
        b->react = 0;
    }
    {
        V3 to = sub(o, me);
        float d = len(to);
        if (!pdead && d < 22 && visible(o, me) && !smoked(o, me)) {
            V3 look = dirFrom(yaw, pitch);
            float dot = d > 0.01f ? (look.x * to.x + look.y * to.y + look.z * to.z) / d : 1;
            whiteT = (dot > 0.35f ? 2.8f : 0.7f) * clampf(1.25f - d / 28.0f, 0.3f, 1.0f);
        }
    }
}

static void updateNades(float dt)
{
    int i, k, nsub;
    for (i = 0; i < MAX_NADES; i++) {
        Nade *n = &flying[i];
        if (!n->live) continue;
        { float sp0 = len(n->v) * dt / 0.04f; nsub = sp0 > 3.0f ? (sp0 > 40.0f ? 40 : (int)sp0 + 1) : 3; }      /* krok najwyzej ok. 4 cm */
        for (k = 0; k < nsub; k++) {
            float h = dt / nsub;
            V3 p;
            n->v.y -= 14.0f * h;
            p = n->p; p.x += n->v.x * h;
            if (solidAt(p)) n->v.x *= -0.45f; else n->p.x = p.x;
            p = n->p; p.z += n->v.z * h;
            if (solidAt(p)) n->v.z *= -0.45f; else n->p.z = p.z;
            p = n->p; p.y += n->v.y * h;
            if (p.y < 0.06f || terrainPoint(v3(p.x, p.y - 0.06f, p.z)) || solidAt(p)) {
                if (n->v.y < -2.0f) soundAt(n->p, S_CLICK, 0.5f, VOICE_RANGE);
                n->v.y *= -0.40f;
                n->v.x *= 0.82f; n->v.z *= 0.82f;
            } else n->p.y = p.y;
        }
        n->spin += dt * len(n->v) * 90;
        n->fuse -= dt;
        if (n->fuse > 0) continue;
        n->live = 0;
        if (n->type == 0) explodeHE(n->p);
        else if (n->type == 1) popFlash(n->p);
        else {
            for (k = 0; k < MAX_CLOUDS - 1; k++)
                if (clouds[k].t <= 0) break;
            clouds[k].p = v3(n->p.x, pointFloor(n->p), n->p.z);
            clouds[k].t = SMOKE_TIME;
            clouds[k].id = ++cloudSerial;
            soundAt(clouds[k].p, S_SMOKE, 0.8f, SMOKE_RANGE);
        }
    }
    for (i = 0; i < MAX_CLOUDS; i++)
        if (clouds[i].t > 0) clouds[i].t -= dt;
    if (boomT > 0) boomT -= dt;
}
