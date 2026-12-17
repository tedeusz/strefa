/* drabiny.h - drabiny i drzwi trybu klasycznego.
 *
 * Drabina stoi na krawedzi uskoku miedzy polem nizszym (stad sie wchodzi) i wyzszym (tam sie wychodzi); dane z mapy: LadDef.
 * Wchodzi sie, idac na nia (W), a z gory - patrzac w dol i idac w jej strone. Idziesz w gore, gdy patrzysz prosto albo w gore,
 * w dol, gdy patrzysz w dol (jak w CS); spacja albo lewy Alt odskakuje od drabiny. Na drabinie celnosc jest jak w skoku (x LAD_ACC).
 * Boty znaja drabine jako zwykle polaczenie siatki (poziomy.h) i wspinaja sie same.
 *
 * Drzwi (DoorDef): skrzydla w poprzek przejscia. Rodzaj 0: E otwiera i zamyka (boty otwieraja same, a potem zamykaja);
 * rodzaj 1: uchylona brama, stale w polowie otwarta, mozna przejsc bokiem. Skrzydlo to kilka pudelek w boxes[] (tex 100 + 16 * numer + odcinek),
 * przesuwanych razem z animacja; otwarte do konca nie przeszkadza. Nadproze (tex 0) zamyka szczeline nad drzwiami do sufitu muru.
 * W grze sieciowej drzwi nie ma (serwer ich nie zna). */

#define MAXLAD 4
#define MAXDOOR 40
#define LAD_SPEED 3.4f                 /* m/s po drabinie */
#define LAD_GAP (RADIUS + 0.05f)       /* odleglosc srodka postaci od sciany uskoku */
#define LAD_RUNG 0.55f                 /* co tyle metrow stuk szczebla */
#define DOOR_T 0.12f
#define DOOR_TIME 0.55f
#define GATE_ANG 0.96f                 /* rad: o tyle uchylone skrzydla bramy */
#define DOOR_SEG 6                     /* pudelek na skrzydlo */

typedef struct { float cx, cz, nx, nz, tx, tz, y0, y1; int lowN, upN; } LadR;
static LadR lad[MAXLAD];
static int nlad;
static float ladRung, ladS;

typedef struct {
    float cx, cz, y, len, h;           /* srodek, wysokosc podlogi, dlugosc w poprzek przejscia, wysokosc skrzydel */
    float ux, uz, nx, nz;              /* wzdluz drzwi i grubosc */
    int kind, nleaf, sect;              /* sect: brama garazowa sekcyjna - unosi sie do gory */
    float split;                        /* czesc dlugosci na skrzydlo 0 (zachodnie/polnocne); 0,5 - rowne skrzydla */
    float ang, tgt;                    /* 0 zamkniete .. 1 otwarte; cel */
    float swing;                       /* +1 / -1: ktora strona (wzdluz n) skrzydla sie odchylaja */
    float autoT;                       /* >0: otworzyl bot, zamknie sie sam po tylu sekundach bez nikogo */
    int sound;
    int glass, broken, dst;            /* glass: przeszklone drzwi tarasowe (50 HP, rozbijalne); broken: wybite na stale; dst: numer przedmiotu do rozbicia */
} DoorR;
static DoorR door[MAXDOOR];
static int ndoor;

static void drawBox(V3 a, V3 b, float r, float g, float bl, int textured, float vscale);    /* strefa.c */
static void soundAt(V3 at, int id, float vol, float range);
static void play(int id, float vol);

static int ladDx(int d) { return d == 0 ? 1 : d == 1 ? -1 : 0; }
static int ladDz(int d) { return d == 2 ? 1 : d == 3 ? -1 : 0; }

static void ladInit(void)
{
    const MapDef *m = &mapSet[curMap];
    int i;
    nlad = 0;
    onLadder = -1; ladK = climbK = 0;
    if (!m->lvl) return;
    for (i = 0; i < m->nlad && nlad < MAXLAD; i++) {
        const LadDef *d = &m->lad[i];
        LadR *L = &lad[nlad++];
        int dx = ladDx(d->dir), dz = ladDz(d->dir);
        L->cx = (d->x + 0.5f + dx * 0.5f) * CELL;
        L->cz = (d->z + 0.5f + dz * 0.5f) * CELL;
        L->nx = (float)-dx; L->nz = (float)-dz;          /* od sciany w strone wspinajacego sie */
        L->tx = (float)dz; L->tz = (float)dx;
        L->y0 = d->y0 * LU; L->y1 = d->y1 * LU;
        L->lowN = d->z * MW + d->x;
        L->upN = (d->z + dz) * MW + d->x + dx;
    }
}

/* ---------------------------------------------------------------- gracz na drabinie */
/* zwraca 1, gdy gracz wisi na drabinie w tej klatce (wtedy zwykly ruch i grawitacja sa pominiete) */
static int ladderPlayer(float dt, int can, int jump)
{
    float fwd = (keys['W'] ? 1.0f : 0.0f) - (keys['S'] ? 1.0f : 0.0f), fx = sinf(yaw), fz = -cosf(yaw);
    int i;
    if (ladCool > 0) ladCool -= dt;
    if (!can) { if (onLadder >= 0) { onLadder = -1; ladCool = 0.3f; } return 0; }
    if (onLadder < 0) {
        if (ladCool > 0 || fwd <= 0) return 0;
        for (i = 0; i < nlad; i++) {
            const LadR *L = &lad[i];
            float rx = ppos.x - L->cx, rz = ppos.z - L->cz, dn = rx * L->nx + rz * L->nz, ds = rx * L->tx + rz * L->tz;
            float face = fx * L->nx + fz * L->nz;            /* < 0: patrzy na sciane */
            if (fabsf(ds) > 0.62f) continue;
            if (dn > 0.05f && dn < 0.95f && face < -0.35f && ppos.y > L->y0 - 0.25f && ppos.y < L->y1 - 0.40f) {
                onLadder = i; ladS = clampf(ds, -0.45f, 0.45f);
            } else if (dn < 0.0f && dn > -0.85f && face > 0.35f && pitch < -0.1f && fabsf(ppos.y - L->y1) < 0.30f) {
                onLadder = i; ladS = clampf(ds, -0.45f, 0.45f);
                ppos.y = L->y1 - 0.65f;
            }
            if (onLadder >= 0) {
                onGround = 0; pvy = 0; ladRung = 0;
                play(S_RUNG, 0.45f);
                return 1;
            }
        }
        return 0;
    }
    {
        const LadR *L = &lad[onLadder];
        float mv = fwd * (pitch < -0.12f ? -1.0f : 1.0f);
        if (jump) {                                          /* odskok od drabiny */
            ppos.x += L->nx * 0.15f; ppos.z += L->nz * 0.15f;
            onLadder = -1; ladCool = 0.45f; onGround = 0; pvy = JUMP_SPEED * 0.65f;
            play(S_JUMP, 0.45f);
            return 0;
        }
        ppos.y += mv * LAD_SPEED * dt;
        if (mv > 0 && ppos.y >= L->y1 - 0.02f) {              /* wyjscie na gore: o krok od krawedzi na wyzszym polu */
            V3 q = v3(L->cx - L->nx * 0.55f + L->tx * ladS, L->y1, L->cz - L->nz * 0.55f + L->tz * ladS);
            if (!overlaps(q, 1.8f)) {
                ppos = q; onLadder = -1; ladCool = 0.3f; onGround = 1; pvy = 0;
                return 0;
            }
            ppos.y = L->y1 - 0.02f;
        }
        if (mv < 0 && ppos.y <= L->y0) {                     /* zejscie na dol */
            ppos.y = L->y0; onLadder = -1; ladCool = 0.3f; onGround = 1; pvy = 0;
            return 0;
        }
        ppos.x = L->cx + L->nx * LAD_GAP + L->tx * ladS;
        ppos.z = L->cz + L->nz * LAD_GAP + L->tz * ladS;
        onGround = 0; pvy = 0;
        ladPh += mv * dt * 7.5f;
        ladRung += fabsf(mv) * LAD_SPEED * dt;
        if (ladRung >= LAD_RUNG) {
            ladRung -= LAD_RUNG;
            play(S_RUNG, 0.35f);
            if (!keys[VK_SHIFT]) noise(ppos, playerSide);
        }
        return 1;
    }
}

