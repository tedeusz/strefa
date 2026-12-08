/* hud.h - menu, wybor postaci i mapy, zakupy, informacje na ekranie.
 * Wlaczany w strefa.c po funkcjach rect() i text(). */

#ifndef STREFA_WERSJA
#define STREFA_WERSJA L""
#endif

static const wchar_t *DIFF[4] = { L"dziecko", L"łatwy", L"normalny", L"trudny" };
static const float SIDE_COL[2][3] = { { 1.0f, 0.66f, 0.22f }, { 0.50f, 0.74f, 1.0f } };      /* ciemni, jasni */
#define MAP_COLS 8

/* gdzie stoja stale elementy: na telefonie dol ekranu zajmuja kciuki i pasek broni */
#ifdef STREFA_ANDROID
#define HX(v) ((v) + 184)
#define HBOT 272
#define AMMO_Y 146
#define NADE_Y 174
#define MONEY_Y 90
#define POP_Y 118
#define BUYHINT_Y (winH - 80.0f)
#define FEED_Y 216
#define CODE_X (cx - 330)
#else
#define HX(v) v
#define HBOT winH
#define AMMO_Y winH - 28.0f
#define NADE_Y winH - 56.0f
#define MONEY_Y winH - 82.0f
#define POP_Y winH - 110.0f
#define BUYHINT_Y winH - 14.0f
#define FEED_Y 96
#define CODE_X cx + 230
#endif
static void setOrtho(void)
{
    glViewport(0, 0, winW, winH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, winW, winH, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

/* podpis wysrodkowany; gdy sie nie miesci, dzielony na spacji na dwa wiersze */
static void textFit(float cx, float y, float maxw, float r, float g, float b, const wchar_t *s)
{
    wchar_t first[48];
    const wchar_t *sp = wcschr(s, L' ');
    if (!sp || textWidth(fontTiny, 17, FW_SEMIBOLD, s) <= maxw) { text(2, cx, y, 1, r, g, b, s); return; }
    {
        const wchar_t *p, *best = sp;
        int n;
        for (p = sp; p; p = wcschr(p + 1, L' '))                      /* spacja najblizej srodka */
            if (fabs((double)(p - s) - wcslen(s) / 2.0) < fabs((double)(best - s) - wcslen(s) / 2.0)) best = p;
        n = (int)(best - s);
        if (n > 47) n = 47;
        wcsncpy(first, s, n); first[n] = 0;
        text(2, cx, y - 16, 1, r, g, b, first);
        text(2, cx, y, 1, r, g, b, best + 1);
    }
}

/* model 3D w prostokacie ekranu */
static void begin3d(int x, int y, int w, int h)
{
    glViewport(x, winH - y - h, w, h);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, winH - y - h, w, h);
    glClear(GL_DEPTH_BUFFER_BIT);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

static int wornKit;     /* miniatura w grze: postac niesie zestaw */
static int miniLive;    /* miniatura w grze: zywa, animowana */

#include "miniatura.h"

/* bryzgi krwi i czerwona poswiata na okienku miniatury */
static void miniOverlay(float x, float y, float w, float h, int level, float flinch, float t)
{
    /* x, y w ulamkach okienka, promien w pikselach; kolejne poziomy dodaja plamy */
    static const float S[14][3] = { {0.07f,0.82f,5}, {0.12f,0.90f,3},
        {0.92f,0.12f,9}, {0.86f,0.22f,4}, {0.05f,0.35f,6}, {0.95f,0.62f,5},
        {0.10f,0.14f,12}, {0.19f,0.07f,5}, {0.90f,0.86f,13}, {0.80f,0.93f,6}, {0.97f,0.40f,7}, {0.03f,0.62f,8}, {0.30f,0.95f,5}, {0.68f,0.04f,6} };
    int n = level <= 0 ? 0 : level == 1 ? 2 : level == 2 ? 6 : 14, i, k;
    for (i = 0; i < n; i++) {
        float cx = x + S[i][0] * w, cy = y + S[i][1] * h, r = S[i][2];
        glColor4f(0.58f, 0.02f, 0.03f, 0.88f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (k = 0; k <= 14; k++) {
            float a = k * 2 * PI / 14, q = r * (0.7f + 0.6f * fabsf(sinf((k % 14) * 2.1f + i)));
            glVertex2f(cx + cosf(a) * q, cy + sinf(a) * q);
        }
        glEnd();
        if (r > 8) rect(cx - 1.5f, cy, 3, r * 2.2f, 0.52f, 0.02f, 0.03f, 0.85f);         /* zaciek */
    }
    if (level >= 3) {                                   /* pulsujaca ramka, jak bicie serca */
        float a = 0.30f + 0.45f * powf(fabsf(sinf(t * 3.8f)), 4.0f);
        for (k = 0; k < 4; k++) {
            float e = k * 4.0f, al = a * (1 - k * 0.23f);
            rect(x + e, y + e, w - 2 * e, 4, 0.9f, 0.0f, 0.0f, al);
            rect(x + e, y + h - e - 4, w - 2 * e, 4, 0.9f, 0.0f, 0.0f, al);
            rect(x + e, y + e + 4, 4, h - 2 * e - 8, 0.9f, 0.0f, 0.0f, al);
            rect(x + w - e - 4, y + e + 4, 4, h - 2 * e - 8, 0.9f, 0.0f, 0.0f, al);
        }
    }
    if (flinch > 0) rect(x, y, w, h, 0.85f, 0.0f, 0.0f, 0.35f * flinch);
}

/* full = cala sylwetka, inaczej popiersie */
static void portrait(int x, int y, int w, int h, int id, int full, float turn)
{
    float dist = full ? 4.0f : 1.6f, mid = full ? 1.10f : (h < 110 ? 1.76f : 1.70f), half = (full ? 0.31f : (h < 110 ? 0.225f : 0.272f)) * 0.1f;
    if (w < 4 || h < 4) return;
    if (miniLive) { mid = 1.65f; half = 0.030f; }       /* szerszy kadr: widac rece */
    begin3d(x, y, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-half * w / h, half * w / h, -half, half, 0.1, 20);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0, -mid, -dist);
    glRotatef(180 + turn, 0, 1, 0);
#ifdef R2_BUILD
    if (r2Ok && r2On) { tzEnsure(id); r2PortraitBegin(); }
#endif
    if (miniLive) { woundOf = PLAYER; drawMiniature(id, hurtLevel(php), miniT, miniFlinch); woundOf = -1; }
    else if (full) drawCharacter(id, 0, 0);
    else drawBust(id);
    if (wornKit && !miniLive) drawBackKit(curMap, id);
#ifdef R2_BUILD
    if (r2Ok && r2On) r2PortraitEnd();
#endif
    setOrtho();
}

/* obracajacy sie przedmiot w okienku */
static float itemZoom = 0.022f;          /* mniejsza wartosc: przedmiot wiekszy w okienku (lista druzyny) */

static void itemView(int x, int y, int w, int h, const ItemDef *d, float turn)
{
    if (w < 4 || h < 4) return;
    begin3d(x, y, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-itemZoom * w / h, itemZoom * w / h, -itemZoom, itemZoom, 0.1, 20);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0, 0, -1.5f);
    glRotatef(18, 1, 0, 0);
    glRotatef(turn, 0, 1, 0);
    glRotatef(-28, 0, 0, 1);
    itemModel(d);
    setOrtho();
}

/* okienko po podniesieniu: obraz przedmiotu, nazwa i sila trafienia */
static void drawPickNote(void)
{
    const ItemDef *d;
    float x, y = winH / 2.0f - 130, slide;
    int k, dmg;
    wchar_t t[64];
    if (noteT <= 0 || hands[PLAYER].held < 0 || pdead) return;
    d = itemDef(hands[PLAYER].held);
    dmg = itemDamage(d);
    slide = clampf((2.2f - noteT) / 0.18f, 0, 1) * clampf(noteT / 0.25f, 0, 1);
#ifdef STREFA_ANDROID
    x = winW - 540.0f; y = 92.0f - 320.0f * (1.0f - slide);              /* z gory, zeby nie zaslaniac przyciskow */
#else
    x = winW - 244.0f * slide;
#endif
    rect(x, y, 232, 214, 0, 0, 0, 0.62f);
    rect(x + 12, y + 30, 208, 118, 0.30f, 0.42f, 0.58f, 0.90f);              /* jasniejsze tlo pod obrazkiem */
    rect(x, y, 4, 214, 1.0f, 0.80f, 0.25f, 1);
    text(2, x + 118, y + 22, 1, 1.0f, 0.85f, 0.35f, noteTook ? L"PODNIESIONO" : L"W DŁONI");
    itemView((int)x + 12, (int)y + 30, 208, 118, d, (2.2f - noteT) * 150.0f);
    textFit(x + 118, y + 168, 220, 1, 1, 1, d->name);
    swprintf(t, 64, L"Trafienie: %d zdrowia", dmg);
    text(2, x + 118, y + 190, 1, 0.8f, 0.9f, 1.0f, t);
    for (k = 0; k < 20; k++) {                                  /* pasek niebezpieczenstwa: 20 kratek po 5 */
        int on = k * 5 < dmg;
        rect(x + 18 + k * 10, y + 198, 8, 8, on ? 1.0f : 0.25f, on ? 0.90f - k * 0.037f : 0.25f, on ? 0.15f : 0.28f, 1);
    }
}

/* pochwala po celnym rzucie: niski, polprzezroczysty pasek nad celownikiem */
static void drawPraise(void)
{
    const ItemDef *d;
    float age, in, a, x, y, w = 330, h = 74;
    int dmg;
    wchar_t t[64];
    if (praiseT <= 0 || pdead) return;
    d = itemDef(praiseKind);
    dmg = itemDamage(d);
    age = PRAISE_TIME - praiseT;
    in = clampf(age / 0.15f, 0, 1);
    a = clampf(praiseT / 0.35f, 0, 1);
    x = winW / 2.0f - w / 2;
    y = winH / 2.0f - 214 - (1 - in) * 26;
    if (y < 78) y = 78;
    rect(x, y, w, h, 0, 0, 0, 0.45f * a);
    rect(x, y + h - 3, w * clampf(praiseT / PRAISE_TIME, 0, 1), 3, 1.0f, 0.80f, 0.25f, a);
    if (praiseT < 0.12f) return;
    rect(x + 6, y + 5, 66, 64, 0.42f, 0.54f, 0.70f, 0.85f * a);          /* jasne tlo, zeby ciemna rzecz bylo widac */
    itemView((int)x + 6, (int)y + 5, 66, 64, d, age * 220.0f);
    text(0, x + 80, y + 28, 0, 1.0f, 0.84f, 0.22f,
         praiseKill ? L"NOKAUT! Pozamiatane!" : dmg >= 60 ? L"MISTRZOWSKI RZUT!" : dmg >= 25 ? L"ŚWIETNY RZUT!" : L"TRAFIONY!");
    swprintf(t, 64, L"-%d", dmg);
    text(1, x + w - 12, y + 58, 2, 1.0f, 0.38f, 0.30f, t);
    {
        wchar_t name[28];
        wcsncpy(name, d->name, 22); name[22] = 0;
        text(2, x + 80, y + 55, 0, 0.92f, 0.95f, 1.0f, name);
    }
}

/* trzy sekundy po smierci: zabojca w pelnej okazalosci szydzi z gracza. Gdy w tym czasie cos go trafi (twoj rzucony przedmiot, kolega, granat,
 * wybuch bomby), poza plynnie przechodzi w uderzenie w dana czesc ciala, a przy zgonie w upadek; czas okienka liczy sie od nowa. */

static void drawDeadCam(void)
{
    static const wchar_t *JEER[MOCKS] = { L"HA HA HA HA!", L"NA, NA, NA, NA!", L"ALE ŁATWIZNA!", L"PA, PA!" };
    float age, grow, h, w, x, y, cx = winW / 2.0f, hop, hk = 0, fall = 0, calm, zoomOut = 0;
    int over = phase == PH_OVER, hurt = deadCamHitT >= 0;
    wchar_t t[128];
    if (deadCamT <= 0 || !pdead || state != ST_PLAY) return;
    age = deadCamAge;
    if (hurt) {
        float ramp = smooth01(deadCamHitT / 0.14f);
        hk = deadCamFatal ? ramp : ramp * (1 - smooth01((deadCamHitT - 0.30f) / 0.6f));
        if (deadCamFatal) { fall = smooth01((deadCamHitT - 0.20f) / 1.0f); zoomOut = smooth01(deadCamHitT / 0.45f); }      /* upadek: kamera sie odsuwa, zeby bylo widac cale cialo */
    }
    calm = 1 - hk;
    grow = 0.7f + 0.3f * clampf(age / 0.22f, 0, 1);
    h = (over ? winH * 0.46f : winH * 0.55f) * grow;
    w = h * 0.88f;
    x = cx - w / 2;
    y = over ? winH - h - 176.0f : winH / 2.0f - h * 0.55f;    /* po koncu rundy nizej, pod wynikiem */
    rect(x - 8, y - 44, w + 16, h + 88, 0.05f, 0.02f, 0.03f, 0.62f);
    rect(x - 8, y - 44, w + 16, 4, SIDE_COL[deadCamSide][0], SIDE_COL[deadCamSide][1], SIDE_COL[deadCamSide][2], 1);
    if (hurt && deadCamFatal) swprintf(t, 128, L"Padł: %ls  (%ls)", deadCamName, deadCamBy);
    else if (hurt) swprintf(t, 128, L"Oberwał: %ls  (%ls)", deadCamName, deadCamBy);
    else swprintf(t, 128, L"Załatwia Cię: %ls  (%ls)", deadCamName, deadCamWith);
    if (textWidth(fontSmall, 22, FW_SEMIBOLD, t) <= w + 8) text(0, cx, y - 14, 1, SIDE_COL[deadCamSide][0], SIDE_COL[deadCamSide][1], SIDE_COL[deadCamSide][2], t);
    else textFit(cx, y - 14, w + 8, SIDE_COL[deadCamSide][0], SIDE_COL[deadCamSide][1], SIDE_COL[deadCamSide][2], t);
    hop = deadCamMock == 0 ? fabsf(sinf(age * 15)) * 0.025f : deadCamMock == 2 ? fabsf(sinf(age * 9)) * 0.10f : 0.012f * sinf(age * 7);
    if (w >= 4 && h >= 4) {
        float half = 0.66f * 0.1f / 3.0f * (1 + 0.95f * zoomOut), dir = deadCamBack ? -1.0f : 1.0f;
        begin3d((int)x, (int)y, (int)w, (int)h);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glFrustum(-half * w / h, half * w / h, -half, half, 0.1, 20);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0, -1.43f + 0.62f * zoomOut, -3.0f);
        glTranslatef((deadCamMock == 2 ? 0.09f * sinf(age * 4.5f) : 0) * calm, hop * calm, 0);
        glRotatef(180 + (deadCamMock == 2 ? 24 * sinf(age * 4.5f) : deadCamMock == 3 ? -12 : 8 * sinf(age * 3)) * calm, 0, 1, 0);
        if (hk > 0) {                                               /* reakcja calego ciala na uderzenie w dana czesc */
            int p = deadCamPart;
            if (deadCamBlast) { glTranslatef(0, 0.12f * hk, 0); glRotatef(-14 * hk, 1, 0, 0); }
            else if (p == WP_HEAD) { glTranslatef(0, 0.9f, 0); glRotatef(-9 * dir * hk, 1, 0, 0); glTranslatef(0, -0.9f, 0); }
            else if (p >= WP_THIGH_R && p <= WP_SHIN_L) { glTranslatef(0, -0.26f * hk, 0); glRotatef(deadCamLat * 9 * hk, 0, 0, 1); }
            else if (p >= WP_UPARM_R) { glTranslatef(0, 0.9f, 0); glRotatef(deadCamLat * 10 * hk, 0, 0, 1); glTranslatef(0, -0.9f, 0); }
            else { glTranslatef(0, 0.9f, 0); glRotatef(-30 * dir * hk, 1, 0, 0); glRotatef(deadCamLat * 6 * hk, 0, 0, 1); glTranslatef(0, -0.9f, 0); }
        }
        if (fall > 0) {                                           /* upadek bokiem do kamery i wysrodkowany, zeby lezacego bylo widac */
            static const float SHIFT[FALL_COUNT] = { -0.80f, 1.05f, 0.80f, -0.80f, -0.80f, 1.05f, -0.3f };   /* BACK FACE LEFT RIGHT SPIN KNEES FLIP */
            glTranslatef(SHIFT[deadCamFall] * fall, 0, 0);
            if (deadCamFall != FALL_LEFT && deadCamFall != FALL_RIGHT) glRotatef(80 * fall, 0, 1, 0);
            fallPose(deadCamFall, fall, 0);
        }
        mockPose = deadCamMock;
        mockT = age;
        if (hurt) { mockHitPart = deadCamPart; mockHit = hk; mockHitBack = deadCamBack ? 1.0f : 0.0f; mockHitSide = deadCamLat; }
        bloodLook = hurt && deadCamFatal ? 3 : hurtLevel(deadCamHp);
        woundOf = deadCamId;
#ifdef R2_BUILD
        if (r2Ok && r2On) { tzEnsure(deadCamCh); r2PortraitBegin(); }          /* ta sama glowa 2.0 co w swiecie */
#endif
        drawCharacter(deadCamCh, 0, 0);
#ifdef R2_BUILD
        if (r2Ok && r2On) r2PortraitEnd();
#endif
        woundOf = -1;
        bloodLook = 0;
        mockPose = -1;
        mockHitPart = -1; mockHit = 0;
        setOrtho();
    }
    if (hurt) {
        swprintf(t, 128, deadCamFatal ? L"PADŁ!  -%d  %ls" : L"-%d  %ls", (int)deadCamDmg, WP_NAME[deadCamPart]);
        text(0, cx, y + h + 30, 1, 1.0f, 0.38f, 0.30f, t);
    } else text(0, cx + sinf(age * 22) * 5.0f, y + h + 30 - fabsf(sinf(age * 11)) * 8.0f, 1, 1.0f, 0.86f, 0.25f, JEER[deadCamMock]);
}

