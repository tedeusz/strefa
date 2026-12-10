/* STREFA - prosta strzelanka FPS dla Windows (Win32 + OpenGL 1.1, bez zewnetrznych bibliotek).
 * Wersja 1.9. Pliki: wrecz.h, rany.h, listy.h, przedmioty.h, rzuty.h, lupy.h, strefa.c, postacie.h, bron.h, arsenal.h, walka.h, boty.h, tryb.h, bomba.h, mapy.h, swiat.h,
 *   dzwieki.h (strzaly), muzyka.h, glosy.h, okrzyki.h + okrzyki.bin (z tools/okrzyki.py)
 * Kompilacja (MinGW-w64):
 *   x86_64-w64-mingw32-gcc -O2 -municode -mwindows -static strefa.c -o Strefa-1.9.exe -lopengl32 -lgdi32 -lwinmm -luser32
 * Android (budowany na zadanie): katalog android/, pliki tylko dla niego; w kodzie gry pod STREFA_ANDROID.
 */
#ifdef STREFA_ANDROID
#include "android/platform.h"
#else
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <GL/gl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#endif

#ifndef STREFA_ANDROID
/* budowa listy wyświetlania w toku (listy nie mogą się zagnieżdżać: pamięć podręczna brył wtedy nie zapisuje nowych list) */
static int listBuild;
#define glNewList(l, m) (listBuild++, glNewList(l, m))
#define glEndList() (glEndList(), listBuild--)
#endif

#define PI 3.14159265f
#define MWMAX 96                /* najwieksza mapa: pola */
#define MHMAX 160
#define MW (mapSet[curMap].w)   /* rozmiar biezacej mapy; tryb szybki 32 x 38, klasyczny wiekszy */
#define MH (mapSet[curMap].h)
static float MSC = 1.0f;     /* skala mapy do metrow: 1, a dla Rezydencji 1/2,78 (dom w skali projektu, siatka pol 0,72 m, ludzie i bron w metrach) */
static float CELL = 2.0f;    /* bok pola mapy: 2 m, w mapie realnej 2 m * MSC */
#define WALL_H 3.6f
#define MAX_BOX (MWMAX*MHMAX)
#define MAX_BOTS 20                /* normalnie 9 botow + gracz; w grze sieciowej do 19 innych graczy */
#define PLAYER MAX_BOTS            /* numer gracza wsrod uczestnikow */
#define SIDE_DARK 0
#define SIDE_LIGHT 1
#define EYE_STAND 1.65f
#define EYE_CROUCH 1.05f
#define JUMP_SPEED 5.687f  /* szczyt 1,155 m, tak samo przy kazdym odswiezaniu ekranu */
#define CROUCH_TUCK 0.30f   /* jak w CS: kucniecie w locie podciaga nogi o polowe roznicy wysokosci */
#define DUCK_TIME 0.20f     /* po tym czasie na ziemi kucasz juz w pelni i skok nic nie zyskuje */
#define RADIUS (MSC < 1.0f ? 0.25f : 0.35f)   /* w mapie realnej: realna szerokosc czlowieka (0,5 m), bo drzwi maja 0,72 m */
#define FREEZE_TIME 10.0f   /* na starcie rundy nikt sie nie rusza i nie strzela */
#define BUY_TIME 20.0f      /* tyle sekund po starcie mozna jeszcze kupowac */
#define ROUND_TIME 115.0f   /* 1:55 */
#define BOMB_TIME 40.0f
#define PLANT_TIME 3.2f
#define DEFUSE_TIME 10.0f
#define DEFUSE_KIT 5.0f
#define OVER_TIME 6.0f      /* pauza po rundzie */
#define HALF_ROUNDS 12      /* po tylu rundach zmiana stron */
#define WIN_ROUNDS 13
#define BLAST_DAMAGE 500.0f
#define BLAST_RADIUS 33.0f
#define KIT_PRICE 400
#define START_MONEY 800
#define MAX_MONEY 16000
#define MAX_NADES 8
#define MAX_CLOUDS 8
#define SMOKE_TIME 15.0f
#define THROW_FAR 1.5f                /* mocny rzut: tyle razy szybciej niz sredni, doleci ok. 2x dalej */

#include "mapy.h"
static int curMap;
static const MapDef *mapSet = MAPS;           /* tryb szybki: MAPS, klasyczny: CLASSIC */
/* mapa realna (Rezydencja w trybie klasycznym): uklad zapisany w skali 2,78 (pole 2 m), w grze zmniejszany do metrow */
static float mapRealScale(const MapDef *m) { return m->lvl && !wcscmp(m->name, L"Rezydencja") ? 1.0f / 2.78f : 1.0f; }
/* dekoracje biezacej mapy w metrach (dla mapy realnej przeskalowana kopia) */
static const Deco *(*const mapDecoRaw)(const MapDef *, int *) = mapDeco;
static const Deco *mapDecoS(const MapDef *m, int *n)
{
    static Deco *buf; static int bufN; static const MapDef *bufMap; static float bufS;
    float s = mapRealScale(m);
    const Deco *d = mapDecoRaw(m, n);
    int i;
    if (s == 1.0f || !d) return d;
    if (bufMap != m || bufS != s) {
        free(buf); buf = (Deco *)malloc(sizeof(Deco) * (*n ? *n : 1)); bufN = *n; bufMap = m; bufS = s;
        for (i = 0; i < bufN; i++) { buf[i] = d[i]; buf[i].x *= s; buf[i].y *= s; buf[i].z *= s; buf[i].w *= s; buf[i].h *= s; buf[i].d *= s; }
    }
    *n = bufN;
    return buf;
}
#define mapDeco mapDecoS

typedef struct { float x, y, z; } V3;
typedef struct { V3 mn, mx; int tex; } Box;
typedef struct {
    V3 pos;
    float yaw, hp, react, cool, think, dead, walk, flash;
    float armor, blind;      /* kamizelka; czas oslepienia */
    int helmet;
    int alive, ch, side;     /* ch: numer postaci */
    int money, pri, sec, kit, shots, kills, deaths;
    float peek;                        /* ile czeka po uslyszeniu rozbrajania, zanim wyjdzie (0: jeszcze nie slyszal) */
    int target;              /* widziany przeciwnik albo -1 */
    int post, route, stage, anchor;      /* przydzial: 0 A, 1 B, 2 srodek */
    int angler, reload;                  /* trzyma kat w tej rundzie; wlasnie zaczal przeladowywac */
    int burst, running;                  /* ile strzalow zostalo w serii; biegnie, wiec go slychac */
    float stride;                        /* droga od ostatniego kroku (do odglosow) */
    float walkT, dodge, dodgeDir, moveT; /* wykrywanie zaklinowania; ominiecie w bok; kiedy zmienic stanowisko */
    V3 walkFrom;
    float still, hide, lasthp;           /* ile stoi nieruchomo; ile jeszcze siedzi za oslona */
    V3 hidePos, angle;
    float hunt, seen, strafe, lookT;
    V3 last, hold, goal, off, look;
    int smoke;                           /* ma granat dymny */
    int cloud, cloudDo;                  /* o ktorej chmurze juz zdecydowal i co robi */
    int aid;                             /* kolega sie strzela: 0 nic, 1 idzie pomoc, 2 sie chowa */
    float aidT, rotT;                    /* ile trwa ta decyzja; od kiedy chce zmienic bombsite */
    V3 aidPos;
    V3 vel;                              /* predkosc: bot rozpedza sie i hamuje */
    float aimYaw, turnV;                 /* dokad chce patrzec; predkosc obrotu (yaw to rzeczywisty kierunek) */
    float lost, side1;                   /* ile jeszcze celuje tam, gdzie zniknal wrog; w ktora strone byl ostatni krok */
    int detour;                          /* Jasny idzie najpierw przez punkt 'W' z dekoracji mapy (inna droga niz reszta) */
    int rotTo;                           /* bombsite+1, na ktory ma przejsc po okrzyku "widze bombe" (0: nic); czeka na koniec walki */
    float rotWait, seeBomb;              /* ile juz czeka z ta zmiana; ile nieprzerwanie widzi bombe */
    int lad, ladUp;                      /* drabina+1, na ktorej wisi (0: zadna); w gore? (drabiny.h) */
    float ladS;                          /* przesuniecie wzdluz drabiny */
    int via;                             /* wezel posredni drogi w tej rundzie (-1: najkrotsza droga): dluzsza, bezpieczniejsza albo z flanki */
    int viaMode;                         /* 0 prosto, 1 bezpieczniej (z dala od wroga), 2 z flanki (zaskoczenie) */
    int push;                            /* Jasny wyszedl naprzod na zasadzke (taktyka rundy) */
    int viaSkip;                         /* Ciemny: po wezle posrednim od razu do wejscia na bombsite (bez punktu drogi przy starcie) */
} Bot;
enum { LP_SPLIT, LP_STACK_A, LP_STACK_B, LP_PUSH };
static int lightPlan;                    /* taktyka Jasnych w tej rundzie */
#ifdef STREFA_ANDROID                  /* siec tylko w Windows (siec.h) */
#define netOn 0
#define netSendFire(o, d, n) ((void)0)
#define netSendKnife(h) ((void)0)
#define netSendWeapon(w) ((void)0)
#define netSendReload() ((void)0)
#define netSendPick(w) ((void)0)
#define netBuyOpen() 0
#else
static int netOn;                      /* trwa mecz sieciowy: ruch i trafienia rozstrzyga serwer */
static void netSendFire(V3 o, const V3 *d, int n);
static void netSendKnife(int heavy);
static void netSendWeapon(int w);
static void netSendReload(void);
static void netSendPick(int w);
static int netBuyOpen(void);
#endif
typedef struct { V3 a, b; float life; } Tracer;
typedef struct { V3 p, v; float life; float r, g, bl; } Particle;
typedef struct { V3 p, v; float fuse, spin; int type, live; } Nade;     /* granat w locie */
typedef struct { V3 p; float t; int id; } Cloud;                         /* chmura dymu; id: kolejny numer */

static Box boxes[MAX_BOX];
static int nbox;
static Bot bots[MAX_BOTS];
static int nbots;
static Tracer tracers[64];
static Particle parts[256];

static V3 ppos;
static float pvy, yaw, pitch, php, eye = EYE_STAND, recoil, shootCool, reloadT, dmgFlash, hitMark, bobT, stepT, msgT;
static float miniT, miniFlinch, miniHp;     /* animacja miniatury */
static float duckT;         /* jak dlugo kucasz */
static int airDuck;         /* nogi juz podkurczone (albo skok z pelnego kucniecia) */
static int airSlow;         /* skok z pelnych kucek jest powolny */
static int onGround, kills, headshots, roundNo, difficulty = 2;
static int onLadder = -1;              /* na ktorej drabinie wisi gracz (drabiny.h), -1: na zadnej */
static float ladCool, ladK, ladPh;     /* po zejsciu chwila bez lapania; wygladzone 0..1 wiszenia; faza wspinania */
#define LAD_ACC 0.8f                   /* kara celnosci na drabinie: tyle skoku */
static V3 pMove;                    /* predkosc chodzenia gracza (m/s, plasko) w tej klatce: wplywa na zasieg rzutu */

/* Mnoznik predkosci rzutu: ruch w kierunku rzutu (bieg do +25% zasiegu, chod proporcjonalnie mniej, do tylu skraca, bokiem bez zmiany)
 * i skok (jump throw, +50% zasiegu; ciala niesie sie bez skoku). Zasieg rosnie szybciej niz predkosc, wiec mnoznik zasiegu na potege 0,87. */
#define RUN_SPEED_REF 5.8f
static float throwBoost(int allowJump)
{
    float along = (pMove.x * sinf(yaw) - pMove.z * cosf(yaw)) / RUN_SPEED_REF, range;
    if (along > 1.0f) along = 1.0f;
    if (along < -1.0f) along = -1.0f;
    range = 1.0f + 0.25f * along + (allowJump && !onGround ? 0.5f : 0.0f);
    return powf(range, 0.87f);
}
/* skad dostales: czerwony luk przy celowniku od tej strony (jak w CS), gasnie po chwili */
#define HURT_MARKS 4
#define HURT_TIME 1.8f
static struct { V3 from; float t, power; int who; } hurtMark[HURT_MARKS];

/* who: kto zadal (kolejny cios tej samej osoby odswieza jej luk), -1 wybuch */
static void hurtFrom(V3 from, float dmg, int who)
{
    int i, best = 0;
    float power = dmg / 60.0f;
    for (i = 0; i < HURT_MARKS; i++) {
        if (who >= 0 && hurtMark[i].t > 0 && hurtMark[i].who == who) { best = i; break; }
        if (hurtMark[i].t < hurtMark[best].t) best = i;
    }
    power = power > 1 ? 1 : power;
    if (hurtMark[best].t > 0 && hurtMark[best].who == who && who >= 0 && hurtMark[best].power > power) power = hurtMark[best].power;
    hurtMark[best].from = from;              /* skad padl cios; nie sledzi tego, kto potem odszedl */
    hurtMark[best].t = HURT_TIME;
    hurtMark[best].power = power;
    hurtMark[best].who = who;
}
static wchar_t msg[128];

enum { ST_MENU, ST_PLAY, ST_PAUSE, ST_END, ST_SELECT, ST_MAP, ST_NET, ST_LOBBY };
enum { PH_FREEZE, PH_LIVE, PH_OVER };
enum { BOMB_CARRIED, BOMB_DROPPED, BOMB_PLANTED, BOMB_DEFUSED, BOMB_EXPLODED };
static int playerChar = 4, mouseX, mouseY, mouseDownR, mousePressedR;
static float deployT, swingT;        /* wyciaganie broni; czas do trafienia nozem */
static int swingHeavy;
static int state = ST_MENU;

#ifndef STREFA_ANDROID
static HWND hwnd;
static HDC hdc;
#endif
static int winW = 1280, winH = 720, running = 1, focused = 1, fullscreen = 0;
static int keys[256], pressed[256], mouseDown, mousePressed, mouseDX, mouseDY, wheel;
static wchar_t typed[32];                 /* wpisane znaki (WM_CHAR) w oknach gry sieciowej */
static int ntyped;
static float sens = 0.0004f;

static GLuint fontSmall, fontBig, fontTiny, fontList;     /* fontList: wieksza mala czcionka list druzyn (tylko Windows) */

