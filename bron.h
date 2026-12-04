/* bron.h - AK-47, Glock i noz motylkowy: tekstury proceduralne, modele i animacje.
 * Wymaga postacie.h (plotno i bryly). Uklad modelu: -z do przodu, +y w gore. */

static GLuint texSteel, texWood, texPoly, texSerr, texBlade, texHandle;

static void initWeaponTextures(void)
{
    int x, y, i;
    /* oksydowana stal: smugi, przetarcia, rysy */
    cvFill(rgb(58, 60, 66), 128);
    for (y = 0; y < 128; y++)
        for (x = 0; x < 128; x++) cvPix(x, y, rgb(120, 124, 134), clampf((hashf(x / 23, y) - 0.55f) * 0.75f, 0, 1));
    for (i = 0; i < 40; i++) {
        float sx = hashf(i, 21) * 128, sy = hashf(i, 22) * 128;
        cvCurve(sx, sy, sx + 8, sy + hashf(i, 23) * 4 - 2, sx + 16, sy + hashf(i, 24) * 6 - 3, 0.5f, rgb(165, 168, 176), 0.55f);
    }
    for (i = 0; i < 14; i++) cvEll(hashf(i, 31) * 128, hashf(i, 32) * 128, 9, 5, rgb(30, 30, 34), 0.45f, 0.9f);
    cvNoise(16);
    texSteel = cvUpload(1);
    /* drewno: sloje */
    cvFill(rgb(140, 68, 28), 128);
    for (y = 0; y < 128; y++)
        for (x = 0; x < 128; x++) {
            float wave = sinf(y * 0.42f + sinf(x * 0.055f) * 3.2f + hashf(x / 17, y / 5) * 1.4f);
            cvPix(x, y, rgb(78, 30, 10), clampf(wave * 0.75f, 0, 0.8f));
            cvPix(x, y, rgb(196, 112, 48), clampf(-wave * 0.45f, 0, 0.5f));
            if (hashf(x / 4, y) > 0.9f) cvPix(x, y, rgb(60, 24, 8), 0.45f);
        }
    cvNoise(14);
    texWood = cvUpload(1);
    /* polimer z chropowata faktura */
    cvFill(rgb(34, 34, 37), 128);
    for (y = 2; y < 128; y += 7)
        for (x = 2 + (y / 7 % 2) * 3; x < 128; x += 7) {
            cvEll((float)x, (float)y, 2.4f, 2.4f, rgb(76, 76, 82), 0.9f, 0.6f);
            cvEll((float)x + 1, (float)y + 1.4f, 2, 2, rgb(6, 6, 8), 0.7f, 0.6f);
        }
    cvNoise(12);
    texPoly = cvUpload(1);
    /* naciecia zamka */
    cvFill(rgb(48, 49, 53), 128);
    for (x = 0; x < 128; x += 16) { cvRect(x, 0, x + 6, 128, rgb(14, 14, 16), 1); cvRect(x + 6, 0, x + 9, 128, rgb(112, 114, 122), 1); }
    cvNoise(10);
    texSerr = cvUpload(1);
    /* klinga: wlasny wzor "turkusowa fala" ze zlotymi nitkami */
    cvFill(rgb(20, 120, 140), 256);
    for (y = 0; y < 256; y++)
        for (x = 0; x < 256; x++) {
            float f = sinf(x * 0.031f + sinf(y * 0.047f) * 2.4f) + sinf(y * 0.063f + x * 0.018f) * 0.7f;
            cvPix(x, y, rgb(16, 30, 110), clampf(f * 0.65f, 0, 0.95f));
            cvPix(x, y, rgb(90, 235, 215), clampf(-f * 0.62f, 0, 0.95f));
            if (fabsf(f - 0.15f) < 0.07f) cvPix(x, y, rgb(250, 205, 90), 0.9f);
        }
    for (i = 0; i < 90; i++) cvEll(hashf(i, 41) * 256, hashf(i, 42) * 256, 1.6f, 1.6f, rgb(255, 255, 255), 0.75f, 0.7f);
    cvNoise(10);
    texBlade = cvUpload(1);
    /* rekojesci: szczotkowany metal */
    cvFill(rgb(150, 154, 164), 128);
    for (y = 0; y < 128; y++)
        for (x = 0; x < 128; x++) cvPix(x, y, hashf(x / 31, y) > 0.5f ? rgb(205, 208, 218) : rgb(98, 102, 112), hashf(x / 19, y + 7) * 0.5f);
    cvNoise(12);
    texHandle = cvUpload(1);
}

