/* niszcz_rys3.h - modele wolnostojacych zniszczalnych przedmiotow, czesc druga (patrz niszcz_rys.h) */

static void modelFreeB(const DestDef *D, float dm, int broken, float t, int seed)
{
    RGB8 ca = hexc(D->a), cb = hexc(D->b), cc = hexc(D->c), dark = rgb(22, 24, 30), white = rgb(236, 244, 250);
    int i, j;
    switch (D->shape) {
    case SH_BARREL: {
        int v = D->var;
        if (v == 2) {                                                                             /* beczka stalowa z zebrami */
            dcy(0, 0, 0, 0.36f, 0.36f, 1.1f, ca);
            for (i = 0; i < 4; i++) dcy(0, 0.1f + i * 0.28f, 0, 0.375f, 0.375f, 0.05f, dtn(ca, 0.8f));
            dcy(0, 1.1f, 0, 0.34f, 0.34f, 0.04f, dtn(ca, 1.1f)); dcy(0.14f, 1.14f, 0.1f, 0.05f, 0.05f, 0.03f, cb);
            dbx(0, 0.5f, 0.375f, 0.28f, 0.28f, 0.01f, rgb(240, 200, 40)); dbx(0, 0.58f, 0.382f, 0.05f, 0.14f, 0.01f, dark); dbx(0, 0.52f, 0.382f, 0.05f, 0.04f, 0.01f, dark);
        } else if (v == 4) {                                                                      /* bania na mleko */
            dcy(0, 0, 0, 0.30f, 0.26f, 0.3f, ca); dcy(0, 0.3f, 0, 0.26f, 0.26f, 0.5f, ca); dcy(0, 0.8f, 0, 0.26f, 0.15f, 0.2f, ca); dcy(0, 1.0f, 0, 0.15f, 0.15f, 0.04f, cb);
            dcy(0, 1.04f, 0, 0.19f, 0.17f, 0.06f, cb); dbl(0, 1.12f, 0, 0.05f, 0.05f, 0.05f, cb);
            dcy(0, 0.32f, 0, 0.28f, 0.28f, 0.03f, dtn(ca, 0.8f)); drd(-0.27f, 0.7f, 0, -0.34f, 0.55f, 0, 0.025f, cb); drd(0.27f, 0.7f, 0, 0.34f, 0.55f, 0, 0.025f, cb);
        } else {                                                                                  /* drewniana, klepki i obrecze */
            dcy(0, 0, 0, 0.36f, 0.41f, 0.38f, ca); dcy(0, 0.38f, 0, 0.41f, 0.41f, 0.10f, ca); dcy(0, 0.48f, 0, 0.41f, 0.36f, 0.38f, ca);
            for (i = 0; i < 4; i++) dcy(0, (i < 2 ? 0.05f : 0.6f) + (i & 1) * (i < 2 ? 0.2f : 0.2f), 0, 0.405f - (i < 2 ? 0.01f : 0.0f), 0.405f, 0.04f, cb);
            if (v == 3) { dcy(0, 0.86f, 0, 0.36f, 0.36f, 0.015f, hexc(D->c)); dbl(0.1f, 0.89f, 0.08f, 0.04f, 0.015f, 0.04f, dtn(hexc(D->c), 1.3f)); }
            else dcy(0, 0.86f, 0, 0.35f, 0.35f, 0.03f, dtn(ca, 1.15f));
            if (v != 3) { dzy(0, 0.35f, 0.4f, 0.03f, 0.03f, 0.14f, cb); dbx(0, 0.28f, 0.52f, 0.1f, 0.03f, 0.03f, cb); dbl(0, 0.5f, 0.4f, 0.06f, 0.08f, 0.03f, dtn(ca, 0.8f)); }
            if (v == 1) { dcy(0, 0.9f, 0, 0.1f, 0.1f, 0.12f, hexc(D->puff)); }
        }
        dcracks(0, 0.5f, 0.4f, 0.3f, 0.4f, dm, dark, seed);
        break;
    }
    case SH_CRATES: {
        int v = D->var;
        for (i = 0; i < 3; i++) {
            float x = i == 2 ? 0.0f : (i ? 0.33f : -0.33f), y = i == 2 ? 0.58f : 0.0f, z = i == 2 ? 0.0f : (i ? -0.08f : 0.06f), sz = 0.62f;
            glPushMatrix(); glTranslatef(x, y, z); glRotatef(i == 2 ? 18.0f : (i ? -6.0f : 5.0f), 0, 1, 0);
            if (v == 2) {                                                                         /* kartony z tasma i naklejka */
                dbx(0, 0, 0, sz, sz * 0.9f, sz, cb); dbx(0, sz * 0.9f - 0.005f, 0, 0.1f, 0.01f, sz + 0.005f, cc); dbx(0, 0, sz / 2, 0.1f, sz * 0.9f, 0.006f, dtn(cc, 1.1f));
                dbx(0.14f, 0.2f, sz / 2 + 0.002f, 0.17f, 0.11f, 0.004f, white); dbx(-0.12f, 0.35f, sz / 2 + 0.002f, 0.14f, 0.1f, 0.004f, rgb(220, 50, 40));
            } else if (v == 3) {                                                                  /* prezenty z kokardami */
                RGB8 pc = i == 0 ? ca : i == 1 ? cb : hexc(0xe8c040);
                dbx(0, 0, 0, sz, sz * 0.8f, sz, pc); dbx(0, 0, 0, 0.08f, sz * 0.8f + 0.01f, sz + 0.01f, cc); dbx(0, 0, 0, sz + 0.01f, sz * 0.8f + 0.01f, 0.08f, cc);
                dbl(-0.06f, sz * 0.8f + 0.06f, 0, 0.09f, 0.06f, 0.05f, cc); dbl(0.06f, sz * 0.8f + 0.06f, 0, 0.09f, 0.06f, 0.05f, cc); dbl(0, sz * 0.8f + 0.04f, 0, 0.03f, 0.03f, 0.03f, dtn(cc, 0.8f));
            } else {                                                                              /* skrzynie: ramy, deski, krzyzak */
                dbx(0, 0, 0, sz, sz, sz, v == 1 ? cb : ca);
                for (j = 0; j < 4; j++) dbx((j & 1 ? 1 : -1) * (sz / 2 - 0.03f), 0, (j & 2 ? 1 : -1) * (sz / 2 - 0.03f), 0.07f, sz + 0.01f, 0.07f, dtn(cb, 0.85f));
                dbx(0, 0.03f, sz / 2 + 0.003f, sz - 0.1f, 0.07f, 0.01f, dtn(cb, 1.15f)); dbx(0, sz - 0.1f, sz / 2 + 0.003f, sz - 0.1f, 0.07f, 0.01f, dtn(cb, 1.15f));
                drd(-sz / 2 + 0.08f, 0.1f, sz / 2 + 0.008f, sz / 2 - 0.08f, sz - 0.1f, sz / 2 + 0.008f, 0.018f, cc);
                if (v == 1) { dbx(-0.1f, 0.28f, sz / 2 + 0.008f, 0.2f, 0.04f, 0.004f, cc); dbx(0.12f, 0.35f, sz / 2 + 0.008f, 0.06f, 0.1f, 0.004f, cc); }
            }
            glPopMatrix();
        }
        dcracks(0, 0.5f, 0.66f, 0.5f, 0.5f, dm, dark, seed);
        break;
    }
    case SH_VENDING: {
        int v = D->var;
        float W = v == 2 ? 0.86f : 0.96f, H = D->h;
        dbx(0, 0, 0, W, H, 0.74f, ca); dbx(0, H - 0.2f, 0.375f, W - 0.1f, 0.14f, 0.01f, v == 0 ? cc : white);
        dbx(0, 0.05f, 0.375f, W - 0.12f, 0.22f, 0.012f, dark);
        float gx = v == 2 ? 0.0f : -0.12f, gw = v == 2 ? W - 0.14f : W - 0.4f;
        dbx(gx, 0.4f, 0.375f, gw, H - 0.8f, 0.012f, rgb(20, 22, 28));
        if (v == 0) for (j = 0; j < 4; j++) for (i = 0; i < 4; i++) dcy(gx - 0.2f + i * 0.14f, 0.55f + j * 0.28f, 0.2f, 0.045f, 0.045f, 0.16f, i % 2 ? (j % 2 ? hexc(0x2a6ad0) : hexc(0xe8e8e8)) : (j % 2 ? hexc(0xe8c030) : hexc(0xd02a2a)));
        else if (v == 1) for (j = 0; j < 3; j++) for (i = 0; i < 4; i++) dcy(gx - 0.18f + i * 0.12f, 0.6f + j * 0.34f, 0.2f, 0.045f, 0.055f, 0.1f, white);
        else for (j = 0; j < 4; j++) for (i = 0; i < 5; i++) dcy(-0.28f + i * 0.14f, 0.5f + j * 0.34f, 0.2f, 0.04f, 0.04f, 0.22f, i % 2 ? hexc(0x2a8ad0) : hexc(0x3aaa4a));
        dglare(gx, H * 0.5f, 0.385f, gw, H - 0.8f, cb);
        if (v != 2) { dbx(W / 2 - 0.1f, 0.9f, 0.375f, 0.14f, 0.6f, 0.012f, dark); for (j = 0; j < 6; j++) dbx(W / 2 - 0.1f, 1.15f + (j / 2) * 0.1f, 0.385f, 0.05f, 0.04f, 0.01f, j & 1 ? cc : white); dbx(W / 2 - 0.1f, 0.95f, 0.385f, 0.08f, 0.012f, 0.01f, dark); }
        dcracks(gx, H * 0.5f, 0.39f, gw * 0.5f, H * 0.35f, dm, white, seed);
        break;
    }
    case SH_AQUARIUM: {
        float W = D->w, H = D->h, dp = D->d;
        dbx(0, 0, 0, W, 0.62f, dp, ca); dbx(0, 0.62f, 0, W + 0.06f, 0.04f, dp + 0.06f, dtn(ca, 1.3f));
        dbx(0, 0.05f, dp / 2, W - 0.2f, 0.45f, 0.01f, dark);
        for (i = 0; i < 4; i++) dbx((i & 1 ? 1 : -1) * (W / 2 - 0.02f), 0.66f, (i & 2 ? 1 : -1) * (dp / 2 - 0.02f), 0.04f, H - 0.65f, 0.04f, dtn(white, 0.8f));
        dbx(0, 0.66f, dp / 2 - 0.02f, W, 0.03f, 0.04f, dtn(white, 0.8f)); dbx(0, H + 0.01f, 0, W + 0.04f, 0.06f, dp + 0.04f, dtn(ca, 0.9f));
        if (broken) { for (i = 0; i < 7; i++) drd(-W / 2 + 0.12f + i * 0.2f, 0.68f, dp / 2 - 0.02f, -W / 2 + 0.14f + i * 0.2f, 0.68f + 0.2f * dh(i, seed), dp / 2 - 0.02f, 0.012f, cb); break; }
        dbx(0, 0.66f, 0, W - 0.08f, H - 0.7f, dp - 0.08f, cb);
        dbx(0, 0.66f, 0, W - 0.08f, 0.1f, dp - 0.08f, rgb(190, 170, 120));
        for (i = 0; i < 6; i++) { float x = -W / 2 + 0.16f + i * 0.2f; drd(x, 0.76f, 0.1f * (i & 1 ? 1 : -1), x + 0.04f * sinf(t * 2 + i), 1.0f + 0.15f * (i % 3), 0.1f * (i & 1 ? 1 : -1), 0.014f, D->var == 1 ? cc : rgb(40, 150, 70)); }
        dbl(-0.3f, 0.8f, 0.05f, 0.1f, 0.07f, 0.07f, rgb(120, 116, 110)); dbl(0.35f, 0.8f, -0.02f, 0.12f, 0.08f, 0.08f, rgb(100, 98, 96));
        for (i = 0; i < 3; i++) {
            float x = sinf(t * 0.8f + i * 2.1f) * (W / 2 - 0.25f), y = 0.95f + 0.1f * i + 0.04f * sinf(t * 3 + i), dir = cosf(t * 0.8f + i * 2.1f) > 0 ? 1.0f : -1.0f;
            dbl(x, y, 0.0f + 0.05f * (i - 1), 0.09f, 0.055f, 0.03f, i == 1 ? hexc(0xe8e8f0) : cc); dbl(x - dir * 0.1f, y, 0.0f + 0.05f * (i - 1), 0.05f, 0.05f, 0.012f, dtn(cc, 0.8f));
        }
        for (i = 0; i < 4; i++) dbl(0.4f + 0.02f * sinf(t * 5 + i), 0.85f + fmodf(t * 0.5f + i * 0.2f, 0.7f), 0.1f, 0.018f, 0.018f, 0.018f, white);
        dbx(0, H - 0.04f, 0, W - 0.1f, 0.04f, dp - 0.1f, dtn(white, 1.0f));
        dglare(0.0f, 0.66f + (H - 0.66f) * 0.5f, dp / 2 + 0.005f, W - 0.1f, H - 0.75f, cb);
        dcracks(0, 0.66f + (H - 0.66f) * 0.5f, dp / 2 + 0.01f, W * 0.45f, (H - 0.7f) * 0.45f, dm, white, seed);
        break;
    }
    case SH_PINATA: {
        float sw = sinf(t * 2.0f + seed) * 0.12f;
        dcy(-0.55f, 0, 0, 0.08f, 0.06f, 2.3f, ca); dbx(-0.15f, 2.24f, 0, 0.9f, 0.06f, 0.06f, ca); dbx(-0.55f, 0, 0, 0.4f, 0.06f, 0.4f, dtn(ca, 0.8f));
        drd(0.0f, 2.24f, 0, sw * 0.7f, 1.65f, 0, 0.01f, rgb(210, 190, 140));
        glPushMatrix(); glTranslatef(sw, 1.3f, 0); glRotatef(sw * 90, 0, 0, 1);
        dbl(0, 0, 0, 0.36f, 0.24f, 0.18f, cb); dbl(0.33f, 0.14f, 0, 0.17f, 0.15f, 0.13f, dtn(cb, 1.1f)); dbl(0.5f, 0.1f, 0, 0.1f, 0.07f, 0.09f, dtn(cb, 0.9f));
        dbl(0.4f, 0.32f, 0.07f, 0.04f, 0.1f, 0.025f, dtn(cb, 0.8f)); dbl(0.4f, 0.32f, -0.07f, 0.04f, 0.1f, 0.025f, dtn(cb, 0.8f)); dbl(0.43f, 0.2f, 0.12f, 0.03f, 0.03f, 0.02f, dark);
        for (i = 0; i < 4; i++) dcy((i & 1 ? 0.22f : -0.22f), -0.40f, (i & 2 ? 0.1f : -0.1f), 0.05f, 0.04f, 0.3f, dtn(cb, 0.9f));
        for (i = 0; i < 13; i++) { float a = i * 0.5f; dbx(cosf(a) * 0.25f - 0.12f, -0.2f + 0.04f * (i % 5), 0.0f, 0.1f, 0.06f, 0.4f + 0.05f * (i & 1), i % 3 == 0 ? cc : i % 3 == 1 ? hexc(0x3a8ae0) : hexc(0x40c060)); }
        dbl(-0.42f, 0.0f, 0, 0.06f, 0.14f, 0.04f, dtn(cb, 0.9f));
        glPopMatrix();
        dcracks(0.0f, 1.35f, 0.2f, 0.3f, 0.2f, dm, dark, seed);
        break;
    }
    case SH_HAY: {
        tube(v3(-0.55f, 0.62f, 0), v3(0.55f, 0.62f, 0), 0.62f, 0.62f, cb, 18);
        for (i = 0; i < 24; i++) { float a = i * 2 * PI / 24; drd(-0.56f, 0.62f + cosf(a) * 0.60f, sinf(a) * 0.60f, 0.56f, 0.62f + cosf(a) * 0.60f, sinf(a) * 0.60f, 0.012f, i & 1 ? ca : cc); }
        for (i = 0; i < 4; i++) tube(v3(-0.5f + i * 0.33f, 0.62f, 0), v3(-0.5f + i * 0.33f + 0.03f, 0.62f, 0), 0.65f, 0.65f, rgb(180, 60, 50), 18);
        for (i = 0; i < 9; i++) drd(cosf(i * 1.7f) * 0.5f, 0.02f, sinf(i * 1.7f) * 0.5f, cosf(i * 1.7f) * 0.6f, 0.08f, sinf(i * 1.7f) * 0.6f + 0.1f, 0.012f, ca);
        dcracks(0, 0.9f, 0.62f, 0.4f, 0.4f, dm * 0.6f, cc, seed);
        break;
    }
    case SH_HIVE: {
        float sw = sinf(t * 1.5f);
        if (D->var == 1) {                                                                        /* dziki ul: kloda z dziuplą */
            tube(v3(0, 0, 0.0f), v3(0.03f, 1.3f, 0), 0.38f, 0.30f, cc, 14); dcy(0.03f, 1.3f, 0, 0.30f, 0.30f, 0.03f, dtn(cc, 1.2f));
            dbl(0.0f, 0.85f, 0.31f, 0.12f, 0.2f, 0.06f, dark); dbl(0.0f, 0.62f, 0.34f, 0.2f, 0.07f, 0.08f, cb);
            for (i = 0; i < 8; i++) drd(cosf(i) * 0.3f, 0.0f, sinf(i) * 0.3f, cosf(i) * 0.33f, 1.2f, sinf(i) * 0.33f, 0.015f, dtn(cc, 0.7f));
        } else {
            for (i = -1; i <= 1; i += 2) for (j = -1; j <= 1; j += 2) dbx(i * 0.32f, 0, j * 0.28f, 0.07f, 0.35f, 0.07f, dtn(ca, 0.7f));
            dbx(0, 0.35f, 0, 0.8f, 0.08f, 0.7f, dtn(ca, 0.8f)); dbx(0, 0.43f, 0.38f, 0.35f, 0.05f, 0.14f, dtn(ca, 0.9f));
            for (i = 0; i < 4; i++) { dbx(0, 0.43f + i * 0.2f, 0, 0.74f, 0.19f, 0.62f, i & 1 ? ca : cb); dbx(0, 0.43f + i * 0.2f, 0.315f, 0.2f, 0.03f, 0.01f, dark); }
            dbx(0, 1.23f, 0, 0.86f, 0.05f, 0.76f, rgb(160, 164, 170)); dbx(0, 1.28f, 0, 0.74f, 0.1f, 0.62f, rgb(140, 144, 150));
            dbx(0, 0.45f, 0.322f, 0.3f, 0.03f, 0.01f, dark);
        }
        for (i = 0; i < 6; i++) {
            float a = t * 3.0f + i * 1.1f, r = 0.45f + 0.15f * i / 6.0f;
            dbl(cosf(a) * r, 0.7f + 0.4f * sinf(a * 1.3f + i) + 0.2f, sinf(a) * r, 0.025f, 0.02f, 0.03f, i & 1 ? dark : rgb(240, 200, 40));
        }
        (void)sw;
        dcracks(0, 0.9f, 0.4f, 0.3f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_CAKE: {
        int c2 = D->var == 1;
        for (i = -1; i <= 1; i += 2) for (j = -1; j <= 1; j += 2) dbx(i * 0.4f, 0, j * 0.4f, 0.07f, 0.7f, 0.07f, rgb(120, 82, 50));
        dbx(0, 0.7f, 0, 1.0f, 0.05f, 1.0f, rgb(150, 100, 60)); dbx(0, 0.75f, 0, 0.95f, 0.02f, 0.95f, white);
        for (i = 0; i < 3; i++) {
            float r = 0.40f - i * 0.1f, y = 0.77f + i * 0.2f;
            dcy(0, y, 0, r, r, 0.19f, i == 1 ? cb : ca); dcy(0, y + 0.16f, 0, r + 0.015f, r + 0.015f, 0.04f, white);
            for (j = 0; j < 12; j++) { float a = j * PI / 6; dbl(cosf(a) * (r + 0.01f), y + 0.08f, sinf(a) * (r + 0.01f), 0.03f, 0.03f, 0.03f, c2 ? (j & 1 ? hexc(0xf0d030) : hexc(0x3a8ae0)) : cc); }
        }
        for (i = 0; i < 3; i++) { dcy(cosf(i * 2.1f) * 0.07f, 1.36f, sinf(i * 2.1f) * 0.07f, 0.012f, 0.012f, 0.15f, c2 ? hexc(0xf0d030) : white); dbl(cosf(i * 2.1f) * 0.07f, 1.53f + 0.015f * sinf(t * 9 + i), sinf(i * 2.1f) * 0.07f, 0.012f, 0.025f, 0.012f, hexc(0xffb030)); }
        dbl(0, 1.38f, 0, 0.05f, 0.05f, 0.05f, cc);
        dcracks(0, 1.0f, 0.4f, 0.3f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_SERVER: {
        dbx(0, 0, 0, 0.84f, 2.1f, 0.84f, ca); dbx(0, 0.05f, 0.425f, 0.74f, 2.0f, 0.01f, cb);
        for (i = 0; i < 9; i++) {
            dbx(0, 0.1f + i * 0.21f, 0.43f, 0.7f, 0.17f, 0.012f, dtn(cb, 0.7f + 0.05f * (i % 3)));
            for (j = 0; j < 6; j++) {
                int on = dh(i * 7 + j, (int)(t * 3.0f) + seed) > 0.35f;
                dbx(-0.28f + j * 0.05f, 0.19f + i * 0.21f, 0.44f, 0.025f, 0.025f, 0.006f, on ? cc : dtn(cc, 0.25f));
            }
            dbx(0.2f, 0.12f + i * 0.21f, 0.44f, 0.22f, 0.04f, 0.006f, dark);
        }
        dbx(0, 2.1f, 0, 0.74f, 0.03f, 0.74f, dtn(ca, 1.2f)); dcy(0.2f, 2.13f, 0.1f, 0.15f, 0.15f, 0.02f, dark);
        for (i = 0; i < 4; i++) drd(0.42f, 1.9f - i * 0.4f, 0.4f, 0.55f + 0.05f * i, 1.4f - i * 0.4f, 0.55f, 0.02f, i & 1 ? cc : rgb(220, 150, 40));
        dcracks(0, 1.1f, 0.44f, 0.35f, 0.9f, dm, rgb(80, 85, 95), seed);
        break;
    }
    case SH_MONITOR: {
        dbx(0, 0, 0, 1.0f, 0.04f, 0.7f, rgb(120, 84, 52)); dbx(0, 0.04f, 0, 1.0f, 0.04f, 0.7f, rgb(150, 104, 66));
        for (i = -1; i <= 1; i += 2) dbx(i * 0.45f, 0, 0, 0.06f, 0.75f, 0.6f, rgb(110, 76, 48));
        dbx(0, 0.75f, 0, 1.0f, 0.05f, 0.7f, rgb(150, 104, 66));
        if (D->var == 1) {                                                                        /* kineskopowy */
            dbx(0, 0.8f, 0, 0.9f, 0.7f, 0.65f, ca); dbx(0, 0.88f, 0.325f, 0.62f, 0.5f, 0.02f, rgb(20, 20, 24)); dbx(0, 0.9f, 0.34f, 0.56f, 0.45f, 0.01f, cb);
            dbx(0.38f, 0.95f, 0.325f, 0.08f, 0.3f, 0.01f, dark); for (i = 0; i < 2; i++) dbl(0.38f, 1.2f - i * 0.12f, 0.34f, 0.025f, 0.025f, 0.015f, rgb(200, 200, 200));
            drd(0, 1.5f, 0, -0.3f, 1.9f, 0, 0.012f, rgb(190, 190, 195)); drd(0, 1.5f, 0, 0.3f, 1.85f, 0, 0.012f, rgb(190, 190, 195));
        } else {
            dbx(0, 0.8f, 0, 0.3f, 0.04f, 0.2f, dtn(cc, 0.8f)); dbx(0, 0.84f, -0.02f, 0.06f, 0.18f, 0.06f, cc);
            dbx(0, 1.0f, -0.02f, 0.96f, 0.56f, 0.06f, ca); dbx(0, 1.02f, 0.015f, 0.88f, 0.5f, 0.012f, cb);
            dbx(-0.2f, 1.2f, 0.025f, 0.35f, 0.25f, 0.006f, dtn(cb, 1.2f)); dbx(0.22f, 1.14f, 0.025f, 0.3f, 0.3f, 0.006f, dtn(cb, 0.8f));
            dbx(0.2f, 0.82f, 0.28f, 0.34f, 0.025f, 0.12f, rgb(60, 62, 70));
        }
        dglare(0, 1.25f, 0.34f, 0.5f, 0.4f, cb);
        dcracks(0, 1.25f, 0.345f, 0.35f, 0.25f, dm, white, seed);
        break;
    }
    case SH_COPIER: {
        dbx(0, 0, 0, 1.0f, 0.75f, 0.7f, ca); dbx(0, 0.75f, 0, 1.0f, 0.12f, 0.7f, cb); dbx(0, 0.87f, 0, 0.94f, 0.03f, 0.64f, dtn(cb, 1.2f));
        dbx(0, 0.5f, 0.355f, 0.9f, 0.04f, 0.01f, dark); dbx(0, 0.2f, 0.355f, 0.8f, 0.2f, 0.01f, dtn(ca, 0.8f));
        dbx(0.3f, 0.78f, 0.355f, 0.3f, 0.07f, 0.01f, dark); for (i = 0; i < 5; i++) dbx(0.2f + i * 0.06f, 0.8f, 0.362f, 0.035f, 0.035f, 0.005f, i == 3 ? hexc(0x40e060) : white);
        dbx(-0.28f, 0.9f, 0.05f, 0.36f, 0.14f, 0.45f, cc);
        for (i = 0; i < 5; i++) dbx(0.0f + 0.01f * i, 0.62f + 0.01f * i, 0.45f + 0.05f * i, 0.5f, 0.012f, 0.35f, cc);
        dcracks(0, 0.4f, 0.36f, 0.4f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_LAMP: {
        int v = D->var;
        float gl = 0.75f + 0.25f * sinf(t * 3 + seed);
        if (v == 2 || v == 3) {                                                                   /* slup z wiszaca latarnia */
            dbx(0, 0, 0, 0.5f, 0.1f, 0.5f, dtn(ca, 0.8f)); dcy(0, 0.1f, 0, 0.07f, 0.06f, 2.0f, ca); dbx(0.3f, 2.05f, 0, 0.7f, 0.07f, 0.07f, ca); drd(0, 1.95f, 0, 0.1f, 2.1f, 0, 0.035f, ca);
            drd(0.58f, 2.05f, 0, 0.58f, 1.85f, 0, 0.012f, dark);
            dbx(0.58f, 1.45f, 0, 0.3f, 0.06f, 0.3f, cc); dbx(0.58f, 1.85f, 0, 0.34f, 0.04f, 0.34f, cc); dcy(0.58f, 1.89f, 0, 0.17f, 0.04f, 0.1f, cc);
            dbx(0.58f, 1.51f, 0, 0.24f, 0.34f, 0.24f, dtn(cb, gl)); dbl(0.58f, 1.68f, 0, 0.07f, 0.1f, 0.07f, dtn(rgb(255, 250, 220), gl));
            dglare(0.58f, 1.68f, 0.13f, 0.24f, 0.34f, cb);
            dcracks(0.58f, 1.68f, 0.135f, 0.12f, 0.17f, dm, white, seed);
            break;
        }
        dcy(0, 0, 0, 0.2f, 0.12f, 0.2f, ca); dcy(0, 0.2f, 0, 0.07f, 0.05f, 2.5f, ca); dcy(0, 0.6f, 0, 0.09f, 0.09f, 0.04f, dtn(ca, 1.3f));
        if (v == 1) {                                                                             /* parkowa: lampion z daszkiem */
            dbx(0, 2.7f, 0, 0.36f, 0.04f, 0.36f, cc); dbx(0, 2.74f, 0, 0.3f, 0.5f, 0.3f, dtn(cb, gl)); dcy(0, 3.24f, 0, 0.26f, 0.03f, 0.2f, ca); dbl(0, 3.46f, 0, 0.04f, 0.04f, 0.04f, cc);
            for (i = 0; i < 4; i++) dbx((i & 1 ? 1 : -1) * 0.14f * (i < 2 ? 1 : 0) + (i >= 2 ? (i & 1 ? 0.15f : -0.15f) : 0), 2.74f, (i < 2 ? 0 : 1) * 0.15f * (i & 1 ? 1 : -1), 0.03f, 0.5f, 0.03f, ca);
            dbl(0, 2.98f, 0, 0.08f, 0.1f, 0.08f, rgb(255, 250, 220));
            dglare(0, 2.98f, 0.16f, 0.3f, 0.5f, cb);
        } else {                                                                                  /* uliczna: wysiegnik i klosz */
            drd(0, 2.65f, 0, 0.5f, 2.85f, 0, 0.035f, ca); dcy(0.5f, 2.62f, 0, 0.1f, 0.18f, 0.06f, cc); dbl(0.5f, 2.58f, 0, 0.17f, 0.12f, 0.17f, dtn(cb, gl)); dbl(0.5f, 2.55f, 0, 0.08f, 0.05f, 0.08f, rgb(255, 250, 220));
            dglare(0.5f, 2.6f, 0.17f, 0.3f, 0.2f, cb);
        }
        dcracks(0, 2.7f, 0.17f, 0.2f, 0.2f, dm, white, seed);
        break;
    }
    case SH_SIGN: {
        int v = D->var;
        if (v == 0) {                                                                             /* drogowskaz: slup i strzalki */
            dcy(0, 0, 0, 0.08f, 0.07f, 2.0f, ca);
            for (i = 0; i < 3; i++) { float s = i == 1 ? -1.0f : 1.0f; dbx(s * 0.28f, 1.35f + i * 0.2f, 0.07f, 0.65f, 0.16f, 0.03f, i & 1 ? dtn(cb, 0.9f) : cb); dbx(s * 0.28f + s * 0.34f, 1.35f + i * 0.2f, 0.07f, 0.08f, 0.16f, 0.032f, dtn(cb, 0.8f)); dbx(s * 0.28f, 1.4f + i * 0.2f, 0.09f, 0.4f, 0.04f, 0.008f, cc); }
        } else if (v == 2) {                                                                      /* znak: rombowy */
            dcy(0, 0, 0, 0.04f, 0.04f, 2.0f, ca);
            glPushMatrix(); glTranslatef(0, 2.05f, 0.05f); glRotatef(45, 0, 0, 1);
            dbx(0, -0.32f, 0, 0.64f, 0.64f, 0.025f, dark); dbx(0, -0.29f, 0.015f, 0.58f, 0.58f, 0.012f, cb);
            glPopMatrix();
            dbx(0, 1.88f, 0.075f, 0.07f, 0.35f, 0.012f, dark); dbl(0, 1.78f, 0.078f, 0.04f, 0.04f, 0.008f, dark);
        } else {                                                                                  /* tablice na nogach */
            dbx(-0.6f, 0, -0.1f, 0.06f, 1.8f, 0.06f, ca); dbx(0.6f, 0, -0.1f, 0.06f, 1.8f, 0.06f, ca); drd(-0.6f, 1.0f, -0.1f, -0.6f, 0.0f, -0.5f, 0.025f, ca); drd(0.6f, 1.0f, -0.1f, 0.6f, 0.0f, -0.5f, 0.025f, ca);
            float bw = D->w - 0.1f;
            dbx(0, 0.55f, 0, bw, 1.25f, 0.06f, ca);
            dbx(0, 0.61f, 0.035f, bw - 0.12f, 1.13f, 0.01f, cb);
            if (v == 1) { dbx(0, 0.5f, 0.07f, bw - 0.1f, 0.05f, 0.08f, ca); for (i = 0; i < 6; i++) drd(-0.45f + i * 0.17f, 1.4f - 0.1f * (i % 3), 0.045f, -0.3f + i * 0.17f, 1.2f - 0.12f * (i % 2), 0.045f, 0.006f, cc); dbx(0.3f, 0.57f, 0.08f, 0.1f, 0.02f, 0.03f, white); }
            else if (v == 3) for (i = 0; i < 6; i++) { dbx(-0.45f + (i % 3) * 0.45f, 0.85f + (i / 3) * 0.55f, 0.045f, 0.3f, 0.38f, 0.008f, i & 1 ? cc : white); dbl(-0.45f + (i % 3) * 0.45f, 1.18f + (i / 3) * 0.55f, 0.06f, 0.025f, 0.025f, 0.015f, i % 3 ? rgb(210, 40, 40) : rgb(40, 100, 220)); }
            else if (v == 4) for (i = 0; i < 12; i++) dbx(-0.5f + (i % 4) * 0.34f, 0.8f + (i / 4) * 0.35f, 0.045f, 0.26f, 0.26f, 0.006f, i % 3 == 0 ? cc : i % 3 == 1 ? hexc(0xf080a0) : hexc(0x70d0f0));
            else if (v == 5) { for (i = 0; i < 6; i++) dbx(-0.4f, 1.4f - i * 0.17f, 0.045f, 0.5f + 0.1f * (i & 1), 0.03f, 0.006f, cc); dbl(0.35f, 1.0f, 0.05f, 0.18f, 0.28f, 0.01f, rgb(190, 110, 60)); dbl(0.35f, 1.3f, 0.05f, 0.12f, 0.03f, 0.012f, rgb(80, 180, 70)); }
            else for (i = 0; i < 8; i++) for (j = 0; j < 4; j++) dbx(-0.5f + j * 0.3f, 0.8f + i * 0.14f, 0.045f, 0.2f, 0.07f, 0.006f, dh(i * 5 + j, seed + (int)(t * 2)) > 0.4f ? cc : dtn(cc, 0.3f));
        }
        dcracks(0, 1.3f, 0.07f, D->w * 0.4f, 0.4f, dm, dark, seed);
        break;
    }
    case SH_SACKS: {
        static const float POS[6][3] = { { -0.42f, 0, 0.1f }, { 0.0f, 0, -0.12f }, { 0.42f, 0, 0.1f }, { -0.2f, 0.3f, 0 }, { 0.22f, 0.3f, 0 }, { 0.0f, 0.6f, 0.0f } };
        for (i = 0; i < 6; i++) {
            float x = POS[i][0], y = POS[i][1], z = POS[i][2];
            glPushMatrix(); glTranslatef(x, y, z); glRotatef((i * 37) % 30 - 15, 0, 1, 0);
            dbl(0, 0.15f, 0, 0.30f, 0.15f, 0.2f, cb); dbl(0.0f, 0.2f, 0, 0.25f, 0.12f, 0.17f, dtn(cb, 1.06f));
            dbl(-0.2f, 0.27f, 0, 0.1f, 0.05f, 0.08f, dtn(cb, 0.85f)); dbl(0.2f, 0.27f, 0, 0.1f, 0.05f, 0.08f, dtn(cb, 0.85f));
            dbx(0, 0.06f, 0.19f, 0.34f, 0.12f, 0.012f, cc); dbx(0, 0.28f, 0.0f, 0.5f, 0.012f, 0.03f, dtn(ca, 0.7f));
            glPopMatrix();
        }
        dcracks(0, 0.4f, 0.3f, 0.4f, 0.3f, dm * 0.5f, dark, seed);
        break;
    }
    case SH_BIN: {
        dbx(0, 0.12f, 0, 0.9f, 0.7f, 0.65f, ca); dbx(0, 0.82f, 0, 0.96f, 0.08f, 0.7f, cb);
        glPushMatrix(); glTranslatef(0, 0.9f, -0.33f); glRotatef(-35, 1, 0, 0); dbx(0, 0, 0, 0.98f, 0.06f, 0.7f, cb); glPopMatrix();
        for (i = -1; i <= 1; i += 2) dcy(i * 0.34f, 0, 0.3f, 0.1f, 0.1f, 0.06f, dark);
        dbx(0, 0.38f, 0.33f, 0.3f, 0.12f, 0.01f, white); dbx(0, 0.4f, 0.335f, 0.2f, 0.04f, 0.008f, ca);
        for (i = 0; i < 7; i++) { float a = i * 1.9f; dbx(cosf(a) * 0.3f, 0.9f, sinf(a) * 0.2f, 0.12f + 0.06f * (i & 1), 0.1f, 0.1f, i % 3 == 0 ? cc : i % 3 == 1 ? rgb(230, 230, 220) : rgb(200, 60, 50)); }
        drd(0.2f, 0.95f, 0.2f, 0.3f, 1.1f, 0.25f, 0.02f, rgb(250, 220, 60));
        dcracks(0, 0.5f, 0.34f, 0.4f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_TIRES: {
        for (i = 0; i < 5; i++) {
            float y = 0.12f + i * 0.2f, ox = (i % 3 - 1) * 0.04f;
            for (j = 0; j < 16; j++) {
                float a = j * 2 * PI / 16, b = (j + 1) * 2 * PI / 16;
                tube(v3(ox + cosf(a) * 0.37f, y, sinf(a) * 0.37f), v3(ox + cosf(b) * 0.37f, y, sinf(b) * 0.37f), 0.1f, 0.1f, i & 1 ? cb : ca, 8);
            }
            if (i == 4) dcy(ox, y - 0.05f, 0, 0.27f, 0.27f, 0.04f, cc);
        }
        dbl(0.2f, 0.52f, 0.0f, 0.1f, 0.03f, 0.08f, dtn(cc, 0.8f));
        dcracks(0, 0.5f, 0.45f, 0.3f, 0.4f, dm * 0.5f, cb, seed);
        break;
    }
    case SH_PAINT: {
        for (i = 0; i < 6; i++) {
            float x = (i % 3 - 1) * 0.42f, y = (i / 3) * 0.3f, z = (i / 3) * 0.1f - 0.1f;
            RGB8 pc = i % 3 == 0 ? cb : i % 3 == 1 ? cc : hexc(0xf0d030);
            dcy(x, y, z, 0.18f, 0.18f, 0.28f, ca); dcy(x, y + 0.27f, z, 0.185f, 0.185f, 0.025f, dtn(ca, 0.8f)); dcy(x, y + 0.28f, z, 0.15f, 0.15f, 0.012f, pc);
            dbx(x, y + 0.08f, z + 0.18f, 0.1f, 0.12f, 0.006f, pc); drd(x - 0.17f, y + 0.26f, z, x + 0.17f, y + 0.26f, z, 0.008f, dark);
            dbx(x + 0.1f * (i & 1 ? 1 : -1), y + 0.1f, z + 0.17f, 0.03f, 0.18f, 0.012f, pc);
        }
        drd(0.6f, 0.07f, 0.35f, 0.1f, 0.12f, 0.45f, 0.02f, rgb(150, 110, 60)); dbx(0.0f, 0.05f, 0.45f, 0.1f, 0.03f, 0.05f, cb);
        for (i = 0; i < 5; i++) dbl(cosf(i * 1.4f) * 0.7f, 0.01f, sinf(i * 1.4f) * 0.6f, 0.15f, 0.005f, 0.12f, i & 1 ? cb : cc);
        dcracks(0, 0.3f, 0.2f, 0.4f, 0.2f, dm, dark, seed);
        break;
    }
    case SH_TARGET: {
        drd(-0.35f, 0, -0.2f, -0.05f, 1.5f, 0, 0.03f, ca); drd(0.35f, 0, -0.2f, 0.05f, 1.5f, 0, 0.03f, ca); drd(0, 0, 0.35f, 0, 1.5f, 0.05f, 0.03f, ca);
        dzy(0, 1.45f, 0.0f, 0.46f, 0.46f, 0.05f, dtn(ca, 0.9f));
        for (i = 0; i < 5; i++) dzy(0, 1.45f, 0.05f + 0.004f * (i + 1), 0.44f - i * 0.085f, 0.44f - i * 0.085f, 0.004f, i & 1 ? cc : cb);
        drd(0.1f, 1.55f, 0.06f, 0.14f, 1.62f, -0.3f, 0.008f, rgb(140, 100, 60)); dbx(0.15f, 1.62f, -0.3f, 0.06f, 0.04f, 0.04f, cc);
        drd(-0.12f, 1.36f, 0.06f, -0.15f, 1.3f, -0.3f, 0.008f, rgb(140, 100, 60));
        dcracks(0, 1.45f, 0.08f, 0.35f, 0.35f, dm, dark, seed);
        break;
    }
    case SH_DUMMY: {
        dbx(0, 0, 0, 0.8f, 0.07f, 0.5f, dtn(ca, 0.7f)); dcy(0, 0.07f, 0, 0.19f, 0.19f, 1.85f, cb);
        for (i = 0; i < 5; i++) dcy(0, 0.2f + i * 0.4f, 0, 0.2f, 0.2f, 0.03f, cc);
        dxy(-0.55f, 1.35f, 0.0f, 0.05f, 0.05f, 1.1f, ca); dxy(-0.4f, 0.95f, 0.0f, 0.05f, 0.05f, 0.8f, ca);
        dbl(-0.55f, 1.35f, 0, 0.06f, 0.06f, 0.06f, dtn(ca, 1.2f)); dbl(0.55f, 1.35f, 0, 0.06f, 0.06f, 0.06f, dtn(ca, 1.2f));
        drd(0.0f, 0.6f, 0.2f, 0.25f, 0.2f, 0.5f, 0.05f, ca);
        dbl(0, 1.95f, 0.1f, 0.14f, 0.2f, 0.1f, dtn(cb, 1.1f));
        dcracks(0, 1.1f, 0.2f, 0.15f, 0.7f, dm, dark, seed);
        break;
    }
    case SH_BOARDS: {
        dbx(-0.45f, 0, 0, 0.08f, 1.2f, 0.3f, ca); dbx(0.45f, 0, 0, 0.08f, 1.2f, 0.3f, ca); dbx(0, 1.15f, 0, 1.0f, 0.06f, 0.34f, dtn(ca, 0.8f));
        dbx(-0.45f, 0, 0, 0.6f, 0.06f, 0.5f, dtn(ca, 0.7f));
        for (i = 0; i < 5; i++) { dbx(0, 0.2f + i * 0.17f, 0, 0.84f, 0.12f, 0.24f, i & 1 ? cb : cc); dbx(0.05f * ((i * 3) % 3 - 1), 0.2f + i * 0.17f + 0.055f, 0.121f, 0.4f, 0.006f, 0.004f, dtn(ca, 0.7f)); }
        dbx(0.0f, 1.0f, 0.18f, 0.7f, 0.05f, 0.012f, dark); dbx(0.3f, 0.75f, 0.2f, 0.5f, 0.12f, 0.012f, dark);
        dcracks(0, 0.7f, 0.13f, 0.4f, 0.5f, dm, dark, seed);
        break;
    }
    case SH_TRAMP: {                                                                              /* trampolina ogrodowa z siatka ochronna (bezpieczna dla dziecka); po zniszczeniu zostaje sama mata */
        float R = D->w * 0.5f - 0.1f, H = D->h - 0.08f < 2.45f ? D->h - 0.08f : 2.45f, M = 0.62f;
        RGB8 pad = rgb(40, 104, 196), net = rgb(40, 42, 48), foam = rgb(34, 90, 170);
        int n = 16, k, q;
        for (k = 0; k < 6; k++) {                                                                  /* nogi W */
            float a = k * 1.0472f, a2 = a + 0.35f;
            drd(cosf(a) * R, 0, sinf(a) * R, cosf(a) * R, M, sinf(a) * R, 0.03f, ca);
            drd(cosf(a2) * R, 0, sinf(a2) * R, cosf(a2) * R, M, sinf(a2) * R, 0.03f, ca);
            drd(cosf(a) * R, 0.02f, sinf(a) * R, cosf(a2) * R, 0.02f, sinf(a2) * R, 0.03f, ca);
        }
        dcy(0, M - 0.06f, 0, R + 0.04f, R + 0.04f, 0.05f, ca);                                    /* rama */
        dcy(0, M - 0.01f, 0, R + 0.12f, R + 0.12f, 0.05f, pad);                                   /* oslona sprezyn (miekka) */
        dcy(0, M + 0.045f, 0, R - 0.22f, R - 0.22f, 0.01f, dark);                                 /* mata */
        dcy(0, M + 0.056f, 0, R * 0.25f, R * 0.25f, 0.002f, dtn(cc, 1.25f));
        if (!broken) {
            for (k = 0; k < n; k++) {
                float a = k * 6.2832f / n, a2 = (k + 1) * 6.2832f / n, px = cosf(a) * (R - 0.05f), pz = sinf(a) * (R - 0.05f), qx = cosf(a2) * (R - 0.05f), qz = sinf(a2) * (R - 0.05f);
                if (k % 2 == 0) {                                                                  /* slupki w piance, wygiete nad mata */
                    drd(px, M, pz, px, H, pz, 0.025f, ca); drd(px, M + 0.05f, pz, px, H - 0.08f, pz, 0.05f, foam);
                    drd(px, H, pz, px * 0.96f, H + 0.08f, pz * 0.96f, 0.025f, ca);
                }
                if (dh(k, seed) > dm * 0.8f) {
                    drd(px, H, pz, qx, H, qz, 0.02f, ca);                                        /* gorna lina */
                    for (q = 0; q < 15; q++) { float y = M + 0.08f + q * (H - M - 0.08f) / 15.0f; drd(px, y, pz, qx, y, qz, 0.006f, net); }   /* siatka (oczka ok. 12 cm) */
                }
                for (i = 0; i < 6; i++) if (dh(k * 7 + i, seed) > dm * 0.9f) { float b = a + i * (a2 - a) / 6, cx = cosf(b) * (R - 0.05f), cz = sinf(b) * (R - 0.05f); drd(cx, M + 0.06f, cz, cx, H, cz, 0.006f, net); }
            }
            { float a = 0.2f, cx = cosf(a) * (R - 0.03f), cz = sinf(a) * (R - 0.03f); drd(cx, M + 0.1f, cz, cx, H - 0.25f, cz, 0.018f, rgb(200, 200, 205)); }   /* zamek wejscia */
        }
        break;
    }
    case SH_SOLAR: {
        dbx(-0.5f, 0, -0.1f, 0.07f, 0.6f, 0.07f, ca); dbx(0.5f, 0, -0.1f, 0.07f, 0.6f, 0.07f, ca); dbx(0, 0, -0.35f, 1.1f, 0.05f, 0.08f, ca); drd(-0.5f, 0.1f, -0.35f, 0, 0.8f, 0.1f, 0.025f, ca); drd(0.5f, 0.1f, -0.35f, 0, 0.8f, 0.1f, 0.025f, ca);
        glPushMatrix(); glTranslatef(0, 0.65f, 0); glRotatef(-35, 1, 0, 0);
        dbx(0, 0, 0, 1.3f, 0.06f, 0.9f, ca);
        for (i = 0; i < 6; i++) for (j = 0; j < 4; j++) dbx(-0.52f + i * 0.21f, 0.06f, -0.34f + j * 0.22f, 0.19f, 0.01f, 0.2f, j & 1 ? cb : dtn(cb, 1.18f));
        for (i = 0; i < 7; i++) dbx(-0.63f + i * 0.21f, 0.065f, 0, 0.008f, 0.005f, 0.86f, cc);
        dbx(0, 0.065f, 0.0f, 1.26f, 0.004f, 0.012f, cc);
        dcracks(0, 0.08f, 0.0f, 0.5f, 0.4f, 0.0f, white, seed);
        glPopMatrix();
        break;
    }
    case SH_CABINET: {
        int v = D->var;
        dbx(0, 0, 0, v == 1 ? 0.9f : 0.84f, D->h, 0.52f, ca); dbx(0, 0.06f, 0.265f, 0.74f, D->h - 0.12f, 0.012f, cb); dbx(0.28f, 1.0f, 0.275f, 0.04f, 0.2f, 0.03f, dtn(ca, 0.6f));
        if (v == 1) {
            for (i = 0; i < 3; i++) dbx(-0.18f, 0.12f + i * 0.32f, 0.28f, 0.34f, 0.26f, 0.02f, dtn(cb, 1.1f));
            for (i = 0; i < 3; i++) dbx(-0.18f, 0.2f + i * 0.32f, 0.295f, 0.2f, 0.03f, 0.006f, dh(i, (int)(t * 2)) > 0.3f ? cc : dtn(cc, 0.3f));
            dbx(0.2f, 0.62f, 0.28f, 0.28f, 0.5f, 0.02f, dark); dbx(0.2f, 0.72f, 0.295f, 0.2f, 0.1f, 0.006f, cc);
        } else {
            dbx(0, 1.55f, 0.28f, 0.62f, 0.22f, 0.012f, rgb(240, 200, 40)); dbx(0, 1.6f, 0.288f, 0.5f, 0.1f, 0.006f, dark);
            for (i = 0; i < 5; i++) dbl(-0.28f + i * 0.14f, 1.35f, 0.28f, 0.035f, 0.035f, 0.012f, i % 3 == 0 ? cc : i % 3 == 1 ? hexc(0x40e060) : hexc(0xf0d030));
            for (i = 0; i < 2; i++) { dbl(-0.14f + i * 0.28f, 1.1f, 0.28f, 0.08f, 0.08f, 0.01f, white); drd(-0.14f + i * 0.28f, 1.1f, 0.292f, -0.14f + i * 0.28f + 0.04f, 1.14f, 0.292f, 0.007f, dark); }
            for (i = 0; i < 3; i++) dbx(-0.2f + i * 0.2f, 0.5f, 0.28f, 0.1f, 0.14f, 0.02f, i == 1 ? cc : dtn(cb, 0.7f));
        }
        for (i = 0; i < 3; i++) drd(-0.3f + i * 0.3f, D->h, 0.0f, -0.3f + i * 0.3f, D->h + 0.1f, 0.0f, 0.02f, dark);
        dcracks(0, D->h * 0.5f, 0.28f, 0.3f, D->h * 0.4f, dm, dark, seed);
        break;
    }
    case SH_SHELF: {
        int v = D->var;
        float W = D->w;
        dbx(-W / 2 + 0.03f, 0, 0, 0.06f, D->h, 0.4f, ca); dbx(W / 2 - 0.03f, 0, 0, 0.06f, D->h, 0.4f, ca);
        for (i = 0; i < 4; i++) dbx(0, 0.05f + i * (D->h - 0.15f) / 3, 0, W, 0.04f, 0.42f, dtn(ca, 1.1f));
        dbx(0, 0.0f, -0.18f, W, D->h, 0.03f, dtn(ca, 0.7f));
        for (i = 0; i < 3; i++) {
            float y = 0.09f + i * (D->h - 0.15f) / 3;
            for (j = 0; j < 5; j++) {
                float x = -W / 2 + 0.2f + j * (W - 0.4f) / 4;
                if (v == 0) { dcy(x, y, 0.05f, 0.065f, 0.065f, 0.2f, cb); dcy(x, y + 0.02f, 0.05f, 0.058f, 0.058f, 0.14f, j & 1 ? cc : hexc(0xb02a3a)); dcy(x, y + 0.2f, 0.05f, 0.067f, 0.067f, 0.03f, i & 1 ? hexc(0xc8c8d0) : hexc(0xd8c070)); }
                else if (v == 1) for (int k = 0; k < 4; k++) { dcy(x, y + k * 0.035f, 0.05f, 0.13f, 0.12f, 0.03f, cb); dcy(x, y + k * 0.035f + 0.025f, 0.05f, 0.1f, 0.1f, 0.008f, cc); }
                else if (v == 2) { int rows = 5 - j; if (i == 0 && j < 5) for (int k = 0; k < rows; k++) { dcy(x + (k - rows / 2.0f) * 0.1f, y + 0.0f, 0.05f, 0.04f, 0.04f, 0.14f, cb); dcy(x + (k - rows / 2.0f) * 0.1f, y + 0.0f, 0.05f, 0.035f, 0.035f, 0.1f, cc); } }
                else { RGB8 bc = j % 3 == 0 ? cb : j % 3 == 1 ? cc : hexc(0x5a3a1a); dcy(x, y, 0.05f, 0.05f, 0.05f, 0.16f, bc); dcy(x, y + 0.16f, 0.05f, 0.045f, 0.015f, 0.12f, bc); dcy(x, y + 0.28f, 0.05f, 0.02f, 0.02f, 0.02f, dark); }
            }
        }
        dglare(0, D->h * 0.5f, 0.215f, W, D->h, hexc(0xd8e8e8));
        dcracks(0, D->h * 0.5f, 0.215f, W * 0.4f, D->h * 0.4f, dm, white, seed);
        break;
    }
    case SH_MUSH: {
        tube(v3(0, 0, 0), v3(0.04f, 0.8f, 0), 0.22f, 0.15f, ca, 14); dcy(0.04f, 0.45f, 0, 0.19f, 0.17f, 0.04f, dtn(ca, 0.85f));
        dbl(0.04f, 1.0f, 0, 0.62f, 0.38f, 0.62f, cb); dcy(0.04f, 0.78f, 0, 0.58f, 0.2f, 0.06f, dtn(ca, 0.9f));
        for (i = 0; i < 14; i++) { float a = i * 2.4f, r = 0.15f + 0.35f * dh(i, 71), y = 1.0f + sqrtf(clampf(0.38f * 0.38f * (1 - r * r / (0.62f * 0.62f)), 0, 1)); dbl(0.04f + cosf(a) * r, y - 0.02f, sinf(a) * r, 0.07f, 0.025f, 0.07f, cc); }
        dbl(-0.3f, 0.12f, 0.3f, 0.12f, 0.1f, 0.12f, dtn(cb, 0.9f)); dbl(-0.28f, 0.2f, 0.3f, 0.04f, 0.04f, 0.04f, cc);
        dcracks(0, 0.5f, 0.2f, 0.2f, 0.3f, dm * 0.5f, dark, seed);
        break;
    }
    case SH_LOGS: {
        static const float L[6][2] = { { -0.5f, 0.2f }, { 0.0f, 0.2f }, { 0.5f, 0.2f }, { -0.25f, 0.62f }, { 0.25f, 0.62f }, { 0.0f, 1.0f } };
        for (i = 0; i < 6; i++) {
            float x = L[i][0], y = L[i][1], r = 0.22f - 0.005f * i;
            tube(v3(x, y, -0.5f), v3(x, y, 0.5f), r, r, ca, 12);
            dzy(x, y, 0.5f, r * 0.98f, r * 0.98f, 0.01f, cb);
            for (j = 1; j < 4; j++) dzy(x, y, 0.512f, r * 0.2f * j, r * 0.2f * j, 0.003f, dtn(cb, 0.85f));
        }
        dcracks(0, 0.5f, 0.52f, 0.5f, 0.5f, dm, dark, seed);
        break;
    }
    case SH_COOP: {
        for (i = -1; i <= 1; i += 2) for (j = -1; j <= 1; j += 2) dbx(i * 0.5f, 0, j * 0.3f, 0.07f, 0.8f, 0.07f, dtn(ca, 0.75f));
        dbx(0, 0.8f, 0, 1.2f, 0.06f, 0.8f, dtn(ca, 0.85f));
        dbx(0, 0.86f, 0, 1.1f, 0.6f, 0.7f, cb);
        for (i = 0; i < 10; i++) dbx(-0.5f + i * 0.11f, 0.86f, 0.352f, 0.01f, 0.6f, 0.004f, dtn(cb, 0.7f));
        for (i = 0; i < 3; i++) { dbx(-0.3f + i * 0.3f, 1.1f, 0.356f, 0.14f, 0.18f, 0.01f, dark); dbx(-0.3f + i * 0.3f, 0.98f, 0.38f, 0.16f, 0.025f, 0.08f, dtn(ca, 0.8f)); }
        glPushMatrix(); glTranslatef(0, 1.46f, 0); dbx(0, 0, 0, 1.3f, 0.04f, 0.85f, dtn(ca, 0.6f)); glPopMatrix();
        for (i = -1; i <= 1; i += 2) { glPushMatrix(); glTranslatef(i * 0.32f, 1.5f, 0); glRotatef(i * -28.0f, 0, 0, 1); dbx(0, 0, 0, 0.7f, 0.04f, 0.88f, dtn(ca, 0.7f)); glPopMatrix(); }
        for (i = 0; i < 3; i++) { float x = -0.4f + i * 0.4f; dbl(x, 1.62f - 0.05f * (i & 1), 0.1f, 0.09f, 0.07f, 0.06f, i & 1 ? hexc(0xc8c8d0) : hexc(0x9a9aa4)); dbl(x + 0.08f, 1.68f - 0.05f * (i & 1), 0.12f, 0.035f, 0.035f, 0.03f, dtn(white, 0.95f)); dbl(x + 0.1f, 1.67f - 0.05f * (i & 1), 0.12f, 0.02f, 0.01f, 0.01f, cc); }
        dcracks(0, 1.1f, 0.36f, 0.4f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_DISH: {
        dcy(0, 0, 0, 0.3f, 0.26f, 0.07f, ca); dcy(0, 0.07f, 0, 0.05f, 0.04f, 1.0f, ca);
        glPushMatrix(); glTranslatef(0, 1.15f, 0); glRotatef(-22, 1, 0, 0); glRotatef(15, 0, 1, 0);
        dzy(0, 0, -0.1f, 0.05f, 0.5f, 0.2f, cb); dzy(0, 0, 0.09f, 0.5f, 0.5f, 0.016f, dtn(cb, 1.1f));
        for (i = 0; i < 8; i++) { float a = i * PI / 4; drd(0, 0, 0.1f, cosf(a) * 0.5f, sinf(a) * 0.5f, 0.1f, 0.006f, dtn(cb, 0.8f)); }
        drd(0, 0, 0.1f, 0, 0.1f, 0.62f, 0.014f, ca); dbx(0, 0.0f, 0.62f, 0.07f, 0.06f, 0.06f, cc);
        glPopMatrix();
        dcracks(0, 1.15f, 0.3f, 0.3f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_POT: {
        dbx(0, 0, 0, 0.9f, 0.75f, 0.7f, ca); dbx(0, 0.75f, 0, 0.9f, 0.04f, 0.7f, rgb(70, 72, 80));
        for (i = 0; i < 4; i++) dcy(-0.28f + (i & 1) * 0.56f, 0.79f, -0.15f + (i >> 1) * 0.3f, 0.07f, 0.07f, 0.015f, dark);
        dcy(0, 0.79f, 0, 0.3f, 0.3f, 0.45f, cb); dcy(0, 1.22f, 0, 0.32f, 0.32f, 0.03f, dtn(cb, 0.8f)); dcy(0, 1.2f, 0, 0.27f, 0.27f, 0.015f, cc);
        dxy(0.3f, 1.05f, 0, 0.03f, 0.03f, 0.18f, dark); dxy(-0.48f, 1.05f, 0, 0.03f, 0.03f, 0.18f, dark);
        for (i = 0; i < 5; i++) dbl(sinf(t * 2 + i) * 0.1f, 1.3f + fmodf(t * 0.4f + i * 0.2f, 0.9f), cosf(t * 1.7f + i) * 0.1f, 0.05f + 0.03f * i / 5.0f, 0.05f, 0.05f, rgb(230, 230, 236));
        dbl(-0.1f, 1.21f, 0.1f, 0.03f, 0.01f, 0.03f, dtn(cc, 1.4f));
        dcracks(0, 0.4f, 0.36f, 0.3f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_STALL: {
        for (i = -1; i <= 1; i += 2) { dbx(i * 0.65f, 0, -0.35f, 0.07f, 2.0f, 0.07f, ca); dbx(i * 0.65f, 0, 0.35f, 0.07f, 1.7f, 0.07f, ca); }
        dbx(0, 0, 0.1f, 1.3f, 0.85f, 0.5f, dtn(ca, 0.9f)); dbx(0, 0.85f, 0.1f, 1.4f, 0.05f, 0.6f, dtn(ca, 1.2f));
        for (i = 0; i < 6; i++) { float s = i * 0.23f - 0.6f; glPushMatrix(); glTranslatef(s, 1.95f, 0); glRotatef(-12, 1, 0, 0); dbx(0, 0, 0, 0.23f, 0.04f, 0.95f, i & 1 ? cc : white); dbx(0, -0.07f, 0.48f, 0.23f, 0.08f, 0.02f, i & 1 ? cc : white); glPopMatrix(); }
        for (i = 0; i < 6; i++) { dbx(-0.45f + (i % 3) * 0.4f, 0.9f, 0.0f + (i / 3) * 0.26f, 0.3f, 0.08f, 0.2f, cb); dbx(-0.45f + (i % 3) * 0.4f, 0.98f, 0.0f + (i / 3) * 0.26f, 0.26f, 0.014f, 0.16f, dtn(cb, 1.3f)); dbx(-0.45f + (i % 3) * 0.4f, 0.9f + 0.02f, 0.1f + (i / 3) * 0.26f, 0.3f, 0.02f, 0.01f, hexc(0xe8c870)); }
        dbx(0, 1.3f, -0.34f, 0.8f, 0.3f, 0.03f, hexc(0x3a2a20)); dbx(0, 1.38f, -0.32f, 0.6f, 0.04f, 0.01f, white); dbx(0, 1.3f, -0.32f, 0.5f, 0.03f, 0.01f, white);
        dcracks(0, 0.5f, 0.36f, 0.6f, 0.4f, dm, dark, seed);
        break;
    }
    case SH_INSUL: {
        dbx(0, 0, 0, 0.7f, 0.12f, 0.7f, ca); dcy(0, 0.12f, 0, 0.06f, 0.06f, 1.9f, dtn(ca, 0.8f));
        for (i = 0; i < 9; i++) { float y = 0.3f + i * 0.17f, r = 0.28f - 0.012f * (i % 3); dcy(0, y, 0, r, 0.12f, 0.07f, cb); dcy(0, y + 0.07f, 0, 0.12f, r - 0.03f, 0.05f, dtn(cb, 1.1f)); }
        dcy(0, 1.9f, 0, 0.1f, 0.1f, 0.1f, ca); dbl(0, 2.04f, 0, 0.06f, 0.06f, 0.06f, ca);
        for (i = -1; i <= 1; i += 2) drd(0, 2.02f, 0, i * 0.7f, 1.82f, 0, 0.012f, dark);
        dcracks(0, 1.0f, 0.2f, 0.2f, 0.7f, dm, dark, seed);
        break;
    }
    case SH_CART: {
        dxy(-0.8f, 0.0f, -0.28f, 0.02f, 0.02f, 1.6f, ca); dxy(-0.8f, 0.0f, 0.28f, 0.02f, 0.02f, 1.6f, ca);
        for (i = 0; i < 5; i++) dbx(-0.7f + i * 0.35f, -0.02f, 0, 0.05f, 0.03f, 0.72f, rgb(100, 72, 44));
        for (i = 0; i < 4; i++) dzy((i & 1 ? 0.4f : -0.4f), 0.14f, (i & 2 ? 0.35f : -0.37f), 0.14f, 0.14f, 0.02f, rgb(60, 60, 66));
        dbx(0, 0.18f, 0, 1.3f, 0.5f, 0.82f, ca); dbx(0, 0.25f, 0, 1.2f, 0.42f, 0.72f, dtn(ca, 0.7f));
        for (i = 0; i < 4; i++) dbx(-0.45f + i * 0.3f, 0.2f, 0.415f, 0.05f, 0.46f, 0.02f, cc);
        for (i = 0; i < 14; i++) dbl(cosf(i * 1.9f) * 0.45f + 0.0f, 0.7f + 0.1f * sinf(i * 2.3f), sinf(i * 1.9f) * 0.25f, 0.18f, 0.12f, 0.14f, i & 1 ? cb : dtn(cb, 1.4f));
        dcracks(0, 0.45f, 0.42f, 0.5f, 0.2f, dm, dark, seed);
        break;
    }
    case SH_WINDSH: {
        glPushMatrix(); glRotatef(-62, 1, 0, 0);
        dbx(0, 0, 0, 1.3f, 0.07f, 0.06f, ca); dbx(0, 0.93f, 0, 1.3f, 0.07f, 0.06f, ca); dbx(-0.65f, 0, 0, 0.07f, 1.0f, 0.06f, ca); dbx(0.65f, 0, 0, 0.07f, 1.0f, 0.06f, ca);
        dbx(0, 0.07f, 0, 1.2f, 0.86f, 0.02f, cb);
        drd(-0.1f, 0.12f, 0.03f, 0.5f, 0.4f, 0.03f, 0.01f, dark);
        dglare(0, 0.5f, 0.03f, 1.2f, 0.8f, cb); dcracks(0.15f, 0.5f, 0.035f, 0.55f, 0.4f, dm, white, seed);
        glPopMatrix();
        dbx(0, 0, -0.6f, 1.2f, 0.4f, 0.05f, rgb(60, 62, 70)); dbx(-0.5f, 0, 0.0f, 0.05f, 0.32f, 0.5f, rgb(60, 62, 70)); dbx(0.5f, 0, 0.0f, 0.05f, 0.32f, 0.5f, rgb(60, 62, 70));
        break;
    }
    case SH_HYDRANT: {
        dcy(0, 0, 0, 0.19f, 0.17f, 0.1f, dtn(ca, 0.8f)); dcy(0, 0.1f, 0, 0.14f, 0.13f, 0.62f, ca); dbl(0, 0.78f, 0, 0.145f, 0.11f, 0.145f, ca); dcy(0, 0.84f, 0, 0.05f, 0.05f, 0.1f, cb); dbl(0, 0.97f, 0, 0.04f, 0.03f, 0.04f, cb);
        dxy(-0.26f, 0.5f, 0, 0.07f, 0.07f, 0.14f, ca); dxy(0.12f, 0.5f, 0, 0.07f, 0.07f, 0.14f, ca); dxy(-0.28f, 0.5f, 0, 0.08f, 0.08f, 0.04f, cb); dxy(0.24f, 0.5f, 0, 0.08f, 0.08f, 0.04f, cb);
        dzy(0, 0.5f, 0.1f, 0.08f, 0.08f, 0.14f, ca); dzy(0, 0.5f, 0.24f, 0.09f, 0.09f, 0.04f, cb);
        drd(0.28f, 0.5f, 0, 0.3f, 0.3f, 0.06f, 0.008f, cb);
        dcy(0, 0.1f, 0, 0.165f, 0.165f, 0.04f, dtn(ca, 0.7f));
        dcracks(0, 0.45f, 0.16f, 0.15f, 0.3f, dm, dark, seed);
        break;
    }
    }
}

/* ------------------------------------------------------------ wybor modelu i rysowanie wszystkiego */
static void destModel(const DestDef *D, float dm, int broken, float t, int seed)
{
    switch (D->shape) {
    case SH_WINDOW: case SH_PORTHOLE: case SH_STAINED: case SH_DOOR: case SH_NEON: modelWall(D, dm, broken, t, seed); break;
    case SH_CASE: if (D->mount == DM_WALL) modelWall(D, dm, broken, t, seed); else modelFreeA(D, dm, broken, t, seed); break;
    case SH_FOUNTAIN: case SH_BALLOON: case SH_VASE: case SH_BUST: case SH_ARMOR: case SH_SCALES: case SH_CLOCK: case SH_CANDLES:
    case SH_PIPES: case SH_GLOBE: case SH_MIRROR: case SH_DISCO: case SH_ORNAMENT: case SH_XTREE: case SH_SNOWMAN: case SH_PLANT: case SH_BENCH:
        modelFreeA(D, dm, broken, t, seed); break;
    default: modelFreeB(D, dm, broken, t, seed);
    }
}

static void drawDest(void)
{
    int i;
    for (i = 0; i < ndest; i++) {
        const Dest *d = &dest[i];
        const DestDef *D = destDef(d);
        float wob = d->wob * sinf(d->wobT * 38.0f) * (d->alive ? 1.0f : 0.0f);
        if (d->door || (!d->alive && !D->stump)) continue;
        if (!cullSphere(v3(d->x, d->y + D->h * 0.5f, d->z), (D->w + D->h + D->d) * 0.8f + 1.5f)) continue;
        glPushMatrix();
        glTranslatef(d->x, d->y, d->z);
        glRotatef(d->yaw, 0, 1, 0);
        if (D->mount == DM_FREE) { glRotatef(wob, 1, 0, 0); glRotatef(wob * 0.6f, 0, 0, 1); }
        else if (D->mount == DM_DOOR) glTranslatef(0, 0, wob * 0.012f);
        destModel(D, destFrac(d), !d->alive, d->t, d->def * 31 + i);
        glPopMatrix();
    }
    for (i = 0; i < MAX_DEST; i++) {
        const Puddle *p = &puddle[i];
        float r;
        if (!p->on) continue;
        r = p->r * (1.0f - expf(-p->t * 2.6f)) * (0.88f + 0.12f * sinf(p->t * 1.7f));
        ellipsoid(p->p.x, p->p.y, p->p.z, r, 0.006f, r * 0.9f, dtn(hexc(p->col), 1.0f));
        ellipsoid(p->p.x + r * 0.15f, p->p.y + 0.004f, p->p.z - r * 0.1f, r * 0.55f, 0.006f, r * 0.45f, dtn(hexc(p->col), 1.15f));
    }
    for (i = 0; i < MAX_CHUNK; i++) {
        const Chunk *c = &chunk[i];
        if (!c->on || !cullSphere(c->p, c->sz * 2.5f + 0.3f)) continue;
        glPushMatrix();
        glTranslatef(c->p.x, c->p.y, c->p.z);
        glRotatef(c->rot.y, 0, 1, 0);
        glRotatef(c->rot.x, 1, 0, 0);
        if (c->flat) sbox(0, 0, 0, c->sz * 1.7f, c->sz * 0.18f, c->sz * 1.2f, hexc(c->col));
        else sbox(0, 0, 0, c->sz, c->sz * 0.8f, c->sz * 0.9f, hexc(c->col));
        glPopMatrix();
    }
}
