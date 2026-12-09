/* sterowanie dotykowe i przyciski glosnosci: ustawiaja te same zmienne co klawiatura i mysz.
   Wspolrzedne w "pikselach gry": ekran ma zawsze 720 wysokosci. */

enum { TB_KEY, TB_FIRE, TB_AIM, TB_JUMP, TB_CROUCH, TB_RELOAD, TB_USE, TB_DROP, TB_SLOT, TB_TAB, TB_SENS, TB_ACT, TB_LOOK };
typedef struct { float x, y, w, h; int round, kind, arg; wchar_t label[24]; } TouchBtn;
enum { TR_NONE, TR_BUTTON, TR_JOY, TR_LOOK };
typedef struct { int down, id, role, kind, arg, state; float x0, y0, x, y; } Finger;

#define MAX_FINGERS 10
#define MAX_TBTN 32
#define JOY_RADIUS 95.0f
#define JOY_WALK 0.62f              /* ponizej: cichy chod */

static Finger fingers[MAX_FINGERS];
static int touchSens = 3;           /* 1..10 */
static int crouchOn, crouchAir, tabOn, fireFresh, aimFresh, jumpFresh, useFresh;
static float lookRest[2];
/* przyciski glosnosci: [0] glosniej = lewy przycisk myszy, [1] ciszej = prawy */
static int volOwned[2], volHeld[2], volFresh[2];

/* W grze przejmujemy je, w menu i na pauzie dalej reguluja glosnosc telefonu. Zwraca 1, gdy zdarzenie zuzyte. */
static int volumeKey(int right, int down, int repeat)
{
    if (!down) {
        int used = volOwned[right];
        volOwned[right] = volHeld[right] = 0;
        return used;
    }
    if (repeat) return volOwned[right];
    volOwned[right] = state == ST_PLAY;
    volHeld[right] = volOwned[right];
    if (!volOwned[right]) return 0;
    volFresh[right] = 1;
    if (right) mousePressedR = 1; else mousePressed = 1;
    return 1;
}

static void tbAdd(TouchBtn *b, int *n, float x, float y, float w, float h, int round, int kind, int arg, const wchar_t *label)
{
    TouchBtn *t;
    if (*n >= MAX_TBTN) return;
    t = &b[(*n)++];
    t->x = x; t->y = y; t->w = w; t->h = h; t->round = round; t->kind = kind; t->arg = arg;
    wcsncpy(t->label, label, 23);
    t->label[23] = 0;
}
static void tbCircle(TouchBtn *b, int *n, float cx, float cy, float r, int kind, const wchar_t *label) { tbAdd(b, n, cx - r, cy - r, 2 * r, 2 * r, 1, kind, 0, label); }
static void tbKey(TouchBtn *b, int *n, float x, float y, float w, float h, int key, const wchar_t *label) { tbAdd(b, n, x, y, w, h, 0, TB_KEY, key, label); }

static int nearDefuse(void) { return playerSide == SIDE_LIGHT && bombState == BOMB_PLANTED && phase == PH_LIVE && flatDist(ppos, bombPos) < 1.8f; }
static int canPlant(void) { return bombCarrier == PLAYER && bombState == BOMB_CARRIED && phase == PH_LIVE && siteAt(ppos) >= 0; }

static void buyRect(float *x, float *y, float *w, float *h) { *w = 880; *h = 480; *x = winW / 2.0f - 440; *y = winH / 2.0f - 240; }