/* teksturowany prostopadloscian; tekstura powtarzana co 1/scale metra, dlugosc wzdluz z */
static void tbox(GLuint tex, float cx, float cy, float cz, float w, float h, float d)
{
    float x0 = cx - w / 2, x1 = cx + w / 2, y0 = cy - h / 2, y1 = cy + h / 2, z0 = cz - d / 2, z1 = cz + d / 2;
    float k = 6.0f, uw = w * k, uh = h * k, ud = d * k, o = cz * k;
#define TV(u, v, x, y, z) glTexCoord2f(u, v); glVertex3f(x, y, z)
#define SH(s) glColor3f(s, s, s)
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex);
    glBegin(GL_QUADS);
    SH(1.00f); TV(o, 0, x0, y1, z0); TV(o + ud, 0, x0, y1, z1); TV(o + ud, uw, x1, y1, z1); TV(o, uw, x1, y1, z0);
    SH(0.45f); TV(o, 0, x0, y0, z0); TV(o, uw, x1, y0, z0); TV(o + ud, uw, x1, y0, z1); TV(o + ud, 0, x0, y0, z1);
    SH(0.70f); TV(0, 0, x0, y0, z1); TV(uw, 0, x1, y0, z1); TV(uw, uh, x1, y1, z1); TV(0, uh, x0, y1, z1);
    SH(0.55f); TV(0, 0, x1, y0, z0); TV(uw, 0, x0, y0, z0); TV(uw, uh, x0, y1, z0); TV(0, uh, x1, y1, z0);
    SH(0.74f); TV(o + ud, 0, x1, y0, z1); TV(o, 0, x1, y0, z0); TV(o, uh, x1, y1, z0); TV(o + ud, uh, x1, y1, z1);
    SH(0.86f); TV(o, 0, x0, y0, z0); TV(o + ud, 0, x0, y0, z1); TV(o + ud, uh, x0, y1, z1); TV(o, uh, x0, y1, z0);
    glEnd();
    glDisable(GL_TEXTURE_2D);
#undef TV
#undef SH
}
/* to samo obrocone wokol osi x wokol wlasnego srodka */
static void tboxRot(GLuint tex, float cx, float cy, float cz, float w, float h, float d, float deg)
{
    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glRotatef(deg, 1, 0, 0);
    tbox(tex, 0, 0, 0, w, h, d);
    glPopMatrix();
}

static const RGB8 GUNMETAL = { 62, 64, 70 }, DARKMETAL = { 30, 31, 35 };

