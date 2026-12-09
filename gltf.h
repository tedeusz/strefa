/* gltf.h - loader modeli glTF 2.0 (.glb) dla silnika 2.0: siatki, tekstury, szkielet, animacje.
   Tylko R2_BUILD (Windows). Biblioteki: ext/cgltf.h (MIT) i ext/stb_image.h (domena publiczna / MIT).
   Skinning liczony na CPU i rysowany trybem natychmiastowym, tak jak reszta gry.
   Uklad modelu: glTF patrzy w +Z, gra w -Z przy yaw 0, wiec wolajacy obraca model o 180 stopni wokol Y. */
#define CGLTF_IMPLEMENTATION
#include "ext/cgltf.h"
#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_STDIO
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_NO_LINEAR
#define STBI_NO_HDR
#include "ext/stb_image.h"

#ifndef GL_GENERATE_MIPMAP
#define GL_GENERATE_MIPMAP 0x8191
#endif

typedef struct {
    int nv, ni, mat, skin, node;                /* skin: indeks w d->skins albo -1; node: wezel z siatka */
    float *p0, *n0, *uv, *w, *p, *n, *col;      /* bind pose, uv, wagi (4 na wierzcholek), wynik skinningu */
    unsigned short *jt;                         /* 4 stawy na wierzcholek (indeksy w skorze) */
    unsigned *idx;
} GPrim;
typedef struct { float col[4]; unsigned tex; int kind; float rough; } GMat;
typedef struct { int node, path, interp, n, comp; float *t, *v; } GChan;     /* path: 0 przesuniecie, 1 obrot, 2 skala; interp: 0 liniowa, 1 schodek, 2 sześcienna */
typedef struct { char name[48]; float len; int c0, nc; } GClip;
typedef struct {
    cgltf_data *d;
    GPrim *pr; int npr;
    GMat *mat; int nmat;
    GChan *ch; int nch;
    GClip *clip; int nclip;
    float *loc, *locM, *glob; unsigned char *useM;      /* na wezel: TRS (10), macierz, macierz swiat, czy macierz */
    float **jm;                                         /* na skore: macierze stawow (swiat * odwrotna bind) */
    float minY, maxY;                                   /* wysokosc w pozie bazowej */
} GModel;