/* ---------------------------------------------------------------- matematyka */
static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static float frand(void) { return (float)rand() / (float)RAND_MAX; }
static V3 v3(float x, float y, float z) { V3 v = { x, y, z }; return v; }
static V3 add(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static V3 sub(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static V3 mul(V3 a, float s) { return v3(a.x * s, a.y * s, a.z * s); }
static float len(V3 a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
static V3 norm(V3 a) { float l = len(a); return l > 1e-6f ? mul(a, 1.0f / l) : a; }
static V3 dirFrom(float y, float p) { return v3(sinf(y) * cosf(p), sinf(p), -cosf(y) * cosf(p)); }

#define MAX_ROUND_KILLS 10
static int nRoundKills[MAX_BOTS + 1], roundKillCh[MAX_BOTS + 1][MAX_ROUND_KILLS], roundKillMate[MAX_BOTS + 1][MAX_ROUND_KILLS];
static int bloodLook;                         /* zakrwawiona twarz rysowanej postaci (poziomy jak na miniaturce) */
static float accSpeed, landPen;               /* predkosc liczona dla celnosci (gasnie jak przy hamowaniu) i kara po ladowaniu */
static float sprawl, throwArm, pushArm, kickLeg;  /* poza modelu: upadek; reka w zamachu; popchniecie; kopniak */
static float climbK, climbPh;                        /* poza modelu: wspinaczka po drabinie (0..1) i jej faza */
static float rayTerrain(V3 o, V3 d, float maxd, V3 *n);      /* w poziomy.h */
static float lvlTop;
#include "profil.h"                           /* profiler F8: czas faz klatki i karty graficznej */
static int weaponKeepDepth;                    /* R2: bron w waskim zakresie glebi zamiast czyszczenia bufora - SSAO widzi bron, nie swiat za nia */
#if defined(STREFA_R2) && !defined(STREFA_ANDROID)
#include "r2.h"                               /* silnik 2.0: shadery, cienie, HDR (patrz docs/silnik-2.md) */
#define R2_BUILD 1
#else
#define r2Active() 0
#endif
#include "slady.h"
#include "postacie.h"
#ifdef R2_BUILD
#include "gltf.h"                                /* modele glTF 2.0: siatki, szkielet, animacje (ext/cgltf.h, ext/stb_image.h) */
#include "twarz.h"                               /* glowy postaci 2.0: rzezbiona twarz, oczy, wlosy (docs/silnik-2.md) */
static void (*gltfHook)(void);                   /* haczyk testowy: dodatkowe rysowanie w scenie 3D (tylko testy) */
#endif
#include "bron.h"
static Knife knife;
#include "arsenal.h"
#include "odrzut.h"
#include "ogladanie.h"
#include "bomba.h"
#include "przedmioty.h"
#include "reka.h"

static int weapon = W_GLOCK, lastWeapon = W_KNIFE, mag[W_COUNT], res[W_COUNT];
static int money, helmet, priW = -1, secW = W_GLOCK, nade[3];
static int nadeArm;                        /* odbezpieczony granat: 1 lewy (mocno), 2 prawy (slabo), 3 oba (srednio) */
static int buyMenu, buySide, bought[16], nBought, lastBought[16], nLastBought, zoom, rezoom;
static float armor, roundT, freezeT, flashT, whiteT, popT, hitT, throwT, boomT;
static wchar_t popText[64], hitText[64];
#define DEADCAM_TIME 3.0f
static float deadCamT;                                  /* ogladanie szydercy po wlasnej smierci */
static int deadCamCh, deadCamSide, deadCamMock;
static float deadCamHp;
static int deadCamId;
static wchar_t deadCamName[48], deadCamWith[48];
static float deadCamAge;                                  /* czas animacji szydercy: biegnie dalej, gdy trafienie wydluza okienko */
static float deadCamHitT = -1;                            /* >= 0: tyle sekund temu szydzacy dostal */
static int deadCamPart, deadCamLat, deadCamBack, deadCamFatal, deadCamFall, deadCamBlast;
static float deadCamDmg;
static wchar_t deadCamBy[64];
#define JOY_TIME 3.6f
static float joyT, joyAge;                                /* super radosc: po smierci gracza jego przedmiot kogos zabil */
static int joyCh;
static wchar_t joyVictim[48], joyWith[48];
static Nade flying[MAX_NADES];
static Cloud clouds[MAX_CLOUDS];
static V3 boomPos;

/* ------------------------------------------------------------ stan meczu */
static int specAuto = 1;      /* obserwowanie: kamera sama idzie za najbardziej zaangazowanym (reczne przelaczenie wylacza) */
static int playerSide, pdead, pkit, pkills, pdeaths, halftime, spectate, playerOut;   /* playerOut: tylko boty (testy) */
#include "wstrzas.h"
static int score[2], lossN[2];              /* 0: druzyna gracza, 1: przeciwna */
static int phase, winnerSide, roundIncome, blastTaken, timeOut;
static float phaseT, nukeT;
static wchar_t winWhy[96];
static int bombState, bombCarrier = -1, bombSite, bombPlanted, defuser = -1, codeShown;
static float bombT, plantT, defuseT, beepT, dropDelay, bombYaw;
static float beepGap;                       /* odstep od ostatniego pikniecia: dioda blyska razem z nim */
static V3 bombPos;
static int darkSite, cloudSerial;
/* co wiedza Jasni o bombsite'ach: ile jeszcze "slychac" walke przy A i B oraz ktorych ciemnych widac na radarze */
static int dmgFall;                                /* trwa zabicie upadkiem: w tabeli zabojstw "upadek" zamiast broni */
#define FALL_SAFE 2.3f                              /* spadek do tylu metrow nie boli (skok, skrzynie, schody) */
#define FALL_PER_M 35.7f                            /* ponad: 25 HP przy 3,0 m (gzyms nad A na Nuke), wyzej wiecej, nizej mniej, ok. 5,3 m zabija */
static float fallPeak;
static float siteNoise[2], spotT[MAX_BOTS + 1], smokedEntry[2][2], playerFought;
static int spotSite[MAX_BOTS + 1];
typedef struct { wchar_t a[24], b[24], w[24], h[24]; float t; int aSide, bSide, mine; int aCh, bCh, hCh, wid, head; const void *item; } Feed;     /* h: asystent; *Ch: postacie do rysunkow, wid: bron, item: rzucony/trzymany przedmiot */
static Feed feed[5];

#include "okrzyki.h"                          /* teksty i polozenie okrzykow w okrzyki.bin */
#include "bole.h"                             /* krzyki po trafieniu przedmiotem, w bole.bin */
#include "zgony.h"                            /* odglosy smierci, w zgony.bin */
#include "komunikaty.h"                       /* podziekowania i komunikaty o bombie, w komunikaty.bin */
#include "widze.h"                             /* okrzyk "widze bombe", 1 na postac, w widze.bin */
#define NCRY 6                                 /* tyle osob moze naraz krzyczec z bolu albo umierac */
static int musicOn = 1;

/* ---------------------------------------------------------------- dzwiek (wlasny mikser) */
#define RATE 22050
#define NBUF 4
#define BUFS 512
#define NVOICE 32
enum { S_HIT, S_HURT, S_RELOAD, S_FOOT, S_JUMP = S_FOOT + 4, S_LAND, S_KILL, S_EMPTY, S_SLASH, S_CLICK, S_RUNG, S_DOOR,
       S_BOOM, S_BANG, S_SMOKE, S_BUY, S_BEEP, S_KEY, S_DEFUSE, S_NUKE, S_THUD,
       S_GLASS, S_CRASH, S_POP, S_SPLASH, S_ZAP, S_CLANG,                                    /* zniszczalne przedmioty map (niszcz.h) */
       S_GUN, S_END = S_GUN + 23, S_PRAISE, S_BRAVO, S_COUNT };          /* S_GUN + (bron - W_GLOCK): wlasny odglos kazdej broni */
static short *snd[S_COUNT];
static int sndLen[S_COUNT];
#include "przestrzen.h"
/* world: dzwiek z miejsca at (slychac z ktorej strony); bez tego gra "w glowie", po rowno */
static struct { int id, pos; float vol; int world; V3 at; Spat sp; } voice[NVOICE];
#ifndef STREFA_ANDROID
static HWAVEOUT wo;
static WAVEHDR hdr[NBUF];
#endif
static short wbuf[NBUF][BUFS * 2];          /* stereo: lewy, prawy, na zmiane */
static int audioOk = 0;

#include "dzwieki.h"
#include "muzyka.h"
#include "kroki.h"
#include "fanfary.h"
#include "napiecie.h"

/* glos z okrzyki.bin (IMA ADPCM), wbudowany w exe */
#ifdef _WIN32
__asm__(".section .rdata,\"dr\"\n"
#else
__asm__(".section .rodata\n"
#endif
        ".balign 4\n.globl tauntData\ntauntData:\n.incbin \"okrzyki.bin\"\n"
        ".balign 4\n.globl painData\npainData:\n.incbin \"bole.bin\"\n"
        ".balign 4\n.globl deathData\ndeathData:\n.incbin \"zgony.bin\"\n"
        ".balign 4\n.globl komData\nkomData:\n.incbin \"komunikaty.bin\"\n"
        ".balign 4\n.globl widzeData\nwidzeData:\n.incbin \"widze.bin\"\n.text\n");
extern const unsigned char tauntData[], painData[], deathData[], komData[], widzeData[];

#ifdef R2_BUILD
/* glowy postaci z MakeHuman (glTF, CC0) spakowane przez tools/pakuj_glowy.py: uint32 liczba, pary (przesuniecie, rozmiar), dane */
__asm__(
#ifdef _WIN32
        ".section .rdata,\"dr\"\n"
#else
        ".section .rodata\n"
#endif
        ".balign 4\n.globl glowyData\nglowyData:\n.incbin \"glowy.bin\"\n.text\n");
/* modele broni z Blendera (tools/modele), patrz bron3d.h */
__asm__(
#ifdef _WIN32
        ".section .rdata,\"dr\"\n"
#else
        ".section .rodata\n"
#endif
        ".balign 4\n.globl bron3dData\nbron3dData:\n.incbin \"bron3d.glb\"\n.globl bron3dEnd\nbron3dEnd:\n.text\n");
extern const unsigned char glowyData[];
static const unsigned char *glowyGet(int id, size_t *size)
{
    unsigned n = *(const unsigned *)glowyData;
    if (id < 0 || (unsigned)id >= n) return 0;
    *size = ((const unsigned *)glowyData)[2 + id * 2];
    return glowyData + ((const unsigned *)glowyData)[1 + id * 2];
}
#endif

typedef struct { const unsigned char *data; int on, at, left, pred, idx; float cur, next, frac, vol; int world; Spat sp; int radio, age; float hp, lp1, lp2; } Talk;
static Talk talk, own, cry[NCRY];            /* talk: okrzyk bota, own: okrzyk gracza (E), cry: bol i smierc */
static Talk thanks, sky, warn;                /* podziekowanie; glos "z nieba" o bombie; okrzyk "widze bombe" */
static short *music;                                  /* petla muzyki biezacej mapy */
static int musicLen, musicPos, musicMap = -1, musicSettle;

static int talkDecode(Talk *t)
{
    static const int STEP_T[89] = { 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66,
        73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
        724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026,
        4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350,
        22385, 24623, 27086, 29794, 32767 };
    static const int MOVE[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };
    int code, step, delta;
    if (t->left <= 0) return 0;
    code = (t->data[t->at >> 1] >> ((t->at & 1) * 4)) & 15;
    t->at++;
    t->left--;
    step = STEP_T[t->idx];
    delta = (step >> 3) + (code & 4 ? step : 0) + (code & 2 ? step >> 1 : 0) + (code & 1 ? step >> 2 : 0);
    t->pred += code & 8 ? -delta : delta;
    t->pred = t->pred > 32767 ? 32767 : t->pred < -32768 ? -32768 : t->pred;
    t->idx += MOVE[code & 7];
    t->idx = t->idx < 0 ? 0 : t->idx > 88 ? 88 : t->idx;
    return t->pred;
}

static void startTalk(Talk *t, const unsigned char *data, const Taunt *line, float vol)
{
    memset(t, 0, sizeof(*t));
    t->data = data;
    t->at = line->at * 2;                             /* w polowkach bajtu */
    t->left = line->n;
    t->vol = vol;
    t->on = 1;
}

static void playTaunt(int ch, int line, float vol) { startTalk(&talk, tauntData, &TAUNT[ch][line], vol); }
static void stopTaunt(void) { talk.on = 0; }
static void playOwn(int ch, int line, float vol) { startTalk(&own, tauntData, &TAUNT[ch][line], vol); }
static void stopOwn(void) { own.on = 0; }
static void tauntVolume(float vol) { talk.vol = vol; }
static void playCry(int slot, int ch, int line, float vol) { startTalk(&cry[slot], painData, &PAIN[ch][line], vol); }
static void playDeath(int slot, int ch, int line, float vol) { startTalk(&cry[slot], deathData, &DEATH[ch][line], vol); }
static void stopCry(int slot) { cry[slot].on = 0; }
static void playThanks(int ch, int line, float vol) { startTalk(&thanks, komData, &THANK[ch][line], vol); }
static void stopThanks(void) { thanks.on = 0; }
static void playWarn(int ch, int kind, float vol) { startTalk(&warn, widzeData, &SEEBOMB[ch][kind], vol); warn.radio = kind != BMB_JOY; }   /* okrzyki o bombie: radio; radosc po zgonie: wlasny glos */
static void stopWarn(void) { warn.on = 0; }
static void warnVolume(float vol) { warn.vol = vol; }
static void playSky(int k) { startTalk(&sky, komData, &SKY_LINE[k], 0.95f); }     /* slysza wszyscy, takze przy wylaczonych okrzykach */
static void cryVolume(int slot, float vol) { cry[slot].vol = vol; }

/* nastepna probka glosu: mocno podbita, szczyty miekko przyciete */
static float talkSample(Talk *t)
{
    float v;
    t->frac += (float)TAUNT_RATE / RATE;
    while (t->frac >= 1.0f) { t->frac -= 1.0f; t->cur = t->next; t->next = (float)talkDecode(t); }
    v = (t->cur + (t->next - t->cur) * t->frac) * 1.5f;
    if (t->left <= 0) t->on = 0;
    if (t->radio) {                                   /* lekko radiowo: pasmo ok. 350-3200 Hz, delikatne przesterowanie, szum i trzask nadawania */
        static unsigned rnd = 12345u;
        float hiss, band;
        rnd = rnd * 1664525u + 1013904223u;
        hiss = ((int)(rnd >> 16) - 32768) * (1.0f / 32768.0f);
        t->hp += (v - t->hp) * 0.045f;                /* dolnoprzepust sledzacy wolne skladowe, odjety = gorny przepust */
        band = v - t->hp;
        t->lp1 += (band - t->lp1) * 0.30f;
        t->lp2 += (t->lp1 - t->lp2) * 0.30f;
        v = 30000.0f * tanhf(t->lp2 * 1.7f / 30000.0f) * 0.9f;
        v += hiss * (t->age < 3000 ? 2600.0f * (1.0f - t->age / 3000.0f) : 0.0f) + hiss * 260.0f;
        t->age++;
    }
    return 30000.0f * tanhf(v / 30000.0f) * t->vol;
}

static void hearing(V3 at, float *az, float *dist, int *wall);   /* ponizej, przy rozgrywce */
static int speakerAt(int slot, V3 *at);

/* ustawia kierunek wszystkiego, co teraz gra w swiecie: obrot glowy i ruch zrodel slychac na biezaco */
static void spatialUpdate(void)
{
    int v;
    float az, dist;
    int wall;
    for (v = 0; v < NVOICE; v++) {
        if (voice[v].id < 0 || !voice[v].world) continue;
        hearing(voice[v].at, &az, &dist, &wall);
        spatAim(&voice[v].sp, az, dist, wall);
    }
    for (v = -1; v < NCRY; v++) {                     /* okrzyk bota, potem bol i smierc */
        Talk *t = v < 0 ? &talk : &cry[v];
        V3 at;
        if (!t->on) continue;
        if (!speakerAt(v, &at)) continue;             /* wlasny glos zostaje po rowno; konczacy sie - gdzie byl */
        t->world = 1;
        hearing(at, &az, &dist, &wall);
        spatAim(&t->sp, az, dist, wall);
    }
}

/* muzyka powstaje dla mapy, ktora jest wybrana przez chwile (przewijanie w menu nie zacina) */
static void updateMusic(void)
{
    static int wanted = -1;
    if (curMap != wanted) { wanted = curMap; musicSettle = 24; }
    if (musicSettle > 0) musicSettle--;
    if (curMap == musicMap || musicSettle > 0) return;
    free(music);
    music = makeMusic(curMap, &musicLen);
    musicMap = curMap;
    musicPos = 0;
}

/* kroki zaleza od podloza mapy */
static void updateFootSounds(void)
{
    static int made = -1;
    int i;
    if (curMap == made) return;
    for (i = 0; i < NVOICE; i++) if (voice[i].id >= S_FOOT && voice[i].id <= S_LAND) voice[i].id = -1;
    for (i = 0; i < 6; i++) {
        if (made >= 0) free(snd[S_FOOT + i]);
        snd[S_FOOT + i] = makeFoot(curMap, i, &sndLen[S_FOOT + i]);
    }
    made = curMap;
}

static void makeSound(int id, float secs, float noise, float tone, float f0, float f1, float decay)
{
    int n = (int)(secs * RATE), i;
    float ph = 0, lp = 0;
    snd[id] = (short *)malloc(n * sizeof(short));
    sndLen[id] = n;
    for (i = 0; i < n; i++) {
        float t = (float)i / n;
        float f = f0 + (f1 - f0) * t;
        float env = expf(-decay * t);
        ph += 2 * PI * f / RATE;
        lp += ((frand() * 2 - 1) - lp) * 0.45f;
        snd[id][i] = (short)(clampf((lp * noise + sinf(ph) * tone) * env, -1, 1) * 22000);
    }
}

/* skrzyp zawiasow drzwi: dwa tony z drganiem i szum, narastajace i gasnace */
static void makeCreak(int id)
{
    int n = (int)(0.75f * RATE), i;
    float ph = 0, ph2 = 0, lp = 0;
    snd[id] = (short *)malloc(n * sizeof(short));
    sndLen[id] = n;
    for (i = 0; i < n; i++) {
        float t = (float)i / RATE, u = t / 0.75f, e = sinf(clampf(u, 0, 1) * PI), f;
        e *= e;
        f = 300 + 130 * sinf(t * 17.0f) + 150 * u + 35 * sinf(t * 53.0f);
        ph += 2 * PI * f / RATE;
        ph2 += 2 * PI * f * 1.51f / RATE;
        lp += ((frand() * 2 - 1) - lp) * 0.22f;
        snd[id][i] = (short)(clampf((sinf(ph) * 0.45f + sinf(ph2) * 0.2f + lp * 0.35f) * e, -1, 1) * 14000);
    }
}

/* brzek tluczonego szkla: szum na poczatku i seria wysokich, szybko gasnacych dzwonkow */
static void makeTinkle(int id)
{
    int n = (int)(0.65f * RATE), i, k;
    float lp = 0;
    snd[id] = (short *)malloc(n * sizeof(short));
    sndLen[id] = n;
    for (i = 0; i < n; i++) {
        float t = (float)i / RATE, v = 0;
        lp += ((frand() * 2 - 1) - lp) * 0.7f;
        v += lp * 0.9f * expf(-t * 38.0f);
        for (k = 0; k < 14; k++) {
            float u = t - (0.004f + k * 0.031f + (k & 1) * 0.011f), f = 2400.0f + k * 370.0f + (k % 3) * 520.0f;
            if (u >= 0) v += sinf(2 * PI * f * u) * expf(-u * 26.0f) * (0.55f - k * 0.025f);
        }
        snd[id][i] = (short)(clampf(v, -1, 1) * 21000);
    }
}

/* poczatek rozbrajania: stukniecie zestawu o bombe, terkot i krotki sygnal */
static void makeDefuse(void)
{
    static const float CLICK[6] = { 0.0f, 0.09f, 0.16f, 0.21f, 0.26f, 0.31f };
    int n = (int)(0.62f * RATE), i, k;
    float lp = 0;
    snd[S_DEFUSE] = (short *)malloc(n * sizeof(short));
    sndLen[S_DEFUSE] = n;
    for (i = 0; i < n; i++) {
        float t = (float)i / RATE, v = 0;
        lp += ((frand() * 2 - 1) - lp) * 0.7f;
        for (k = 0; k < 6; k++) {
            float u = t - CLICK[k];
            if (u >= 0 && u < 0.05f) v += (lp * 0.9f + sinf(2 * PI * (k == 0 ? 320.0f : 1700.0f + k * 140) * u) * 0.6f) * expf(-u * (k == 0 ? 70.0f : 150.0f)) * (k == 0 ? 1.2f : 0.8f);
        }
        if (t > 0.40f && t < 0.58f) v += sinf(2 * PI * 1480.0f * t) * 0.55f * clampf((t - 0.40f) * 80, 0, 1) * clampf((0.58f - t) * 40, 0, 1);
        snd[S_DEFUSE][i] = (short)(clampf(v, -1, 1) * 24000);
    }
}

/* pochwala za celny rzut: dzwieczne "ta-da!" i brawa; mocniejsza przy nokaucie */
static void makePraise(int id, int big)
{
    static const float NOTE[5] = { 523.25f, 659.25f, 783.99f, 1046.5f, 1318.5f };
    int n = (int)((big ? 1.5f : 0.95f) * RATE), notes = big ? 5 : 4, i, k, clap;
    float *b = (float *)calloc(n, sizeof(float)), peak = 0.001f;
    snd[id] = (short *)malloc(n * sizeof(short));
    sndLen[id] = n;
    for (k = 0; k < notes; k++) {
        int from = (int)(k * 0.075f * RATE);
        for (i = from; i < n; i++) {
            float t = (float)(i - from) / RATE, p = 2 * PI * NOTE[k] * t;
            float env = clampf(t * 90, 0, 1) * expf(-t * (k == notes - 1 ? 3.0f : 9.0f));
            b[i] += (sinf(p) + 0.5f * sinf(2 * p) + 0.3f * sinf(3 * p)) * env * (k == notes - 1 ? 0.55f : 0.40f);
        }
    }
    for (clap = 0; clap < (big ? 110 : 40); clap++) {
        int from = (int)((0.18f + frand() * (big ? 1.15f : 0.60f)) * RATE), len = (int)(0.014f * RATE);
        float lp = 0, amp = 0.10f + frand() * 0.16f;
        for (i = 0; i < len && from + i < n; i++) {
            float x = frand() * 2 - 1;
            lp += (x - lp) * 0.35f;
            b[from + i] += (x - lp) * amp * expf(-5.0f * i / len);
        }
    }
    for (i = 0; i < n; i++) if (fabsf(b[i]) > peak) peak = fabsf(b[i]);
    for (i = 0; i < n; i++) snd[id][i] = (short)(b[i] / peak * 24000.0f * clampf((float)(n - i) / (0.15f * RATE), 0, 1));
    free(b);
}

#ifdef STREFA_ANDROID
static int slOpen(void);
#endif
static void initAudio(void)
{
#ifndef STREFA_ANDROID
    WAVEFORMATEX wf = { WAVE_FORMAT_PCM, 2, RATE, RATE * 4, 4, 16, 0 };
#endif
    int i;
    makeSound(S_HIT, 0.06f, 0.1f, 0.7f, 1400, 1100, 3);
    makeSound(S_HURT, 0.20f, 0.3f, 0.8f, 180, 70, 4);
    makeSound(S_RELOAD, 0.09f, 0.8f, 0.2f, 700, 500, 5);
    makeSound(S_KILL, 0.18f, 0.0f, 0.7f, 600, 1200, 3);
    makeSound(S_EMPTY, 0.04f, 0.4f, 0.4f, 900, 900, 4);
    makeSound(S_SLASH, 0.16f, 0.9f, 0.1f, 500, 900, 4);
    makeSound(S_CLICK, 0.035f, 0.5f, 0.6f, 2600, 1900, 5);
    makeSound(S_BOOM, 0.85f, 1.6f, 0.9f, 75, 25, 4);
    makeSound(S_BANG, 0.55f, 0.8f, 0.8f, 2300, 1700, 5);
    makeSound(S_SMOKE, 0.75f, 0.7f, 0.0f, 100, 100, 3);
    makeSound(S_BUY, 0.12f, 0.1f, 0.6f, 900, 1900, 4);
    makeSound(S_BEEP, 0.09f, 0.0f, 0.8f, 2100, 2100, 1.5f);
    makeSound(S_KEY, 0.11f, 0.0f, 0.7f, 1250, 1250, 1.2f);
    makeDefuse();
    makeSound(S_NUKE, 2.2f, 1.7f, 0.9f, 60, 18, 2.6f);
    makeSound(S_THUD, 0.22f, 0.9f, 1.0f, 170, 55, 5);
    makeTinkle(S_GLASS);
    makeSound(S_CRASH, 0.45f, 1.0f, 0.45f, 260, 90, 5.5f);
    makeSound(S_POP, 0.09f, 1.4f, 0.2f, 700, 250, 16);
    makeSound(S_SPLASH, 0.7f, 0.9f, 0.0f, 100, 100, 2.6f);
    makeSound(S_ZAP, 0.4f, 0.9f, 0.5f, 1900, 260, 7);
    makeSound(S_CLANG, 0.55f, 0.18f, 0.9f, 700, 640, 6);
    makeSound(S_RUNG, 0.13f, 0.30f, 0.9f, 880, 610, 9);
    makeCreak(S_DOOR);
    makePraise(S_PRAISE, 0);
    makePraise(S_BRAVO, 1);
    for (i = 0; i < 24; i++) snd[S_GUN + i] = makeGun(&GUNSND[i], &sndLen[S_GUN + i]);
    for (i = 0; i < NVOICE; i++) voice[i].id = -1;
#ifdef STREFA_ANDROID
    if (!slOpen()) return;
#else
    if (waveOutOpen(&wo, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return;
    for (i = 0; i < NBUF; i++) {
        hdr[i].lpData = (LPSTR)wbuf[i];
        hdr[i].dwBufferLength = BUFS * 2 * sizeof(short);
        waveOutPrepareHeader(wo, &hdr[i], sizeof(WAVEHDR));
        hdr[i].dwFlags |= WHDR_DONE;
    }
#endif
    audioOk = 1;
}

static int startVoice(int id, float vol)
{
    int i, best = 0;
    for (i = 0; i < NVOICE; i++) {
        if (voice[i].id < 0) { best = i; break; }
        if (voice[i].pos > voice[best].pos) best = i;
    }
    voice[best].id = id;
    voice[best].pos = 0;
    voice[best].vol = vol;
    voice[best].world = 0;
    memset(&voice[best].sp, 0, sizeof(voice[best].sp));
    return best;
}

/* wlasne odglosy i interfejs: w obu uszach tak samo */
static void play(int id, float vol) { startVoice(id, vol); }

/* odglos z miejsca na mapie */
static void playAt(V3 at, int id, float vol)
{
    int v = startVoice(id, vol);
    voice[v].world = 1;
    voice[v].at = at;
}

/* czy gra akurat akcent albo melodia, na ktore nie nalezy wchodzic z mowieniem */
static int musicCue(void) { return stingOn || dramaOn || (jin && jinPos >= 0 && musicOn); }

/* jedna probka miksu (lewa i prawa): odglosy, glos i cicha muzyka (duzo ciszej, gdy ktos mowi) */
static void mixSample(float *left, float *right)
{
    static float duck = 1.0f;
    float s = 0, l = 0, r = 0;                    /* s: po rowno w obu uszach */
    int v;
    for (v = 0; v < NVOICE; v++) {
        float x;
        if (voice[v].id < 0) continue;
        x = snd[voice[v].id][voice[v].pos++] * voice[v].vol;
        if (voice[v].world) spatRun(&voice[v].sp, x, &l, &r); else s += x;
        if (voice[v].pos >= sndLen[voice[v].id]) voice[v].id = -1;
    }
    s *= 0.6f;
    l *= 0.6f;
    r *= 0.6f;
    {
        int speaking = 0;
        for (v = -5; v < NCRY; v++) {
            Talk *t = v == -5 ? &warn : v == -4 ? &sky : v == -3 ? &thanks : v == -2 ? &talk : v == -1 ? &own : &cry[v];
            if (!t->on) continue;
            if (t->vol > 0.02f) speaking = 1;
            if (t->world) spatRun(&t->sp, talkSample(t), &l, &r); else s += talkSample(t);
        }
        duck += ((speaking ? 0.28f : 1.0f) - duck) * 0.0004f;
    }
    {
        static float under = 1.0f;                  /* muzyka mapy cichnie, gdy gra start albo fanfara */
        under += ((jin || stingOn ? 0.0f : 1.0f) - under) * 0.0006f;
        if (music && musicOn) {
            static float step;
            float push = dramaPush();                   /* ostatnie sekundy: szybciej i glosniej */
            s += music[musicPos] * 0.12f * (1.0f + 0.8f * push) * duck * under;
            step += 1.0f + 0.9f * push;
            while (step >= 1.0f) { step -= 1.0f; if (++musicPos >= musicLen) musicPos = 0; }
        }
    }
    if (jin && state != ST_PAUSE) {                 /* pauza zatrzymuje, bo odliczanie tez stoi */
        if (musicOn && jinPos >= 0) s += jin[jinPos] * (jinKind == JIN_START ? 0.34f : 0.28f) * (0.45f + 0.55f * duck) * (stingOn ? 0.3f : 1.0f);
        if (++jinPos >= jinLen) stopJingle();
    }
    if (dramaOn && state != ST_PAUSE) {
        if (musicOn) s += dramaBuf[dramaPos] * 0.42f * (0.5f + 0.5f * duck);
        if (++dramaPos >= dramaLen) dramaOn = 0;
    }
    if (stingOn && state != ST_PAUSE) {
        s += stingBuf[stingPos] * 0.55f * (0.5f + 0.5f * duck);
        if (++stingPos >= stingLen) stingOn = 0;
    }
    {
        static float f1[2], f2[2];                        /* ogluszenie: dzwiek stlumiony dolnoprzepustem, wraca plynnie, gdy m maleje do 0 */
        float m = deafLevel(), a = 1.0f - 0.90f * m, x[2];
        int c;
        x[0] = s + l; x[1] = s + r;
        for (c = 0; c < 2; c++) {
            f1[c] += (x[c] - f1[c]) * a;
            f2[c] += (f1[c] - f2[c]) * a;
            x[c] = f2[c] * (1.0f - 0.25f * m);
        }
        *left = x[0];
        *right = x[1];
    }
}

/* miekkie obciecie przy wielu strzalach naraz */
static short mixClip(float s)
{
    if (fabsf(s) > 24000.0f) s = (s > 0 ? 1.0f : -1.0f) * (24000.0f + 8000.0f * tanhf((fabsf(s) - 24000.0f) / 8000.0f));
    return (short)clampf(s, -32000, 32000);
}

#ifdef STREFA_ANDROID
#include "android/dzwiek.h"
#else
static void pumpAudio(void)
{
    int b, i;
    if (!audioOk) return;
    updateFootSounds();
    updateMusic();
    spatialUpdate();
    for (b = 0; b < NBUF; b++) {
        if (!(hdr[b].dwFlags & WHDR_DONE)) continue;
        for (i = 0; i < BUFS; i++) {
            float l, r;
            mixSample(&l, &r);
            wbuf[b][2 * i] = mixClip(l);
            wbuf[b][2 * i + 1] = mixClip(r);
        }
        hdr[b].dwFlags &= ~WHDR_DONE;
        waveOutWrite(wo, &hdr[b], sizeof(WAVEHDR));
    }
}
#endif

#include "kolizje.h"

/* Tor pocisku i wzrok strzelajacego: mury jak w kolizji, ale przedmioty tylko tam, gdzie naprawde cos
 * narysowano (pod stolem, miedzy kratami, nad maska auta pocisk przelatuje). Chodzenie, rzuty i dzwiek
 * dalej licza pelne pudelka (rayWorld). */
static float rayShot(V3 o, V3 d, float maxd)
{
    float best = maxd, enter = 0, tx, tz, dtx, dtz;
    int i, x, z, sx = d.x > 0 ? 1 : -1, sz = d.z > 0 ? 1 : -1;
    x = (int)floorf(o.x / CELL);
    z = (int)floorf(o.z / CELL);
    if (capMap != curMap || x < 0 || x >= MW || z < 0 || z >= MH) return rayWorld(o, d, maxd);
    best = rayBoxGrid(o, d, best, 1);                        /* mury i drzwi (tex >= 100) po siatce */
    if (d.y < -1e-6f) {
        float t = -o.y / d.y;
        if (t >= 0 && t < best) best = t;
    }
    best = rayTerrain(o, d, best, NULL);
    dtx = fabsf(d.x) < 1e-8f ? 1e30f : CELL / fabsf(d.x);
    dtz = fabsf(d.z) < 1e-8f ? 1e30f : CELL / fabsf(d.z);
    tx = fabsf(d.x) < 1e-8f ? 1e30f : ((x + (d.x > 0)) * CELL - o.x) / d.x;
    tz = fabsf(d.z) < 1e-8f ? 1e30f : ((z + (d.z > 0)) * CELL - o.z) / d.z;
    seenNow++;
    while (x >= 0 && x < MW && z >= 0 && z < MH && enter < best) {
        int c = z * MW + x;
        for (i = cellStart[c]; i < cellStart[c + 1]; i++) {
            int k = cellRef[i];
            if (solidSeen[k] == seenNow) continue;
            solidSeen[k] = seenNow;
            best = raySolid(o, d, &solids[k], best, NULL);
        }
        if (tx < tz) { enter = tx; tx += dtx; x += sx; }
        else { enter = tz; tz += dtz; z += sz; }
    }
    return best;
}

static int canShoot(V3 a, V3 b)
{
    V3 d = sub(b, a);
    float l = len(d);
    return rayShot(a, norm(d), l) >= l - 0.01f;
}

static int visible(V3 a, V3 b)
{
    V3 d = sub(b, a);
    float l = len(d);
    return rayWorld(a, norm(d), l) >= l - 0.01f;
}

/* BFS po wezlach (pole, poziom): wpisuje do out najwyzej max kolejnych wezlow drogi z s do g; zwraca ile */
static int pathAhead(int s, int g, int *out, int max)
{
    static int prev[NNODEMAX], q[NNODEMAX];
    int head = 0, tail = 0, i, c, n = 0;
    if (s == g) { out[0] = g; return 1; }
    for (i = 0; i < NNODE; i++) prev[i] = -1;
    prev[s] = s;
    q[tail++] = s;
    while (head < tail) {
        c = q[head++];
        if (c == g) break;
        for (i = 0; i < 4; i++) {
            int m = navLink[c][i];
            if (m < 0 || prev[m] >= 0) continue;
            prev[m] = c;
            q[tail++] = m;
        }
    }
    if (prev[g] < 0) return 0;
    for (c = g; c != s; c = prev[c]) n++;
    for (c = g, i = n - 1; c != s; c = prev[c], i--)
        if (i < max) out[i] = c;
    return n < max ? n : max;
}

/* nastepny wezel na drodze */
static int pathNext(int s, int g, int *next) { return pathAhead(s, g, next, 1); }

/* ---------------------------------------------------------------- rozgrywka */
static void say(const wchar_t *s) { wcsncpy(msg, s, 127); msgT = 2.5f; }

/* ------------------------------------------------------------ uczestnicy: boty 0..nbots-1 i gracz */
static int aliveOf(int id) { return id == PLAYER ? !pdead : id >= 0 && id < nbots && bots[id].alive; }
static int sideOf(int id) { return id == PLAYER ? playerSide : bots[id].side; }
static V3 posOf(int id) { return id == PLAYER ? ppos : bots[id].pos; }
/* trampolina (dekoracja 'T'): skok z membrany dwa razy wyzszy (predkosc x pierwiastek z 2) */
static float trampBoost(V3 p)
{
    int n, i;
    const Deco *dk = mapDeco(&mapSet[curMap], &n);
    for (i = 0; dk && i < n; i++) {
        const Deco *e = &dk[i];
        float dx, dz;
        if (e->k != 'T') continue;
        dx = p.x - e->x; dz = p.z - e->z;
        if (dx * dx + dz * dz < (e->w - 0.2f) * (e->w - 0.2f) && p.y > e->y - 0.15f) return 1.4142f;
    }
    return 1.0f;
}
static const wchar_t *nameOf(int id) { return CHARS[id == PLAYER ? playerChar : bots[id].ch].name; }
/* skad slychac dzwieki: gracz albo obserwowany kolega */
static V3 listener(void) { return pdead && spectate >= 0 && spectate < nbots ? bots[spectate].pos : ppos; }   /* tez przez chwile po jego smierci */
static float flatDist(V3 a, V3 b);
#define VOICE_RANGE 21.0f                   /* kroki, skoki, okrzyki, klawisze, rozbrajanie: jak kroki w CS (ok. 1100 jednostek) */
#define GUN_RANGE 140.0f                    /* strzal slychac na calej mapie, jak w CS */
#define SMOKE_RANGE 45.0f                   /* syk granatu dymnego */
static float jumpLoud;                      /* skok slychac zawsze, takze przy cichym chodzie */
static int footCount;

/* jak glosno slychac cos od osoby w punkcie at: 0..1, cichnie z odlegloscia, za sciana o 33% slabiej */
static float loudness(V3 at, float range)
{
    V3 ear = listener();
    float d = flatDist(ear, at), k = 1.0f - d / range;
    if (k <= 0) return 0;
    k *= sqrtf(k);
    if (d > 1.0f && !visible(add(ear, v3(0, 1.6f, 0)), add(at, v3(0, 1.0f, 0)))) k *= 0.67f;
    return k;
}

static void soundAt(V3 at, int id, float vol, float range)
{
    float k = loudness(at, range);
    if (k > 0) playAt(at, id, vol * k);
}

/* krok, skok albo ladowanie innej postaci */
static void footAt(V3 at, int id, float vol)
{
    if (loudness(at, VOICE_RANGE) > 0) footCount++;
    soundAt(at, id, vol, VOICE_RANGE);
}
#include "glosy.h"
#include "upadek.h"                           /* teksty po bolesnym upadku (tools/upadek.py) */

static void spawnParts(V3 p, float r, float g, float b, int n)
{
    int i, k = 0;
    for (i = 0; i < 256 && k < n; i++) {
        if (parts[i].life > 0) continue;
        parts[i].p = p;
        parts[i].v = v3(frand() * 4 - 2, frand() * 3, frand() * 4 - 2);
        parts[i].life = 0.25f + frand() * 0.25f;
        parts[i].r = r; parts[i].g = g; parts[i].bl = b;
        k++;
    }
}

static void addTracer(V3 a, V3 b)
{
    int i;
    for (i = 0; i < 64; i++)
        if (tracers[i].life <= 0) { tracers[i].a = a; tracers[i].b = b; tracers[i].life = 0.06f; return; }
}

static void startReload(void)
{
    if (!isGun(weapon) || reloadT > 0 || mag[weapon] >= WEAP[weapon].mag || res[weapon] <= 0) return;
    reloadT = WEAP[weapon].reload;
    zoom = rezoom = 0;
    play(S_RELOAD, 0.7f);
    if (netOn) netSendReload();
}

static void addMoney(int n)
{
    money += n;
    if (money > MAX_MONEY) money = MAX_MONEY;
    if (money < 0) money = 0;
}

/* obrazenia dla zdrowia po przejsciu przez pancerz bota (pancerz sie zuzywa) */
static float throughArmor(Bot *b, int w, float raw, int group)
{
    float d = raw;
    if (armorCovers(group, b->armor, b->helmet)) {
        d = raw * WEAP[w].pen;
        b->armor = clampf(b->armor - (raw - d) * 0.5f, 0, 100);
    }
    return floorf(d + 0.001f);
}

static void dropBomb(V3 at);
static void bombSay(int id, int kind);
static void giveMoney(int id, int n);

/* punkt albo kierunek ze swiata do ukladu stojacej postaci: odwraca przeksztalcenia z drawBots po kolei */
static void unT(V3 *p, int dir, float x, float y, float z) { if (!dir) *p = sub(*p, v3(x, y, z)); }
static void unR(V3 *p, int axis, float deg)
{
    float a = -deg * PI / 180, s = sinf(a), c = cosf(a);
    V3 q = *p;
    if (axis == 0) *p = v3(q.x, q.y * c - q.z * s, q.y * s + q.z * c);
    else if (axis == 1) *p = v3(q.x * c + q.z * s, q.y, -q.x * s + q.z * c);
    else *p = v3(q.x * c - q.y * s, q.x * s + q.y * c, q.z);
}

static V3 unpose(int id, V3 p, int dir)
{
    V3 at = posOf(id);
    unT(&p, dir, at.x, id == PLAYER ? at.y : 0, at.z);
    unR(&p, 1, -(id == PLAYER ? yaw : bots[id].yaw) * 180 / PI);
    if (stun[id].corpse || stunned(id)) {                     /* to samo co fallPose */
        float k = stun[id].corpse ? 1.0f : lieness(id);
        int kind = stun[id].kind, up = !stun[id].corpse && rising(id);
        if (up) {
            unT(&p, dir, 0, -0.28f * sinf(k * PI), 0);
            if (kind == FALL_SPIN || kind == FALL_FLIP) kind = FALL_BACK;
            if (kind == FALL_KNEES) kind = FALL_FACE;
        }
        if (kind == FALL_BACK) { unT(&p, dir, 0, 0.17f * k, 0); unR(&p, 0, 90 * k); }
        else if (kind == FALL_FACE) { unT(&p, dir, 0, 0.17f * k, 0); unR(&p, 0, -90 * k); }
        else if (kind == FALL_LEFT) { unT(&p, dir, 0, 0.30f * k, 0); unR(&p, 2, 90 * k); }
        else if (kind == FALL_RIGHT) { unT(&p, dir, 0, 0.30f * k, 0); unR(&p, 2, -90 * k); }
        else if (kind == FALL_SPIN) { unT(&p, dir, 0, 0.17f * k, 0); unR(&p, 0, 90 * k); unR(&p, 1, 360 * k); }
        else if (kind == FALL_KNEES) {
            float a = clampf(k * 1.8f, 0, 1), b = clampf(k * 2.2f - 1.2f, 0, 1);
            unT(&p, dir, 0, -0.45f * a * (1 - b) + 0.17f * b, 0);
            unR(&p, 0, -12 * a * (1 - b) - 90 * b);
        } else if (kind == FALL_FLIP) {
            unT(&p, dir, 0, sinf(k * PI) * 0.85f + 0.95f - 0.78f * k, 0.95f * k);
            unR(&p, 0, 450 * k);
            unT(&p, dir, 0, -0.95f, 0);
        }
    } else if (id == PLAYER) {
        p.y /= clampf(eye / EYE_STAND, 0.6f, 1.0f);           /* w kucnieciu */
    } else if (hands[id].pick > 0) {                          /* schylony po przedmiot */
        float u = sinf(clampf(1.0f - hands[id].pick / PICK_ANIM, 0, 1) * PI);
        unT(&p, dir, 0, -0.30f * u, 0);
        unT(&p, dir, 0, 0.80f, 0); unR(&p, 0, -40 * u); unT(&p, dir, 0, -0.80f, 0);
    }
    return p;
}

static int charOf(int id) { return id == PLAYER ? playerChar : bots[id].ch; }

/* bron reczna zawodu: co kto ma w tej rundzie i ile tym zadaje (knife = obrazenia dawnego noza) */
static const ItemDef *handDef(int id) { return &HAND[charOf(id)][handKind[id]]; }
static float handDmg(int id, float knife) { return floorf(knife * handFactor(charOf(id), handKind[id]) + 0.5f); }
static int handWound(int id) { return handDef(id)->sharp >= 2 ? WK_CUT : WK_BLUNT; }
static void handRoll(void)
{
    int id;
    for (id = 0; id <= MAX_BOTS; id++) handKind[id] = rand() % HAND_KINDS;
}

/* rana tam, gdzie promien (from, d w swiecie) wchodzi w cialo */
static void woundHit(int id, V3 from, V3 d, int group, float dmg, int kind)
{
    woundRay(id, charOf(id), id == PLAYER ? 0 : bots[id].walk, group, unpose(id, from, 0), unpose(id, d, 1), dmg, kind);
}

/* gdy gra zna tylko czesc ciala (strzaly botow): losowy punkt tej czesci widziany od strony strzelca */
static void woundAimed(int id, V3 from, int group, float dmg, int kind)
{
    V3 o = unpose(id, from, 0), q;
    float bx, by, bz;
    if (group == HG_HEAD) q = v3(frand() * 0.14f - 0.07f, 1.58f + frand() * 0.18f, 0);
    else if (group == HG_CHEST) q = v3(frand() * 0.34f - 0.17f, 1.12f + frand() * 0.26f, 0);
    else if (group == HG_STOMACH) q = v3(frand() * 0.30f - 0.15f, 0.88f + frand() * 0.20f, 0);
    else q = v3((frand() < 0.5f ? -0.13f : 0.13f) + frand() * 0.08f - 0.04f, 0.15f + frand() * 0.68f, 0);
    buildScale(CHARS[charOf(id)].build, &bx, &by, &bz);
    q = v3(q.x * bx, q.y * by, q.z * bz);
    woundRay(id, charOf(id), id == PLAYER ? 0 : bots[id].walk, group, o, sub(q, o), dmg, kind);
}

/* wybuch: kilka odlamkow od strony wybuchu */
static void woundBlast(int id, V3 from, float dmg)
{
    int k, n = dmg > 45 ? 6 : dmg > 20 ? 4 : 2;
    if (dmg < 1 || !aliveOf(id)) return;
    for (k = 0; k < n; k++) {
        V3 to = add(posOf(id), v3(frand() * 0.4f - 0.2f, lieness(id) > 0.5f ? 0.2f : 0.3f + frand() * 1.4f, frand() * 0.4f - 0.2f));
        woundHit(id, from, norm(sub(to, from)), -1, dmg / n + 6.0f, WK_SHRAPNEL);
    }
}
#include "wyniki.h"

static void dropLoot(int id);
static void bodyLetGo(void);

static void killActor(int id, int from, int w, int head)
{
    int helper = -1;                                        /* kto dostal asyste */
    int i, lostBomb;
    hands[id].wind = hands[id].pick = 0;
    melee[id].act = ML_NONE;
    stun[id].corpse = lieness(id) > 0.4f;                  /* lezacy zostaje tak, jak upadl */
    stun[id].dur = 0;
    if (id == PLAYER) {
        itemOut = itemArm = 0;
        bodyLetGo();
        php = 0; pdead = 1; pdeaths++;
        buyMenu = BM_CLOSED; zoom = rezoom = 0; reloadT = 0;
        spectate = -1; specAuto = 1;
        for (i = 0; i < nbots; i++) if (bots[i].alive && bots[i].side == playerSide) { spectate = i; break; }
    } else {
        bots[id].alive = 0; bots[id].dead = 0.001f; bots[id].deaths++; bots[id].hp = 0;
    }
    lostBomb = bombState == BOMB_CARRIED && bombCarrier == id;
    if (lostBomb) dropBomb(posOf(id));
    dropLoot(id);
    if (defuser == id) { defuser = -1; defuseT = 0; }
    if (tauntWho == id && tauntT > 0) { stopTaunt(); tauntT = 0; }     /* martwy milknie */
    if (warnWho == id && warnT > 0) { stopWarn(); warnT = 0; }
    if (lostBomb) bombSay(id, BMB_LOST);                    /* po okrzyku smierci mowi, ze bomba lezy */
    hushPain(id);
    if (id == PLAYER) hushOwn();
    deathCry(id);                                          /* pozegnanie, jek albo wycie */
    if (from >= 0 && from != id && nRoundKills[from] < MAX_ROUND_KILLS) {      /* buzka ofiary przy zabojcy */
        roundKillCh[from][nRoundKills[from]] = id == PLAYER ? playerChar : bots[id].ch;
        roundKillMate[from][nRoundKills[from]++] = sideOf(from) == sideOf(id);
    }
    if (from >= 0 && from != id) {
        int enemy = sideOf(from) != sideOf(id);
        if (enemy && from != PLAYER && frand() < 0.55f) shout(from, 1);   /* gracz krzyczy sam, pod E */
        int frag = enemy ? 1 : -1;                                  /* zabicie swojego odejmuje fraga */
        if (enemy) {
            helper = statsKill(from, id, head, id == PLAYER ? whiteT > 0 : bots[id].blind > 0);
            slain[id].by = from; slain[id].t = AVENGE_TIME;
            if (helper >= 0 && !aliveOf(helper) && slain[helper].t > 0 && slain[helper].by == id) thanksQueue(helper, from);
        }
        if (from == PLAYER) { pkills += frag; kills += frag; if (head && enemy) headshots++; } else bots[from].kills += frag;
        if (enemy) giveMoney(from, w == W_THROWN ? 300 : WEAP[w].award);
        if (from == PLAYER && !enemy) {
            wchar_t t[96];
            swprintf(t, 96, L"Zabiłeś swojego: %ls  (-1 frag)", nameOf(id));
            say(t);
        } else if (from == PLAYER) {
            wchar_t t[96];
            swprintf(t, 96, head ? L"Strzał w głowę: %ls" : L"Wyeliminowano: %ls", nameOf(id));
            say(t);
            play(S_KILL, 0.5f);
            swprintf(popText, 64, L"+%d $", w == W_THROWN ? 300 : WEAP[w].award);
            popT = 1.6f;
            if (pdead) {                                           /* zabil po wlasnej smierci (rzut, granat w locie): super radosc */
                joyT = JOY_TIME; joyAge = 0; joyCh = playerChar;
                wcsncpy(joyVictim, nameOf(id), 47); joyVictim[47] = 0;
                wcsncpy(joyWith, w == W_THROWN ? thrownName : w == W_HE ? L"granat" : w == W_BOMB ? L"wybuch bomby" : WEAP[w].name, 47); joyWith[47] = 0;
                bombSay(PLAYER, BMB_JOY);
            }
        }
    }
    {
        Feed *f = &feed[0];
        memmove(&feed[1], &feed[0], sizeof(Feed) * 4);
        wcsncpy(f->a, from >= 0 && from != id ? nameOf(from) : L"", 23); f->a[23] = 0;
        wcsncpy(f->b, nameOf(id), 23); f->b[23] = 0;
        wcsncpy(f->h, helper >= 0 ? nameOf(helper) : L"", 23); f->h[23] = 0;
        wcsncpy(f->w, w == W_THROWN ? thrownName : dmgFall ? L"upadek" : w == W_BOMB ? L"wybuch" : head ? L"głowa" : w == W_HE ? L"granat" : w == W_KNIFE ? (from >= 0 ? handDef(from)->name : L"broń ręczna") : WEAP[w].name, 23); f->w[23] = 0;
        if (id == PLAYER && from >= 0 && from != PLAYER) {          /* 3 sekundy szydercy na srodku ekranu */
            deadCamT = DEADCAM_TIME; deadCamAge = 0; deadCamHitT = -1; deadCamDmg = 0;
            deadCamCh = bots[from].ch;
            deadCamHp = bots[from].hp;
            deadCamId = from;
            deadCamSide = bots[from].side;
            deadCamMock = (deadCamMock + 1 + rand() % (MOCKS - 1)) % MOCKS;
            wcsncpy(deadCamName, nameOf(from), 47); deadCamName[47] = 0;
            wcsncpy(deadCamWith, w == W_THROWN ? thrownName : w == W_KNIFE ? handDef(from)->name : w == W_HE ? L"granat" : WEAP[w].name, 47); deadCamWith[47] = 0;
        }
        f->aSide = from >= 0 ? sideOf(from) : 0; f->bSide = sideOf(id);
        f->aCh = from >= 0 && from != id ? (from == PLAYER ? playerChar : bots[from].ch) : -1;
        f->bCh = id == PLAYER ? playerChar : bots[id].ch;
        f->hCh = helper >= 0 ? (helper == PLAYER ? playerChar : bots[helper].ch) : -1;
        f->wid = dmgFall ? -1 : w; f->head = head ? 1 : 0;
        f->item = w == W_THROWN ? (const void *)thrownDef : w == W_KNIFE && from >= 0 ? (const void *)handDef(from) : NULL;
        f->mine = from == PLAYER || id == PLAYER || helper == PLAYER;
        f->t = 6.0f;
    }
}

/* obrazenia juz po pancerzu */

/* Szydzacy po smierci gracza (okienko deadCam) dostal cokolwiek: od kogokolwiek, czymkolwiek (pocisk, rzucony przedmiot, granat, wybuch bomby).
 * Radosna poza przechodzi plynnie w uderzenie w dana czesc ciala i, jesli to zgon, w upadek; czas okienka liczy sie od nowa. */
static const wchar_t *WP_NAME[WP_COUNT] = { L"głowa", L"tułów", L"brzuch", L"szata", L"udo", L"udo", L"goleń", L"goleń", L"ramię", L"ramię", L"przedramię", L"przedramię" };
static void deadCamStruck(int id, float d, int from, int w, int died)
{
    int part = WP_TORSO, face = 0, nw, side = 0;
    if (!pdead || deadCamT <= 0 || id != deadCamId || id < 0 || id >= nbots) return;
    nw = nWounds[id];
    if (nw > 0) {
        const Wound *k = &wounds[id][nw - 1];
        if (k->exit && nw > 1) k--;                               /* wlot, nie wylot */
        part = k->part; face = k->face;
        if (part == WP_TORSO || part == WP_BELLY || part == WP_HEAD) side = k->u > 0.03f ? 1 : k->u < -0.03f ? -1 : 0;
    }
    if (part == WP_THIGH_R || part == WP_SHIN_R || part == WP_UPARM_R || part == WP_FORE_R) side = 1;
    else if (part == WP_THIGH_L || part == WP_SHIN_L || part == WP_UPARM_L || part == WP_FORE_L) side = -1;
    deadCamPart = part; deadCamLat = side; deadCamBack = face == 1;
    deadCamBlast = w == W_BOMB || w == W_HE;
    deadCamDmg = deadCamHitT >= 0 && !deadCamFatal ? deadCamDmg + d : d;
    deadCamHp = bots[id].hp;
    deadCamFatal = died;
    deadCamHitT = 0;
    if (died) {                                                   /* zgon szydzacego: zostaje czas na upadek, ale okienko nie trwa dluzej niz 4,5 s od twojej smierci */
        float left = fminf(1.5f, 4.5f - deadCamAge);
        if (left > deadCamT) deadCamT = left;
    }                                                             /* zwykle trafienie nie wydluza okienka: po DEADCAM_TIME szyderca znika (wczesniej kazde trafienie liczylo je od nowa i bez konca) */
    if (died) {
        if (deadCamBlast) deadCamFall = rand() % 2 ? FALL_FLIP : FALL_SPIN;
        else if (part >= WP_THIGH_R && part <= WP_SHIN_L) deadCamFall = FALL_KNEES;
        else if (part >= WP_UPARM_R) deadCamFall = side > 0 ? FALL_LEFT : FALL_RIGHT;
        else if (deadCamBack) deadCamFall = FALL_FACE;
        else if (part == WP_HEAD) deadCamFall = FALL_BACK;
        else deadCamFall = side > 0 ? FALL_LEFT : side < 0 ? FALL_RIGHT : rand() % 2 ? FALL_BACK : FALL_KNEES;
    }
    {
        const wchar_t *what = dmgFall ? L"upadek" : w == W_THROWN ? thrownName : w == W_BOMB ? L"wybuch bomby" : w == W_HE ? L"granat" :
                              w == W_KNIFE ? (from >= 0 ? handDef(from)->name : L"broń ręczna") : WEAP[w].name;
        if (from == PLAYER) swprintf(deadCamBy, 64, L"Ty: %ls", what);
        else if (from >= 0 && from != id) swprintf(deadCamBy, 64, L"%ls: %ls", nameOf(from), what);
        else swprintf(deadCamBy, 64, L"%ls", what);
    }
}

static void applyDamage(int id, float d, int from, int w, int head)
{
    float *hp;
    if (!aliveOf(id)) return;
    hp = id == PLAYER ? &php : &bots[id].hp;
    if (from >= 0 && from != id && sideOf(from) != sideOf(id)) statsDamage(from, id, d < *hp ? d : *hp, w == W_HE);
    *hp -= d;
    if (id != PLAYER && from >= 0 && sideOf(from) != bots[id].side) { bots[id].hunt = 4.0f; bots[id].last = posOf(from); }
    deadCamStruck(id, d, from, w, *hp <= 0);
    if (*hp <= 0) killActor(id, from, w, head);
}

/* trafienie przez bota: pancerz ofiary sie zuzywa */
static void hurtActor(int id, float raw, int group, int from, int w)
{
    float *arm = id == PLAYER ? &armor : &bots[id].armor, d = raw;
    if (armorCovers(group, *arm, id == PLAYER ? helmet : bots[id].helmet)) {
        d = raw * WEAP[w].pen;
        *arm = clampf(*arm - (raw - d) * 0.5f, 0, 100);
    }
    d = floorf(d + 0.001f);
    if (d < 1) return;
    if (aliveOf(id)) {
        int k, n = WEAP[w].pellets > 1 && d >= 24 ? 3 : 1;
        for (k = 0; k < n; k++) woundAimed(id, add(posOf(from), v3(0, 1.4f, 0)), group, d / n, w == W_KNIFE ? handWound(from) : WK_BULLET);
    }
    if (id == PLAYER) {
        dmgFlash = 0.4f;
        hurtFrom(bots[from].pos, d, from);
        if (w != W_KNIFE) gunShake(bots[from].pos, d);
        play(S_HURT, 0.7f);
    }
    applyDamage(id, d, from, w, group == HG_HEAD);
}

/* trafienie przez gracza (dmg juz po pancerzu) */
static void damageBot(int hit, float dmg, int group, V3 at, int w)
{
    swprintf(hitText, 64, L"-%d  %ls%ls%ls", (int)dmg, HG_NAME[group], armorCovers(group, bots[hit].armor, bots[hit].helmet) ? L" (pancerz)" : L"",
             bots[hit].side == playerSide ? L"  SWÓJ!" : L"");
    hitT = 1.4f;
    spawnParts(at, 0.8f, 0.1f, 0.1f, 8);
    hitMark = 0.15f;
    play(S_HIT, 0.5f);
    applyDamage(hit, dmg, PLAYER, w, group == HG_HEAD);
}

static void noise(V3 at, int side);
static int ladderStep(int s, int t, int *li, int *up);         /* drabiny.h */
static V3 ladderBase(int li, int up);
static void botLadderOn(Bot *b, int li, int up);
static int botClimb(Bot *b, float dt);
static void doorsUpdate(float dt);
static void doorsReset(void);
static V3 doorSnap(V3 p);
static void doorsOffNet(void);
static void destBlast(V3 at, float dmg, float sig);        /* niszcz.h */

#include "walka.h"
#include "rzuty.h"
#include "lupy.h"
#include "niszcz.h"

static void knifeAttack(int heavy)
{
    if (shootCool > 0) return;
    knifeReset(&knife);
    knifeStart(&knife, heavy ? KN_STAB : KN_SLASH);
    swingHeavy = heavy;
    swingT = heavy ? 0.30f : 0.12f;
    shootCool = heavy ? 1.0f : 0.45f;
    play(S_SLASH, 0.6f);
}

static void knifeStrike(void)
{
    float range = swingHeavy ? 1.9f : 2.2f;
    V3 o = add(ppos, v3(0, eye, 0));
    if (netOn) { netSendKnife(swingHeavy); return; }
    int i, hit = -1;
    float nearest = range;
    for (i = 0; i < nbots; i++) {                  /* najblizszy w zasiegu, tak samo swoj jak przeciwnik */
        Bot *b = &bots[i];
        float dx = b->pos.x - ppos.x, dz = b->pos.z - ppos.z, d = sqrtf(dx * dx + dz * dz), ang;
        if (!b->alive || d > nearest || fabsf(b->pos.y - ppos.y) > 1.2f) continue;
        ang = atan2f(dx, -dz) - yaw;
        while (ang > PI) ang -= 2 * PI;
        while (ang < -PI) ang += 2 * PI;
        if (fabsf(ang) > 0.7f || !visible(o, bodyAim(i, 1.2f))) continue;
        hit = i; nearest = d;
    }
    if (hit >= 0) {
        Bot *b = &bots[hit];
        float dx = b->pos.x - ppos.x, dz = b->pos.z - ppos.z, d = sqrtf(dx * dx + dz * dz), back, raw;
        back = d > 0.01f ? (sinf(b->yaw) * dx - cosf(b->yaw) * dz) / d : 0;     /* >0: bot stoi tylem */
        raw = handDmg(PLAYER, swingHeavy ? (back > 0.4f ? 180.0f : 65.0f) : (back > 0.4f ? 90.0f : WEAP[W_KNIFE].dmg));
        {
            float got = throughArmor(b, W_KNIFE, raw, HG_CHEST);
            V3 to = add(b->pos, v3(0, lieness(hit) > 0.5f ? 0.25f : 1.12f + frand() * 0.25f, 0));
            woundHit(hit, o, norm(sub(to, o)), -1, got, handWound(PLAYER));
            if (handWound(PLAYER) == WK_BLUNT) play(S_THUD, 0.9f);
            damageBot(hit, got, HG_CHEST, add(b->pos, v3(0, 1.25f, 0)), W_KNIFE);
        }
        return;
    }
    if (destMelee(add(ppos, v3(0, 0.9f, 0)), yaw, range, handDmg(PLAYER, swingHeavy ? 65.0f : WEAP[W_KNIFE].dmg), PLAYER)) return;
    if (rayWorld(o, dirFrom(yaw, pitch), range) < range) {
        spawnParts(add(o, mul(dirFrom(yaw, pitch), rayWorld(o, dirFrom(yaw, pitch), range) - 0.05f)), 0.9f, 0.8f, 0.55f, 4);
        play(S_CLICK, 0.4f);
    }
}

static void fireSound(void)
{
    if (weapon >= W_GLOCK && weapon <= W_M249) play(S_GUN + weapon - W_GLOCK, 0.9f);
}

/* pierwsza postac na linii promienia, blizej niz *best (swoj albo przeciwnik); *group = trafiona czesc ciala */
static int rayActors(V3 o, V3 d, float *best, int *group)
{
    int i, hit = -1;
    float t;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        if (!b->alive) continue;
        if (lieness(i) > 0.5f) { if (rayLying(i, o, d, best, group)) hit = i; continue; }
        t = rayBox(o, d, v3(b->pos.x - 0.19f, b->pos.y + 1.46f, b->pos.z - 0.19f), v3(b->pos.x + 0.19f, b->pos.y + 1.86f, b->pos.z + 0.19f));
        if (t >= 0 && t < *best) { *best = t; hit = i; *group = HG_HEAD; }
        t = rayBox(o, d, v3(b->pos.x - 0.34f, b->pos.y, b->pos.z - 0.34f), v3(b->pos.x + 0.34f, b->pos.y + 1.46f, b->pos.z + 0.34f));
        if (t >= 0 && t < *best) {
            float y = o.y + d.y * t - b->pos.y;
            *best = t; hit = i; *group = y < 0.86f ? HG_LEGS : y < 1.10f ? HG_STOMACH : HG_CHEST;
        }
    }
    return hit;
}

/* kogo widac pod celownikiem (-1: nikogo; dym i oslepienie zaslaniaja) */
static int aimedAt(void)
{
    V3 o = add(ppos, v3(0, eye, 0)), d = dirFrom(yaw + viewKickYaw(), pitch + viewKickPitch());   /* srodek ekranu */
    float best = rayShot(o, d, 100);
    int group, hit;
    if (pdead || whiteT > 0.5f) return -1;
    hit = rayActors(o, d, &best, &group);
    if (hit >= 0 && smoked(o, add(o, mul(d, best)))) return -1;
    return hit;
}

static float holeSize(int w) { return w == W_AWP || w == W_DEAGLE || w == W_SCOUT ? 0.17f : WEAP[w].pellets > 1 ? 0.09f : 0.13f; }

static void fire(int moving)
{
    const WeaponDef *w = &WEAP[weapon];
    V3 o = add(ppos, v3(0, eye, 0)), right = v3(cosf(yaw), 0, sinf(yaw)), at[MAX_BOTS];
    float spread, total[MAX_BOTS] = { 0 }, offX, offY, cone;
    V3 up = v3(-sinf(pitch) * sinf(yaw), cosf(pitch), sinf(pitch) * cosf(yaw));
    int i, k, where[MAX_BOTS], scoped = zoom && w->kind == K_SNIPER;
    V3 shotDir[16];

    if (reloadT > 0) {                       /* strzelbe mozna przerwac w trakcie ladowania */
        if (w->kind == K_SHOTGUN && mag[weapon] > 0) reloadT = 0;
        else return;
    }
    if (shootCool > 0) return;
    if (mag[weapon] <= 0) {
        shootCool = 0.25f;
        play(S_EMPTY, 0.8f);
        startReload();
        return;
    }
    mag[weapon]--;
    playerFought = 1.5f;
    shootCool = (shootCool > -0.02f ? shootCool : 0) + 60.0f / w->rpm;
    spread = (scoped ? 0.0008f : w->spread) + (w->kind == K_SHOTGUN ? 0 : sprayOf(weapon) ? recoil * 0.025f : recoil * 0.08f);
    (void)moving;
    /* ruch jak w CS: w skoku bardzo niecelnie, w kucki jak stojac, po zatrzymaniu celnosc wraca */
    cone = onLadder >= 0 ? MOVEACC[weapon][1] / 1000.0f * LAD_ACC : !onGround ? MOVEACC[weapon][1] / 1000.0f : eye < 1.3f ? 0 : moveCone(weapon, accSpeed, keys[VK_SHIFT]);
    if (onGround) cone += landPen;
    if (eye < 1.3f) spread *= w->kind == K_SHOTGUN ? 0.85f : 0.6f;
    for (i = 0; i < MAX_BOTS; i++) where[i] = -1;
    recoilShot(weapon, &offX, &offY);              /* stopnie: o tyle pocisk ucieka od celowania */
    offX *= PI / 180; offY *= PI / 180;

    for (k = 0; k < w->pellets; k++) {
        float turn = frand() * 2 * PI, off = frand() * cone, best;
        V3 d = add(dirFrom(yaw + offX, pitch + offY), v3((frand() - 0.5f) * 2 * spread, (frand() - 0.5f) * 2 * spread, (frand() - 0.5f) * 2 * spread)), end;
        d = norm(add(d, add(mul(right, cosf(turn) * off), mul(up, sinf(turn) * off))));
        if (k < 16) shotDir[k] = d;
        best = rayShot(o, d, 100);
        int group = HG_CHEST, hit = rayActors(o, d, &best, &group), dh = destRay(o, d, &best);
        if (dh >= 0) { hit = -1; destDamage(dh, w->dmg * (w->pellets > 1 ? 1.0f : 1.0f), add(o, mul(d, best)), d, PLAYER); }
        end = add(o, mul(d, best));
        if (k < 4) addTracer(add(add(o, mul(d, 0.8f)), add(mul(right, 0.15f), v3(0, -0.12f, 0))), end);
        if (hit >= 0) {
            float raw = w->dmg * powf(w->range, best / 9.525f) * HG_MULT[group];
            {
                float got = throughArmor(&bots[hit], weapon, raw, group);
                total[hit] += got;
                if (got >= 1) woundHit(hit, o, d, group, got, WK_BULLET);
            }
            if (where[hit] < 0 || group == HG_HEAD) { where[hit] = group; at[hit] = end; }
        } else if (best < 99 && dh < 0) spawnParts(sub(end, mul(d, 0.05f)), 0.85f, 0.75f, 0.5f, w->pellets > 1 ? 2 : 5);
        if (hit < 0 && dh < 0) markShot(o, d, best, holeSize(weapon));
    }
    if (netOn) netSendFire(o, shotDir, w->pellets < 16 ? w->pellets : 16);     /* obrazenia policzy serwer */
    fireSound();
    flashT = 0.05f;
    recoil = clampf(recoil + w->kick, 0, 0.35f);
    noise(ppos, playerSide);
    if (zoom && (weapon == W_AWP || weapon == W_SCOUT)) { rezoom = zoom; zoom = 0; }     /* przeladowanie zamka */

    for (i = 0; i < nbots && !netOn; i++)
        if (where[i] >= 0 && total[i] >= 1 && bots[i].alive) damageBot(i, total[i], where[i], at[i], weapon);
}

/* bot nie schodzi z pol, po ktorych umie wyznaczyc trase (inaczej klinowal sie przy przedmiotach) */
static int botMayStand(const Bot *b, V3 p)
{
    if (overlaps(p, 1.8f)) return 0;
    if (lvlNow() && b->pos.y - terrainSupport(p, RADIUS, p.y + 0.05f) > STEP_UP) return 0;      /* nie schodzi z krawedzi */
    return walkable((int)(p.x / CELL), (int)(p.z / CELL)) || !walkable((int)(b->pos.x / CELL), (int)(b->pos.z / CELL));
}

/* wejscie na stopien albo rampe: podnosi p na wysokosc terenu pod nowym miejscem */
static void stepUp(V3 *p)
{
    float f;
    if (!lvlNow()) return;
    f = terrainSupport(*p, RADIUS, p->y + STEP_UP);
    if (f > p->y) p->y = f;
}

static void moveBot(Bot *b, float dx, float dz)
{
    V3 p = b->pos;
    p.x += dx;
    stepUp(&p);
    if (botMayStand(b, p)) { b->pos.x = p.x; b->pos.y = p.y; }
    p = b->pos;
    p.z += dz;
    stepUp(&p);
    if (botMayStand(b, p)) { b->pos.z = p.z; b->pos.y = p.y; }
}

/* postacie sterowane przez komputer opadaja na teren (schody w dol, zepchniecie z krawedzi) */
static void botsSettle(float dt)
{
    int i;
    if (!lvlNow()) return;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        float f = terrainSupport(b->pos, RADIUS, b->pos.y + 0.05f);
        if (!b->alive) b->lad = 0;
        if (b->lad) continue;                              /* wisi na drabinie */
        if (b->pos.y <= f) continue;
        if (b->pos.y - f > STEP_UP) f = b->pos.y - 9.0f * dt > f ? b->pos.y - 9.0f * dt : f;
        b->pos.y = f;
    }
}

#include "wrecz.h"
#include "ciala.h"
#include "boty.h"
#include "tryb.h"
#include "drabiny.h"

/* ---------------------------------------------------------------- kamera po smierci: plynnie za plecami kolegi */
#define CAM_GAP   0.25f      /* tyle kamera trzyma sie od scian i przedmiotow */
#define CAM_FAR   1.9f
#define CAM_RISE  0.08f      /* kamera nisko, zeby nie wchodzila w tablice nad przejsciami */
#define CAM_TURN  0.30f      /* czas wygladzania obrotu (s) */
#define CAM_SPIN  3.5f       /* najszybszy obrot kamery (rad/s) */
#define CAM_AHEAD 0.20f      /* im mniej, tym wczesniej kamera przysuwa sie przed rogiem */
#define SPEC_HOLD 1.0f       /* tyle widok zostaje przy koledze, ktory padl */
#define SPEC_HOLD_MAX 9.0f   /* ... a przy jego glosie smierci najdluzej tyle */
static int specId = -1;      /* za kim idzie wygladzona kamera */
static float specYaw, specVel, specDist, specHold;
static V3 specCam;

static V3 specBack(float a) { return norm(v3(-sinf(a), CAM_RISE, cosf(a))); }

/* ile wolnego jest za glowa: sciany i przedmioty powiekszone o CAM_GAP, zeby rog nie wchodzil w obraz */
static float camRoom(V3 head, V3 d)
{
    int i;
    float best = CAM_FAR;
    for (i = 0; i < nbox; i++) {
        V3 g = v3(CAM_GAP, CAM_GAP, CAM_GAP);
        float t = rayBox(head, d, sub(boxes[i].mn, g), add(boxes[i].mx, g));
        if (t >= 0 && t < best) best = t;
    }
    return best;
}

static void specUpdate(float dt)
{
    const Bot *b;
    V3 head;
    float diff, aim, w, x, e, tmp, now, want, t;
    int k;
    if (!pdead || spectate < 0 || spectate >= nbots) { specId = -1; return; }
    b = &bots[spectate];
    if (!b->alive) return;                       /* padl: obraz chwile stoi */
    head = add(b->pos, v3(0, 1.85f, 0));
    if (specId != spectate) {                    /* nowa osoba: od razu na miejsce */
        specId = spectate;
        specYaw = b->yaw;
        specVel = 0;
        specDist = camRoom(head, specBack(specYaw));
    }
    /* boty obracaja sie skokami, kamera dochodzi do nich jak na tlumionej sprezynie */
    diff = specYaw - b->yaw;
    while (diff > PI) diff -= 2 * PI;
    while (diff < -PI) diff += 2 * PI;
    aim = specYaw - clampf(diff, -CAM_SPIN * CAM_TURN, CAM_SPIN * CAM_TURN);      /* obrot nie szybszy niz CAM_SPIN */
    diff = specYaw - aim;
    while (diff > PI) diff -= 2 * PI;
    while (diff < -PI) diff += 2 * PI;
    w = 2.0f / CAM_TURN;
    x = w * dt;
    e = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
    tmp = (specVel + w * diff) * dt;
    specVel = (specVel - w * tmp) * e;
    specYaw = aim + (diff + tmp) * e;
    while (specYaw > PI) specYaw -= 2 * PI;                  /* kat zostaje w zakresie, bez utraty dokladnosci */
    while (specYaw < -PI) specYaw += 2 * PI;
    /* odleglosc: promienie po bokach zapowiadaja rog wczesniej, wiec kamera przysuwa sie zawczasu */
    now = want = camRoom(head, specBack(specYaw));
    for (k = -3; k <= 3; k++) {
        if (!k) continue;
        t = camRoom(head, specBack(specYaw + k * 0.2f)) + (k < 0 ? -k : k) * CAM_AHEAD;
        if (t < want) want = t;
    }
    specDist += (want - specDist) * (1.0f - expf(-(want < specDist ? 10.0f : 2.5f) * dt));
    if (specDist > now) specDist = now;          /* nigdy za sciana */
    specCam = add(head, mul(specBack(specYaw), specDist));
}

/* gdzie wzgledem glowy sluchacza jest miejsce at: kat od kierunku patrzenia, odleglosc, czy za sciana */
static void hearing(V3 at, float *az, float *dist, int *wall)
{
    V3 ear = listener();
    float dx = at.x - ear.x, dz = at.z - ear.z;
    float face = !pdead ? yaw : specId >= 0 && specId == spectate ? specYaw : 0;    /* jak kamera w render() */
    float a = atan2f(dx, -dz) - face;
    while (a > PI) a -= 2 * PI;
    while (a < -PI) a += 2 * PI;
    *az = a;
    *dist = sqrtf(dx * dx + dz * dz);
    *wall = *dist > 1.0f && !visible(add(ear, v3(0, 1.6f, 0)), add(at, v3(0, 1.0f, 0)));
}

/* skad mowi glos: -1 okrzyk bota, 0..NCRY-1 bol i smierc; 0, gdy to gracz (wlasny glos gra po rowno) */
static int speakerAt(int slot, V3 *at)
{
    int who = slot < 0 ? (tauntT > 0 ? tauntWho : -1) : (pain[slot].t > 0 ? pain[slot].who : -1);
    if (who < 0 || who == PLAYER || who >= nbots) return 0;
    *at = posOf(who);
    return 1;
}

/* postac, w ktorej siedzialaby kamera, nie jest rysowana */
static int hiddenByCam(int i)
{
    if (!pdead || state != ST_PLAY || specId < 0 || specId != spectate) return 0;
    if (i == specId && specDist < 0.9f) return 1;
    return flatDist(bots[i].pos, specCam) < 0.6f && fabsf(bots[i].pos.y + 1.0f - specCam.y) < 1.4f;
}

static void updateEffects(float dt)
{
    int i;
    miniT += dt * (php > 50 && php <= 75 ? 0.6f : 1.0f);        /* lekko ranny rusza sie wolniej */
    if (php < miniHp - 0.5f && php > 0) miniFlinch = 1.0f;
    miniHp = php;
    miniFlinch = miniFlinch > dt * 2.2f ? miniFlinch - dt * 2.2f : 0;
    for (i = 0; i < 64; i++) if (tracers[i].life > 0) tracers[i].life -= dt;
    for (i = 0; i < 256; i++) {
        if (parts[i].life <= 0) continue;
        parts[i].life -= dt;
        parts[i].v.y -= 9 * dt;
        parts[i].p = add(parts[i].p, mul(parts[i].v, dt));
    }
    if (dmgFlash > 0) dmgFlash -= dt;
    updateShake(dt);
    for (i = 0; i < HURT_MARKS; i++) if (hurtMark[i].t > 0) hurtMark[i].t -= dt;
    if (hitMark > 0) hitMark -= dt;
    if (msgT > 0) msgT -= dt;
    if (flashT > 0) flashT -= dt;
    if (whiteT > 0) whiteT -= dt;
    if (popT > 0) popT -= dt;
    if (hitT > 0) hitT -= dt;
    if (praiseT > 0) praiseT -= dt;
    if (deadCamT > 0) { deadCamT -= dt; deadCamAge += dt; if (deadCamHitT >= 0) deadCamHitT += dt; }
    if (joyT > 0) { joyT -= dt; joyAge += dt; }
    for (i = 0; i < 5; i++) if (feed[i].t > 0) feed[i].t -= dt;
    specUpdate(dt);
}

/* polowa pionowego kata widzenia w stopniach */
static float viewHalf(void)
{
    if (!zoom) return 37.0f;
    if (WEAP[weapon].kind == K_SNIPER) return zoom == 1 ? 16.0f : 5.0f;
    return 24.0f;
}

/* 4: po kolei granaty, a na koncu przedmiot do rzucania (z rzuty.h) */
static void takeOutItem(void);

static void cycleNade(void)
{
    int has = hands[PLAYER].held >= 0;
    int from = itemOut ? 0 : isNade(weapon) ? weapon - W_HE + 1 : 0, k;
    for (k = 0; k < 4; k++) {
        int slot = (from + k) % 4;
        if (slot < 3 && nade[slot]) { selectWeapon(W_HE + slot); return; }
        if (slot == 3 && has) { takeOutItem(); return; }
    }
}

static void nextWeapon(void)
{
    int list[8], n = 0, i;
    if (priW >= 0) list[n++] = priW;
    if (secW >= 0) list[n++] = secW;
    list[n++] = W_KNIFE;
    for (i = 0; i < 3; i++) if (nade[i]) list[n++] = W_HE + i;
    if (owns(W_BOMB)) list[n++] = W_BOMB;
    for (i = 0; i < n; i++)
        if (list[i] == weapon) break;
    selectWeapon(list[(i + 1) % n]);
}

/* G: ogladanie broni; noz ma swoje mlynki */
static void startLook(void)
{
    if (reloadT > 0 || zoom || nadeArm || throwT > 0 || itemOut || weapon == W_BOMB) return;
    if (weapon == W_KNIFE) { if (knife.anim == KN_IDLE) knifeStart(&knife, KN_INSPECT); return; }
    if (isNade(weapon) && !nade[weapon - W_HE]) return;
    lookKeys(weapon, &lookDur);
    lookT = lookDur;
    lookW = weapon;
}

/* strzal, przeladowanie, luneta albo zmiana broni przerywaja ogladanie */
static void updateLook(float dt)
{
    LookKey a, b;
    if (lookT <= 0) return;
    if (weapon != lookW || reloadT > 0 || zoom || itemOut || nadeArm || mouseDown || mousePressed || mousePressedR) { lookT = 0; return; }
    a = lookPose(weapon, 1 - lookT / lookDur);
    lookT -= dt;
    b = lookPose(weapon, 1 - lookT / lookDur);
    if ((a.mag < 0.05f && b.mag >= 0.05f) || (a.mag >= 0.05f && b.mag < 0.05f && lookT > 0)) play(S_CLICK, 0.45f);     /* magazynek */
    if (a.act < 0.008f && b.act >= 0.008f) play(S_CLICK, 0.55f);                                          /* zamek */
}

/* co zrobi E teraz: popchniecie ustepuje podnoszeniu, gdy patrzysz pod nogi na cos do wziecia */
static int playerMeleeOption(int *victim)
{
    float f = (keys['W'] ? 1.0f : 0) - (keys['S'] ? 1.0f : 0), r = (keys['D'] ? 1.0f : 0) - (keys['A'] ? 1.0f : 0), l;
    V3 move;
    int run, act, gun = -1, thing = -1;
#ifdef STREFA_ANDROID
    f += joyF; r += joyR;
#endif
    move = v3(sinf(yaw) * f + cosf(yaw) * r, 0, -cosf(yaw) * f + sinf(yaw) * r);
    l = sqrtf(move.x * move.x + move.z * move.z);
    run = l > 0.5f && !keys[VK_SHIFT] && !keys[VK_CONTROL] && !keys['C'] && onGround;
    if (run) move = mul(move, 1.0f / l);
    act = meleeOption(PLAYER, yaw, run ? &move : NULL, victim, 0);
    if (act == ML_SHOVE && pitch < -0.7f) {
        reachFor(&gun, &thing);
        if (gun >= 0 || thing >= 0) act = ML_NONE;
    }
    return act;
}

/* zamach jak w CS: pamieta, ktorych przyciskow uzyto (1 lewy, 2 prawy, 3 oba); rzut po puszczeniu obu */
static void armThrow(int *arm)
{
    if (mousePressed || (*arm && mouseDown)) *arm |= 1;
    if (mousePressedR || (*arm && mouseDownR)) *arm |= 2;
}

/* czy pod stopami (miedzy nimi a terenem) jest skrzynia albo inny przedmiot */
static int boxUnder(V3 p, float floor_)
{
    int i;
    for (i = 0; i < nbox; i++) {
        const Box *b = &boxes[i];
        if (p.x + RADIUS > b->mn.x && p.x - RADIUS < b->mx.x && p.z + RADIUS > b->mn.z && p.z - RADIUS < b->mx.z &&
            b->mx.y <= p.y + 0.01f && b->mx.y > floor_ + 0.01f) return 1;
    }
    return 0;
}


/* Automatyczny wybor obserwowanego: kto jest teraz najbardziej w grze. Podklada albo rozbraja bombe > walczy (widzi wroga, strzela) >
 * zaraz zawalczy (wrog w zasiegu i w polu ostrzalu albo tuz za rogiem, idzie w jego strone) > ktos niesie bombe / broni podlozonej > reszta. */
#define SPEC_SCAN 0.25f      /* co ile sekund liczy ocene */
#define SPEC_DWELL 2.5f      /* najkrocej tyle zostaje przy jednej osobie */
#define SPEC_MARGIN 14.0f    /* o tyle wyzsza ocena, zeby przelaczyc */
static float specScore(int i, const wchar_t **why)
{
    Bot *b = &bots[i];
    V3 eyeAt = add(b->pos, v3(0, 1.5f, 0));
    float s = 4.0f + clampf(len(b->vel) * 0.8f, 0, 6.0f), soon = 0;
    const wchar_t *w = L"";
    int e;
    if (defuser == i) { s += 100.0f; w = L"rozbraja bombę"; }
    else if (bombCarrier == i && plantT > 0) { s += 100.0f; w = L"podkłada bombę"; }
    else if (b->target >= 0 || b->burst > 0) { s += 70.0f + (b->burst > 0 ? 10.0f : 0.0f); w = L"walczy"; }
    for (e = 0; e < nbots; e++) {
        float d, p;
        V3 toE;
        if (!bots[e].alive || bots[e].side == b->side || bots[e].blind > 0) continue;
        toE = sub(bots[e].pos, b->pos);
        d = flatDist(bots[e].pos, b->pos);
        if (d > 32.0f || fabsf(toE.y) > 4.0f) continue;
        if (canShoot(eyeAt, add(bots[e].pos, v3(0, 1.4f, 0))) && !smoked(eyeAt, add(bots[e].pos, v3(0, 1.4f, 0)))) {
            p = 55.0f - d * 1.2f;                                    /* sa w swoim polu ostrzalu: zaraz sie zacznie */
            if (bots[e].target == i) p += 25.0f;                     /* wrog tez go widzi */
        } else p = d < 14.0f ? 26.0f - d : 0;                        /* tuz za rogiem */
        if (p > 0 && len(b->vel) > 0.5f && (b->vel.x * toE.x + b->vel.z * toE.z) > 0) p += 10.0f;       /* idzie na niego */
        if (p > soon) soon = p;
    }
    if (soon > 0) { s += soon; if (!*w) w = L"zaraz walka"; }
    if (b->hunt > 0 && soon <= 0) s += 12.0f;                        /* szuka wroga po dzwieku */
    if (bombCarrier == i && bombState == BOMB_CARRIED) s += 8.0f;
    if (bombState == BOMB_PLANTED && flatDist(b->pos, bombPos) < 10.0f) s += 18.0f;
    if (why) *why = w;
    return s;
}

static int specBest(void)
{
    int i, best = -1;
    float bs = -1;
    for (i = 0; i < nbots; i++) {
        float s;
        if (!bots[i].alive || bots[i].side != playerSide) continue;
        s = specScore(i, 0) + (i == spectate ? 3.0f : 0);
        if (s > bs) { bs = s; best = i; }
    }
    return best;
}

static float specScan, specDwell;

static void updatePlayer(float dt)
{
    float floorY;
    int wasAir;
    float fall;
    float fx, fz, mx = 0, mz = 0, l, speed, targetEye, height, look = sens * tanf(viewHalf() * PI / 180) / tanf(37.0f * PI / 180);
    int laddered, down = stunned(PLAYER), grab = -1, grabGun = -1, grabBody = -1;      /* przewrocony: nie chodzi, nie strzela */
    if (netOn) { pressed['E'] = pressed['G'] = pressed['4'] = pressed['5'] = pressed['6'] = 0; keys['E'] = 0; }   /* w sieci: bez bomby, przedmiotow i lupu */
    int crouch = keys[VK_CONTROL] || keys['C'], walk = keys[VK_SHIFT], moving, frozen = freezeT > 0, planting = 0, defusing = 0;
    V3 p, before;

    if (pdead) {                       /* obserwowanie kolegow */
        int k, hand = mousePressed, next = hand || spectate < 0;
        if (spectate >= 0 && !bots[spectate].alive) {
            specHold += dt;
            if ((specHold >= SPEC_HOLD && deathVoiceLeft(spectate) <= 0) || specHold >= SPEC_HOLD_MAX) next = 1;     /* czeka, az dokonczy ostatnie slowa */
        } else specHold = 0;
        if (specAuto && !next && spectate >= 0) {              /* automat: przelacza na tego, kto jest w centrum wydarzen (takze przed pierwszym strzalem) */
            specDwell += dt;
            specScan -= dt;
            if (specScan <= 0) {
                int best = specBest();
                specScan = SPEC_SCAN;
                if (best >= 0 && best != spectate && specDwell >= SPEC_DWELL &&
                    specScore(best, 0) > specScore(spectate, 0) + SPEC_MARGIN) { spectate = best; specDwell = 0; }
            }
        }
        if (next) {
            int from = spectate < 0 ? nbots - 1 : spectate, found = -1, wasAuto = specAuto;
            specHold = 0; specDwell = 0; specScan = 0;
            if (specAuto && !hand) found = specBest();
            else {
                if (hand && specAuto) specAuto = 0;            /* reczne przelaczenie wylacza automat */
                for (k = 1; k <= nbots; k++) {
                    int i = (from + k) % nbots;
                    if (bots[i].alive && bots[i].side == playerSide) {
                        found = i;
                        if (hand && !wasAuto && from + k >= nbots && spectate >= 0 && bots[spectate].alive) { specAuto = 1; found = specBest(); }   /* po ostatnim: znow automat */
                        break;
                    }
                }
            }
            spectate = found;
        }
        zoom = rezoom = 0;
        nadeArm = 0;
        updateNades(dt);
        return;
    }

    if (down) look *= 0.35f;
    yaw += mouseDX * look;
    pitch = clampf(pitch - mouseDY * look, -1.5f, 1.5f);
    recoilUpdate(weapon, dt);
    /* podkladanie bomby i rozbrajanie: trzymasz przycisk i stoisz w miejscu */
    if (weapon == W_BOMB && !owns(W_BOMB)) { weapon = bestGun(); deployT = 0.3f; }
    if (weapon == W_BOMB && !itemOut && !down && phase == PH_LIVE && (mouseDown || keys['E'])) {
        if (siteAt(ppos) < 0) { if (mousePressed || pressed['E']) say(L"Bombę podłożysz tylko na A albo B"); }
        else if (onGround) planting = 1;
    }
    if (planting) {
        if (plantT <= 0) { codeShown = 0; noise(ppos, SIDE_DARK); }
        plantT += dt;
        if (plantT >= PLANT_TIME) { plantBomb(PLAYER); planting = 0; }
    } else if (bombCarrier == PLAYER) plantT = 0;
    if (playerSide == SIDE_LIGHT && !down && bombState == BOMB_PLANTED && phase == PH_LIVE && keys['E'] && onGround &&
        flatDist(ppos, bombPos) < 1.8f && fabsf(ppos.y - bombPos.y) < 1.3f && (defuser < 0 || defuser == PLAYER)) {
        if (defuser < 0) { nadeArm = 0; noise(ppos, SIDE_LIGHT); defuser = PLAYER; defuseT = 0; codeShown = 0; soundAt(ppos, S_DEFUSE, 1.0f, VOICE_RANGE); buyMenu = BM_CLOSED; zoom = rezoom = 0; reloadT = 0; }
        defuseT += dt;
        defusing = 1;
        if (defuseT >= (pkit ? DEFUSE_KIT : DEFUSE_TIME)) { defuseDone(PLAYER); defusing = 0; }
    } else if (defuser == PLAYER) { defuser = -1; defuseT = 0; }
    /* E przy kims: kopniak w lezacego, bark w biegu albo popchniecie */
    {
        int used = 0;
        if (pressed['E'] && !planting && !defusing && !down && carryId < 0) {
            int v = -1, act = playerMeleeOption(&v);
            if (act) {
                used = 1;
                if (!meleeBusy(PLAYER) && melee[PLAYER].cool <= 0) meleeStart(PLAYER, act, v);
            }
        }
        /* E: podniesienie broni albo przedmiotu, o ile nie sluzy akurat do bomby */
        if (pressed['E'] && !used && !planting && !defusing && carryId < 0) reachFor3(&grabGun, &grab, &grabBody);
        /* E przy drzwiach (gdy nie ma nic do podniesienia): otwiera albo zamyka */
        if (pressed['E'] && !used && !planting && !defusing && !down && carryId < 0 && grab < 0 && grabGun < 0 && grabBody < 0) {
            int dr = doorReach();
            if (dr >= 0) { doorToggle(dr); used = 1; }
        }
        /* bez niczego w zasiegu (albo gdy lezysz) E to okrzyk */
        if (pressed['E'] && !used && !planting && !defusing && ((grab < 0 && grabGun < 0 && grabBody < 0) || down)) {
            if (!down && kitRefused()) sayKitRefused(); else playerShout();
        }
    }
    if (planting || defusing || down || liftT > 0 || melee[PLAYER].act == ML_LUNGE || melee[PLAYER].act == ML_KICK) frozen = 1;
    if (down) crouch = 0;

    fx = sinf(yaw); fz = -cosf(yaw);
    if (!frozen) {
        if (keys['W']) { mx += fx; mz += fz; }
        if (keys['S']) { mx -= fx; mz -= fz; }
        if (keys['D']) { mx -= fz; mz += fx; }
        if (keys['A']) { mx += fz; mz -= fx; }
#ifdef STREFA_ANDROID
        mx += fx * joyF - fz * joyR;
        mz += fz * joyF + fx * joyR;
#endif
    }
    l = sqrtf(mx * mx + mz * mz);
    moving = l > 0.1f;
    before = ppos;

    if (onGround) {
        if (!crouch && (eye < EYE_STAND - 0.05f || ppos.y + 1.8f > ceilingY()) && overlaps(ppos, 1.8f)) crouch = 1;
        duckT = crouch ? duckT + dt : 0;
        airSlow = airDuck = duckT > DUCK_TIME;
    } else {
        if (crouch && !airDuck) {               /* nogi w gore, oczy zostaja i plynnie opadaja */
            p = ppos; p.y += CROUCH_TUCK;
            if (!overlaps(p, 1.2f)) { ppos = p; eye -= CROUCH_TUCK; airDuck = 1; }       /* o ile nad glowa jest miejsce */
        } else if (!crouch && airDuck) {        /* prostowanie nog, tylko gdy jest na to miejsce */
            p = ppos; p.y = p.y > CROUCH_TUCK ? p.y - CROUCH_TUCK : 0;
            if (overlaps(p, 1.8f)) crouch = 1;
            else { eye += ppos.y - p.y; ppos = p; airDuck = 0; }
        }
        if (!crouch && overlaps(ppos, 1.8f)) crouch = 1;          /* pod niskim sufitem nie prostuje sie w locie */
        duckT = airDuck ? 1.0f : 0;             /* ladowanie w kucku = pelne kucniecie */
    }
    targetEye = crouch ? EYE_CROUCH : EYE_STAND;
    eye += (targetEye - eye) * clampf(dt * 12, 0, 1);
    height = crouch ? 1.2f : 1.8f;

    /* w locie kucniecie nie hamuje, chyba ze skok zaczal sie z pelnych kucek */
    speed = crouch && (onGround || airSlow) ? 2.2f : (walk ? 2.6f : 5.8f * WEAP[weapon].mobility / 250.0f);
    if (zoom && WEAP[weapon].kind == K_SNIPER && speed > 2.6f) speed = 2.6f;
    if (carryId >= 0) speed *= 0.62f;                 /* ciało jest ciężkie */
    pMove = moving && !frozen ? v3(mx / l * speed, 0, mz / l * speed) : v3(0, 0, 0);
    laddered = ladderPlayer(dt, !frozen && !down && carryId < 0, keys[VK_SPACE] || keys[VK_LMENU]);
    if (laddered) crouch = 0;
    ladderTick(dt);
    if (!laddered) {
    if (moving) {
        p = ppos; p.x += mx / l * speed * dt;
        if (onGround) stepUp(&p);
        if (!overlaps(p, height)) { ppos.x = p.x; ppos.y = p.y; }
        p = ppos; p.z += mz / l * speed * dt;
        if (onGround) stepUp(&p);
        if (!overlaps(p, height)) { ppos.z = p.z; ppos.y = p.y; }
    }

    if (!frozen && (keys[VK_SPACE] || keys[VK_LMENU]) && onGround && carryId < 0) { pvy = JUMP_SPEED * trampBoost(ppos); onGround = 0; play(S_JUMP, 0.45f); jumpLoud = 0.9f; }
    wasAir = !onGround;
    fall = pvy;
    p = ppos;
    p.y += onGround ? -0.002f : (pvy - 7.0f * dt) * dt;
    pvy -= 14.0f * dt;
    floorY = terrainSupport(ppos, RADIUS, ppos.y + 0.05f);
    if (lvlNow() && onGround && ppos.y > floorY && ppos.y - floorY <= STEP_UP && !boxUnder(ppos, floorY)) p.y = floorY;   /* schody w dol */
    if (p.y <= floorY) { ppos.y = floorY; pvy = 0; onGround = 1; }
    else if (overlaps(p, height)) {
        if (p.y < ppos.y) {                 /* ladowanie na skrzyni */
            int i;
            for (i = 0; i < nbox; i++) {
                Box *b = &boxes[i];
                if (p.x + RADIUS > b->mn.x && p.x - RADIUS < b->mx.x && p.z + RADIUS > b->mn.z && p.z - RADIUS < b->mx.z &&
                    b->mx.y <= ppos.y + 0.01f && b->mx.y > p.y) ppos.y = b->mx.y;
            }
            onGround = 1;
        }
        pvy = 0;
    } else { ppos.y = p.y; onGround = 0; }
    }
    if (ppos.y + eye > ceilingY() - 0.08f) eye = ceilingY() - 0.08f - ppos.y;      /* oczy nigdy za sufitem */
    if (wasAir && onGround && fall - 14.0f * dt < -3.5f) { play(S_LAND, 0.55f); jumpLoud = 0.4f; landPen = MOVEACC[weapon][2] / 1000.0f; }
    if (pdead || phase == PH_FREEZE || onLadder >= 0 || (onGround && !wasAir)) fallPeak = ppos.y;       /* wysokosc, z ktorej gracz zaczal spadac */
    else if (!onGround && ppos.y > fallPeak) fallPeak = ppos.y;
    if (wasAir && onGround && !pdead && phase != PH_FREEZE) {
        float drop = fallPeak - ppos.y;
        if (drop > FALL_SAFE) {                                  /* bolesny upadek: 25 HP z 3 m, proporcjonalnie wiecej i mniej */
            float d = floorf((drop - FALL_SAFE) * FALL_PER_M + 0.5f);
            if (d >= 1) {
                dmgFall = 1;
                dmgFlash = 0.5f; play(S_THUD, 0.9f); play(S_HURT, 0.6f);
                chatAdd(PLAYER, FALLTXT[playerChar][rand() % FALLTXT_N], -1);
                applyDamage(PLAYER, d, -1, W_KNIFE, 0);
                dmgFall = 0;
            }
        }
        fallPeak = ppos.y;
    }
    {
        float real = dt > 0 ? flatDist(before, ppos) / dt : 0;
        if (real >= accSpeed) accSpeed = real;
        else {
            accSpeed *= expf(-ACC_FRICTION * dt);
            if (accSpeed < real) accSpeed = real;
        }
        landPen *= powf(0.1f, dt / MOVEACC[weapon][3]);
    }
    if (jumpLoud > 0) jumpLoud -= dt;

    if (moving && onGround) {
        bobT += dt * speed * 2.0f;
        if (!walk && !crouch) {
            stepT -= dt;
            if (stepT <= 0) { play(S_FOOT + rand() % 4, 0.30f); stepT = 0.34f; }
        }
    }

    if (down) { itemArm = nadeArm = 0; lookT = 0; updateNades(dt); return; }
    if (defusing) { lookT = 0; updateNades(dt); return; }
    if (grabBody >= 0) bodyStartLift(grabBody);
    if (carryId >= 0) { playerBodyUpdate(dt, frozen); updateNades(dt); return; }
    if (grab >= 0) playerPickup(grab);
    if (grabGun >= 0) playerGrabGun(grabGun);
    buyInput();                              /* przy otwartym menu zuzywa cyfry */
    if (pressed['1'] && priW >= 0) selectWeapon(priW);
    if (pressed['2'] && secW >= 0) selectWeapon(secW);
    if (pressed['3']) selectWeapon(W_KNIFE);
    if (pressed['4']) cycleNade();
    if (pressed['5'] && owns(W_BOMB)) selectWeapon(W_BOMB);
    if (pressed['6']) takeOutItem();
    if (pressed['G'] && itemOut) playerDropItem();
    else if (pressed['G'] && weapon == W_BOMB && phase != PH_FREEZE) {
        dropBomb(spotAhead(ppos, yaw));
        if (bombState == BOMB_DROPPED) bombSay(PLAYER, BMB_THROW);
        dropDelay = 1.5f;
        selectWeapon(bestGun());
        lastWeapon = W_KNIFE;
    }
    else if (pressed['G']) playerDropGun();
    if (pressed['H']) startLook();                     /* ogladanie broni */
    if (pressed['Q'] && owns(lastWeapon)) selectWeapon(lastWeapon);
    if (wheel) nextWeapon();
    if (pressed['R'] && !itemOut) startReload();
    updateLook(dt);

    if (shootCool > 0) shootCool -= dt;
    if (deployT > 0) deployT -= dt;
    if (throwT > 0) throwT -= dt;
    recoil = clampf(recoil - dt * 0.35f, 0, 1);
    if (rezoom && shootCool <= 0) { zoom = rezoom; rezoom = 0; }
    if (reloadT > 0) {
        reloadT -= dt;
        if (reloadT <= 0) {
            int need = WEAP[weapon].mag - mag[weapon];
            if (need > res[weapon]) need = res[weapon];
            if (WEAP[weapon].kind == K_SHOTGUN && need > 1) need = 1;      /* po jednym naboju */
            mag[weapon] += need;
            res[weapon] -= need;
            play(S_RELOAD, 0.7f);
            if (WEAP[weapon].kind == K_SHOTGUN && mag[weapon] < WEAP[weapon].mag && res[weapon] > 0) reloadT = WEAP[weapon].reload;
        }
    }
    if (itemOut) {
        /* jak granat: wcisniecie to zamach, rzut dopiero po puszczeniu przycisku */
        if (itemArm || (!frozen && pickT <= 0 && shootCool <= 0)) armThrow(&itemArm);
        if (itemArm && !mouseDown && !mouseDownR) playerThrow(itemArm);
    } else if (weapon == W_KNIFE) {
        knifeUpdate(&knife, dt, clampf(mouseDX * 0.9f, -60, 60) + (moving && onGround ? sinf(bobT * 0.8f) * speed * 0.9f * dt * 60 : 0));
        if (pressed['F'] && knife.anim == KN_IDLE) knifeStart(&knife, KN_INSPECT);
        if (!frozen) {
            if (mousePressedR) knifeAttack(1);
            else if (mouseDown) knifeAttack(0);
        }
        if (swingT > 0) {
            swingT -= dt;
            if (swingT <= 0) knifeStrike();
        }
    } else if (weapon == W_BOMB) {
        /* obsluzone wyzej */
    } else if (isNade(weapon)) {
        /* wcisniecie przygotowuje granat, rzut dopiero po puszczeniu przycisku */
        if (nadeArm || (!frozen && shootCool <= 0 && nade[weapon - W_HE])) {
            int was = nadeArm;
            armThrow(&nadeArm);
            if (!was && nadeArm) play(S_CLICK, 0.5f);
        }
        if (nadeArm && !mouseDown && !mouseDownR) { throwNade(nadeArm); nadeArm = 0; }
        if (throwT <= 0 && !nade[weapon - W_HE]) { selectWeapon(bestGun()); lastWeapon = W_KNIFE; }
    } else {
        if (mousePressedR && WEAP[weapon].zoom && reloadT <= 0) {
            if (rezoom && shootCool > 0) rezoom = (rezoom + 1) % (WEAP[weapon].zoom + 1);   /* w trakcie przeladowania zamka: zmienia tylko stopien, do ktorego luneta wroci */
            else { zoom = (zoom + 1) % (WEAP[weapon].zoom + 1); rezoom = 0; }
            play(S_CLICK, 0.3f);
        }
        if (!frozen && (mousePressed || (mouseDown && WEAP[weapon].automatic))) fire(moving);
    }
    updateNades(dt);
}

/* ---------------------------------------------------------------- grafika */
/* prostopadloscian z cieniowaniem scian; tu/tv = ile razy powtorzyc teksture (0 = bez tekstury) */
static void drawBox(V3 a, V3 b, float r, float g, float bl, int textured, float vscale)
{
    float w = textured ? (b.x - a.x) / 2 : 0, d = textured ? (b.z - a.z) / 2 : 0, h = textured ? (b.y - a.y) / vscale : 0;
#define SHADE(s) glColor3f(r * (s), g * (s), bl * (s))
#define V(u, v, x, y, z) glTexCoord2f(u, v); glVertex3f(x, y, z)
    glBegin(GL_QUADS);
    SHADE(1.00f);
    V(0, 0, a.x, b.y, a.z); V(0, d, a.x, b.y, b.z); V(w, d, b.x, b.y, b.z); V(w, 0, b.x, b.y, a.z);
    SHADE(0.45f);
    V(0, 0, a.x, a.y, a.z); V(w, 0, b.x, a.y, a.z); V(w, d, b.x, a.y, b.z); V(0, d, a.x, a.y, b.z);
    SHADE(0.85f);
    V(0, h, a.x, a.y, b.z); V(w, h, b.x, a.y, b.z); V(w, 0, b.x, b.y, b.z); V(0, 0, a.x, b.y, b.z);
    SHADE(0.70f);
    V(0, h, b.x, a.y, a.z); V(w, h, a.x, a.y, a.z); V(w, 0, a.x, b.y, a.z); V(0, 0, b.x, b.y, a.z);
    SHADE(0.75f);
    V(0, h, b.x, a.y, b.z); V(d, h, b.x, a.y, a.z); V(d, 0, b.x, b.y, a.z); V(0, 0, b.x, b.y, b.z);
    SHADE(0.62f);
    V(0, h, a.x, a.y, a.z); V(d, h, a.x, a.y, b.z); V(d, 0, a.x, b.y, b.z); V(0, 0, a.x, b.y, a.z);
    glEnd();
#undef V
#undef SHADE
}
static void cube(float x, float y, float z, float w, float h, float d, float r, float g, float b)
{
    drawBox(v3(x - w / 2, y - h / 2, z - d / 2), v3(x + w / 2, y + h / 2, z + d / 2), r, g, b, 0, 1);
}

#include "swiat.h"
#include "niszcz_rys.h"
#include "niszcz_rys2.h"
#include "niszcz_rys3.h"

static void loadMap(int i)
{
    curMap = i;
    MSC = mapRealScale(&mapSet[i]); CELL = 2.0f * MSC; LU = 0.25f * MSC;
    ndest = 0;
    buildMap();
    doorsBuild();
    ladInit();
    clearHoles();
    loadMapGraphics();
}

/* tryb szybki: dotychczasowe mapy; klasyczny: uklady z wysokosciami na wzor map z CS */
static int classicMode;

static void setMode(int classic)
{
    if (classic == classicMode) return;
    classicMode = classic;
    mapSet = classic ? CLASSIC : MAPS;
    loadMap(curMap);
}

static void drawWorld(int ceiling)
{
    if (cullWorld && tilesReady) {                       /* tylko kafelki, które trafiają w widok (kamery albo światła cienia) */
        GLuint ids[3 * TILE_MAX + 2];
        int n = 0, t, k, seen = 0;
        cullFromGL();
        ids[n++] = tileFloor;
        for (k = 0; k < 3; k++) {
            if (k == 2) ids[n++] = tileSites;           /* kolejność jak w jednej liście: ściany, teren, ślady, znaki, rekwizyty */
            for (t = 0; t < nTileX * nTileZ; t++)
                if (wTile[t].used[k] && cullSeen(wTile[t].mn[k], wTile[t].mx[k])) { ids[n++] = wTile[t].list[k]; if (k == 0) seen++; }
        }
        tilesSeen = seen; tilesAll = nTileX * nTileZ;
        for (t = 0; t < n; t++) glCallList(ids[t]);      /* nie glCallLists: ta dodaje glListBase (używany przez tekst) */
    } else
        glCallList(worldList);
    if (ceiling && (mapSet[curMap].flags & MF_CEILING)) drawCeiling();
}

static int hurtLevel(float hp);                    /* w miniatura.h */

/* w ktorym miejscu (wzdluz dlugiej osi modelu) trzyma sie dana rzecz */
static float handGrip(int shape)
{
    switch (shape) {
    case O_CROSS: case O_STICK: case O_HOOK: case O_BROOM: case O_FORK: case O_PADDLE: return -0.19f;
    case O_AXE: case O_PICKAXE: case O_SHOVEL: case O_SPOON: case O_UMBRELLA: return -0.17f;
    case O_HAMMER: case O_CLUB: case O_RACKET: case O_KEY: case O_SAW: return -0.15f;
    case O_SWORD: case O_PAN: case O_SHEARS: return -0.12f;
    case O_WRENCH: case O_KNIFE: case O_SYRINGE: case O_DRILL: case O_PEN: return -0.08f;
    case O_NUNCHAKU: return -0.17f;
    case O_STOP: case O_PROP: case O_LEVEL: case O_FLAG: case O_PEEL: case O_PLUNGER: return -0.19f;
    case O_SCEPTRE: case O_ASPERGIL: case O_ROLLPIN: case O_ROLLER: case O_CANDELABRA: case O_BOARD: case O_WHISK: case O_BAGUETTE: return -0.16f;
    case O_MIRROR: case O_FAN: case O_CHICKEN: case O_STOCK: case O_CLEAVER: case O_TROWEL: case O_SCREWD: case O_REFLEX: case O_OTOSCOPE: case O_SOLDER: case O_ANEMO: case O_TORCH: case O_YOKE: case O_KEYBOARD: case O_PANEL: case O_GUILLOTINE: case O_BOA: return -0.13f;
    case O_TASER: case O_EXTING: case O_NOZZLE: case O_CYL: case O_CHURN: case O_SCOPE: case O_WHOOPEE: case O_SMOKER: case O_TUBE: case O_BINOC: case O_DEFIB: case O_METER: case O_LAPTOP: return -0.07f;
    case O_CENSER: case O_BELL: case O_OILJUG: case O_MAILBAG: case O_SACK: case O_SCALES: return 0.13f;
    case O_STETHO: case O_ROSARY: return -0.12f;
    case O_BOTTLE: case O_CUP: case O_CAN: case O_BUCKET: case O_LANTERN: case O_CHAIN: return -0.07f;
    default: return -0.10f;                                /* ksiazki, pudla, kule: podtrzymane od spodu */
    }
}

static V3 sceneCamPos;                              /* kamera rysowanej sceny (ukrywanie postaci w dymie) */
/* postac stojaca w dymie nie jest widoczna: kamera nie widzi ani nog, ani tulowia, ani glowy (wystajaca czesc zostaje) */
static int inSmokeFromCam(V3 p)
{
    return smoked(sceneCamPos, add(p, v3(0, 0.3f, 0))) && smoked(sceneCamPos, add(p, v3(0, 1.0f, 0))) && smoked(sceneCamPos, add(p, v3(0, 1.65f, 0)));
}
static void drawBots(void)
{
    int i;
    for (i = 0; i < nbots; i++) {
        Bot *b = &bots[i];
        int w = botGun(b), pistol = isPistol(w);
        float swing;
        if (hiddenByCam(i) || !cullSphere(v3(b->pos.x, b->pos.y + 1.0f, b->pos.z), 3.0f) || inSmokeFromCam(b->pos)) continue;
        glPushMatrix();
        glTranslatef(b->pos.x, b->pos.y, b->pos.z);
        glRotatef(-b->yaw * 180 / PI, 0, 1, 0);
        if (!b->alive && body[i].st != BD_NONE) { bodyPose(i); sprawl = body[i].st == BD_CARRY || body[i].st == BD_LIFT ? 0.30f : 0.60f; }
        else if (!b->alive && stun[i].corpse) { fallPose(stun[i].kind, 1, 0); sprawl = 0.6f; }
        else if (!b->alive) { glTranslatef(0, 0.18f * clampf(b->dead, 0, 1), 0); glRotatef(90 * clampf(b->dead, 0, 1), 1, 0, 0); }
        else if (stunned(i)) {
            float k = lieness(i);
            fallPose(stun[i].kind, k, rising(i));
            sprawl = rising(i) ? k * 0.35f : stun[i].t < FALL_T ? k : 0.65f + sinf(stun[i].t * 3.0f) * 0.10f;
        } else if (hands[i].pick > 0) {                          /* schyla sie po przedmiot */
            float u = sinf(clampf(1.0f - hands[i].pick / PICK_ANIM, 0, 1) * PI);
            glTranslatef(0, -0.30f * u, 0);
            glTranslatef(0, 0.80f, 0); glRotatef(-40 * u, 1, 0, 0); glTranslatef(0, -0.80f, 0);
        }
        swing = 0;
        if (b->alive && !stunned(i) && melee[i].act == ML_ITEM) {          /* reka z przedmiotem idzie w gore i spada */
            float u = clampf(melee[i].t / ITEM_T, 0, 1);
            swing = u < 0.42f ? u / 0.42f : clampf(1.0f - (u - 0.42f) / 0.2f, 0, 1);
        } else if (b->alive && !stunned(i) && melee[i].act) {
            float u = melee[i].act == ML_SHOVE ? melee[i].t / SHOVE_T : melee[i].act == ML_KICK ? melee[i].t / KICK_T : melee[i].t / LUNGE_T;
            u = clampf(u, 0, 1);
            if (melee[i].act == ML_SHOVE) pushArm = sinf(u * PI);
            else if (melee[i].act == ML_KICK) { kickLeg = sinf(u * PI); glTranslatef(0, 0, 0.10f * kickLeg); }
            else {                                           /* bark do przodu */
                glTranslatef(0, 0.80f, 0); glRotatef(-25, 0, 1, 0); glRotatef(-42 * clampf(u * 2.5f, 0, 1), 1, 0, 0); glTranslatef(0, -0.80f, 0);
            }
        }
        throwArm = b->alive && hands[i].wind > 0 ? 1.0f : swing;
        if (b->alive && b->lad) { climbK = 1.0f; climbPh = b->walk; }
        bloodLook = b->alive ? hurtLevel(b->hp) : 3;
        woundOf = i;
        drawCharacter(b->ch, b->walk, 1);
        woundOf = -1;
        bloodLook = 0;
        sprawl = throwArm = pushArm = kickLeg = climbK = 0;
        if (b->alive && !stunned(i)) {              /* bron reczna zawodu: w uderzeniu w dloni, a tak przy prawym biodrze */
            const ItemDef *d = handDef(i);
            glPushMatrix();
            if (melee[i].act == ML_ITEM) {
                glTranslatef(0.16f + 0.20f * swing, 1.17f + 0.65f * swing, -0.30f + 0.46f * swing);
                glRotatef(-70 + 100 * swing, 1, 0, 0);
                glTranslatef(0, -handGrip(d->shape), 0);
            } else {
                glTranslatef(0.27f, 0.82f, 0.06f);
                glRotatef(180, 0, 0, 1);
                glScalef(0.65f, 0.65f, 0.65f);
            }
            itemModel(d);
            glPopMatrix();
        }
        if (b->alive && hands[i].held >= 0) {                    /* w zamachu nad barkiem, a tak przy pasku */
            glPushMatrix();
            if (hands[i].wind > 0) glTranslatef(0.36f, 1.88f, 0.18f);
            else { glTranslatef(-0.33f, 0.86f, 0.03f); glScalef(0.8f, 0.8f, 0.8f); }
            glScalef(1.25f, 1.25f, 1.25f);
            itemModel(itemDef(hands[i].held));
            glPopMatrix();
        }
        if (b->side == SIDE_LIGHT && b->kit && defuser != i) drawBackKit(curMap, b->ch);     /* przy rozbrajaniu zdjety */
        glPushMatrix();
        if (b->alive && stunned(i)) {                            /* przewroconemu bron lezy obok */
            glPopMatrix();
            glPopMatrix();
            glPushMatrix();
            glTranslatef(b->pos.x + cosf(b->yaw) * 0.55f, b->pos.y + 0.05f, b->pos.z + sinf(b->yaw) * 0.55f);
            glRotatef(-b->yaw * 180 / PI + 40, 0, 1, 0);
            glRotatef(90, 0, 0, 1);
            drawGun(w, 0, 0);
            glPopMatrix();
            continue;
        }
        glTranslatef(0.15f, pistol ? 1.20f : 1.25f, pistol ? -0.55f : -0.33f);
        glScalef(1.05f, 1.05f, 1.05f);
        if (b->alive && !(hands[i].wind > 0) && melee[i].act != ML_ITEM) drawGun(w, 0, 0);     /* w zamachu bron schowana, poleglemu wypadla */
        glPopMatrix();
        if (b->flash > 0 && b->alive) cube(0.15f, 1.25f, pistol ? -0.80f : -0.97f, 0.16f, 0.16f, 0.12f, 1.0f, 0.85f, 0.3f);
        glPopMatrix();
    }
}

static void drawEffects(void)
{
    int i;
#ifdef R2_BUILD
    if (r2Active()) r2Mat(1.0f, 0.0f, 1);                 /* smuga swieci sama: bez oswietlenia (linia nie ma normalnej) */
#endif
    glBegin(GL_LINES);
    for (i = 0; i < 64; i++) {
        if (tracers[i].life <= 0) continue;
        glColor3f(1.0f, 0.9f, 0.45f);
        glVertex3f(tracers[i].a.x, tracers[i].a.y, tracers[i].a.z);
        glVertex3f(tracers[i].b.x, tracers[i].b.y, tracers[i].b.z);
    }
    glEnd();
#ifdef R2_BUILD
    if (r2Active()) r2Mat(1.0f, 0.0f, 0);
#endif
    for (i = 0; i < 256; i++)
        if (parts[i].life > 0 && cullSphere(parts[i].p, 0.3f)) cube(parts[i].p.x, parts[i].p.y, parts[i].p.z, 0.05f, 0.05f, 0.05f, parts[i].r, parts[i].g, parts[i].bl);
}

/* reka: rekaw w kolorze stroju wybranej postaci i dlon */
static void drawArm(V3 elbow, V3 hand)
{
    const CharDef *c = &CHARS[playerChar];
    RGB8 skin = c->extra == 2 ? rgb(244, 242, 238) : c->torso == T_SPACE ? rgb(150, 155, 165) : c->skin;
    V3 wrist = add(hand, mul(norm(sub(elbow, hand)), 0.055f));
    if (c->torso == T_KEBAB || c->torso == T_TEE || c->torso == T_PAULDRON || c->torso == T_SNIPER || c->torso == T_TESTER)   /* krotki rekaw */
        tube(elbow, wrist, 0.052f, 0.032f, skin, 10);
    else {
        tube(elbow, wrist, 0.060f, 0.034f, c->top, 10);
        tube(add(wrist, mul(norm(sub(elbow, hand)), 0.025f)), wrist, 0.040f, 0.038f, c->accent, 10);
    }
    ellipsoid(hand.x, hand.y, hand.z, 0.034f, 0.040f, 0.046f, skin);
    ellipsoid(hand.x - 0.022f, hand.y + 0.022f, hand.z - 0.012f, 0.012f, 0.014f, 0.030f, tint(skin, 0.94f));
}

static void muzzleFlash(float y, float z)
{
    cube(0, y, z, 0.06f, 0.06f, 0.05f, 1.0f, 0.88f, 0.4f);
    cube(0, y, z, 0.13f, 0.022f, 0.02f, 1.0f, 0.65f, 0.2f);
    cube(0, y, z, 0.022f, 0.13f, 0.02f, 1.0f, 0.65f, 0.2f);
}

/* przedmiot zawodu w dloni: rozmiar taki, zeby dlugie rzeczy nie zaslanialy celownika */
static void handItem(int id)
{
    const ItemDef *d = handDef(id);
    glScalef(0.72f, 0.72f, 0.72f);
    glTranslatef(0, -handGrip(d->shape), 0);
    itemModel(d);
}

static void drawKnifeView(void)
{
    float u = knife.dur > 0 ? clampf(knife.t / knife.dur, 0, 1) : 0;
    float mx = 0, my = 0, mz = 0, rz = 0, rx = 0, ry = 0;
    V3 hand = v3(0.0f, -0.100f, 0.0f);
    int sharp = handDef(PLAYER)->sharp >= 2;
    if (knife.anim == KN_SLASH) {                          /* zamach w poprzek */
        float s = sinf(u * PI);
        mx = -s * 0.17f; my = s * 0.035f; mz = -s * 0.07f; rz = s * 80; rx = -s * 45;
    } else if (knife.anim == KN_STAB) {                    /* mocno: ostre pchniecie, tepe z gory */
        float s = u < 0.3f ? -u / 0.3f * 0.5f : (u < 0.5f ? -0.5f + (u - 0.3f) / 0.2f * 1.5f : (1 - u) * 2);
        if (sharp) { mx = -s * 0.09f; my = s * 0.015f; mz = -s * 0.15f; rx = -clampf(s, 0, 1) * 65; }
        else { my = -s * 0.07f; mz = -clampf(s, 0, 1) * 0.12f; mx = -clampf(s, 0, 1) * 0.07f; rx = -s * 85; }
    } else if (knife.anim == KN_DRAW) {                    /* wyjmowanie z obrotem */
        float k = 1 - u;
        my = -k * k * 0.22f; rz = -k * k * 90; ry = k * k * 160;
    } else if (knife.anim == KN_INSPECT) {                 /* obejrzenie z kazdej strony */
        float s = sinf(u * PI), turn = clampf((u - 0.12f) / 0.76f, 0, 1);
        mx = -s * 0.11f; my = s * 0.055f; mz = -s * 0.02f; ry = turn * turn * (3 - 2 * turn) * 360; rz = s * 25;
    }
    glTranslatef(0.16f + mx, -0.095f + my, -0.42f + mz);
    glRotatef(14, 0, 0, 1);
    glRotatef(-14, 1, 0, 0);
    glRotatef(-20, 0, 1, 0);
    /* lokiec zostaje przy brzegu ekranu, obraca sie tylko dlon z przedmiotem */
    drawArm(v3(0.13f - mx * 0.6f, -0.29f - my, 0.14f - mz * 0.6f), hand);
    glTranslatef(hand.x, hand.y, hand.z);
    glRotatef(rz + knife.sway * 0.15f, 0, 0, 1);
    glRotatef(rx - 18, 1, 0, 0);
    glRotatef(ry + 25, 0, 1, 0);
    handItem(PLAYER);
}

/* przedmiot w dloni: przy podnoszeniu reka siega w dol i unosi go przed oczy */
static void drawItemView(void)
{
    const ItemDef *d = itemDef(hands[PLAYER].held);
    float u = pickT > 0 ? 1 - pickT / PICK_ANIM : 1, k;
    V3 rest = v3(0.17f, -0.13f, -0.46f), low = v3(0.03f, -0.34f, -0.58f), hand;
    if (u < 0.45f) { k = u / 0.45f; hand = add(mul(add(rest, v3(0.05f, -0.12f, 0.10f)), 1 - k), mul(low, k)); }
    else { k = (u - 0.45f) / 0.55f; hand = add(mul(low, 1 - k), mul(rest, k)); }
    if (itemArm) hand = v3(0.24f, -0.03f, -0.36f);                    /* zamach */
    drawArm(v3(0.26f, -0.36f, -0.04f), hand);
    if (u >= 0.40f) {
        glPushMatrix();
        glTranslatef(hand.x - 0.012f, hand.y + 0.055f, hand.z - 0.015f);
        glRotatef(itemArm ? 35.0f : -12.0f, 1, 0, 0);
        glRotatef(28, 0, 1, 0);
        glRotatef(10, 0, 0, 1);
        glScalef(0.55f, 0.55f, 0.55f);
        itemModel(d);
        glPopMatrix();
    }
}

/* rece przy popchnieciu i barku, noga przy kopniaku */
static void drawMeleeView(void)
{
    const Melee *m = &melee[PLAYER];
    if (m->act == ML_KICK) {
        const CharDef *c = &CHARS[playerChar];
        float k = sinf(clampf(m->t / KICK_T, 0, 1) * PI);
        V3 hip = v3(0.22f, -0.80f, -0.20f), knee = v3(0.13f, -0.62f + 0.30f * k, -0.52f - 0.14f * k);
        V3 foot = v3(0.07f, -0.86f + 0.52f * k, -0.55f - 0.42f * k);
        tube(hip, knee, 0.11f, 0.085f, c->legs, 10);
        tube(knee, foot, 0.085f, 0.065f, c->legs, 10);
        ellipsoid(foot.x, foot.y, foot.z - 0.05f, 0.075f, 0.065f, 0.13f, rgb(28, 24, 22));
    } else if (m->act == ML_SHOVE) {
        float k = sinf(clampf(m->t / SHOVE_T, 0, 1) * PI);
        drawArm(v3(0.30f, -0.34f, -0.05f), v3(0.14f, -0.22f + 0.08f * k, -0.30f - 0.34f * k));
        drawArm(v3(-0.30f, -0.34f, -0.05f), v3(-0.14f, -0.22f + 0.08f * k, -0.30f - 0.34f * k));
    } else {                                     /* bark: przedramie w poprzek, coraz blizej */
        float k = clampf(m->t / LUNGE_T * 2.0f, 0, 1);
        drawArm(v3(0.36f, -0.22f, -0.12f), v3(-0.06f, -0.20f + 0.07f * k, -0.34f - 0.10f * k));
        drawArm(v3(-0.30f, -0.36f, -0.10f), v3(-0.18f, -0.24f, -0.34f));
    }
}

/* Kierunek lufy w widoku z pierwszej osoby: os lufy przecina os patrzenia w odleglosci AIM_DIST, wiec linia lufy na ekranie przechodzi
   przez celownik (krzyzyk). x, y, z: polozenie lufy wzgledem oka (z < 0 przed kamera). */
#define AIM_DIST 3.2f
static float viewAimYaw(float x, float z) { return atan2f(x, AIM_DIST + z) * 180.0f / PI; }
static float viewAimPitch(float x, float y, float z) { return atan2f(-y, AIM_DIST + z) * 180.0f / PI; }
static void drawWeapon(void)
{
    const WeaponDef *w = &WEAP[weapon];
    float bx = sinf(bobT * 0.8f) * 0.008f, by = fabsf(cosf(bobT * 0.8f)) * 0.008f;
    float dip = 0, kick = recoil * 0.14f, magDrop = 0, p = 0, deploy = clampf(deployT / 0.3f, 0, 1);
    int fired = flashT > 0, shotgun = w->kind == K_SHOTGUN;
    if (zoom || pdead || stunned(PLAYER)) return;
    if (reloadT > 0) {
        p = 1 - reloadT / w->reload;
        if (shotgun) dip = 0.5f;
        else {
            dip = sinf(p * PI);
            if (p > 0.2f && p < 0.8f) magDrop = clampf(p < 0.5f ? (p - 0.2f) * 3 : (0.8f - p) * 3, 0, 1);
        }
    }
    if (!weaponKeepDepth) glClear(GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(bx + 0.025f * ladK * sinf(ladPh), -by - deploy * 0.25f - dip * 0.07f - 0.11f * ladK, kick * 0.6f);
    if (ladK > 0.01f) glRotatef(-9.0f * ladK, 1, 0, 0);           /* na drabinie bron opuszczona */

    if (melee[PLAYER].act) {
        drawMeleeView();
    } else if (tossT > 0) {                          /* wymach reki po rzucie */
        float u = 1 - tossT / TOSS_ANIM, sw = sinf(clampf(u * 1.4f, 0, 1) * PI / 2);
        drawArm(v3(0.24f, -0.30f, -0.02f), v3(0.18f - sw * 0.16f, -0.02f - u * u * 0.22f, -0.38f - sw * 0.24f));
    } else if (itemOut && hands[PLAYER].held >= 0) {
        drawItemView();
    } else if (defuser == PLAYER) {                  /* rozbrajanie: rece (i zestaw) */
        float shake = sinf(defuseT * 17) * 0.006f;
        if (pkit) {
            glPushMatrix();
            glTranslatef(0.08f + shake, -0.12f, -0.42f);
            glRotatef(35, 0, 1, 0);
            glRotatef(14, 1, 0, 0);
            drawKitProp(curMap);
            glPopMatrix();
        }
        drawArm(v3(0.24f, -0.32f, -0.05f), v3(0.10f + shake, -0.14f, -0.36f));
        drawArm(v3(-0.24f, -0.32f, -0.05f), v3(-0.07f - shake, -0.17f, -0.40f));
    } else if (weapon == W_KNIFE) drawKnifeView();
    else if (weapon == W_BOMB) {
        float set = clampf(plantT / 0.5f, 0, 1);
        glPushMatrix();
        glTranslatef(0.11f - set * 0.11f, -0.22f - set * 0.03f, -0.66f + set * 0.05f);
        glRotatef(18 - set * 18, 0, 1, 0);
        glRotatef(16 + set * 14, 1, 0, 0);
        glScalef(0.60f, 0.60f, 0.60f);
        drawBombProp(curMap, plantT > 0 ? codeShown : 0, plantT > 0);
        glPopMatrix();
        drawArm(v3(0.30f, -0.36f, -0.20f), v3(0.18f - set * 0.07f, -0.24f, -0.55f));
        drawArm(v3(-0.28f, -0.36f, -0.20f), v3(-0.04f - set * 0.07f, -0.24f, -0.58f));
    } else if (isNade(weapon)) {
        float s = throwT > 0 ? sinf((1 - throwT / 0.35f) * PI) : 0;
        V3 hand = v3(0.016f, -0.040f, 0.022f);
        float mx = -s * 0.05f, my = s * 0.07f, mz = -s * 0.12f;
        if (nadeArm) { mx = 0.05f; my = 0.06f; mz = 0.05f; }                 /* zamach */
        if (lookT > 0) {                             /* ogladanie: podrzut z obrotem i zlapanie */
            float u = 1 - lookT / lookDur;
            mx = -sinf(u * PI) * 0.05f;
            my = sinf(u * PI) * 0.03f - sinf(clampf(u / 0.2f, 0, 1) * PI) * 0.035f;
        }
        glTranslatef(0.15f + mx, -0.13f + my, -0.42f + mz);
        glRotatef(14, 0, 0, 1);
        glRotatef(12, 1, 0, 0);
        /* lokiec zostaje przy brzegu ekranu, do przodu idzie tylko dlon */
        drawArm(v3(0.10f - mx * 0.8f, -0.20f - my, 0.20f - mz * 0.8f), hand);
        if (throwT <= 0 && nade[weapon - W_HE]) {
            if (lookT > 0) {
                float t = clampf((1 - lookT / lookDur - 0.2f) / 0.6f, 0, 1);
                glTranslatef(0, sinf(t * PI) * 0.15f, 0);
                glRotatef(t * 720, 1, 0, 0.35f);
            }
            glScalef(1.15f, 1.15f, 1.15f); grenadeModel(weapon);
        }
    } else if (w->kind == K_PISTOL) {
        float slide = fired ? 0.032f : (mag[weapon] == 0 && reloadT <= 0 ? 0.032f : (p > 0.86f && p < 0.94f ? 0.032f : 0));
        float u = lookT > 0 ? 1 - lookT / lookDur : 0;
        LookKey look = lookPose(weapon, u);
        int side, pair = weapon == W_ELITE, spin = weapon == W_DEAGLE || pair;
        for (side = 1; side >= (pair ? -1 : 1); side -= 2) {
            int mine = !pair || (mag[weapon] % 2 == (side > 0 ? 1 : 0));    /* Berettas strzelaja na zmiane */
            LookKey k = look;
            V3 pivot = v3(0, -0.025f, 0.0f), hand = v3(side * 0.008f, -0.070f, 0.052f), left = v3(-0.022f, -0.085f, 0.030f);
            GunPose g;
            k.x *= side; k.ry *= side; k.rz *= side;
            glPushMatrix();
            glTranslatef(side * (pair ? 0.17f : 0.14f), -0.15f, -0.44f);
            glRotatef(side * viewAimYaw(pair ? 0.17f : 0.14f, -0.44f) + dip * 18, 0, 1, 0);      /* lufa celuje w srodek ekranu (celownik) */
            glRotatef(viewAimPitch(pair ? 0.17f : 0.14f, -0.15f + 0.028f, -0.44f) + (mine ? recoil * 38 : 0) + dip * 18, 1, 0, 0);
            glRotatef(side * dip * 30, 0, 0, 1);
            glScalef(1.15f, 1.15f, 1.15f);
            glPushMatrix();
            if (u > 0) lookApply(&k, pivot);
            g = drawGun(weapon, magDrop > k.mag ? magDrop : k.mag, mine && slide > k.act ? slide : k.act);
            if (fired && mine) muzzleFlash(g.muzzleY, g.muzzleZ - 0.03f);
            glPopMatrix();
            if (u > 0) {
                if (spin) {                          /* mlynek: dlon zostaje przy spuscie, kreci sie bron */
                    float t = clampf((u < 0.5f ? u : 1 - u) / 0.10f, 0, 1);
                    hand = add(mul(hand, 1 - t), mul(add(pivot, v3(k.x, k.y - 0.030f, k.z + 0.030f)), t));
                } else hand = lookPoint(&k, pivot, hand);
                if (k.mag > 0.02f) left = lookPoint(&k, pivot, v3(-0.01f, -0.12f - k.mag * 0.12f, 0.06f));
                else if (k.act > 0.004f) left = lookPoint(&k, pivot, v3(-0.044f, 0.052f, 0.070f + k.act));
                else left = lookPoint(&k, pivot, left);
                left = add(mul(left, 1 - k.away), mul(v3(-0.20f, -0.27f, 0.10f), k.away));
            }
            drawArm(v3(side * 0.12f, -0.19f, 0.25f), hand);
            if (!pair) {
                if (reloadT > 0 && p > 0.15f && p < 0.85f) drawArm(v3(-0.18f, -0.24f, 0.16f), v3(-0.01f, -0.17f - magDrop * 0.12f, 0.06f));
                else drawArm(v3(-0.16f, -0.21f, 0.20f), left);
            }
            glPopMatrix();
        }
    } else {
        float action = 0, delay = 60.0f / w->rpm;
        GunPose g;
        if (weapon == W_M3 || weapon == W_SCOUT || weapon == W_AWP) {       /* pompka i zamek reczny */
            float t = 1 - shootCool / delay;
            if (shootCool > 0 && reloadT <= 0 && flashT <= 0 && t > 0.2f && t < 0.8f) action = 0.035f * sinf((t - 0.2f) / 0.6f * PI);
        } else action = fired ? 0.030f : (p > 0.86f && p < 0.95f ? 0.040f : 0);
        glTranslatef(0.17f, -0.145f, -0.47f);
        glRotatef(viewAimYaw(0.17f, -0.47f) + dip * 10, 0, 1, 0);       /* lufa celuje w srodek ekranu (celownik) */
        glRotatef(viewAimPitch(0.17f, -0.145f + 0.010f, -0.47f) + recoil * 16, 1, 0, 0);
        glRotatef(dip * 28, 0, 0, 1);
        {
            float u = lookT > 0 ? 1 - lookT / lookDur : 0;
            LookKey k = lookPose(weapon, u);
            V3 pivot = v3(0, -0.02f, -0.07f), hand = v3(0.004f, -0.085f, 0.075f), left;
            glPushMatrix();
            if (u > 0) lookApply(&k, pivot);
            g = drawGun(weapon, magDrop > k.mag ? magDrop : k.mag, action > k.act ? action : k.act);
            glPopMatrix();
            left = v3(-0.012f, g.foreY, g.foreZ);
            if (u > 0) {
                if (weapon == W_MAC10) {             /* mlynek na palcu */
                    float t = clampf((u < 0.5f ? u : 1 - u) / 0.10f, 0, 1);
                    hand = add(mul(hand, 1 - t), mul(add(pivot, v3(k.x, k.y - 0.060f, k.z + 0.070f)), t));
                } else hand = lookPoint(&k, pivot, hand);
                if (k.mag > 0.02f) left = lookPoint(&k, pivot, v3(-0.01f, -0.11f - k.mag * 0.18f, -0.095f));
                else if (k.act > 0.004f && weapon != W_M3) left = lookPoint(&k, pivot, v3(0.020f, 0.045f, -0.040f + k.act));
                else left = lookPoint(&k, pivot, left);
                left = add(mul(left, 1 - k.away), mul(v3(-0.24f, -0.30f, 0.08f), k.away));
            }
            drawArm(v3(0.11f, -0.20f, 0.30f), hand);
            if (reloadT > 0 && shotgun) drawArm(v3(-0.20f, -0.25f, 0.18f), v3(-0.012f, -0.070f, -0.090f + sinf(p * PI) * 0.050f));
            else if (reloadT > 0 && p > 0.15f && p < 0.85f) drawArm(v3(-0.20f, -0.25f, 0.18f), v3(-0.01f, -0.11f - magDrop * 0.18f, -0.095f));
            else drawArm(v3(-0.22f, -0.20f, 0.12f), left);
        }
        if (fired && weapon != W_TMP) muzzleFlash(g.muzzleY, g.muzzleZ - 0.025f);
    }
}

/* ---------------------------------------------------------------- granaty i dym w swiecie */
static GLuint texPuff;
static void initPuffTexture(void)
{
    static unsigned char a[64 * 64 * 4];             /* RGBA z biala barwa: tekstura tylko-alfa daje w shaderze czern (dym i wybuchy wychodzily czarne w grafice 2.0) */
    int x, y;
    for (y = 0; y < 64; y++)
        for (x = 0; x < 64; x++) {
            float dx = (x - 31.5f) / 31.5f, dy = (y - 31.5f) / 31.5f, d = sqrtf(dx * dx + dy * dy);
            unsigned char *q = &a[(y * 64 + x) * 4];
            q[0] = q[1] = q[2] = 255;
            q[3] = (unsigned char)(clampf((1 - d) * 1.8f, 0, 1) * (215 + hashf(x / 5, y / 5) * 40));
        }
    glGenTextures(1, &texPuff);
    glBindTexture(GL_TEXTURE_2D, texPuff);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, a);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

/* plaski klab zwrocony w strone kamery */
static void puff(V3 c, float s, float camYaw, float r, float g, float b, float a)
{
    V3 rt = v3(cosf(camYaw) * s, 0, sinf(camYaw) * s);
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(c.x - rt.x, c.y - s, c.z - rt.z);
    glTexCoord2f(1, 0); glVertex3f(c.x + rt.x, c.y - s, c.z + rt.z);
    glTexCoord2f(1, 1); glVertex3f(c.x + rt.x, c.y + s, c.z + rt.z);
    glTexCoord2f(0, 1); glVertex3f(c.x - rt.x, c.y + s, c.z - rt.z);
    glEnd();
}

static void drawNades(float camYaw)
{
    int i, k;
    for (i = 0; i < MAX_NADES; i++) {
        if (!flying[i].live) continue;
        glPushMatrix();
        glTranslatef(flying[i].p.x, flying[i].p.y, flying[i].p.z);
        glRotatef(flying[i].spin, 1, 0, 0.4f);
        glScalef(1.8f, 1.8f, 1.8f);
        grenadeModel(W_HE + flying[i].type);
        glPopMatrix();
    }
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texPuff);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    float smokeBase = 0.50f;                          /* klasyczna grafika rysuje kolor wprost */
#ifdef R2_BUILD
    if (r2Ok && r2On) smokeBase = 0.27f;              /* grafika 2.0: kolor idzie przez linearyzacje i tonemapping, wiec jasniej niz sie wydaje */
#endif
    for (i = 0; i < MAX_CLOUDS; i++) {
        float r, a;
        if (clouds[i].t <= 0) continue;
        r = cloudRadius(&clouds[i]);
        a = clampf(clouds[i].t / 1.2f, 0, 1) * 0.95f;                  /* gesty: przez dym nie widac */
        for (k = 0; k < 90; k++) {
            float an = hashf(k, 301) * 2 * PI + clouds[i].t * 0.15f * (k & 1 ? 1 : -1), rr = sqrtf(hashf(k, 302)) * r * 0.78f;
            float shade = smokeBase + hashf(k, 304) * 0.14f;          /* szary dym jak w CS (nie czarny i nie biały) */
            puff(add(clouds[i].p, v3(sinf(an) * rr, 0.3f + hashf(k, 303) * r * 0.95f, cosf(an) * rr)), r * 0.55f, camYaw,
                 shade, shade, shade + 0.02f, a);
        }
    }
    if (boomT > 0) {
        float u = 1 - boomT / 0.25f;
        puff(boomPos, 0.5f + u * 2.2f, camYaw, 1.0f, 0.55f, 0.1f, 1 - u * 0.7f);
        puff(boomPos, 0.3f + u * 1.2f, camYaw, 1.0f, 0.92f, 0.5f, 1 - u * 0.7f);
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

/* pulsujacy krag pod rzecza, ktora mozna wziac */
static void drawRing(V3 p, float r, float a, float cr, float cg, float cb)
{
    float y = p.y + 0.025f, in = r * 0.72f;
    int k;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);
    glColor4f(cr, cg, cb, a);
    glBegin(GL_TRIANGLES);
    for (k = 0; k < 20; k++) {
        float a0 = k * PI / 10, a1 = (k + 1) * PI / 10;
        glVertex3f(p.x + cosf(a0) * in, y, p.z + sinf(a0) * in);
        glVertex3f(p.x + cosf(a0) * r, y, p.z + sinf(a0) * r);
        glVertex3f(p.x + cosf(a1) * r, y, p.z + sinf(a1) * r);
        glVertex3f(p.x + cosf(a0) * in, y, p.z + sinf(a0) * in);
        glVertex3f(p.x + cosf(a1) * r, y, p.z + sinf(a1) * r);
        glVertex3f(p.x + cosf(a1) * in, y, p.z + sinf(a1) * in);
    }
    glEnd();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

/* bron i granaty na ziemi: lezace na boku, z niebieskawym kregiem w poblizu */
static void drawDrops(void)
{
    int i, aim = -1, item = -1;
    float t = (float)(GetTickCount() % 100000) / 1000.0f;
    reachFor(&aim, &item);
    for (i = 0; i < MAX_DROPS; i++) {
        const Drop *d = &drops[i];
        V3 p;
        float dist;
        int nade_;
        if (!d->on) continue;
        p = dropPos(d);
        if (d->w == DROP_KIT) {
            glDisable(GL_TEXTURE_2D);
            glPushMatrix();
            glTranslatef(p.x, p.y + 0.18f, p.z);
            glRotatef(d->yaw + (d->t < DROP_FLY ? d->t * 900.0f : 0.0f), 0, 1, 0);
            glScalef(2.0f, 2.0f, 2.0f);
            drawKitProp(curMap);
            glPopMatrix();
        } else {
        nade_ = isNade(d->w);
        glPushMatrix();
        glTranslatef(p.x, p.y + (nade_ ? 0.09f : 0.07f), p.z);
        glRotatef(d->yaw + (d->t < DROP_FLY ? d->t * 900.0f : 0.0f), 0, 1, 0);
        if (!nade_) glRotatef(90, 0, 0, 1);
        glScalef(1.25f, 1.25f, 1.25f);
        drawGun(d->w, 0, 0);
        if (d->w == W_ELITE) { glTranslatef(0.16f, 0.03f, 0); drawGun(d->w, 0, 0); }
        glPopMatrix();
        }
        dist = flatDist(d->p, ppos);
        if (!pdead && d->t >= DROP_FLY && dist < 11.0f && (d->w != DROP_KIT || wantsDrop(PLAYER, DROP_KIT)))
            drawRing(d->p, i == aim ? 0.46f : 0.34f,
                     (i == aim ? 0.80f : 0.28f * clampf((11.0f - dist) / 4.0f, 0, 1)) * (0.75f + 0.25f * sinf(t * 4 + i)), 0.35f, 0.75f, 1.0f);
    }
    glDisable(GL_TEXTURE_2D);
}

/* lezace i lecace przedmioty; blisko gracza pod nimi pulsuje krag, mocniej pod tym, ktory mozna wziac */
static void drawItems(void)
{
    int i, aim = itemNear();
    float t = (float)(GetTickCount() % 100000) / 1000.0f;
    for (i = 0; i < MAX_ITEMS; i++) {
        const ItemDef *d;
        float tilt, height, dist;
        if (!ground[i].on || !cullSphere(ground[i].p, 2.5f)) continue;
        d = itemDef(ground[i].kind);
        itemRest(d, &tilt, &height);
        glPushMatrix();
        glTranslatef(ground[i].p.x, ground[i].p.y + height * 1.35f, ground[i].p.z);
        glRotatef(ground[i].yaw, 0, 1, 0);
        glRotatef(tilt, 1, 0, 0);
        glScalef(1.35f, 1.35f, 1.35f);
        itemModel(d);
        glPopMatrix();
        dist = flatDist(ground[i].p, ppos);
        if (!pdead && dist < 11.0f)
            drawRing(ground[i].p, i == aim ? 0.46f : 0.36f,
                     (i == aim ? 0.80f : 0.30f * clampf((11.0f - dist) / 4.0f, 0, 1)) * (0.75f + 0.25f * sinf(t * 4 + i)), 1.0f, 0.85f, 0.30f);
    }
    for (i = 0; i < MAX_ITEMS; i++) {
        if (!thrown[i].live || !cullSphere(thrown[i].p, 2.5f)) continue;
        glPushMatrix();
        glTranslatef(thrown[i].p.x, thrown[i].p.y, thrown[i].p.z);
        glRotatef(thrown[i].spin, 1, 0, 0.4f);
        glScalef(1.35f, 1.35f, 1.35f);
        itemModel(itemDef(thrown[i].kind));
        glPopMatrix();
    }
    /* gwiazdki nad glowa przewroconego */
    for (i = 0; i < nbots; i++) {
        V3 head;
        float k;
        int j;
        if (!bots[i].alive || !stunned(i)) continue;
        k = lieness(i);
        head = add(bots[i].pos, mul(fallDir(stun[i].kind, stun[i].yaw), 1.60f * k));
        head.y += 2.05f - 1.45f * k;
        for (j = 0; j < 3; j++) {
            float a = t * 5 + j * 2.094f, x = head.x + cosf(a) * 0.30f, z = head.z + sinf(a) * 0.30f;
            cube(x, head.y, z, 0.09f, 0.03f, 0.03f, 1.0f, 0.9f, 0.25f);
            cube(x, head.y, z, 0.03f, 0.09f, 0.03f, 1.0f, 0.9f, 0.25f);
            cube(x, head.y, z, 0.03f, 0.03f, 0.09f, 1.0f, 0.9f, 0.25f);
        }
    }
}

static void rect(float x, float y, float w, float h, float r, float g, float b, float a)
{
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x, y + h); glVertex2f(x + w, y + h); glVertex2f(x + w, y);
    glEnd();
}

/* ---------------------------------------------------------------- czcionka */
#ifdef STREFA_ANDROID
#include "android/tekst.h"
#else
#include "winfont.h"
#endif

/* bomba na ziemi, zestaw przy rozbrajajacym i wybuch */

/* dioda blyska przy kazdym piknieciu: coraz czesciej, im blizej wybuchu */
static int bombLit(void)
{
    float since = beepGap - beepT;
    return bombState == BOMB_PLANTED && since >= 0 && since < (beepGap < 0.25f ? beepGap * 0.5f : 0.12f);
}

/* dioda na antence nad bomba; w chwili blysku czerwona poswiata na powietrzu i na podlodze */
static void drawBombDiode(float camYaw)
{
    int dropped = bombState == BOMB_DROPPED;
    float x = bombPos.x, z = bombPos.z, top = dropped ? 0.46f : 0.72f, y0 = bombPos.y;
    int on = dropped ? 1 : bombLit();
    cube(x, y0 + top / 2 + 0.05f, z, 0.018f, top - 0.10f, 0.018f, 0.12f, 0.12f, 0.13f);
    cube(x, y0 + top - 0.02f, z, 0.09f, 0.025f, 0.09f, 0.15f, 0.15f, 0.17f);
    if (bombState == BOMB_DEFUSED) cube(x, y0 + top + 0.025f, z, 0.065f, 0.065f, 0.065f, 0.20f, 0.90f, 0.35f);
    else if (dropped) cube(x, y0 + top + 0.025f, z, 0.07f, 0.07f, 0.07f, 1.0f, 0.80f, 0.40f);
    else if (on) cube(x, y0 + top + 0.025f, z, 0.085f, 0.085f, 0.085f, 1.0f, 0.25f, 0.18f);
    else cube(x, y0 + top + 0.025f, z, 0.065f, 0.065f, 0.065f, 0.35f, 0.04f, 0.04f);
    if (!on) return;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texPuff);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);                 /* swiatlo sie dodaje */
    glDepthMask(GL_FALSE);
    if (dropped) {
        puff(v3(x, y0 + top + 0.025f, z), 0.40f, camYaw, 1.0f, 0.55f, 0.15f, 0.75f);
        puff(v3(x, y0 + top + 0.025f, z), 0.12f, camYaw, 1.0f, 0.85f, 0.55f, 1.0f);
    } else {
        puff(v3(x, y0 + top + 0.025f, z), 0.45f, camYaw, 1.0f, 0.10f, 0.05f, 0.85f);
        puff(v3(x, y0 + top + 0.025f, z), 0.14f, camYaw, 1.0f, 0.55f, 0.40f, 1.0f);
        glColor4f(1.0f, 0.06f, 0.03f, 0.55f);
        glBegin(GL_QUADS);                             /* poblask na podlodze widac z okolicy */
        glTexCoord2f(0, 0); glVertex3f(x - 2.2f, y0 + 0.03f, z - 2.2f);
        glTexCoord2f(1, 0); glVertex3f(x + 2.2f, y0 + 0.03f, z - 2.2f);
        glTexCoord2f(1, 1); glVertex3f(x + 2.2f, y0 + 0.03f, z + 2.2f);
        glTexCoord2f(0, 1); glVertex3f(x - 2.2f, y0 + 0.03f, z + 2.2f);
        glEnd();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

#ifdef R2_BUILD
/* swiatlo punktowe bomby (silnik 2.0): lezaca swieci bursztynowo, podlozona czerwono i blyska z kazdym piknieciem; zasieg ograniczony,
 * a plan widocznosci (co widzi zarowke po prostej, bez murow i skrzyn) liczony promieniami po 16 wierszy na klatke */
static unsigned char bvBuf[R2_BVIS * R2_BVIS * 4];
static float bvX, bvY, bvZ, bvOx, bvOz;
static int bvRow, bvOn;
static void bombLightUpdate(void)
{
    int on = bombState == BOMB_DROPPED || bombState == BOMB_PLANTED, planted = bombState == BOMB_PLANTED, k, i, j;
    float radius, top = planted ? 0.72f : 0.46f;
    if (!on) { if (bvOn) r2SetBombLight(0, 0, 0, 0, 0, 0, 0, 0, 0, NULL); bvOn = 0; return; }
    radius = planted ? 12.0f : 9.0f;
    if (!bvOn || fabsf(bvX - bombPos.x) + fabsf(bvZ - bombPos.z) + fabsf(bvY - bombPos.y) > 0.05f) {
        memset(bvBuf, 0, sizeof bvBuf);
        bvX = bombPos.x; bvY = bombPos.y; bvZ = bombPos.z; bvRow = 0;
        bvOx = floorf(bvX - 16.0f); bvOz = floorf(bvZ - 16.0f);
        bvOn = 1;
    }
    for (k = 0; k < 16; k++, bvRow = (bvRow + 1) % R2_BVIS) {
        j = bvRow;
        for (i = 0; i < R2_BVIS; i++) {
            float wx = bvOx + (i + 0.5f) * 0.5f, wz = bvOz + (j + 0.5f) * 0.5f, dx = wx - bvX, dz = wz - bvZ, d = sqrtf(dx * dx + dz * dz);
            unsigned char v = 0;
            if (d < radius + 1.0f) {
                if (d < 0.05f) v = 255;
                else v = rayWorld(v3(bvX, bvY + top + 0.025f, bvZ), v3(dx / d, 0, dz / d), d) >= d - 0.05f ? 255 : 0;
            }
            bvBuf[(j * R2_BVIS + i) * 4 + 0] = v; bvBuf[(j * R2_BVIS + i) * 4 + 3] = 255;
        }
    }
    if (planted) { float f = bombLit() ? 7.0f : 1.0f; r2SetBombLight(bvX, bvY + top + 0.025f, bvZ, radius, 1.0f * f, 0.10f * f, 0.05f * f, bvOx, bvOz, bvBuf); }
    else r2SetBombLight(bvX, bvY + top + 0.025f, bvZ, radius, 3.2f, 1.85f, 0.65f, bvOx, bvOz, bvBuf);
}
#endif

static void drawBombWorld(float camYaw)
{
    int led = bombLit(), i;
    V3 at = bombPos;
    float turn = bombYaw;
    int digits = 0, show = 0;
    if (bombState == BOMB_PLANTED || bombState == BOMB_DEFUSED) { show = 1; digits = defuser >= 0 ? codeShown : 4; }
    else if (bombState == BOMB_DROPPED) show = 1;
    else if (bombState == BOMB_CARRIED && bombCarrier >= 0 && bombCarrier != PLAYER && plantT > 0) {
        show = 1; digits = codeShown; turn = bots[bombCarrier].yaw; at = spotAhead(bots[bombCarrier].pos, turn);
    }
    if (show) {
        glPushMatrix();
        glTranslatef(at.x, at.y, at.z);
        glRotatef(-turn * 180 / PI, 0, 1, 0);
        glScalef(1.25f, 1.25f, 1.25f);
        drawBombProp(curMap, digits, led);
        glPopMatrix();
    }
    if (bombState == BOMB_PLANTED || bombState == BOMB_DEFUSED || bombState == BOMB_DROPPED) drawBombDiode(camYaw);
    if (defuser >= 0 && defuser != PLAYER && bots[defuser].kit) {
        glPushMatrix();
        glTranslatef((bombPos.x * 2 + bots[defuser].pos.x) / 3, bombPos.y + 0.55f, (bombPos.z * 2 + bots[defuser].pos.z) / 3);
        glRotatef(-bots[defuser].yaw * 180 / PI, 0, 1, 0);
        drawKitProp(curMap);
        glPopMatrix();
    }
    if (nukeT > 0) {
        float u = 1 - nukeT / 1.6f;
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texPuff);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        for (i = 0; i < 40; i++) {
            float an = hashf(i, 401) * 2 * PI, r = hashf(i, 402) * (1.5f + u * 10), y = 0.5f + hashf(i, 403) * (1 + u * 7);
            puff(add(bombPos, v3(sinf(an) * r, y, cosf(an) * r)), 1.0f + u * 3.5f, camYaw, 1.0f, 0.35f + 0.6f * hashf(i, 404) * (1 - u), 0.08f, (1 - u) * 0.9f);
        }
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glDisable(GL_TEXTURE_2D);
    }
}

/* znacznik kolegi: 1 - niesie bombe (ciemni), 2 - ma zestaw (jasni), 0 - zwykly */
static int tagKind(int i)
{
    if (bots[i].side == SIDE_DARK) return bombState == BOMB_CARRIED && bombCarrier == i;
    return bots[i].kit ? 2 : 0;
}

static int tagged(int i) { return bots[i].alive && bots[i].side == playerSide && !(pdead && spectate == i) && !hiddenByCam(i); }

/* nad glowa kolegi z druzyny (tylko gdy go widac, mury zaslaniaja): bomba albo zestaw jako przedmiot z mapy, inaczej trojkat */
static void drawMarkers(V3 cam, float camYaw)
{
    int i;
    V3 rt = v3(cosf(camYaw) * 0.12f, 0, sinf(camYaw) * 0.12f);
    float turn = (GetTickCount() % 5000) / 5000.0f * 360.0f;
    glEnable(GL_DEPTH_TEST);                /* znaczniki zaslaniaja mury i przeszkody jak wszystko inne */
    glBegin(GL_TRIANGLES);
    for (i = 0; i < nbots; i++) {
        V3 p;
        if (!tagged(i) || tagKind(i)) continue;
        p = add(bots[i].pos, v3(0, 2.18f - 1.30f * lieness(i), 0));
        glColor3f(0.25f, 0.95f, 0.45f);
        glVertex3f(p.x - rt.x, p.y + 0.18f, p.z - rt.z);
        glVertex3f(p.x + rt.x, p.y + 0.18f, p.z + rt.z);
        glVertex3f(p.x, p.y, p.z);
    }
    glEnd();
    for (i = 0; i < nbots; i++) {
        V3 p;
        float far0;
        if (!tagged(i) || !tagKind(i)) continue;
        p = add(bots[i].pos, v3(0, 2.18f - 1.30f * lieness(i), 0));
        far0 = clampf(len(sub(p, cam)) / 9.0f, 1.0f, 2.2f);          /* z daleka wiekszy, zeby bylo widac, co to */
        glPushMatrix();
        glTranslatef(p.x, p.y, p.z);
        glRotatef(turn, 0, 1, 0);
        if (tagKind(i) == 1) {
            glScalef(0.72f * far0, 0.72f * far0, 0.72f * far0);
            drawBombProp(curMap, 0, 0);
        } else {
            glTranslatef(0, 0.26f * far0, 0);
            glScalef(2.0f * far0, 2.0f * far0, 2.0f * far0);
            drawKitProp(curMap);
        }
        glPopMatrix();
    }
}

#include "hud.h"
#include "siec.h"
#ifdef STREFA_ANDROID
#include "android/dotyk.h"
#endif

/* widok przewroconego gracza: oko schodzi nad podloge, obraz przechyla sie jak przy danym upadku */
static void downCamera(V3 *cam, float *camYaw, float *camPitch, float *roll)
{
    const Stun *s = &stun[PLAYER];
    float k = lieness(PLAYER), u = clampf(s->t / FALL_T, 0, 1), want = *camPitch;
    cam->y = ppos.y + eye + (0.32f - eye) * k;
    switch (s->kind) {
    case FALL_BACK: want = 0.95f; break;
    case FALL_FACE: case FALL_KNEES: want = -1.05f; break;
    case FALL_LEFT: *roll = 78 * k; want = 0.10f; break;
    case FALL_RIGHT: *roll = -78 * k; want = 0.10f; break;
    case FALL_SPIN: want = 0.80f; *camYaw += 2 * PI * u * u * (3 - 2 * u); break;
    case FALL_FLIP: want = 0.90f; if (s->t < FALL_T) *camPitch += 2 * PI * u; break;
    }
    *camPitch += (want - *camPitch) * (s->kind == FALL_FLIP && s->t < FALL_T ? 0.0f : k);
    *roll += sinf(s->t * 3.1f) * 3.0f * k;
    if (rising(PLAYER)) *roll += sinf(s->t * 9.0f) * 5.0f * (1 - k);
}

/* 3D bez HUD: swiat, postacie, przedmioty, efekty; pass 1 = tylko to, co rzuca cien (silnik 2.0) */
static int sceneMenuCam, sceneCeiling;
static float sceneYaw, sceneAspect;
static void scenePassInner(int shadow)
{
    drawWorld(shadow ? 0 : sceneCeiling);
    if (sceneMenuCam) return;
    if (!shadow) drawHoles();
    drawBots();
    drawLadders();
    drawDoors();
#ifdef R2_BUILD
    if (gltfHook) gltfHook();
#endif
    drawDest();
    if (!shadow) drawGlassDeco();                                   /* szyby okien (Rezydencja) */
    drawItems();
    drawDrops();
    drawBombWorld(sceneYaw);
    if (shadow) return;
    drawCarryArms();
    drawEffects();
    drawNades(sceneYaw);
    drawMarkers(sceneCamPos, sceneYaw);
}
static void scenePass(int shadow)
{
    cullFromGL();                                    /* widok kamery albo światła: z niego odrzucane jest to, co poza kadrem */
    cullActive = cullWorld;
    scenePassInner(shadow);
    cullActive = 0;
}
/* kamera w chmurze: szara zaslona na caly kadr (niebo i to, czego klaby z bliska nie zakryja); bron rysuje sie na niej */
static void smokeVeil(void)
{
    int i;
    float a = 0, sh = 0.57f;
    for (i = 0; i < MAX_CLOUDS; i++) {
        float r, d, k;
        if (clouds[i].t <= 0 || (r = cloudRadius(&clouds[i])) < 0.05f) continue;
        d = len(sub(sceneCamPos, add(clouds[i].p, v3(0, 1.3f, 0))));
        k = clampf((r * 1.15f - d) / (r * 0.45f), 0, 1) * clampf(clouds[i].t / 1.2f, 0, 1);
        if (k > a) a = k;
    }
    if (a <= 0.001f) return;
#ifdef R2_BUILD
    if (r2Ok && r2On) sh = 0.34f;
#endif
    glPushMatrix(); glLoadIdentity();
    glDisable(GL_DEPTH_TEST); glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(sh, sh, sh + 0.01f, a * 0.985f);
    glBegin(GL_QUADS);
    glVertex3f(-1, -1, -0.06f); glVertex3f(1, -1, -0.06f); glVertex3f(1, 1, -0.06f); glVertex3f(-1, 1, -0.06f);
    glEnd();
    glDepthMask(GL_TRUE); glDisable(GL_BLEND); glEnable(GL_DEPTH_TEST);
    glPopMatrix();
}
/* bron zawsze w zwyklym kacie widzenia */
static void sceneWeapon(void)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-0.05f * tanf(37.0f * PI / 180) * sceneAspect, 0.05f * tanf(37.0f * PI / 180) * sceneAspect, -0.05f * tanf(37.0f * PI / 180), 0.05f * tanf(37.0f * PI / 180), 0.05, 420);
    glMatrixMode(GL_MODELVIEW);
    smokeVeil();
    if (carryId >= 0) return;                       /* niesie ciało: bron schowana, rece sa pod cialem */
    drawWeapon();
}

#ifdef R2_BUILD
/* tryb grafiki pod F9: numer w cyklu (1 pelna, 2 bez cieni i SSAO, 3 prosta, 4 klasyczna), nazwa i panel na 3 s w kazdym ekranie; w klasycznej stala mala etykieta */
static DWORD gfxUntil;
static int gfxModeNo(void) { return !r2Ok || !r2On ? 4 : r2Q >= 2 ? 1 : r2Q == 1 ? 2 : 3; }
static const wchar_t *gfxModeName(void)
{
    if (!r2Ok) return L"klasyczna (karta nie obsługuje grafiki 2.0)";
    switch (gfxModeNo()) {
    case 1: return L"2.0 pełna: cień słońca, SSAO, bloom";
    case 2: return L"2.0 bez cieni i SSAO";
    case 3: return L"2.0 prosta, 75% rozdzielczości";
    }
    return L"klasyczna (stare głowy i oświetlenie)";
}
static void drawGfxMode(void)
{
    wchar_t t[160];
    float cx = winW / 2.0f;
    setOrtho();
    if (GetTickCount() < gfxUntil) {
        swprintf(t, 160, L"Grafika (F9)  %d/4:  %ls", gfxModeNo(), gfxModeName());
        rect(cx - 330, 96, 660, 40, 0.03f, 0.04f, 0.06f, 0.82f);
        text(0, cx, 116, 1, 1.0f, 0.85f, 0.3f, t);
    } else if (gfxModeNo() == 4)
        text(2, cx, winH - 18.0f, 1, 0.75f, 0.75f, 0.75f, L"grafika klasyczna (F9 zmienia tryb)");
}
#endif

static void render(void)
{
    int i;
    float aspect = (float)winW / (float)(winH > 0 ? winH : 1);
    int menuCam = state == ST_MENU || state == ST_SELECT || state == ST_MAP || state == ST_NET || state == ST_LOBBY;
    float half = menuCam || pdead ? 37.0f : viewHalf();
    float top = 0.05f * tanf(half * PI / 180.0f), right = top * aspect;
    V3 cam = add(ppos, v3(0, eye, 0));
    float camYaw = yaw, camPitch = pitch, camRoll = 0;

    if (menuCam) {         /* krazaca kamera w tle menu */
        float a = (float)(GetTickCount() % 60000) / 60000.0f * 2 * PI;
        float k = MH * CELL / 76.0f > 1 ? MH * CELL / 76.0f : 1;
        cam = v3(MW * CELL / 2 + sinf(a) * 27 * k, 23 * k, MH * CELL / 2 + cosf(a) * 27 * k);
        camYaw = -a;
        camPitch = -0.7f;
    } else if (!pdead) {   /* odrzut podnosi i odchyla widok */
        camYaw += viewKickYaw();
        camPitch += viewKickPitch();
        viewShake(&camYaw, &camPitch, &camRoll);
        ladderView(&camYaw, &camPitch, &camRoll);
        if (stunned(PLAYER)) downCamera(&cam, &camYaw, &camPitch, &camRoll);
    } else if (pdead) {    /* zza plecow kolegi albo z gory nad miejscem smierci / bomba */
        if (specId >= 0 && specId == spectate) {
            cam = specCam;
            camYaw = specYaw;
            camPitch = -0.02f;            /* kolega nisko w kadrze, widac to, co przed nim */
        } else {
            V3 c = bombState == BOMB_PLANTED || bombState == BOMB_EXPLODED || bombState == BOMB_DEFUSED ? bombPos : ppos;
            cam = v3(c.x, 14.0f, c.z + 9.0f);
            camYaw = 0;
            camPitch = -1.0f;
        }
    }
    if (!menuCam && !pdead && bodyDip > 0) { cam.y -= 0.38f * bodyDip; camPitch -= 0.35f * bodyDip; }       /* schyla sie po ciało */
    glViewport(0, 0, winW, winH);
    glClearColor(mapSet[curMap].sky[0] / 255.0f, mapSet[curMap].sky[1] / 255.0f, mapSet[curMap].sky[2] / 255.0f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glFrustum(-right, right, -top, top, 0.05, 220);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(-camRoll, 0, 0, 1);
    glRotatef(-camPitch * 180 / PI, 1, 0, 0);
    glRotatef(camYaw * 180 / PI, 0, 1, 0);
    glTranslatef(-cam.x, -cam.y, -cam.z);
    sceneMenuCam = menuCam; sceneCeiling = !menuCam && !(pdead && cam.y > mapSet[curMap].wallH * MSC + lvlTop); sceneYaw = camYaw; sceneCamPos = cam; sceneAspect = aspect;
#ifdef R2_BUILD
    if (r2Active()) {
        float sk[3];
        sk[0] = mapSet[curMap].sky[0] / 255.0f; sk[1] = mapSet[curMap].sky[1] / 255.0f; sk[2] = mapSet[curMap].sky[2] / 255.0f;
        bombLightUpdate();
        r2SmokeN = 0;
        for (i = 0; i < MAX_CLOUDS && !menuCam; i++) {            /* dym w shaderze: zaslania wszystko, co w chmurze i za nia (rowniez z bliska i od srodka) */
            float r;
            if (clouds[i].t <= 0 || (r = cloudRadius(&clouds[i])) < 0.05f) continue;
            r2Smoke[r2SmokeN][0] = clouds[i].p.x; r2Smoke[r2SmokeN][1] = clouds[i].p.y + 1.3f; r2Smoke[r2SmokeN][2] = clouds[i].p.z;
            r2Smoke[r2SmokeN][3] = r * 1.15f; r2Smoke[r2SmokeN][4] = 1.8f * clampf(clouds[i].t / 1.2f, 0, 1);
            r2SmokeN++;
        }
        r2SmokeCol = powf(0.34f, 2.2f) * 1.6f;
        r2Frame(cam, 0.05f, 220.0f, scenePass, menuCam ? NULL : sceneWeapon, sk);
    } else
#endif
    {
        scenePass(0);
        if (!menuCam) sceneWeapon();
    }
    PROF_B(PF_HUD);
    drawHud();
    drawProfile();
    PROF_E(PF_HUD);
#ifdef R2_BUILD
    drawGfxMode();
#endif
#ifdef STREFA_ANDROID
    drawTouch();
#endif
}

/* ---------------------------------------------------------------- okno i wejscie */
#ifndef STREFA_ANDROID
static void grabMouse(int on)
{
    static int grabbed = 0;
    if (on) {
        RECT r;
        POINT a, b;
        GetClientRect(hwnd, &r);
        a.x = r.left; a.y = r.top; b.x = r.right; b.y = r.bottom;
        ClientToScreen(hwnd, &a);
        ClientToScreen(hwnd, &b);
        r.left = a.x; r.top = a.y; r.right = b.x; r.bottom = b.y;
        ClipCursor(&r);
        SetCursorPos((a.x + b.x) / 2, (a.y + b.y) / 2);
    } else ClipCursor(NULL);
    if (on != grabbed) { ShowCursor(!on); grabbed = on; }
}

static void toggleFullscreen(void)
{
    static WINDOWPLACEMENT wp = { sizeof(WINDOWPLACEMENT) };
    fullscreen = !fullscreen;
    if (fullscreen) {
        MONITORINFO mi = { sizeof(mi) };
        GetWindowPlacement(hwnd, &wp);
        GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &mi);
        SetWindowLongPtrW(hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                     mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_FRAMECHANGED);
    } else {
        SetWindowLongPtrW(hwnd, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        SetWindowPlacement(hwnd, &wp);
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
}

static LRESULT CALLBACK wndProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    switch (m) {
    case WM_CLOSE:
    case WM_DESTROY: running = 0; return 0;
    case WM_SIZE: winW = LOWORD(l); winH = HIWORD(l); return 0;
    case WM_ACTIVATE:
        focused = LOWORD(w) != WA_INACTIVE;
        if (!focused) {
            memset(keys, 0, sizeof(keys));
            mouseDown = mouseDownR = 0;
            nadeArm = 0;
            if (state == ST_PLAY) state = ST_PAUSE;
        }
        return 0;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        if (m == WM_SYSKEYDOWN && w == VK_F4) break;   /* Alt+F4 */
        if (w == VK_MENU) { if (!(l & (1 << 24))) keys[VK_LMENU] = 1; return 0; }    /* lewy Alt = skok (prawy/AltGr nie) */
        if (w < 256) { if (!(l & (1 << 30))) pressed[w] = 1; keys[w] = 1; }
        return 0;
    case WM_KEYUP:
    case WM_SYSKEYUP:
        if (w == VK_MENU) { if (!(l & (1 << 24))) keys[VK_LMENU] = 0; return 0; }
        if (w < 256) keys[w] = 0; return 0;
    case WM_SYSCHAR: return 0;
    case WM_CHAR:
        if (ntyped < 31) typed[ntyped++] = (wchar_t)w;
        return 0;
    case WM_LBUTTONDOWN:
        mouseDown = 1; mousePressed = 1;
        mouseX = (short)LOWORD(l); mouseY = (short)HIWORD(l);
        return 0;
    case WM_RBUTTONDOWN: mouseDownR = 1; mousePressedR = 1; return 0;
    case WM_RBUTTONUP: mouseDownR = 0; return 0;
    case WM_LBUTTONUP: mouseDown = 0; return 0;
    case WM_MOUSEWHEEL: wheel = 1; return 0;
    case WM_INPUT: {
        RAWINPUT ri;
        UINT size = sizeof(ri);
        if (GetRawInputData((HRAWINPUT)l, RID_INPUT, &ri, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
            ri.header.dwType == RIM_TYPEMOUSE && !(ri.data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE)) {
            mouseDX += ri.data.mouse.lLastX;
            mouseDY += ri.data.mouse.lLastY;
        }
        break;
    }
    case WM_SETCURSOR:
        if (state == ST_PLAY && LOWORD(l) == HTCLIENT) { SetCursor(NULL); return TRUE; }
        break;
    }
    return DefWindowProcW(h, m, w, l);
}
#endif

static void handleKeys(void)
{
    if (pressed[VK_F11]) toggleFullscreen();
    if (pressed[VK_F8]) { profToggle(); say(profOn ? L"Profiler włączony (F8): wyniki także w strefa-profil.txt" : L"Profiler wyłączony (F8)"); }
    if (pressed[VK_F7]) { radarMode ^= 1; say(radarMode ? L"Radar: wokół gracza, obracany (F7)" : L"Radar: cała mapa, stały (F7)"); }
#ifdef R2_BUILD
    if (pressed[VK_F9]) {                           /* pelna -> bez cieni -> prosta -> klasyczna */
        if (!r2Ok) { gfxUntil = GetTickCount() + 4000; }
        else {
            if (!r2On) { r2On = 1; r2Q = 2; }
            else if (r2Q == 2) r2Q = 1;
            else if (r2Q == 1) r2Q = 0;
            else r2On = 0;
            gfxUntil = GetTickCount() + 3000;
        }
    }
#endif
#ifdef STREFA_ANDROID
    if (pressed[VK_F5]) { musicOn = !musicOn; say(musicOn ? L"Muzyka włączona" : L"Muzyka wyłączona"); }
#else
    if (pressed[VK_F5]) { musicOn = !musicOn; say(musicOn ? L"Muzyka włączona (F5)" : L"Muzyka wyłączona (F5)"); }
#endif
    if (pressed[VK_F6]) {
        tauntsOn = !tauntsOn;
        if (!tauntsOn) hushTaunts();
#ifdef STREFA_ANDROID
        say(tauntsOn ? L"Okrzyki włączone" : L"Okrzyki wyłączone");
#else
        say(tauntsOn ? L"Okrzyki włączone (F6)" : L"Okrzyki wyłączone (F6)");
#endif
    }
    if (state != ST_PLAY && state != ST_PAUSE && (tauntT > 0 || ownT > 0 || chatN > 0 || thxT > 0 || crying(-1))) { hushTaunts(); chatClear(); }
    if (state != ST_PLAY && state != ST_PAUSE && state != ST_END) { stopJingle(); dramaStop(); sky.on = 0; warn.on = 0; }
    if (pressed[VK_OEM_4]) sens = clampf(sens - 0.0002f, 0.0004f, 0.008f);
    if (pressed[VK_OEM_6]) sens = clampf(sens + 0.0002f, 0.0004f, 0.008f);
    switch (state) {
    case ST_MENU:
        if (pressed[VK_F1]) difficulty = 0;
        if (pressed[VK_F2]) difficulty = 1;
        if (pressed[VK_F3]) difficulty = 2;
        if (pressed[VK_F4]) difficulty = 3;
        if (pressed['1']) setMode(1);                  /* 1 - klasyczny, 2 - szybki */
        if (pressed['2']) setMode(0);
#ifndef STREFA_ANDROID
        {
            int i;
            float x, y, w, h;
            for (i = 0; mousePressed && i < 2; i++) {
                modeRect(i, &x, &y, &w, &h);
                if (mouseX >= x && mouseX < x + w && mouseY >= y && mouseY < y + h) setMode(1 - i);
            }
        }
#endif
#ifndef STREFA_ANDROID
        if (pressed['N']) { net.err[0] = 0; state = ST_NET; break; }
#endif
        if (pressed[VK_RETURN]) state = ST_SELECT;
        else if (pressed[VK_ESCAPE]) running = 0;
        break;
#ifndef STREFA_ANDROID
    case ST_NET: netMenuKeys(); break;
    case ST_LOBBY: netLobbyKeys(); break;
#endif
    case ST_SELECT: {
        int i, x, y, w, h;
        if (pressed[VK_LEFT]) playerChar = charStep(playerChar, -1, 0);
        if (pressed[VK_RIGHT]) playerChar = charStep(playerChar, 1, 0);
        if (pressed[VK_UP]) playerChar = charStep(playerChar, 0, -1);
        if (pressed[VK_DOWN]) playerChar = charStep(playerChar, 0, 1);
        if (pressed['L']) do { playerChar = rand() % NCHAR; } while (!charAllowed(playerChar));
        if (mousePressed)
            for (i = 0; i < NCHAR; i++) {
                charCell(i, &x, &y, &w, &h);
                if (charAllowed(i) && mouseX >= x && mouseX < x + w && mouseY >= y && mouseY < y + h) playerChar = i;
            }
        if (pressed[VK_RETURN] || (mousePressed && mouseX > winW * 0.72f && mouseY > winH - 110)) {
            if (halftime) startHalf();
            else {
                state = ST_MAP;
                loadMap(playerChar);          /* domyslnie mapa pasujaca do postaci */
            }
        } else if (halftime) { if (pressed['M']) { halftime = 0; state = ST_MENU; } }
        else if (pressed[VK_ESCAPE]) state = ST_MENU;
        break; }
    case ST_MAP: {
        int i, x, y, w, h, sel = curMap;
        if (pressed[VK_LEFT]) sel = (sel + NMAPS - 1) % NMAPS;
        if (pressed[VK_RIGHT]) sel = (sel + 1) % NMAPS;
        if (pressed[VK_UP] && sel >= MAP_COLS) sel -= MAP_COLS;
        if (pressed[VK_DOWN] && sel + MAP_COLS < NMAPS) sel += MAP_COLS;
        if (pressed['L']) sel = rand() % NMAPS;
        if (mousePressed)
            for (i = 0; i < NMAPS; i++) {
                mapCell(i, &x, &y, &w, &h);
                if (mouseX >= x && mouseX < x + w && mouseY >= y && mouseY < y + h) sel = i;
            }
        if (sel != curMap) loadMap(sel);
        if (pressed[VK_RETURN] || (mousePressed && mouseX > winW * 0.72f && mouseY > winH - 110)) newGame();
        else if (pressed[VK_ESCAPE]) state = ST_SELECT;
        break; }
    case ST_PLAY:
        if (pressed[VK_ESCAPE]) { if (buyMenu) buyMenu = BM_CLOSED; else state = ST_PAUSE; }
        break;
    case ST_PAUSE:
        if (pressed[VK_ESCAPE] || pressed[VK_RETURN]) state = ST_PLAY;
        if (pressed['M']) {
#ifndef STREFA_ANDROID
            if (netOn) { netSendf("LEAVE"); netDisconnect(); }
#endif
            state = ST_MENU;
        }
        break;
    case ST_END:
        if (pressed[VK_RETURN] || pressed[VK_ESCAPE]) state = ST_MENU;
        break;
    }
}

/* ---------------------------------------------------------------- start programu */
#ifdef STREFA_ANDROID
#include "android/app.h"
#else
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prevInst, PWSTR cmd, int show)
{
    WNDCLASSW wc = { 0 };
    PIXELFORMATDESCRIPTOR pfd = { sizeof(pfd), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 32 };
    RAWINPUTDEVICE rid;
    RECT r = { 0, 0, 1280, 720 };
    LARGE_INTEGER freq, last, now;
    HGLRC rc;
    BOOL (WINAPI *swapInterval)(int);
    (void)prevInst; (void)cmd;

    SetProcessDPIAware();
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = wndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    wc.lpszClassName = L"StrefaFPS";
    RegisterClassW(&wc);
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    hwnd = CreateWindowW(wc.lpszClassName, L"Strefa", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                         r.right - r.left, r.bottom - r.top, NULL, NULL, inst, NULL);
    hdc = GetDC(hwnd);
    pfd.cDepthBits = 24;
    if (!SetPixelFormat(hdc, ChoosePixelFormat(hdc, &pfd), &pfd) || !(rc = wglCreateContext(hdc)) || !wglMakeCurrent(hdc, rc)) {
        MessageBoxW(hwnd, L"Nie udało się uruchomić OpenGL. Zaktualizuj sterownik karty graficznej.", L"Strefa", MB_ICONERROR);
        return 1;
    }
    ShowWindow(hwnd, show);
    swapInterval = (BOOL (WINAPI *)(int))(void *)wglGetProcAddress("wglSwapIntervalEXT");
    if (swapInterval) swapInterval(1);

    rid.usUsagePage = 1; rid.usUsage = 2; rid.dwFlags = 0; rid.hwndTarget = hwnd;
    RegisterRawInputDevices(&rid, 1, sizeof(rid));

    srand((unsigned)GetTickCount());
    fontSmall = makeFont(22, FW_SEMIBOLD);
    fontTiny = makeFont(17, FW_SEMIBOLD);
    fontList = makeFont(26, FW_SEMIBOLD);
    fontBig = makeFont(44, FW_BOLD);
#ifdef R2_BUILD
    tzMhGet = glowyGet;
    r2Init();                                    /* nie udalo sie (stara karta): zostaje grafika klasyczna */
#endif
    initWeaponTextures();
    initCharacters();
    initPropTextures();
    initPuffTexture();
    initHoleTexture();
    classicMode = 1; mapSet = CLASSIC;              /* domyslnie tryb klasyczny (1), szybki jest drugi */
    loadMap(0);
    initAudio();

    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    while (running) {
        MSG m;
        float dt;
        int wasPlaying = state == ST_PLAY;
        memset(pressed, 0, sizeof(pressed));
        mousePressed = mousePressedR = 0; mouseDX = mouseDY = 0; wheel = 0; ntyped = 0;
        while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
        QueryPerformanceCounter(&now);
        dt = (float)(now.QuadPart - last.QuadPart) / (float)freq.QuadPart;
        last = now;
        profFrame(dt * 1000.0);                        /* poprzednia klatka w calosci (przed obcieciem dt) */
        if (dt > 0.05f) dt = 0.05f;
        PROF_B(PF_INPUT);

        netTick(dt);
        handleKeys();
        if (!wasPlaying) { mousePressed = mousePressedR = 0; mouseDX = mouseDY = 0; mouseDown = mouseDownR = 0; nadeArm = 0; }
        grabMouse(focused && state == ST_PLAY);
        PROF_E(PF_INPUT);
        if (state == ST_PLAY) {
            PROF_B(PF_PLAYER); updatePlayer(dt); PROF_E(PF_PLAYER);
            if (netOn) { PROF_B(PF_ROUND); netFrame(dt); PROF_E(PF_ROUND); }
            else {
                PROF_B(PF_BOTS); if (state == ST_PLAY) updateBots(dt); PROF_E(PF_BOTS);
                PROF_B(PF_ROUND); if (state == ST_PLAY) updateRound(dt); PROF_E(PF_ROUND);
            }
        } else if (netOn && state == ST_PAUSE) { PROF_B(PF_ROUND); netFrame(dt); PROF_E(PF_ROUND); }
        PROF_B(PF_EFFECTS); if (state != ST_PAUSE) updateEffects(dt); PROF_E(PF_EFFECTS);
        PROF_B(PF_AUDIO); pumpAudio(); PROF_E(PF_AUDIO);
        PROF_B(PF_RENDER);
        render();
        PROF_E(PF_RENDER);
        PROF_B(PF_SWAP); SwapBuffers(hdc); PROF_E(PF_SWAP);
        PROF_B(PF_IDLE);
        if (IsIconic(hwnd)) Sleep(50);
        else if (!swapInterval) Sleep(5);
        else Sleep(1);
        PROF_E(PF_IDLE);
    }
    grabMouse(0);
    if (audioOk) { waveOutReset(wo); waveOutClose(wo); }
    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(rc);
    return 0;
}
#endif
