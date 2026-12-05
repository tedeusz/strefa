/* napisy z atlasu czcionki (zamiast czcionek Windows) */
#include "czcionka.h"

#ifdef _WIN32
#error ten plik jest dla Androida
#endif
__asm__(".section .rodata\n.balign 4\n.globl fontData\nfontData:\n.incbin \"android/czcionka.bin\"\n.text\n");
extern const unsigned char fontData[];

static GLuint fontTex;

static void initFont(void)
{
    glGenTextures(1, &fontTex);
    glBindTexture(GL_TEXTURE_2D, fontTex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_ALPHA, FONT_AW, FONT_AH, 0, GL_ALPHA, GL_UNSIGNED_BYTE, fontData);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

static int fontIndex(int height) { return height >= 40 ? 1 : height <= 18 ? 2 : 0; }

static int textWidth(GLuint font, int height, int weight, const wchar_t *s)
{
    const Glyph *f = FONT[fontIndex(height)];
    float w = 0;
    int i;
    (void)font; (void)weight;
    for (i = 0; s[i]; i++) w += f[s[i] < 384 ? s[i] : '?'].adv;
    return (int)(w + 0.5f);
}

static void textRun(int k, float x, float y, float r, float g, float b, const wchar_t *s)
{
    const Glyph *f = FONT[k];
    float sc = FONT_SCALE[k];
    int i;
    glColor4f(r, g, b, 1);
    glBegin(GL_QUADS);
    for (i = 0; s[i]; i++) {
        const Glyph *c = &f[s[i] < 384 ? s[i] : '?'];
        if (c->w) {
            float x0 = x + c->ox, y0 = y + c->oy, x1 = x0 + c->w / sc, y1 = y0 + c->h / sc;
            float u0 = c->x / (float)FONT_AW, v0 = c->y / (float)FONT_AH, u1 = (c->x + c->w) / (float)FONT_AW, v1 = (c->y + c->h) / (float)FONT_AH;
            glTexCoord2f(u0, v0); glVertex2f(x0, y0);
            glTexCoord2f(u1, v0); glVertex2f(x1, y0);
            glTexCoord2f(u1, v1); glVertex2f(x1, y1);
            glTexCoord2f(u0, v1); glVertex2f(x0, y1);
        }
        x += c->adv;
    }
    glEnd();
}

/* align: 0 lewo, 1 srodek, 2 prawo; y to linia bazowa */
static void text(int big, float x, float y, int align, float r, float g, float b, const wchar_t *s)
{
    int k = big == 2 ? 2 : big ? 1 : 0;
    float w = align ? (float)textWidth(0, big == 2 ? 17 : big ? 44 : 22, 0, s) : 0;
    if (align == 1) x -= w / 2;
    if (align == 2) x -= w;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, fontTex);
    textRun(k, x + 2, y + 2, 0, 0, 0, s);
    textRun(k, x, y, r, g, b, s);
    glDisable(GL_TEXTURE_2D);
}
