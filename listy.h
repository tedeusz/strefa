/* listy.h - listy druzyn jak w CS: po lewej swoi (ze szczegolami), po prawej przeciwnicy (tylko zyje / nie).
 * Przy kazdym buzki tych, ktorych zalatwil w tej rundzie. Wlaczany w hud.h przed drawHud. */

#define LIST_TOP 241
#define LIST_W 268
#define LIST_ITEM 32                       /* kolumna na podniesiony przedmiot */
#define LIST_FOE_W 184

static GLuint iconLists;
static unsigned char iconMade[NCHAR * MINI_LEVELS];

/* glowa postaci w okienku; hurt: krew jak na miniaturce. Model liczony raz, potem z listy wyswietlania */
static void charIcon(int x, int y, int w, int h, int ch, int hurt)
{
    int k = ch * MINI_LEVELS + hurt;
    float half = 0.0170f;
    if (w < 4 || h < 4 || ch < 0 || ch >= NCHAR) return;
    if (!iconLists) iconLists = glGenLists(NCHAR * MINI_LEVELS);
    begin3d(x, y, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-half * w / h, half * w / h, -half, half, 0.1, 20);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0, -1.66f, -1.6f);
    glRotatef(180 + 12, 0, 1, 0);
    if (!iconMade[k]) {
        glNewList(iconLists + k, GL_COMPILE);
        bloodLook = hurt;
        drawBust(ch);
        bloodLook = 0;
        glEndList();
        iconMade[k] = 1;
    }
    glCallList(iconLists + k);
    setOrtho();
}

static void shortName(wchar_t *out, int n, const wchar_t *s, int maxw)
{
    int l;
    wcsncpy(out, s, n - 1); out[n - 1] = 0;
    if (textWidth(fontTiny, 17, FW_SEMIBOLD, out) <= maxw) return;
    for (l = (int)wcslen(out) - 1; l > 1; l--) {
        out[l] = L'.'; out[l + 1] = 0;
        if (textWidth(fontTiny, 17, FW_SEMIBOLD, out) <= maxw) return;
    }
}

static void listDot(float x, float y, float r, float cr, float cg, float cb)
{
    int k;
    glColor4f(cr, cg, cb, 1);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (k = 0; k <= 12; k++) glVertex2f(x + cosf(k * PI / 6) * r, y + sinf(k * PI / 6) * r);
    glEnd();
}

/* kamizelka, a nad nia helm, jesli jest */
static void armorIcon(float x, float y, int vest, int helm)
{
    int k;
    if (vest) {
        rect(x + 1, y + 7, 12, 9, 0.62f, 0.70f, 0.82f, 1);
        rect(x + 1, y + 4, 3, 4, 0.62f, 0.70f, 0.82f, 1);
        rect(x + 10, y + 4, 3, 4, 0.62f, 0.70f, 0.82f, 1);
    }
    if (helm) {
        glColor4f(0.95f, 0.82f, 0.35f, 1);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x + 7, y + 4);
        for (k = 0; k <= 10; k++) glVertex2f(x + 7 - cosf(k * PI / 10) * 7, y + 4 - sinf(k * PI / 10) * 7);
        glEnd();
        rect(x - 1, y + 3, 16, 2, 0.95f, 0.82f, 0.35f, 1);
    }
}

/* granat: 0 HE, 1 blyskowy, 2 dymny */
static void nadeIcon(float x, float y, int type)
{
    static const float C[3][3] = { { 0.45f, 0.72f, 0.30f }, { 0.95f, 0.95f, 1.0f }, { 0.55f, 0.62f, 0.70f } };
    listDot(x + 4, y + 7, 4.2f, C[type][0], C[type][1], C[type][2]);
    rect(x + 2, y, 4, 3, 0.75f, 0.75f, 0.75f, 1);
}

static const wchar_t *listName(int id) { return CHARS[id == PLAYER ? playerChar : bots[id].ch].name; }
static int listChar(int id) { return id == PLAYER ? playerChar : bots[id].ch; }