static void ladderTick(float dt)
{
    ladK += ((onLadder >= 0 ? 1.0f : 0.0f) - ladK) * clampf(dt * 9.0f, 0, 1);
}

/* kamera i bron: kolysanie przy wspinaniu */
static void ladderView(float *camYaw, float *camPitch, float *camRoll)
{
    if (ladK < 0.01f) return;
    *camRoll += 1.1f * ladK * sinf(ladPh);
    *camYaw += 0.006f * ladK * sinf(ladPh * 0.5f);
    *camPitch += 0.008f * ladK * fabsf(cosf(ladPh));
}

/* ---------------------------------------------------------------- boty na drabinie */
/* czy krok s -> t to drabina; zwraca numer i kierunek (1 w gore) */
static int ladderStep(int s, int t, int *li, int *up)
{
    int i;
    for (i = 0; i < nlad; i++) {
        if (s == lad[i].lowN && t == lad[i].upN) { *li = i; *up = 1; return 1; }
        if (s == lad[i].upN && t == lad[i].lowN) { *li = i; *up = 0; return 1; }
    }
    return 0;
}

/* punkt u stop drabiny (na dole) albo przy jej krawedzi (na gorze), do ktorego bot ma podejsc */
static V3 ladderBase(int li, int up)
{
    const LadR *L = &lad[li];
    return up ? v3(L->cx + L->nx * LAD_GAP, L->y0, L->cz + L->nz * LAD_GAP) : v3(L->cx - L->nx * 0.45f, L->y1, L->cz - L->nz * 0.45f);
}

static void botLadderOn(Bot *b, int li, int up)
{
    const LadR *L = &lad[li];
    b->lad = li + 1; b->ladUp = up; b->ladS = clampf((b->pos.x - L->cx) * L->tx + (b->pos.z - L->cz) * L->tz, -0.4f, 0.4f);
    b->vel = v3(0, 0, 0);
}

/* jedna klatka wspinaczki bota; zwraca 1, gdy bot jest nadal na drabinie */
static int botClimb(Bot *b, float dt)
{
    const LadR *L = &lad[b->lad - 1];
    float prev = b->pos.y;
    b->pos.y += (b->ladUp ? 1.0f : -1.0f) * LAD_SPEED * dt;
    b->aimYaw = atan2f(-L->nx, L->nz);
    b->yaw = b->aimYaw;
    b->walk += dt * 7.5f * (b->ladUp ? 1.0f : -1.0f);
    b->stride += fabsf(b->pos.y - prev);
    if (b->stride >= LAD_RUNG) { b->stride = 0; footAt(b->pos, S_RUNG, 0.8f); }
    if (b->ladUp && b->pos.y >= L->y1) {
        b->pos = v3(L->cx - L->nx * 0.55f + L->tx * b->ladS, L->y1, L->cz - L->nz * 0.55f + L->tz * b->ladS);
        b->lad = 0;
        return 0;
    }
    if (!b->ladUp && b->pos.y <= L->y0) {
        b->pos = v3(L->cx + L->nx * 0.45f + L->tx * b->ladS, L->y0, L->cz + L->nz * 0.45f + L->tz * b->ladS);
        b->lad = 0;
        return 0;
    }
    b->pos.x = L->cx + L->nx * LAD_GAP + L->tx * b->ladS;
    b->pos.z = L->cz + L->nz * LAD_GAP + L->tz * b->ladS;
    return 1;
}

/* ---------------------------------------------------------------- drzwi: dane i pudelka */
static float doorLeafLenK(const DoorR *d, int k) { return d->nleaf == 2 ? d->len * (k ? 1.0f - d->split : d->split) : d->len; }
#define doorLeafLen(d) doorLeafLenK(d, 0)
static float doorTheta(const DoorR *d) { return d->sect ? 0.0f : d->kind == 1 ? GATE_ANG : d->ang * (PI * 0.5f); }   /* kind 1: brama na stale uchylona, kind 2: brama/furtka otwierana (E) */

/* zawias, kierunek skrzydla k (przy kacie theta) */
static void doorLeaf(const DoorR *d, int k, V3 *hinge, V3 *dir)
{
    float th = doorTheta(d), c = cosf(th), s = sinf(th) * d->swing, sg = k ? -1.0f : 1.0f;
    hinge->x = d->cx - sg * d->ux * d->len * 0.5f; hinge->z = d->cz - sg * d->uz * d->len * 0.5f; hinge->y = d->y;
    dir->x = sg * d->ux * c + d->nx * s; dir->z = sg * d->uz * c + d->nz * s; dir->y = 0;
}