/* super radosc: zabiles po wlasnej smierci (rzucony przedmiot, granat w locie), tekst w klimacie twojej postaci */
static void drawJoy(void)
{
    float a, pop, cx = winW / 2.0f, y, wob;
    wchar_t t[160];
    if (joyT <= 0 || state != ST_PLAY || joyCh < 0 || joyCh >= NCHAR) return;
    a = clampf(joyT / 0.5f, 0, 1);
    pop = 0.85f + 0.15f * smooth01(joyAge / 0.2f);
    wob = sinf(joyAge * 14.0f) * 3.0f * clampf(1 - joyAge / 1.2f, 0, 1);
    y = 56.0f - (1 - smooth01(joyAge / 0.25f)) * 24.0f;
    rect(cx - 330 * pop, y - 42, 660 * pop, 96, 0.10f, 0.07f, 0.0f, 0.70f * a);
    rect(cx - 330 * pop, y - 42, 660 * pop, 4, 1.0f, 0.82f, 0.22f, a);
    swprintf(t, 160, L"ZZA GROBU!  %ls  (%ls)", joyVictim, joyWith);
    text(0, cx + wob, y - 14, 1, 1.0f, 0.86f, 0.25f, t);
    textFit(cx + wob, y + 22 + sinf(joyAge * 9) * 2.0f, 620 * pop, 1.0f, 0.97f, 0.85f, SEEBOMB[joyCh][BMB_JOY].text);
}

static int propIcon;     /* ikonka na miniaturze: wieksza i na ukos */

/* bomba albo zestaw obracane w okienku */
static void propView(int x, int y, int w, int h, int kit, float turn)
{
    if (w < 4 || h < 4) return;
    begin3d(x, y, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    {
        float half = (kit ? (propIcon ? 0.15f : 0.20f) : 0.40f) * 0.1f / 1.5f;
        glFrustum(-half * w / h, half * w / h, -half, half, 0.1, 20);
    }
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0, kit ? 0.0f : -0.02f, -1.5f);
    glRotatef(24, 1, 0, 0);
    if (propIcon) glRotatef(38, 0, 0, 1);
    glRotatef(turn, 0, 1, 0);
    if (kit) { glRotatef(90, 0, 1, 0); drawKitProp(curMap); }
    else { glTranslatef(0, -0.19f, -0.04f); drawBombProp(curMap, 4, 1); }
    setOrtho();
}

/* ---------------------------------------------------------------- wybor postaci: dwie kolumny druzyn */
static int charAllowed(int i) { return !halftime || (isDark(i) ? SIDE_DARK : SIDE_LIGHT) == playerSide; }

/* pozycja w siatce: kolumny 0-3 ciemni, 4-7 jasni */
static void charGrid(int i, int *col, int *row)
{
    int k, n = 0;
    for (k = 0; k < i; k++) n += isDark(k) == isDark(i);
    *col = n % 4 + (isDark(i) ? 0 : 4);
    *row = n / 4;
}

static void charCell(int i, int *x, int *y, int *w, int *h)
{
    int col, row, gap = 14;
    charGrid(i, &col, &row);
    *w = ((int)(winW * 0.69f) - gap) / 8;
    *h = (winH - 140) / 6;
    *x = (int)(winW * 0.012f) + col * *w + (col >= 4 ? gap : 0);
    *y = 108 + row * *h;
}

/* strzalki: najblizsza postac w danym kierunku */
static int charStep(int from, int dx, int dy)
{
    int c0, r0, i, best = from, bestScore = 1000;
    charGrid(from, &c0, &r0);
    for (i = 0; i < NCHAR; i++) {
        int c, r, along, across, sc;
        if (i == from || !charAllowed(i)) continue;
        charGrid(i, &c, &r);
        along = dx ? (c - c0) * dx : (r - r0) * dy;
        across = dx ? abs(r - r0) : abs(c - c0);
        if (along <= 0) continue;
        sc = along + across * 10;
        if (sc < bestScore) { bestScore = sc; best = i; }
    }
    return best;
}

static void drawSelect(void)
{
    float cx = winW / 2.0f;
    int i, x, y, w, h, s, side = isDark(playerChar) ? SIDE_DARK : SIDE_LIGHT;
    wchar_t t[128];
    rect(0, 0, (float)winW, (float)winH, 0.05f, 0.06f, 0.09f, 0.92f);
    if (halftime) {
        swprintf(t, 128, L"Zmiana stron  %d : %d  -  teraz grasz po stronie: %ls", score[0], score[1], SIDE_NAME[playerSide]);
        text(0, cx, 40, 1, 1.0f, 0.65f, 0.15f, t);
    } else text(1, cx, 52, 1, 1.0f, 0.65f, 0.15f, L"Wybierz postać");
    for (s = 0; s < 2; s++) {
        int bw = ((int)(winW * 0.69f) - 14) / 2;
        x = (int)(winW * 0.012f) + s * (bw + 14);
        rect((float)x + 3, 70, (float)bw - 6, 32, SIDE_COL[s][0] * 0.35f, SIDE_COL[s][1] * 0.35f, SIDE_COL[s][2] * 0.35f, 1);
        text(0, x + bw / 2.0f, 94, 1, SIDE_COL[s][0], SIDE_COL[s][1], SIDE_COL[s][2], s == SIDE_DARK ? L"CIEMNI  (podkładają bombę)" : L"JAŚNI  (bronią i rozbrajają)");
    }
    for (i = 0; i < NCHAR; i++) {
        int ok = charAllowed(i), dark = isDark(i);
        charCell(i, &x, &y, &w, &h);
        if (i == playerChar) rect((float)x + 1, (float)y + 1, (float)w - 2, (float)h - 2, 1.0f, 0.65f, 0.15f, 0.95f);
        rect((float)x + 3, (float)y + 3, (float)w - 6, (float)h - 6, dark ? 0.12f : 0.24f, dark ? 0.12f : 0.30f, dark ? 0.15f : 0.40f, 1);
        portrait(x + 3, y + 3, w - 6, h - 24, i, 0, 0);
        if (!ok) rect((float)x + 3, (float)y + 3, (float)w - 6, (float)h - 6, 0.03f, 0.03f, 0.05f, 0.75f);
        textFit(x + w / 2.0f, (float)(y + h - 8), (float)w - 6, 1, 1, 1, CHARS[i].name);
    }
    x = (int)(winW * 0.72f); w = (int)(winW * 0.26f);
    rect((float)x, 70, (float)w, (float)winH - 190, 0.13f, 0.17f, 0.24f, 1);
    portrait(x, 74, w, winH - 198, playerChar, 1, sinf((GetTickCount() % 6000) / 6000.0f * 2 * PI) * 35);
    text(0, x + w / 2.0f, winH - 90.0f, 1, 1, 1, 1, CHARS[playerChar].name);
    text(0, x + w / 2.0f, winH - 62.0f, 1, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], side == SIDE_DARK ? L"drużyna: Ciemni" : L"drużyna: Jaśni");
#ifndef STREFA_ANDROID
    text(0, x + w / 2.0f, winH - 34.0f, 1, 0.4f, 1.0f, 0.5f, halftime ? L"ENTER - graj dalej" : L"ENTER - dalej (mapa)");
    text(2, winW * 0.36f, winH - 12.0f, 1, 0.75f, 0.75f, 0.75f, halftime ? L"Mysz lub strzałki - wybór     L - losowo     M - przerwij mecz" : L"Mysz lub strzałki - wybór     L - losowo     Esc - wstecz");
#endif
}

/* ---------------------------------------------------------------- wybor mapy */
static void mapCell(int i, int *x, int *y, int *w, int *h)
{
    *w = (int)(winW * 0.70f) / MAP_COLS;
    *h = (winH - 100) / ((NMAPS + MAP_COLS - 1) / MAP_COLS);
    *x = (int)(winW * 0.01f) + (i % MAP_COLS) * *w;
    *y = 68 + (i / MAP_COLS) * *h;
}

/* miniatura planu mapy */
static void modeRect(int i, float *x, float *y, float *w, float *h)
{
    *w = 330; *h = 52;
    *x = winW / 2.0f + (i ? 8 : -338);
#ifdef STREFA_ANDROID
    *y = winH / 2.0f + 150; *h = 48;
#else
    *y = winH / 2.0f + 134;
#endif
}

#ifndef STREFA_ANDROID
static void drawModes(void)
{
    static const wchar_t *NAME[2] = { L"1 - TRYB KLASYCZNY", L"2 - TRYB SZYBKI" };
    static const wchar_t *INFO[2] = { L"układy z piętrami, jak w CS", L"mapy płaskie, krótkie rundy" };
    int i;
    for (i = 0; i < 2; i++) {
        float x, y, w, h;
        int on = classicMode == 1 - i;
        modeRect(i, &x, &y, &w, &h);
        rect(x, y, w, h, on ? 0.85f : 0.10f, on ? 0.50f : 0.14f, on ? 0.08f : 0.22f, 0.95f);
        text(0, x + w / 2, y + 22, 1, 1, 1, 1, NAME[i]);
        text(0, x + w / 2, y + 43, 1, on ? 0.15f : 0.65f, on ? 0.08f : 0.70f, on ? 0.02f : 0.80f, INFO[i]);
    }
}
#else
static void drawModes(void) {}
#endif

static const wchar_t *modeName(void) { return classicMode ? L"tryb klasyczny" : L"tryb szybki"; }

/* plan mapy: nagrywany raz do listy wyswietlania (w jednostkach pola), potem tylko przesuniecie i skala; bez tego kazda klatka ekranu wyboru rysowala tysiace prostokatow */
static GLuint miniList[NMAPS];
static const MapDef *miniSet;
static void miniMapRaw(const MapDef *m, float ox, float oy, float s);
static void miniMap(float ox, float oy, float s, int id)
{
    const MapDef *m = &mapSet[id];
    if (miniSet != mapSet) {
        int i;
        for (i = 0; i < NMAPS; i++) if (miniList[i]) { glDeleteLists(miniList[i], 1); miniList[i] = 0; }
        miniSet = mapSet;
    }
    if (!miniList[id]) {
        miniList[id] = glGenLists(1);
        glNewList(miniList[id], GL_COMPILE);
        miniMapRaw(m, 0, 0, 1);
        glEndList();
    }
    glPushMatrix();
    glTranslatef(ox, oy, 0);
    glScalef(s, s, 1);
    glCallList(miniList[id]);
    glPopMatrix();
}
static void miniMapRaw(const MapDef *m, float ox, float oy, float s)
{
    int x, z, k;
    rect(ox, oy, s * m->w, s * m->h, m->fa[0] / 255.0f, m->fa[1] / 255.0f, m->fa[2] / 255.0f, 1);
    for (z = 0; z < m->h; z++)
        for (x = 0; x < m->w; x++) {
            char c = m->row[z][x];
            if (c == '#') rect(ox + x * s, oy + z * s, s, s, m->wa[0] / 330.0f, m->wa[1] / 330.0f, m->wa[2] / 330.0f, 1);
            else if (c == '+' || isProp(c)) rect(ox + x * s, oy + z * s, s, s, 0.20f, 0.14f, 0.10f, 0.85f);
            else if (c == 'T' || c == 'J') rect(ox + x * s, oy + z * s, s, s, SIDE_COL[c == 'J'][0], SIDE_COL[c == 'J'][1], SIDE_COL[c == 'J'][2], 1);
            if (m->lvl && c != '#') {
                const Lvl *l = &m->lvl[z * m->w + x];
                float up = (l->h + l->rise * 0.5f) * LU;
                if (up > 0) rect(ox + x * s, oy + z * s, s, s, 1, 1, 1, clampf(up * 0.11f, 0, 0.5f));
                if (l->deck) { rect(ox + x * s, oy + z * s, s, s, 0.25f, 0.55f, 0.95f, 0.45f); }
            }
        }
    for (k = 0; k < 2; k++)
        rect(ox + m->site[k][0] * s, oy + m->site[k][1] * s, (m->site[k][2] - m->site[k][0] + 1) * s, (m->site[k][3] - m->site[k][1] + 1) * s, 1.0f, 0.8f, 0.1f, 0.30f);
}