/* buzki ofiar z tej rundy, obok wiersza; dir: +1 w prawo, -1 w lewo */
static void killIcons(int id, float x, float y, float h, int dir)
{
    int k, n = nRoundKills[id] < MAX_ROUND_KILLS ? nRoundKills[id] : MAX_ROUND_KILLS;
    float w = n <= 5 ? 24 : 18, ih = n <= 5 ? (h < 28 ? h : 28) : h / 2 - 1;
    for (k = 0; k < n; k++) {
        float ix = x + dir * (k % 5) * (w + 2) - (dir < 0 ? w : 0), iy = y + (k / 5) * (ih + 1) + (n <= 5 ? (h - ih) / 2 : 0);
        int mate = roundKillMate[id][k];
        rect(ix, iy, w, ih, mate ? 0.70f : 0.05f, 0.05f, 0.08f, 0.60f);       /* czerwone tlo: zabil swojego */
        charIcon((int)ix, (int)iy, (int)w, (int)ih, roundKillCh[id][k], 3);
    }
}

static void mateRow(int id, float x, float y, float h)
{
    int me = id == PLAYER, alive = aliveOf(id), w;
    float hp = me ? php : bots[id].hp, nx, line = y + h - 7, right = x + LIST_W - LIST_ITEM;
    const Hands *hn = &hands[id];
    wchar_t t[96], name[40];
    int n[3] = { 0, 0, 0 }, k, i, pri, sec, vest, helm, kit;
    rect(x, y, LIST_W, h - 2, 0, 0, 0, alive ? 0.42f : 0.28f);
    if (me) rect(x, y, 3, h - 2, 1.0f, 0.85f, 0.3f, 1);
    charIcon((int)x + 4, (int)y + 1, 36, (int)h - 4, listChar(id), alive ? hurtLevel(hp) : 3);
    killIcons(id, x + LIST_W + 3, y, h - 2, 1);
    shortName(name, 40, listName(id), 138);
    if (!alive) {
        rect(x + 4, y + 1, 36, h - 4, 0, 0, 0, 0.55f);
        text(2, x + 45, y + 16, 0, 0.60f, 0.60f, 0.64f, name);
        text(2, x + 45, line + 2, 0, 0.80f, 0.35f, 0.30f, L"nie żyje");
        return;
    }
    text(2, x + 45, y + 16, 0, me ? 1.0f : 0.95f, me ? 0.90f : 0.97f, me ? 0.55f : 1.0f, name);
    swprintf(t, 96, L"%d", (int)ceilf(hp));
    text(2, right - 4, y + 16, 2, hp > 50 ? 0.55f : 1.0f, hp > 50 ? 1.0f : hp > 25 ? 0.75f : 0.35f, hp > 50 ? 0.55f : 0.25f, t);
    vest = me ? armor > 0 : bots[id].armor > 0;
    helm = me ? helmet : bots[id].helmet;
    armorIcon(right - 50, y + 4, vest, helm && vest);

    pri = me ? priW : bots[id].pri;
    sec = me ? secW : bots[id].sec;
    kit = (me ? pkit : bots[id].kit) && sideOf(id) == SIDE_LIGHT;
    if (me) for (k = 0; k < 3; k++) n[k] = nade[k];
    else n[2] = bots[id].smoke;
    nx = right - 2;
    rect(right, y + 2, LIST_ITEM - 2, h - 5, 0.30f, 0.42f, 0.58f, hn->held >= 0 ? 0.75f : 0.15f);
    if (hn->held >= 0) {
        itemZoom = 0.0125f;
        itemView((int)right, (int)y + 2, LIST_ITEM - 2, (int)h - 5, itemDef(hn->held), 35.0f);
        itemZoom = 0.022f;
    }
    if (kit) {                                           /* zestaw: niebieska walizeczka z krzyzykiem */
        nx -= 17;
        rect(nx, line - 8, 14, 11, 0.25f, 0.60f, 1.0f, 1);
        rect(nx + 4, line - 11, 6, 3, 0.25f, 0.60f, 1.0f, 1);
        rect(nx + 6, line - 6, 2, 7, 1, 1, 1, 1);
        rect(nx + 3.5f, line - 3.5f, 7, 2, 1, 1, 1, 1);
    }
    if (bombCarrier == id && bombState == BOMB_CARRIED) { nx -= 17; rect(nx, line - 9, 14, 12, 0.90f, 0.25f, 0.18f, 1); text(2, nx + 7, line + 1, 1, 1, 1, 1, L"B"); }
    for (k = 2; k >= 0; k--)
        for (i = 0; i < n[k]; i++) { nx -= 10; nadeIcon(nx, line - 9, k); }
    w = (int)(nx - (x + 45) - 4);
    if (pri >= 0 && sec >= 0) swprintf(t, 96, L"%ls · %ls", WEAP[pri].name, WEAP[sec].name);
    else swprintf(t, 96, L"%ls", pri >= 0 ? WEAP[pri].name : sec >= 0 ? WEAP[sec].name : handDef(id)->name);
    if (textWidth(fontTiny, 17, FW_SEMIBOLD, t) > w && pri >= 0) swprintf(t, 96, L"%ls", WEAP[pri].name);
    shortName(name, 40, t, w);
    text(2, x + 45, line + 2, 0, 0.78f, 0.82f, 0.90f, name);
    rect(x + 44, y, (LIST_W - LIST_ITEM - 48) * clampf(hp / 100.0f, 0, 1), 3, hp > 35 ? 0.3f : 1.0f, hp > 35 ? 0.9f : 0.25f, 0.3f, 1);
}