static void doorBoxes(int i)
{
    DoorR *d = &door[i];
    int k, s, n;
    float L = doorLeafLen(d);
    int off = d->broken || (d->kind == 0 && d->ang > (d->sect ? 0.97f : 0.8f));               /* otwarte: pudelka znikaja (skrzydlo wzdluz sciany, brama pod sufitem) */
    float lift = d->sect ? d->ang * d->h : 0.0f;
    for (n = 0; n < nbox; n++) {
        int code = boxes[n].tex - 100 - i * 16;
        V3 h, dv;
        if (boxes[n].tex < 100 || code < 0 || code >= DOOR_SEG * 2) continue;
        k = code / DOOR_SEG; s = code % DOOR_SEG;
        if (off || k >= d->nleaf) { boxes[n].mn = v3(-100, -100, -100); boxes[n].mx = v3(-99, -99, -99); continue; }
        doorLeaf(d, k, &h, &dv);
        L = doorLeafLenK(d, k);
        {
            float x0 = h.x + dv.x * L * s / DOOR_SEG, x1 = h.x + dv.x * L * (s + 1) / DOOR_SEG;
            float z0 = h.z + dv.z * L * s / DOOR_SEG, z1 = h.z + dv.z * L * (s + 1) / DOOR_SEG, p = DOOR_T * 0.5f;
            boxes[n].mn = v3(fminf(x0, x1) - p, d->y + lift, fminf(z0, z1) - p);
            boxes[n].mx = v3(fmaxf(x0, x1) + p, d->y + d->h + lift, fmaxf(z0, z1) + p);
        }
    }
}

/* przeszklone drzwi i ich pudelko do trafiania (grubsze od skrzydel, wiec pocisk trafia je pierwsze); 1: tak, 0: zwykle drzwi, -1: koniec listy */
static int doorsGlass(int i, V3 *mn, V3 *mx, float *y)
{
    const DoorR *d;
    float hl, hn = 0.09f;
    if (i >= ndoor) return -1;
    d = &door[i];
    if (!d->glass || d->kind) return 0;
    hl = d->len * 0.5f;
    *mn = v3(d->cx - fabsf(d->ux) * hl - fabsf(d->nx) * hn, d->y, d->cz - fabsf(d->uz) * hl - fabsf(d->nz) * hn);
    *mx = v3(d->cx + fabsf(d->ux) * hl + fabsf(d->nx) * hn, d->y + d->h, d->cz + fabsf(d->uz) * hl + fabsf(d->nz) * hn);
    *y = d->y;
    return 1;
}
static void doorsLink(int i, int dd) { if (i >= 0 && i < ndoor) door[i].dst = dd; }

/* spod dachu z dekoracji (dwuspadowe 'G') nad punktem: najnizszy powyzej `above`, albo 1e9 gdy brak - nadproza drzwi nie przebijaja dachu */
static float decoRoofAt(float x, float z, float above)
{
    int n, i;
    float best = 1e9f;
    const Deco *dk = mapDeco(&mapSet[curMap], &n);
    for (i = 0; dk && i < n; i++) {
        const Deco *e = &dk[i];
        int ax = e->f & 2;
        float hu, hv, u, v, y, clip;
        if (e->k != 'G') continue;
        hu = (ax ? e->d : e->w) / 2; hv = (ax ? e->w : e->d) / 2;
        u = ax ? z - e->z : x - e->x; v = ax ? x - e->x : z - e->z;
        clip = (e->f & 32) ? e->c[3] * 0.1f : 0;
        if (fabsf(u) > hu || fabsf(v) > hv || (clip > 0 && u > hu - clip)) continue;
        y = e->y - 0.22f * MSC + (hu - fabsf(u)) * (e->h / hu);
        if (y > above && y < best) best = y;
    }
    return best;
}

/* po buildMap(), przed grafika mapy (nadproze to zwykly mur) */
static void doorsBuild(void)
{
    const MapDef *m = &mapSet[curMap];
    int i, k;
    ndoor = 0;
    if (netOn || !m->lvl) return;
    for (i = 0; i < m->ndoor && ndoor < MAXDOOR; i++) {
        const DoorDef *e = &m->door[i];
        DoorR *d = &door[ndoor];
        float x0 = e->x0 * CELL, z0 = e->z0 * CELL, x1 = (e->x1 + 1) * CELL, z1 = (e->z1 + 1) * CELL, wall, base;
        memset(d, 0, sizeof(*d));
        d->cx = (x0 + x1) * 0.5f; d->cz = (z0 + z1) * 0.5f;
        d->ux = e->axis == 0 ? 1.0f : 0.0f; d->uz = e->axis == 0 ? 0.0f : 1.0f;
        d->nx = d->uz; d->nz = d->ux;
        d->len = e->axis == 0 ? x1 - x0 : z1 - z0;
        d->glass = (e->fl & 4) != 0; d->dst = -1;
        d->kind = e->kind; d->sect = (e->fl & 2) != 0;
        if (d->kind == 2 && (e->fl & 8)) d->len = MSC < 1.0f ? CELL * 1.2f : 1.5f;             /* furtka: 1,5 m w srodku pola (w mapie realnej pole + 20%, slupki na plocie obok) */
        else if (d->kind == 2 && MSC < 1.0f && d->len > 3.0f) d->len = 4.0f;                /* mapa realna: brama 4 m (reszta pola to slupki) */
        d->split = (e->fl & 16) ? 2.0f / 3.0f : 0.5f;                                        /* 16: brama frontowa - skrzydlo zachodnie 2/3, wschodnie 1/3 */
        d->nleaf = d->len > 3.0f && !d->sect ? 2 : 1;
        d->y = (e->fl & 1) ? deckAt(e->x0, e->z0) : groundAt(e->x0, e->z0, d->cx, d->cz);
        d->swing = 1.0f;
        d->ang = d->tgt = 0;
        wall = m->wallH * MSC + d->y;
        if (!(e->fl & 1) && deckAt(e->x0, e->z0) > 0) wall = deckAt(e->x0, e->z0) - 0.3f;      /* drzwi na parterze pod stropem pietra: nadproze konczy sie pod podloga gornego pola */
        { float rf = decoRoofAt(d->cx, d->cz, d->y + 2.0f); if (rf < wall) wall = rf; }       /* pod dachem poddasza: nadproze konczy sie pod polacia */
        { float cap = (e->fl & 32) ? (d->sect ? 6.0f : 5.8f) * MSC : (d->sect ? 4.6f : 3.4f);       /* 32: wysokie drzwi (Rezydencja w skali domu) */
          d->h = wall - d->y < cap ? wall - d->y : cap; }  /* wysokosc skrzydla liczona od progu (drzwi pod stropem/dachem nie przebijaja go) */
        if (d->kind == 2) { d->h = MSC < 1.0f ? 1.78f : 2.12f; wall = d->y + d->h; d->swing = (e->fl & 64) ? 1.0f : -1.0f; }   /* 64: brama w plocie tylnym - otwiera sie na poludnie (do ogrodu) */          /* brama panelowa: wysokosc plotu, otwiera sie do wewnatrz, bez nadproza */
        base = d->y + d->h;
        if (wall > base + 0.05f && nbox < MAX_BOX - 2 * DOOR_SEG - 2) {            /* nadproze */
            Box *b = &boxes[nbox++];
            b->mn = v3(x0, base, z0); b->mx = v3(x1, wall, z1); b->tex = 0;
            if (e->fl & 128) {                                                  /* 128: nadproze grubosci muru (0,45 m) na osi drzwi, nie cale pole */
                if (e->axis == 0) { b->mn.z = d->cz - 0.225f; b->mx.z = d->cz + 0.225f; }
                else { b->mn.x = d->cx - 0.225f; b->mx.x = d->cx + 0.225f; }
            }
        }
        for (k = 0; k < DOOR_SEG * 2 && nbox < MAX_BOX; k++) {
            Box *b = &boxes[nbox++];
            b->mn = v3(-100, -100, -100); b->mx = v3(-99, -99, -99);
            b->tex = 100 + ndoor * 16 + k;
        }
        if (d->kind) d->ang = d->tgt = d->kind == 2 ? 0.0f : GATE_ANG / (PI * 0.5f);             /* brama i furtka panelowa: zamkniete na starcie */
        doorBoxes(ndoor);
        ndoor++;
    }
}