static void gmMul(const float *a, const float *b, float *o)
{
    float r[16]; int c, k, i;
    for (c = 0; c < 4; c++) for (i = 0; i < 4; i++) {
        float s = 0; for (k = 0; k < 4; k++) s += a[k * 4 + i] * b[c * 4 + k];
        r[c * 4 + i] = s;
    }
    memcpy(o, r, sizeof r);
}
static void gmTRS(const float *l, float *m)
{
    float x = l[3], y = l[4], z = l[5], w = l[6], sx = l[7], sy = l[8], sz = l[9];
    m[0] = (1 - 2 * (y * y + z * z)) * sx; m[1] = 2 * (x * y + z * w) * sx; m[2] = 2 * (x * z - y * w) * sx; m[3] = 0;
    m[4] = 2 * (x * y - z * w) * sy; m[5] = (1 - 2 * (x * x + z * z)) * sy; m[6] = 2 * (y * z + x * w) * sy; m[7] = 0;
    m[8] = 2 * (x * z + y * w) * sz; m[9] = 2 * (y * z - x * w) * sz; m[10] = (1 - 2 * (x * x + y * y)) * sz; m[11] = 0;
    m[12] = l[0]; m[13] = l[1]; m[14] = l[2]; m[15] = 1;
}
static void gmNodeGlobal(GModel *g, int ni, const float *parent)
{
    cgltf_node *n = &g->d->nodes[ni];
    float lm[16]; cgltf_size c;
    if (g->useM[ni]) memcpy(lm, g->locM + ni * 16, sizeof lm); else gmTRS(g->loc + ni * 10, lm);
    gmMul(parent, lm, g->glob + ni * 16);
    for (c = 0; c < n->children_count; c++) gmNodeGlobal(g, (int)(n->children[c] - g->d->nodes), g->glob + ni * 16);
}
static void gmGlobals(GModel *g)
{
    static const float I[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
    cgltf_size i;
    for (i = 0; i < g->d->nodes_count; i++) if (!g->d->nodes[i].parent) gmNodeGlobal(g, (int)i, I);
}
static void gmInvert(const float *m, float *o)       /* odwrotnosc afiniczna 4x4 (bez perspektywy) */
{
    float a = m[0], b = m[4], c = m[8], d = m[1], e = m[5], f = m[9], gg = m[2], h = m[6], i = m[10];
    float det = a * (e * i - f * h) - b * (d * i - f * gg) + c * (d * h - e * gg), id = det != 0 ? 1 / det : 0;
    float r[9];
    r[0] = (e * i - f * h) * id; r[3] = (c * h - b * i) * id; r[6] = (b * f - c * e) * id;
    r[1] = (f * gg - d * i) * id; r[4] = (a * i - c * gg) * id; r[7] = (c * d - a * f) * id;
    r[2] = (d * h - e * gg) * id; r[5] = (b * gg - a * h) * id; r[8] = (a * e - b * d) * id;
    o[0] = r[0]; o[4] = r[3]; o[8] = r[6]; o[1] = r[1]; o[5] = r[4]; o[9] = r[7]; o[2] = r[2]; o[6] = r[5]; o[10] = r[8];
    o[3] = o[7] = o[11] = 0; o[15] = 1;
    o[12] = -(o[0] * m[12] + o[4] * m[13] + o[8] * m[14]);
    o[13] = -(o[1] * m[12] + o[5] * m[13] + o[9] * m[14]);
    o[14] = -(o[2] * m[12] + o[6] * m[13] + o[10] * m[14]);
}
static int gmKindOf(const char *name)                /* rodzaj materialu silnika po nazwie materialu (MakeHuman: skin, eyes, hair...) */
{
    char lo[64]; int i;
    if (!name) return 0;
    for (i = 0; name[i] && i < 63; i++) lo[i] = (char)((name[i] >= 'A' && name[i] <= 'Z') ? name[i] + 32 : name[i]);
    lo[i] = 0;
    if (strstr(lo, "eye") && !strstr(lo, "brow") && !strstr(lo, "lash")) return 4;
    if (strstr(lo, "hair") || strstr(lo, "brow") || strstr(lo, "lash") || strstr(lo, "beard")) return 3;
    if (strstr(lo, "skin") || strstr(lo, "body") || strstr(lo, "head") || strstr(lo, "face")) return 2;
    return 1;
}
static unsigned gmTexture(const cgltf_image *im)
{
    int w, h, comp; unsigned char *px; unsigned id = 0;
    if (!im || !im->buffer_view) return 0;
    px = stbi_load_from_memory(cgltf_buffer_view_data(im->buffer_view), (int)im->buffer_view->size, &w, &h, &comp, 4);
    if (!px) return 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP, 1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    stbi_image_free(px);
    return id;
}

static GModel *gltfLoad(const void *data, size_t size)
{
    cgltf_options o; cgltf_data *d = 0; GModel *g; cgltf_size i, j, k;
    memset(&o, 0, sizeof o);
    if (cgltf_parse(&o, data, size, &d) != cgltf_result_success) return 0;
    if (cgltf_load_buffers(&o, d, 0) != cgltf_result_success) { cgltf_free(d); return 0; }
    g = (GModel *)calloc(1, sizeof *g);
    g->d = d;
    /* materialy */
    g->nmat = (int)d->materials_count + 1;                 /* ostatni: domyslny */
    g->mat = (GMat *)calloc((size_t)g->nmat, sizeof(GMat));
    for (i = 0; i < d->materials_count; i++) {
        const cgltf_material *m = &d->materials[i]; GMat *gm = &g->mat[i];
        gm->col[0] = gm->col[1] = gm->col[2] = gm->col[3] = 1; gm->rough = 0.6f;
        if (m->has_pbr_metallic_roughness) {
            const cgltf_pbr_metallic_roughness *p = &m->pbr_metallic_roughness;
            memcpy(gm->col, p->base_color_factor, sizeof gm->col);
            gm->rough = p->roughness_factor;
            if (p->base_color_texture.texture) gm->tex = gmTexture(p->base_color_texture.texture->image);
        }
        gm->kind = gmKindOf(m->name);
    }
    for (k = 0; k < 4; k++) g->mat[g->nmat - 1].col[k] = 1;
    g->mat[g->nmat - 1].rough = 0.6f; g->mat[g->nmat - 1].kind = 1;
    /* wezly */
    g->loc = (float *)calloc(d->nodes_count * 10 + 1, sizeof(float));
    g->locM = (float *)calloc(d->nodes_count * 16 + 1, sizeof(float));
    g->glob = (float *)calloc(d->nodes_count * 16 + 1, sizeof(float));
    g->useM = (unsigned char *)calloc(d->nodes_count + 1, 1);
    for (i = 0; i < d->nodes_count; i++) {
        const cgltf_node *n = &d->nodes[i]; float *l = g->loc + i * 10;
        l[6] = 1; l[7] = l[8] = l[9] = 1;
        if (n->has_matrix) { memcpy(g->locM + i * 16, n->matrix, 16 * sizeof(float)); g->useM[i] = 1; }
        if (n->has_translation) memcpy(l, n->translation, 3 * sizeof(float));
        if (n->has_rotation) memcpy(l + 3, n->rotation, 4 * sizeof(float));
        if (n->has_scale) memcpy(l + 7, n->scale, 3 * sizeof(float));
    }
    /* siatki */
    for (i = 0; i < d->nodes_count; i++) if (d->nodes[i].mesh) for (j = 0; j < d->nodes[i].mesh->primitives_count; j++)
        if (d->nodes[i].mesh->primitives[j].type == cgltf_primitive_type_triangles) g->npr++;
    g->pr = (GPrim *)calloc((size_t)g->npr + 1, sizeof(GPrim));
    g->npr = 0;
    for (i = 0; i < d->nodes_count; i++) {
        const cgltf_node *n = &d->nodes[i];
        if (!n->mesh) continue;
        for (j = 0; j < n->mesh->primitives_count; j++) {
            const cgltf_primitive *pm = &n->mesh->primitives[j]; GPrim *pr;
            const cgltf_accessor *ap = 0, *an = 0, *au = 0, *aj = 0, *aw = 0, *ac = 0;
            if (pm->type != cgltf_primitive_type_triangles) continue;
            for (k = 0; k < pm->attributes_count; k++) {
                const cgltf_attribute *at = &pm->attributes[k];
                if (at->index != 0) continue;
                if (at->type == cgltf_attribute_type_position) ap = at->data;
                else if (at->type == cgltf_attribute_type_normal) an = at->data;
                else if (at->type == cgltf_attribute_type_texcoord) au = at->data;
                else if (at->type == cgltf_attribute_type_color) ac = at->data;
                else if (at->type == cgltf_attribute_type_joints) aj = at->data;
                else if (at->type == cgltf_attribute_type_weights) aw = at->data;
            }
            if (!ap) continue;
            pr = &g->pr[g->npr++];
            pr->nv = (int)ap->count; pr->node = (int)i;
            pr->mat = pm->material ? (int)(pm->material - d->materials) : g->nmat - 1;
            pr->skin = (n->skin && aj && aw) ? (int)(n->skin - d->skins) : -1;
            pr->p0 = (float *)calloc((size_t)pr->nv * 3, sizeof(float));
            pr->n0 = (float *)calloc((size_t)pr->nv * 3, sizeof(float));
            pr->uv = (float *)calloc((size_t)pr->nv * 2, sizeof(float));
            pr->col = ac ? (float *)calloc((size_t)pr->nv * 3, sizeof(float)) : 0;
            pr->p = (float *)calloc((size_t)pr->nv * 3, sizeof(float));
            pr->n = (float *)calloc((size_t)pr->nv * 3, sizeof(float));
            for (k = 0; k < ap->count; k++) {
                cgltf_accessor_read_float(ap, k, pr->p0 + k * 3, 3);
                if (an) cgltf_accessor_read_float(an, k, pr->n0 + k * 3, 3); else pr->n0[k * 3 + 1] = 1;
                if (au) cgltf_accessor_read_float(au, k, pr->uv + k * 2, 2);
                if (ac) { float c4[4] = { 1, 1, 1, 1 }; cgltf_accessor_read_float(ac, k, c4, 4); memcpy(pr->col + k * 3, c4, 3 * sizeof(float)); }
            }
            if (pr->skin >= 0) {
                pr->jt = (unsigned short *)calloc((size_t)pr->nv * 4, sizeof(unsigned short));
                pr->w = (float *)calloc((size_t)pr->nv * 4, sizeof(float));
                for (k = 0; k < ap->count; k++) {
                    cgltf_uint ju[4] = { 0, 0, 0, 0 }; int q;
                    cgltf_accessor_read_uint(aj, k, ju, 4);
                    cgltf_accessor_read_float(aw, k, pr->w + k * 4, 4);
                    for (q = 0; q < 4; q++) pr->jt[k * 4 + q] = (unsigned short)ju[q];
                }
            }
            if (pm->indices) {
                pr->ni = (int)pm->indices->count;
                pr->idx = (unsigned *)malloc((size_t)pr->ni * sizeof(unsigned));
                for (k = 0; k < pm->indices->count; k++) pr->idx[k] = (unsigned)cgltf_accessor_read_index(pm->indices, k);
            } else {
                pr->ni = pr->nv; pr->idx = (unsigned *)malloc((size_t)pr->ni * sizeof(unsigned));
                for (k = 0; k < (cgltf_size)pr->ni; k++) pr->idx[k] = (unsigned)k;
            }
        }
    }
    /* skory: macierze stawow */
    g->jm = (float **)calloc(d->skins_count + 1, sizeof(float *));
    for (i = 0; i < d->skins_count; i++) g->jm[i] = (float *)calloc((d->skins[i].joints_count + 1) * 16, sizeof(float));
    /* animacje */
    for (i = 0; i < d->animations_count; i++) g->nch += (int)d->animations[i].channels_count;
    g->ch = (GChan *)calloc((size_t)g->nch + 1, sizeof(GChan));
    g->clip = (GClip *)calloc(d->animations_count + 1, sizeof(GClip));
    g->nch = 0; g->nclip = (int)d->animations_count;
    for (i = 0; i < d->animations_count; i++) {
        const cgltf_animation *an = &d->animations[i]; GClip *cl = &g->clip[i];
        snprintf(cl->name, sizeof cl->name, "%s", an->name ? an->name : "");
        cl->c0 = g->nch;
        for (j = 0; j < an->channels_count; j++) {
            const cgltf_animation_channel *c = &an->channels[j]; GChan *gc;
            cgltf_size nin, nout; int comp;
            if (!c->target_node || !c->sampler) continue;
            if (c->target_path != cgltf_animation_path_type_translation && c->target_path != cgltf_animation_path_type_rotation && c->target_path != cgltf_animation_path_type_scale) continue;
            gc = &g->ch[g->nch++];
            gc->node = (int)(c->target_node - d->nodes);
            gc->path = c->target_path == cgltf_animation_path_type_translation ? 0 : c->target_path == cgltf_animation_path_type_rotation ? 1 : 2;
            gc->interp = c->sampler->interpolation == cgltf_interpolation_type_step ? 1 : c->sampler->interpolation == cgltf_interpolation_type_cubic_spline ? 2 : 0;
            comp = gc->path == 1 ? 4 : 3; gc->comp = comp;
            nin = c->sampler->input->count; nout = cgltf_accessor_unpack_floats(c->sampler->output, 0, 0);
            gc->n = (int)nin;
            gc->t = (float *)malloc(nin * sizeof(float));
            gc->v = (float *)malloc(nout * sizeof(float));
            cgltf_accessor_unpack_floats(c->sampler->input, gc->t, nin);
            cgltf_accessor_unpack_floats(c->sampler->output, gc->v, nout);
            if (nin && gc->t[nin - 1] > cl->len) cl->len = gc->t[nin - 1];
            g->useM[gc->node] = 0;                      /* animowany wezel: tylko TRS */
            if (d->nodes[gc->node].has_matrix) {        /* rozloz macierz na TRS (bez scinania) */
                const float *m = d->nodes[gc->node].matrix; float *l = g->loc + gc->node * 10;
                float sx = sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]), sy = sqrtf(m[4] * m[4] + m[5] * m[5] + m[6] * m[6]), sz = sqrtf(m[8] * m[8] + m[9] * m[9] + m[10] * m[10]);
                l[0] = m[12]; l[1] = m[13]; l[2] = m[14]; l[7] = sx; l[8] = sy; l[9] = sz;
                { float r00 = m[0] / sx, r11 = m[5] / sy, r22 = m[10] / sz, tr = r00 + r11 + r22, w = sqrtf(fmaxf(0, 1 + tr)) / 2;
                  float x = sqrtf(fmaxf(0, 1 + r00 - r11 - r22)) / 2, y = sqrtf(fmaxf(0, 1 - r00 + r11 - r22)) / 2, z = sqrtf(fmaxf(0, 1 - r00 - r11 + r22)) / 2;
                  x = copysignf(x, m[6] / sy - m[9] / sz); y = copysignf(y, m[8] / sz - m[2] / sx); z = copysignf(z, m[1] / sx - m[4] / sy);
                  l[3] = x; l[4] = y; l[5] = z; l[6] = w; }
            }
        }
        cl->nc = g->nch - cl->c0;
    }
    gmGlobals(g);
    return g;
}