/* obracajacy sie widok z gory wybranej mapy */
static void mapView(int x, int y, int w, int h)
{
    const MapDef *m = &mapSet[curMap];
    float a = (float)(GetTickCount() % 40000) / 40000.0f * 2 * PI, half = 0.1f * 0.52f;
    if (w < 4 || h < 4) return;
    glViewport(x, winH - y - h, w, h);
    glEnable(GL_SCISSOR_TEST);
    glScissor(x, winH - y - h, w, h);
    glClearColor(m->sky[0] / 255.0f, m->sky[1] / 255.0f, m->sky[2] / 255.0f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-half * w / h, half * w / h, -half, half, 0.1, 700);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(46, 1, 0, 0);
    { float k = MH * CELL / 76.0f > 1 ? MH * CELL / 76.0f : 1; glTranslatef(0, -61 * k, -57 * k); }
    glRotatef(a * 180 / PI, 0, 1, 0);
    glTranslatef(-MW * CELL / 2, 0, -MH * CELL / 2);
    drawWorld(0);
    glDisable(GL_SCISSOR_TEST);
    setOrtho();
}

static void drawMapSelect(void)
{
    float cx = winW / 2.0f;
    int i, x, y, w, h;
    wchar_t t[128];
    rect(0, 0, (float)winW, (float)winH, 0.05f, 0.06f, 0.09f, 0.94f);
    swprintf(t, 128, L"Wybierz mapę  -  %ls", modeName());
    text(1, cx, 52, 1, 1.0f, 0.65f, 0.15f, t);
    for (i = 0; i < NMAPS; i++) {
        float s;
        mapCell(i, &x, &y, &w, &h);
        if (i == curMap) rect((float)x + 1, (float)y + 1, (float)w - 2, (float)h - 2, 1.0f, 0.65f, 0.15f, 0.95f);
        rect((float)x + 3, (float)y + 3, (float)w - 6, (float)h - 6, 0.15f, 0.19f, 0.26f, 1);
        s = (float)(h - 44) / mapSet[i].h;
        if (s * mapSet[i].w > w - 12) s = (float)(w - 12) / mapSet[i].w;
        miniMap(x + (w - s * mapSet[i].w) / 2, (float)y + 6, s, i);
        textFit(x + w / 2.0f, (float)(y + h - 8), (float)w - 6, 1, 1, 1, mapSet[i].name);
    }
    x = (int)(winW * 0.725f); w = (int)(winW * 0.262f);
    mapView(x, 68, w, winH - 320);
    if (mapSet[curMap].base) swprintf(t, 128, L"%ls  (w stylu %ls)", mapSet[curMap].name, mapSet[curMap].base);
    else swprintf(t, 128, L"%ls", mapSet[curMap].name);
    textFit(x + w / 2.0f, winH - 226.0f, (float)w, 1, 1, 1, t);
    propView(x, winH - 218, w / 2, 100, 0, sinf((GetTickCount() % 5000) / 5000.0f * 2 * PI) * 35);
    propView(x + w / 2, winH - 218, w / 2, 100, 1, sinf((GetTickCount() % 5000) / 5000.0f * 2 * PI) * 35);
    swprintf(t, 128, L"bomba: %ls", BOMBS[curMap].bomb);
    textFit(x + w * 0.25f, winH - 90.0f, w * 0.5f - 6, 1.0f, 0.66f, 0.22f, t);
    swprintf(t, 128, L"zestaw: %ls", BOMBS[curMap].kit);
    textFit(x + w * 0.75f, winH - 90.0f, w * 0.5f - 6, 0.50f, 0.74f, 1.0f, t);
#ifndef STREFA_ANDROID
    text(0, x + w / 2.0f, winH - 52.0f, 1, 0.4f, 1.0f, 0.5f, L"ENTER - graj");
#endif
    textFit(x + w / 2.0f, winH - 16.0f, (float)w, 0.8f, 0.8f, 0.8f, CHARS[playerChar].name);
#ifndef STREFA_ANDROID
    text(2, winW * 0.36f, winH - 12.0f, 1, 0.75f, 0.75f, 0.75f, L"Mysz lub strzałki - wybór     L - losowo     Esc - wstecz");
#endif
}

/* ---------------------------------------------------------------- zakupy */
/* obrazek broni z boku w prostokacie ekranu */
static void weaponIcon(int x, int y, int w, int h, int id)
{
    float u0 = -0.40f, u1 = 0.76f, v0 = -0.19f, v1 = 0.14f, du, dv, k, cu, cv0;
    if (isPistol(id)) { u0 = -0.12f; u1 = 0.28f; v0 = -0.14f; v1 = 0.08f; }
    else if (id >= W_HE) { u0 = -0.08f; u1 = 0.08f; v0 = -0.06f; v1 = 0.085f; }
    else if (WEAP[id].kind == K_SMG) { u0 = -0.34f; u1 = 0.46f; }
    du = u1 - u0; dv = v1 - v0;
    k = du / w > dv / h ? du / w : dv / h;
    cu = (u0 + u1) / 2; cv0 = (v0 + v1) / 2;
    rect((float)x, (float)y, (float)w, (float)h, 0.62f, 0.68f, 0.76f, 1);
    begin3d(x, y, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(cu - k * w / 2, cu + k * w / 2, cv0 - k * h / 2, cv0 + k * h / 2, -3, 3);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(-90, 0, 1, 0);           /* lufa w prawo */
    drawGun(id, 0, 0);
    setOrtho();
}

static void drawBuyMenu(void)
{
    float w = 880, h = 480, x = winW / 2.0f - w / 2, y = winH / 2.0f - h / 2;
    wchar_t t[160];
    int i;
    rect(x, y, w, h, 0.05f, 0.07f, 0.10f, 0.92f);
    rect(x, y, w, 4, SIDE_COL[buySide][0], SIDE_COL[buySide][1], SIDE_COL[buySide][2], 1);
    swprintf(t, 160, L"Zakupy: %ls      sklep: %ls", buyMenu == BM_MAIN ? L"wybierz grupę" : BUY_MAIN[buyMenu - BM_PISTOLS], SIDE_NAME[buySide]);
    text(0, x + 20, y + 34, 0, 1.0f, 0.75f, 0.3f, t);
    swprintf(t, 160, L"$ %d      zostało %d s", money, buyTimeLeft());
    text(0, x + w - 20, y + 34, 2, 0.45f, 1.0f, 0.5f, t);
    if (buyMenu == BM_MAIN) {
        for (i = 0; i < 6; i++) {
            swprintf(t, 160, L"%d   %ls", i + 1, BUY_MAIN[i]);
            text(0, x + 30, y + 80 + i * 38.0f, 0, 1, 1, 1, t);
        }
    } else {
        const int *list = BUY_LIST[buySide][buyMenu - BM_PISTOLS];
        if (buyMenu < BM_GEAR) text(2, x + w - 20, y + 60, 2, 0.7f, 0.75f, 0.85f, L"obrażenia z bliska: bez pancerza / z pancerzem");
        for (i = 0; i < BUY_SLOTS; i++) {
            int it = list[i], price, have;
            float ry = y + 76 + i * 50.0f;
            if (it == IT_NONE) continue;                      /* cyfry zostaja jak w CS:GO */
            price = itemPrice(it);
            have = it < W_HE ? owns(it) : it == IT_KEVLAR ? armor >= 100 : it == IT_VESTHELM ? armor >= 100 && helmet : it == IT_KIT ? pkit : nade[it - W_HE] >= NADE_MAX[it - W_HE];
            swprintf(t, 160, L"%d   %ls", i + 1, it == IT_KIT ? L"Rozbrajanie" : itemName(it));
            text(0, x + 20, ry + 22, 0, 1, 1, 1, t);
            if (have) text(0, x + 330, ry + 22, 2, 0.45f, 0.8f, 1.0f, L"masz");
            else {
                swprintf(t, 160, L"$ %d", price);
                text(0, x + 330, ry + 22, 2, money >= price ? 0.45f : 1.0f, money >= price ? 1.0f : 0.35f, money >= price ? 0.5f : 0.3f, t);
            }
            if (it < W_COUNT) weaponIcon((int)x + 350, (int)ry - 2, 150, 44, it);
            if (it == IT_KIT) {
                rect(x + 350, ry - 2, 150, 44, 0.20f, 0.24f, 0.32f, 1);
                propView((int)x + 350, (int)ry - 2, 150, 44, 1, 20);
            }
            if (it < W_HE) {
                wchar_t each[24];
                if (WEAP[it].pellets > 1) swprintf(each, 24, L"  ×%d śrutów", WEAP[it].pellets);
                else each[0] = 0;
                swprintf(t, 160, L"głowa %d / %d%ls", (int)hitDamage(it, HG_HEAD, 0, 0, 0), (int)hitDamage(it, HG_HEAD, 0, 100, 1), each);
                text(2, x + 515, ry + 14, 0, 1.0f, 0.85f, 0.6f, t);
                swprintf(t, 160, L"tułów %d / %d    nogi %d", (int)hitDamage(it, HG_CHEST, 0, 0, 0), (int)hitDamage(it, HG_CHEST, 0, 100, 1), (int)hitDamage(it, HG_LEGS, 0, 0, 0));
                text(2, x + 515, ry + 34, 0, 0.85f, 0.88f, 0.95f, t);
            } else {
                if (it == IT_KIT) swprintf(t, 160, L"%ls: 5 s zamiast 10 s", BOMBS[curMap].kit);
                else swprintf(t, 160, L"%ls", it == IT_KEVLAR ? L"chroni tułów" : it == IT_VESTHELM ? L"chroni tułów i głowę" :
                              it == W_HE ? L"do 99 obrażeń, także dla ciebie" : it == W_FLASH ? L"oślepia na kilka sekund" : L"zasłona na 15 sekund");
                text(2, x + 515, ry + 24, 0, 0.85f, 0.88f, 0.95f, t);
            }
        }
    }
#ifndef STREFA_ANDROID
    text(2, x + w / 2, y + h - 14, 1, 0.7f, 0.7f, 0.7f, L"cyfra - wybór    0 / B / Esc - zamknij    F3 - autozakup    F4 - powtórka");
#endif
}

/* luneta: czern poza okregiem i krzyz */
static void drawScope(void)
{
    float cx = winW / 2.0f, cy = winH / 2.0f, rad = winH * 0.47f, outer = (float)(winW + winH);
    int sniper = WEAP[weapon].kind == K_SNIPER, i;
    glColor4f(0, 0, 0, sniper ? 1.0f : 0.75f);
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= 64; i++) {
        float a = i * PI / 32;
        glVertex2f(cx + cosf(a) * rad, cy + sinf(a) * rad);
        glVertex2f(cx + cosf(a) * outer, cy + sinf(a) * outer);
    }
    glEnd();
    glBegin(GL_QUAD_STRIP);                          /* przyciemnienie przy brzegu soczewki */
    for (i = 0; i <= 64; i++) {
        float a = i * PI / 32;
        glColor4f(0, 0, 0, 0);
        glVertex2f(cx + cosf(a) * rad * 0.80f, cy + sinf(a) * rad * 0.80f);
        glColor4f(0, 0, 0, 0.85f);
        glVertex2f(cx + cosf(a) * rad, cy + sinf(a) * rad);
    }
    glEnd();
    glBegin(GL_QUAD_STRIP);                          /* metalowa obrecz z odblaskiem od gory */
    for (i = 0; i <= 64; i++) {
        float a = i * PI / 32, l = 0.14f + 0.20f * (sinf(a) < 0 ? -sinf(a) : 0);
        glColor4f(l, l * 1.03f, l * 1.1f, 1);
        glVertex2f(cx + cosf(a) * rad, cy + sinf(a) * rad);
        glVertex2f(cx + cosf(a) * (rad + 9), cy + sinf(a) * (rad + 9));
    }
    glEnd();
    if (sniper) {
        float step = rad * 0.085f;
        rect(cx - rad, cy - 0.5f, rad * 2, 1, 0, 0, 0, 1);
        rect(cx - 0.5f, cy - rad, 1, rad * 2, 0, 0, 0, 1);
        rect(cx - rad, cy - 3, rad * 0.45f, 6, 0, 0, 0, 1);                  /* grube ramiona krzyza */
        rect(cx + rad * 0.55f, cy - 3, rad * 0.45f, 6, 0, 0, 0, 1);
        rect(cx - 3, cy + rad * 0.55f, 6, rad * 0.45f, 0, 0, 0, 1);
        for (i = 1; i <= 5; i++) {                                           /* podzialka */
            rect(cx - i * step - 1, cy - 4, 2, 8, 0, 0, 0, 1);
            rect(cx + i * step - 1, cy - 4, 2, 8, 0, 0, 0, 1);
            rect(cx - 4, cy + i * step - 1, 8, 2, 0, 0, 0, 1);
            rect(cx - 4, cy - i * step - 1, 8, 2, 0, 0, 0, 1);
        }
        text(2, cx + rad * 0.50f, cy + rad * 0.50f, 1, 0.85f, 0.9f, 0.95f, zoom == 1 ? L"2,5x" : L"8x");
    } else {
        rect(cx - 2, cy - 2, 4, 4, 1, 0.15f, 0.1f, 1);
        rect(cx - 14, cy - 0.5f, 8, 1, 0, 0, 0, 0.9f);
        rect(cx + 6, cy - 0.5f, 8, 1, 0, 0, 0, 0.9f);
        rect(cx - 0.5f, cy + 6, 1, 8, 0, 0, 0, 0.9f);
    }
}

/* ---------------------------------------------------------------- informacje w grze */
static float radarScale(void)      /* piksele na pole: duze mapy dostaja mniejsza skale, radar zostaje w rogu */
{
    float s = 5, a = 215.0f / MH, b = 250.0f / MW;
    if (a < s) s = a;
    if (b < s) s = b;
    return s;
}

/* Michal (wielbiciel Jana Pawla II) oznacza na radarze miejsca kultu: oltarze, figury, konfesjonaly, kapliczki, swiece */
static int isCultProp(int type) { return type == PR_ALTAR || type == PR_STATUE || type == PR_CONFESSIONAL || type == PR_SHRINE || type == PR_CANDLE || type == PR_ORGAN; }
static int michalPlays(void) { return playerChar >= 0 && playerChar < NCHAR && !wcscmp(CHARS[playerChar].name, L"Michał"); }

/* pusta kwadratowa ramka o polowie boku r wokol punktu radaru */
static void radarFrame(float x, float y, float r, float cr, float cg, float cb, float a)
{
    glLineWidth(2.0f);
    glColor4f(cr, cg, cb, a);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - r, y - r); glVertex2f(x + r, y - r); glVertex2f(x + r, y + r); glVertex2f(x - r, y + r);
    glEnd();
    glLineWidth(1.0f);
}

/* dwa radary jak w CS: 0 = cala mapa, stala (polnoc u gory, ruszasz sie po niej); 1 = wokol gracza, obracany (twoj kierunek zawsze u gory, widac okolice) */
static int radarMode = 1;           /* domyslnie: wokol gracza (F7 przelacza na cala mape) */
static float rdCx, rdCy, rdA, rdPx, rdPz, rdSc, rdOx, rdOy, rdW, rdH;
static void rdPt(float wx, float wz, float *sx, float *sy)       /* pole mapy -> piksel radaru */
{
    if (!radarMode) { *sx = rdOx + wx * rdSc; *sy = rdOy + wz * rdSc; return; }
    {
        float dx = (wx - rdPx) * rdSc, dz = (wz - rdPz) * rdSc;
        *sx = rdCx + dx * cosf(rdA) - dz * sinf(rdA);
        *sy = rdCy + dx * sinf(rdA) + dz * cosf(rdA);
    }
}
static int rdIn(float x, float y, float m) { return x > rdOx + m && x < rdOx + rdW - m && y > rdOy + m && y < rdOy + rdH - m; }