/* przyciski widoczne w tej chwili */
static int touchLayout(TouchBtn *b)
{
    int n = 0, i;
    float W = (float)winW, H = (float)winH, cx = W / 2, cy = H / 2;
    switch (state) {
    case ST_MENU:
        tbKey(b, &n, cx - 342, cy + 95, 159, 48, VK_F1, DIFF[0]);
        tbKey(b, &n, cx - 167, cy + 95, 159, 48, VK_F2, DIFF[1]);
        tbKey(b, &n, cx + 8, cy + 95, 159, 48, VK_F3, DIFF[2]);
        tbKey(b, &n, cx + 183, cy + 95, 159, 48, VK_F4, DIFF[3]);
        tbKey(b, &n, cx - 338, cy + 150, 330, 48, '1', L"TRYB KLASYCZNY");       /* klawisz 1 = klasyczny, 2 = szybki, jak w Windows */
        tbKey(b, &n, cx + 8, cy + 150, 330, 48, '2', L"TRYB SZYBKI");
        tbKey(b, &n, cx - 160, cy + 206, 320, 66, VK_RETURN, L"GRAJ");
        break;
    case ST_SELECT:                 /* na gorze, zeby nie zaslaniac kafelkow */
        tbKey(b, &n, W * 0.72f, 10, W * 0.26f, 52, VK_RETURN, halftime ? L"GRAJ DALEJ" : L"DALEJ");
        tbKey(b, &n, 14, 10, 130, 52, 'L', L"LOSOWO");
        if (halftime) tbKey(b, &n, 156, 10, 190, 52, 'M', L"PRZERWIJ MECZ");
        else tbKey(b, &n, 156, 10, 130, 52, VK_ESCAPE, L"WSTECZ");
        break;
    case ST_MAP:
        tbKey(b, &n, W * 0.72f, 10, W * 0.26f, 52, VK_RETURN, L"GRAJ");
        tbKey(b, &n, 14, 10, 130, 52, 'L', L"LOSOWO");
        tbKey(b, &n, 156, 10, 130, 52, VK_ESCAPE, L"WSTECZ");
        break;
    case ST_END:
        tbKey(b, &n, cx - 140, H - 72, 280, 60, VK_RETURN, L"MENU");
        break;
    case ST_PAUSE:
        tbKey(b, &n, cx - 150, cy + 30, 300, 64, VK_RETURN, L"WRÓĆ DO GRY");
        tbKey(b, &n, cx - 310, cy + 110, 200, 52, VK_F5, musicOn ? L"Muzyka: tak" : L"Muzyka: nie");
        tbKey(b, &n, cx - 100, cy + 110, 200, 52, VK_F6, tauntsOn ? L"Okrzyki: tak" : L"Okrzyki: nie");
        tbKey(b, &n, cx + 110, cy + 110, 200, 52, 'M', L"MENU GŁÓWNE");
        tbAdd(b, &n, cx - 190, cy + 180, 80, 52, 0, TB_SENS, -1, L"-");
        tbAdd(b, &n, cx + 110, cy + 180, 80, 52, 0, TB_SENS, 1, L"+");
        break;
    case ST_PLAY:
        tbKey(b, &n, W - 76, 10, 64, 52, VK_ESCAPE, L"II");
        tbAdd(b, &n, W - 180, 10, 94, 52, 0, TB_TAB, 0, L"TABELA");
        if (pdead || tabOn) break;       /* tabela zaslania ekran: bez przyciskow walki */
        if (buyMenu) {
            float x, y, w, h;
            buyRect(&x, &y, &w, &h);
            tbKey(b, &n, x + 10, y + h - 44, 200, 40, 'B', L"ZAMKNIJ");
            tbKey(b, &n, x + w - 430, y + h - 44, 200, 40, VK_F3, L"AUTOZAKUP");
            tbKey(b, &n, x + w - 220, y + h - 44, 200, 40, VK_F4, L"POWTÓRKA");
            break;                       /* przy otwartym sklepie nie ma przyciskow walki */
        } else if (buyTimeLeft() >= 0 && inBuyZone()) tbKey(b, &n, 16, 244, 150, 60, 'B', L"SKLEP");
        tbCircle(b, &n, W - 175, H - 235, 78, TB_FIRE, L"OGIEŃ");
        tbCircle(b, &n, 90, 365, 52, TB_FIRE, L"OGIEŃ");
        if (itemOut && hands[PLAYER].held >= 0) tbCircle(b, &n, W - 70, H - 350, 50, TB_AIM, L"LEKKO");
        else if (weapon == W_KNIFE) tbCircle(b, &n, W - 70, H - 350, 50, TB_AIM, L"MOCNO");
        else if (isNade(weapon)) tbCircle(b, &n, W - 70, H - 350, 50, TB_AIM, L"LEKKO");
        else if (weapon != W_BOMB && WEAP[weapon].zoom) tbCircle(b, &n, W - 70, H - 350, 50, TB_AIM, L"LUNETA");
        tbCircle(b, &n, W - 68, H - 150, 54, TB_JUMP, L"SKOK");
        tbCircle(b, &n, W - 205, H - 78, 50, TB_CROUCH, L"KUCNIJ");
        if (isGun(weapon) && !itemOut) tbCircle(b, &n, W - 330, H - 150, 46, TB_RELOAD, L"PRZEŁ.");
        if (canPlant()) tbCircle(b, &n, W - 330, H - 300, 66, TB_USE, L"PODŁÓŻ");
        else if (nearDefuse()) tbCircle(b, &n, W - 330, H - 300, 66, TB_USE, L"ROZBRÓJ");
        {                                           /* E: podnies albo okrzyk; G: odloz, upusc albo obejrzyj */
            wchar_t t[24];
            if (itemNear() >= 0 || gunNear() >= 0) tbCircle(b, &n, W - 175, H - 385, 46, TB_ACT, L"PODNIEŚ");
            else if (tauntsOn) {
                if (ownT <= 0 && ownCd > 0) swprintf(t, 24, L"za %d s", (int)ceilf(ownCd));
                else swprintf(t, 24, L"KRZYK");
                tbCircle(b, &n, W - 175, H - 385, 46, TB_ACT, t);
            }
        }
        if (itemOut && hands[PLAYER].held >= 0) tbCircle(b, &n, W - 440, H - 210, 46, TB_DROP, L"ODŁÓŻ");
        else if (weapon != W_BOMB) tbCircle(b, &n, W - 440, H - 210, 46, TB_LOOK, L"OGLĄDAJ");
        else if (phase != PH_FREEZE) tbCircle(b, &n, W - 440, H - 210, 46, TB_DROP, L"UPUŚĆ");
        if (!itemOut && ((isGun(weapon) && (weapon == priW || weapon == secW)) || isNade(weapon)))
            tbCircle(b, &n, W - 545, H - 210, 46, TB_DROP, L"WYRZUĆ");   /* G: bron albo granat do przodu */
        {                                           /* pasek broni na dole */
            int have[6], k = 0;
            have[0] = priW >= 0;
            have[1] = secW >= 0;
            have[2] = 1;
            have[3] = nade[0] + nade[1] + nade[2] > 0;
            have[4] = owns(W_BOMB);
            have[5] = hands[PLAYER].held >= 0;          /* przedmiot z kieszeni, jak klawisz 6 */
            for (i = 0; i < 6; i++) k += have[i];
            {
                float bw = 132, x = cx - k * (bw + 6) / 2 - 40;
                for (i = 0; i < 6; i++) {
                    wchar_t t[48];
                    if (!have[i]) continue;
                    if (i == 0) swprintf(t, 48, L"%ls", WEAP[priW].name);
                    else if (i == 1) swprintf(t, 48, L"%ls", WEAP[secW].name);
                    else if (i == 2) swprintf(t, 48, L"Nóż");
                    else if (i == 3) swprintf(t, 48, L"Granaty %d", nade[0] + nade[1] + nade[2]);
                    else if (i == 4) swprintf(t, 48, L"Bomba");
                    else swprintf(t, 48, L"Przedmiot");
                    tbAdd(b, &n, x, H - 66, bw, 56, 0, TB_SLOT, i, t);
                    x += bw + 6;
                }
            }
        }
        break;
    }
    return n;
}

