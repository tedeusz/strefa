/* bron3d.h - modele broni z Blendera (tools/modele/bron*.py -> bron3d.glb, wbudowany w exe) dla silnika 2.0.
 * Kazda bron to obiekty "NAZWA.czesc": body (stala), mag (magazynek: spada o magDrop), slide (zamek / zamek: cofa sie o slide),
 * fore (pompka strzelby: slide * 2.2). Uklad jak w drawGun: -z do przodu, +y w gore, metry. Punkty chwytu (wylot, dlonie) zostaja z kodu
 * starych modeli: liczy je sucha proba drawGunOld (gunDry), wiec dlonie i blysk wylotowy sa tam, gdzie byly.
 * Gdy modelu brak albo silnik 2.0 nie rysuje sceny, rysuje sie stary model z brył. */
#ifdef R2_BUILD
extern const unsigned char bron3dData[], bron3dEnd[];

typedef struct { int nv; float *p, *n; float c[3], rough; } B3Run;
enum { B3_BODY, B3_MAG, B3_SLIDE, B3_FORE, B3_NPART };
typedef struct { B3Run *run; int nrun; } B3Part;
typedef struct { B3Part part[B3_NPART]; int ok, poseOk; } B3Weapon;
static B3Weapon b3w[W_COUNT];
static int b3Loaded;

static const struct { const char *key; int w; } B3KEYS[] = {
    { "KNIFE", W_KNIFE }, { "GLOCK", W_GLOCK }, { "USP", W_USP }, { "P228", W_P228 }, { "DEAGLE", W_DEAGLE }, { "FIVESEVEN", W_FIVESEVEN }, { "ELITE", W_ELITE },
    { "M3", W_M3 }, { "XM1014", W_XM1014 }, { "MAC10", W_MAC10 }, { "TMP", W_TMP }, { "MP5", W_MP5 }, { "UMP45", W_UMP45 }, { "P90", W_P90 },
    { "GALIL", W_GALIL }, { "FAMAS", W_FAMAS }, { "SCOUT", W_SCOUT }, { "AK", W_AK }, { "M4A1", W_M4A1 }, { "SG552", W_SG552 }, { "AUG", W_AUG },
    { "AWP", W_AWP }, { "G3SG1", W_G3SG1 }, { "SG550", W_SG550 }, { "M249", W_M249 }, { "HE", W_HE }, { "FLASH", W_FLASH }, { "SMOKE", W_SMOKE }, { "BOMB", W_BOMB },
};

static void b3Init(void)
{
    GModel *g; int i, k, v;
    if (b3Loaded) return;
    b3Loaded = 1;
    g = gltfLoad(bron3dData, (size_t)(bron3dEnd - bron3dData));
    if (!g) return;
    gltfPose(g, -1, 0); gmSkin(g);
    for (i = 0; i < g->npr; i++) {
        const GPrim *pr = &g->pr[i]; const GMat *m = &g->mat[pr->mat];
        const char *nm = g->d->nodes[pr->node].name, *dot = nm ? strchr(nm, '.') : 0;
        char key[24]; int w = -1, part = B3_BODY; B3Weapon *bw; B3Part *bp; B3Run *r;
        if (!dot || (size_t)(dot - nm) >= sizeof key) continue;
        memcpy(key, nm, (size_t)(dot - nm)); key[dot - nm] = 0;
        for (k = 0; k < (int)(sizeof B3KEYS / sizeof B3KEYS[0]); k++) if (!strcmp(B3KEYS[k].key, key)) w = B3KEYS[k].w;
        if (w < 0) continue;
        if (!strcmp(dot + 1, "mag")) part = B3_MAG;
        else if (!strcmp(dot + 1, "slide") || !strcmp(dot + 1, "bolt")) part = B3_SLIDE;
        else if (!strcmp(dot + 1, "fore")) part = B3_FORE;
        bw = &b3w[w]; bp = &bw->part[part];
        bp->run = (B3Run *)realloc(bp->run, (size_t)(bp->nrun + 1) * sizeof(B3Run));
        r = &bp->run[bp->nrun++];
        r->nv = pr->ni; r->p = (float *)malloc((size_t)pr->ni * 3 * sizeof(float)); r->n = (float *)malloc((size_t)pr->ni * 3 * sizeof(float));
        for (k = 0; k < pr->ni; k++) {
            v = (int)pr->idx[k];
            r->p[k * 3] = -pr->p[v * 3]; r->p[k * 3 + 1] = pr->p[v * 3 + 1]; r->p[k * 3 + 2] = -pr->p[v * 3 + 2];      /* glTF patrzy w +Z: obrot o 180 stopni wokol Y */
            r->n[k * 3] = -pr->n[v * 3]; r->n[k * 3 + 1] = pr->n[v * 3 + 1]; r->n[k * 3 + 2] = -pr->n[v * 3 + 2];
        }
        for (k = 0; k < 3; k++) r->c[k] = gmSrgb(m->col[k]);
        r->rough = m->rough;
        bw->ok = 1;
    }
    gltfFree(g);
}

static int b3Has(int w) { b3Init(); return w >= 0 && w < W_COUNT && b3w[w].ok; }

static void b3DrawPart(const B3Part *bp)
{
    int i;
    for (i = 0; i < bp->nrun; i++) {
        const B3Run *r = &bp->run[i];
        r2Kind(1); r2Mat(r->rough, 0, 0);
        glDisable(GL_TEXTURE_2D);
        glColor3f(r->c[0], r->c[1], r->c[2]);
        glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_NORMAL_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0, r->p); glNormalPointer(GL_FLOAT, 0, r->n);
        glDrawArrays(GL_TRIANGLES, 0, r->nv);
        glDisableClientState(GL_NORMAL_ARRAY); glDisableClientState(GL_VERTEX_ARRAY);
    }
    r2KindCur = 0; r2Mat(1.0f, 0.0f, 0);
}

static void b3Draw(int w, float magDrop, float slide)
{
    const B3Weapon *bw = &b3w[w];
    b3DrawPart(&bw->part[B3_BODY]);
    if (magDrop < 0.5f && bw->part[B3_MAG].nrun) {
        glPushMatrix(); glTranslatef(0, w == W_P90 ? magDrop * 0.3f : -magDrop, 0); b3DrawPart(&bw->part[B3_MAG]); glPopMatrix();
    }
    if (bw->part[B3_SLIDE].nrun) { glPushMatrix(); glTranslatef(0, 0, slide); b3DrawPart(&bw->part[B3_SLIDE]); glPopMatrix(); }
    if (bw->part[B3_FORE].nrun) { glPushMatrix(); glTranslatef(0, 0, slide * 2.2f); b3DrawPart(&bw->part[B3_FORE]); glPopMatrix(); }
}
#endif
