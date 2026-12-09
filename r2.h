/* r2.h - silnik graficzny 2.0 (Windows, OpenGL 3.x w profilu zgodnosci).
 *
 * Idea: cala gra rysuje tak jak w 1.x (glBegin, listy wyswietlania, macierze), a ten plik podmienia tylko to, CO karta robi z tym obrazem:
 *   1. cien slonca (mapa glebi, PCF, przesuniecie wzdluz normalnej),
 *   2. oswietlenie na shaderach (slonce lub lampy, niebo i odbicie od ziemi, GGX, mgla), normalne liczone z pochodnych polozenia,
 *   3. HDR (RGBA16F), SSAO, bloom, tonemapping ACES, gradacja kolorow, winieta, FXAA.
 * Dzieki temu kazda zmiana rozgrywki z 1.x trafia do 2.0 bez przepisywania, a HUD rysuje sie po koncowym obrazie bez zmian.
 * Wlaczany w strefa.c po naglowkach GL, tylko gdy zdefiniowano STREFA_R2. Gdy karta nie da rady, r2Init() zwraca 0 i gra rysuje klasycznie.
 *
 * Material przekazuje sie przez stan glMaterial (zapisuje sie tez w listach wyswietlania): shininess = tekstura wlaczona,
 * emission.r = bez oswietlenia, specular.r = 1 - chropowatosc, specular.g = metalicznosc. Po to glEnable/glDisable(GL_TEXTURE_2D) przechodza przez r2En/r2Dis. */

#ifdef _WIN32
#define R2_PROC(n) ((void *)wglGetProcAddress(n))
#else
#include <GL/glx.h>
#define R2_PROC(n) ((void *)glXGetProcAddressARB((const GLubyte *)(n)))
#endif

#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_VERTEX_SHADER 0x8B31
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84
#endif
#ifndef GL_FRAMEBUFFER
#define GL_FRAMEBUFFER 0x8D40
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_DEPTH_ATTACHMENT 0x8D00
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5
#endif
#ifndef GL_RGBA16F
#define GL_RGBA16F 0x881A
#endif
#ifndef GL_DEPTH_COMPONENT32F
#define GL_DEPTH_COMPONENT32F 0x8CAC
#endif
#ifndef GL_TEXTURE0
#define GL_TEXTURE0 0x84C0
#endif
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif
#ifndef GL_CLAMP_TO_BORDER
#define GL_CLAMP_TO_BORDER 0x812D
#endif
#ifndef GL_HALF_FLOAT
#define GL_HALF_FLOAT 0x140B
#endif

typedef char r2char;
static unsigned (*r2CreateShader)(unsigned);
static void (*r2ShaderSource)(unsigned, int, const r2char *const *, const int *);
static void (*r2CompileShader)(unsigned);
static void (*r2GetShaderiv)(unsigned, unsigned, int *);
static void (*r2GetShaderInfoLog)(unsigned, int, int *, r2char *);
static unsigned (*r2CreateProgram)(void);
static void (*r2AttachShader)(unsigned, unsigned);
static void (*r2LinkProgram)(unsigned);
static void (*r2GetProgramiv)(unsigned, unsigned, int *);
static void (*r2GetProgramInfoLog)(unsigned, int, int *, r2char *);
static void (*r2UseProgram)(unsigned);
static int (*r2GetUniformLocation)(unsigned, const r2char *);
static void (*r2Uniform1i)(int, int);
static void (*r2Uniform1f)(int, float);
static void (*r2Uniform2f)(int, float, float);
static void (*r2Uniform3f)(int, float, float, float);
static void (*r2Uniform4f)(int, float, float, float, float);
static void (*r2UniformMatrix4fv)(int, int, unsigned char, const float *);
static void (*r2GenFramebuffers)(int, unsigned *);
static void (*r2BindFramebuffer)(unsigned, unsigned);
static void (*r2FramebufferTexture2D)(unsigned, unsigned, unsigned, unsigned, int);
static unsigned (*r2CheckFramebufferStatus)(unsigned);
static void (*r2ActiveTexture)(unsigned);
static void (*r2BlitFramebuffer)(int, int, int, int, int, int, int, int, unsigned, unsigned);

static int r2Q = 2;                      /* jakosc grafiki 2.0: 2 pelna, 1 bez cieni i SSAO, 0 prosta (bez cieni, SSAO i bloomu, obraz w 75% rozdzielczosci) */
static int r2Ok, r2On = 1;              /* r2Ok: karta dala rade; r2On: gracz wlaczyl (F9) */
static int r2Hd;                        /* 1 tylko wtedy, gdy rysuje sie scena przez shadery: wtedy postacie dostaja glowy 2.0 (twarz.h) */
static int r2KindCur;                   /* rodzaj materialu (specular.b): 0 plaskie scianki, 1 gladkie, 2 skora, 3 wlosy, 4 oko */
static float r2Rough = 1.0f;

/* ---------------------------------------------------------------- shadery */
static const char *R2_VS_LIT =
"#version 130\n"
"uniform mat4 uInvView;\n"
"out vec3 vView; out vec3 vWorld; out vec4 vCol; out vec2 vUV; out vec3 vNrm; out vec3 vNO; out vec3 vObj;\n"
"void main() {\n"
"  vec4 pv = gl_ModelViewMatrix * gl_Vertex;\n"
"  vView = pv.xyz; vWorld = (uInvView * pv).xyz; vCol = gl_Color; vUV = gl_MultiTexCoord0.xy;\n"
"  vNrm = mat3(uInvView) * (gl_NormalMatrix * gl_Normal); vNO = gl_Normal; vObj = gl_Vertex.xyz;\n"
"  gl_Position = gl_ProjectionMatrix * pv;\n"
"}\n";

