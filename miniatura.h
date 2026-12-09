/* miniatura wybranej postaci: gest zawodu i cztery stany zdrowia.
   Postac patrzy w strone -z, jej prawa reka ma x > 0. Widac mniej wiecej y od 1,25 do 2,05. */

#define MINI_LEVELS 4

static const wchar_t *const MINI_STATE[MINI_LEVELS] = { L"", L"lekko ranny", L"ranny", L"ciężko ranny" };

/* 0 zdrowy (76-100), 1 lekko ranny (51-75), 2 ranny (26-50), 3 ciezko ranny (1-25) */
static int hurtLevel(float hp) { return hp > 75 ? 0 : hp > 50 ? 1 : hp > 25 ? 2 : 3; }

static float cyc(float t, float period) { return t / period - floorf(t / period); }
static float smooth01(float x) { x = clampf(x, 0, 1); return x * x * (3 - 2 * x); }
/* 0..1: wzrost w [a,b], trzymanie, spadek w [c,d] */
static float pulse(float p, float a, float b, float c, float d) { return smooth01((p - a) / (b - a)) * (1 - smooth01((p - c) / (d - c))); }
static V3 lerp3(V3 a, V3 b, float k) { return add(a, mul(sub(b, a), k)); }

static void rodc(V3 a, V3 b, float r, RGB8 c) { tube(a, b, r, r, c, 8); }
static void dot(V3 p, float r, RGB8 c) { ellipsoid(p.x, p.y, p.z, r, r, r, c); }
static void boxAt(V3 p, float w, float h, float d, RGB8 c) { sbox(p.x, p.y, p.z, w, h, d, c); }
/* prostopadloscian obrocony wokol osi patrzenia */
static void boxRot(V3 p, float deg, float w, float h, float d, RGB8 c)
{
    glPushMatrix();
    glTranslatef(p.x, p.y, p.z);
    glRotatef(deg, 0, 0, 1);
    sbox(0, 0, 0, w, h, d, c);
    glPopMatrix();
}

/* ramie z lokciem; dlon zawsze na koncu */
static void arm(int id, int side, V3 hand)
{
    const CharDef *c = &CHARS[id];
    RGB8 skin = c->extra == 2 ? rgb(244, 242, 238) : c->torso == T_SPACE ? rgb(150, 155, 165) : c->torso == T_QUEEN ? rgb(244, 242, 238) : c->skin;
    int shortSleeve = c->torso == T_KEBAB || c->torso == T_TEE || c->torso == T_PAULDRON || c->torso == T_SHIRT || c->torso == T_SNIPER || c->torso == T_DIY || c->torso == T_TESTER;
    V3 sh = v3(side * 0.275f, 1.37f, 0), el;
    el = v3((sh.x + hand.x) * 0.5f + side * 0.09f, (hand.y < sh.y ? hand.y : sh.y) - 0.11f, (sh.z + hand.z) * 0.5f + 0.03f);
    tube(sh, el, 0.068f, 0.054f, c->top, 8);
    tube(el, hand, 0.054f, 0.038f, shortSleeve ? skin : c->top, 8);
    woundsOnLimb(c, side > 0 ? WP_UPARM_R : WP_UPARM_L, sh, el, 0.068f, 0.054f);
    woundsOnLimb(c, side > 0 ? WP_FORE_R : WP_FORE_L, el, hand, 0.054f, 0.038f);
    ellipsoid(hand.x, hand.y, hand.z, 0.044f, 0.044f, 0.046f, skin);
}

/* ------------------------------------------------ gesty zawodow */
typedef struct { float nod, tilt, turn, bob, shake; } Pose;

