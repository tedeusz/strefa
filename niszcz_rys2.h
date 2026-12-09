/* niszcz_rys2.h - modele wolnostojacych zniszczalnych przedmiotow (dalszy ciag niszcz_rys.h) */

static void modelFreeA(const DestDef *D, float dm, int broken, float t, int seed)
{
    RGB8 ca = hexc(D->a), cb = hexc(D->b), cc = hexc(D->c), dark = rgb(22, 24, 30), white = rgb(236, 244, 250);
    int i, j;
    switch (D->shape) {
    case SH_FOUNTAIN: {
        if (broken) {                                                                             /* sucha, pekla misa */
            dcy(0, 0, 0, 0.78f, 0.78f, 0.22f, dtn(ca, 0.8f)); dcy(0, 0.2f, 0, 0.58f, 0.58f, 0.03f, dtn(ca, 0.5f));
            for (i = 0; i < 5; i++) dbx(cosf(i * 1.3f) * 0.3f, 0.2f, sinf(i * 1.3f) * 0.3f, 0.2f, 0.12f, 0.16f, dtn(ca, 0.9f));
            break;
        }
        dcy(0, 0, 0, 0.80f, 0.80f, 0.52f, ca); dcy(0, 0.50f, 0, 0.84f, 0.84f, 0.06f, dtn(ca, 1.12f));
        dcy(0, 0.52f, 0, 0.66f, 0.66f, 0.02f, cb);
        dcy(0, 0.5f, 0, 0.16f, 0.12f, 0.8f, ca); dcy(0, 1.2f, 0, 0.12f, 0.46f, 0.14f, ca); dcy(0, 1.32f, 0, 0.46f, 0.46f, 0.04f, dtn(ca, 1.1f));
        dcy(0, 1.32f, 0, 0.40f, 0.40f, 0.02f, cb); dcy(0, 1.34f, 0, 0.07f, 0.05f, 0.3f, ca); dbl(0, 1.68f, 0, 0.09f, 0.09f, 0.09f, ca);
        if (D->var == 1) { dbl(0, 1.78f, 0, 0.1f, 0.12f, 0.08f, cc); dbl(-0.1f, 1.8f, -0.02f, 0.07f, 0.03f, 0.02f, cc); dbl(0.1f, 1.8f, -0.02f, 0.07f, 0.03f, 0.02f, cc); }
        for (i = 0; i < 10; i++) {                                                                /* krople lukiem z gory misy */
            float ph = fmodf(t * 1.1f + i * 0.1f, 1.0f), a = i * 2 * PI / 10, r = 0.12f + ph * 0.54f, hy = 1.74f + ph * 0.1f - ph * ph * 1.2f;
            if (hy < 0.55f) hy = 0.55f;
            dbl(cosf(a) * r, hy, sinf(a) * r, 0.03f, 0.03f, 0.03f, dtn(cb, 1.25f));
        }
        for (i = 0; i < 8; i++) {
            float ph = fmodf(t * 1.4f + i * 0.125f, 1.0f), a = i * PI / 4 + 0.4f, r = 0.10f + ph * 0.34f, hy = 1.34f + 0.1f * ph - ph * ph * 0.8f;
            dbl(cosf(a) * r, hy, sinf(a) * r, 0.022f, 0.022f, 0.022f, dtn(cb, 1.3f));
        }
        dcracks(0, 0.3f, 0.81f, 0.7f, 0.2f, dm, dark, seed);
        break;
    }
    case SH_BALLOON: {
        int n = D->var == 1 ? 5 : 1;
        float sw = sinf(t * 1.5f + seed) * 0.05f;
        dcy(0, 0, 0, 0.16f, 0.16f, 0.10f, ca); dcy(0, 0.1f, 0, 0.05f, 0.03f, 0.12f, dtn(ca, 0.8f));
        for (i = 0; i < n; i++) {
            RGB8 col = i == 0 ? cb : i == 1 ? cc : i == 2 ? hexc(D->puff) : i == 3 ? rgb(60, 200, 90) : rgb(160, 70, 200);
            float bh = n == 1 ? 2.35f : 2.0f + 0.22f * i + (i & 1) * 0.12f, bx = n == 1 ? 0 : (i - 2) * 0.2f, bz = n == 1 ? 0 : (i & 1 ? 0.12f : -0.12f);
            drd(0, 0.22f, 0, bx * 0.9f + sw * 0.6f, bh - 0.35f, bz * 0.9f, 0.006f, dtn(cc, 0.8f));
            dbl(bx + sw, bh, bz, 0.30f - 0.02f * (i & 1), 0.37f, 0.30f - 0.02f * (i & 1), col);
            dbl(bx + sw - 0.1f, bh + 0.14f, bz + 0.17f, 0.06f, 0.09f, 0.03f, dtn(col, 1.5f));
            dbl(bx + sw, bh - 0.38f, bz, 0.04f, 0.04f, 0.04f, dtn(col, 0.8f));
        }
        break;
    }
    case SH_VASE: {
        float sw = D->var;
        dbx(0, 0, 0, 0.5f, 0.62f, 0.5f, ca); dbx(0, 0.62f, 0, 0.62f, 0.07f, 0.62f, dtn(ca, 1.15f)); dbx(0, 0, 0, 0.58f, 0.07f, 0.58f, dtn(ca, 0.85f));
        dbl(0, 1.12f, 0, 0.30f, 0.42f, 0.30f, cb); dcy(0, 1.45f, 0, 0.14f, 0.10f, 0.25f, cb); dcy(0, 1.68f, 0, 0.10f, 0.19f, 0.07f, dtn(cb, 1.1f));
        dcy(0, 1.0f, 0, 0.305f, 0.305f, 0.06f, cc);
        for (i = 0; i < 8; i++) { float a = i * PI / 4; dbl(cosf(a) * 0.29f, 1.25f + sinf(i * 1.7f) * 0.1f, sinf(a) * 0.29f, 0.05f + 0.02f * sw, 0.05f, 0.05f, cc); }
        dbl(0.3f, 1.2f, 0, 0.03f, 0.2f, 0.08f, dtn(cb, 0.7f)); dbl(-0.3f, 1.2f, 0, 0.03f, 0.2f, 0.08f, dtn(cb, 0.7f));
        dbl(-0.1f, 1.3f, 0.26f, 0.05f, 0.14f, 0.03f, dtn(cb, 1.4f));
        dcracks(0, 1.1f, 0.3f, 0.25f, 0.35f, dm, dark, seed);
        break;
    }
    case SH_BUST: {
        dbx(0, 0, 0, 0.5f, 0.9f, 0.5f, ca); dbx(0, 0.9f, 0, 0.62f, 0.07f, 0.62f, dtn(ca, 1.15f)); dbx(0, 0, 0, 0.6f, 0.07f, 0.6f, dtn(ca, 0.85f));
        if (D->var == 0) {                                                                        /* popiersie */
            dbl(0, 1.12f, 0, 0.30f, 0.17f, 0.18f, cb); dcy(0, 1.2f, 0, 0.11f, 0.09f, 0.18f, cb); dbl(0, 1.58f, 0, 0.15f, 0.2f, 0.16f, cb);
            dbl(0, 1.56f, 0.15f, 0.025f, 0.05f, 0.04f, dtn(cb, 0.9f)); dbl(-0.06f, 1.62f, 0.14f, 0.03f, 0.02f, 0.02f, dtn(cb, 0.55f)); dbl(0.06f, 1.62f, 0.14f, 0.03f, 0.02f, 0.02f, dtn(cb, 0.55f));
            dbl(0, 1.74f, -0.01f, 0.16f, 0.09f, 0.16f, dtn(cb, 0.85f));
        } else if (D->var == 1) {                                                                 /* aniolek ze skrzydlami i aureola */
            dbl(0, 1.25f, 0, 0.18f, 0.22f, 0.16f, cb); dbl(0, 1.6f, 0, 0.14f, 0.15f, 0.14f, cb);
            dbl(-0.22f, 1.35f, -0.12f, 0.07f, 0.28f, 0.02f, cb); dbl(0.22f, 1.35f, -0.12f, 0.07f, 0.28f, 0.02f, cb);
            for (i = 0; i < 10; i++) { float a = i * PI / 5, b = (i + 1) * PI / 5; drd(cosf(a) * 0.17f, 1.82f, sinf(a) * 0.17f, cosf(b) * 0.17f, 1.82f, sinf(b) * 0.17f, 0.015f, cc); }
            dbl(-0.2f, 1.15f, 0.1f, 0.05f, 0.05f, 0.12f, cb); dbl(0.2f, 1.15f, 0.1f, 0.05f, 0.05f, 0.12f, cb);
        } else {                                                                                  /* swiety w szacie z ksiega */
            dcy(0, 0.97f, 0, 0.30f, 0.14f, 0.85f, cb); dbl(0, 1.95f, 0, 0.13f, 0.16f, 0.13f, dtn(cb, 1.1f)); dcy(0, 1.8f, 0, 0.09f, 0.14f, 0.1f, cc);
            dbx(0.04f, 1.18f, 0.18f, 0.22f, 0.04f, 0.16f, dtn(cc, 1.2f));
            for (i = 0; i < 10; i++) { float a = i * PI / 5, b = (i + 1) * PI / 5; drd(cosf(a) * 0.19f, 2.18f, sinf(a) * 0.19f, cosf(b) * 0.19f, 2.18f, sinf(b) * 0.19f, 0.014f, rgb(224, 184, 60)); }
        }
        dcracks(0, 0.5f, 0.26f, 0.2f, 0.4f, dm, dark, seed);
        break;
    }
    case SH_ARMOR: {
        dbx(0, 0, 0, 0.6f, 0.08f, 0.5f, dtn(ca, 0.7f));
        dcy(-0.12f, 0.08f, 0, 0.09f, 0.075f, 0.8f, cb); dcy(0.12f, 0.08f, 0, 0.09f, 0.075f, 0.8f, cb);
        dbx(0, 0.82f, 0, 0.44f, 0.24f, 0.28f, dtn(cb, 0.9f)); dbl(0, 1.3f, 0, 0.27f, 0.36f, 0.19f, cb); dbl(0, 1.32f, 0.08f, 0.2f, 0.28f, 0.1f, dtn(cb, 1.18f));
        dbl(-0.32f, 1.55f, 0, 0.13f, 0.1f, 0.12f, dtn(cb, 1.1f)); dbl(0.32f, 1.55f, 0, 0.13f, 0.1f, 0.12f, dtn(cb, 1.1f));
        drd(-0.34f, 1.5f, 0, -0.38f, 1.0f, 0.12f, 0.055f, cb); drd(0.34f, 1.5f, 0, 0.36f, 1.1f, 0.22f, 0.055f, cb);
        dbl(-0.38f, 0.95f, 0.14f, 0.07f, 0.07f, 0.07f, dtn(cb, 0.8f)); dbl(0.36f, 1.05f, 0.25f, 0.07f, 0.07f, 0.07f, dtn(cb, 0.8f));
        drd(0.36f, 0.72f, 0.25f, 0.36f, 1.55f, 0.25f, 0.018f, dtn(cb, 1.3f)); dbx(0.36f, 1.04f, 0.25f, 0.26f, 0.035f, 0.035f, ca);     /* miecz */
        dcy(0, 1.62f, 0, 0.1f, 0.12f, 0.1f, cb); dbl(0, 1.84f, 0, 0.14f, 0.17f, 0.15f, cb); dbx(0, 1.84f, 0.13f, 0.20f, 0.025f, 0.03f, dark);
        dbl(0, 2.04f, -0.02f, 0.03f, 0.14f, 0.15f, cc); dbl(0, 2.1f, -0.1f, 0.03f, 0.1f, 0.12f, cc);
        dcracks(0, 1.3f, 0.2f, 0.25f, 0.3f, dm, dark, seed);
        break;
    }
    case SH_CASE: {
        float pw = 0.7f;
        dbx(0, 0, 0, pw, 0.8f, pw, ca); dbx(0, 0.8f, 0, pw + 0.06f, 0.05f, pw + 0.06f, dtn(ca, 1.2f));
        if (broken) { dbx(0, 0.85f, 0, pw - 0.1f, 0.02f, pw - 0.1f, rgb(150, 30, 40)); for (i = 0; i < 6; i++) drd(-0.3f + i * 0.12f, 0.85f, 0.3f, -0.3f + i * 0.12f + 0.03f, 0.85f + 0.14f * dh(i, seed), 0.31f, 0.012f, cb); break; }
        dbx(0, 0.85f, 0, pw - 0.1f, 0.02f, pw - 0.1f, rgb(150, 30, 40));
        if (D->var == 0) { dcy(0, 0.87f, 0, 0.09f, 0.03f, 0.06f, cc); dcy(0, 0.93f, 0, 0.03f, 0.03f, 0.14f, cc); dcy(0, 1.07f, 0, 0.12f, 0.06f, 0.14f, cc); dcy(0, 1.2f, 0, 0.12f, 0.12f, 0.02f, dtn(cc, 0.8f)); }
        else { dbx(0, 0.87f, 0, 0.3f, 0.2f, 0.18f, cc); dbx(0, 1.07f, 0, 0.22f, 0.1f, 0.14f, dtn(cc, 1.1f)); dbx(0, 1.12f, 0, 0.18f, 0.08f, 0.12f, dtn(cc, 1.2f)); dbx(0, 1.2f, 0, 0.03f, 0.14f, 0.03f, cc); dbx(0, 1.26f, 0, 0.1f, 0.03f, 0.03f, cc);
               for (i = 0; i < 5; i++) dbl(-0.12f + i * 0.06f, 0.95f, 0.095f, 0.022f, 0.022f, 0.01f, rgb(210, 40, 50)); }
        for (i = 0; i < 4; i++) dbx((i & 1 ? 1 : -1) * (pw / 2 - 0.02f), 0.85f, (i & 2 ? 1 : -1) * (pw / 2 - 0.02f), 0.04f, 0.78f, 0.04f, dtn(ca, 0.85f));
        dbx(0, 1.63f, 0, pw - 0.04f, 0.04f, pw - 0.04f, dtn(ca, 0.85f)); dbx(0, 0.85f, 0, pw - 0.04f, 0.03f, pw - 0.04f, dtn(ca, 0.85f));
        dglare(0, 1.2f, pw / 2 - 0.0f, pw, 0.7f, cb); dglare(0, 1.2f, -pw / 2, pw, 0.7f, cb);
        dcracks(0, 1.2f, pw / 2 + 0.005f, 0.3f, 0.35f, dm, white, seed);
        break;
    }
    case SH_SCALES: {
        dbx(0, 0, 0, 0.7f, 0.5f, 0.7f, ca); dbx(0, 0.5f, 0, 0.82f, 0.06f, 0.82f, dtn(ca, 1.15f));
        dcy(0, 0.56f, 0, 0.25f, 0.13f, 0.95f, cc); dbl(0, 1.62f, 0, 0.12f, 0.14f, 0.12f, dtn(cc, 1.1f)); dbx(0, 1.60f, 0.1f, 0.2f, 0.035f, 0.03f, dark);
        float tilt = sinf(t * 1.3f + seed) * 0.05f + (dm > 0 ? sinf(t * 22.0f) * 0.03f * clampf(1 - t * 0.5f, 0, 1) : 0);
        drd(-0.5f, 1.88f + tilt, 0, 0.5f, 1.88f - tilt, 0, 0.03f, cb); dbl(0, 1.78f, 0, 0.05f, 0.05f, 0.05f, cb);
        drd(0, 1.5f, 0, 0, 1.9f, 0, 0.035f, cb);
        for (i = -1; i <= 1; i += 2) {
            float py = 1.88f + i * -tilt;
            for (j = -1; j <= 1; j += 2) drd(i * 0.5f, py, 0, i * 0.5f + j * 0.18f, py - 0.45f, 0, 0.008f, cb);
            dcy(i * 0.5f, py - 0.52f, 0, 0.22f, 0.12f, 0.07f, cb);
        }
        dcracks(0, 0.3f, 0.36f, 0.3f, 0.2f, dm, dark, seed);
        break;
    }
    case SH_CLOCK: {
        dbx(0, 0, 0, 0.56f, 0.22f, 0.42f, dtn(ca, 0.9f)); dbx(0, 0.22f, 0, 0.44f, 1.25f, 0.34f, ca); dbx(0, 1.47f, 0, 0.54f, 0.58f, 0.40f, dtn(ca, 1.05f)); dbx(0, 2.05f, 0, 0.6f, 0.1f, 0.46f, dtn(ca, 0.85f));
        dbl(0, 2.22f, 0, 0.1f, 0.1f, 0.1f, cc); dbl(0, 1.76f, 0.205f, 0.22f, 0.22f, 0.012f, cb);
        dbl(0, 1.76f, 0.215f, 0.2f, 0.2f, 0.005f, rgb(244, 240, 226));
        for (i = 0; i < 12; i++) { float a = i * PI / 6; dbx(sinf(a) * 0.16f, 1.76f + cosf(a) * 0.16f - 0.015f, 0.222f, 0.02f, 0.03f, 0.008f, dark); }
        float ha = t * 0.4f; drd(0, 1.76f, 0.225f, sinf(ha) * 0.13f, 1.76f + cosf(ha) * 0.13f, 0.225f, 0.008f, dark); drd(0, 1.76f, 0.228f, sinf(ha * 12) * 0.17f, 1.76f + cosf(ha * 12) * 0.17f, 0.228f, 0.005f, dark);
        dbx(0, 0.4f, 0.175f, 0.30f, 0.95f, 0.012f, dark);
        float sw = sinf(t * 3.1f) * 0.13f; drd(0, 1.28f, 0.18f, sw, 0.62f, 0.18f, 0.008f, cc); dcy(sw, 0.5f, 0.18f, 0.07f, 0.07f, 0.02f, cc);
        dglare(0, 0.9f, 0.18f, 0.3f, 0.9f, rgb(190, 215, 225));
        dcracks(0, 1.0f, 0.19f, 0.2f, 0.5f, dm, white, seed);
        break;
    }
    case SH_CANDLES: {
        dcy(0, 0, 0, 0.30f, 0.12f, 0.12f, ca); dcy(0, 0.1f, 0, 0.05f, 0.04f, 1.2f, ca); dbl(0, 0.75f, 0, 0.09f, 0.05f, 0.09f, dtn(ca, 1.2f));
        for (i = 0; i < 6; i++) {
            float a = i * PI / 3, h2 = 1.25f + 0.1f * (i & 1);
            drd(0, 1.05f, 0, cosf(a) * 0.32f, h2, sinf(a) * 0.32f, 0.018f, ca);
            dcy(cosf(a) * 0.32f, h2, sinf(a) * 0.32f, 0.045f, 0.035f, 0.04f, ca);
            dcy(cosf(a) * 0.32f, h2 + 0.04f, sinf(a) * 0.32f, 0.026f, 0.026f, 0.22f + 0.06f * (i & 1), cb);
            dbl(cosf(a) * 0.32f, h2 + 0.30f + 0.06f * (i & 1) + 0.03f * sinf(t * 9 + i), sinf(a) * 0.32f, 0.018f, 0.035f, 0.018f, cc);
        }
        dcy(0, 1.2f, 0, 0.06f, 0.06f, 0.6f, cb); dbl(0, 1.84f + 0.03f * sinf(t * 8), 0, 0.03f, 0.06f, 0.03f, cc);
        dcy(0, 1.35f, 0, 0.065f, 0.065f, 0.03f, rgb(190, 30, 40));
        dcracks(0, 0.6f, 0.3f, 0.25f, 0.4f, dm, dark, seed);
        break;
    }
    case SH_PIPES: {
        dbx(0, 0, 0, 1.3f, 1.0f, 0.55f, ca); dbx(0, 0.5f, 0.28f, 1.1f, 0.05f, 0.04f, dtn(ca, 0.7f));
        for (i = 0; i < 9; i++) { dbx(-0.5f + i * 0.125f, 0.52f, 0.285f, 0.1f, 0.03f, 0.02f, i & 1 ? dark : white); }
        for (i = 0; i < 11; i++) {
            float x = -0.58f + i * 0.116f, hh = 0.9f + 1.3f * (0.5f + 0.5f * cosf(i * PI / 5.0f)) * (i < 6 ? 1 : 0.9f) + 0.05f * i * (i & 1);
            dcy(x, 1.0f, 0.0f, 0.045f, 0.045f, hh - 0.5f, i % 3 == 0 ? cc : cb);
            dbx(x, 1.25f, 0.045f, 0.06f, 0.07f, 0.02f, dark);
        }
        dcracks(0, 0.5f, 0.28f, 0.5f, 0.4f, dm, dark, seed);
        break;
    }
    case SH_GLOBE: {
        float sp = t * 0.5f;
        dcy(0, 0, 0, 0.32f, 0.2f, 0.08f, ca); dcy(0, 0.08f, 0, 0.04f, 0.04f, 0.5f, ca);
        for (i = 0; i < 18; i++) { float a = i * PI / 9 - PI / 2, b = (i + 1) * PI / 9 - PI / 2; drd(0.5f * sinf(a) * 0.9f, 0.9f + 0.5f * cosf(a) * 0.9f, 0, 0.5f * sinf(b) * 0.9f, 0.9f + 0.5f * cosf(b) * 0.9f, 0, 0.018f, cc); }
        dbl(0, 1.08f, 0, 0.43f, 0.43f, 0.43f, cb);
        for (i = 0; i < 7; i++) {
            float la = (dh(i, 41) - 0.5f) * 2.0f, lo = dh(i, 42) * 6.28f + sp, cx = cosf(la) * sinf(lo) * 0.42f, cz = cosf(la) * cosf(lo) * 0.42f;
            if (cz < -0.1f) continue;
            dbl(cx, 1.08f + sinf(la) * 0.42f, cz, 0.12f, 0.1f, 0.04f, hexc(D->c));
        }
        dglare(-0.1f, 1.25f, 0.43f, 0.3f, 0.3f, cb);
        dcracks(0, 1.08f, 0.44f, 0.3f, 0.3f, dm, white, seed);
        break;
    }
    case SH_MIRROR: {
        dbx(-0.32f, 0, -0.18f, 0.05f, 0.3f, 0.05f, dtn(ca, 0.7f)); dbx(0.32f, 0, -0.18f, 0.05f, 0.3f, 0.05f, dtn(ca, 0.7f));
        glPushMatrix(); glRotatef(-8, 1, 0, 0);
        dbx(0, 0.22f, 0, 0.9f, 0.08f, 0.07f, ca); dbx(0, 1.92f, 0, 0.9f, 0.08f, 0.07f, ca); dbx(-0.41f, 0.3f, 0, 0.08f, 1.62f, 0.07f, ca); dbx(0.41f, 0.3f, 0, 0.08f, 1.62f, 0.07f, ca);
        dbl(0, 2.02f, 0, 0.16f, 0.1f, 0.04f, cc);
        if (D->var == 1) {                                                                        /* krzywe zwierciadlo: falujace pasy */
            for (i = 0; i < 9; i++) dbx(sinf(i * 1.1f + t * 2.0f) * 0.07f, 0.3f + i * 0.18f, 0.045f, 0.7f, 0.16f, 0.012f, i & 1 ? cb : dtn(cb, 1.12f));
            for (i = 0; i < 6; i++) dbl(-0.37f + (i & 1) * 0.74f, 0.4f + i * 0.28f, 0.04f, 0.05f, 0.05f, 0.04f, i % 2 ? cc : rgb(240, 90, 60));
        } else { dbx(0, 0.3f, 0.045f, 0.74f, 1.62f, 0.012f, cb); dglare(0, 1.1f, 0.055f, 0.74f, 1.6f, cb); }
        dcracks(0, 1.1f, 0.06f, 0.33f, 0.7f, dm, dark, seed);
        glPopMatrix();
        break;
    }
    case SH_DISCO: {
        dcy(0, 0, 0, 0.30f, 0.12f, 0.08f, ca); dcy(0, 0.08f, 0, 0.04f, 0.04f, 1.6f, ca); drd(0, 1.7f, 0, 0.25f, 1.9f, 0, 0.03f, ca);
        drd(0.25f, 1.9f, 0, 0.25f, 1.75f, 0, 0.012f, dtn(ca, 1.3f));
        glPushMatrix(); glTranslatef(0.25f, 1.45f, 0); glRotatef(t * 40.0f, 0, 1, 0);
        dbl(0, 0, 0, 0.30f, 0.30f, 0.30f, cb);
        for (i = 0; i < 44; i++) {
            float la = asinf(clampf(dh(i, 51) * 2 - 1, -1, 1)), lo = dh(i, 52) * 6.28f, tw = 0.5f + 0.5f * sinf(t * 7 + i * 1.7f);
            dbl(cosf(la) * sinf(lo) * 0.30f, sinf(la) * 0.30f, cosf(la) * cosf(lo) * 0.30f, 0.04f, 0.04f, 0.04f, dtn(i % 3 ? white : cc, 0.7f + 0.5f * tw));
        }
        glPopMatrix();
        dcracks(0.25f, 1.45f, 0.3f, 0.25f, 0.25f, dm, dark, seed);
        break;
    }
    case SH_ORNAMENT: {
        dcy(0, 0, 0, 0.40f, 0.22f, 0.12f, ca); dcy(0, 0.1f, 0, 0.04f, 0.04f, 0.5f, ca); dxy(-0.28f, 0.6f, 0, 0.03f, 0.03f, 0.56f, ca);
        dbl(0, 1.12f, 0, 0.42f, 0.44f, 0.42f, cb); dcy(0, 1.50f, 0, 0.08f, 0.1f, 0.1f, ca); dbl(0, 1.64f, 0, 0.06f, 0.06f, 0.02f, ca);
        drd(0, 1.2f, 0.43f, 0, 0.9f, 0.43f, 0.012f, dtn(ca, 1.2f));
        dglare(-0.18f, 1.25f, 0.42f, 0.3f, 0.3f, cb);
        for (i = 0; i < 8; i++) dbl(cosf(i * 0.8f) * 0.34f, 1.12f + sinf(i * 1.9f) * 0.3f, sinf(i * 0.8f) * 0.34f, 0.025f, 0.025f, 0.025f, i & 1 ? cc : rgb(250, 220, 90));
        dcracks(0, 1.12f, 0.44f, 0.3f, 0.3f, dm, white, seed);
        break;
    }
    case SH_XTREE: {
        dcy(0, 0, 0, 0.35f, 0.3f, 0.12f, ca); dcy(0, 0.1f, 0, 0.07f, 0.07f, 0.3f, ca);
        dcy(0, 0.25f, 0, 0.7f, 0.12f, 0.8f, cb); dcy(0, 0.85f, 0, 0.55f, 0.08f, 0.7f, dtn(cb, 1.08f)); dcy(0, 1.35f, 0, 0.40f, 0.04f, 0.65f, dtn(cb, 1.15f));
        dbl(0, 2.08f, 0, 0.09f, 0.09f, 0.02f, cc); dbx(0, 1.96f, 0, 0.04f, 0.2f, 0.02f, cc); dbx(0, 2.0f, 0, 0.2f, 0.04f, 0.02f, cc);
        for (i = 0; i < 16; i++) {
            float a = i * 2.4f, y = 0.4f + (i % 8) * 0.19f, r = 0.62f - (y - 0.3f) * 0.25f;
            RGB8 col = i % 3 == 0 ? rgb(220, 40, 50) : i % 3 == 1 ? cc : rgb(60, 130, 230);
            float bl = 0.6f + 0.4f * (0.5f + 0.5f * sinf(t * 4 + i));
            dbl(cosf(a) * r, y, sinf(a) * r, 0.05f, 0.05f, 0.05f, dtn(col, bl + 0.4f));
        }
        for (i = 0; i < 4; i++) dbx(-0.55f + i * 0.35f, 0.0f, 0.55f + (i & 1) * 0.2f, 0.2f, 0.16f, 0.2f, hexc(i * 0x40a020 + 0x802030));
        dcracks(0, 0.7f, 0.5f, 0.35f, 0.5f, dm, dark, seed);
        break;
    }
    case SH_SNOWMAN: {
        dbl(0, 0.40f, 0, 0.46f, 0.40f, 0.46f, cb); dbl(0, 1.08f, 0, 0.34f, 0.32f, 0.34f, cb); dbl(0, 1.58f, 0, 0.25f, 0.24f, 0.25f, cb);
        dbl(-0.09f, 1.64f, 0.22f, 0.03f, 0.03f, 0.02f, ca); dbl(0.09f, 1.64f, 0.22f, 0.03f, 0.03f, 0.02f, ca);
        tube(v3(0, 1.57f, 0.2f), v3(0, 1.54f, 0.52f), 0.045f, 0.004f, cc, 8);
        for (i = 0; i < 4; i++) dbl(sinf(i * 0.5f - 0.7f) * 0.1f, 1.45f - i * 0.0f, 0.2f + cosf(i * 0.5f - 0.7f) * 0.03f, 0.014f, 0.014f, 0.014f, ca);
        dcy(0, 1.76f, 0, 0.22f, 0.22f, 0.03f, ca); dcy(0, 1.78f, 0, 0.14f, 0.14f, 0.22f, ca);
        dcy(0, 1.31f, 0, 0.19f, 0.19f, 0.06f, rgb(200, 40, 50)); dbx(0.12f, 1.0f, 0.17f, 0.07f, 0.3f, 0.03f, rgb(200, 40, 50));
        drd(-0.3f, 1.15f, 0, -0.78f, 1.45f, 0, 0.02f, rgb(110, 76, 44)); drd(0.3f, 1.15f, 0, 0.78f, 1.38f, 0.1f, 0.02f, rgb(110, 76, 44));
        for (i = 0; i < 3; i++) dbl(0, 0.95f + i * 0.17f, 0.32f, 0.03f, 0.03f, 0.02f, ca);
        dcracks(0, 1.0f, 0.33f, 0.3f, 0.4f, dm, rgb(150, 190, 220), seed);
        break;
    }
    case SH_PLANT: {
        dcy(0, 0, 0, 0.22f, 0.34f, 0.5f, ca); dcy(0, 0.5f, 0, 0.36f, 0.36f, 0.05f, dtn(ca, 1.15f)); dcy(0, 0.55f, 0, 0.31f, 0.31f, 0.02f, hexc(D->c));
        drd(0, 0.55f, 0, 0.02f, 1.2f, 0, 0.05f, rgb(100, 72, 44)); drd(0, 0.9f, 0, 0.18f, 1.25f, 0.05f, 0.03f, rgb(100, 72, 44)); drd(0, 0.8f, 0, -0.2f, 1.2f, -0.05f, 0.03f, rgb(100, 72, 44));
        for (i = 0; i < 14; i++) {
            float a = i * 2.4f, h2 = 1.0f + 0.7f * dh(i, 61);
            dbl(cosf(a) * (0.1f + 0.28f * dh(i, 62)), h2, sinf(a) * (0.1f + 0.28f * dh(i, 62)), 0.19f, 0.07f, 0.12f, dtn(cb, 0.8f + 0.5f * dh(i, 63)));
        }
        dcracks(0, 0.25f, 0.3f, 0.2f, 0.2f, dm, dark, seed);
        break;
    }
    case SH_BENCH: {
        for (i = -1; i <= 1; i += 2) {
            dbx(i * 0.62f, 0, 0, 0.06f, 0.45f, 0.5f, ca); drd(i * 0.62f, 0.45f, 0.22f, i * 0.62f, 0.9f, 0.3f, 0.03f, ca); dbx(i * 0.62f, 0.4f, -0.2f, 0.06f, 0.05f, 0.2f, ca);
        }
        for (i = 0; i < 4; i++) dbx(0, 0.45f, -0.18f + i * 0.12f, 1.4f, 0.04f, 0.1f, i & 1 ? cb : dtn(cb, 1.1f));
        for (i = 0; i < 3; i++) dbx(0, 0.62f + i * 0.14f, -0.22f - i * 0.03f, 1.4f, 0.1f, 0.04f, i & 1 ? cb : dtn(cb, 1.1f));
        dcracks(0, 0.5f, 0.3f, 0.6f, 0.2f, dm, dark, seed);
        break;
    }
    }
}