static void gmSample(const GChan *c, float t, float *out)
{
    int k = 0, i; float f, *a, *b;
    int stride = c->interp == 2 ? c->comp * 3 : c->comp, off = c->interp == 2 ? c->comp : 0;
    if (c->n <= 0) return;
    if (t <= c->t[0] || c->n == 1) { memcpy(out, c->v + off, (size_t)c->comp * sizeof(float)); return; }
    if (t >= c->t[c->n - 1]) { memcpy(out, c->v + (size_t)(c->n - 1) * stride + off, (size_t)c->comp * sizeof(float)); return; }
    while (k + 2 < c->n && c->t[k + 1] <= t) k++;
    a = c->v + (size_t)k * stride + off; b = c->v + (size_t)(k + 1) * stride + off;
    if (c->interp == 1) { memcpy(out, a, (size_t)c->comp * sizeof(float)); return; }
    f = (t - c->t[k]) / (c->t[k + 1] - c->t[k]);
    if (c->path == 1) {                                     /* obrot: nlerp ze znakiem */
        float dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3], s = dot < 0 ? -1.0f : 1.0f, l;
        for (i = 0; i < 4; i++) out[i] = a[i] * (1 - f) + b[i] * s * f;
        l = sqrtf(out[0] * out[0] + out[1] * out[1] + out[2] * out[2] + out[3] * out[3]);
        if (l > 0) for (i = 0; i < 4; i++) out[i] /= l;
    } else for (i = 0; i < c->comp; i++) out[i] = a[i] * (1 - f) + b[i] * f;
}