/* mag: przesuniecie magazynka w dol (przeladowanie); bolt: cofniecie raczki zamka */
static void drawAK(float magDrop, float bolt)
{
    int i;
    float y, z, a;
    tbox(texSteel, 0, 0.000f, -0.020f, 0.052f, 0.066f, 0.300f);                      /* komora */
    tbox(texSteel, 0, 0.039f, 0.025f, 0.044f, 0.016f, 0.200f);                       /* pokrywa */
    tbox(texSteel, 0, 0.049f, 0.025f, 0.030f, 0.008f, 0.196f);
    for (i = 0; i < 5; i++) sbox(0, 0.054f, -0.02f + i * 0.028f, 0.031f, 0.003f, 0.007f, DARKMETAL);
    sbox(0.027f, -0.006f, 0.045f, 0.002f, 0.010f, 0.010f, rgb(150, 150, 155));        /* nity */
    sbox(0.027f, -0.006f, -0.095f, 0.002f, 0.010f, 0.010f, rgb(150, 150, 155));
    sbox(0.0275f, 0.018f, -0.015f + bolt, 0.002f, 0.020f, 0.085f, DARKMETAL);         /* okno wyrzutowe */
    tube(v3(0.027f, 0.020f, -0.040f + bolt), v3(0.062f, 0.018f, -0.040f + bolt), 0.0065f, 0.0085f, GUNMETAL, 8);
    sbox(0.029f, -0.002f, 0.050f, 0.004f, 0.014f, 0.095f, GUNMETAL);                  /* bezpiecznik */
    tbox(texSteel, 0, 0.052f, -0.140f, 0.040f, 0.030f, 0.060f);                       /* podstawa celownika */
    sbox(-0.012f, 0.073f, -0.128f, 0.008f, 0.014f, 0.016f, DARKMETAL);
    sbox(0.012f, 0.073f, -0.128f, 0.008f, 0.014f, 0.016f, DARKMETAL);
    tbox(texWood, 0, -0.012f, -0.245f, 0.058f, 0.050f, 0.150f);                       /* loze */
    tbox(texWood, 0, -0.036f, -0.245f, 0.048f, 0.012f, 0.140f);
    tbox(texWood, 0, 0.040f, -0.235f, 0.040f, 0.030f, 0.120f);                        /* nakladka */
    sbox(0, 0.012f, -0.170f, 0.060f, 0.062f, 0.012f, GUNMETAL);
    sbox(0, 0.004f, -0.322f, 0.056f, 0.050f, 0.012f, GUNMETAL);
    tube(v3(0, 0.040f, -0.290f), v3(0, 0.040f, -0.420f), 0.0125f, 0.0125f, GUNMETAL, 10);    /* rura gazowa */
    tube(v3(0, 0.004f, -0.310f), v3(0, 0.004f, -0.545f), 0.0105f, 0.0100f, GUNMETAL, 10);    /* lufa */
    tbox(texSteel, 0, 0.024f, -0.425f, 0.026f, 0.052f, 0.030f);
    tbox(texSteel, 0, 0.022f, -0.505f, 0.022f, 0.040f, 0.026f);                       /* muszka z oslona */
    sbox(0, 0.062f, -0.505f, 0.004f, 0.044f, 0.004f, DARKMETAL);
    sbox(-0.012f, 0.056f, -0.505f, 0.004f, 0.034f, 0.014f, GUNMETAL);
    sbox(0.012f, 0.056f, -0.505f, 0.004f, 0.034f, 0.014f, GUNMETAL);
    tube(v3(0, 0.004f, -0.545f), v3(0, 0.004f, -0.585f), 0.0140f, 0.0140f, DARKMETAL, 10);
    tube(v3(0, -0.022f, -0.330f), v3(0, -0.022f, -0.540f), 0.0035f, 0.0035f, DARKMETAL, 6);  /* wycior */
    /* lukowy magazynek */
    y = -0.045f; z = -0.085f; a = 6;
    if (magDrop < 0.5f)
        for (i = 0; i < 6; i++) {
            a += 7.0f;
            glPushMatrix();
            glTranslatef(0, y - magDrop, z);
            glRotatef(a, 1, 0, 0);
            tbox(texSteel, 0, -0.016f, 0, 0.032f, 0.036f, 0.068f - i * 0.002f);
            sbox(0.017f, -0.016f, -0.012f, 0.002f, 0.034f, 0.008f, GUNMETAL);
            sbox(-0.017f, -0.016f, -0.012f, 0.002f, 0.034f, 0.008f, GUNMETAL);
            if (i == 5) sbox(0, -0.036f, 0, 0.038f, 0.008f, 0.070f, DARKMETAL);
            glPopMatrix();
            y -= 0.031f * cosf(a * PI / 180);
            z -= 0.031f * sinf(a * PI / 180);
        }
    sbox(0, -0.066f, -0.005f, 0.006f, 0.006f, 0.072f, DARKMETAL);                     /* kablak */
    sbox(0, -0.050f, -0.040f, 0.006f, 0.034f, 0.006f, DARKMETAL);
    tboxRot(texSteel, 0, -0.045f, 0.002f, 0.007f, 0.030f, 0.008f, -14);               /* spust */
    tboxRot(texWood, 0, -0.085f, 0.068f, 0.034f, 0.105f, 0.045f, -19);                /* chwyt */
    for (i = 0; i < 4; i++) {                                                         /* kolba */
        float t = i / 3.0f;
        tbox(texWood, 0, -0.010f - t * 0.040f, 0.165f + i * 0.058f, 0.036f + t * 0.004f, 0.050f + t * 0.044f, 0.062f);
    }
    sbox(0, -0.050f, 0.372f, 0.044f, 0.100f, 0.012f, DARKMETAL);
}