static const char *R2_FS_LIT =
"#version 130\n"
"uniform sampler2D uTex; uniform sampler2D uShadow; uniform sampler2D uBVis;\n"
"uniform vec4 uBomb; uniform vec3 uBombCol; uniform vec2 uBVisO;\n"
"uniform mat4 uInvView, uLightVP;\n"
"uniform vec3 uSunDir, uSunCol, uSkyCol, uGroundCol, uCam, uFogCol;\n"
"uniform float uShadowOn, uFogDen, uTexel, uLdr;\n"
"uniform vec4 uSmoke[8]; uniform float uSmokeK[8]; uniform int uSmokeN; uniform vec3 uSmokeCol;\n"
"in vec3 vView; in vec3 vWorld; in vec4 vCol; in vec2 vUV; in vec3 vNrm; in vec3 vNO; in vec3 vObj;\n"
"out vec4 oCol;\n"
"vec3 toLin(vec3 c) { return pow(c, vec3(2.2)); }\n"
"float h31(vec3 p) { p = fract(p * 0.1031); p += dot(p, p.yzx + 33.33); return fract((p.x + p.y) * p.z); }\n"
"float vn3(vec3 p) {\n"
"  vec3 i = floor(p), f = fract(p); f = f * f * (3.0 - 2.0 * f);\n"
"  return mix(mix(mix(h31(i), h31(i + vec3(1,0,0)), f.x), mix(h31(i + vec3(0,1,0)), h31(i + vec3(1,1,0)), f.x), f.y),\n"
"             mix(mix(h31(i + vec3(0,0,1)), h31(i + vec3(1,0,1)), f.x), mix(h31(i + vec3(0,1,1)), h31(i + vec3(1,1,1)), f.x), f.y), f.z);\n"
"}\n"
"float shadowAt(vec3 wp, vec3 n) {\n"
"  vec4 lp = uLightVP * vec4(wp + n * 0.06, 1.0);\n"
"  vec3 s = lp.xyz / lp.w * 0.5 + 0.5;\n"
"  if (s.x < 0.0 || s.x > 1.0 || s.y < 0.0 || s.y > 1.0 || s.z > 1.0) return 1.0;\n"
"  float rot = fract(sin(dot(gl_FragCoord.xy, vec2(12.9898, 78.233))) * 43758.5453) * 6.2831;\n"
"  mat2 R = mat2(cos(rot), sin(rot), -sin(rot), cos(rot));\n"
"  float lit = 0.0;\n"
"  for (int i = 0; i < 12; i++) {\n"
"    float a = float(i) * 2.399963, r = sqrt((float(i) + 0.5) / 12.0);\n"
"    vec2 o = R * vec2(cos(a), sin(a)) * r * 2.2 * uTexel;\n"
"    lit += (texture(uShadow, s.xy + o).r + 0.0008 < s.z) ? 0.0 : 1.0;\n"
"  }\n"
"  float edge = smoothstep(0.0, 0.08, min(min(s.x, 1.0 - s.x), min(s.y, 1.0 - s.y)));\n"
"  return mix(1.0, lit / 12.0, edge);\n"
"}\n"
"vec3 bombLight(vec3 alb, vec3 N) {\n"                           /* mala zarowka bomby: swiatlo punktowe z zasiegiem, zaslaniane przez mury i skrzynie */
"  if (uBomb.w <= 0.0) return vec3(0.0);\n"
"  vec3 Lv = uBomb.xyz - vWorld; float d = length(Lv);\n"
"  if (d >= uBomb.w || d < 0.01) return vec3(0.0);\n"
"  vec2 uv = (vWorld.xz + N.xz * 0.5 - uBVisO) / 32.0;\n"
"  if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0) return vec3(0.0);\n"
"  float vis = texture(uBVis, uv).r, x = d / uBomb.w, att = (1.0 - x * x);\n"
"  att = att * att / (1.0 + 0.25 * d * d);\n"
"  return alb * uBombCol * att * max(dot(N, Lv / d), 0.0) * vis;\n"
"}\n"
"vec3 shadeChar(int mode, vec3 alb, vec3 N, vec3 Vd, float sh, float V) {\n"
"  vec3 L = uSunDir;\n"
"  vec3 amb = mix(uGroundCol, uSkyCol, N.y * 0.5 + 0.5);\n"
"  vec3 H = normalize(Vd + L);\n"
"  float ndv = max(dot(N, Vd), 0.0), fres5 = pow(1.0 - ndv, 5.0);\n"
"  vec3 col;\n"
"  vec3 loc = vObj - vec3(0.0, 1.655, 0.0);\n"
"  if (mode == 2) {\n"                                            /* skora: mikrorzezba porow, rozpraszanie pod powierzchnia, dwa polyski */
"    float fade = smoothstep(4.0, 1.2, V);\n"
"    float hb = vn3(vObj * 380.0) * 0.55 + vn3(vObj * 140.0) * 0.45;\n"
"    vec3 dpx = dFdx(vWorld), dpy = dFdy(vWorld);\n"
"    vec3 r1 = cross(dpy, N), r2 = cross(N, dpx);\n"
"    float det = dot(dpx, r1);\n"
"    vec3 grad = sign(det) * (dFdx(hb) * r1 + dFdy(hb) * r2);\n"
"    vec3 Nb = normalize(abs(det) * N - 0.0004 * fade * grad);\n"
"    float ndl = dot(Nb, L);\n"
"    vec3 wr = vec3(0.62, 0.34, 0.20);\n"
"    vec3 dif = clamp((vec3(ndl) + wr) / (1.0 + wr), 0.0, 1.0);\n"
"    dif = dif * dif;\n"
"    float tz = exp(-(loc.x * loc.x) / 0.0049) * (loc.z < 0.0 ? 1.0 : 0.0) * (0.45 + 0.55 * smoothstep(-0.07, 0.12, loc.y));\n"
"    float lip = (1.0 - smoothstep(0.046, 0.058, abs(loc.x))) * smoothstep(-0.110, -0.102, loc.y) * (1.0 - smoothstep(-0.080, -0.072, loc.y)) * (loc.z < -0.05 ? 1.0 : 0.0);\n"
"    float rough = mix(0.52, 0.34, tz); rough = mix(rough, 0.30, lip);\n"
"    float a2 = pow(rough, 4.0), nh = max(dot(Nb, H), 0.0), d = nh * nh * (a2 - 1.0) + 1.0;\n"
"    float F = 0.028 + 0.972 * fres5;\n"
"    float spec = a2 / (3.14159 * d * d) * 0.25 * max(ndl, 0.0) * F * (1.0 + tz * 0.8 + lip * 0.8);\n"
"    vec3 scat = alb * vec3(0.85, 0.30, 0.14) * uSunCol * 0.14 * (1.0 - sh) * clamp(ndl + 0.5, 0.0, 1.0);\n"
"    float fuzz = pow(1.0 - ndv, 3.0) * 0.22;\n"
"    col = alb * (amb * (1.0 + fuzz) + uSunCol * dif * sh) + scat;\n"
"    col += spec * uSunCol * sh * 3.0;\n"
"    col += mix(uGroundCol, uSkyCol, reflect(-Vd, Nb).y * 0.5 + 0.5) * F * 0.55;\n"
"  } else if (mode == 3) {\n"                                       /* wlosy: pasma wlosow, rozblysk Kajiya-Kay w dwoch warstwach */
"    vec3 No = normalize(vNO), Td = vec3(0.0, -1.0, 0.0);\n"
"    vec3 To = Td - No * dot(No, Td); float tl = length(To);\n"
"    To = tl > 0.25 ? To / tl : normalize(cross(No, vec3(1.0, 0.0, 0.0)));\n"
"    vec3 Bo = cross(No, To);\n"
"    float across = dot(vObj, Bo), along = dot(vObj, To);\n"
"    float st = vn3(vec3(across * 1700.0, along * 110.0, 0.0)) * 0.6 + vn3(vec3(across * 800.0 + 7.0, along * 45.0, 3.0)) * 0.4;\n"
"    float clump = vn3(vec3(across * 70.0, along * 16.0, 1.0));\n"
"    if (vUV.x < 0.45 + (st - 0.5) * 0.5) discard;\n"
"    vec3 hc = alb * (0.62 + 0.7 * st) * (0.80 + 0.4 * clump);\n"
"    vec3 Tw = vec3(0.0, -1.0, 0.0) - N * dot(N, vec3(0.0, -1.0, 0.0)); float twl = length(Tw);\n"
"    Tw = twl > 0.25 ? Tw / twl : normalize(cross(N, vec3(1.0, 0.0, 0.0)));\n"
"    float TH = dot(Tw, H), sinTH = sqrt(max(1.0 - TH * TH, 0.0));\n"
"    float ndl = dot(N, L), dif = clamp((ndl + 0.45) / 1.45, 0.0, 1.0);\n"
"    float sp1 = pow(sinTH, 140.0) * 0.55 * (0.4 + 0.6 * st), sp2 = pow(sinTH, 26.0) * 0.20;\n"
"    float lit = smoothstep(-0.05, 0.35, ndl) * sh;\n"
"    col = hc * (amb * 0.95 + uSunCol * dif * sh) + (vec3(sp1) + alb * 2.5 * sp2) * uSunCol * lit;\n"
"  } else {\n"                                                       /* oko: bialko, teczowka z wlokienkami, zrenica, rogowka */
"    float r = length(vUV), rr = r / 0.42, ang = atan(vUV.y, vUV.x);\n"
"    vec3 base = vec3(0.95, 0.91, 0.86);\n"
"    base = mix(base, vec3(0.80, 0.55, 0.50), 0.25 * smoothstep(0.5, 1.0, abs(vUV.x)));\n"
"    if (rr < 1.05) {\n"
"      float fib = vn3(vec3(cos(ang) * 5.0 + 10.0, sin(ang) * 5.0, rr * 1.5)) * 0.5 + vn3(vec3(cos(ang) * 11.0, sin(ang) * 11.0 + 4.0, rr * 6.0)) * 0.5;\n"
"      vec3 ic = alb * (0.45 + 1.1 * fib);\n"
"      ic = mix(ic, alb * vec3(1.5, 1.2, 0.7), smoothstep(0.62, 0.38, rr) * 0.55);\n"
"      ic *= mix(1.0, 0.22, smoothstep(0.78, 1.0, rr));\n"
"      ic = mix(ic, vec3(0.004), smoothstep(0.46, 0.40, rr));\n"
"      base = mix(ic, base, smoothstep(0.97, 1.04, rr));\n"
"    }\n"
"    float ndl = max(dot(N, L), 0.0);\n"
"    col = base * (amb * 1.15 + uSunCol * ndl * sh);\n"
"    float a2 = 0.0016, nh = max(dot(N, H), 0.0), d = nh * nh * (a2 - 1.0) + 1.0;\n"
"    float spec = min(a2 / (3.14159 * d * d) * 0.25 * ndl, 40.0);\n"
"    col += spec * 0.04 * uSunCol * sh * 4.0;\n"
"    col += mix(uGroundCol, uSkyCol, reflect(-Vd, N).y * 0.5 + 0.5) * (0.04 + 0.96 * fres5) * 0.35;\n"
"  }\n"
"  return col;\n"
"}\n"
"void shade() {\n"
"  int mode = int(gl_FrontMaterial.specular.b + 0.5);\n"
"  bool texOn = gl_FrontMaterial.shininess > 0.5;\n"
"  float unlit = gl_FrontMaterial.emission.r;\n"
"  vec4 t = texOn ? texture(uTex, vUV) : vec4(1.0);\n"
"  vec4 c = vCol * t;\n"
"  vec3 alb = toLin(c.rgb);\n"
"  float V = length(vView);\n"
"  if (unlit > 0.5 || vCol.a < 0.99) {\n"
"    oCol = vec4(alb * (unlit > 0.5 ? 1.0 : 1.6), c.a);\n"
"    return;\n"
"  }\n"
"  vec3 Vd = normalize(uCam - vWorld);\n"
"  vec3 N;\n"
"  if (mode >= 1) N = normalize(vNrm);\n"
"  else { N = cross(dFdx(vView), dFdy(vView)); N = dot(N, N) > 1e-20 ? normalize(mat3(uInvView) * normalize(N)) : Vd; }   /* linie i punkty: brak powierzchni, bez NaN */\n"
"  if (dot(N, Vd) < 0.0) N = -N;\n"
"  float ndl = max(dot(N, uSunDir), 0.0);\n"
"  float sh = uShadowOn > 0.5 ? shadowAt(vWorld, N) : 1.0;\n"
"  if (mode >= 2) {\n"
"    vec3 cc = shadeChar(mode, alb, N, Vd, sh, V) + bombLight(alb, N) * 0.7;\n"
"    oCol = vec4(mix(cc, uFogCol, clamp(1.0 - exp(-uFogDen * V), 0.0, 0.9)), 1.0);\n"
"    return;\n"
"  }\n"
"  float rough = clamp(1.0 - gl_FrontMaterial.specular.r, 0.05, 1.0), metal = gl_FrontMaterial.specular.g;\n"
"  vec3 H = normalize(Vd + uSunDir);\n"
"  float a2 = pow(rough, 4.0), nh = max(dot(N, H), 0.0);\n"
"  float d = nh * nh * (a2 - 1.0) + 1.0;\n"
"  float spec = a2 / (3.14159 * d * d) * 0.25 * ndl;\n"
"  vec3 f0 = mix(vec3(0.04), alb, metal);\n"
"  vec3 amb = mix(uGroundCol, uSkyCol, N.y * 0.5 + 0.5);\n"
"  amb += uSunCol * 0.06 * max(dot(N, -normalize(vec3(uSunDir.x, 0.0, uSunDir.z) + vec3(0.0001))), 0.0);\n"
"  vec3 col = alb * (1.0 - metal) * (amb + uSunCol * ndl * sh) + f0 * uSunCol * spec * sh + f0 * amb * 0.25;\n"
"  col += bombLight(alb, N) * (1.0 - metal);\n"
"  float fog = 1.0 - exp(-uFogDen * V);\n"
"  oCol = vec4(mix(col, uFogCol, clamp(fog, 0.0, 0.9)), c.a);\n"
"}\n"
"float smokeT() {\n"                                              /* przepuszczalnosc dymu na odcinku kamera-fragment: dlugosc cieciwy przez kule chmur */
"  vec3 d = vWorld - uCam; float L = length(d); d /= max(L, 1e-4); float tr = 1.0;\n"
"  for (int i = 0; i < 8; i++) {\n"
"    if (i >= uSmokeN) break;\n"
"    vec3 oc = uCam - uSmoke[i].xyz; float b = dot(oc, d), cc = dot(oc, oc) - uSmoke[i].w * uSmoke[i].w, h = b * b - cc;\n"
"    if (h <= 0.0) continue;\n"
"    h = sqrt(h); float seg = min(-b + h, L) - max(-b - h, 0.0);\n"
"    if (seg > 0.0) tr *= exp(-uSmokeK[i] * seg);\n"
"  }\n"
"  return tr;\n"
"}\n"
"void main() {\n"                                                 /* uLdr: portrety w interfejsie rysuja sie od razu na ekran, wiec tonemapping robi ten shader */
"  shade();\n"
"  if (uSmokeN > 0 && uLdr < 0.5) oCol.rgb = mix(uSmokeCol, oCol.rgb, smokeT());\n"
"  if (uLdr > 0.5) {\n"
"    vec3 x = oCol.rgb * 0.85;\n"
"    x = (x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14);\n"
"    oCol.rgb = pow(clamp(x, 0.0, 1.0), vec3(1.0 / 2.2));\n"
"  }\n"
"}\n";