static void gesture(int id, float t, Pose *po)
{
    V3 R = v3(0.30f, 1.05f, -0.10f), L = v3(-0.30f, 1.05f, -0.10f);
    int i;
    RGB8 gold = rgb(228, 188, 55), steel = rgb(170, 178, 190), wood = rgb(140, 96, 54), white = rgb(244, 242, 236),
         black = rgb(28, 28, 32), red = rgb(200, 36, 40), blue = rgb(50, 120, 215), fire = rgb(255, 170, 40), grey = rgb(185, 185, 190);
    switch (id) {
    case 0: {                                   /* Papiez: znak krzyza */
        float p = cyc(t, 3.4f);
        R = v3(0.25f, 1.55f, -0.30f);
        if (p < 0.40f) R.y = 1.76f - 0.40f * smooth01((p - 0.08f) / 0.25f);
        else if (p < 0.52f) R = lerp3(v3(0.25f, 1.36f, -0.30f), v3(0.40f, 1.57f, -0.30f), smooth01((p - 0.40f) / 0.12f));
        else if (p < 0.80f) R.x = 0.40f - 0.28f * smooth01((p - 0.55f) / 0.22f);
        else R = lerp3(v3(0.12f, 1.55f, -0.30f), v3(0.25f, 1.76f, -0.30f), smooth01((p - 0.80f) / 0.20f));
        rodc(add(R, v3(-0.008f, 0.02f, 0)), add(R, v3(-0.012f, 0.105f, 0)), 0.012f, CHARS[id].skin);
        rodc(add(R, v3(0.016f, 0.02f, 0)), add(R, v3(0.016f, 0.100f, 0)), 0.012f, CHARS[id].skin);
        L = v3(-0.37f, 1.42f, -0.18f);
        rodc(v3(-0.37f, 1.10f, -0.18f), v3(-0.37f, 1.92f, -0.18f), 0.012f, gold);
        boxAt(v3(-0.37f, 1.88f, -0.18f), 0.11f, 0.022f, 0.02f, gold);
        break; }
    case 1: {                                   /* Biskup: kadzielnica */
        float a = sinf(t * 2.6f) * 0.75f;
        V3 c;
        R = v3(0.20f + a * 0.04f, 1.62f, -0.32f);
        c = add(R, v3(sinf(a) * 0.30f, -cosf(a) * 0.30f, -0.02f));
        rodc(R, add(c, v3(-0.025f, 0.03f, 0)), 0.004f, gold);
        rodc(R, add(c, v3(0.025f, 0.03f, 0)), 0.004f, gold);
        dot(c, 0.052f, gold);
        boxAt(add(c, v3(0, 0.048f, 0)), 0.05f, 0.025f, 0.05f, gold);
        for (i = 0; i < 6; i++) {
            float p = cyc(t * 0.8f + i / 6.0f, 1.0f);
            dot(add(c, v3(sinf(i * 2.1f + t) * 0.04f - a * p * 0.1f, 0.06f + p * 0.32f, 0)), 0.014f + p * 0.020f, rgb(200, 200, 206));
        }
        break; }
    case 2: {                                   /* Krol: unosi berlo */
        float up = pulse(cyc(t, 4.0f), 0.10f, 0.30f, 0.70f, 0.90f), g;
        V3 top;
        R = v3(0.30f, 1.36f + 0.20f * up, -0.28f);
        top = add(R, v3(0.03f, 0.30f, 0));
        rodc(add(R, v3(-0.01f, -0.12f, 0)), top, 0.014f, gold);
        dot(top, 0.045f, gold);
        dot(add(top, v3(0, 0.055f, 0)), 0.018f, red);
        g = up * (0.5f + 0.5f * sinf(t * 9));
        boxRot(add(top, v3(-0.02f, 0.02f, -0.05f)), 45, 0.10f * g, 0.012f * g, 0.004f, white);
        boxRot(add(top, v3(-0.02f, 0.02f, -0.05f)), -45, 0.10f * g, 0.012f * g, 0.004f, white);
        po->nod = -8 * up;
        break; }
    case 3: {                                   /* Krolowa: krolewskie pozdrowienie */
        float a = sinf(t * 5.0f) * 0.45f;
        R = v3(0.34f + a * 0.05f, 1.62f, -0.22f);
        for (i = 0; i < 4; i++)
            rodc(add(R, v3((i - 1.5f) * 0.017f, 0.02f, 0)), add(R, v3((i - 1.5f) * 0.022f + sinf(a) * 0.08f, 0.10f, 0)), 0.009f, white);
        po->tilt = 5 + 2 * sinf(t * 1.3f);
        break; }
    case 4: {                                   /* Policjant: lizak */
        float a = sinf(t * 3.2f) * 38;
        R = v3(0.34f, 1.45f, -0.26f);
        glPushMatrix();
        glTranslatef(R.x, R.y, R.z);
        glRotatef(a, 0, 0, 1);
        rodc(v3(0, -0.06f, 0), v3(0, 0.24f, 0), 0.012f, white);
        tube(v3(0, 0.31f, 0.006f), v3(0, 0.31f, -0.012f), 0.085f, 0.085f, red, 20);
        tube(v3(0, 0.31f, -0.012f), v3(0, 0.31f, -0.016f), 0.055f, 0.055f, white, 20);
        glPopMatrix();
        po->turn = sinf(t * 1.1f) * 14;
        break; }
    case 5: {                                   /* Strazak: prad wody z pradownicy */
        float sw = sinf(t * 1.4f) * 0.06f;
        V3 n = v3(-0.06f + sw, 1.42f, -0.46f);
        R = v3(0.17f, 1.34f, -0.24f); L = v3(0.0f, 1.38f, -0.36f);
        rodc(v3(0.36f, 1.20f, -0.05f), R, 0.032f, rgb(170, 150, 90));
        rodc(R, L, 0.030f, rgb(170, 150, 90));
        tube(L, n, 0.036f, 0.022f, steel, 10);
        for (i = 0; i < 22; i++) {
            float p = cyc(t * 1.7f + i / 22.0f, 1.0f);
            dot(add(n, v3(-p * 0.52f + sw * p, p * 0.28f - p * p * 0.30f, sinf(i * 7.0f) * 0.03f * p)), 0.010f + 0.012f * p, rgb(120, 190, 250));
        }
        break; }
    case 6: {                                   /* Zolnierz: salutuje */
        float up = pulse(cyc(t, 3.6f), 0.10f, 0.20f, 0.68f, 0.78f);
        R = lerp3(v3(0.33f, 1.18f, -0.14f), v3(0.15f, 1.76f, -0.17f), up);
        boxRot(add(R, v3(-0.035f * up, 0.012f * up, -0.005f)), 22, 0.09f, 0.022f, 0.045f, CHARS[id].skin);
        po->nod = -5 * up;
        break; }
    case 7: {                                   /* Zul: chwiejnie pociaga z butelki i dziekuje sufitowi */
        float p = cyc(t, 4.0f), up = pulse(p, 0.15f, 0.30f, 0.55f, 0.70f), sw = sinf(t * 1.7f);
        V3 b = lerp3(v3(0.24f, 1.24f, -0.28f), v3(0.04f, 1.50f, -0.26f), up);
        R = add(b, v3(0.02f, -0.07f, 0.02f));
        tube(add(b, v3(0, -0.07f, 0)), add(b, v3(0, 0.04f, 0)), 0.032f, 0.032f, rgb(60, 100, 50), 10);
        tube(add(b, v3(0, 0.04f, 0)), add(b, v3(0, 0.10f, 0)), 0.014f, 0.014f, rgb(60, 100, 50), 8);
        boxAt(add(b, v3(0, -0.03f, -0.033f)), 0.045f, 0.06f, 0.004f, rgb(230, 220, 170));
        L = v3(-0.26f, 1.12f, -0.12f);
        po->tilt = 7 * sw; po->turn = 6 * sinf(t * 1.1f); po->nod = -9 * up; po->bob = 0.01f * fabsf(sw);
        break; }
    case 8: {                                   /* Kamil: wali w klawiature, potem piescia w laptopa (czerwony blad na ekranie) */
        float p = cyc(t, 3.0f), slam = p >= 0.72f ? sinf(clampf((p - 0.72f) / 0.20f, 0, 1) * PI) : 0;
        int err = p >= 0.55f;
        R = v3(0.09f + sinf(t * 11.0f) * 0.04f, 1.325f + fabsf(sinf(t * 19)) * 0.035f + 0.22f * slam, -0.31f);
        L = v3(-0.09f + sinf(t * 9.3f) * 0.04f, 1.325f + fabsf(cosf(t * 17)) * 0.035f, -0.31f);
        boxAt(v3(0, 1.285f - (p >= 0.88f && p < 0.92f ? 0.01f : 0), -0.34f), 0.30f, 0.016f, 0.14f, grey);
        boxAt(v3(0, 1.39f, -0.43f), 0.30f, 0.19f, 0.012f, rgb(120, 124, 134));
        dot(v3(0, 1.40f, -0.44f), 0.02f, err ? rgb(255, 60, 50) : rgb(120, 255, 160));
        if (err) for (i = 0; i < 4; i++) boxAt(v3(-0.08f + i * 0.05f, 1.45f - i * 0.025f, -0.44f), 0.04f, 0.008f, 0.004f, rgb(255, 80, 70));
        po->nod = 9 + (p >= 0.84f && p < 0.95f ? 6 : 0); po->tilt = slam * 5 + (err ? sinf(t * 23) * 2 : 0);
        break; }
    case 9: {                                   /* Pilot: samolocik */
        float a = t * 2.1f;
        V3 p = v3(sinf(a) * 0.30f, 1.47f + sinf(a * 2) * 0.07f, -0.34f - cosf(a) * 0.06f);
        float bank = cosf(a) * 25;
        R = add(p, v3(0, -0.065f, 0.02f));
        glPushMatrix();
        glTranslatef(p.x, p.y, p.z);
        glRotatef(cosf(a) > 0 ? -12 : 12, 0, 0, 1);
        glRotatef(cosf(a) > 0 ? 65 : -65, 0, 1, 0);
        glRotatef(bank, 0, 0, 1);
        tube(v3(0, 0, 0.11f), v3(0, 0, -0.10f), 0.014f, 0.028f, white, 10);
        sbox(0, 0, -0.01f, 0.24f, 0.012f, 0.05f, blue);
        sbox(0, 0, 0.09f, 0.09f, 0.010f, 0.03f, blue);
        sbox(0, 0.032f, 0.095f, 0.008f, 0.055f, 0.032f, red);
        glPopMatrix();
        po->turn = sinf(a) * 16;
        break; }
    case 10: {                                  /* Lekarka: strzykawka */
        float p = cyc(t, 2.2f), push = pulse(p, 0.30f, 0.60f, 0.80f, 0.95f);
        R = v3(0.25f, 1.46f, -0.32f);
        boxAt(add(R, v3(0, -0.07f - 0.03f * (1 - push), 0)), 0.045f, 0.012f, 0.02f, grey);
        rodc(add(R, v3(0, -0.07f, 0)), add(R, v3(0, 0.02f, 0)), 0.008f, grey);
        rodc(add(R, v3(0, 0.02f, 0)), add(R, v3(0, 0.17f, 0)), 0.024f, rgb(190, 225, 245));
        rodc(add(R, v3(0, 0.17f, 0)), add(R, v3(0, 0.25f, 0)), 0.003f, steel);
        if (p > 0.4f && p < 0.85f) {
            float q = (p - 0.4f) / 0.45f;
            dot(add(R, v3(-q * 0.05f, 0.25f + q * 0.10f - q * q * 0.12f, 0)), 0.013f, rgb(90, 200, 255));
        }
        po->turn = -8; po->nod = 4;
        break; }
    case 11: {                                  /* Pielegniarka: strzepuje termometr i czyta */
        float p = cyc(t, 3.8f), read = pulse(p, 0.45f, 0.58f, 0.90f, 0.99f);
        float sh = p < 0.4f ? fabsf(sinf(t * 11)) : 0;
        R = lerp3(v3(0.30f, 1.38f + sh * 0.16f, -0.28f), v3(0.14f, 1.62f, -0.34f), read);
        glPushMatrix();
        glTranslatef(R.x, R.y, R.z);
        glRotatef(80 * read + (1 - read) * (sh * 50 - 10), 0, 0, 1);
        rodc(v3(0, -0.02f, 0), v3(0, 0.17f, 0), 0.012f, white);
        rodc(v3(0, 0.02f, -0.013f), v3(0, 0.11f, -0.013f), 0.004f, red);
        dot(v3(0, 0.175f, 0), 0.018f, red);
        glPopMatrix();
        po->nod = 6 * read;
        break; }
    case 12: {                                  /* Ratownik: uciski klatki */
        float push = 0.5f + 0.5f * sinf(t * 2 * PI * 1.8f);
        float y = 1.49f - 0.11f * push;
        R = v3(0.03f, y, -0.36f); L = v3(-0.03f, y - 0.035f, -0.36f);
        ellipsoid(0, 1.315f, -0.36f, 0.19f, 0.075f - 0.018f * push, 0.10f, rgb(232, 178, 148));     /* fantom */
        dot(v3(0.23f, 1.34f, -0.36f), 0.055f, rgb(232, 178, 148));
        po->bob = -0.035f * push;
        po->nod = 8;
        break; }
    case 13: {                                  /* Kucharz: podrzuca nalesnik */
        float p = cyc(t, 1.5f), fly = p > 0.18f && p < 0.82f ? sinf((p - 0.18f) / 0.64f * PI) : 0;
        float kick = pulse(p, 0.05f, 0.18f, 0.20f, 0.35f);
        R = v3(0.30f, 1.33f + 0.07f * kick, -0.26f);
        rodc(R, v3(0.12f, R.y + 0.03f, -0.33f), 0.014f, black);
        tube(v3(0.02f, R.y + 0.02f, -0.36f), v3(0.02f, R.y + 0.055f, -0.36f), 0.115f, 0.135f, black, 20);
        glPushMatrix();
        glTranslatef(0.02f, R.y + 0.07f + 0.36f * fly, -0.36f);
        glRotatef(p > 0.18f && p < 0.82f ? (p - 0.18f) / 0.64f * 360 : 0, 1, 0, 0);
        ellipsoid(0, 0, 0, 0.10f, 0.012f, 0.10f, rgb(235, 190, 90));
        ellipsoid(0.02f, 0.012f, 0.01f, 0.045f, 0.006f, 0.045f, rgb(180, 110, 40));
        glPopMatrix();
        po->nod = -12 * fly;
        break; }
    case 14: case 24: {                         /* Gornik: kilof; Lesnik: siekiera */
        float p = cyc(t, 1.25f), hit = p < 0.6f ? 1 - smooth01(p / 0.6f) : smooth01((p - 0.6f) / 0.15f);
        float a = -35 + 105 * hit;             /* kat trzonka: w gorze -> uderzenie w lewo */
        R = v3(0.23f, 1.40f, -0.30f); L = v3(0.17f, 1.33f, -0.32f);
        glPushMatrix();
        glTranslatef(0.20f, 1.37f, -0.33f);
        glRotatef(a, 0, 0, 1);
        rodc(v3(0, -0.07f, 0), v3(0, 0.34f, 0), 0.016f, wood);
        if (id == 14) {
            tube(v3(0, 0.34f, 0), v3(-0.14f, 0.30f, 0), 0.026f, 0.004f, steel, 8);
            tube(v3(0, 0.34f, 0), v3(0.12f, 0.30f, 0), 0.026f, 0.004f, steel, 8);
        } else {
            boxAt(v3(-0.055f, 0.31f, 0), 0.11f, 0.085f, 0.028f, steel);
            boxAt(v3(-0.115f, 0.31f, 0), 0.018f, 0.12f, 0.016f, white);
        }
        glPopMatrix();
        if (id == 14) { ellipsoid(-0.20f, 1.30f, -0.34f, 0.10f, 0.075f, 0.07f, rgb(110, 108, 104)); dot(v3(-0.18f, 1.35f, -0.40f), 0.018f, gold); }
        else { rodc(v3(-0.40f, 1.28f, -0.34f), v3(-0.08f, 1.28f, -0.34f), 0.065f, wood); rodc(v3(-0.08f, 1.28f, -0.34f), v3(-0.075f, 1.28f, -0.34f), 0.052f, rgb(220, 180, 120)); }
        if (p > 0.73f && p < 0.98f)
            for (i = 0; i < 7; i++) {
                float q = (p - 0.73f) / 0.25f;
                dot(v3(-0.17f + cosf(i * 0.9f) * 0.17f * q, 1.37f + sinf(i * 0.9f) * 0.17f * q, -0.40f), 0.012f,
                    id == 14 ? rgb(150, 145, 140) : rgb(225, 185, 120));
            }
        po->nod = 7 * (p > 0.72f ? 1 - (p - 0.72f) / 0.28f : 0);
        break; }
    case 15: {                                  /* Budowlaniec: mlot pneumatyczny */
        float j = cyc(t, 3.0f) < 0.72f ? sinf(t * 71) : 0;
        float y = 1.40f + j * 0.018f;
        R = v3(0.17f, y, -0.30f); L = v3(-0.17f, y, -0.30f);
        rodc(v3(-0.22f, y, -0.30f), v3(0.22f, y, -0.30f), 0.020f, black);
        boxAt(v3(0, y - 0.08f, -0.30f), 0.11f, 0.16f, 0.09f, rgb(240, 180, 30));
        rodc(v3(0, y - 0.16f, -0.30f), v3(0, y - 0.34f, -0.30f), 0.022f, steel);
        for (i = 0; i < 8; i++) {
            float p = cyc(t * 1.9f + i / 8.0f, 1.0f);
            if (j != 0) dot(v3((i - 3.5f) * 0.06f * (0.4f + p), 1.22f + p * 0.12f, -0.34f), 0.016f + p * 0.02f, rgb(190, 170, 140));
        }
        po->shake = j * 0.007f;
        break; }
    case 16: {                                  /* Elektryk: probnik, iskra, zarowka */
        float p = cyc(t, 2.4f), touch = pulse(p, 0.25f, 0.38f, 0.65f, 0.75f);
        int on = p > 0.37f && p < 0.68f;
        V3 tip;
        L = v3(-0.22f, 1.37f, -0.30f);
        boxAt(v3(-0.20f, 1.47f, -0.32f), 0.12f, 0.12f, 0.06f, white);
        dot(v3(-0.20f, 1.585f, -0.32f), 0.055f, on ? rgb(255, 245, 140) : rgb(130, 140, 150));
        tip = lerp3(v3(0.08f, 1.58f, -0.36f), v3(-0.14f, 1.48f, -0.37f), touch);
        R = add(tip, v3(0.19f, -0.05f, 0.02f));
        rodc(R, add(R, v3(-0.09f, 0.025f, -0.01f)), 0.024f, red);
        rodc(add(R, v3(-0.09f, 0.025f, -0.01f)), tip, 0.007f, steel);
        if (on)
            for (i = 0; i < 5; i++)
                boxRot(add(tip, v3(cosf(i * 1.3f + t * 23) * 0.035f, sinf(i * 1.3f + t * 23) * 0.035f, -0.03f)), i * 40 + t * 500, 0.06f, 0.008f, 0.004f, i & 1 ? rgb(120, 200, 255) : rgb(255, 255, 255));
        po->shake = on ? sinf(t * 60) * 0.004f : 0;
        break; }
    case 17: {                                  /* Rolnik: przerzuca siano widlami */
        float p = cyc(t, 2.0f), lift = pulse(p, 0.15f, 0.45f, 0.65f, 0.95f);
        float a = 70 - 80 * lift;
        R = v3(0.30f, 1.33f, -0.28f); L = v3(0.12f, 1.36f + 0.08f * lift, -0.32f);
        glPushMatrix();
        glTranslatef(0.24f, 1.34f, -0.32f);
        glRotatef(a, 0, 0, 1);
        rodc(v3(0, -0.10f, 0), v3(0, 0.34f, 0), 0.014f, wood);
        boxAt(v3(0, 0.34f, 0), 0.13f, 0.016f, 0.016f, steel);
        for (i = -1; i <= 1; i++) rodc(v3(i * 0.055f, 0.34f, 0), v3(i * 0.058f, 0.45f, 0), 0.006f, steel);
        if (p < 0.50f)
            for (i = 0; i < 9; i++) rodc(v3(-0.07f + i * 0.014f, 0.40f + (i % 3) * 0.02f, -0.01f), v3(-0.02f + i * 0.014f, 0.46f - (i % 2) * 0.05f, -0.02f), 0.006f, rgb(226, 196, 90));
        glPopMatrix();
        if (p >= 0.50f)
            for (i = 0; i < 10; i++) {
                float q = (p - 0.50f) / 0.5f;
                V3 h = v3(0.12f - q * (0.25f + i * 0.025f), 1.72f + q * (0.25f - q * 0.55f) + (i % 3) * 0.03f, -0.34f);
                rodc(h, add(h, v3(0.05f, (i % 2) * 0.04f - 0.02f, 0)), 0.006f, rgb(226, 196, 90));
            }
        break; }
    case 18: {                                  /* Listonosz: rozdaje listy */
        float p = cyc(t, 1.3f), out = smooth01((p - 0.35f) / 0.35f);
        L = v3(-0.18f, 1.37f, -0.30f);
        for (i = 0; i < 4; i++) boxRot(v3(-0.15f + i * 0.006f, 1.42f + i * 0.006f, -0.32f - i * 0.006f), 8 + i * 3, 0.15f, 0.095f, 0.005f, i & 1 ? white : rgb(224, 214, 190));
        R = lerp3(v3(-0.04f, 1.44f, -0.36f), v3(0.28f, 1.52f, -0.40f), pulse(p, 0.10f, 0.45f, 0.60f, 0.98f));
        {
            V3 e = p < 0.45f ? add(R, v3(-0.05f, 0.02f, -0.02f)) : v3(0.20f + out * 0.30f, 1.55f + out * 0.22f, -0.42f);
            if (p < 0.85f) {
                boxRot(e, p < 0.45f ? 8 : 8 + out * 200, 0.15f, 0.095f, 0.006f, white);
                boxRot(add(e, v3(0, 0, -0.006f)), p < 0.45f ? 8 : 8 + out * 200, 0.025f, 0.025f, 0.003f, red);
            }
        }
        break; }
    case 19: {                                  /* Sedzia: mlotek */
        float p = cyc(t, 1.9f), up = p < 0.55f ? smooth01(p / 0.55f) : 1 - smooth01((p - 0.55f) / 0.12f);
        R = v3(0.31f, 1.42f + 0.05f * up, -0.30f);
        glPushMatrix();
        glTranslatef(R.x, R.y, R.z);
        glRotatef(95 - 75 * up, 0, 0, 1);
        rodc(v3(0, -0.03f, 0), v3(0, 0.20f, 0), 0.013f, wood);
        rodc(v3(-0.06f, 0.21f, 0), v3(0.06f, 0.21f, 0), 0.038f, rgb(110, 62, 30));
        glPopMatrix();
        boxAt(v3(0.08f, 1.335f, -0.32f), 0.16f, 0.045f, 0.10f, rgb(90, 50, 26));
        if (p > 0.66f && p < 0.85f)
            for (i = 0; i < 5; i++) boxRot(v3(0.08f + (i - 2) * 0.055f, 1.40f + (2 - abs(i - 2)) * 0.018f, -0.40f), (2 - i) * 32, 0.008f, 0.045f, 0.004f, white);
        po->nod = p > 0.66f ? 7 * (1 - (p - 0.66f) / 0.34f) : 0;
        break; }
    case 20: {                                  /* Zakonnica: rozaniec */
        R = v3(0.028f, 1.43f, -0.31f); L = v3(-0.028f, 1.43f, -0.31f);
        rodc(v3(0.012f, 1.43f, -0.31f), v3(0.006f, 1.53f, -0.32f), 0.018f, CHARS[id].skin);
        rodc(v3(-0.012f, 1.43f, -0.31f), v3(-0.006f, 1.53f, -0.32f), 0.018f, CHARS[id].skin);
        for (i = 0; i < 18; i++) {
            float a = (i + t * 1.4f) * 2 * PI / 18;
            dot(v3(sinf(a) * 0.075f, 1.35f + cosf(a) * 0.085f, -0.36f), 0.013f, wood);
        }
        boxAt(v3(0, 1.235f, -0.36f), 0.016f, 0.070f, 0.012f, gold);
        boxAt(v3(0, 1.250f, -0.36f), 0.046f, 0.015f, 0.012f, gold);
        po->nod = 10 + 3 * sinf(t * 0.9f);
        break; }
    case 21: {                                  /* Astronautka: satelita na orbicie */
        float a = t * 1.7f;
        V3 s = v3(sinf(a) * 0.40f, 1.70f + cosf(a) * 0.10f, -cosf(a) * 0.34f);
        R = v3(0.35f, 1.45f + sinf(t * 1.2f) * 0.04f, -0.28f);
        boxAt(s, 0.05f, 0.05f, 0.05f, gold);
        boxAt(add(s, v3(-0.07f, 0, 0)), 0.075f, 0.040f, 0.006f, blue);
        boxAt(add(s, v3(0.07f, 0, 0)), 0.075f, 0.040f, 0.006f, blue);
        dot(add(s, v3(0, 0.045f, 0)), 0.010f, cyc(t, 0.8f) < 0.4f ? red : grey);
        po->turn = sinf(a) * 18; po->bob = sinf(t * 1.2f) * 0.02f; po->tilt = sinf(t * 0.8f) * 4;
        break; }
    case 22: {                                  /* Klaun: zongluje */
        RGB8 col[3] = { red, blue, rgb(60, 190, 90) };
        float f = t * 1.35f;
        R = v3(0.20f + sinf(f * 2 * PI * 1.5f) * 0.03f, 1.36f + sinf(f * 2 * PI * 1.5f) * 0.03f, -0.30f);
        L = v3(-0.20f - sinf(f * 2 * PI * 1.5f) * 0.03f, 1.36f - sinf(f * 2 * PI * 1.5f) * 0.03f, -0.30f);
        for (i = 0; i < 3; i++) {
            float p = cyc(f * 0.5f + i / 3.0f, 1.0f), q = p < 0.5f ? p * 2 : (p - 0.5f) * 2, dir = p < 0.5f ? 1.0f : -1.0f;
            dot(v3(dir * (0.20f - 0.40f * q), 1.43f + sinf(q * PI) * 0.48f, -0.36f - 0.02f * i), 0.047f, col[i]);
        }
        po->turn = sinf(f * PI) * 8; po->nod = -6;
        break; }
    case 23: {                                  /* Kominiarz: szczotka kominiarska */
        float u = sinf(t * 3.4f);
        V3 base = v3(0.31f, 1.40f + u * 0.12f, -0.28f), top = add(base, v3(0.04f, 0.34f, 0));
        R = base; L = add(base, v3(-0.015f, -0.16f, 0));
        rodc(add(base, v3(-0.035f, -0.26f, 0)), top, 0.009f, black);
        for (i = 0; i < 16; i++) {
            float a = i * 2 * PI / 16;
            rodc(top, add(top, v3(cosf(a) * 0.085f, sinf(a) * 0.085f, 0)), 0.004f, rgb(70, 66, 62));
        }
        dot(top, 0.025f, black);
        for (i = 0; i < 5; i++) {
            float p = cyc(t * 0.9f + i / 5.0f, 1.0f);
            dot(add(top, v3(-p * 0.16f + sinf(i * 4.0f) * 0.07f, -0.06f - p * 0.22f, -0.02f)), 0.012f + p * 0.018f, rgb(55, 52, 50));
        }
        break; }
    case 25: {                                  /* Programista: pisze na laptopie */
        R = v3(0.09f + sinf(t * 7.0f) * 0.035f, 1.325f + fabsf(sinf(t * 13)) * 0.030f, -0.31f);
        L = v3(-0.09f + sinf(t * 5.3f) * 0.035f, 1.325f + fabsf(cosf(t * 11)) * 0.030f, -0.31f);
        boxAt(v3(0, 1.285f, -0.34f), 0.30f, 0.016f, 0.14f, grey);
        boxAt(v3(0, 1.39f, -0.43f), 0.30f, 0.19f, 0.012f, rgb(120, 124, 134));
        dot(v3(0, 1.40f, -0.44f), 0.018f, rgb(120, 255, 160));
        for (i = 0; i < 7; i++) {
            float p = cyc(t * 0.55f + i / 7.0f, 1.0f);
            boxAt(v3((i - 3) * 0.085f + (i == 3 ? 0.04f : 0), 1.50f + p * 0.42f, i & 1 ? -0.20f : 0.12f), 0.035f * (1 - p * 0.6f), 0.012f, 0.004f, rgb(90, 240, 130));
        }
        po->nod = 9 + (cyc(t, 4.0f) > 0.8f ? -12 : 0);
        break; }
    case 26: {                                  /* Thomas Blacksmither: grozi palcem i wali piescia w biurko */
        float p = cyc(t, 3.2f), shake = p < 0.55f ? sinf(t * 17) : 0;
        float lift = p >= 0.55f && p < 0.80f ? smooth01((p - 0.55f) / 0.20f) : p >= 0.80f && p < 0.86f ? 1 - smooth01((p - 0.80f) / 0.06f) : 0;
        if (p < 0.55f) {                                   /* palec w strone podwladnego */
            R = v3(0.16f + shake * 0.035f, 1.50f, -0.46f);
            rodc(add(R, v3(0, 0.02f, -0.02f)), add(R, v3(shake * 0.02f, 0.07f, -0.11f)), 0.014f, CHARS[id].skin);
        } else R = v3(0.20f, 1.30f + 0.26f * lift, -0.32f);
        L = v3(-0.30f, 1.30f, -0.26f);
        boxAt(v3(0, 1.225f, -0.36f), 0.70f, 0.045f, 0.26f, rgb(92, 54, 34));          /* biurko */
        boxAt(v3(-0.16f, 1.258f, -0.38f), 0.16f, 0.014f, 0.13f, white);               /* papiery */
        if (p >= 0.85f && p < 0.98f)
            for (i = 0; i < 6; i++) {
                float q = (p - 0.85f) / 0.13f;
                boxAt(v3(-0.20f + i * 0.08f, 1.28f + q * (0.10f + 0.03f * (i % 3)), -0.40f), 0.045f, 0.006f, 0.055f, white);
            }
        po->nod = 9 + (p >= 0.80f && p < 0.90f ? 7 : 0); po->tilt = shake * 4;
        break; }
    case 27: {                                  /* Prostytutka: poprawia szminke w lusterku */
        float p = cyc(t, 4.0f), paint = pulse(p, 0.08f, 0.20f, 0.62f, 0.74f);
        L = v3(-0.30f, 1.46f, -0.28f);
        rodc(L, add(L, v3(0.02f, 0.09f, 0)), 0.012f, gold);
        tube(v3(-0.275f, 1.61f, -0.27f), v3(-0.272f, 1.61f, -0.29f), 0.070f, 0.070f, gold, 20);
        tube(v3(-0.272f, 1.61f, -0.29f), v3(-0.270f, 1.61f, -0.294f), 0.054f, 0.054f, rgb(190, 225, 240), 20);
        R = lerp3(v3(0.29f, 1.33f, -0.24f), v3(0.085f + sinf(t * 5.5f) * 0.028f, 1.52f, -0.24f), paint);
        rodc(add(R, v3(-0.02f, 0.015f, 0)), add(R, v3(-0.065f, 0.045f, -0.01f)), 0.015f, gold);
        rodc(add(R, v3(-0.065f, 0.045f, -0.01f)), add(R, v3(-0.088f, 0.060f, -0.01f)), 0.011f, rgb(215, 25, 60));
        po->turn = -12 * paint; po->tilt = p > 0.75f ? 8 * sinf((p - 0.75f) * 4 * PI) : 0;
        break; }
    case 28: {                                  /* Swiety Mikolaj: dzwoneczek i "ho ho ho" */
        float a = sinf(t * 11) * 28, ho = cyc(t, 3.2f) > 0.62f ? fabsf(sinf(t * 13)) : 0;
        R = v3(0.34f, 1.52f, -0.28f);
        glPushMatrix();
        glTranslatef(R.x, R.y, R.z);
        glRotatef(a, 0, 0, 1);
        rodc(v3(0, -0.02f, 0), v3(0, -0.07f, 0), 0.014f, wood);
        tube(v3(0, -0.07f, 0), v3(0, -0.18f, 0), 0.020f, 0.068f, gold, 14);
        dot(v3(sinf(a * 0.06f) * 0.03f, -0.19f, 0), 0.018f, rgb(160, 120, 30));
        glPopMatrix();
        po->bob = ho * 0.025f; po->nod = -ho * 7;
        break; }
    case 29: {                                  /* Piekarz: wyrabia ciasto */
        float a = sinf(t * 4.2f);
        float pr = a > 0 ? a : 0, pl = a < 0 ? -a : 0;
        R = v3(0.075f, 1.47f - 0.09f * pr, -0.35f); L = v3(-0.075f, 1.47f - 0.09f * pl, -0.35f);
        ellipsoid(0, 1.345f, -0.35f, 0.15f + 0.02f * fabsf(a), 0.065f - 0.012f * fabsf(a), 0.08f, rgb(240, 214, 160));
        boxAt(v3(0, 1.285f, -0.35f), 0.46f, 0.03f, 0.17f, wood);
        for (i = 0; i < 8; i++) {
            float p = cyc(t * 1.1f + i / 8.0f, 1.0f);
            dot(v3((i - 3.5f) * 0.07f, 1.35f + p * 0.17f, -0.40f), 0.011f * (1 - p), white);
        }
        po->nod = 7; po->tilt = a * 3;
        break; }
    case 30: {                                  /* Pszczelarz: ramka z miodem i pszczoly */
        R = v3(0.14f, 1.36f, -0.30f); L = v3(-0.14f, 1.36f, -0.30f);
        boxAt(v3(0, 1.38f, -0.33f), 0.27f, 0.15f, 0.018f, wood);
        boxAt(v3(0, 1.375f, -0.342f), 0.235f, 0.12f, 0.008f, rgb(236, 170, 30));
        for (i = 0; i < 12; i++) dot(v3(-0.09f + (i % 6) * 0.036f, 1.35f + (i / 6) * 0.05f, -0.349f), 0.010f, rgb(255, 205, 60));
        for (i = 0; i < 7; i++) {
            float a = t * (1.7f + i * 0.23f) + i * 1.9f;
            V3 b = v3(sinf(a) * (0.22f + i * 0.035f), 1.66f + sinf(a * 1.7f + i) * 0.22f, cosf(a) * 0.30f - 0.05f);
            ellipsoid(b.x, b.y, b.z, 0.022f, 0.016f, 0.016f, rgb(250, 200, 30));
            boxAt(b, 0.008f, 0.034f, 0.034f, black);
            ellipsoid(b.x, b.y + 0.020f + sinf(t * 40 + i) * 0.006f, b.z, 0.016f, 0.004f, 0.012f, white);
        }
        po->turn = sinf(t * 1.9f) * 12;
        break; }
    case 31: {                                  /* Malarz: walek */
        float u = sinf(t * 2.6f);
        V3 roll = v3(0.36f, 1.66f + u * 0.20f, -0.26f);
        R = add(roll, v3(-0.02f, -0.24f, -0.02f));
        boxAt(v3(0.38f, 1.65f, -0.21f), 0.13f, 0.46f, 0.006f, rgb(60, 140, 225));
        boxAt(v3(0.38f, 1.65f + (u * 0.20f), -0.215f), 0.13f, 0.05f, 0.006f, rgb(120, 190, 250));
        rodc(R, add(roll, v3(0, -0.05f, 0)), 0.010f, grey);
        rodc(add(roll, v3(-0.075f, 0, 0)), add(roll, v3(0.075f, 0, 0)), 0.038f, blue);
        po->turn = -14; po->nod = -u * 7;
        break; }
    case 32: {                                  /* Karateka: ciosy */
        float p = cyc(t, 1.6f), pr = pulse(p, 0.05f, 0.13f, 0.22f, 0.40f), pl = pulse(p, 0.40f, 0.48f, 0.57f, 0.75f);
        R = lerp3(v3(0.25f, 1.34f, -0.18f), v3(0.07f, 1.48f, -0.60f), pr);
        L = lerp3(v3(-0.25f, 1.34f, -0.18f), v3(-0.07f, 1.48f, -0.60f), pl);
        dot(R, 0.052f, CHARS[id].skin); dot(L, 0.052f, CHARS[id].skin);
        po->tilt = (pr - pl) * 5; po->bob = -(pr + pl) * 0.02f;
        break; }
    case 33: {                                  /* Tenisistka: odbija pilke */
        float p = cyc(t, 0.85f), h = sinf(p * PI);
        R = v3(0.31f, 1.34f - 0.02f * (1 - h), -0.28f);
        rodc(R, v3(0.17f, R.y + 0.01f, -0.33f), 0.014f, black);
        for (i = 0; i < 22; i++) {
            float a = i * 2 * PI / 22, b = (i + 1) * 2 * PI / 22;
            rodc(v3(0.05f + cosf(a) * 0.12f, R.y + 0.015f + sinf(a) * 0.030f, -0.36f + sinf(a) * 0.07f),
                 v3(0.05f + cosf(b) * 0.12f, R.y + 0.015f + sinf(b) * 0.030f, -0.36f + sinf(b) * 0.07f), 0.009f, blue);
        }
        ellipsoid(0.05f, R.y + 0.015f, -0.36f, 0.108f, 0.005f, 0.058f, white);
        dot(v3(0.05f, R.y + 0.06f + h * 0.40f, -0.36f), 0.040f, rgb(200, 240, 40));
        po->nod = 5 - 13 * h;
        break; }
    case 34: {                                  /* Michael Goat: kciuk w gore i koperta z podwyzka */
        float up = pulse(cyc(t, 4.0f), 0.08f, 0.28f, 0.72f, 0.90f);
        V3 e;
        R = v3(0.30f, 1.36f + 0.12f * up, -0.30f);
        rodc(add(R, v3(0, 0.02f, 0)), add(R, v3(0, 0.12f, 0)), 0.018f, CHARS[id].skin);     /* kciuk */
        L = v3(-0.31f, 1.24f + 0.10f * up, -0.30f);
        e = add(L, v3(0.02f, 0.09f, -0.02f));
        for (i = 0; i < 3; i++) boxAt(add(e, v3((i - 1) * 0.035f, 0.045f * up + i * 0.006f, 0.012f - i * 0.006f)), 0.075f, 0.12f, 0.005f, rgb(70, 160 + i * 20, 90));
        boxAt(add(e, v3(0, -0.015f, -0.014f)), 0.17f, 0.095f, 0.008f, white);
        boxAt(add(e, v3(0, -0.015f, -0.020f)), 0.012f, 0.055f, 0.004f, rgb(30, 150, 60));    /* plus */
        boxAt(add(e, v3(0, -0.015f, -0.020f)), 0.055f, 0.012f, 0.004f, rgb(30, 150, 60));
        po->nod = -3 + sinf(t * 4.0f) * 5 * up; po->tilt = 5;
        break; }
    case 35: {                                  /* Tede: mierzy multimetrem, zielony wynik, zadowolony kiwa glowa */
        float meas = pulse(cyc(t, 4.2f), 0.08f, 0.24f, 0.70f, 0.86f), ok = cyc(t, 4.2f) > 0.34f && cyc(t, 4.2f) < 0.80f ? 1.0f : 0.0f;
        V3 m, tip;
        L = v3(-0.22f, 1.27f + 0.10f * meas, -0.34f);
        R = lerp3(v3(0.30f, 1.12f, -0.20f), v3(0.10f, 1.30f, -0.38f), meas);
        m = add(L, v3(0.01f, 0.085f, -0.03f));
        boxAt(m, 0.13f, 0.18f, 0.045f, rgb(236, 190, 30));
        boxAt(add(m, v3(0, 0.040f, -0.025f)), 0.095f, 0.052f, 0.005f, ok > 0 ? rgb(90, 240, 120) : rgb(150, 175, 160));
        dot(add(m, v3(0, -0.030f, -0.024f)), 0.026f, black);
        tip = add(R, v3(-0.075f, 0.085f, -0.01f));
        rodc(R, add(R, v3(-0.045f, 0.052f, -0.005f)), 0.016f, red); rodc(add(R, v3(-0.045f, 0.052f, -0.005f)), tip, 0.005f, steel);
        rodc(add(m, v3(0.035f, -0.09f, 0)), add(R, v3(0.03f, -0.13f, 0)), 0.006f, red); rodc(add(R, v3(0.03f, -0.13f, 0)), R, 0.006f, red);
        if (ok > 0) dot(tip, 0.012f + 0.008f * fabsf(sinf(t * 11)), rgb(255, 225, 60));
        po->nod = 7 * meas + (ok > 0 ? fabsf(sinf(t * 6)) * 6 : 0); po->tilt = -5 * meas;
        break; }
    case 36: {                                  /* Prince: je kebaba */
        float p = cyc(t, 3.4f), up = pulse(p, 0.12f, 0.28f, 0.48f, 0.62f);
        V3 k = lerp3(v3(0.20f, 1.36f, -0.30f), v3(0.04f, 1.53f, -0.23f), up);
        R = add(k, v3(0.04f, -0.07f, 0)); L = v3(-0.30f, 1.08f, -0.10f);
        tube(add(k, v3(0.025f, -0.09f, 0)), add(k, v3(-0.01f, 0.035f, 0)), 0.026f, 0.055f, rgb(232, 190, 120), 12);
        for (i = 0; i < (p > 0.40f ? 4 : 7); i++)
            dot(add(k, v3(-0.045f + (i % 4) * 0.027f, 0.045f + (i / 4) * 0.028f, -0.01f)), 0.021f,
                i % 3 == 0 ? rgb(80, 170, 60) : i % 3 == 1 ? rgb(150, 80, 40) : red);
        po->nod = p > 0.62f ? fabsf(sinf(t * 10)) * 5 : -4 * up;
        break; }
    case 37: {                                  /* Pezet: wytyka palcem i rechocze */
        float h = fabsf(sinf(t * 9.0f)), on = pulse(cyc(t, 3.6f), 0.05f, 0.15f, 0.75f, 0.90f);
        R = v3(0.17f, 1.45f + 0.012f * h, -0.30f - 0.16f * on);
        rodc(add(R, v3(0, 0.015f, -0.02f)), add(R, v3(-0.015f, 0.025f, -0.12f)), 0.014f, CHARS[id].skin);
        L = v3(-0.05f, 1.27f + 0.015f * h * on, -0.24f);                                     /* trzyma sie za brzuch */
        po->nod = -14 * on * (0.5f + 0.5f * h); po->tilt = 9 * on; po->bob = 0.022f * h * on;
        break; }
    case 38: {                                  /* Stefan: gryzie kebaba, w drugiej rece pad */
        float up = pulse(cyc(t, 4.4f), 0.30f, 0.46f, 0.70f, 0.84f), press = sinf(t * 14);
        V3 k = lerp3(v3(0.22f, 1.37f, -0.30f), v3(0.05f, 1.55f, -0.25f), up), g;
        R = add(k, v3(0.055f, -0.05f, 0));
        tube(add(k, v3(0, -0.085f, 0)), add(k, v3(-0.01f, 0.05f, 0)), 0.026f, 0.048f, rgb(222, 184, 120), 12);   /* bulka */
        dot(add(k, v3(-0.022f, 0.062f, 0)), 0.024f, rgb(125, 70, 38));
        dot(add(k, v3(0.016f, 0.066f, -0.008f)), 0.022f, rgb(150, 86, 44));
        dot(add(k, v3(-0.002f, 0.078f, 0.012f)), 0.018f, rgb(80, 170, 60));
        dot(add(k, v3(0.028f, 0.058f, 0.014f)), 0.014f, red);
        L = v3(-0.20f, 1.32f, -0.30f);
        g = add(L, v3(0.04f, 0.055f, -0.02f));
        boxAt(g, 0.17f, 0.075f, 0.030f, rgb(40, 42, 52));                                    /* pad */
        dot(add(g, v3(-0.04f, 0.005f, -0.022f - 0.004f * press)), 0.014f, steel);
        dot(add(g, v3(0.045f, 0.012f, -0.022f + 0.004f * press)), 0.010f, red);
        dot(add(g, v3(0.028f, -0.010f, -0.022f)), 0.010f, blue);
        po->nod = 6 * up + (up < 0.2f ? 8 : 0); po->tilt = up < 0.2f ? press * 1.5f : -6 * up;
        break; }
    case 39: {                                  /* Mechanik: kluczem dokreca srube w kole */
        float p = cyc(t, 1.4f), a = p < 0.65f ? -40 + 90 * smooth01(p / 0.65f) : 50 - 90 * smooth01((p - 0.65f) / 0.35f);
        float rad = (a + 90) * PI / 180;
        V3 c = v3(-0.08f, 1.40f, -0.34f);
        tube(add(c, v3(0, 0, 0.05f)), add(c, v3(0, 0, 0.01f)), 0.12f, 0.12f, black, 20);
        tube(add(c, v3(0, 0, 0.01f)), add(c, v3(0, 0, -0.005f)), 0.075f, 0.070f, steel, 16);
        dot(c, 0.024f, gold);
        R = add(c, v3(sinf(rad) * 0.25f, -cosf(rad) * 0.25f, -0.045f));
        rodc(add(c, v3(0, 0, -0.045f)), R, 0.016f, grey);
        dot(add(c, v3(0, 0, -0.045f)), 0.034f, grey);
        L = v3(-0.26f, 1.32f, -0.26f);
        po->tilt = a * 0.06f;
        break; }
    case 40: {                                  /* Tomek: pokazuje dashboard klastra, pody zielenieja jeden po drugim */
        float p = cyc(t, 4.2f), k = fabsf(sinf(t * 13));
        int n = (int)(p * 7) + 0;
        V3 b = v3(0, 1.17f, -0.36f), sc = v3(0, 1.36f, -0.47f);
        boxAt(b, 0.34f, 0.025f, 0.22f, rgb(52, 56, 66));
        boxAt(sc, 0.36f, 0.23f, 0.014f, rgb(30, 32, 40));
        boxAt(add(sc, v3(0, 0, -0.009f)), 0.32f, 0.19f, 0.004f, rgb(20, 36, 66));
        for (i = 0; i < 6; i++)
            dot(add(sc, v3(-0.10f + (i % 3) * 0.10f, 0.045f - (i / 3) * 0.075f, -0.014f)), 0.022f, i < n ? rgb(70, 230, 110) : rgb(236, 180, 40));
        boxAt(add(sc, v3(0, 0.085f, -0.012f)), 0.30f, 0.012f, 0.003f, rgb(70, 130, 255));
        R = add(b, v3(0.09f, 0.045f + 0.012f * k, 0.03f)); L = add(b, v3(-0.09f, 0.045f + 0.012f * (1 - k), 0.03f));
        po->nod = 4 + 3 * k; po->tilt = 2 * sinf(t * 1.1f);
        break; }
    case 41: {                                  /* Marek: czyta klasyczny kryminal i kiwa glowa, jakby domyslil sie sprawcy */
        float p = cyc(t, 4.6f), a = pulse(p, 0.62f, 0.70f, 0.82f, 0.90f);
        V3 b = v3(0, 1.25f, -0.34f);
        boxAt(b, 0.30f, 0.21f, 0.030f, rgb(32, 32, 40));
        boxAt(add(b, v3(0, 0.045f, -0.017f)), 0.22f, 0.040f, 0.004f, rgb(200, 40, 40));
        boxAt(add(b, v3(0, -0.020f, -0.017f)), 0.14f, 0.012f, 0.004f, rgb(220, 200, 150));
        dot(add(b, v3(0.065f, 0.075f, -0.018f)), 0.011f, rgb(30, 30, 34));
        R = add(b, v3(0.17f, -0.02f, 0.03f)); L = add(b, v3(-0.17f, -0.02f, 0.03f));
        po->nod = 10 - 9 * a + 2 * sinf(t * 1.2f); po->tilt = 3 * sinf(t * 0.9f);
        break; }
    case 42: {                                  /* Katarzyna: komunikat dla mediow do mikrofonu, w drugiej rece notes */
        float p = cyc(t, 3.6f), talk = pulse(p, 0.04f, 0.14f, 0.80f, 0.94f), s = fabsf(sinf(t * 8)) * talk;
        V3 m = v3(0.07f, 1.50f, -0.40f);
        R = add(m, v3(0.025f, -0.13f, 0.06f));
        rodc(R, m, 0.017f, black); dot(m, 0.034f, black); dot(add(m, v3(0, -0.032f, 0)), 0.021f, red);
        L = v3(-0.22f, 1.18f, -0.26f);
        boxAt(add(L, v3(0.01f, 0.075f, -0.03f)), 0.15f, 0.20f, 0.012f, rgb(240, 230, 150));
        boxAt(add(L, v3(0.01f, 0.150f, -0.035f)), 0.15f, 0.014f, 0.004f, steel);
        po->nod = -3 * s; po->tilt = 4 * talk; po->turn = -4 * talk;
        break; }
    case 43: {                                  /* Krzychu: wyciaga zarcik z kapelusza i sam sie z niego smieje */
        float p = cyc(t, 3.8f), up = pulse(p, 0.14f, 0.30f, 0.56f, 0.70f), lau = pulse(p, 0.60f, 0.66f, 0.92f, 0.98f) * fabsf(sinf(t * 14));
        V3 h = v3(-0.17f, 1.22f, -0.30f);
        tube(add(h, v3(0, -0.04f, 0)), add(h, v3(0, 0.07f, 0)), 0.072f, 0.064f, black, 14);
        tube(add(h, v3(0, -0.045f, 0)), add(h, v3(0, -0.035f, 0)), 0.125f, 0.125f, black, 14);
        tube(add(h, v3(0, -0.030f, 0)), add(h, v3(0, 0.000f, 0)), 0.074f, 0.074f, red, 14);
        L = add(h, v3(-0.075f, -0.04f, 0.04f));
        R = lerp3(add(h, v3(0.01f, 0.05f, -0.01f)), v3(0.12f, 1.60f, -0.30f), up);
        boxRot(add(R, v3(0.01f, 0.07f, -0.02f)), 10 * sinf(t * 3), 0.09f, 0.06f, 0.006f, rgb(245, 240, 215));
        po->nod = -7 * up + 5 * lau; po->bob = 0.014f * lau; po->tilt = 4 * sinf(t * 9) * (lau > 0 ? 1.0f : 0.0f);
        break; }
    case 44: {                                  /* Zona Krzycha: grozi palcem i sprawdza stoper, dzieci maja chodzic jak w zegarku */
        float p = cyc(t, 3.2f), w = sinf(t * 9) * pulse(p, 0.10f, 0.20f, 0.75f, 0.90f), on = pulse(p, 0.10f, 0.20f, 0.75f, 0.90f);
        float ang = t * 6.2832f * 0.5f;
        V3 c;
        R = v3(0.20f + 0.02f * w, 1.54f, -0.30f);
        rodc(add(R, v3(0, 0.01f, -0.01f)), add(R, v3(0.022f * w, 0.115f, -0.02f)), 0.014f, CHARS[id].skin);
        L = v3(-0.14f, 1.20f, -0.30f);
        c = add(L, v3(0, 0.06f, -0.04f));
        dot(c, 0.056f, steel); dot(add(c, v3(0, 0, -0.016f)), 0.045f, white);
        rodc(add(c, v3(0, 0, -0.022f)), add(c, v3(0.036f * sinf(ang), 0.036f * cosf(ang), -0.022f)), 0.005f, red);
        dot(add(c, v3(0, 0.062f, 0)), 0.014f, steel);
        po->turn = 7 * w; po->tilt = -4 * on; po->nod = -4 - 3 * on;
        break; }
    case 45: {                                  /* PeeDee: tanczy z reka w gore i pilotem od SUV-a */
        float h = fabsf(sinf(t * 6.0f)), sw = sinf(t * 3.0f), blink = sinf(t * 6.0f) > 0.7f ? 1.0f : 0.0f;
        V3 f;
        R = v3(0.30f + 0.06f * sw, 1.80f + 0.05f * h, -0.12f);
        L = v3(-0.24f, 1.20f + 0.04f * h, -0.28f);
        f = add(L, v3(0.00f, 0.07f, -0.03f));
        boxAt(f, 0.045f, 0.075f, 0.016f, black);
        dot(add(f, v3(0, 0.02f, -0.010f)), 0.009f, blink > 0 ? rgb(255, 60, 40) : rgb(110, 30, 26));
        po->bob = 0.03f * h; po->turn = sw * 18; po->tilt = sw * 6; po->nod = -3 * h;
        break; }
    case 46: {                                  /* Michal: poprawia bledy czerwonym dlugopisem w zeszycie */
        float p = cyc(t, 3.8f), wr = pulse(p, 0.20f, 0.28f, 0.62f, 0.72f), tick = sinf(t * 16) * wr;
        V3 n = v3(-0.04f, 1.22f, -0.33f);
        boxAt(n, 0.26f, 0.19f, 0.020f, rgb(236, 232, 214));
        boxAt(add(n, v3(0, 0, -0.012f)), 0.20f, 0.012f, 0.004f, rgb(90, 90, 100));
        boxAt(add(n, v3(0.02f, -0.035f, -0.012f)), 0.17f, 0.012f, 0.004f, rgb(90, 90, 100));
        rodc(add(n, v3(0.05f + 0.03f * tick, 0.02f, -0.014f)), add(n, v3(0.12f + 0.03f * tick, 0.10f, -0.05f)), 0.010f, red);
        R = add(n, v3(0.10f + 0.03f * tick, 0.04f, -0.04f)); L = add(n, v3(-0.16f, -0.02f, 0.03f));
        po->nod = 8 - 2 * wr; po->tilt = -3 * sinf(t * 0.8f); po->turn = -6 * (1 - wr);
        break; }
    case 47: {                                  /* Prezydent: spokojny usmiech, uprzejme machniecie reka */
        float p = cyc(t, 4.4f), w = pulse(p, 0.10f, 0.22f, 0.78f, 0.90f), sw = sinf(t * 5) * w;
        R = v3(0.30f + 0.05f * sw, 1.30f + 0.38f * w, -0.14f - 0.10f * w);
        L = v3(-0.25f, 1.20f, -0.14f);
        po->nod = -2 + 2 * sinf(t * 0.7f); po->tilt = 2 * w;
        break; }
    default: break;
    }
    arm(id, 1, R);
    arm(id, -1, L);
}