/* slide: cofniecie zamka */
static void drawGlock(float slide, float magDrop)
{
    int i;
    tbox(texSteel, 0, 0.028f, -0.045f + slide, 0.042f, 0.040f, 0.215f);               /* zamek */
    tbox(texSteel, 0, 0.051f, -0.045f + slide, 0.034f, 0.008f, 0.213f);
    tbox(texSerr, 0, 0.028f, 0.030f + slide, 0.044f, 0.036f, 0.050f);                 /* naciecia */
    sbox(0.010f, 0.050f, -0.040f + slide, 0.018f, 0.007f, 0.052f, rgb(110, 112, 118)); /* komora w oknie */
    sbox(0, 0.062f, -0.140f + slide, 0.008f, 0.014f, 0.012f, DARKMETAL);              /* muszka */
    sbox(0, 0.063f, -0.1335f + slide, 0.004f, 0.005f, 0.001f, rgb(240, 240, 240));
    sbox(-0.011f, 0.062f, 0.050f + slide, 0.010f, 0.014f, 0.012f, DARKMETAL);         /* szczerbina */
    sbox(0.011f, 0.062f, 0.050f + slide, 0.010f, 0.014f, 0.012f, DARKMETAL);
    sbox(-0.011f, 0.063f, 0.0565f + slide, 0.004f, 0.005f, 0.001f, rgb(240, 240, 240));
    sbox(0.011f, 0.063f, 0.0565f + slide, 0.004f, 0.005f, 0.001f, rgb(240, 240, 240));
    tube(v3(0, 0.028f, -0.140f), v3(0, 0.028f, -0.158f + (slide > 0.01f ? -0.004f : 0)), 0.009f, 0.009f, DARKMETAL, 10);
    tbox(texPoly, 0, -0.004f, -0.050f, 0.040f, 0.026f, 0.190f);                       /* szkielet */
    sbox(0, -0.019f, -0.100f, 0.030f, 0.006f, 0.070f, rgb(40, 40, 44));               /* szyna */
    tboxRot(texPoly, 0, -0.068f, 0.038f, 0.039f, 0.118f, 0.058f, -17);                /* chwyt */
    if (magDrop < 0.5f) tboxRot(texPoly, 0, -0.130f - magDrop, 0.058f, 0.044f, 0.014f, 0.066f, -17);
    sbox(0, -0.050f, -0.030f, 0.008f, 0.007f, 0.068f, rgb(36, 36, 40));               /* kablak */
    sbox(0, -0.033f, -0.062f, 0.008f, 0.034f, 0.007f, rgb(36, 36, 40));
    tboxRot(texPoly, 0, -0.032f, -0.020f, 0.008f, 0.028f, 0.008f, -12);               /* spust */
    for (i = -1; i <= 1; i += 2) sbox(i * 0.021f, 0.000f, -0.010f, 0.003f, 0.007f, 0.028f, DARKMETAL);
}

