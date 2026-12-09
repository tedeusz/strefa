/* OpenGL ES 1.1 nie ma glBegin/glEnd ani list wyswietlania, wiec udajemy je tutaj.
   Teksturowanie jest zawsze wlaczone, a "bez tekstury" to biala tekstura 1x1
   (na emulatorze Androida glDisable(GL_TEXTURE_2D) nie dzialalo i prostokaty dostawaly litery).
   Macierz modelu liczona jest na procesorze, a wierzcholki zbierane w duze paczki
   i wysylane dopiero, gdy zmienia sie stan (tekstura, przezroczystosc, rzutowanie).
   Lista wyswietlania to bufor wierzcholkow w pamieci karty.
   Argumenty glViewport i glScissor sa w "pikselach gry" i skalowane przez sgScale. */

#ifdef __ANDROID__
#define SG_ES 1
#endif

#ifdef SG_ES
#define sg_frustum(l, r, b, t, n, f) glFrustumf((float)(l), (float)(r), (float)(b), (float)(t), (float)(n), (float)(f))
#define sg_ortho(l, r, b, t, n, f) glOrthof((float)(l), (float)(r), (float)(b), (float)(t), (float)(n), (float)(f))
#else
#define sg_frustum glFrustum
#define sg_ortho glOrtho
#endif

#ifndef GL_QUADS
#define GL_QUADS 0x0007
#endif
#ifndef GL_QUAD_STRIP
#define GL_QUAD_STRIP 0x0008
#endif
#ifndef GL_POLYGON
#define GL_POLYGON 0x0009
#endif
#ifndef GL_COMPILE
#define GL_COMPILE 0x1300
#endif

typedef struct { float x, y, z, u, v; unsigned char c[4]; } SgVert;
typedef struct { SgVert *v; int n, cap; } SgBuf;
typedef struct { int lines, texOn, blend, depthMask; GLuint tex; int first, count; } SgSeg;
typedef struct { SgSeg *seg; int nseg, capseg; GLuint vbo; } SgList;

static float sgScale = 1.0f;                 /* pikseli ekranu na piksel gry */
static float sgMat[64][16];
static int sgDepth, sgModelMode = 1;
static SgBuf sgBatch, sgPrim, sgRec;
static int sgPrimMode, sgBatchLines;
static float sgU, sgV;
static unsigned char sgColor[4] = { 255, 255, 255, 255 };
static int sgTexOn, sgBlend, sgDepthMaskOn = 1;
static GLuint sgTex, sgWhite;
#define SG_LISTS 1024                        /* swiat 1, portrety 2*48*4, miniatury map 48, zapas */
static SgList sgLists[SG_LISTS];
static int sgNext = 1, sgRecording;
static float sgSaved[16];
static long sgDrawCalls, sgVertices;         /* do pomiarow */

#if defined(SG_DEBUG) && defined(__ANDROID__)
#include <android/log.h>
static void sgCheck(const char *where)
{
    static int left = 20;
    GLenum e = glGetError();
    if (e && left > 0) { left--; __android_log_print(ANDROID_LOG_ERROR, "Strefa", "BLAD GL 0x%x po %s", e, where); }
}
#else
#define sgCheck(where) ((void)0)
#endif

/* tekstura, ktora ma byc teraz widoczna dla karty */
static void sgBind(int on, GLuint tex) { glBindTexture(GL_TEXTURE_2D, on ? tex : sgWhite); sgCheck("glBindTexture"); }

static void sgPush(SgBuf *b, const SgVert *v)
{
    if (b->n == b->cap) {
        b->cap = b->cap ? b->cap * 2 : 4096;
        b->v = (SgVert *)realloc(b->v, (size_t)b->cap * sizeof(SgVert));
    }
    b->v[b->n++] = *v;
}

static void sgPointers(const SgVert *base)
{
    const char *p = (const char *)base;
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glVertexPointer(3, GL_FLOAT, sizeof(SgVert), p);
    glTexCoordPointer(2, GL_FLOAT, sizeof(SgVert), p + 3 * sizeof(float));
    glColorPointer(4, GL_UNSIGNED_BYTE, sizeof(SgVert), p + 5 * sizeof(float));
}