static int tbInside(const TouchBtn *t, float x, float y)
{
    if (t->round) {
        float dx = x - (t->x + t->w / 2), dy = y - (t->y + t->h / 2), r = t->w / 2 * 1.08f;
        return dx * dx + dy * dy <= r * r;
    }
    return x >= t->x && x < t->x + t->w && y >= t->y && y < t->y + t->h;
}

static void touchReset(void)
{
    memset(fingers, 0, sizeof(fingers));
    joyF = joyR = 0;
    crouchOn = crouchAir = tabOn = fireFresh = aimFresh = jumpFresh = useFresh = 0;
    volHeld[0] = volHeld[1] = volFresh[0] = volFresh[1] = 0;     /* volOwned zostaje: puszczenie tez trzeba zjesc */
}

static Finger *fingerById(int id)
{
    int i;
    for (i = 0; i < MAX_FINGERS; i++) if (fingers[i].down && fingers[i].id == id) return &fingers[i];
    return NULL;
}

/* dotkniecie wiersza w menu zakupow = odpowiednia cyfra */
static int buyTap(float px, float py)
{
    float x, y, w, h;
    int i;
    buyRect(&x, &y, &w, &h);
    if (px < x || px >= x + w || py < y || py >= y + h) return 0;
    for (i = 0; i < (buyMenu == BM_MAIN ? 6 : BUY_SLOTS); i++) {
        float top = buyMenu == BM_MAIN ? y + 54 + i * 38.0f : y + 74 + i * 50.0f, tall = buyMenu == BM_MAIN ? 38.0f : 50.0f;
        if (py >= top && py < top + tall) { pressed['1' + i] = 1; break; }
    }
    return 1;
}

