/* ws.h - SHA-1, base64 i ramki WebSocket (RFC 6455) po stronie serwera, bez zewnetrznych bibliotek. */
#include <stdint.h>

typedef struct { uint32_t h[5]; uint64_t n; unsigned char buf[64]; int used; } Sha1;

static uint32_t rol32(uint32_t v, int s) { return (v << s) | (v >> (32 - s)); }

static void sha1Block(Sha1 *c, const unsigned char *p)
{
    uint32_t w[80], a, b, d, e, f, k, t, g;
    int i;
    for (i = 0; i < 16; i++) w[i] = (uint32_t)p[i * 4] << 24 | (uint32_t)p[i * 4 + 1] << 16 | (uint32_t)p[i * 4 + 2] << 8 | p[i * 4 + 3];
    for (i = 16; i < 80; i++) w[i] = rol32(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    a = c->h[0]; b = c->h[1]; g = c->h[2]; d = c->h[3]; e = c->h[4];
    for (i = 0; i < 80; i++) {
        if (i < 20) { f = (b & g) | (~b & d); k = 0x5A827999; }
        else if (i < 40) { f = b ^ g ^ d; k = 0x6ED9EBA1; }
        else if (i < 60) { f = (b & g) | (b & d) | (g & d); k = 0x8F1BBCDC; }
        else { f = b ^ g ^ d; k = 0xCA62C1D6; }
        t = rol32(a, 5) + f + e + k + w[i];
        e = d; d = g; g = rol32(b, 30); b = a; a = t;
    }
    c->h[0] += a; c->h[1] += b; c->h[2] += g; c->h[3] += d; c->h[4] += e;
}
static void sha1Init(Sha1 *c)
{
    c->h[0] = 0x67452301; c->h[1] = 0xEFCDAB89; c->h[2] = 0x98BADCFE; c->h[3] = 0x10325476; c->h[4] = 0xC3D2E1F0;
    c->n = 0; c->used = 0;
}
static void sha1Add(Sha1 *c, const void *data, size_t len)
{
    const unsigned char *p = data;
    c->n += len;
    while (len--) {
        c->buf[c->used++] = *p++;
        if (c->used == 64) { sha1Block(c, c->buf); c->used = 0; }
    }
}
static void sha1End(Sha1 *c, unsigned char out[20])
{
    uint64_t bits = c->n * 8;
    int i;
    unsigned char pad = 0x80, z = 0;
    sha1Add(c, &pad, 1);
    while (c->used != 56) sha1Add(c, &z, 1);
    for (i = 7; i >= 0; i--) { unsigned char b = (unsigned char)(bits >> (i * 8)); sha1Add(c, &b, 1); }
    for (i = 0; i < 5; i++) { out[i * 4] = (unsigned char)(c->h[i] >> 24); out[i * 4 + 1] = (unsigned char)(c->h[i] >> 16); out[i * 4 + 2] = (unsigned char)(c->h[i] >> 8); out[i * 4 + 3] = (unsigned char)c->h[i]; }
}

static void base64(const unsigned char *in, int n, char *out)
{
    static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int i, o = 0;
    for (i = 0; i + 2 < n; i += 3) {
        out[o++] = T[in[i] >> 2]; out[o++] = T[(in[i] & 3) << 4 | in[i + 1] >> 4];
        out[o++] = T[(in[i + 1] & 15) << 2 | in[i + 2] >> 6]; out[o++] = T[in[i + 2] & 63];
    }
    if (n - i == 1) { out[o++] = T[in[i] >> 2]; out[o++] = T[(in[i] & 3) << 4]; out[o++] = '='; out[o++] = '='; }
    else if (n - i == 2) { out[o++] = T[in[i] >> 2]; out[o++] = T[(in[i] & 3) << 4 | in[i + 1] >> 4]; out[o++] = T[(in[i + 1] & 15) << 2]; out[o++] = '='; }
    out[o] = 0;
}

/* Sec-WebSocket-Accept dla klucza klienta */
static void wsAccept(const char *key, char out[32])
{
    Sha1 c;
    unsigned char d[20];
    sha1Init(&c);
    sha1Add(&c, key, strlen(key));
    sha1Add(&c, "258EAFA5-E914-47DA-95CA-C5AB0DC85B11", 36);
    sha1End(&c, d);
    base64(d, 20, out);
}

/* ramka serwera (bez maski) do bufora; zwraca dlugosc albo -1 gdy za duza */
static int wsFrame(unsigned char *out, int cap, int opcode, const void *data, int n)
{
    int h;
    if (n > 65535) return -1;
    h = n < 126 ? 2 : 4;
    if (h + n > cap) return -1;
    out[0] = 0x80 | opcode;
    if (n < 126) out[1] = (unsigned char)n;
    else { out[1] = 126; out[2] = (unsigned char)(n >> 8); out[3] = (unsigned char)n; }
    memcpy(out + h, data, n);
    return h + n;
}

/* Probuje wyjac jedna ramke klienta z bufora. Zwraca: >0 zuzyte bajty (opcode i dane w *op, payload), 0 trzeba wiecej, -1 blad protokolu.
 * Klient musi maskowac; fragmentacja i ramki dluzsze niz maxLen sa bledem. */
static int wsParse(unsigned char *buf, int n, int maxLen, int *op, unsigned char **payload, int *plen)
{
    int h = 2, i;
    unsigned len;
    unsigned char mask[4];
    if (n < 2) return 0;
    if (!(buf[0] & 0x80) || (buf[0] & 0x70)) return -1;             /* bez fragmentow i rozszerzen */
    *op = buf[0] & 15;
    if (!(buf[1] & 0x80)) return -1;                                 /* klient musi maskowac */
    len = buf[1] & 127;
    if (len == 126) { if (n < 4) return 0; len = (unsigned)buf[2] << 8 | buf[3]; h = 4; }
    else if (len == 127) return -1;
    if ((int)len > maxLen) return -1;
    if (n < h + 4 + (int)len) return 0;
    memcpy(mask, buf + h, 4);
    h += 4;
    for (i = 0; i < (int)len; i++) buf[h + i] ^= mask[i & 3];
    *payload = buf + h;
    *plen = (int)len;
    return h + (int)len;
}