static const char *R2_VS_DEPTH =
"#version 130\n"
"void main() { gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex; gl_TexCoord[0] = gl_MultiTexCoord0; }\n";
static const char *R2_FS_DEPTH =
"#version 130\n"
"void main() { }\n";

static const char *R2_VS_POST =
"#version 130\n"
"out vec2 vUV;\n"
"void main() { vUV = gl_MultiTexCoord0.xy; gl_Position = gl_Vertex; }\n";

/* jasne punkty -> polowa rozdzielczosci */
static const char *R2_FS_BRIGHT =
"#version 130\n"
"uniform sampler2D uScene; uniform vec2 uPx;\n"
"in vec2 vUV; out vec4 oCol;\n"
"void main() {\n"
"  vec3 s = vec3(0.0);\n"
"  s += texture(uScene, vUV + uPx * vec2(-1.0, -1.0)).rgb; s += texture(uScene, vUV + uPx * vec2(1.0, -1.0)).rgb;\n"
"  s += texture(uScene, vUV + uPx * vec2(-1.0, 1.0)).rgb; s += texture(uScene, vUV + uPx * vec2(1.0, 1.0)).rgb;\n"
"  s *= 0.25;\n"
"  if (any(isnan(s)) || any(isinf(s))) s = vec3(0.0);   /* jeden zly piksel nie rozlewa sie w bloomie */\n"
"  float l = max(max(s.r, s.g), s.b);\n"
"  oCol = vec4(s * clamp((l - 2.4) / max(l, 0.001), 0.0, 1.0), 1.0);\n"
"}\n";

static const char *R2_FS_BLUR =
"#version 130\n"
"uniform sampler2D uScene; uniform vec2 uDir;\n"
"in vec2 vUV; out vec4 oCol;\n"
"void main() {\n"
"  vec3 s = texture(uScene, vUV).rgb * 0.2270270;\n"
"  s += (texture(uScene, vUV + uDir * 1.3846).rgb + texture(uScene, vUV - uDir * 1.3846).rgb) * 0.3162162;\n"
"  s += (texture(uScene, vUV + uDir * 3.2308).rgb + texture(uScene, vUV - uDir * 3.2308).rgb) * 0.0702703;\n"
"  oCol = vec4(s, 1.0);\n"
"}\n";