static void touchDown(int id, float x, float y)
{
    TouchBtn b[MAX_TBTN];
    int n = touchLayout(b), i;
    Finger *f = NULL;
    for (i = 0; i < MAX_FINGERS; i++) if (!fingers[i].down) { f = &fingers[i]; break; }
    if (!f) return;
    memset(f, 0, sizeof(*f));
    f->down = 1; f->id = id; f->state = state;
    f->x0 = f->x = x; f->y0 = f->y = y;
    for (i = n - 1; i >= 0; i--) {
        if (!tbInside(&b[i], x, y)) continue;
        f->role = TR_BUTTON; f->kind = b[i].kind; f->arg = b[i].arg;
        switch (b[i].kind) {
        case TB_KEY: pressed[b[i].arg] = 1; break;
        case TB_FIRE: mousePressed = 1; fireFresh = 1; break;
        case TB_AIM: mousePressedR = 1; aimFresh = 1; break;
        case TB_JUMP: jumpFresh = 1; break;
        case TB_CROUCH: crouchOn = !crouchOn; crouchAir = crouchOn && !onGround; break;
        case TB_RELOAD: pressed['R'] = 1; break;
        case TB_USE:
            useFresh = 1;
            if (canPlant() && weapon != W_BOMB) pressed['5'] = 1;
            buyMenu = BM_CLOSED;
            break;
        case TB_DROP: pressed['G'] = 1; break;
        case TB_LOOK: pressed['H'] = 1; break;
        case TB_ACT: pressed['E'] = 1; break;
        case TB_SLOT: buyMenu = BM_CLOSED; pressed['1' + b[i].arg] = 1; break;
        case TB_TAB: tabOn = !tabOn; break;
        case TB_SENS: touchSens += b[i].arg; touchSens = touchSens < 1 ? 1 : touchSens > 10 ? 10 : touchSens; break;
        }
        return;
    }
    if (state != ST_PLAY) {                  /* wybor kafelka w menu: jak klikniecie */
        mouseX = (int)x; mouseY = (int)y; mousePressed = 1;
        return;
    }
    if (buyMenu && buyTap(x, y)) { f->role = TR_BUTTON; f->kind = -1; return; }
    if (pdead) mousePressed = 1;             /* nastepny obserwowany */
    if (!pdead && x < winW * 0.40f && y > 200) {
        for (i = 0; i < MAX_FINGERS; i++) if (&fingers[i] != f && fingers[i].down && fingers[i].role == TR_JOY) break;
        if (i == MAX_FINGERS) { f->role = TR_JOY; return; }
    }
    f->role = TR_LOOK;
}