/* nowa runda: otwierane drzwi, brama i furtka zamkniete; uchylone bramy (kind 1) zostaja */
static void doorsReset(void)
{
    int i;
    for (i = 0; i < ndoor; i++) {
        if (door[i].kind == 1) continue;
        if (door[i].kind == 2) { door[i].ang = door[i].tgt = 0.0f; door[i].autoT = 0; doorBoxes(i); continue; }
        door[i].ang = door[i].tgt = 0; door[i].autoT = 0; door[i].broken = 0;
        doorBoxes(i);
    }
}

/* kto stoi w drzwiach albo na drodze skrzydla: cwiartka kola wokol kazdego zawiasu po stronie odchylenia */
static int doorBlocked(const DoorR *d)
{
    int i, k;
    float L = doorLeafLen(d);
    for (i = 0; i <= nbots; i++) {
        V3 p;
        int id = i == nbots ? PLAYER : i;
        if (!aliveOf(id)) continue;
        p = posOf(id);
        if (fabsf(p.y - d->y) > 2.0f) continue;
        if (d->sect) { float al = (p.x - d->cx) * d->ux + (p.z - d->cz) * d->uz, ac = (p.x - d->cx) * d->nx + (p.z - d->cz) * d->nz; if (fabsf(al) < d->len * 0.5f + 0.4f && fabsf(ac) < 1.0f) return 1; continue; }
        for (k = 0; k < d->nleaf; k++) {
            float sg = k ? -1.0f : 1.0f;
            float hx = d->cx - sg * d->ux * d->len * 0.5f, hz = d->cz - sg * d->uz * d->len * 0.5f;
            float a = (p.x - hx) * sg * d->ux + (p.z - hz) * sg * d->uz, b = ((p.x - hx) * d->nx + (p.z - hz) * d->nz) * d->swing;
            L = doorLeafLenK(d, k);
            if (a > -0.4f && a < L + 0.4f && b > -0.55f && sqrtf(fmaxf(a, 0) * fmaxf(a, 0) + fmaxf(b, 0) * fmaxf(b, 0)) < L + 0.35f) return 1;
        }
    }
    return 0;
}