/* symbol bomby (czarna kula z lontem i iskra) wycentrowany na (x, y); hot: iskra/obrys swieci; planted: kula czerwienieje */
static void radarBomb(float x, float y, float r, int hot, int planted)
{
    int i;
    float lr = hot ? 1.0f : 0.6f, lg = hot ? 0.6f : 0.35f;
    glColor4f(0, 0, 0, 0.9f);                                          /* ciemne tlo dla czytelnosci */
    glBegin(GL_TRIANGLE_FAN); glVertex2f(x, y);
    for (i = 0; i <= 16; i++) glVertex2f(x + cosf(i * PI / 8) * (r + 1.5f), y + sinf(i * PI / 8) * (r + 1.5f));
    glEnd();
    glColor4f(planted && hot ? 0.55f : 0.14f, 0.10f, 0.10f, 1);       /* korpus */
    glBegin(GL_TRIANGLE_FAN); glVertex2f(x, y);
    for (i = 0; i <= 16; i++) glVertex2f(x + cosf(i * PI / 8) * r, y + sinf(i * PI / 8) * r);
    glEnd();
    glLineWidth(1.5f); glColor4f(lr, lg, 0.08f, 1);
    glBegin(GL_LINE_LOOP);
    for (i = 0; i < 16; i++) glVertex2f(x + cosf(i * PI / 8) * r, y + sinf(i * PI / 8) * r);
    glEnd();
    glBegin(GL_LINE_STRIP);                                            /* lont */
    glVertex2f(x + r * 0.45f, y - r * 0.85f); glVertex2f(x + r * 0.75f, y - r * 1.25f); glVertex2f(x + r * 1.2f, y - r * 1.35f);
    glEnd();
    glLineWidth(1.0f);
    rect(x + r * 1.2f - 1.5f, y - r * 1.35f - 1.5f, 3, 3, 1.0f, hot ? 0.9f : 0.5f, hot ? 0.2f : 0.1f, 1);   /* iskra */
    rect(x - r * 0.55f, y - r * 0.5f, r * 0.4f, r * 0.4f, 0.8f, 0.8f, 0.85f, 0.7f);                      /* odblysk */
}

/* promien dysku radaru (piksele) i ile pol widac od srodka: radar "wokol gracza" jest okragly jak w CS */
static float rdR;
#define RADAR_CELLS 22.0f
/* punkt swiata -> radar; 1 = w srodku okna, 0 = poza nim (wtedy (sx, sy) lezy na brzegu dysku, ang = kierunek na zewnatrz) */
static int rdEdge(float wx, float wz, float margin, float *sx, float *sy, float *ang)
{
    float dx, dy, d, lim;
    rdPt(wx, wz, sx, sy);
    *ang = 0;
    if (!radarMode) return 1;
    dx = *sx - rdCx; dy = *sy - rdCy; d = sqrtf(dx * dx + dy * dy); lim = rdR - margin;
    if (d <= lim) return 1;
    *ang = atan2f(dy, dx);
    *sx = rdCx + dx / d * lim; *sy = rdCy + dy / d * lim;
    return 0;
}
/* trojkat wskazujacy na zewnatrz radaru (kierunek ang) */
static void rdPointer(float x, float y, float ang, float sz, float r, float g, float b, float a)
{
    float ca = cosf(ang), sa = sinf(ang);
    glColor4f(r, g, b, a);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + ca * sz * 1.6f, y + sa * sz * 1.6f);
    glVertex2f(x - ca * sz * 0.4f - sa * sz, y - sa * sz * 0.4f + ca * sz);
    glVertex2f(x - ca * sz * 0.4f + sa * sz, y - sa * sz * 0.4f - ca * sz);
    glEnd();
}
static void rdDisc(float x, float y, float r, float cr, float cg, float cb, float a)
{
    int i;
    glColor4f(cr, cg, cb, a);
    glBegin(GL_TRIANGLE_FAN); glVertex2f(x, y);
    for (i = 0; i <= 40; i++) glVertex2f(x + cosf(i * PI / 20) * r, y + sinf(i * PI / 20) * r);
    glEnd();
}

static void drawRadar(void)
{
    static float fightT[MAX_BOTS];                 /* jak dawno bot strzelal: znacznik walki na radarze */
    static DWORD lastT;
    float s = radarScale(), ox = 16, oy = 16, gx, gy, gs, dtr, pulse;
    DWORD now = GetTickCount();
    int x, z, i, k;
    dtr = lastT ? (now - lastT) / 1000.0f : 0; lastT = now; if (dtr > 0.2f) dtr = 0.2f;
    pulse = (float)(now % 800) / 800.0f;
    rdOx = ox; rdOy = oy;
    if (!radarMode) { rdW = MW * s; rdH = MH * s; rdSc = s; gx = ox; gy = oy; gs = s; }
    else {
        rdH = rdW = MH * s; rdR = rdW / 2; rdSc = rdR / RADAR_CELLS; if (rdSc > 7.0f) rdSc = 7.0f;
        rdPx = ppos.x / CELL; rdPz = ppos.z / CELL; rdA = -yaw;
        rdCx = ox + rdW / 2; rdCy = oy + rdH / 2; gx = 0; gy = 0; gs = rdSc;
    }
    for (i = 0; i < nbots; i++) {
        if (!bots[i].alive) { fightT[i] = 0; continue; }
        if (bots[i].flash > 0) fightT[i] = 2.0f; else if (fightT[i] > 0) fightT[i] -= dtr;
    }
    if (radarMode) rdDisc(rdCx, rdCy, rdR + 3, 0, 0, 0, 0.55f);
    else rect(ox - 4, oy - 4, rdW + 8, rdH + 8, 0, 0, 0, 0.55f);
    if (radarMode) { glEnable(GL_SCISSOR_TEST); glScissor((int)ox, (int)(winH - oy - rdH), (int)rdW, (int)rdH); }
    if (radarMode) { glPushMatrix(); glTranslatef(rdCx, rdCy, 0); glRotatef(-yaw * 180.0f / PI, 0, 0, 1); glTranslatef(-rdPx * rdSc, -rdPz * rdSc, 0); }
    for (k = 0; k < 2; k++) {
        const unsigned char *r = mapSet[curMap].site[k];
        if (!radarMode) rect(gx + r[0] * gs, gy + r[1] * gs, (r[2] - r[0] + 1) * gs, (r[3] - r[1] + 1) * gs, 1.0f, 0.8f, 0.1f, 0.20f);
        else for (z = r[1]; z <= r[3]; z++)
            for (x = r[0]; x <= r[2]; x++) {
                float ddx = x + 0.5f - rdPx, ddz = z + 0.5f - rdPz;
                if (ddx * ddx + ddz * ddz > (RADAR_CELLS + 0.6f) * (RADAR_CELLS + 0.6f)) continue;
                rect(x * gs, z * gs, gs, gs, 1.0f, 0.8f, 0.1f, 0.20f);
            }
    }
    for (z = 0; z < MH; z++)
        for (x = 0; x < MW; x++) {
            char c = cellAt(x, z);
            if (radarMode) { float ddx = x + 0.5f - rdPx, ddz = z + 0.5f - rdPz; if (ddx * ddx + ddz * ddz > (RADAR_CELLS + 0.6f) * (RADAR_CELLS + 0.6f)) continue; }
            if (c == '#') rect(gx + x * gs, gy + z * gs, gs, gs, 0.62f, 0.62f, 0.64f, 0.8f);
            else if (c == '+' || isProp(c)) rect(gx + x * gs, gy + z * gs, gs, gs, 0.55f, 0.4f, 0.2f, 0.8f);
            if (c != '#' && lvlNow()) {                  /* wyzej: jasniej, pomost: niebieski */
                const Lvl *l = &lvlNow()[z * MW + x];
                float up = (l->h + l->rise * 0.5f) * LU;
                if (up > 0) rect(gx + x * gs, gy + z * gs, gs, gs, 0.9f, 0.9f, 0.9f, clampf(up * 0.08f, 0, 0.35f));
                if (l->deck) rect(gx + x * gs, gy + z * gs, gs, gs, 0.25f, 0.55f, 0.95f, 0.30f);
            }
        }
    if (radarMode) glPopMatrix();
    if (michalPlays()) {
        int n = 0;
        for (z = 0; z < MH; z++)
            for (x = 0; x < MW; x++) {
                char c = cellAt(x, z);
                if (c >= 'A' && isProp(c) && c < 'a' && isCultProp(mapSet[curMap].slot[propSlot(c)].type)) {
                    float px, pz, ang;
                    if (!rdEdge(x + 0.5f, z + 0.5f, 6, &px, &pz, &ang)) continue;
                    rect(px - 1.2f, pz - 5, 2.4f, 10, 1.0f, 0.88f, 0.30f, 1); rect(px - 4, pz - 2, 8, 2.4f, 1.0f, 0.88f, 0.30f, 1);
                    n++;
                }
            }
        if (n) text(2, ox, oy + rdH + 24, 0, 1.0f, 0.88f, 0.30f, L"+ miejsca kultu Jana Pawła II");
    }
    for (k = 0; k < 2; k++) {                          /* bombsity: litera na miejscu albo przy brzegu, w strone bombsite'u */
        const unsigned char *r = mapSet[curMap].site[k];
        float px, pz, ang;
        int in = rdEdge((r[0] + r[2] + 1) / 2.0f, (r[1] + r[3] + 1) / 2.0f, 9, &px, &pz, &ang);
        if (in) text(0, px, pz + 8, 1, 1.0f, 0.85f, 0.2f, k ? L"B" : L"A");
        else {
            rect(px - 7, pz - 7, 14, 14, 0, 0, 0, 0.75f);
            radarFrame(px, pz, 7, 1.0f, 0.8f, 0.1f, 0.9f);
            text(0, px, pz + 8, 1, 1.0f, 0.85f, 0.2f, k ? L"B" : L"A");
            rdPointer(px + cosf(ang) * 11, pz + sinf(ang) * 11, ang, 3.5f, 1.0f, 0.8f, 0.1f, 0.95f);
        }
    }
    if (radarMode && !pdead) {                         /* stozek widzenia (jak w CS) */
        glColor4f(0.3f, 1, 0.4f, 0.14f);
        glBegin(GL_TRIANGLE_FAN); glVertex2f(rdCx, rdCy);
        for (i = -6; i <= 6; i++) glVertex2f(rdCx + sinf(i * 0.085f) * rdR * 0.75f, rdCy - cosf(i * 0.085f) * rdR * 0.75f);
        glEnd();
    }
    for (i = 0; i < nbots; i++) {
        float px, pz, ang;
        int mate, in;
        if (!bots[i].alive) continue;
        mate = bots[i].side == playerSide;
        if (!mate && !(bots[i].seen > 0 || bots[i].flash > 0)) continue;
        in = rdEdge(bots[i].pos.x / CELL, bots[i].pos.z / CELL, 5, &px, &pz, &ang);
        {
            float cr = mate ? 0.3f : 1.0f, cg = mate ? 0.9f : 0.2f, cb = mate ? 1.0f : 0.15f;
            if (in) rect(px - 3, pz - 3, 6, 6, cr, cg, cb, 1);
            else { rect(px - 2.5f, pz - 2.5f, 5, 5, cr, cg, cb, 0.9f); rdPointer(px + cosf(ang) * 6, pz + sinf(ang) * 6, ang, 3, cr, cg, cb, 0.95f); }
            if (fightT[i] > 0) radarFrame(px, pz, 6.0f + 5.0f * pulse, 1.0f, 0.5f, 0.1f, clampf(fightT[i], 0, 1) * (1.0f - pulse * 0.6f));     /* walka: pulsujaca pomaranczowa ramka */
        }
    }
    if (bombState == BOMB_PLANTED || (playerSide == SIDE_DARK && (bombState == BOMB_DROPPED || (bombState == BOMB_CARRIED && bombCarrier != PLAYER && bombCarrier >= 0)))) {
        V3 p = bombState == BOMB_CARRIED ? bots[bombCarrier].pos : bombPos;
        float px, pz, ang, tt = (float)(GetTickCount() % 1000) / 1000.0f;
        int blink = bombState != BOMB_PLANTED || ((int)(bombT * 3) & 1);
        if (!rdEdge(p.x / CELL, p.z / CELL, 12, &px, &pz, &ang))      /* poza oknem: znacznik przy brzegu, w strone bomby */
            rdPointer(px + cosf(ang) * 14, pz + sinf(ang) * 14, ang, 4, 1.0f, 0.55f, 0.05f, 1);
        if (bombState == BOMB_CARRIED) {            /* nosiciel: bomba dokladnie na jego kropce, z pulsujaca obwodka */
            radarFrame(px, pz, 9.0f + 6.0f * tt, 1.0f, 0.55f, 0.05f, 1.0f - tt);
            radarBomb(px, pz, 7.0f, (int)(tt * 2) & 1, 0);
        } else {                                    /* lezaca / podlozona: symbol bomby w miejscu bomby, falujace ramki */
            radarFrame(px, pz, 9.0f + 12.0f * tt, 1.0f, 0.55f, 0.05f, 1.0f - tt);
            radarFrame(px, pz, 9.0f + 12.0f * fmodf(tt + 0.5f, 1.0f), 1.0f, 0.55f, 0.05f, 1.0f - fmodf(tt + 0.5f, 1.0f));
            radarBomb(px, pz, 8.0f, blink, bombState == BOMB_PLANTED);
        }
    }
    if (!pdead) {
        float px, pz, dx = sinf(yaw), dz = -cosf(yaw);
        rdPt(ppos.x / CELL, ppos.z / CELL, &px, &pz);
        if (radarMode) { dx = 0; dz = -1; }
        if (bombState == BOMB_CARRIED && bombCarrier == PLAYER) { float tt = (float)(GetTickCount() % 1000) / 1000.0f; radarFrame(px, pz, 9.0f + 6.0f * tt, 1.0f, 0.55f, 0.05f, 1.0f - tt); radarBomb(px, pz, 7.0f, (int)(tt * 2) & 1, 0); }   /* nosisz bombe: symbol bomby na twojej pozycji */
        else rect(px - 3, pz - 3, 6, 6, 0.3f, 1, 0.4f, 1);
        glColor3f(0.3f, 1, 0.4f);
        glBegin(GL_LINES);
        glVertex2f(px, pz);
        glVertex2f(px + dx * 12, pz + dz * 12);
        glEnd();
    }
    if (radarMode) {
        int j;
        glDisable(GL_SCISSOR_TEST);
        glLineWidth(2.0f); glColor4f(0.85f, 0.85f, 0.9f, 0.7f);              /* obwodka dysku */
        glBegin(GL_LINE_LOOP);
        for (j = 0; j < 48; j++) glVertex2f(rdCx + cosf(j * PI / 24) * (rdR + 3), rdCy + sinf(j * PI / 24) * (rdR + 3));
        glEnd();
        glLineWidth(1.0f);
    }
}