/* SSAO + bloom + tonemapping ACES + gradacja + winieta -> obraz LDR (luma w alfa dla FXAA) */
static const char *R2_FS_GRADE =
"#version 130\n"
"uniform sampler2D uScene, uDepth, uBloomA, uBloomB;\n"
"uniform vec2 uPx; uniform vec4 uProj;\n"   /* x: 1/proj00, y: 1/proj11, z: near, w: far */
"uniform float uAo, uExposure, uBloomOn;\n"
"uniform mat4 uInvView; uniform vec4 uSmoke[8]; uniform float uSmokeK[8]; uniform int uSmokeN;\n"
"in vec2 vUV; out vec4 oCol;\n"
"float lin(float d) { float n = uProj.z, f = uProj.w; return 2.0 * n * f / (f + n - (2.0 * d - 1.0) * (f - n)); }\n"
"vec3 posAt(vec2 uv) { float z = lin(texture(uDepth, uv).r); return vec3((uv * 2.0 - 1.0) * uProj.xy * z, -z); }\n"
"float ssao() {\n"
"  vec3 p = posAt(vUV);\n"
"  if (-p.z > uProj.w * 0.9) return 1.0;\n"
"  vec3 px = posAt(vUV + vec2(uPx.x, 0.0)), nx = posAt(vUV - vec2(uPx.x, 0.0));\n"
"  vec3 py = posAt(vUV + vec2(0.0, uPx.y)), ny = posAt(vUV - vec2(0.0, uPx.y));\n"
"  vec3 dx = abs(px.z - p.z) < abs(nx.z - p.z) ? px - p : p - nx;\n"
"  vec3 dy = abs(py.z - p.z) < abs(ny.z - p.z) ? py - p : p - ny;\n"
"  vec3 n = normalize(cross(dx, dy)); if (dot(n, p) > 0.0) n = -n;\n"
"  float rot = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715)))) * 6.2831;\n"
"  float occ = 0.0; float rad = 0.7;\n"
"  for (int i = 0; i < 12; i++) {\n"
"    float a = float(i) * 2.399963 + rot, r = (float(i) + 1.0) / 12.0;\n"
"    vec3 h = normalize(vec3(cos(a) * sqrt(1.0 - r), sin(a) * sqrt(1.0 - r), sqrt(r)));\n"
"    vec3 T = normalize(abs(n.y) < 0.9 ? cross(n, vec3(0.0, 1.0, 0.0)) : cross(n, vec3(1.0, 0.0, 0.0)));\n"
"    vec3 B = cross(n, T);\n"
"    vec3 s = p + n * (0.03 + 0.004 * -p.z) + (T * h.x + B * h.y + n * h.z) * rad * (0.25 + 0.75 * r);\n"
"    vec2 uv = vec2(s.x / (-s.z * uProj.x), s.y / (-s.z * uProj.y)) * 0.5 + 0.5;\n"
"    float sd = -posAt(uv).z;\n"
"    float rc = smoothstep(0.0, 1.0, rad / max(abs(-p.z - sd), 0.001));\n"
"    occ += (sd < -s.z - (0.06 + 0.008 * -p.z) ? 1.0 : 0.0) * rc;\n"
"  }\n"
"  return clamp(1.0 - occ / 12.0 * 1.4, 0.0, 1.0);\n"
"}\n"
"float smokeT(vec3 pv) {\n"                                       /* dym miedzy kamera a pikselem: SSAO nie rysuje konturow schowanych przedmiotow */
"  vec3 cam = uInvView[3].xyz, w = (uInvView * vec4(pv, 1.0)).xyz, d = w - cam; float L = length(d), tr = 1.0; d /= max(L, 1e-4);\n"
"  for (int i = 0; i < 8; i++) {\n"
"    if (i >= uSmokeN) break;\n"
"    vec3 oc = cam - uSmoke[i].xyz; float b = dot(oc, d), h = b * b - dot(oc, oc) + uSmoke[i].w * uSmoke[i].w;\n"
"    if (h <= 0.0) continue;\n"
"    h = sqrt(h); float seg = min(-b + h, L) - max(-b - h, 0.0);\n"
"    if (seg > 0.0) tr *= exp(-uSmokeK[i] * seg);\n"
"  }\n"
"  return tr;\n"
"}\n"
"vec3 aces(vec3 x) { return clamp((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14), 0.0, 1.0); }\n"
"void main() {\n"
"  vec3 c = texture(uScene, vUV).rgb;\n"
"  float ao = uAo > 0.001 ? mix(1.0, ssao(), uAo * (uSmokeN > 0 ? smokeT(posAt(vUV)) : 1.0)) : 1.0;\n"
"  c *= ao;\n"
"  if (uBloomOn > 0.5) c += (texture(uBloomA, vUV).rgb * 0.5 + texture(uBloomB, vUV).rgb * 0.8) * 0.35;\n"
"  c = aces(c * uExposure);\n"
"  c = pow(c, vec3(1.0 / 2.2));\n"
"  float l = dot(c, vec3(0.299, 0.587, 0.114));\n"
"  c = mix(vec3(l), c, 1.08);\n"                       /* lekko wyzsze nasycenie */
"  c *= 1.0 - 0.20 * pow(length(vUV - 0.5) * 1.35, 2.0);\n"
"  oCol = vec4(c, dot(c, vec3(0.299, 0.587, 0.114)));\n"
"}\n";

/* FXAA (uproszczone 3.11) */
static const char *R2_FS_FXAA =
"#version 130\n"
"uniform sampler2D uScene; uniform vec2 uPx;\n"
"in vec2 vUV; out vec4 oCol;\n"
"float lumaAt(vec2 o) { return texture(uScene, vUV + o * uPx).a; }\n"
"void main() {\n"
"  vec3 rgbM = texture(uScene, vUV).rgb;\n"
"  float lM = lumaAt(vec2(0.0)), lN = lumaAt(vec2(0.0, -1.0)), lS = lumaAt(vec2(0.0, 1.0)), lW = lumaAt(vec2(-1.0, 0.0)), lE = lumaAt(vec2(1.0, 0.0));\n"
"  float lMin = min(lM, min(min(lN, lS), min(lW, lE))), lMax = max(lM, max(max(lN, lS), max(lW, lE)));\n"
"  float range = lMax - lMin;\n"
"  if (range < max(0.0312, lMax * 0.125)) { oCol = vec4(rgbM, 1.0); return; }\n"
"  float lNW = lumaAt(vec2(-1.0, -1.0)), lNE = lumaAt(vec2(1.0, -1.0)), lSW = lumaAt(vec2(-1.0, 1.0)), lSE = lumaAt(vec2(1.0, 1.0));\n"
"  float edgeH = abs(lNW + lNE - 2.0 * lN) + 2.0 * abs(lW + lE - 2.0 * lM) + abs(lSW + lSE - 2.0 * lS);\n"
"  float edgeV = abs(lNW + lSW - 2.0 * lW) + 2.0 * abs(lN + lS - 2.0 * lM) + abs(lNE + lSE - 2.0 * lE);\n"
"  bool horz = edgeH >= edgeV;\n"
"  float l1 = horz ? lN : lW, l2 = horz ? lS : lE;\n"
"  float g1 = abs(l1 - lM), g2 = abs(l2 - lM);\n"
"  bool first = g1 >= g2;\n"
"  vec2 step_ = horz ? vec2(0.0, uPx.y) : vec2(uPx.x, 0.0);\n"
"  if (first) step_ = -step_;\n"
"  float lAvg = 0.5 * ((first ? l1 : l2) + lM);\n"
"  vec2 uv = vUV + step_ * 0.5;\n"
"  vec2 along = horz ? vec2(uPx.x, 0.0) : vec2(0.0, uPx.y);\n"
"  vec2 p1 = uv - along, p2 = uv + along; float e1 = 0.0, e2 = 0.0; bool d1 = false, d2 = false;\n"
"  float thr = 0.25 * max(g1, g2);\n"
"  for (int i = 0; i < 10; i++) {\n"
"    if (!d1) { e1 = texture(uScene, p1).a - lAvg; d1 = abs(e1) >= thr; if (!d1) p1 -= along; }\n"
"    if (!d2) { e2 = texture(uScene, p2).a - lAvg; d2 = abs(e2) >= thr; if (!d2) p2 += along; }\n"
"  }\n"
"  float dist1 = horz ? vUV.x - p1.x : vUV.y - p1.y, dist2 = horz ? p2.x - vUV.x : p2.y - vUV.y;\n"
"  bool near1 = dist1 < dist2; float dist = min(dist1, dist2), span = dist1 + dist2;\n"
"  bool okDir = ((near1 ? e1 : e2) < 0.0) != (lM < lAvg);\n"
"  float off = okDir ? -dist / span + 0.5 : 0.0;\n"
"  float lAll = (lN + lS + lW + lE) * 2.0 + lNW + lNE + lSW + lSE;\n"
"  float sub = clamp(abs(lAll / 12.0 - lM) / range, 0.0, 1.0); sub = smoothstep(0.0, 1.0, sub); sub = sub * sub * 0.75;\n"
"  off = max(off, sub);\n"
"  oCol = vec4(texture(uScene, vUV + step_ * off).rgb, 1.0);\n"
"}\n";