/* ---------------------------------------------------------------- zamykanie zawsze mozliwe: kto/co stoi na drodze skrzydla, zostaje przesuniete */
/* czy punkt p lezy w obszarze ruchu skrzydla (cwiartka kola wokol zawiasu albo pas pod brama sekcyjna); pad: promien postaci/przedmiotu */
static int doorSweepK(const DoorR *d, V3 p, float pad, int *leaf, float *pa, float *pb)
{
    int k;
    if (d->sect) {
        float al = (p.x - d->cx) * d->ux + (p.z - d->cz) * d->uz, ac = (p.x - d->cx) * d->nx + (p.z - d->cz) * d->nz;
        if (fabsf(al) < d->len * 0.5f + pad && fabsf(ac) < 0.6f + pad) { *leaf = -1; *pa = al; *pb = ac; return 1; }
        return 0;
    }
    for (k = 0; k < d->nleaf; k++) {
        float sg = k ? -1.0f : 1.0f, L = doorLeafLenK(d, k);
        float hx = d->cx - sg * d->ux * d->len * 0.5f, hz = d->cz - sg * d->uz * d->len * 0.5f;
        float a = (p.x - hx) * sg * d->ux + (p.z - hz) * sg * d->uz, b = ((p.x - hx) * d->nx + (p.z - hz) * d->nz) * d->swing;
        if (a > -pad && a < L + pad && b > -0.15f - pad && sqrtf(fmaxf(a, 0) * fmaxf(a, 0) + fmaxf(b, 0) * fmaxf(b, 0)) < L + pad) { *leaf = k; *pa = a; *pb = b; return 1; }
    }
    return 0;
}
/* wolne miejsce poza obszarem skrzydla: na druga strone przejscia albo dalej od zawiasu; w ostatecznosci najblizsze wolne pole wokol */
static V3 doorClearSpot(const DoorR *d, V3 p, float pad, int actor)
{
    int leaf, k, r;
    float a, b;
    V3 c[2], best = p;
    float bd = 1e9f;
    if (!doorSweepK(d, p, pad, &leaf, &a, &b)) return p;
    if (leaf < 0) {                                       /* brama sekcyjna: przed nia albo za nia */
        float s = b >= 0 ? 1.0f : -1.0f;
        c[0] = add(p, v3(d->nx * (s * (0.6f + pad + 0.1f) - b), 0, d->nz * (s * (0.6f + pad + 0.1f) - b)));
        c[1] = add(p, v3(d->nx * (-s * (0.6f + pad + 0.1f) - b), 0, d->nz * (-s * (0.6f + pad + 0.1f) - b)));
    } else {
        float sg = leaf ? -1.0f : 1.0f, L = doorLeafLenK(d, leaf);
        float hx = d->cx - sg * d->ux * d->len * 0.5f, hz = d->cz - sg * d->uz * d->len * 0.5f;
        float ua = sg * d->ux, uza = sg * d->uz, nb = d->nx * d->swing, nzb = d->nz * d->swing;
        float aa = clampf(a, 0.3f, fmaxf(0.3f, L - 0.3f)), bb = -0.15f - pad - 0.1f;           /* przez przejscie na druga strone */
        float r0 = sqrtf(fmaxf(a, 0.05f) * fmaxf(a, 0.05f) + fmaxf(b, 0.05f) * fmaxf(b, 0.05f)), rr = L + pad + 0.15f;
        float ea = fmaxf(a, 0.05f) / r0 * rr, eb = fmaxf(b, 0.05f) / r0 * rr;                  /* dalej od zawiasu, za zasieg skrzydla */
        c[0] = v3(hx + ua * aa + nb * bb, p.y, hz + uza * aa + nzb * bb);
        c[1] = v3(hx + ua * ea + nb * eb, p.y, hz + uza * ea + nzb * eb);
    }
    for (k = 0; k < 2; k++) {
        float dd = flatDist(p, c[k]);
        if (actor && overlaps(c[k], 1.7f)) continue;
        if (doorSweepK(d, c[k], pad, &leaf, &a, &b)) continue;
        if (dd < bd) { bd = dd; best = c[k]; }
    }
    if (bd < 1e8f) return best;
    for (r = 1; r <= 12; r++)                              /* oba wyjscia zajete: najblizsze wolne miejsce wokol */
        for (k = 0; k < 16; k++) {
            float an = k * PI / 8;
            V3 q = v3(p.x + cosf(an) * r * 0.25f, p.y, p.z + sinf(an) * r * 0.25f);
            if ((actor && overlaps(q, 1.7f)) || doorSweepK(d, q, pad, &leaf, &a, &b)) continue;
            return q;
        }
    return p;
}
static V3 doorNudgeTo[MAX_BOTS + 1];
static int doorNudgeOn[MAX_BOTS + 1];
static float doorHoldT[MAXDOOR];
/* zamykane drzwi: postacie na drodze same odsuwaja sie (plynnie), przedmioty, bron i zwloki sa przesuwane przez skrzydlo; 1 - ktos jeszcze stoi na drodze */
static int doorClearWay(DoorR *d, float dt)
{
    int i, held = 0, leaf;
    float a, b;
    for (i = 0; i <= nbots; i++) {
        int id = i == nbots ? PLAYER : i;
        V3 p;
        if (id != PLAYER && id >= nbots) continue;
        if (id == PLAYER ? pdead : !bots[id].alive) {       /* zwloki: przesuwa je skrzydlo */
            if (id == PLAYER) continue;
            if (body[id].st != BD_NONE) continue;
            p = bots[id].pos;
            if (fabsf(p.y - d->y) > 2.0f || !doorSweepK(d, p, 0.25f, &leaf, &a, &b)) continue;
            {
                V3 to = doorClearSpot(d, p, 0.25f, 0), v = sub(to, p);
                float l = len(v3(v.x, 0, v.z)), st = 3.0f * dt;
                bots[id].pos = l <= st ? to : add(p, mul(v3(v.x, 0, v.z), st / l));
            }
            continue;
        }
        p = posOf(id);
        if (fabsf(p.y - d->y) > 2.0f) continue;
        if (!doorSweepK(d, p, 0.4f, &leaf, &a, &b)) { if (doorNudgeOn[i]) doorNudgeOn[i] = 0; continue; }
        held = 1;
        if (!doorNudgeOn[i]) { doorNudgeTo[i] = doorClearSpot(d, p, 0.4f, 1); doorNudgeOn[i] = 1; }
        {
            V3 v = sub(doorNudgeTo[i], p);
            float l = len(v3(v.x, 0, v.z)), st = 2.6f * dt;                 /* samoczynny krok w bok, ok. 2,6 m/s */
            V3 q = l <= st ? doorNudgeTo[i] : add(p, mul(v3(v.x, 0, v.z), st / l));
            if (l < 0.02f) { doorNudgeOn[i] = 0; continue; }
            if (id == PLAYER) { ppos.x = q.x; ppos.z = q.z; } else { bots[id].pos.x = q.x; bots[id].pos.z = q.z; }
        }
    }
    for (i = 0; i < MAX_DROPS; i++) {                        /* bron na ziemi */
        V3 to, v; float l, st = 3.0f * dt;
        if (!drops[i].on || fabsf(drops[i].p.y - d->y) > 2.0f || !doorSweepK(d, drops[i].p, 0.15f, &leaf, &a, &b)) continue;
        to = doorClearSpot(d, drops[i].p, 0.15f, 0); v = sub(to, drops[i].p); l = len(v3(v.x, 0, v.z));
        if (l > 1e-4f) { drops[i].p = l <= st ? v3(to.x, drops[i].p.y, to.z) : add(drops[i].p, mul(v3(v.x, 0, v.z), st / l)); drops[i].a = drops[i].p; }
    }
    for (i = 0; i < MAX_ITEMS; i++) {                        /* przedmioty */
        V3 to, v; float l, st = 3.0f * dt;
        if (!ground[i].on || fabsf(ground[i].p.y - d->y) > 2.0f || !doorSweepK(d, ground[i].p, 0.15f, &leaf, &a, &b)) continue;
        to = doorClearSpot(d, ground[i].p, 0.15f, 0); v = sub(to, ground[i].p); l = len(v3(v.x, 0, v.z));
        if (l > 1e-4f) ground[i].p = l <= st ? v3(to.x, ground[i].p.y, to.z) : add(ground[i].p, mul(v3(v.x, 0, v.z), st / l));
    }
    return held;
}

/* otwieranie: skrzydlo obraca sie wokol zawiasu i pcha to, co stoi na jego drodze, stycznie do luku (jak prawdziwe drzwi);
 * przy scianie (skrzydlo prawie otwarte) przedmiot zsuwa sie wzdluz sciany poza zasieg skrzydla. 1 - postaci nie da sie przesunac (skrzydlo czeka) */