static int gltfClip(const GModel *g, const char *name)       /* indeks klipu po nazwie (fragment, bez wielkosci liter) albo -1 */
{
    int i;
    for (i = 0; i < g->nclip; i++) {
        const char *a = g->clip[i].name, *b = name; size_t n = strlen(b);
        for (; *a; a++) { size_t q = 0; while (q < n && a[q] && ((a[q] | 32) == (b[q] | 32))) q++; if (q == n) return i; }
    }
    return -1;
}

/* poza: klip (albo -1: poza bazowa) w chwili t sekund, z zapetleniem */
static void gltfPose(GModel *g, int clip, float t)
{
    int i; cgltf_size s;
    if (clip >= 0 && clip < g->nclip) {
        const GClip *cl = &g->clip[clip];
        if (cl->len > 0) { t = fmodf(t, cl->len); if (t < 0) t += cl->len; }
        for (i = cl->c0; i < cl->c0 + cl->nc; i++) {
            const GChan *c = &g->ch[i]; float v[4] = { 0, 0, 0, 1 };
            gmSample(c, t, v);
            memcpy(g->loc + c->node * 10 + (c->path == 0 ? 0 : c->path == 1 ? 3 : 7), v, (size_t)c->comp * sizeof(float));
        }
    }
    gmGlobals(g);
    for (s = 0; s < g->d->skins_count; s++) {
        const cgltf_skin *sk = &g->d->skins[s]; cgltf_size j;
        for (j = 0; j < sk->joints_count; j++) {
            float ib[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
            if (sk->inverse_bind_matrices) cgltf_accessor_read_float(sk->inverse_bind_matrices, j, ib, 16);
            gmMul(g->glob + (sk->joints[j] - g->d->nodes) * 16, ib, g->jm[s] + j * 16);
        }
    }
}

static void gmSkin(GModel *g)
{
    int i, v, q;
    for (i = 0; i < g->npr; i++) {
        GPrim *pr = &g->pr[i];
        if (pr->skin < 0) {                                 /* siatka sztywna: macierz wezla */
            const float *m = g->glob + pr->node * 16;
            for (v = 0; v < pr->nv; v++) {
                const float *p = pr->p0 + v * 3, *n = pr->n0 + v * 3;
                pr->p[v * 3 + 0] = m[0] * p[0] + m[4] * p[1] + m[8] * p[2] + m[12];
                pr->p[v * 3 + 1] = m[1] * p[0] + m[5] * p[1] + m[9] * p[2] + m[13];
                pr->p[v * 3 + 2] = m[2] * p[0] + m[6] * p[1] + m[10] * p[2] + m[14];
                pr->n[v * 3 + 0] = m[0] * n[0] + m[4] * n[1] + m[8] * n[2];
                pr->n[v * 3 + 1] = m[1] * n[0] + m[5] * n[1] + m[9] * n[2];
                pr->n[v * 3 + 2] = m[2] * n[0] + m[6] * n[1] + m[10] * n[2];
            }
            continue;
        }
        for (v = 0; v < pr->nv; v++) {
            const float *p = pr->p0 + v * 3, *n = pr->n0 + v * 3, *w = pr->w + v * 4;
            float ox = 0, oy = 0, oz = 0, nx = 0, ny = 0, nz = 0, sw = 0;
            for (q = 0; q < 4; q++) {
                const float *m = g->jm[pr->skin] + pr->jt[v * 4 + q] * 16;
                if (w[q] <= 0) continue;
                ox += w[q] * (m[0] * p[0] + m[4] * p[1] + m[8] * p[2] + m[12]);
                oy += w[q] * (m[1] * p[0] + m[5] * p[1] + m[9] * p[2] + m[13]);
                oz += w[q] * (m[2] * p[0] + m[6] * p[1] + m[10] * p[2] + m[14]);
                nx += w[q] * (m[0] * n[0] + m[4] * n[1] + m[8] * n[2]);
                ny += w[q] * (m[1] * n[0] + m[5] * n[1] + m[9] * n[2]);
                nz += w[q] * (m[2] * n[0] + m[6] * n[1] + m[10] * n[2]);
                sw += w[q];
            }
            if (sw <= 0) { ox = p[0]; oy = p[1]; oz = p[2]; nx = n[0]; ny = n[1]; nz = n[2]; }
            pr->p[v * 3] = ox; pr->p[v * 3 + 1] = oy; pr->p[v * 3 + 2] = oz;
            pr->n[v * 3] = nx; pr->n[v * 3 + 1] = ny; pr->n[v * 3 + 2] = nz;
        }
    }
}

/* wymiar pionowy w pozie bazowej, do skalowania modelu do wzrostu postaci */
static void gltfMeasure(GModel *g)
{
    int i, v; float lo = 1e9f, hi = -1e9f;
    gltfPose(g, -1, 0); gmSkin(g);
    for (i = 0; i < g->npr; i++) for (v = 0; v < g->pr[i].nv; v++) { float y = g->pr[i].p[v * 3 + 1]; if (y < lo) lo = y; if (y > hi) hi = y; }
    g->minY = lo; g->maxY = hi;
}

static float gmKindCol[8][3]; static int gmKindColOn[8];      /* nadpisanie koloru materialu per rodzaj (0..1, jak glColor w grze) */
static void gltfKindColor(int kind, float r, float g, float b) { gmKindCol[kind][0] = r; gmKindCol[kind][1] = g; gmKindCol[kind][2] = b; gmKindColOn[kind] = 1; }
static void gltfKindColorOff(void) { memset(gmKindColOn, 0, sizeof gmKindColOn); }
static float gmSrgb(float c) { return powf(c < 0 ? 0 : c, 1.0f / 2.2f); }

/* rysuje model w aktualnej pozie; wolajacy ustawil macierz (pozycja, obrot, skala) */
static void gltfDraw(GModel *g)
{
    int i, t, lastMat = -1;
    gmSkin(g);
    for (i = 0; i < g->npr; i++) {
        const GPrim *pr = &g->pr[i]; const GMat *m = &g->mat[pr->mat];
        if (pr->mat != lastMat) {
            r2Kind(m->kind);
            r2Mat(m->rough, 0, 0);
            if (gmKindColOn[m->kind & 7]) { glDisable(GL_TEXTURE_2D); glColor3fv(gmKindCol[m->kind & 7]); }
            else if (m->tex) { glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, m->tex); glColor4f(1, 1, 1, 1); }
            else { glDisable(GL_TEXTURE_2D); glColor3f(gmSrgb(m->col[0]), gmSrgb(m->col[1]), gmSrgb(m->col[2])); }
            lastMat = pr->mat;
        }
        glBegin(GL_TRIANGLES);
        for (t = 0; t < pr->ni; t++) {
            unsigned v = pr->idx[t];
            glNormal3fv(pr->n + v * 3);
            glTexCoord2fv(pr->uv + v * 2);
            glVertex3fv(pr->p + v * 3);
        }
        glEnd();
    }
    glDisable(GL_TEXTURE_2D);
    r2KindCur = 0; r2Mat(1.0f, 0.0f, 0);
}