/* ---------------------------------------------------------------- stan potoku */
typedef struct { unsigned id; } R2Prog;
static unsigned r2pLit, r2pDepth, r2pBright, r2pBlur, r2pGrade, r2pFxaa;
static unsigned r2fScene, r2fShadow, r2fDepthCopy, r2fBloom[4], r2fLdr;
static unsigned r2tScene, r2tSceneDepth, r2tShadow, r2tDepthCopy, r2tBloom[4], r2tLdr, r2tWhite, r2tBomb;
/* swiatlo punktowe bomby: pozycja + zasieg, kolor, i plan widocznosci 64x64 pol po 0,5 m (co widzi zarowke bez przeszkod) */
#define R2_BVIS 64
static float r2Bomb[4], r2BombCol[3], r2BombOrg[2];
static unsigned char r2BombVis[R2_BVIS * R2_BVIS * 4];
static int r2BombDirty;
static void r2SetBombLight(float x, float y, float z, float radius, float cr, float cg, float cb, float ox, float oz, const unsigned char *vis)
{
    r2Bomb[0] = x; r2Bomb[1] = y; r2Bomb[2] = z; r2Bomb[3] = radius;
    r2BombCol[0] = cr; r2BombCol[1] = cg; r2BombCol[2] = cb;
    r2BombOrg[0] = ox; r2BombOrg[1] = oz;
    if (vis) { memcpy(r2BombVis, vis, sizeof r2BombVis); r2BombDirty = 1; }
}
static int r2W, r2H, r2BW, r2BH, r2QW, r2QH;
#ifndef AOVAL
#define AOVAL 0.65f
#endif
#define R2_SHADOW 4096
#define R2_SHADOW_HALF 38.0f           /* polowa boku mapy cienia w metrach (wokol gracza) */

typedef struct { float sunDir[3], sunCol[3], skyCol[3], groundCol[3], fogCol[3], fogDen, exposure; int sunOn; } R2Env;
static R2Env r2Env;

static float r2Det3(float a, float b, float c) { return a + b + c; }
static void r2Cross(const float *a, const float *b, float *o) { o[0] = a[1] * b[2] - a[2] * b[1]; o[1] = a[2] * b[0] - a[0] * b[2]; o[2] = a[0] * b[1] - a[1] * b[0]; }
static void r2Norm(float *v) { float l = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); if (l > 1e-6f) { v[0] /= l; v[1] /= l; v[2] /= l; } }

static unsigned r2Compile(const char *vs, const char *fs, const char *name)
{
    unsigned v = r2CreateShader(GL_VERTEX_SHADER), f = r2CreateShader(GL_FRAGMENT_SHADER), p;
    int ok = 0;
    char log[1024];
    r2ShaderSource(v, 1, &vs, NULL); r2CompileShader(v);
    r2GetShaderiv(v, GL_COMPILE_STATUS, &ok);
    if (!ok) { r2GetShaderInfoLog(v, 1023, NULL, log); fprintf(stderr, "R2 %s VS: %s\n", name, log); return 0; }
    r2ShaderSource(f, 1, &fs, NULL); r2CompileShader(f);
    r2GetShaderiv(f, GL_COMPILE_STATUS, &ok);
    if (!ok) { r2GetShaderInfoLog(f, 1023, NULL, log); fprintf(stderr, "R2 %s FS: %s\n", name, log); return 0; }
    p = r2CreateProgram();
    r2AttachShader(p, v); r2AttachShader(p, f); r2LinkProgram(p);
    r2GetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { r2GetProgramInfoLog(p, 1023, NULL, log); fprintf(stderr, "R2 %s LINK: %s\n", name, log); return 0; }
    return p;
}

static unsigned r2Tex(int w, int h, int internal, int fmt, int type, int filter, int edge)
{
    unsigned t;
    glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexImage2D(GL_TEXTURE_2D, 0, internal, w, h, 0, fmt, type, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, edge);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, edge);
    return t;
}

static int r2Fbo(unsigned *fbo, unsigned color, unsigned depth)
{
    r2GenFramebuffers(1, fbo);
    r2BindFramebuffer(GL_FRAMEBUFFER, *fbo);
    if (color) r2FramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color, 0);
    else { glDrawBuffer(GL_NONE); glReadBuffer(GL_NONE); }
    if (depth) r2FramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth, 0);
    return r2CheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
}

/* bufory zalezne od rozmiaru okna */
static int r2Resize(int w, int h)
{
    int i, ok = 1;
    if (w == r2W && h == r2H) return 1;
    r2W = w; r2H = h; r2BW = w / 2 > 1 ? w / 2 : 1; r2BH = h / 2 > 1 ? h / 2 : 1; r2QW = r2BW / 2 > 1 ? r2BW / 2 : 1; r2QH = r2BH / 2 > 1 ? r2BH / 2 : 1;
    if (r2tScene) {
        glDeleteTextures(1, &r2tScene); glDeleteTextures(1, &r2tSceneDepth); glDeleteTextures(1, &r2tDepthCopy); glDeleteTextures(1, &r2tLdr);
        glDeleteTextures(4, r2tBloom);
    }
    r2tScene = r2Tex(w, h, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_CLAMP_TO_EDGE);
    r2tSceneDepth = r2Tex(w, h, GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, GL_FLOAT, GL_NEAREST, GL_CLAMP_TO_EDGE);
    r2tDepthCopy = r2Tex(w, h, GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, GL_FLOAT, GL_NEAREST, GL_CLAMP_TO_EDGE);
    r2tLdr = r2Tex(w, h, GL_RGBA, GL_RGBA, GL_UNSIGNED_BYTE, GL_LINEAR, GL_CLAMP_TO_EDGE);
    r2tBloom[0] = r2Tex(r2BW, r2BH, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_CLAMP_TO_EDGE);
    r2tBloom[1] = r2Tex(r2BW, r2BH, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_CLAMP_TO_EDGE);
    r2tBloom[2] = r2Tex(r2QW, r2QH, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_CLAMP_TO_EDGE);
    r2tBloom[3] = r2Tex(r2QW, r2QH, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_CLAMP_TO_EDGE);
    ok &= r2Fbo(&r2fScene, r2tScene, r2tSceneDepth);
    ok &= r2Fbo(&r2fDepthCopy, 0, r2tDepthCopy);
    ok &= r2Fbo(&r2fLdr, r2tLdr, 0);
    for (i = 0; i < 4; i++) ok &= r2Fbo(&r2fBloom[i], r2tBloom[i], 0);
    r2BindFramebuffer(GL_FRAMEBUFFER, 0);
    return ok;
}