/* ------------------------------------------------ krew */
/* punkt na twarzy: nx, ny jak w teksturze (0,0 to srodek, usta ok. ny = -0,5) */
static V3 faceAt(float nx, float ny, float out)
{
    float k = 1 - nx * nx - ny * ny, nz = -sqrtf(k > 0.02f ? k : 0.02f), jaw = ny < 0 ? 1.0f + ny * 0.22f : 1.0f;
    return v3(nx * 0.145f * jaw * out, HEAD_Y + ny * 0.19f * out, nz * 0.155f * jaw * out);
}

/* struzka od (x0,y0) do (x1,y1), grubosc w jednostkach twarzy */
static void streak(float x0, float y0, float x1, float y1, float w, float grow)
{
    int i, n = 10;
    colorLit(rgb(150, 8, 12), 1.0f);
    glBegin(GL_QUAD_STRIP);
    for (i = 0; i <= n; i++) {
        float k = i / (float)n * grow, x = x0 + (x1 - x0) * k + sinf(k * 11 + x0 * 30) * 0.022f, y = y0 + (y1 - y0) * k;
        float half = w * (0.55f + 0.45f * i / n);
        V3 a = faceAt(x - half, y, 1.035f), b = faceAt(x + half, y, 1.035f);
        glVertex3f(a.x, a.y, a.z); glVertex3f(b.x, b.y, b.z);
    }
    glEnd();
}