static void foeRow(int id, float x, float y, float h)
{
    int alive = aliveOf(id);
    wchar_t name[40];
    rect(x, y, LIST_FOE_W, h - 2, 0, 0, 0, alive ? 0.42f : 0.28f);
    charIcon((int)x + LIST_FOE_W - 40, (int)y + 1, 36, (int)h - 4, listChar(id), alive ? 0 : 3);   /* rany wroga to tajemnica */
    killIcons(id, x - 3, y, h - 2, -1);
    if (!alive) rect(x + LIST_FOE_W - 40, y + 1, 36, h - 4, 0, 0, 0, 0.55f);
    shortName(name, 40, listName(id), LIST_FOE_W - 48);
    text(2, x + LIST_FOE_W - 45, y + 16, 2, alive ? 1.0f : 0.60f, alive ? 0.93f : 0.60f, alive ? 0.85f : 0.64f, name);
    text(2, x + LIST_FOE_W - 45, y + h - 5, 2, alive ? 0.45f : 0.80f, alive ? 1.0f : 0.35f, alive ? 0.50f : 0.30f, alive ? L"żyje" : L"nie żyje");
}

static void drawTeamLists(void)
{
    int mine[MAX_BOTS + 1], foes[MAX_BOTS + 1], nm = 0, nf = 0, i;
    float h = (HBOT - 264.0f - 4.0f - LIST_TOP) / 5.0f;
#ifdef STREFA_ANDROID
    h = 44.0f;
#endif
    h = clampf(h, 36.0f, 44.0f);
    if (!playerOut) mine[nm++] = PLAYER;
    for (i = 0; i < nbots; i++) {
        if (bots[i].side == playerSide) mine[nm++] = i;
        else foes[nf++] = i;
    }
    for (i = 0; i < nm && i < 5; i++) mateRow(mine[i], HX(12), LIST_TOP + i * h, h);
    if (noteT > 0 && hands[PLAYER].held >= 0 && !pdead) return;      /* w tym miejscu sa wlasnie statystyki przedmiotu */
    for (i = 0; i < nf && i < 5; i++) foeRow(foes[i], winW - 12.0f - LIST_FOE_W, LIST_TOP + i * h, h);
}