static void gltfFree(GModel *g)
{
    int i; cgltf_size s;
    if (!g) return;
    for (i = 0; i < g->npr; i++) { GPrim *p = &g->pr[i]; free(p->p0); free(p->n0); free(p->uv); free(p->col); free(p->w); free(p->p); free(p->n); free(p->jt); free(p->idx); }
    for (i = 0; i < g->nch; i++) { free(g->ch[i].t); free(g->ch[i].v); }
    for (i = 0; i < g->nmat; i++) if (g->mat[i].tex) glDeleteTextures(1, &g->mat[i].tex);
    for (s = 0; s < g->d->skins_count; s++) free(g->jm[s]);
    free(g->jm); free(g->pr); free(g->mat); free(g->ch); free(g->clip); free(g->loc); free(g->locM); free(g->glob); free(g->useM);
    cgltf_free(g->d); free(g);
}

/* Glowa z MakeHuman (glTF z Blendera: skin + eyes) wypieczona do ukladu glowy gry: oczy skladaja sie do HEAD_Y + 0.0134, czubek glowy do HEAD_Y + 0.19,
   twarz w -Z (glTF patrzy w +Z, wiec obrot o 180 stopni). Siatki stale, bez szkieletu. Wspolrzedne po wypieczeniu sa takie same jak w twarz.h,
   dlatego shader skory (vObj) i oka (texcoord = kierunek lokalny) dzialaja bez zmian. */