static void sgFlush(void)
{
    if (!sgBatch.n || sgRecording) return;
    sgPointers(sgBatch.v);
    glDrawArrays(sgBatchLines ? GL_LINES : GL_TRIANGLES, 0, sgBatch.n);
    sgCheck("glDrawArrays (paczka)");
    sgDrawCalls++;
    sgVertices += sgBatch.n;
    sgBatch.n = 0;
}

static void sgIdentityM(float *m)
{
    int i;
    for (i = 0; i < 16; i++) m[i] = i % 5 == 0 ? 1.0f : 0.0f;
}

/* m = m * r (macierze kolumnowe jak w OpenGL) */
static void sgMul(float *m, const float *r)
{
    float o[16];
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            o[j * 4 + i] = m[i] * r[j * 4] + m[4 + i] * r[j * 4 + 1] + m[8 + i] * r[j * 4 + 2] + m[12 + i] * r[j * 4 + 3];
    memcpy(m, o, sizeof(o));
}

static void sgInit(void)
{
    static const unsigned char white[4] = { 255, 255, 255, 255 };
    sgCheck("start");
    glGenTextures(1, &sgWhite);
    glBindTexture(GL_TEXTURE_2D, sgWhite);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glEnable(GL_TEXTURE_2D);
    sgCheck("biala tekstura");
    sgDepth = 0;
    sgModelMode = 1;
    sgIdentityM(sgMat[0]);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

static void sg_MatrixMode(GLenum mode)
{
    sgCheck("przed glMatrixMode");
    sgModelMode = mode == GL_MODELVIEW;
    if (!sgModelMode) { sgFlush(); glMatrixMode(GL_PROJECTION); }
    else glMatrixMode(GL_MODELVIEW);
}
static void sg_LoadIdentity(void)
{
    if (sgModelMode) sgIdentityM(sgMat[sgDepth]);
    else { sgFlush(); glLoadIdentity(); }
}
static void sg_PushMatrix(void)
{
    if (sgModelMode && sgDepth < 63) { memcpy(sgMat[sgDepth + 1], sgMat[sgDepth], sizeof(sgMat[0])); sgDepth++; }
}
static void sg_PopMatrix(void) { if (sgModelMode && sgDepth > 0) sgDepth--; }
static void sg_Translatef(float x, float y, float z)
{
    float *m = sgMat[sgDepth];
    int i;
    for (i = 0; i < 4; i++) m[12 + i] += m[i] * x + m[4 + i] * y + m[8 + i] * z;
}
static void sg_Scalef(float x, float y, float z)
{
    float *m = sgMat[sgDepth];
    int i;
    for (i = 0; i < 4; i++) { m[i] *= x; m[4 + i] *= y; m[8 + i] *= z; }
}
static void sg_Rotatef(float deg, float x, float y, float z)
{
    float a = deg * 3.14159265358979f / 180.0f, c = cosf(a), s = sinf(a), l = sqrtf(x * x + y * y + z * z), r[16];
    if (l < 1e-8f) return;
    x /= l; y /= l; z /= l;
    sgIdentityM(r);
    r[0] = x * x * (1 - c) + c;     r[4] = x * y * (1 - c) - z * s; r[8] = x * z * (1 - c) + y * s;
    r[1] = y * x * (1 - c) + z * s; r[5] = y * y * (1 - c) + c;     r[9] = y * z * (1 - c) - x * s;
    r[2] = x * z * (1 - c) - y * s; r[6] = y * z * (1 - c) + x * s; r[10] = z * z * (1 - c) + c;
    sgMul(sgMat[sgDepth], r);
}
static void sg_Frustum(double l, double r, double b, double t, double n, double f) { sgFlush(); sg_frustum(l, r, b, t, n, f); }
static void sg_Ortho(double l, double r, double b, double t, double n, double f) { sgFlush(); sg_ortho(l, r, b, t, n, f); }

static unsigned char sgByte(float v) { return v <= 0 ? 0 : v >= 1 ? 255 : (unsigned char)(v * 255.0f + 0.5f); }
static void sg_Color4f(float r, float g, float b, float a)
{
    sgColor[0] = sgByte(r); sgColor[1] = sgByte(g); sgColor[2] = sgByte(b); sgColor[3] = sgByte(a);
}
static void sg_Color3f(float r, float g, float b) { sg_Color4f(r, g, b, 1.0f); }
static void sg_TexCoord2f(float u, float v) { sgU = u; sgV = v; }
static void sg_Vertex3f(float x, float y, float z)
{
    const float *m = sgMat[sgDepth];
    SgVert o;
    o.x = m[0] * x + m[4] * y + m[8] * z + m[12];
    o.y = m[1] * x + m[5] * y + m[9] * z + m[13];
    o.z = m[2] * x + m[6] * y + m[10] * z + m[14];
    o.u = sgU; o.v = sgV;
    memcpy(o.c, sgColor, 4);
    sgPush(&sgPrim, &o);
}
static void sg_Vertex2f(float x, float y) { sg_Vertex3f(x, y, 0); }
static void sg_Begin(GLenum mode) { sgPrimMode = (int)mode; sgPrim.n = 0; }

/* zaczyna (albo przedluza) kawalek listy o biezacym stanie */
static void sgSegment(int lines)
{
    SgList *l = &sgLists[sgRecording];
    SgSeg *s = l->nseg ? &l->seg[l->nseg - 1] : NULL;
    if (s && s->lines == lines && s->texOn == sgTexOn && (!sgTexOn || s->tex == sgTex) && s->blend == sgBlend && s->depthMask == sgDepthMaskOn) return;
    if (l->nseg == l->capseg) {
        l->capseg = l->capseg ? l->capseg * 2 : 256;
        l->seg = (SgSeg *)realloc(l->seg, (size_t)l->capseg * sizeof(SgSeg));
    }
    s = &l->seg[l->nseg++];
    s->lines = lines; s->texOn = sgTexOn; s->tex = sgTex; s->blend = sgBlend; s->depthMask = sgDepthMaskOn;
    s->first = sgRec.n; s->count = 0;
}

static void sgOut(int lines, int a)
{
    if (sgRecording) {
        sgPush(&sgRec, &sgPrim.v[a]);
        sgLists[sgRecording].seg[sgLists[sgRecording].nseg - 1].count++;
    } else sgPush(&sgBatch, &sgPrim.v[a]);
    (void)lines;
}

static void sg_End(void)
{
    int n = sgPrim.n, i, lines = sgPrimMode == GL_LINES || sgPrimMode == GL_LINE_LOOP;
    if (n < 2) return;
    if (sgRecording) sgSegment(lines);
    else {
        if (sgBatch.n && (sgBatchLines != lines || sgBatch.n > 30000)) sgFlush();
        sgBatchLines = lines;
    }
#define SG_TRI(a, b, c) do { sgOut(0, a); sgOut(0, b); sgOut(0, c); } while (0)
    switch (sgPrimMode) {
    case GL_TRIANGLES: for (i = 0; i + 2 < n; i += 3) SG_TRI(i, i + 1, i + 2); break;
    case GL_QUADS: for (i = 0; i + 3 < n; i += 4) { SG_TRI(i, i + 1, i + 2); SG_TRI(i, i + 2, i + 3); } break;
    case GL_QUAD_STRIP: for (i = 0; i + 3 < n; i += 2) { SG_TRI(i, i + 1, i + 3); SG_TRI(i, i + 3, i + 2); } break;
    case GL_TRIANGLE_STRIP: for (i = 0; i + 2 < n; i++) { if (i & 1) SG_TRI(i + 1, i, i + 2); else SG_TRI(i, i + 1, i + 2); } break;
    case GL_TRIANGLE_FAN: case GL_POLYGON: for (i = 1; i + 1 < n; i++) SG_TRI(0, i, i + 1); break;
    case GL_LINES: for (i = 0; i + 1 < n; i += 2) { sgOut(1, i); sgOut(1, i + 1); } break;
    case GL_LINE_LOOP: for (i = 0; i < n; i++) { sgOut(1, i); sgOut(1, (i + 1) % n); } break;
    default: break;
    }
#undef SG_TRI
}

static void sgApply(int cap, int on) { if (on) glEnable((GLenum)cap); else glDisable((GLenum)cap); sgCheck("glEnable/glDisable"); }
static void sg_Enable(GLenum cap)
{
    if (cap == GL_TEXTURE_2D) {
        if (sgTexOn) return;
        sgFlush();
        sgTexOn = 1;
        if (!sgRecording) sgBind(1, sgTex);
        return;
    }
    if (cap == GL_BLEND) { if (sgBlend) return; sgFlush(); sgBlend = 1; }
    else sgFlush();
    if (!sgRecording) sgApply((int)cap, 1);
}
static void sg_Disable(GLenum cap)
{
    if (cap == GL_TEXTURE_2D) {
        if (!sgTexOn) return;
        sgFlush();
        sgTexOn = 0;
        if (!sgRecording) sgBind(0, 0);
        return;
    }
    if (cap == GL_BLEND) { if (!sgBlend) return; sgFlush(); sgBlend = 0; }
    else sgFlush();
    if (!sgRecording) sgApply((int)cap, 0);
}
static void sg_BindTexture(GLenum target, GLuint tex)
{
    (void)target;
    if (tex != sgTex && sgTexOn) sgFlush();
    sgTex = tex;
    if (!sgRecording && sgTexOn) sgBind(1, tex);
}
static void sg_DepthMask(GLboolean on)
{
    if ((on != 0) != sgDepthMaskOn) sgFlush();
    sgDepthMaskOn = on != 0;
    if (!sgRecording) glDepthMask(on);
}
static void sg_BlendFunc(GLenum s, GLenum d) { sgFlush(); glBlendFunc(s, d); }
static void sg_LineWidth(float w) { sgFlush(); glLineWidth(w * sgScale); sgCheck("glLineWidth"); }
static void sg_PolygonOffset(float a, float b) { sgFlush(); glPolygonOffset(a, b); sgCheck("glPolygonOffset"); }
static void sg_Viewport(int x, int y, int w, int h)
{
    sgFlush();
    sgCheck("przed glViewport");
    glViewport((int)(x * sgScale + 0.5f), (int)(y * sgScale + 0.5f), (int)(w * sgScale + 0.5f), (int)(h * sgScale + 0.5f));
    sgCheck("glViewport");
}
static void sg_Scissor(int x, int y, int w, int h)
{
    sgFlush();
    sgCheck("przed glScissor");
    glScissor((int)(x * sgScale + 0.5f), (int)(y * sgScale + 0.5f), (int)(w * sgScale + 0.5f), (int)(h * sgScale + 0.5f));
    sgCheck("glScissor");
}
static void sg_Clear(GLbitfield mask)
{
    sgFlush();
    sgCheck("przed glClear");
    glClear(mask);
#ifdef SG_DEBUG
    sgCheck("glClear");
#endif
}
static void sg_TexImage2D(GLenum t, int level, int ifmt, int w, int h, int border, GLenum fmt, GLenum type, const void *px)
{
    sgFlush();
    sgBind(1, sgTex);
    glTexImage2D(t, level, ifmt, w, h, border, fmt, type, px);
    sgCheck("glTexImage2D");
    sgBind(sgTexOn, sgTex);
}
static void sg_TexParameteri(GLenum t, GLenum p, int v)
{
    sgFlush();
    sgBind(1, sgTex);
    glTexParameteri(t, p, v);
    sgCheck("glTexParameteri");
    sgBind(sgTexOn, sgTex);
}
static void sg_DeleteTextures(int n, const GLuint *ids) { sgFlush(); glDeleteTextures(n, ids); }

static GLuint sg_GenLists(int n) { GLuint id = (GLuint)sgNext; sgNext += n; return id; }
static void sg_DeleteLists(GLuint id, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        GLuint k = id + (GLuint)i;
        if (k < 1 || k >= SG_LISTS) continue;
        if (sgLists[k].vbo) { glDeleteBuffers(1, &sgLists[k].vbo); sgLists[k].vbo = 0; }
        sgLists[k].nseg = 0;
    }
}