/* nosisz bombe (jak ikona C4 w CS): kosc z lampka i lontem; miga, gdy stoisz na bombsite'cie i mozna podlozyc */
static void drawBombBadge(float x, float y)
{
    int site = siteAt(ppos) >= 0 && phase == PH_LIVE;
    float pulse = 0.5f + 0.5f * sinf(phaseT * (site ? 9.0f : 3.0f)), led = ((int)(phaseT * 2.0f) & 1) ? 1.0f : 0.35f;
    wchar_t t[64];
    rect(x - 2, y - 2, 124, 40, 1.0f, 0.55f, 0.1f, 0.35f + 0.5f * pulse);       /* ramka */
    rect(x, y, 120, 36, 0.06f, 0.06f, 0.08f, 0.85f);
    rect(x + 8, y + 11, 30, 18, 0.32f, 0.34f, 0.3f, 1);                             /* korpus */
    rect(x + 8, y + 11, 30, 4, 0.5f, 0.52f, 0.46f, 1);
    rect(x + 12, y + 18, 10, 6, 0.1f, 0.1f, 0.1f, 1);                               /* wyswietlacz */
    rect(x + 29, y + 17, 5, 5, led, 0.05f, 0.05f, 1);                               /* lampka */
    rect(x + 20, y + 7, 3, 4, 0.7f, 0.7f, 0.7f, 1);                                 /* lont */
    glColor3f(1.0f, 0.85f, 0.2f);
    glBegin(GL_LINES);
    glVertex2f(x + 21.5f, y + 7); glVertex2f(x + 26, y + 3);
    glVertex2f(x + 26, y + 3); glVertex2f(x + 30, y + 5);
    glEnd();
    text(0, x + 46, y + 14, 0, 1.0f, 0.6f + 0.3f * pulse, 0.2f, L"BOMBA");
    swprintf(t, 64, site ? L"podłóż: 5" : L"klawisz 5");
    text(2, x + 46, y + 31, 0, 0.85f, 0.85f, 0.85f, t);
}

/* gora ekranu: wynik, czas i zywi w obu druzynach */
static void drawTopBar(void)
{
    float cx = winW / 2.0f;
    int s, i, secs;
    wchar_t t[64];
    rect(cx - 70, 8, 140, 58, 0, 0, 0, 0.65f);
    if (bombState == BOMB_PLANTED && phase == PH_LIVE) {
        int on = ((int)(bombT * (bombT < 10 ? 5 : 2)) & 1);
        text(0, cx, 33, 1, 1.0f, on ? 0.25f : 0.6f, 0.15f, L"BOMBA");
    } else {
        secs = phase == PH_FREEZE ? (int)ceilf(phaseT) : phase == PH_LIVE ? (int)ceilf(phaseT) : 0;
        swprintf(t, 64, L"%d:%02d", secs / 60, secs % 60);
        text(0, cx, 33, 1, phase == PH_LIVE && secs <= 10 ? 1.0f : 1.0f, phase == PH_LIVE && secs <= 10 ? 0.3f : 1.0f, phase == PH_LIVE && secs <= 10 ? 0.25f : 1.0f, t);
    }
    swprintf(t, 64, L"runda %d", roundNo);
    text(2, cx, 56, 1, 0.75f, 0.75f, 0.8f, t);
    for (s = 0; s < 2; s++) {                         /* s: strona; jasni po lewej, ciemni po prawej */
        int side = s == 0 ? SIDE_LIGHT : SIDE_DARK, team = side == playerSide ? 0 : 1, n = 0, total = 0;
        float dir = s == 0 ? -1.0f : 1.0f, x0 = cx + dir * 74 - (s == 0 ? 150 : 0);
        rect(x0, 8, 150, 58, SIDE_COL[side][0] * 0.25f, SIDE_COL[side][1] * 0.25f, SIDE_COL[side][2] * 0.25f, 0.85f);
        swprintf(t, 64, L"%ls  %d", SIDE_NAME[side], score[team]);
        text(0, x0 + 75, 33, 1, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], t);
        for (i = 0; i <= nbots; i++) {
            int id = i == nbots ? PLAYER : i;
            if ((id == PLAYER && playerOut) || sideOf(id) != side) continue;
            total++;
            n += aliveOf(id);
        }
        for (i = 0; i < total; i++)
            rect(x0 + 75 - total * 9.0f + i * 18.0f + 3, 45, 12, 12, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], i < n ? 1.0f : 0.18f);
        if (team == 0) rect(x0, 66, 150, 3, 0.3f, 1.0f, 0.4f, 1);
    }
}

/* okienko z kodem na ekranie */
static void drawCodeWindow(float cx, float y, const wchar_t *title, int entered, float frac)
{
    static const wchar_t *KEY[12] = { L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"*", L"0", L"#" };
    float w = 250, x = cx - w / 2;
    int i, s, last = -1;
    rect(x - 4, y - 4, w + 8, 218, 0.75f, 0.6f, 0.2f, 0.9f);
    rect(x, y, w, 210, 0.09f, 0.10f, 0.12f, 0.96f);
    text(2, cx, y + 20, 1, 1, 1, 1, title);
    rect(x + 20, y + 30, w - 40, 54, 0.05f, 0.18f, 0.09f, 1);
    for (i = 0; i < 4; i++) {
        char ch = i < entered ? BOMB_CODE[i] : '-';
        for (s = 0; s < 7; s++) {
            float rx, ry, rw, rh, k = 21;
            if (!(segmentsOf(ch) & (1 << s))) continue;
            segRect(s, &rx, &ry, &rw, &rh);
            rect(x + 49 + i * 44 + rx * k, y + 36 + ry * k, rw * k, rh * k, 0.35f, 1.0f, 0.45f, 1);
        }
    }
    if (entered > 0) last = BOMB_CODE[entered - 1] - '1';        /* 1..9 na pozycjach 0..8 */
    for (i = 0; i < 12; i++) {
        float kx = x + 62 + (i % 3) * 44.0f, ky = y + 90 + (i / 3) * 26.0f;
        rect(kx, ky, 38, 22, i == last ? 1.0f : 0.72f, i == last ? 0.75f : 0.74f, i == last ? 0.2f : 0.78f, 1);
        text(2, kx + 19, ky + 18, 1, 0.1f, 0.1f, 0.1f, KEY[i]);
    }
    rect(x + 20, y + 197, w - 40, 7, 0.25f, 0.27f, 0.3f, 1);
    rect(x + 20, y + 197, (w - 40) * clampf(frac, 0, 1), 7, 0.4f, 1.0f, 0.5f, 1);
}

/* wypowiedzi postaci: lista jak czat w CS, nowe na dole, imie w kolorze druzyny */
static void drawChat(void)
{
    int i;
    wchar_t name[40];
    for (i = 0; i < chatN; i++) {
        const float *c = SIDE_COL[chat[i].side];
        float a = clampf(chat[i].t, 0, 1), y, x, wn, wt;
        swprintf(name, 40, L"%ls: ", chat[i].name);
        wn = (float)textWidth(fontTiny, 17, FW_SEMIBOLD, name);
        wt = (float)textWidth(fontTiny, 17, FW_SEMIBOLD, chat[i].text);
#ifdef STREFA_ANDROID
        x = winW / 2.0f - (wn + wt) / 2;
        y = winH - 108.0f - (chatN - 1 - i) * 22.0f;
#else
        x = 232.0f;
        y = winH - 44.0f - (chatN - 1 - i) * 22.0f;
#endif
        rect(x - 6, y - 16, wn + wt + 12, 21, 0, 0, 0, 0.45f * a);
        text(2, x, y, 0, c[0] * a, c[1] * a, c[2] * a, name);
        text(2, x + wn, y, 0, 0.95f * a, 0.95f * a, 0.95f * a, chat[i].text);
    }
}

static void charIcon(int x, int y, int w, int h, int ch, int hurt);      /* w listy.h */
static void gfan(float cx, float cy, float rx, float ry, int n, float r, float g, float b, float a);
static void roundIcon(int kind, float cx, float cy);

/* lista zabojstw jak w CS: najnowsze na dole; zamiast imion buzki postaci, miedzy nimi bron (lub przedmiot) i znak strzalu w glowe */
#ifdef STREFA_ANDROID
#define FZ 1.0f
#define FEED_ROWS 5
#else
#define FZ 1.5f                                        /* o polowe wieksze, zeby dalo sie to ogarnac wzrokiem w trakcie gry */
#define FEED_ROWS 4                                    /* tyle miesci sie nad lista przeciwnikow */
#endif
#define FEED_H (28.0f * FZ)
/* gruba ramka w kolorze druzyny wokol portretu (kto jest jasny, a kto ciemny, widac od razu) */
static void feedFrame(float x, float y, float w, float h, const float *c)
{
    float t = 3.0f * FZ;
    rect(x, y, w, t, c[0], c[1], c[2], 1); rect(x, y + h - t, w, t, c[0], c[1], c[2], 1);
    rect(x, y, t, h, c[0], c[1], c[2], 1); rect(x + w - t, y, t, h, c[0], c[1], c[2], 1);
}

static void drawFeed(void)
{
    int i, n = 0;
    float z = FZ;
    for (i = 0; i < FEED_ROWS; i++) if (feed[i].t > 0) n = i + 1;
    for (i = n - 1; i >= 0; i--) {
        const Feed *f = &feed[i];
        float row = (float)(n - 1 - i), y = FEED_Y - 18.0f * z + row * (FEED_H + 4 * z), ww = 66 * z, hw = 26 * z, x, w, ih = FEED_H - 4 * z;
        int blast = f->wid == W_BOMB, useW = f->item || blast || (f->wid >= 0 && f->wid < W_COUNT);
        if (!useW) ww = (float)textWidth(fontTiny, 17, FW_SEMIBOLD, f->w) + 6 * z;
        else if (f->item || blast) ww = 44 * z;
        w = 14 * z + ww + hw + (f->aCh >= 0 ? hw + 4 * z : 0) + (f->hCh >= 0 ? (8 + 22 + 4) * z : 0) + (f->head ? 24 * z : 0);
        x = winW - 20.0f - w;
        rect(x, y, w, FEED_H, 0.0f, 0.0f, 0.0f, 0.55f);
        {                                                       /* tlo wiersza w kolorze druzyny zabijajacego (jasni: niebieski, ciemni: pomaranczowy), gruby pasek z lewej */
            static const float neutral[3] = { 0.62f, 0.62f, 0.66f };
            const float *kc = f->aCh >= 0 ? SIDE_COL[f->aSide] : neutral;     /* bez zabojcy (samobojstwo, wybuch): szary */
            rect(x, y, w, FEED_H, kc[0], kc[1], kc[2], 0.30f);
            rect(x, y, 6 * z, FEED_H, kc[0], kc[1], kc[2], 1);
        }
        if (f->mine) {
            rect(x, y, w, 2, 1.0f, 0.4f, 0.35f, 1); rect(x, y + FEED_H - 2, w, 2, 1.0f, 0.4f, 0.35f, 1);
            rect(x, y, 2, FEED_H, 1.0f, 0.4f, 0.35f, 1); rect(x + w - 2, y, 2, FEED_H, 1.0f, 0.4f, 0.35f, 1);
        }
        x += 10 * z;
        if (f->aCh >= 0) {
            charIcon((int)x, (int)(y + 2 * z), (int)hw, (int)ih, f->aCh, 0);
            feedFrame(x, y + 2 * z, hw, ih, SIDE_COL[f->aSide]);
            x += hw + 4 * z;
        }
        if (f->hCh >= 0) {                                      /* asystent: plus i mniejsza buzka */
            rect(x + 1 * z, y + FEED_H / 2 - 1 * z, 6 * z, 2 * z, 0.9f, 0.9f, 0.9f, 1); rect(x + 3 * z, y + FEED_H / 2 - 3 * z, 2 * z, 6 * z, 0.9f, 0.9f, 0.9f, 1);
            x += 8 * z;
            charIcon((int)x, (int)(y + 4 * z), (int)(22 * z), (int)(ih - 4 * z), f->hCh, 0);
            x += 26 * z;
        }
        if (f->item) {
            rect(x, y + 2 * z, ww, ih, 0.30f, 0.42f, 0.58f, 0.85f);
            itemZoom = 0.0125f;
            itemView((int)x, (int)(y + 2 * z), (int)ww, (int)ih, (const ItemDef *)f->item, 35.0f);
            itemZoom = 0.022f;
        } else if (blast) {                                      /* wybuch bomby */
            rect(x, y + 2 * z, ww, ih, 0.30f, 0.42f, 0.58f, 0.85f);
            roundIcon(RW_BLAST, x + ww / 2, y + FEED_H / 2);
        } else if (useW) weaponIcon((int)x, (int)(y + 2 * z), (int)ww, (int)ih, f->wid);
        else text(2, x + 3 * z, y + 19 * z, 0, 0.9f, 0.9f, 0.9f, f->w);
        x += ww;
        if (f->head) {                                          /* strzal w glowe: czerwona tarcza z kropka */
            float cx = x + 12 * z, cy = y + FEED_H / 2;
            gfan(cx, cy, 9 * z, 9 * z, 16, 0.95f, 0.15f, 0.12f, 1);
            gfan(cx, cy, 5.5f * z, 5.5f * z, 16, 0.08f, 0.02f, 0.02f, 1);
            gfan(cx, cy, 2.6f * z, 2.6f * z, 12, 0.95f, 0.15f, 0.12f, 1);
            x += 24 * z;
        }
        charIcon((int)x, (int)(y + 2 * z), (int)hw, (int)ih, f->bCh, 3);
        feedFrame(x, y + 2 * z, hw, ih, SIDE_COL[f->bSide]);
    }
}

/* ---------------------------------------------------------------- przebieg meczu (pod tabela) */
#define STRIP_H 112.0f
static void gfan(float cx, float cy, float rx, float ry, int n, float r, float g, float b, float a)
{
    int i;
    glColor4f(r, g, b, a);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (i = 0; i <= n; i++) glVertex2f(cx + cosf(i * 2 * PI / n) * rx, cy + sinf(i * 2 * PI / n) * ry);
    glEnd();
}
static void gbar(float x0, float y0, float x1, float y1, float wd, float r, float g, float b)
{
    float dx = x1 - x0, dy = y1 - y0, l = sqrtf(dx * dx + dy * dy), nx, ny;
    if (l < 0.01f) return;
    nx = -dy / l * wd / 2; ny = dx / l * wd / 2;
    glColor4f(r, g, b, 1);
    glBegin(GL_QUADS);
    glVertex2f(x0 + nx, y0 + ny); glVertex2f(x1 + nx, y1 + ny); glVertex2f(x1 - nx, y1 - ny); glVertex2f(x0 - nx, y0 - ny);
    glEnd();
}