static void touchMove(int id, float x, float y)
{
    Finger *f = fingerById(id);
    if (!f) return;
    /* celowanie: osobny palec albo przeciaganie po przycisku ognia / lunety */
    if (state == ST_PLAY && f->state == ST_PLAY &&
        (f->role == TR_LOOK || (f->role == TR_BUTTON && (f->kind == TB_FIRE || f->kind == TB_AIM || f->kind == TB_JUMP)))) {
        float k = 0.0011f * touchSens / sens;          /* radiany na piksel, przeliczone na "ruch myszy" */
        float dx = (x - f->x) * k + lookRest[0], dy = (y - f->y) * k * 0.85f + lookRest[1];
        mouseDX += (int)dx; mouseDY += (int)dy;
        lookRest[0] = dx - (int)dx; lookRest[1] = dy - (int)dy;
    }
    f->x = x; f->y = y;
}

static void touchUp(int id)
{
    Finger *f = fingerById(id);
    if (f) f->down = 0;
}

/* raz na klatke, po zebraniu zdarzen: stan trzymanych "klawiszy" */
static void touchFrame(void)
{
    int i, fire = fireFresh, aim = aimFresh, jump = jumpFresh, use = useFresh;
    static int lastState = -1, wasAir;
    if (state != lastState) {
        if (lastState == ST_PLAY || state != ST_PLAY) { crouchOn = tabOn = 0; }
        lastState = state;
    }
    joyF = joyR = 0;
    keys[VK_SHIFT] = 0;
    for (i = 0; i < MAX_FINGERS; i++) {
        Finger *f = &fingers[i];
        if (!f->down || f->state != state) continue;
        if (f->role == TR_BUTTON) {
            fire |= f->kind == TB_FIRE;
            aim |= f->kind == TB_AIM;
            jump |= f->kind == TB_JUMP;
            use |= f->kind == TB_USE;
        } else if (f->role == TR_JOY && state == ST_PLAY) {
            float dx = (f->x - f->x0) / JOY_RADIUS, dy = (f->y - f->y0) / JOY_RADIUS, l = sqrtf(dx * dx + dy * dy);
            if (l > 0.18f) {
                joyR = dx / l;
                joyF = -dy / l;
                keys[VK_SHIFT] = l < JOY_WALK;
            }
        }
    }
    if (state != ST_PLAY) { fire = aim = jump = use = 0; volHeld[0] = volHeld[1] = 0; }
    else { fire |= volHeld[0] | volFresh[0]; aim |= volHeld[1] | volFresh[1]; }
    volFresh[0] = volFresh[1] = 0;
    mouseDown = fire;
    mouseDownR = aim;
    keys[VK_SPACE] = jump;
    keys['E'] = use;
    /* kucniecie wcisniete w locie (crouch jump) samo puszcza po wyladowaniu */
    if (crouchOn && crouchAir && onGround && wasAir) crouchOn = crouchAir = 0;
    wasAir = !onGround;
    keys['C'] = crouchOn;
    keys[VK_TAB] = tabOn && state == ST_PLAY;
    fireFresh = aimFresh = jumpFresh = useFresh = 0;
}

static void disc(float cx, float cy, float r, float cr, float cg, float cb, float a)
{
    int i;
    glColor4f(cr, cg, cb, a);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (i = 0; i <= 28; i++) glVertex2f(cx + cosf(i * 2 * PI / 28) * r, cy + sinf(i * 2 * PI / 28) * r);
    glEnd();
}
static void ring(float cx, float cy, float r, float a)
{
    int i;
    glColor4f(1, 1, 1, a);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    for (i = 0; i < 36; i++) glVertex2f(cx + cosf(i * 2 * PI / 36) * r, cy + sinf(i * 2 * PI / 36) * r);
    glEnd();
    glLineWidth(1);
}