static int doorPushPoint(const DoorR *d, int k, float th0, float th1, V3 *p, float pad, int actor)
{
    float sg = k ? -1.0f : 1.0f, L = doorLeafLenK(d, k);
    float hx = d->cx - sg * d->ux * d->len * 0.5f, hz = d->cz - sg * d->uz * d->len * 0.5f;
    float ux = sg * d->ux, uz = sg * d->uz, nx = d->nx * d->swing, nz = d->nz * d->swing;
    float a = (p->x - hx) * ux + (p->z - hz) * uz, b = (p->x - hx) * nx + (p->z - hz) * nz, r = sqrtf(a * a + b * b), phi, ph, rr;
    V3 q;
    if (r < 0.05f || r > L + pad || a < -pad) return 0;
    phi = atan2f(b, a);
    ph = pad / fmaxf(r, pad);                                  /* kat zajmowany przez promien postaci/przedmiotu */
    if (phi < th0 - ph - 0.02f || phi > th1 + ph) return 0;    /* poza lukiem, ktory skrzydlo zakresla w tej klatce */
    phi = th1 + ph + 0.01f; rr = r;
    if (phi > PI * 0.5f - ph) { rr = L + pad + 0.05f; phi = PI * 0.5f - pad / rr; }   /* skrzydlo docisnieteby go do sciany: zsuwa sie po skrzydle poza jego koniec */
    q = v3(hx + (ux * cosf(phi) + nx * sinf(phi)) * rr, p->y, hz + (uz * cosf(phi) + nz * sinf(phi)) * rr);
    if (actor && overlaps(q, 1.7f)) {                          /* za nim przeszkoda: probuje odsunac sie dalej od zawiasu */
        float r2 = L + pad + 0.05f, f2 = fminf(phi, PI * 0.5f - pad / r2);
        V3 q2 = v3(hx + (ux * cosf(f2) + nx * sinf(f2)) * r2, p->y, hz + (uz * cosf(f2) + nz * sinf(f2)) * r2);
        if (overlaps(q2, 1.7f)) {                            /* ciasno (mebel, sciana): najblizsze wolne miejsce poza lukiem skrzydla */
            int rr2, kk;
            for (rr2 = 1; rr2 <= 8; rr2++)
                for (kk = 0; kk < 16; kk++) {
                    float an = kk * PI / 8;
                    V3 t = v3(p->x + cosf(an) * rr2 * 0.2f, p->y, p->z + sinf(an) * rr2 * 0.2f);
                    float ta = (t.x - hx) * ux + (t.z - hz) * uz, tb = (t.x - hx) * nx + (t.z - hz) * nz;
                    if (overlaps(t, 1.7f)) continue;
                    if (ta > -pad && tb > -pad && sqrtf(ta * ta + tb * tb) < L + pad) continue;     /* wciaz w zasiegu skrzydla */
                    p->x = t.x; p->z = t.z;
                    return 0;
                }
            return 1;
        }
        q = q2;
    }
    p->x = q.x; p->z = q.z;
    return 0;
}
static int doorPushOpen(DoorR *d, float th0, float th1)
{
    int i, k, stuck = 0;
    if (d->sect || d->kind == 1) return 0;                     /* brama sekcyjna jedzie do gory: nikogo nie pcha */
    for (k = 0; k < d->nleaf; k++) {
        for (i = 0; i <= nbots; i++) {
            int id = i == nbots ? PLAYER : i;
            V3 p;
            if (id == PLAYER) { if (pdead) continue; p = ppos; }
            else { if (!bots[id].alive && body[id].st != BD_NONE) continue; p = bots[id].pos; }
            if (fabsf(p.y - d->y) > 2.0f) continue;
            {
                int alive = id == PLAYER || bots[id].alive;
                if (doorPushPoint(d, k, th0, th1, &p, alive ? 0.35f : 0.25f, alive)) { stuck = 1; continue; }
            }
            if (id == PLAYER) { ppos.x = p.x; ppos.z = p.z; } else { bots[id].pos.x = p.x; bots[id].pos.z = p.z; }
        }
        for (i = 0; i < MAX_DROPS; i++)
            if (drops[i].on && fabsf(drops[i].p.y - d->y) < 2.0f) { doorPushPoint(d, k, th0, th1, &drops[i].p, 0.15f, 0); drops[i].a = drops[i].p; }
        for (i = 0; i < MAX_ITEMS; i++)
            if (ground[i].on && fabsf(ground[i].p.y - d->y) < 2.0f) doorPushPoint(d, k, th0, th1, &ground[i].p, 0.15f, 0);
    }
    return stuck;
}

static void doorSet(int i, int open, V3 from, int bySound)
{
    DoorR *d = &door[i];
    float dn = (from.x - d->cx) * d->nx + (from.z - d->cz) * d->nz;
    if (d->kind == 1) return;
    if (open && d->kind == 0) { d->swing = dn >= 0 ? -1.0f : 1.0f; }
    d->tgt = open ? 1.0f : 0.0f;
    d->sound = 1;
    soundAt(v3(d->cx, d->y + 1.2f, d->cz), S_DOOR, 0.85f, 26.0f);
    if (bySound) noise(v3(d->cx, d->y, d->cz), playerSide);
}

/* gra sieciowa: serwer nie zna drzwi, wiec nie ma ich w ogole (przejscia otwarte) */
static void doorsOffNet(void)
{
    int i;
    for (i = 0; i < ndoor; i++) { door[i].kind = 0; door[i].ang = door[i].tgt = 1.0f; doorBoxes(i); }
    ndoor = 0;
}

