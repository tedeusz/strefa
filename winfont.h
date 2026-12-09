/* napisy: czcionki systemu Windows */
static GLuint makeFont(int height, int weight)
{
    HFONT f = CreateFontW(-height, 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                          NONANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, L"Segoe UI");
    GLuint base = glGenLists(384);
    HGDIOBJ old = SelectObject(hdc, f);
    wglUseFontBitmapsW(hdc, 0, 384, base);   /* zakres obejmuje polskie znaki */
    SelectObject(hdc, old);
    DeleteObject(f);
    return base;
}

static int textWidth(GLuint font, int height, int weight, const wchar_t *s)
{
    SIZE sz = { 0, 0 };
    HFONT f = CreateFontW(-height, 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                          NONANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ old = SelectObject(hdc, f);
    (void)font;
    GetTextExtentPoint32W(hdc, s, (int)wcslen(s), &sz);
    SelectObject(hdc, old);
    DeleteObject(f);
    return sz.cx;
}

/* align: 0 lewo, 1 srodek, 2 prawo */
static void text(int big, float x, float y, int align, float r, float g, float b, const wchar_t *s)
{
    GLuint font = big == 3 ? fontList : big == 2 ? fontTiny : big ? fontBig : fontSmall;     /* 0 zwykla, 1 duza, 2 mala, 3 mala x1,5 (listy) */
    int w = align ? textWidth(font, big == 3 ? 26 : big == 2 ? 17 : big ? 44 : 22, big == 1 ? FW_BOLD : FW_SEMIBOLD, s) : 0;
    if (align == 1) x -= w / 2;
    if (align == 2) x -= w;
    glColor3f(0, 0, 0);
    glRasterPos2f(x + 2, y + 2);
    glListBase(font);
    glCallLists((GLsizei)wcslen(s), GL_UNSIGNED_SHORT, s);
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    glCallLists((GLsizei)wcslen(s), GL_UNSIGNED_SHORT, s);
}