static void sg_NewList(GLuint id, GLenum mode)
{
    (void)mode;
    if (id < 1 || id >= SG_LISTS) return;
    sgFlush();
    sgRecording = (int)id;
    sgLists[id].nseg = 0;
    sgRec.n = 0;
    memcpy(sgSaved, sgMat[sgDepth], sizeof(sgSaved));
    sgIdentityM(sgMat[sgDepth]);
}

static void sg_EndList(void)
{
    SgList *l;
    if (!sgRecording) return;
    l = &sgLists[sgRecording];
    if (!l->vbo) glGenBuffers(1, &l->vbo);
    glBindBuffer(GL_ARRAY_BUFFER, l->vbo);
    glBufferData(GL_ARRAY_BUFFER, (long)(sgRec.n * (int)sizeof(SgVert)), sgRec.v, GL_STATIC_DRAW);
    sgCheck("glBufferData");
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    free(sgRec.v);
    sgRec.v = NULL; sgRec.n = sgRec.cap = 0;
    memcpy(sgMat[sgDepth], sgSaved, sizeof(sgSaved));
    sgRecording = 0;
    /* stan karty z powrotem zgodny z tym, co zapamietalismy */
    sgApply(GL_BLEND, sgBlend);
    glDepthMask((GLboolean)sgDepthMaskOn);
    sgBind(sgTexOn, sgTex);
}