/* ---------------------------------------------------------------- noz motylkowy */
enum { KN_IDLE, KN_DRAW, KN_INSPECT, KN_SLASH, KN_STAB };
typedef struct {
    float blade, bladeV;   /* kat klingi wzgledem trzymanej rekojesci: 0 otwarty, 180 zlozona */
    float bite, biteV;     /* kat wolnej rekojesci: 0 i 360 = razem z trzymana */
    float roll, rollV;     /* obrot calego noza w dloni */
    float sway, swayV;     /* bezwladnosc od ruchu */
    float t, dur;
    int anim, variant;
} Knife;

static void knifeStart(Knife *k, int anim)
{
    k->anim = anim;
    k->t = 0;
    k->variant ^= 1;
    k->dur = anim == KN_DRAW ? 0.85f : anim == KN_INSPECT ? 2.6f : anim == KN_SLASH ? 0.38f : anim == KN_STAB ? 0.75f : 0;
    if (anim == KN_DRAW) {
        k->blade = 180; k->bite = 0; k->roll = k->variant ? -90.0f : 70.0f;
        k->bladeV = k->biteV = k->rollV = 0;
    }
}

static void spring(float *x, float *v, float target, float stiff, float damp, float dt)
{
    *v += ((target - *x) * stiff - *v * damp) * dt;
    *x += *v * dt;
}

/* zwraca 1, gdy wolna rekojesc zatrzasnela sie (dzwiek) */
static int knifeUpdate(Knife *k, float dt, float push)
{
    float tb = 0, th = 360, tr = 0;       /* cele: klinga, rekojesc, obrot */
    float stiff = 520, damp = 24;
    int click = 0, i;
    float u;
    if (k->anim != KN_IDLE) k->t += dt;
    u = k->dur > 0 ? k->t / k->dur : 1;
    if (k->anim == KN_DRAW) {
        if (k->variant) {                 /* klasyczne otwarcie */
            tb = u < 0.28f ? 180.0f : 0.0f;
            th = u < 0.18f ? 150.0f : u < 0.50f ? 215.0f : 360.0f;
            tr = u < 0.45f ? -35.0f : 0.0f;
        } else {                          /* otwarcie z obrotem w dloni */
            tb = u < 0.40f ? 180.0f : 0.0f;
            th = u < 0.25f ? 180.0f : u < 0.55f ? 120.0f : 360.0f;
            tr = u < 0.30f ? 40.0f : 0.0f;
        }
    } else if (k->anim == KN_INSPECT) {   /* seria przerzutek */
        if (u < 0.16f)      { tb = 0;   th = 150; tr = -25; }
        else if (u < 0.32f) { tb = 180; th = 190; tr = 55; }
        else if (u < 0.48f) { tb = 180; th = 20;  tr = -50; }
        else if (u < 0.62f) { tb = 360; th = 200; tr = 330; }
        else if (u < 0.80f) { tb = 360; th = 540; tr = 360; }
        else                { tb = 360; th = 720; tr = 360; }
        stiff = 330; damp = 21;
    }
    for (i = 0; i < 6; i++) {             /* male kroki, zeby sprezyny byly stabilne */
        float h = dt / 6, before = k->bite;
        spring(&k->blade, &k->bladeV, tb, stiff, damp, h);
        spring(&k->bite, &k->biteV, th, stiff * 0.8f, damp * 0.72f, h);
        spring(&k->roll, &k->rollV, tr, 150, 19, h);
        spring(&k->sway, &k->swayV, 0, 120, 9, h);
        /* wolna rekojesc uderza o trzymana i odbija sie */
        if (th == 360 && before < 360 && k->bite >= 360) {
            if (k->biteV > 250) click = 1;
            k->bite = 360;
            k->biteV *= -0.28f;
        }
    }
    k->swayV += push;
    if (k->anim != KN_IDLE && k->t >= k->dur) {
        if (k->anim == KN_INSPECT) { k->blade -= 360; k->bite -= 360; k->roll -= 360; }
        k->anim = KN_IDLE;
        k->t = 0;
    }
    return click;
}