static int r2Init(void)
{
    unsigned char white[4] = { 255, 255, 255, 255 };
#define R2L(var, name) do { *(void **)&var = R2_PROC(name); if (!var) return 0; } while (0)
    R2L(r2CreateShader, "glCreateShader"); R2L(r2ShaderSource, "glShaderSource"); R2L(r2CompileShader, "glCompileShader");
    R2L(r2GetShaderiv, "glGetShaderiv"); R2L(r2GetShaderInfoLog, "glGetShaderInfoLog"); R2L(r2CreateProgram, "glCreateProgram");
    R2L(r2AttachShader, "glAttachShader"); R2L(r2LinkProgram, "glLinkProgram"); R2L(r2GetProgramiv, "glGetProgramiv");
    R2L(r2GetProgramInfoLog, "glGetProgramInfoLog"); R2L(r2UseProgram, "glUseProgram"); R2L(r2GetUniformLocation, "glGetUniformLocation");
    R2L(r2Uniform1i, "glUniform1i"); R2L(r2Uniform1f, "glUniform1f"); R2L(r2Uniform2f, "glUniform2f"); R2L(r2Uniform3f, "glUniform3f");
    R2L(r2Uniform4f, "glUniform4f"); R2L(r2UniformMatrix4fv, "glUniformMatrix4fv");
    R2L(r2GenFramebuffers, "glGenFramebuffers"); R2L(r2BindFramebuffer, "glBindFramebuffer"); R2L(r2FramebufferTexture2D, "glFramebufferTexture2D");
    R2L(r2CheckFramebufferStatus, "glCheckFramebufferStatus"); R2L(r2ActiveTexture, "glActiveTexture"); R2L(r2BlitFramebuffer, "glBlitFramebuffer");
#undef R2L
    r2pLit = r2Compile(R2_VS_LIT, R2_FS_LIT, "lit");
    r2pDepth = r2Compile(R2_VS_DEPTH, R2_FS_DEPTH, "depth");
    r2pBright = r2Compile(R2_VS_POST, R2_FS_BRIGHT, "bright");
    r2pBlur = r2Compile(R2_VS_POST, R2_FS_BLUR, "blur");
    r2pGrade = r2Compile(R2_VS_POST, R2_FS_GRADE, "grade");
    r2pFxaa = r2Compile(R2_VS_POST, R2_FS_FXAA, "fxaa");
    if (!r2pLit || !r2pDepth || !r2pBright || !r2pBlur || !r2pGrade || !r2pFxaa) return 0;
    r2tShadow = r2Tex(R2_SHADOW, R2_SHADOW, GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, GL_FLOAT, GL_NEAREST, GL_CLAMP_TO_BORDER);
    {
        float border[4] = { 1, 1, 1, 1 };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);
    }
    if (!r2Fbo(&r2fShadow, 0, r2tShadow)) return 0;
    glGenTextures(1, &r2tWhite);
    glBindTexture(GL_TEXTURE_2D, r2tWhite);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
    r2tBomb = r2Tex(R2_BVIS, R2_BVIS, GL_RGBA, GL_RGBA, GL_UNSIGNED_BYTE, GL_LINEAR, GL_CLAMP_TO_EDGE);
    r2BindFramebuffer(GL_FRAMEBUFFER, 0);
    if (!r2Resize(winW > 0 ? winW : 1280, winH > 0 ? winH : 720)) return 0;
    r2Ok = 1;
    return 1;
}

/* ---------------------------------------------------------------- material przez glMaterial (zapisuje sie w listach wyswietlania) */
static void r2Mat(float rough, float metal, int unlit)
{
    float spec[4], em[4] = { 0, 0, 0, 1 };
    spec[0] = 1.0f - rough; spec[1] = metal; spec[2] = (float)r2KindCur; spec[3] = 1;
    em[0] = unlit ? 1.0f : 0.0f;
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, em);
}
static void r2Kind(int k) { r2KindCur = k; r2Mat(1.0f - 0.5f, 0.0f, 0); }          /* rodzaj materialu; potem wolajacy ustawia wlasna chropowatosc przez r2Mat */
static void r2TexFlag(int on) { glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, on ? 1.0f : 0.0f); }
static void r2En(GLenum c) { glEnable(c); if (c == GL_TEXTURE_2D) r2TexFlag(1); }
static void r2Dis(GLenum c) { glDisable(c); if (c == GL_TEXTURE_2D) r2TexFlag(0); }
#define glEnable(c) r2En(c)
#define glDisable(c) r2Dis(c)

/* ---------------------------------------------------------------- otoczenie mapy: slonce albo lampy, niebo, mgla */
static void r2Environment(void)
{
    const MapDef *m = &mapSet[curMap];
    float sky[3], elev, az, ce;
    int i, indoor = (m->flags & MF_CEILING) != 0;
    R2Env *e = &r2Env;
    for (i = 0; i < 3; i++) sky[i] = powf(m->sky[i] / 255.0f, 2.2f);
    elev = (36.0f + (float)((curMap * 7) % 22)) * PI / 180.0f;
    az = ((curMap * 53) % 360) * PI / 180.0f;
    ce = cosf(elev);
    e->sunDir[0] = sinf(az) * ce; e->sunDir[1] = sinf(elev); e->sunDir[2] = cosf(az) * ce;
    if (indoor) { e->sunDir[0] *= 0.35f; e->sunDir[2] *= 0.35f; e->sunDir[1] = 1.0f; r2Norm(e->sunDir); }
    e->sunOn = 1;
    {
        float k = indoor ? 1.5f : 3.0f;
        e->sunCol[0] = k * (indoor ? 1.0f : 1.00f); e->sunCol[1] = k * (indoor ? 0.88f : 0.92f); e->sunCol[2] = k * (indoor ? 0.70f : 0.80f);
    }
    for (i = 0; i < 3; i++) {
        e->skyCol[i] = (indoor ? 0.42f : 0.88f) * (0.40f + 0.60f * sky[i]) + (indoor ? 0.06f : 0.0f);
        e->groundCol[i] = e->skyCol[i] * 0.66f;
        e->fogCol[i] = sky[i];
    }
    e->fogDen = indoor ? 0.004f : 0.010f;
    e->exposure = 0.88f;
#ifdef R2_TESTDARK                                 /* tylko testy: ciemna noc, zeby widac bylo lampy */
    for (i = 0; i < 3; i++) { e->sunCol[i] *= 0.05f; e->skyCol[i] *= 0.10f; e->groundCol[i] *= 0.10f; }
#endif
}

/* ---------------------------------------------------------------- klatka */
static int r2Active(void) { return r2Ok && r2On; }

static void r2Quad(void)
{
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(-1, -1);
    glTexCoord2f(1, 0); glVertex2f(1, -1);
    glTexCoord2f(1, 1); glVertex2f(1, 1);
    glTexCoord2f(0, 1); glVertex2f(-1, 1);
    glEnd();
}

static void r2Tex2(int unit, unsigned tex) { r2ActiveTexture(GL_TEXTURE0 + unit); glBindTexture(GL_TEXTURE_2D, tex); }
static int r2UCached(unsigned p, const char *n)           /* polozenie uniformu z pamieci (nazwy to stale napisy: klucz to program i wskaznik) */
{
    static struct { unsigned p; const char *n; int loc; } c[256];
    unsigned h = ((unsigned)(size_t)n * 2654435761u ^ p * 40503u) & 255u;
    int k;
    for (k = 0; k < 256; k++, h = (h + 1) & 255u) {
        if (c[h].n == n && c[h].p == p) return c[h].loc;
        if (!c[h].n) { c[h].p = p; c[h].n = n; c[h].loc = r2GetUniformLocation(p, n); return c[h].loc; }
    }
    return r2GetUniformLocation(p, n);
}
#define R2U(p, n) r2UCached(p, n)