static void doorsUpdate(float dt)
{
    int i, j;
    if (netOn) { doorsOffNet(); return; }
    for (i = 0; i < ndoor; i++) {
        DoorR *d = &door[i];
        float step = dt / DOOR_TIME, was = d->ang;
        if (d->kind == 1) continue;
        if (d->glass) {                                        /* szyba: pudelko do trafiania tylko, gdy drzwi stoja zamkniete; po rozbiciu drzwi znikaja */
            Dest *g = d->dst >= 0 && d->dst < ndest && dest[d->dst].door == i + 1 ? &dest[d->dst] : NULL;
            if (g && !g->alive && !d->broken) { d->broken = 1; d->ang = d->tgt = 1.0f; d->autoT = 0; doorBoxes(i); }
            if (d->broken) continue;
            if (g) {
                V3 mn, mx; float y0;
                doorsGlass(i, &mn, &mx, &y0);
                if (d->tgt > 0.0f || d->ang > 0.0f) { mn = v3(-900, -900, -900); mx = v3(-899, -899, -899); }
                boxes[g->box].mn = mn; boxes[g->box].mx = mx;
            }
        }
        for (j = 0; j < nbots; j++) {                          /* bot przy drzwiach otwiera je sam */
            V3 p = bots[j].pos;
            float rx, rz, dn, dt2;
            if (!bots[j].alive) continue;
            rx = p.x - d->cx; rz = p.z - d->cz;
            dn = rx * d->nx + rz * d->nz; dt2 = rx * d->ux + rz * d->uz;
            if (fabsf(dn) > 2.3f || fabsf(dt2) > d->len * 0.5f + 0.3f || fabsf(p.y - d->y) > 1.5f) continue;
            if (d->tgt < 0.5f) { doorSet(i, 1, p, 0); d->autoT = 4.0f; }
            else if (d->autoT > 0) d->autoT = 4.0f;
        }
        if (d->autoT > 0 && d->tgt > 0.5f) {
            d->autoT -= dt;
            if (d->autoT <= 0) { if (doorBlocked(d)) d->autoT = 1.0f; else doorSet(i, 0, v3(d->cx, 0, d->cz), 0); }
        }
        if (d->ang < d->tgt) {                                 /* otwiera sie: skrzydlo pcha to, co stoi na jego drodze; postac, ktorej nie da sie przesunac, zatrzymuje je najwyzej na 1,5 s */
            float na = fminf(d->tgt, d->ang + step);
            if (doorPushOpen(d, d->ang * PI * 0.5f, na * PI * 0.5f) && doorHoldT[i] < 1.5f) doorHoldT[i] += dt;
            else d->ang = na;
        }
        else if (d->ang > d->tgt) {                           /* zamyka sie: kto stoi na drodze, odsuwa sie sam; skrzydlo czeka na niego najwyzej 1,5 s */
            if (doorClearWay(d, dt) && doorHoldT[i] < 1.5f) doorHoldT[i] += dt;
            else d->ang = fmaxf(d->tgt, d->ang - step);
        } else doorHoldT[i] = 0;
        if (d->ang != was) doorBoxes(i);
        if (d->sound && d->ang == d->tgt) {
            d->sound = 0;
            if (d->tgt == 0) soundAt(v3(d->cx, d->y + 1.2f, d->cz), S_THUD, 0.35f, 20.0f);
        }
    }
}

/* drzwi w zasiegu E przed graczem (-1: brak) */
/* uchylona brama ma szczeline na srodku: boty prowadzone sa jej osia (wzdluz bramy), w polu bramy i w polach tuz przed i za nia */
static V3 doorSnap(V3 p)
{
    int i;
    for (i = 0; i < ndoor; i++) {
        const DoorR *d = &door[i];
        float along = (p.x - d->cx) * d->ux + (p.z - d->cz) * d->uz, across = (p.x - d->cx) * d->nx + (p.z - d->cz) * d->nz;
        int slot = d->kind == 1 || (d->kind == 2 && d->ang > 0.05f && d->ang < 0.85f);          /* uchylona brama ma szczeline na srodku */
        if (!slot || fabsf(across) > CELL * 1.5f || fabsf(along) > d->len * 0.5f + 0.01f) continue;
        p.x += -along * d->ux; p.z += -along * d->uz;
    }
    return p;
}

static int doorReach(void)
{
    int i, best = -1;
    float bd = 1e9f, fx = sinf(yaw), fz = -cosf(yaw);
    if (netOn || pdead) return -1;
    for (i = 0; i < ndoor; i++) {
        const DoorR *d = &door[i];
        float rx = ppos.x - d->cx, rz = ppos.z - d->cz, dn = rx * d->nx + rz * d->nz, dt = rx * d->ux + rz * d->uz;
        float cdt = clampf(dt, -d->len * 0.5f, d->len * 0.5f), px, pz, l;
        if (d->kind == 1 || d->broken || fabsf(ppos.y - d->y) > 1.6f || fabsf(dn) > 2.2f || fabsf(dt) > d->len * 0.5f + 0.4f) continue;
        px = d->cx + d->ux * cdt - ppos.x; pz = d->cz + d->uz * cdt - ppos.z;     /* najblizszy punkt drzwi */
        l = sqrtf(px * px + pz * pz);
        if (l > 0.3f && (px * fx + pz * fz) / l < 0.45f) continue;
        if (l < bd) { bd = l; best = i; }
    }
    return best;
}

static void doorToggle(int i)
{
    DoorR *d = &door[i];
    if (d->broken) return;
    int open = d->tgt < 0.5f;
    if (!open) doorHoldT[i] = 0;                         /* zamykanie zawsze mozliwe: stojacy w drzwiach sam sie odsunie */
    d->autoT = 0;
    doorSet(i, open, ppos, 1);
}

/* ---------------------------------------------------------------- rysowanie */
static void drawLadders(void)
{
    int i, k;
    for (i = 0; i < nlad; i++) {
        const LadR *L = &lad[i];
        float h = L->y1 - L->y0, off = 0.045f;
        float px = L->cx + L->nx * off, pz = L->cz + L->nz * off;
        for (k = -1; k <= 1; k += 2) {                   /* dwa dzwigary */
            float sx = px + L->tx * 0.34f * k, sz = pz + L->tz * 0.34f * k;
            drawBox(v3(sx - 0.035f - fabsf(L->nx) * 0.02f, L->y0, sz - 0.035f - fabsf(L->nz) * 0.02f),
                    v3(sx + 0.035f + fabsf(L->nx) * 0.02f, L->y1 + 0.55f, sz + 0.035f + fabsf(L->nz) * 0.02f), 0.58f, 0.60f, 0.64f, 0, 1);
        }
        for (k = 0; k * 0.30f + 0.2f < h + 0.5f; k++) {   /* szczeble */
            float y = L->y0 + 0.2f + k * 0.30f;
            float ax = fabsf(L->tx) * 0.34f + fabsf(L->nx) * 0.025f, az = fabsf(L->tz) * 0.34f + fabsf(L->nz) * 0.025f;
            drawBox(v3(px - ax, y - 0.02f, pz - az), v3(px + ax, y + 0.02f, pz + az), 0.50f, 0.50f, 0.54f, 0, 1);
        }
    }
}