/* ikona sposobu wygrania rundy, srodek w (cx, cy), rozmiar ok. 20 px */
static void roundIcon(int kind, float cx, float cy)
{
    int i;
    if (kind == RW_BLAST) {                              /* wybuch: gwiazda z plomieni */
        glColor4f(1.0f, 0.55f, 0.1f, 1);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (i = 0; i <= 16; i++) { float r = i % 2 ? 4.6f : 10.0f; glVertex2f(cx + cosf(i * PI / 8) * r, cy + sinf(i * PI / 8) * r); }
        glEnd();
        gfan(cx, cy, 4.2f, 4.2f, 12, 1.0f, 0.9f, 0.35f, 1);
    } else if (kind == RW_DEFUSE) {                      /* rozbrojenie: obcegi tnace przewod */
        gbar(cx - 7, cy - 7, cx + 7, cy + 7, 2.6f, 0.75f, 0.9f, 1.0f);
        gbar(cx - 7, cy + 7, cx + 7, cy - 7, 2.6f, 0.75f, 0.9f, 1.0f);
        gfan(cx - 7, cy - 7, 2.8f, 2.8f, 10, 0.25f, 0.85f, 0.4f, 1);
        gfan(cx - 7, cy + 7, 2.8f, 2.8f, 10, 0.25f, 0.85f, 0.4f, 1);
        gbar(cx + 9, cy - 3, cx + 9, cy + 3, 2.2f, 0.25f, 0.85f, 0.4f);
    } else if (kind == RW_TIME) {                        /* koniec czasu: zegar */
        gfan(cx, cy, 9, 9, 20, 0.95f, 0.85f, 0.35f, 1);
        gfan(cx, cy, 6.8f, 6.8f, 20, 0.12f, 0.13f, 0.18f, 1);
        gbar(cx, cy, cx, cy - 5.2f, 1.8f, 0.95f, 0.85f, 0.35f);
        gbar(cx, cy, cx + 3.8f, cy + 1.5f, 1.8f, 0.95f, 0.85f, 0.35f);
    } else {                                             /* eliminacja: czaszka */
        gfan(cx, cy - 1.5f, 8, 7.5f, 18, 0.93f, 0.93f, 0.93f, 1);
        rect(cx - 4.5f, cy + 3, 9, 6, 0.93f, 0.93f, 0.93f, 1);
        gfan(cx - 3, cy - 1.5f, 2.3f, 2.5f, 10, 0.1f, 0.1f, 0.12f, 1);
        gfan(cx + 3, cy - 1.5f, 2.3f, 2.5f, 10, 0.1f, 0.1f, 0.12f, 1);
        rect(cx - 0.7f, cy + 3.6f, 1.4f, 4.4f, 0.2f, 0.2f, 0.22f, 1);
    }
}

/* dwa rzedy (Jasni, Ciemni): w rzedzie zwyciezcy ikona, jak runda sie skonczyla; pod spodem MVP rundy; ile rund zostalo */
static void drawRoundStrip(float x, float y, float w)
{
    static const int KIND_ORDER[4] = { RW_BLAST, RW_DEFUSE, RW_ELIM, RW_TIME };
    static const wchar_t *KIND_NAME[4] = { L"wybuch bomby", L"rozbrojenie", L"eliminacja", L"koniec czasu" };
    const float cw = 34.0f, x0 = x + 112.0f;
    int i, k, nr = 2 * HALF_ROUNDS, cur = (state == ST_PLAY || state == ST_PAUSE) ? roundNo - 1 : -1, tL, tD, left;
    float lx = x + 20.0f;
    wchar_t t[160];
    rect(x + 10, y + 2, w - 20, 1, 0.3f, 0.34f, 0.42f, 0.9f);
    text(2, lx, y + 22, 0, 0.85f, 0.88f, 0.95f, L"Przebieg meczu");
    for (k = 0; k < 4; k++) {                            /* legenda ikon */
        float ix = x + 205.0f + k * 138.0f;
        roundIcon(KIND_ORDER[k], ix, y + 17);
        text(2, ix + 14, y + 22, 0, 0.7f, 0.72f, 0.78f, KIND_NAME[k]);
    }
    tL = teamOfSide(SIDE_LIGHT); tD = teamOfSide(SIDE_DARK);
    left = nr - roundHistN;
    swprintf(t, 160, L"rozegrano %d z %d, zostało max %d", roundHistN, nr, left);
    text(2, x + w - 20, y + 22, 2, 0.75f, 0.78f, 0.85f, t);
    swprintf(t, 160, L"brakuje %d", WIN_ROUNDS - score[tL] > 0 ? WIN_ROUNDS - score[tL] : 0);
    text(2, x + w - 20, y + 49, 2, SIDE_COL[SIDE_LIGHT][0], SIDE_COL[SIDE_LIGHT][1], SIDE_COL[SIDE_LIGHT][2], t);
    swprintf(t, 160, L"brakuje %d", WIN_ROUNDS - score[tD] > 0 ? WIN_ROUNDS - score[tD] : 0);
    text(2, x + w - 20, y + 75, 2, SIDE_COL[SIDE_DARK][0], SIDE_COL[SIDE_DARK][1], SIDE_COL[SIDE_DARK][2], t);
    text(2, lx, y + 49, 0, SIDE_COL[SIDE_LIGHT][0], SIDE_COL[SIDE_LIGHT][1], SIDE_COL[SIDE_LIGHT][2], SIDE_NAME[SIDE_LIGHT]);
    text(2, lx, y + 75, 0, SIDE_COL[SIDE_DARK][0], SIDE_COL[SIDE_DARK][1], SIDE_COL[SIDE_DARK][2], SIDE_NAME[SIDE_DARK]);
    text(2, lx, y + 104, 0, 1.0f, 0.85f, 0.35f, L"MVP rundy");
    for (i = 0; i < nr; i++) {
        float cx = x0 + i * cw + (i >= HALF_ROUNDS ? 12.0f : 0), ry[2] = { y + 32.0f, y + 58.0f };
        int played = i < roundHistN, row;
        for (row = 0; row < 2; row++) {
            int side = row == 0 ? SIDE_LIGHT : SIDE_DARK, won = played && roundHist[i].side == side;
            if (won) rect(cx, ry[row], cw - 3, 24, SIDE_COL[side][0] * 0.45f, SIDE_COL[side][1] * 0.45f, SIDE_COL[side][2] * 0.45f, 0.95f);
            else rect(cx, ry[row], cw - 3, 24, 0.12f, 0.13f, 0.17f, played ? 0.8f : 0.5f);
            if (won) roundIcon(roundHist[i].kind, cx + (cw - 3) / 2, ry[row] + 12);
            else if (!played) { swprintf(t, 16, L"%d", i + 1); text(2, cx + (cw - 3) / 2, ry[row] + 16, 1, 0.35f, 0.37f, 0.42f, t); }
        }
        if (i == cur && !played) {                       /* trwa teraz */
            for (row = 0; row < 2; row++) {
                rect(cx - 1, ry[row] - 1, cw - 1, 2, 1, 0.85f, 0.3f, 1);
                rect(cx - 1, ry[row] + 23, cw - 1, 2, 1, 0.85f, 0.3f, 1);
                rect(cx - 1, ry[row] - 1, 2, 26, 1, 0.85f, 0.3f, 1);
                rect(cx + cw - 4, ry[row] - 1, 2, 26, 1, 0.85f, 0.3f, 1);
            }
        }
        if (played && roundHist[i].mvpCh >= 0) {         /* ikona MVP: popiersie postaci w ramce kolorem druzyny */
            float px = cx, py = y + 86.0f;
            int side = roundHist[i].side;
            rect(px, py, cw - 3, 26, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], 1);
            rect(px + 2, py + 2, cw - 7, 22, 0.30f, 0.42f, 0.58f, 1);
            portrait((int)px + 2, (int)py + 2, (int)cw - 7, 22, roundHist[i].mvpCh, 0, 0);
        } else rect(cx, y + 86.0f, cw - 3, 26, 0.12f, 0.13f, 0.17f, played ? 0.8f : 0.4f);
    }
    rect(x0 + HALF_ROUNDS * cw - 3, y + 30, 12, 84, 0.04f, 0.05f, 0.08f, 1);      /* przerwa: zmiana stron */
}

/* tabela jak w CS2: w kazdej druzynie najlepszy (najwiecej obrazen) na gorze */
static void drawScoreboard(void)
{
    static const wchar_t *COL[10] = { L"pieniądze", L"K", L"D", L"A", L"HS%", L"DMG", L"ADR", L"UD", L"EF", L"MVP" };
    static const float AT[10] = { 450, 520, 575, 630, 705, 780, 845, 905, 955, 1030 };   /* prawa krawedz kolumny */
    float w = 1050, x = winW / 2.0f - w / 2, y = state == ST_END ? 105.0f : winH / 2.0f - 300;
    int s, i, k, rounds = score[0] + score[1] + (phase == PH_LIVE && state != ST_END);
    wchar_t t[96];
    if (rounds < 1) rounds = 1;
    if (y < 4) y = 4;
    rect(x, y, w, 490 + STRIP_H, 0.04f, 0.05f, 0.08f, 0.93f);
    swprintf(t, 96, L"%ls   -   runda %d,  gra do %d wygranych", mapSet[curMap].name, roundNo, WIN_ROUNDS);
    text(0, x + w / 2, y + 30, 1, 1, 1, 1, t);
    for (s = 0; s < 2; s++) {
        int side = s == 0 ? SIDE_LIGHT : SIDE_DARK, team = side == playerSide ? 0 : 1;
        int order[MAX_BOTS + 1], n = 0;
        float ty = y + 62 + s * 200.0f;
        swprintf(t, 96, L"%ls:  %d", SIDE_NAME[side], score[team]);
        text(0, x + 20, ty, 0, SIDE_COL[side][0], SIDE_COL[side][1], SIDE_COL[side][2], t);
        for (k = 0; k < 10; k++)
            if (k > 0 || team == 0) text(2, x + AT[k], ty, 2, k == 5 ? 1.0f : 0.7f, k == 5 ? 0.85f : 0.7f, k == 5 ? 0.35f : 0.75f, COL[k]);
        for (i = -1; i < nbots; i++) {                        /* sortowanie przez wstawianie */
            int id = i < 0 ? PLAYER : i, at;
            if ((id == PLAYER && playerOut) || sideOf(id) != side) continue;
            for (at = n; at > 0; at--) {
                int o = order[at - 1];
                if (!statsBetter(id, o, id == PLAYER ? pkills : bots[id].kills, o == PLAYER ? pkills : bots[o].kills,
                                 id == PLAYER ? pdeaths : bots[id].deaths, o == PLAYER ? pdeaths : bots[o].deaths)) break;
                order[at] = o;
            }
            order[at] = id;
            n++;
        }
        for (i = 0; i < n; i++) {
            int id = order[i], alive = aliveOf(id), kl = id == PLAYER ? pkills : bots[id].kills, v[10];
            const Stat *st = &stats[id];
            float ry = ty + 28 + i * 28.0f;
            if (id == PLAYER) rect(x + 10, ry - 19, w - 20, 26, 0.3f, 0.5f, 0.3f, 0.35f);
            swprintf(t, 96, L"%ls%ls", nameOf(id), bombCarrier == id && playerSide == SIDE_DARK && bombState == BOMB_CARRIED ? L"  [bomba]" : L"");
            text(0, x + 20, ry, 0, alive ? 1.0f : 0.5f, alive ? 1.0f : 0.5f, alive ? 1.0f : 0.5f, t);
            v[0] = id == PLAYER ? money : bots[id].money;
            v[1] = kl;
            v[2] = id == PLAYER ? pdeaths : bots[id].deaths;
            v[3] = st->assists;
            v[4] = kl > 0 ? (int)(100.0f * st->hsk / kl + 0.5f) : 0;
            if (v[4] > 100) v[4] = 100;                       /* zabicie swojego odejmuje fraga */
            v[5] = (int)(st->dmg + 0.5f);
            v[6] = (int)(st->dmg / rounds + 0.5f);
            v[7] = (int)(st->ud + 0.5f);
            v[8] = st->ef;
            v[9] = st->mvp;
            for (k = 0; k < 10; k++) {
                if (k == 0 && team != 0) continue;            /* pieniadze przeciwnika sa tajne */
                swprintf(t, 96, k == 0 ? L"$ %d" : k == 4 ? L"%d%%" : L"%d", v[k]);
                text(0, x + AT[k], ry, 2, k == 0 ? 0.5f : 1.0f, 1.0f, k == 0 ? 0.55f : k == 5 ? 0.6f : 1.0f, t);
            }
        }
    }
    text(2, x + w / 2, y + 478, 1, 0.65f, 0.68f, 0.75f,
         L"K zabicia  D zgony  A asysty  HS% w głowę  DMG obrażenia  ADR na rundę  UD granatami  EF oślepieni  MVP najlepszy w rundzie");
    drawRoundStrip(x, y + 490, w);
}

#include "listy.h"

/* kat zrodla ciosu wzgledem patrzenia: 0 przed Toba, +pi/2 z prawej. Liczony na biezaco, wiec przy
 * obrocie luk wedruje i trafia na gore wtedy, gdy patrzysz w strone strzelca. */
#ifndef STREFA_ANDROID
static void drawNetForm(void);
static void drawLobby(void);
static void drawNetTop(void);
static void drawNetScoreboard(void);
#endif
static float hurtAngle(V3 from) { return atan2f(from.x - ppos.x, -(from.z - ppos.z)) - yaw; }

static void drawHurt(float cx, float cy)
{
    int i, k, pass;
    for (i = 0; i < HURT_MARKS; i++) {
        float ang, fade, r0, wide, span = 0.52f;
        if (hurtMark[i].t <= 0) continue;
        ang = hurtAngle(hurtMark[i].from);
        fade = clampf(hurtMark[i].t / 0.7f, 0, 1);
        r0 = winH * 0.17f;
        wide = winH * (0.020f + 0.022f * hurtMark[i].power);          /* mocniejsze trafienie: grubszy */
        for (pass = 0; pass < 2; pass++) {                            /* ciemna obwodka, potem czerwien */
            float edge = pass ? 0 : winH * 0.004f;
            if (pass) glColor4f(1.0f, 0.07f, 0.05f, 0.92f * fade); else glColor4f(0.1f, 0, 0, 0.7f * fade);
            glBegin(GL_QUADS);
            for (k = -8; k < 8; k++) {
                float u0 = k / 8.0f, u1 = (k + 1) / 8.0f, a0 = ang + u0 * span, a1 = ang + u1 * span;
                float w0 = wide * (1 - u0 * u0) + 1 + edge, w1 = wide * (1 - u1 * u1) + 1 + edge, in = r0 - edge;
                glVertex2f(cx + sinf(a0) * in, cy - cosf(a0) * in);
                glVertex2f(cx + sinf(a0) * (r0 + w0), cy - cosf(a0) * (r0 + w0));
                glVertex2f(cx + sinf(a1) * (r0 + w1), cy - cosf(a1) * (r0 + w1));
                glVertex2f(cx + sinf(a1) * in, cy - cosf(a1) * in);
            }
            glEnd();
            glBegin(GL_TRIANGLES);                                    /* grot w srodku luku: dokladny kierunek */
            glVertex2f(cx + sinf(ang - 0.11f - edge / r0) * (r0 + wide), cy - cosf(ang - 0.11f - edge / r0) * (r0 + wide));
            glVertex2f(cx + sinf(ang) * (r0 + wide * 2.1f + edge * 2), cy - cosf(ang) * (r0 + wide * 2.1f + edge * 2));
            glVertex2f(cx + sinf(ang + 0.11f + edge / r0) * (r0 + wide), cy - cosf(ang + 0.11f + edge / r0) * (r0 + wide));
            glEnd();
        }
    }
}