/* pass: 0 glowny, 1 cien; sceneFn rysuje swiat, weaponFn bron (po skopiowaniu glebi) */
static int r2ShadowForce;                            /* 1: nastepna klatka rysuje mape cienia na pewno (zmiana mapy) */
static float r2Smoke[8][5];                          /* chmury dymu: srodek, promien, gestosc (1/m); wypelnia gra przed klatka */
static int r2SmokeN;
static float r2SmokeCol = 0.15f;
static void r2Frame(V3 cam, float near_, float far_, void (*sceneFn)(int pass), void (*weaponFn)(void), const float sky[3])
{
    float proj[16], view[16], inv[16], lightV[16], lightP[16], lightVP[16], L[3], up[3] = { 0, 1, 0 }, X[3], Y[3], c[3];
    float texel = 2.0f * R2_SHADOW_HALF / R2_SHADOW, tx, ty, tz;
    int i, j, viewport[4];
    r2Environment();
    if (r2Q == 0) r2Resize(winW * 3 / 4 > 1 ? winW * 3 / 4 : 1, winH * 3 / 4 > 1 ? winH * 3 / 4 : 1); else r2Resize(winW, winH);
    glGetFloatv(GL_PROJECTION_MATRIX, proj);
    glGetFloatv(GL_MODELVIEW_MATRIX, view);
    glGetIntegerv(GL_VIEWPORT, viewport);
    /* odwrotnosc macierzy widoku (obrot + przesuniecie) */
    for (i = 0; i < 3; i++) for (j = 0; j < 3; j++) inv[j * 4 + i] = view[i * 4 + j];
    inv[3] = inv[7] = inv[11] = 0; inv[15] = 1;
    for (i = 0; i < 3; i++) inv[12 + i] = -(inv[i] * view[12] + inv[4 + i] * view[13] + inv[8 + i] * view[14]);

    /* --- cien slonca: ortograficzna mapa wokol gracza, przyciagana do teksela, zeby nie migala */
    L[0] = r2Env.sunDir[0]; L[1] = r2Env.sunDir[1]; L[2] = r2Env.sunDir[2];
    r2Cross(up, L, X); r2Norm(X); r2Cross(L, X, Y);
    c[0] = cam.x; c[1] = cam.y; c[2] = cam.z;
    tx = X[0] * c[0] + X[1] * c[1] + X[2] * c[2]; ty = Y[0] * c[0] + Y[1] * c[1] + Y[2] * c[2]; tz = L[0] * c[0] + L[1] * c[1] + L[2] * c[2];
    tx = floorf(tx / texel) * texel; ty = floorf(ty / texel) * texel;
    memset(lightV, 0, sizeof lightV);
    for (i = 0; i < 3; i++) { lightV[i * 4 + 0] = X[i]; lightV[i * 4 + 1] = Y[i]; lightV[i * 4 + 2] = L[i]; }
    lightV[12] = -tx; lightV[13] = -ty; lightV[14] = -tz - 90.0f; lightV[15] = 1;
    memset(lightP, 0, sizeof lightP);
    lightP[0] = 1.0f / R2_SHADOW_HALF; lightP[5] = 1.0f / R2_SHADOW_HALF; lightP[10] = -2.0f / 180.0f; lightP[14] = -1.0f; lightP[15] = 1;
    /* lightVP = lightP * lightV */
    for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) {
        float s = 0; int k;
        for (k = 0; k < 4; k++) s += lightP[k * 4 + j] * lightV[i * 4 + k];
        lightVP[i * 4 + j] = s;
    }
    {                                                   /* mapa cienia co druga klatke: swiat stoi, a cienie postaci spozniaja sie o 1 klatke (niewidoczne); macierz z klatki, w ktorej powstala */
        static float shadowVP[16]; static int shadowOdd, shadowW;
        static V3 shadowCam;
        if (fabsf(cam.x - shadowCam.x) + fabsf(cam.z - shadowCam.z) > 2.0f) r2ShadowForce = 1;     /* skok kamery (odrodzenie, obserwacja): od razu nowa mapa */
        if (r2Q < 2 || !shadowW || !(shadowOdd ^= 1) || r2ShadowForce) { shadowW = r2Q >= 2; r2ShadowForce = 0; shadowCam = cam; memcpy(shadowVP, lightVP, sizeof shadowVP); }
        else { memcpy(lightVP, shadowVP, sizeof shadowVP); goto shadowDone; }
    }
    if (r2Q >= 2) {                                     /* mapa cienia: tylko w pelnej jakosci */
        PROF_B(PF_SHADOW); PROF_GB(0);
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fShadow);
        glViewport(0, 0, R2_SHADOW, R2_SHADOW);
        glClear(GL_DEPTH_BUFFER_BIT);
        glMatrixMode(GL_PROJECTION); glLoadMatrixf(lightP);
        glMatrixMode(GL_MODELVIEW); glLoadMatrixf(lightV);
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(2.0f, 4.0f);
        r2KindCur = 0; r2Hd = 1;
        r2UseProgram(r2pDepth);
        sceneFn(1);
        glDisable(GL_POLYGON_OFFSET_FILL);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        PROF_GE(0); PROF_E(PF_SHADOW);
    }