static void drawDoors(void)
{
    int i, k;
    for (i = 0; i < ndoor; i++) {
        const DoorR *d = &door[i];
        float L = doorLeafLen(d), H = d->h, T = DOOR_T;
        float r = d->kind ? 0.34f : 0.43f, g = d->kind ? 0.38f : 0.29f, b = d->kind ? 0.36f : 0.17f;
        float hr = 0.72f, hg = 0.66f, hb = 0.30f;
        if (d->broken) continue;
        if (curMap == 35 && !d->kind) { r = 0.95f; g = 0.94f; b = 0.91f; hr = 0.92f; hg = 0.72f; hb = 0.24f; }   /* Rezydencja: biale drzwi ze zlota klamka */
        if (d->sect) {                                          /* brama sekcyjna: szare segmenty z rowkami, unosi sie pod nadproze */
            float lift = d->ang * H, hw = d->len * 0.5f;
            int q;
            if (d->ang > 0.97f) continue;
            glPushMatrix();
            glTranslatef(d->cx, d->y + lift, d->cz);
            glRotatef(atan2f(-d->uz, d->ux) * 180.0f / PI, 0, 1, 0);
            drawBox(v3(-hw, 0, -T * 0.5f), v3(hw, H, T * 0.5f), 0.27f, 0.29f, 0.32f, 0, 1);
            for (q = 1; q < 5; q++) drawBox(v3(-hw, H * q / 5.0f - 0.03f, -T * 0.5f - 0.015f), v3(hw, H * q / 5.0f + 0.03f, T * 0.5f + 0.015f), 0.12f, 0.13f, 0.15f, 0, 1);
            glPopMatrix();
            continue;
        }
        for (k = 0; k < d->nleaf; k++) {
            V3 h, dv;
            float a;
            doorLeaf(d, k, &h, &dv);
            L = doorLeafLenK(d, k);
            a = atan2f(-dv.z, dv.x) * 180.0f / PI;
            glPushMatrix();
            glTranslatef(h.x, h.y, h.z);
            glRotatef(a, 0, 1, 0);
            if (d->glass) {                                      /* przeszklone drzwi tarasowe: biale ramy, szyba, zlota klamka */
                float fw = 0.09f;
                drawBox(v3(0, 0, -T * 0.5f), v3(fw, H, T * 0.5f), 0.95f, 0.94f, 0.91f, 0, 1); drawBox(v3(L - fw, 0, -T * 0.5f), v3(L, H, T * 0.5f), 0.95f, 0.94f, 0.91f, 0, 1);
                drawBox(v3(0, 0, -T * 0.5f), v3(L, 0.42f, T * 0.5f), 0.95f, 0.94f, 0.91f, 0, 1); drawBox(v3(0, H - fw, -T * 0.5f), v3(L, H, T * 0.5f), 0.95f, 0.94f, 0.91f, 0, 1);
                drawBox(v3(0, H * 0.62f, -T * 0.5f - 0.01f), v3(L, H * 0.62f + 0.06f, T * 0.5f + 0.01f), 0.95f, 0.94f, 0.91f, 0, 1);
                drawBox(v3(L - 0.30f, 1.0f, -T * 0.5f - 0.05f), v3(L - 0.12f, 1.12f, T * 0.5f + 0.05f), 0.92f, 0.72f, 0.24f, 0, 1);
                glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                glBegin(GL_QUADS); glColor4f(0.62f, 0.80f, 0.92f, 0.32f);
                glVertex3f(fw, 0.42f, 0); glVertex3f(L - fw, 0.42f, 0); glVertex3f(L - fw, H - fw, 0); glVertex3f(fw, H - fw, 0);
                glVertex3f(fw, 0.42f, 0); glVertex3f(fw, H - fw, 0); glVertex3f(L - fw, H - fw, 0); glVertex3f(L - fw, 0.42f, 0);
                glEnd(); glDisable(GL_BLEND);
                glPopMatrix();
                continue;
            }
            if (curMap == 35 && d->kind) {                      /* Rezydencja: skrzydlo bramy/furtki jak plot - ramka z antracytowych profili i spawana siatka */
                int q, nq = (int)(L / 0.2f);
                float tt = 0.018f, wy;
                drawBox(v3(0, 0, -0.03f), v3(0.07f, H, 0.03f), 0.16f, 0.18f, 0.20f, 0, 1); drawBox(v3(L - 0.07f, 0, -0.03f), v3(L, H, 0.03f), 0.16f, 0.18f, 0.20f, 0, 1);
                drawBox(v3(0, 0.10f, -0.03f), v3(L, 0.17f, 0.03f), 0.16f, 0.18f, 0.20f, 0, 1); drawBox(v3(0, H - 0.17f, -0.03f), v3(L, H - 0.10f, 0.03f), 0.16f, 0.18f, 0.20f, 0, 1);
                for (q = 0; q < 14; q++) { wy = 0.22f + q * (H - 0.44f) / 13.0f; drawBox(v3(0.05f, wy, -tt * 0.5f), v3(L - 0.05f, wy + tt, tt * 0.5f), 0.23f, 0.25f, 0.28f, 0, 1); }
                for (q = 1; q < nq; q++) drawBox(v3(q * 0.2f, 0.17f, -tt * 0.4f), v3(q * 0.2f + 0.012f, H - 0.17f, tt * 0.4f), 0.19f, 0.21f, 0.24f, 0, 1);
                glPopMatrix();
                continue;
            }
            drawBox(v3(0, 0, -T * 0.5f), v3(L, H, T * 0.5f), r, g, b, 0, 1);
            drawBox(v3(0.10f, 0.18f, -T * 0.5f - 0.012f), v3(L - 0.10f, H * 0.47f, T * 0.5f + 0.012f), r * 0.78f, g * 0.78f, b * 0.78f, 0, 1);
            drawBox(v3(0.10f, H * 0.53f, -T * 0.5f - 0.012f), v3(L - 0.10f, H - 0.18f, T * 0.5f + 0.012f), r * 0.78f, g * 0.78f, b * 0.78f, 0, 1);
            if (!d->kind) drawBox(v3(L - 0.30f, 1.0f, -T * 0.5f - 0.05f), v3(L - 0.12f, 1.12f, T * 0.5f + 0.05f), hr, hg, hb, 0, 1);
            glPopMatrix();
        }
    }
}

/* dwie linie podpowiedzi przy drzwiach (E) */
static const wchar_t *doorHint(int i)
{
    if (door[i].kind == 2) return door[i].tgt > 0.5f ? (door[i].len < 2.0f ? L"E - zamknij furtkę" : L"E - zamknij bramę") : (door[i].len < 2.0f ? L"E - otwórz furtkę" : L"E - otwórz bramę");
    return door[i].tgt > 0.5f ? L"E - zamknij drzwi" : L"E - otwórz drzwi";
}