static void sg_CallList(GLuint id)
{
    SgList *l;
    int i;
    if (id < 1 || id >= SG_LISTS) return;
    l = &sgLists[id];
    if (!l->vbo) return;
    sgFlush();
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(sgMat[sgDepth]);
    glBindBuffer(GL_ARRAY_BUFFER, l->vbo);
    sgPointers((const SgVert *)0);
    for (i = 0; i < l->nseg; i++) {
        const SgSeg *s = &l->seg[i];
        if (!s->count) continue;
        sgApply(GL_BLEND, s->blend);
        glDepthMask((GLboolean)s->depthMask);
        sgBind(s->texOn, s->tex);
        glDrawArrays(s->lines ? GL_LINES : GL_TRIANGLES, s->first, s->count);
        sgCheck("glDrawArrays (lista)");
        sgDrawCalls++;
        sgVertices += s->count;
        sgTexOn = s->texOn; sgBlend = s->blend; sgDepthMaskOn = s->depthMask;
        if (s->texOn) sgTex = s->tex;
    }
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glLoadIdentity();
    if (!sgModelMode) glMatrixMode(GL_PROJECTION);
}

#define glMatrixMode sg_MatrixMode
#define glLoadIdentity sg_LoadIdentity
#define glPushMatrix sg_PushMatrix
#define glPopMatrix sg_PopMatrix
#define glTranslatef sg_Translatef
#define glScalef sg_Scalef
#define glRotatef sg_Rotatef
#define glFrustum sg_Frustum
#define glOrtho sg_Ortho
#define glColor3f sg_Color3f
#define glColor4f sg_Color4f
#define glTexCoord2f sg_TexCoord2f
#define glVertex3f sg_Vertex3f
#define glVertex2f sg_Vertex2f
#define glBegin sg_Begin
#define glEnd sg_End
#define glEnable sg_Enable
#define glDisable sg_Disable
#define glBindTexture sg_BindTexture
#define glDepthMask sg_DepthMask
#define glBlendFunc sg_BlendFunc
#define glLineWidth sg_LineWidth
#define glPolygonOffset sg_PolygonOffset
#define glViewport sg_Viewport
#define glScissor sg_Scissor
#define glClear sg_Clear
#define glTexImage2D sg_TexImage2D
#define glTexParameteri sg_TexParameteri
#define glDeleteTextures sg_DeleteTextures
#define glGenLists sg_GenLists
#define glDeleteLists sg_DeleteLists
#define glNewList sg_NewList
#define glEndList sg_EndList
#define glCallList sg_CallList