shadowDone:
    if (r2Q >= 2) { r2KindCur = 0; r2Hd = 1; }        /* jak po przebiegu cienia: glowy 2.0 takze w klatkach bez nowej mapy cienia */

    /* --- glowny przebieg do bufora HDR */
    PROF_B(PF_SCENE); PROF_GB(1);
    r2BindFramebuffer(GL_FRAMEBUFFER, r2fScene);
    glViewport(0, 0, r2W, r2H);
    glClearColor(powf(sky[0], 2.2f), powf(sky[1], 2.2f), powf(sky[2], 2.2f), 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION); glLoadMatrixf(proj);
    glMatrixMode(GL_MODELVIEW); glLoadMatrixf(view);
    r2UseProgram(r2pLit);
    r2Tex2(1, r2tShadow);
    r2Tex2(0, r2tWhite);
    r2Tex2(2, r2tBomb);
    if (r2BombDirty) { glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, R2_BVIS, R2_BVIS, GL_RGBA, GL_UNSIGNED_BYTE, r2BombVis); r2BombDirty = 0; }
    r2Tex2(0, r2tWhite);
    r2Uniform1i(R2U(r2pLit, "uTex"), 0); r2Uniform1i(R2U(r2pLit, "uShadow"), 1); r2Uniform1i(R2U(r2pLit, "uBVis"), 2);
    r2Uniform4f(R2U(r2pLit, "uBomb"), r2Bomb[0], r2Bomb[1], r2Bomb[2], r2Bomb[3]);
    r2Uniform3f(R2U(r2pLit, "uBombCol"), r2BombCol[0], r2BombCol[1], r2BombCol[2]);
    r2Uniform2f(R2U(r2pLit, "uBVisO"), r2BombOrg[0], r2BombOrg[1]);
    r2UniformMatrix4fv(R2U(r2pLit, "uInvView"), 1, 0, inv);
    r2UniformMatrix4fv(R2U(r2pLit, "uLightVP"), 1, 0, lightVP);
    r2Uniform3f(R2U(r2pLit, "uSunDir"), L[0], L[1], L[2]);
    r2Uniform3f(R2U(r2pLit, "uSunCol"), r2Env.sunCol[0], r2Env.sunCol[1], r2Env.sunCol[2]);
    r2Uniform3f(R2U(r2pLit, "uSkyCol"), r2Env.skyCol[0], r2Env.skyCol[1], r2Env.skyCol[2]);
    r2Uniform3f(R2U(r2pLit, "uGroundCol"), r2Env.groundCol[0], r2Env.groundCol[1], r2Env.groundCol[2]);
    r2Uniform3f(R2U(r2pLit, "uFogCol"), r2Env.fogCol[0], r2Env.fogCol[1], r2Env.fogCol[2]);
    r2Uniform3f(R2U(r2pLit, "uCam"), cam.x, cam.y, cam.z);
    r2Uniform1f(R2U(r2pLit, "uShadowOn"), r2Q >= 2 ? 1.0f : 0.0f);
    r2Uniform1f(R2U(r2pLit, "uFogDen"), r2Env.fogDen);
    r2Uniform1f(R2U(r2pLit, "uTexel"), 1.0f / R2_SHADOW);
    {
        static const char *sn[8] = { "uSmoke[0]", "uSmoke[1]", "uSmoke[2]", "uSmoke[3]", "uSmoke[4]", "uSmoke[5]", "uSmoke[6]", "uSmoke[7]" };
        static const char *sk[8] = { "uSmokeK[0]", "uSmokeK[1]", "uSmokeK[2]", "uSmokeK[3]", "uSmokeK[4]", "uSmokeK[5]", "uSmokeK[6]", "uSmokeK[7]" };
        for (i = 0; i < r2SmokeN; i++) {
            r2Uniform4f(R2U(r2pLit, sn[i]), r2Smoke[i][0], r2Smoke[i][1], r2Smoke[i][2], r2Smoke[i][3]);
            r2Uniform1f(R2U(r2pLit, sk[i]), r2Smoke[i][4]);
        }
        r2Uniform1i(R2U(r2pLit, "uSmokeN"), r2SmokeN);
        r2Uniform3f(R2U(r2pLit, "uSmokeCol"), r2SmokeCol, r2SmokeCol, r2SmokeCol * 1.04f);
    }
    r2ActiveTexture(GL_TEXTURE0);
    r2Mat(1.0f, 0.0f, 0); r2TexFlag(0);
    sceneFn(0);

    r2BindFramebuffer(GL_FRAMEBUFFER, r2fScene);
    if (weaponFn) {                                  /* bron w przednim 2% glebi (bez czyszczenia bufora): SSAO liczy cien z broni, nie ze swiata za nia */
        r2Uniform1f(R2U(r2pLit, "uShadowOn"), 0.0f);
        r2Uniform1i(R2U(r2pLit, "uSmokeN"), 0);          /* bron widac w dymie (jak w CS) */
        r2Mat(0.55f, 0.0f, 0);
        weaponKeepDepth = 1; glDepthRange(0.0, 0.02);
        weaponFn();
        glDepthRange(0.0, 1.0); weaponKeepDepth = 0;
    }
    /* glebia (swiat + bron) dla SSAO */
    if (r2Q >= 2) {
        r2BindFramebuffer(GL_READ_FRAMEBUFFER, r2fScene);
        r2BindFramebuffer(GL_DRAW_FRAMEBUFFER, r2fDepthCopy);
        r2BlitFramebuffer(0, 0, r2W, r2H, 0, 0, r2W, r2H, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fScene);
    }
    r2UseProgram(0); r2Hd = 0; r2KindCur = 0;
    r2Mat(1.0f, 0.0f, 0); r2TexFlag(0);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glDisable(GL_DEPTH_TEST); glDisable(GL_BLEND);
    PROF_GE(1); PROF_E(PF_SCENE); PROF_B(PF_POST); PROF_GB(2);

    /* --- bloom: jasne punkty do polowy, rozmycie w dwoch rozdzielczosciach */
    if (r2Q >= 1) {
        r2UseProgram(r2pBright);
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fBloom[0]); glViewport(0, 0, r2BW, r2BH);
        r2Tex2(0, r2tScene); r2Uniform1i(R2U(r2pBright, "uScene"), 0); r2Uniform2f(R2U(r2pBright, "uPx"), 0.5f / r2W, 0.5f / r2H);
        r2Quad();
        r2UseProgram(r2pBlur);
        r2Uniform1i(R2U(r2pBlur, "uScene"), 0);
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fBloom[1]); r2Tex2(0, r2tBloom[0]); r2Uniform2f(R2U(r2pBlur, "uDir"), 1.0f / r2BW, 0); r2Quad();
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fBloom[0]); r2Tex2(0, r2tBloom[1]); r2Uniform2f(R2U(r2pBlur, "uDir"), 0, 1.0f / r2BH); r2Quad();
        glViewport(0, 0, r2QW, r2QH);
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fBloom[2]); r2Tex2(0, r2tBloom[0]); r2Uniform2f(R2U(r2pBlur, "uDir"), 0, 0); r2Quad();
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fBloom[3]); r2Tex2(0, r2tBloom[2]); r2Uniform2f(R2U(r2pBlur, "uDir"), 1.6f / r2QW, 0); r2Quad();
        r2BindFramebuffer(GL_FRAMEBUFFER, r2fBloom[2]); r2Tex2(0, r2tBloom[3]); r2Uniform2f(R2U(r2pBlur, "uDir"), 0, 1.6f / r2QH); r2Quad();
    }

    /* --- SSAO + bloom + tonemapping do bufora LDR */
    glViewport(0, 0, r2W, r2H);
    r2UseProgram(r2pGrade);
    r2BindFramebuffer(GL_FRAMEBUFFER, r2fLdr);
    r2Tex2(0, r2tScene); r2Tex2(1, r2tDepthCopy); r2Tex2(2, r2tBloom[0]); r2Tex2(3, r2tBloom[2]);
    r2Uniform1i(R2U(r2pGrade, "uScene"), 0); r2Uniform1i(R2U(r2pGrade, "uDepth"), 1);
    r2Uniform1i(R2U(r2pGrade, "uBloomA"), 2); r2Uniform1i(R2U(r2pGrade, "uBloomB"), 3);
    r2Uniform2f(R2U(r2pGrade, "uPx"), 1.0f / r2W, 1.0f / r2H);
    r2Uniform4f(R2U(r2pGrade, "uProj"), 1.0f / proj[0], 1.0f / proj[5], near_, far_);
    r2Uniform1f(R2U(r2pGrade, "uAo"), r2Q >= 2 ? AOVAL : 0.0f);
    r2Uniform1f(R2U(r2pGrade, "uBloomOn"), r2Q >= 1 ? 1.0f : 0.0f);
    r2Uniform1f(R2U(r2pGrade, "uExposure"), r2Env.exposure);
    r2UniformMatrix4fv(R2U(r2pGrade, "uInvView"), 1, 0, inv);
    r2Uniform1i(R2U(r2pGrade, "uSmokeN"), r2SmokeN);
    {
        static const char *sn[8] = { "uSmoke[0]", "uSmoke[1]", "uSmoke[2]", "uSmoke[3]", "uSmoke[4]", "uSmoke[5]", "uSmoke[6]", "uSmoke[7]" };
        static const char *sk[8] = { "uSmokeK[0]", "uSmokeK[1]", "uSmokeK[2]", "uSmokeK[3]", "uSmokeK[4]", "uSmokeK[5]", "uSmokeK[6]", "uSmokeK[7]" };
        for (i = 0; i < r2SmokeN; i++) { r2Uniform4f(R2U(r2pGrade, sn[i]), r2Smoke[i][0], r2Smoke[i][1], r2Smoke[i][2], r2Smoke[i][3]); r2Uniform1f(R2U(r2pGrade, sk[i]), r2Smoke[i][4]); }
    }
    r2Quad();

    /* --- FXAA na ekran */
    r2UseProgram(r2pFxaa);
    r2BindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    r2Tex2(0, r2tLdr);
    r2Uniform1i(R2U(r2pFxaa, "uScene"), 0); r2Uniform2f(R2U(r2pFxaa, "uPx"), 1.0f / r2W, 1.0f / r2H);
    r2Quad();
    r2UseProgram(0);
    PROF_GE(2); PROF_E(PF_POST);
    r2ActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    (void)r2Det3;
}

/* ---------------------------------------------------------------- portrety w interfejsie (listy graczy, lista zabojstw, miniatury)
 * Rysowane po koncowym obrazie, wiec bez cienia mapy i mgly: swiatlo studyjne ze stalego kierunku w ukladzie kamery portretu, ten sam shader co postacie w swiecie. */
static void r2PortraitBegin(void)
{
    static const float I[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
    float L[3] = { -0.45f, 0.55f, 0.70f }, l = sqrtf(L[0] * L[0] + L[1] * L[1] + L[2] * L[2]);
    r2UseProgram(r2pLit);
    r2Uniform1i(R2U(r2pLit, "uTex"), 0); r2Uniform1i(R2U(r2pLit, "uShadow"), 1);
    r2Uniform4f(R2U(r2pLit, "uBomb"), 0, 0, 0, 0);
    r2UniformMatrix4fv(R2U(r2pLit, "uInvView"), 1, 0, I);
    r2UniformMatrix4fv(R2U(r2pLit, "uLightVP"), 1, 0, I);
    r2Uniform3f(R2U(r2pLit, "uSunDir"), L[0] / l, L[1] / l, L[2] / l);
    r2Uniform3f(R2U(r2pLit, "uSunCol"), 2.6f, 2.4f, 2.15f);
    r2Uniform3f(R2U(r2pLit, "uSkyCol"), 0.62f, 0.68f, 0.82f);
    r2Uniform3f(R2U(r2pLit, "uGroundCol"), 0.30f, 0.26f, 0.22f);
    r2Uniform3f(R2U(r2pLit, "uFogCol"), 0, 0, 0);
    r2Uniform3f(R2U(r2pLit, "uCam"), 0, 0, 0);
    r2Uniform1f(R2U(r2pLit, "uShadowOn"), 0.0f);
    r2Uniform1f(R2U(r2pLit, "uFogDen"), 0.0f);
    r2Uniform1f(R2U(r2pLit, "uLdr"), 1.0f);
    r2KindCur = 0; r2Hd = 1;
    r2Mat(1.0f, 0.0f, 0); r2TexFlag(0);
}
static void r2PortraitEnd(void)
{
    r2Uniform1f(R2U(r2pLit, "uLdr"), 0.0f);
    r2UseProgram(0); r2Hd = 0; r2KindCur = 0;
    r2Mat(1.0f, 0.0f, 0); r2TexFlag(0);
}