static void patch(float cx, float cy, float rx, float ry, RGB8 col, float out, int ragged)
{
    int i;
    colorLit(col, 1.0f);
    glBegin(GL_TRIANGLE_FAN);
    { V3 c = faceAt(cx, cy, out + 0.004f); glVertex3f(c.x, c.y, c.z); }
    for (i = 0; i <= 16; i++) {
        float a = i * 2 * PI / 16, k = ragged ? 0.75f + 0.35f * fabsf(sinf((i % 16) * 2.7f + cx * 9)) : 1.0f;
        V3 p = faceAt(cx + cosf(a) * rx * k, cy + sinf(a) * ry * k, out);
        glVertex3f(p.x, p.y, p.z);
    }
    glEnd();
}

static void faceBlood(int level, float t)
{
    float grow = 0.55f + 0.45f * smooth01(cyc(t, 3.0f) * 1.4f);
    if (level < 1) return;
    streak(0.40f, -0.10f, 0.52f, -0.22f, 0.020f, 1);                       /* rozciecie na policzku */
    patch(0.40f, -0.10f, 0.045f, 0.030f, rgb(150, 8, 12), 1.035f, 1);
    streak(-0.07f, -0.28f, -0.09f, -0.44f, 0.022f, grow);                  /* nos */
    if (level < 2) return;
    patch(-0.30f, 0.50f, 0.11f, 0.07f, rgb(130, 6, 10), 1.030f, 1);       /* rana na czole */
    streak(-0.34f, 0.48f, -0.52f, -0.20f, 0.045f, grow);
    streak(0.07f, -0.28f, 0.10f, -0.50f, 0.024f, 1);
    streak(0.18f, -0.52f, 0.22f, -0.78f, 0.032f, grow);                    /* z ust */
    if (level < 3) return;
    patch(0.29f, 0.07f, 0.19f, 0.12f, rgb(110, 52, 84), 1.040f, 0);       /* podbite, zamkniete oko */
    patch(0.29f, 0.05f, 0.14f, 0.017f, rgb(30, 8, 14), 1.052f, 0);
    patch(0.10f, 0.52f, 0.16f, 0.09f, rgb(130, 6, 10), 1.030f, 1);
    streak(0.06f, 0.50f, 0.20f, 0.18f, 0.050f, 1);
    streak(-0.22f, 0.46f, -0.28f, -0.62f, 0.040f, grow);
    streak(0.48f, 0.38f, 0.62f, -0.30f, 0.038f, grow);
    patch(-0.50f, -0.24f, 0.13f, 0.11f, rgb(140, 8, 12), 1.032f, 1);
}