static void drawTouch(void)
{
    TouchBtn b[MAX_TBTN];
    int n = touchLayout(b), i, k;
    setOrtho();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (i = 0; i < n; i++) {
        const TouchBtn *t = &b[i];
        float cx = t->x + t->w / 2, cy = t->y + t->h / 2;
        int on = 0;
        for (k = 0; k < MAX_FINGERS; k++) on |= fingers[k].down && fingers[k].role == TR_BUTTON && fingers[k].kind == t->kind && fingers[k].arg == t->arg;
        if (t->kind == TB_CROUCH) on = crouchOn;
        if (t->kind == TB_TAB) on = tabOn;
        if (t->kind == TB_SLOT)
            on = t->arg == 5 ? itemOut : !itemOut &&
                 ((t->arg == 0 && weapon == priW) || (t->arg == 1 && weapon == secW) || (t->arg == 2 && weapon == W_KNIFE) ||
                  (t->arg == 3 && isNade(weapon)) || (t->arg == 4 && weapon == W_BOMB));
        if (t->kind == TB_KEY && state == ST_MENU && t->arg >= VK_F1 && t->arg <= VK_F4) on = difficulty == t->arg - VK_F1;
        if (t->kind == TB_KEY && state == ST_MENU && (t->arg == '1' || t->arg == '2')) on = classicMode == (t->arg == '1');
        if (t->round) {
            disc(cx, cy, t->w / 2, on ? 1.0f : 0.05f, on ? 0.65f : 0.07f, on ? 0.15f : 0.10f, on ? 0.55f : 0.34f);
            ring(cx, cy, t->w / 2, 0.55f);
        } else {
            rect(t->x, t->y, t->w, t->h, on ? 0.85f : 0.08f, on ? 0.50f : 0.12f, on ? 0.08f : 0.18f, state == ST_PLAY ? (on ? 0.75f : 0.50f) : 0.92f);
            rect(t->x, t->y, t->w, 2, 1, 1, 1, 0.35f);
        }
        if (t->kind == TB_SLOT && !itemOut && weapon != W_KNIFE && ((t->arg == 0 && weapon == priW) || (t->arg == 1 && weapon == secW))) {
            wchar_t a[24];
            swprintf(a, 24, L"%d / %d", mag[weapon], res[weapon]);
            text(2, cx, cy - 6, 1, 1, 1, 1, t->label);
            text(2, cx, cy + 18, 1, 1.0f, 0.9f, 0.55f, a);
        } else text(t->round && t->w < 110 ? 2 : 0, cx, cy + (t->round && t->w < 110 ? 6 : 8), 1, 1, 1, 1, t->label);
    }
    if (state == ST_PAUSE) {
        wchar_t t[48];
        swprintf(t, 48, L"Czułość celowania: %d", touchSens);
        text(0, winW / 2.0f, winH / 2.0f + 214, 1, 0.7f, 0.9f, 1, t);
    }
    if (state == ST_PLAY && !pdead) {
        int shown = 0;
        for (k = 0; k < MAX_FINGERS; k++)
            if (fingers[k].down && fingers[k].role == TR_JOY) {
                float dx = fingers[k].x - fingers[k].x0, dy = fingers[k].y - fingers[k].y0, l = sqrtf(dx * dx + dy * dy);
                if (l > JOY_RADIUS) { dx *= JOY_RADIUS / l; dy *= JOY_RADIUS / l; }
                disc(fingers[k].x0, fingers[k].y0, JOY_RADIUS, 0.05f, 0.07f, 0.10f, 0.28f);
                ring(fingers[k].x0, fingers[k].y0, JOY_RADIUS, 0.45f);
                ring(fingers[k].x0, fingers[k].y0, JOY_RADIUS * JOY_WALK, 0.22f);
                disc(fingers[k].x0 + dx, fingers[k].y0 + dy, 36, 1, 1, 1, 0.45f);
                if (keys[VK_SHIFT]) text(2, fingers[k].x0, fingers[k].y0 - JOY_RADIUS - 12, 1, 0.7f, 1.0f, 0.8f, L"cichy chód");
                shown = 1;
            }
        if (!shown) {
            ring(185, winH - 165.0f, JOY_RADIUS, 0.22f);
            disc(185, winH - 165.0f, 36, 1, 1, 1, 0.16f);
        }
    }
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}