static void drawHud(void)
{
    float cx = winW / 2.0f, cy = winH / 2.0f;
    wchar_t t[160];

    setOrtho();
#ifndef STREFA_ANDROID
    if (state == ST_NET) { drawNetForm(); return; }
    if (state == ST_LOBBY) { drawLobby(); return; }
#endif

    if (state == ST_SELECT) { drawSelect(); return; }
    if (state == ST_MAP) { drawMapSelect(); return; }
    if (state == ST_MENU) {
        rect(0, 0, (float)winW, (float)winH, 0.03f, 0.04f, 0.06f, 0.82f);
        text(1, cx, cy - 215, 1, 1.0f, 0.65f, 0.15f, L"STREFA " STREFA_WERSJA);
        text(0, cx, cy - 175, 1, 0.9f, 0.9f, 0.9f, L"5 na 5: Ciemni podkładają bombę na A lub B, Jaśni bronią i rozbrajają.");
        text(0, cx, cy - 145, 1, 0.9f, 0.9f, 0.9f, L"Mecz do 13 wygranych rund, zmiana stron po 12.");
#ifdef STREFA_ANDROID
        text(0, cx, cy - 90, 1, 1, 1, 1, L"Lewy kciuk - ruch (lekko: cichy chód)     prawy - przeciągnij, żeby celować");
        text(0, cx, cy - 55, 1, 1, 1, 1, L"OGIEŃ można trzymać i jednocześnie przeciągać, żeby poprawić cel");
        text(0, cx, cy - 20, 1, 1.0f, 0.85f, 0.4f, L"SKLEP na starcie rundy     bronie wybierasz na pasku na dole");
        text(0, cx, cy + 15, 1, 0.7f, 0.9f, 1.0f, L"PODŁÓŻ i ROZBRÓJ: przytrzymaj przycisk, który pojawi się na miejscu");
        text(0, cx, cy + 45, 1, 1.0f, 0.9f, 0.5f, L"W grze: głośniej = OGIEŃ (lewy przycisk), ciszej = luneta / lekko (prawy)");
        swprintf(t, 160, L"Poziom trudności: %ls", DIFF[difficulty]);
        text(0, cx, cy + 80, 1, 0.4f, 0.9f, 1.0f, t);
#else
        text(0, cx, cy - 100, 1, 1, 1, 1, L"W A S D - ruch     Mysz - celowanie     Lewy - strzał     Prawy - luneta / pchnięcie nożem");
        text(0, cx, cy - 70, 1, 1, 1, 1, L"Spacja - skok     Ctrl - kucanie     Shift - cichy chód     R - przeładowanie");
        text(0, cx, cy - 40, 1, 1.0f, 0.85f, 0.4f, L"B - zakupy (cyfry jak w CS:GO)     F3 - autozakup     F4 - powtórka");
        text(0, cx, cy - 10, 1, 1, 1, 1, L"1 główna   2 pistolet   3 broń ręczna   4 granaty i przedmiot   5 bomba   Q - poprzednia   H - obejrzyj broń   E - okrzyk");
        text(0, cx, cy + 20, 1, 0.7f, 0.9f, 1.0f, L"Bomba: 5, potem trzymaj lewy przycisk (lub E) na A/B     G - wyrzuć broń / bombę     E - rozbrajaj     Tab - tabela");
        text(0, cx, cy + 50, 1, 1, 1, 1, L"Esc - pauza     F11 - pełny ekran     F5 - muzyka     F6 - okrzyki     F9 - jakość grafiki");
        text(0, cx, cy + 80, 1, 1.0f, 0.9f, 0.5f, L"Przedmioty: E - podnieś     rzut po puszczeniu: lewy mocny, prawy słaby, oba średni     G - odłóż     6 - wyjmij     (broń: E - podnieś lub zamień)");
        swprintf(t, 160, L"Poziom:  F1 dziecko   F2 łatwy   F3 normalny   F4 trudny      (teraz: %ls)", DIFF[difficulty]);
        text(0, cx, cy + 118, 1, 0.4f, 0.9f, 1.0f, t);
        drawModes();
        text(1, cx, cy + 232, 1, 0.4f, 1.0f, 0.5f, L"ENTER - wybór postaci i mapy      N - gra sieciowa");
        text(0, cx, cy + 264, 1, 0.65f, 0.65f, 0.65f, L"Esc - wyjście");
#endif
        return;
    }
    if (state == ST_END) {
        int won = score[0] > score[1], draw = score[0] == score[1];
        rect(0, 0, (float)winW, (float)winH, 0.03f, 0.04f, 0.06f, 0.85f);
        text(1, cx, 40, 1, draw ? 1.0f : won ? 0.4f : 1.0f, draw ? 0.85f : won ? 1.0f : 0.35f, draw ? 0.3f : won ? 0.5f : 0.3f, draw ? L"REMIS" : won ? L"WYGRANY MECZ" : L"PRZEGRANY MECZ");
        swprintf(t, 160, L"%d : %d", score[0], score[1]);
        text(1, cx, 84, 1, 1, 1, 1, t);
        drawScoreboard();
#ifndef STREFA_ANDROID
        text(0, winW - 30.0f, 40.0f, 2, 0.4f, 1.0f, 0.5f, L"Enter - menu");
#endif
        return;
    }

    if (!pdead && smoked(add(ppos, v3(0, eye, 0)), add(ppos, v3(0, eye, 0)))) rect(0, 0, (float)winW, (float)winH, 0.70f, 0.70f, 0.72f, 0.82f);
    if (zoom) drawScope();
    if (whiteT > 0) rect(0, 0, (float)winW, (float)winH, 1, 1, 1, clampf(whiteT / 1.4f, 0, 1));
    if (nukeT > 0) rect(0, 0, (float)winW, (float)winH, 1.0f, 0.8f, 0.45f, clampf((nukeT - 0.9f) * 1.2f, 0, 0.85f));
    if (!pdead) {
        if (dmgFlash > 0) rect(0, 0, (float)winW, (float)winH, 0.8f, 0, 0, dmgFlash * 0.4f);   /* slabiej, zeby luk byl wyrazny */
        drawHurt(cx, cy);
    }
    if (!pdead && (weapon != W_BOMB || itemOut) && defuser != PLAYER && !stunned(PLAYER)) {   /* celownik */
        int aim = aimedAt(), foe = aim >= 0 && bots[aim].side != playerSide, mate = aim >= 0 && !foe;
        if (mate) {                                          /* swoj: znak zakazu zamiast celownika */
            int k, pass;
            for (pass = 0; pass < 2; pass++) {
                glLineWidth(pass ? 3.0f : 7.0f);
                if (pass) glColor3f(0.95f, 0.08f, 0.08f); else glColor3f(1, 1, 1);
                glBegin(GL_LINE_LOOP);
                for (k = 0; k < 28; k++) glVertex2f(cx + cosf(k * 2 * PI / 28) * 14, cy + sinf(k * 2 * PI / 28) * 14);
                glEnd();
                glBegin(GL_LINES);
                glVertex2f(cx - 10, cy - 10); glVertex2f(cx + 10, cy + 10);
                glEnd();
            }
            glLineWidth(1.0f);
        } else {
            float r = foe ? 1.0f : 0.2f, g = foe ? 0.1f : 1.0f, b = foe ? 0.1f : 0.3f;
            if (!zoom) {
                float gap = 5 + recoil * 70 + (WEAP[weapon].kind == K_SHOTGUN ? 22 : 0);
                rect(cx - gap - 8, cy - 1, 8, 2, r, g, b, 1);
                rect(cx + gap, cy - 1, 8, 2, r, g, b, 1);
                rect(cx - 1, cy - gap - 8, 2, 8, r, g, b, 1);
                rect(cx - 1, cy + gap, 2, 8, r, g, b, 1);
            }
            if (foe) rect(cx - 2.5f, cy - 2.5f, 5, 5, r, g, b, 1);       /* czerwona kropka, tez w lunecie */
        }
    }
    if (hitMark > 0) {
        glColor3f(1, 1, 1);
        glBegin(GL_LINES);
        glVertex2f(cx - 12, cy - 12); glVertex2f(cx - 5, cy - 5);
        glVertex2f(cx + 12, cy - 12); glVertex2f(cx + 5, cy - 5);
        glVertex2f(cx - 12, cy + 12); glVertex2f(cx - 5, cy + 5);
        glVertex2f(cx + 12, cy + 12); glVertex2f(cx + 5, cy + 5);
        glEnd();
    }
    if (hitT > 0 && !pdead) text(0, cx + 40, cy + 36, 0, 1.0f, 0.55f, 0.4f, hitText);
    drawRadar();
#ifndef STREFA_ANDROID
    if (netOn) drawNetTop(); else
#endif
    drawTopBar();
    drawFeed();
#ifndef STREFA_ANDROID                          /* na telefonie listy zaslanialyby dotyk: osobny uklad przy nastepnym APK */
    if (state == ST_PLAY && !buyMenu && !keys[VK_TAB]) drawTeamLists();
#endif
    text(2, 16, MH * radarScale() + 42.0f, 0, 0.9f, 0.9f, 0.9f, mapSet[curMap].name);

    if (!pdead) {
        /* wybrana postac przy krawedzi ekranu */
        rect(HX(16), HBOT - 264.0f, 200, 180, 0, 0, 0, 0.40f);
        wornKit = pkit && playerSide == SIDE_LIGHT;
        miniLive = 1;
        portrait(HX(16), HBOT - 264, 200, 154, playerChar, 0, -18);
        miniLive = 0;
        miniOverlay(HX(16), HBOT - 264.0f, 200, 154, hurtLevel(php), miniFlinch, miniT);
        if (hurtLevel(php)) {
            int lv = hurtLevel(php);
            text(2, HX(22), HBOT - 246.0f, 0, 1.0f, lv == 1 ? 0.85f : lv == 2 ? 0.55f : 0.25f, lv == 1 ? 0.35f : 0.2f, MINI_STATE[lv]);
        }
        if (wornKit) {                                   /* przedmiot z plecow, powiekszony w rogu miniatury */
            rect(HX(146), HBOT - 262.0f, 68, 68, 0.16f, 0.34f, 0.55f, 0.90f);
            propIcon = 1;
            if (defuser != PLAYER) propView(HX(146), HBOT - 262, 68, 68, 1, 0);
            propIcon = 0;
        }
        wornKit = 0;
        textFit(HX(116), HBOT - 90.0f, 196, 1.0f, 0.85f, 0.4f, CHARS[playerChar].name);
        rect(HX(16), HBOT - 82.0f, 200, 66, 0, 0, 0, 0.55f);
        rect(HX(24), HBOT - 24.0f, php * 1.84f, 5, php > 35 ? 0.3f : 1.0f, php > 35 ? 0.9f : 0.25f, 0.3f, 1);
        swprintf(t, 160, L"Zdrowie: %d", (int)ceilf(php));
        text(0, HX(24), HBOT - 58.0f, 0, 1, 1, 1, t);
        swprintf(t, 160, L"Pancerz: %d%ls", (int)ceilf(armor), helmet && armor > 0 ? L" + hełm" : L"");
        text(0, HX(24), HBOT - 33.0f, 0, 0.7f, 0.85f, 1.0f, t);
        if (pkit) {
            swprintf(t, 160, L"Zestaw: %ls", BOMBS[curMap].kit);
            text(2, HX(228), HBOT - 26.0f, 0, 0.55f, 0.8f, 1.0f, t);
        }
        if (bombState == BOMB_CARRIED && bombCarrier == PLAYER && (phase == PH_FREEZE || phase == PH_LIVE)) drawBombBadge(HX(228), HBOT - 76.0f);
        if (owns(W_BOMB) && weapon != W_BOMB) {
#ifdef STREFA_ANDROID
            swprintf(t, 160, L"Masz bombę: %ls", BOMBS[curMap].bomb);
#else
            swprintf(t, 160, L"5 - bomba: %ls", BOMBS[curMap].bomb);
#endif
            text(2, HX(228), HBOT - 26.0f, 0, 1.0f, 0.66f, 0.22f, t);
        }

        if (hands[PLAYER].held >= 0) {
            const ItemDef *d = itemDef(hands[PLAYER].held);
#ifdef STREFA_ANDROID
            if (!itemOut) swprintf(t, 160, L"W kieszeni: %ls", d->name);
#else
            if (!itemOut) swprintf(t, 160, L"6 - %ls", d->name);
#endif
#ifdef STREFA_ANDROID
            else swprintf(t, 160, L"trzymaj i puść OGIEŃ: rzut");
#else
            else swprintf(t, 160, L"trzymaj i puść: rzut     G - odłóż");
#endif
#ifdef STREFA_ANDROID
            text(2, winW - 24.0f, NADE_Y - 26.0f - (MONEY_Y > AMMO_Y ? 0.0f : 52.0f), 2, 1.0f, 0.88f, 0.45f, t);
#else
            text(2, winW - 24.0f, POP_Y - 28.0f, 2, 1.0f, 0.88f, 0.45f, t);     /* nad kwota i dopiskiem o nagrodzie */
#endif
        }
        if (itemOut && hands[PLAYER].held >= 0) swprintf(t, 160, L"%ls   -%d zdrowia", itemDef(hands[PLAYER].held)->name, itemDamage(itemDef(hands[PLAYER].held)));
        else if (weapon == W_KNIFE) swprintf(t, 160, L"%ls   obrażenia %+d%%", weaponName(weapon), handPercent(playerChar, handKind[PLAYER]));
        else if (weapon == W_BOMB) swprintf(t, 160, L"%ls", weaponName(weapon));
        else if (isNade(weapon)) swprintf(t, 160, L"%ls   × %d", WEAP[weapon].name, nade[weapon - W_HE]);
        else swprintf(t, 160, L"%ls   %d / %d", WEAP[weapon].name, mag[weapon], res[weapon]);
        text(0, winW - 24.0f, AMMO_Y, 2, 1, 0.9f, 0.6f, t);
        swprintf(t, 160, L"4: HE %d   błysk %d   dym %d", nade[0], nade[1], nade[2]);
        if (hands[PLAYER].held >= 0) swprintf(t + wcslen(t), 160 - wcslen(t), L"   %ls", itemDef(hands[PLAYER].held)->name);     /* na koncu listy */
        if (nade[0] + nade[1] + nade[2] || hands[PLAYER].held >= 0) text(2, winW - 24.0f, NADE_Y, 2, 0.85f, 0.9f, 0.8f, t);
        if (stunned(PLAYER)) {                               /* przewrocony: ciemne brzegi i pasek dochodzenia do siebie */
            float k = lieness(PLAYER), u = stun[PLAYER].t / stun[PLAYER].dur;
            int e;
            for (e = 0; e < 6; e++) {
                float m = e * 18.0f, a = (0.42f - e * 0.065f) * k;
                rect(m, m, winW - 2 * m, 18, 0.05f, 0, 0, a);
                rect(m, winH - m - 18, winW - 2 * m, 18, 0.05f, 0, 0, a);
                rect(m, m + 18, 18, winH - 2 * m - 36, 0.05f, 0, 0, a);
                rect(winW - m - 18, m + 18, 18, winH - 2 * m - 36, 0.05f, 0, 0, a);
            }
            text(0, cx, cy + 64, 1, 1.0f, 0.85f, 0.4f, rising(PLAYER) ? L"Wstajesz..." : L"Przewrócony! Dochodzisz do siebie...");
            rect(cx - 130, cy + 76, 260, 10, 0, 0, 0, 0.6f);
            rect(cx - 128, cy + 78, 256 * clampf(u, 0, 1), 6, 1.0f, 0.8f, 0.25f, 1);
        } else if (reloadT > 0 && !itemOut) text(0, cx, cy + 70, 1, 1, 0.85f, 0.4f, L"Przeładowanie...");
        else if (!itemOut && isGun(weapon) && mag[weapon] == 0 && res[weapon] == 0)
            text(0, cx, cy + 70, 1, 1, 0.4f, 0.3f, L"Brak amunicji: zmień broń");
    } else {
        if (spectate >= 0 && spectate < nbots && bots[spectate].alive) {
            const wchar_t *why = L"";
            wchar_t tail[64];
            if (specAuto) specScore(spectate, &why);
#ifdef STREFA_ANDROID
            swprintf(tail, 64, specAuto ? L"dotknij - ręcznie" : L"dotknij - następny");
#else
            swprintf(tail, 64, specAuto ? L"klik - ręcznie" : L"klik - następny");
#endif
            if (specAuto) swprintf(t, 160, L"Kamera automatyczna: %ls%ls%ls   (zdrowie %d)      %ls", nameOf(spectate), *why ? L" - " : L"", why, (int)ceilf(bots[spectate].hp), tail);
            else swprintf(t, 160, L"Obserwujesz: %ls   (zdrowie %d)      %ls (po ostatnim: automat)", nameOf(spectate), (int)ceilf(bots[spectate].hp), tail);
            text(0, cx, winH - 40.0f, 1, 0.9f, 0.95f, 1.0f, t);
        } else text(0, cx, winH - 40.0f, 1, 0.9f, 0.95f, 1.0f, L"Cała twoja drużyna wyeliminowana");
        text(0, cx, winH - 72.0f, 1, 1.0f, 0.4f, 0.35f, L"ZGINĄŁEŚ - wracasz w następnej rundzie");
    }
    swprintf(t, 160, L"$ %d", money);
    text(0, winW - 24.0f, MONEY_Y, 2, 0.45f, 1.0f, 0.5f, t);
    if (popT > 0) text(0, winW - 24.0f, POP_Y, 2, 0.7f, 1.0f, 0.6f, popText);

    if (msgT > 0 && msg[0] && phase != PH_OVER) text(0, cx, cy - 120, 1, 1, 0.85f, 0.3f, msg);
    if (phase == PH_FREEZE) {
        swprintf(t, 160, L"Start za %d", (int)ceilf(phaseT));
        text(1, cx, cy - 160, 1, 1, 1, 1, t);
        swprintf(t, 160, L"Grasz po stronie: %ls", SIDE_NAME[playerSide]);
        text(0, cx, 100, 1, SIDE_COL[playerSide][0], SIDE_COL[playerSide][1], SIDE_COL[playerSide][2], t);
    }
    if (!pdead && buyTimeLeft() >= 0 && !buyMenu && inBuyZone()) {
#ifdef STREFA_ANDROID
        swprintf(t, 160, L"Zakupy jeszcze %d s", buyTimeLeft());
#else
        swprintf(t, 160, L"B - zakupy (jeszcze %d s)", buyTimeLeft());
#endif
        text(2, cx, BUYHINT_Y, 1, 0.8f, 0.9f, 1.0f, t);
    }

    /* bomba: podpowiedzi i okienko kodu */
    if (phase == PH_LIVE && !pdead) {
        if (weapon == W_BOMB && plantT <= 0)
#ifdef STREFA_ANDROID
            text(0, cx, cy + 110, 1, 1.0f, 0.8f, 0.4f, siteAt(ppos) >= 0 ? L"Przytrzymaj PODŁÓŻ albo OGIEŃ" : L"Idź na bombsite A albo B");
#else
            text(0, cx, cy + 110, 1, 1.0f, 0.8f, 0.4f, siteAt(ppos) >= 0 ? L"Trzymaj lewy przycisk (lub E), żeby podłożyć" : L"Idź na bombsite A albo B");
#endif
        if (playerSide == SIDE_LIGHT && bombState == BOMB_PLANTED && defuser != PLAYER && flatDist(ppos, bombPos) < 1.8f && fabsf(ppos.y - bombPos.y) < 1.3f) {
#ifdef STREFA_ANDROID
            swprintf(t, 160, pkit ? L"Przytrzymaj ROZBRÓJ (%ls, 5 s)" : L"Przytrzymaj ROZBRÓJ (bez zestawu, 10 s)", BOMBS[curMap].kit);
#else
            swprintf(t, 160, pkit ? L"Trzymaj E, żeby rozbroić (%ls, 5 s)" : L"Trzymaj E, żeby rozbroić (bez zestawu, 10 s)", BOMBS[curMap].kit);
#endif
            text(0, cx, cy + 110, 1, 0.55f, 0.85f, 1.0f, t);
        }
    }
    if (phase == PH_LIVE && bombCarrier == PLAYER && plantT > 0) {
        swprintf(t, 160, L"%ls - uzbrajanie", BOMBS[curMap].bomb);
        drawCodeWindow(CODE_X, cy - 110, t, codeShown, plantT / PLANT_TIME);
    } else if (phase == PH_LIVE && defuser == PLAYER) {
        swprintf(t, 160, L"%ls - rozbrajanie", BOMBS[curMap].bomb);
        drawCodeWindow(CODE_X, cy - 110, t, codeShown, defuseT / (pkit ? DEFUSE_KIT : DEFUSE_TIME));
    }

    /* przedmiot w zasiegu i okienko po podniesieniu */
    if (!pdead && !buyMenu && state == ST_PLAY) {
        int g = -1, gun = -1, mv = -1, act = stunned(PLAYER) || defuser == PLAYER || plantT > 0 ? ML_NONE : playerMeleeOption(&mv);
        int bodyI = -1;
        if (carryId < 0) reachFor3(&gun, &g, &bodyI);
        if (act) {                                 /* przy kims E to walka wrecz, nie podnoszenie */
            const wchar_t *how = act == ML_KICK ? L"kopnij" : act == ML_LUNGE ? L"atak barkiem" : L"popchnij";
#ifdef STREFA_ANDROID
            swprintf(t, 160, L"E: %ls - %ls", how, nameOf(mv));
#else
            swprintf(t, 160, L"E - %ls: %ls", how, nameOf(mv));
#endif
            text(0, cx, cy + 145, 1, 1.0f, 0.62f, 0.45f, t);
            gun = g = bodyI = -1;
        }
        if (bodyI >= 0 && defuser != PLAYER && plantT <= 0) {
#ifdef STREFA_ANDROID
            swprintf(t, 160, L"Podnieś ciało: %ls", nameOf(bodyI));
#else
            swprintf(t, 160, L"E - podnieś ciało: %ls (%.0f kg)", nameOf(bodyI), charKg(bots[bodyI].ch));
#endif
            text(0, cx, cy + 145, 1, 0.85f, 0.95f, 0.65f, t);
        } else if (carryId >= 0 && body[carryId].st == BD_CARRY) {
            text(0, cx, cy + 145, 1, 0.85f, 0.95f, 0.65f, L"G - połóż    rzut po puszczeniu: lewy mocno, prawy słabo, oba średnio");
        }
        if (gun >= 0 && defuser != PLAYER && plantT <= 0 && drops[gun].w == DROP_KIT) {
#ifdef STREFA_ANDROID
            swprintf(t, 160, L"Podnieś zestaw: %ls", BOMBS[curMap].kit);
#else
            swprintf(t, 160, L"E - podnieś zestaw: %ls", BOMBS[curMap].kit);
#endif
            text(0, cx, cy + 145, 1, 0.70f, 0.90f, 1.0f, t);
        } else if (gun >= 0 && defuser != PLAYER && plantT <= 0) {
            int w = drops[gun].w, full = isNade(w) ? !wantsDrop(PLAYER, w) : (isPrimary(w) ? priW : secW) >= 0;
#ifdef STREFA_ANDROID
            swprintf(t, 160, full && !isNade(w) ? L"Zamień na: %ls" : L"Podnieś: %ls", WEAP[w].name);
#else
            swprintf(t, 160, isNade(w) ? (full ? L"%ls: nie uniesiesz więcej" : L"E - podnieś: %ls") : full ? L"E - zamień na: %ls" : L"E - podnieś: %ls", WEAP[w].name);
#endif
            text(0, cx, cy + 145, 1, 0.70f, 0.90f, 1.0f, t);
        }
        if (g >= 0 && defuser != PLAYER && plantT <= 0) {
            const ItemDef *d = itemDef(ground[g].kind);
#ifdef STREFA_ANDROID
            swprintf(t, 160, L"Podnieś: %ls  (-%d)", d->name, itemDamage(d));
#else
            swprintf(t, 160, hands[PLAYER].held >= 0 ? L"E - zamień na: %ls  (-%d zdrowia)" : L"E - podnieś: %ls  (-%d zdrowia)", d->name, itemDamage(d));
#endif
            text(0, cx, cy + 145, 1, 1.0f, 0.9f, 0.5f, t);
        }
        if (!act && bodyI < 0 && gun < 0 && g < 0 && carryId < 0 && plantT <= 0 && defuser != PLAYER) {      /* drzwi w zasiegu */
            int dr = doorReach();
            if (dr >= 0) text(0, cx, cy + 145, 1, 0.80f, 0.92f, 1.0f, doorHint(dr));
        }
        drawPickNote();
#ifndef STREFA_ANDROID
        if (!pdead && tauntsOn && ownT <= 0 && ownCd > 0) {            /* przerwa miedzy okrzykami */
            swprintf(t, 160, L"okrzyk za %d s", (int)ceilf(ownCd));
            text(2, winW - 24.0f, POP_Y - 54.0f, 2, 0.70f, 0.75f, 0.85f, t);
        }
#endif
    }

    if (!buyMenu) drawChat();

    if (buyMenu && state == ST_PLAY) drawBuyMenu();

    if (phase == PH_OVER) {
        rect(cx - 320, cy - 230, 640, playerStar ? 188 : 158, 0, 0, 0, 0.72f);
        swprintf(t, 160, L"%ls WYGRYWAJĄ RUNDĘ", winnerSide == SIDE_DARK ? L"CIEMNI" : L"JAŚNI");
        text(1, cx, cy - 180, 1, SIDE_COL[winnerSide][0], SIDE_COL[winnerSide][1], SIDE_COL[winnerSide][2], t);
        text(0, cx, cy - 145, 1, 1, 1, 1, winWhy);
        if (blastTaken > 0) swprintf(t, 160, L"Premia: %d $      wybuch zabrał ci %d zdrowia", roundIncome, blastTaken);
        else swprintf(t, 160, L"Premia: %d $", roundIncome);
        text(0, cx, cy - 115, 1, 0.55f, 1.0f, 0.6f, t);
        if (jinTune >= 0 && musicOn) {
            swprintf(t, 160, L"Gra: %ls", TUNES[jinTune].name);
            text(2, cx, cy - 86, 1, 0.80f, 0.85f, 0.95f, t);
        }
        if (playerStar) text(0, cx, cy - 54, 1, 1.0f, 0.82f, 0.25f, L"MVP rundy to Ty - jesteś najlepszy!");
    }

    drawPraise();
    drawDeadCam();
    drawJoy();
#ifndef STREFA_ANDROID
    if (keys[VK_TAB] && (state == ST_PLAY || state == ST_PAUSE) && netOn) drawNetScoreboard(); else
#endif
    if (keys[VK_TAB] && state == ST_PLAY) drawScoreboard();

    if (state == ST_PAUSE) {
        rect(0, 0, (float)winW, (float)winH, 0, 0, 0, 0.6f);
        text(1, cx, cy - 40, 1, 1, 1, 1, L"PAUZA");
#ifndef STREFA_ANDROID
        text(0, cx, cy + 10, 1, 1, 1, 1, L"Enter lub Esc - wróć do gry     M - menu główne (przerywa mecz)");
        swprintf(t, 160, L"Czułość myszy ( [ ] ): %d", (int)(sens * 10000 + 0.5f));
        text(0, cx, cy + 45, 1, 0.7f, 0.9f, 1, t);
#endif
    }
}