/* ------------------------------------------------ calosc */
/* t - czas animacji, flinch - 0..1 tuz po trafieniu */
static void drawMiniature(int id, int level, float t, float flinch)
{
    const CharDef *c = &CHARS[id];
    Pose po = { 0, 0, 0, 0, 0 };
    float x, y, z, breath, wince = 0;
    buildScale(c->build, &x, &y, &z);
    if (level == 1) wince = pulse(cyc(t, 3.7f), 0.74f, 0.79f, 0.88f, 0.97f);
    breath = level >= 3 ? sinf(t * 5.4f) * 0.018f + sinf(t * 2.1f) * 0.008f : level == 2 ? sinf(t * 4.2f) * 0.014f : sinf(t * 1.7f) * 0.005f;
    glPushMatrix();
    if (flinch > 0) glTranslatef(sinf(flinch * 37) * 0.035f * flinch, 0, 0.05f * flinch);

    glPushMatrix();
    if (level < 2) gesture(id, t, &po);
    else if (level == 2) {          /* trzyma sie za zraniony bark */
        float squeeze = sinf(t * 2.3f) * 0.012f;
        po.tilt = -9 + sinf(t * 1.1f) * 3; po.nod = 6 + sinf(t * 2.1f) * 3;
        arm(id, 1, v3(-0.13f + squeeze, 1.38f + breath, -0.21f));
        arm(id, -1, v3(-0.34f, 1.07f, -0.08f));
    } else {                        /* ciezko ranny: chwieje sie, dlon na piersi, druga drzy */
        float tr = sinf(t * 31) * 0.008f;
        po.tilt = sinf(t * 0.9f) * 13; po.nod = 20 + sinf(t * 1.6f) * 6; po.turn = sinf(t * 0.6f) * 10;
        arm(id, 1, v3(0.03f, 1.33f + breath, -0.23f));
        arm(id, -1, v3(-0.33f + tr, 1.43f + sinf(t * 0.9f) * 0.05f + tr, -0.30f));
    }
    glPopMatrix();

    /* tulow i glowa */
    glPushMatrix();
    glTranslatef(po.shake, breath + po.bob - (level >= 3 ? 0.035f : 0), 0);
    if (level >= 3) { glTranslatef(0, 1.2f, 0); glRotatef(sinf(t * 0.9f) * 4, 0, 0, 1); glTranslatef(0, -1.2f, 0); }
    glPushMatrix();
    glScalef(x, 1, z);
    drawTorso(id);
    ellipsoid(-0.275f, 1.37f, 0, 0.075f, 0.075f, 0.105f, c->top);
    ellipsoid(0.275f, 1.37f, 0, 0.075f, 0.075f, 0.105f, c->top);
    drawExtras(id);
    woundsOn(c, WP_TORSO);
    woundsOn(c, WP_BELLY);
    glPopMatrix();
    if (wornKit) drawBackKit(curMap, id);      /* paski ruszaja sie razem z tulowiem */

    glPushMatrix();
    glTranslatef(0, 1.52f, 0);
    glRotatef(po.turn, 0, 1, 0);
    glRotatef(po.tilt + wince * 10, 0, 0, 1);
    glRotatef(-(po.nod + wince * 8) + flinch * 22, 1, 0, 0);     /* dodatni nod = glowa w dol */
    glTranslatef(0, -1.52f, 0);
    glPushMatrix();
    glScalef(x, 1, z);
    glScalef(1.0f / sqrtf(x), 1, 1.0f / sqrtf(z));
    drawHead(id);
    faceBlood(level, t);
    woundsOn(c, WP_HEAD);
    drawHat(id);
    glPopMatrix();
    glPopMatrix();
    glPopMatrix();

    if (level >= 2) {                       /* krople potu i krwi */
        int i;
        for (i = 0; i < (level >= 3 ? 5 : 2); i++) {
            float p = cyc(t * 0.8f + i * 0.37f, 1.0f);
            if (i < 2) ellipsoid(i ? -0.17f : 0.17f, 1.78f - p * p * 0.30f, -0.12f, 0.010f, 0.017f, 0.010f, rgb(190, 225, 255));
            else ellipsoid((i - 3) * 0.055f, 1.47f - p * p * 0.35f, -0.19f, 0.010f, 0.018f, 0.010f, rgb(165, 10, 14));
        }
    }
    glPopMatrix();
}