static void knifeReset(Knife *k)
{
    memset(k, 0, sizeof(*k));
    k->bite = 360;
}

/* klinga w plaszczyznie xy, od osi (0,0) w gore */
static void drawBlade(float shine)
{
    static const float p[8][2] = { {-0.017f, -0.010f}, {0.017f, -0.010f}, {0.018f, 0.035f}, {0.022f, 0.125f},
                                   {0.016f, 0.178f}, {-0.001f, 0.222f}, {-0.012f, 0.165f}, {-0.019f, 0.040f} };
    int i, s;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texBlade);
    for (s = -1; s <= 1; s += 2) {
        glBegin(GL_POLYGON);
        for (i = 0; i < 8; i++) {
            float l = clampf(0.84f + shine * 0.22f + p[i][0] * 4.0f, 0.5f, 1.0f);
            glColor3f(l, l, l);
            glTexCoord2f(p[i][0] * 7 + 0.5f + shine * 0.12f, p[i][1] * 3.6f);
            glVertex3f(p[i][0], p[i][1], s * 0.0028f);
        }
        glEnd();
    }
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_QUADS);
    for (i = 0; i < 8; i++) {
        int j = (i + 1) % 8;
        colorLit(rgb(205, 212, 222), i < 4 ? 1.0f : 0.72f);       /* ostrze i grzbiet */
        glVertex3f(p[i][0], p[i][1], -0.0028f); glVertex3f(p[j][0], p[j][1], -0.0028f);
        glVertex3f(p[j][0], p[j][1], 0.0028f);  glVertex3f(p[i][0], p[i][1], 0.0028f);
    }
    glEnd();
}

/* rekojesc od osi w dol */
static void drawHandle(float x)
{
    int i;
    tbox(texHandle, x, -0.078f, 0, 0.017f, 0.150f, 0.013f);
    tube(v3(x, -0.152f, 0), v3(x, -0.168f, 0), 0.0095f, 0.007f, rgb(120, 124, 134), 8);
    for (i = 0; i < 4; i++) {            /* otwory */
        sbox(x, -0.038f - i * 0.028f, 0.0068f, 0.008f, 0.016f, 0.001f, rgb(24, 26, 30));
        sbox(x, -0.038f - i * 0.028f, -0.0068f, 0.008f, 0.016f, 0.001f, rgb(24, 26, 30));
    }
    tube(v3(x, 0, -0.009f), v3(x, 0, 0.009f), 0.0055f, 0.0055f, rgb(222, 188, 80), 8);   /* nit */
}

static void drawButterfly(const Knife *k)
{
    float shine = sinf((k->roll + k->blade) * PI / 180 * 1.3f + k->sway * 0.05f);
    glPushMatrix();
    glTranslatef(-0.008f, -0.095f, 0);          /* obrot wokol miejsca chwytu */
    glRotatef(k->roll + k->sway * 0.4f, 0, 0, 1);
    glTranslatef(0.008f, 0.095f, 0);
    /* trzymana rekojesc */
    drawHandle(-0.010f);
    /* klinga obraca sie na nicie trzymanej rekojesci */
    glPushMatrix();
    glTranslatef(-0.010f, 0, 0);
    glRotatef(-k->blade, 0, 0, 1);
    glTranslatef(0.010f, 0, 0);
    drawBlade(shine);
    /* wolna rekojesc obraca sie na drugim nicie klingi */
    glTranslatef(0.010f, 0, 0.001f);
    glRotatef(k->blade - k->bite + k->sway, 0, 0, 1);
    drawHandle(0);
    glPopMatrix();
    glPopMatrix();
}