static void gltfBakeHead(GModel *g, float headY, float sxk)
{
    int i, v; float ex = 0, ey = 0, ez = 0, ymax = -1e9f, cnt = 0, s, sx, Z0 = -0.129f, Y0 = headY + 0.0134f;
    gltfPose(g, -1, 0); gmSkin(g);
    for (i = 0; i < g->npr; i++) {                               /* poza bazowa -> wspolrzedne swiata, wezly na jednostke */
        GPrim *pr = &g->pr[i];
        memcpy(pr->p0, pr->p, (size_t)pr->nv * 3 * sizeof(float)); memcpy(pr->n0, pr->n, (size_t)pr->nv * 3 * sizeof(float));
        pr->skin = -1; pr->node = (int)g->d->nodes_count;
    }
    { static const float I[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 }; g->glob = (float *)realloc(g->glob, (g->d->nodes_count + 1) * 16 * sizeof(float)); memcpy(g->glob + g->d->nodes_count * 16, I, sizeof I); }
    for (i = 0; i < g->npr; i++) if (g->mat[g->pr[i].mat].kind == 4) for (v = 0; v < g->pr[i].nv; v++) { ex += g->pr[i].p0[v * 3]; ey += g->pr[i].p0[v * 3 + 1]; ez += g->pr[i].p0[v * 3 + 2]; cnt++; }
    if (cnt > 0) { ex /= cnt; ey /= cnt; ez /= cnt; }
    for (i = 0; i < g->npr; i++) if (g->mat[g->pr[i].mat].kind != 4) for (v = 0; v < g->pr[i].nv; v++) if (g->pr[i].p0[v * 3 + 1] > ymax) ymax = g->pr[i].p0[v * 3 + 1];
    s = 0.1766f / (ymax - ey); sx = s * sxk;
    for (i = 0; i < g->npr; i++) {
        GPrim *pr = &g->pr[i];
        for (v = 0; v < pr->nv; v++) {
            float *p = pr->p0 + v * 3, *n = pr->n0 + v * 3, l;
            p[0] = -(p[0] - ex) * sx; p[1] = (p[1] - ey) * s + Y0; p[2] = -(p[2] - ez) * s + Z0;
            n[0] = -n[0] / sx; n[1] = n[1] / s; n[2] = -n[2] / s;
            l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]); if (l > 0) { n[0] /= l; n[1] /= l; n[2] /= l; }
        }
        if (g->mat[pr->mat].kind == 4) {                             /* oczy: texcoord = kierunek lokalny z osia -Z do przodu, osobno dla kazdego oka */
            float cx[2] = { 0, 0 }, cy[2] = { 0, 0 }, cz[2] = { 0, 0 }, rr[2] = { 0, 0 }; int nn[2] = { 0, 0 };
            for (v = 0; v < pr->nv; v++) { int k = pr->p0[v * 3] > 0; cx[k] += pr->p0[v * 3]; cy[k] += pr->p0[v * 3 + 1]; cz[k] += pr->p0[v * 3 + 2]; nn[k]++; }
            for (v = 0; v < 2; v++) if (nn[v]) { cx[v] /= nn[v]; cy[v] /= nn[v]; cz[v] /= nn[v]; }
            for (v = 0; v < pr->nv; v++) { int k = pr->p0[v * 3] > 0; float dx = pr->p0[v * 3] - cx[k], dy = pr->p0[v * 3 + 1] - cy[k], dz = pr->p0[v * 3 + 2] - cz[k], d = sqrtf(dx * dx + dy * dy + dz * dz); if (d > rr[k]) rr[k] = d; }
            for (v = 0; v < pr->nv; v++) {
                int k = pr->p0[v * 3] > 0; float dx = pr->p0[v * 3] - cx[k], dy = pr->p0[v * 3 + 1] - cy[k];
                pr->uv[v * 2] = rr[k] > 0 ? dx / rr[k] : 0; pr->uv[v * 2 + 1] = rr[k] > 0 ? dy / rr[k] : 0;
            }
        }
    }
    gmSkin(g);
}