/* nakladka profilera (F8): srednia / maksimum z ostatniej sekundy */
static void drawProfile(void)
{
    wchar_t t[200];
    const ProfWin *w = &pfShow;
    float x = winW - 480.0f, y = winH - 330.0f, n;
    int i;
    if (!profOn) return;
    rect(x - 8, y - 6, 478, 270, 0, 0, 0, 0.62f);
    text(2, x, y, 0, 1.0f, 0.85f, 0.3f, L"PROFIL (F8)   średnia / maksimum z 1 s, ms");
    y += 24;
    if (!pfHaveShow) { text(2, x, y, 0, 0.8f, 0.8f, 0.8f, L"zbieram dane..."); return; }
    n = w->frames > 0 ? (float)w->frames : 1.0f;
    swprintf(t, 200, L"klatek/s %.0f    czas klatki %.1f / %.1f    >20 ms: %d   >33 ms: %d   >50 ms: %d", w->frames * 1000.0 / (w->t > 1 ? w->t : 1), w->fsum / n, w->fmx, w->s20, w->s33, w->s50);
    text(2, x, y, 0, w->s33 ? 1.0f : 0.7f, w->s33 ? 0.5f : 1.0f, w->s33 ? 0.4f : 0.7f, t); y += 24;
    for (i = 0; i < PF_N; i += 3) {
        int k;
        t[0] = 0;
        for (k = i; k < i + 3 && k < PF_N; k++) {
            wchar_t part[64];
            swprintf(part, 64, L"%ls %.1f/%.1f   ", pfName[k], w->sum[k] / n, w->mx[k]);
            wcscat(t, part);
        }
        text(2, x, y, 0, 0.85f, 0.9f, 1.0f, t); y += 22;
    }
    if (pfGpuOk > 0) {
        float tot = 0;
        for (i = 0; i < PFG_N; i++) tot += w->gn[i] ? (float)(w->gsum[i] / w->gn[i]) : 0.0f;
        swprintf(t, 200, L"GPU: cień %.1f   scena %.1f   obróbka %.1f   razem %.1f ms", w->gn[0] ? w->gsum[0] / w->gn[0] : 0.0, w->gn[1] ? w->gsum[1] / w->gn[1] : 0.0,
                 w->gn[2] ? w->gsum[2] / w->gn[2] : 0.0, tot);
        text(2, x, y, 0, 0.7f, 1.0f, 0.8f, t);
    } else text(2, x, y, 0, 0.7f, 0.7f, 0.7f, L"GPU: karta nie udostępnia pomiaru czasu");
    y += 22;
    if (tilesReady) { swprintf(t, 200, L"Świat: w kadrze %d z %d kafelków ścian (reszta pomijana)", tilesSeen, tilesAll); text(2, x, y, 0, 0.7f, 1.0f, 0.8f, t); }
    y += 24;
    text(2, x, y, 0, 0.7f, 0.7f, 0.7f, L"CPU: swap = czekanie na kartę / v-sync, uśpienie = pauza pętli");
    y += 22;
    text(2, x, y, 0, 0.7f, 0.7f, 0.7f, L"Co 5 s zapis do strefa-profil.txt (obok gry)");
}
