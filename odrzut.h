/* odrzut.h - odrzut broni gracza: stale wzory serii jak w CS (karabiny i pistolety maszynowe)
 * i pojedynczy podskok dla reszty. Wymaga arsenal.h.
 *
 * Kat odrzutu (stopnie, x w prawo, y w gore) dodaje sie do kierunku pocisku. Kamera idzie za nim
 * tylko w polowie, wiec kule laduja nad celownikiem i trzeba sciagac mysz w dol, a potem w boki. */

#define VIEW_SHARE 0.5f

typedef struct { signed char shot; float x, y; } SprayPt;      /* punkt wzoru; miedzy punktami liniowo */

static const SprayPt SPRAY_AK[] = {                            /* w gore, w lewo, mocno w prawo, w lewo */
    {0,0,0},{1,0,0.3f},{2,0.05f,0.9f},{3,-0.05f,2.0f},{4,0,3.4f},{5,0.2f,4.9f},{6,0.5f,6.3f},{7,0.6f,7.6f},{8,0.3f,8.7f},
    {9,-0.4f,9.5f},{11,-2.0f,10.2f},{13,-2.9f,10.5f},{15,0,10.5f},{16,1.8f,10.4f},{18,3.6f,10.7f},{20,4.2f,10.9f},
    {22,3.0f,11.06f},{24,0.4f,11.0f},{26,-2.2f,10.8f},{27,-2.9f,10.8f},{29,-2.0f,11.0f},{-1,0,0} };
static const SprayPt SPRAY_M4[] = {                            /* w gore, w lewo, w prawo, w lewo */
    {0,0,0},{1,0,0.2f},{2,0.05f,0.7f},{3,0.1f,1.6f},{4,0.2f,2.7f},{6,0.4f,5.1f},{8,0,7.1f},{10,-1.4f,8.1f},{12,-2.8f,8.4f},
    {14,-1.5f,8.7f},{16,1.0f,8.7f},{19,3.5f,8.9f},{21,2.7f,9.06f},{25,0,9.0f},{29,-1.8f,9.0f},{-1,0,0} };
static const SprayPt SPRAY_GALIL[] = {
    {0,0,0},{2,-0.1f,0.8f},{4,-0.4f,2.6f},{6,-0.9f,4.4f},{8,-1.6f,5.6f},{11,-3.0f,6.4f},{14,-1.0f,6.8f},{18,2.6f,6.9f},
    {21,4.0f,7.1f},{25,1.5f,7.3f},{29,-2.4f,7.0f},{34,-1.0f,7.3f},{-1,0,0} };
static const SprayPt SPRAY_FAMAS[] = {
    {0,0,0},{2,0,0.6f},{4,-0.3f,2.2f},{6,-0.6f,3.9f},{8,0.2f,5.2f},{11,2.0f,6.0f},{14,1.0f,6.5f},{17,-1.6f,6.6f},
    {20,-2.9f,6.8f},{24,-0.8f,6.96f},{-1,0,0} };
static const SprayPt SPRAY_SG[] = {                            /* szeroko w lewo, potem w prawo */
    {0,0,0},{2,0,0.8f},{4,-0.5f,2.8f},{7,-1.8f,5.6f},{10,-3.8f,7.2f},{13,-5.6f,8.0f},{17,-3.0f,8.3f},{21,1.2f,8.4f},
    {25,4.1f,8.5f},{29,2.5f,8.59f},{-1,0,0} };
static const SprayPt SPRAY_AUG[] = {                           /* w gore i w prawo */
    {0,0,0},{2,0.1f,0.8f},{4,0.5f,2.6f},{7,1.4f,5.2f},{10,2.6f,6.6f},{13,3.0f,7.2f},{17,0.6f,7.4f},{21,-1.8f,7.6f},
    {25,-2.7f,7.7f},{29,-0.9f,7.84f},{-1,0,0} };
static const SprayPt SPRAY_MAC[] = {
    {0,0,0},{2,-0.2f,1.1f},{4,-0.9f,3.4f},{7,-2.4f,6.2f},{10,-3.4f,7.8f},{14,-0.6f,8.5f},{18,3.0f,8.7f},{22,3.8f,8.9f},
    {26,1.2f,9.0f},{29,-1.4f,9.1f},{-1,0,0} };
static const SprayPt SPRAY_TMP[] = {
    {0,0,0},{2,0.1f,0.8f},{4,0.5f,2.6f},{7,1.5f,5.0f},{10,2.2f,6.4f},{14,0.2f,7.0f},{18,-2.3f,7.2f},{22,-2.9f,7.4f},
    {26,-0.6f,7.5f},{29,1.4f,7.6f},{-1,0,0} };
static const SprayPt SPRAY_MP5[] = {                           /* waski, spokojny */
    {0,0,0},{2,0,0.5f},{4,0.1f,1.7f},{7,0.4f,3.8f},{10,-0.4f,5.1f},{14,-1.6f,5.7f},{18,-0.2f,6.0f},{22,1.7f,6.1f},
    {26,0.6f,6.2f},{29,-0.9f,6.27f},{-1,0,0} };
static const SprayPt SPRAY_UMP[] = {
    {0,0,0},{2,0,0.7f},{4,0.2f,2.5f},{7,0.8f,5.6f},{10,1.6f,7.4f},{14,1.9f,8.3f},{18,0.2f,8.7f},{21,-1.4f,8.8f},
    {24,-0.6f,8.95f},{-1,0,0} };
static const SprayPt SPRAY_P90[] = {
    {0,0,0},{2,0,0.5f},{4,-0.2f,1.8f},{8,-0.9f,4.6f},{12,-2.4f,6.2f},{17,-0.4f,6.8f},{23,2.8f,7.0f},{29,3.7f,7.2f},
    {36,0,7.3f},{43,-2.4f,7.4f},{49,-0.5f,7.47f},{-1,0,0} };
static const SprayPt SPRAY_M249[] = {                          /* mocno w gore, potem kolysanie */
    {0,0,0},{2,0,1.0f},{4,0.2f,3.2f},{7,0.4f,6.4f},{10,-0.8f,8.4f},{16,-3.2f,9.4f},{24,3.0f,9.6f},{32,-2.8f,9.8f},
    {40,3.2f,9.6f},{50,-3.0f,9.9f},{62,2.8f,9.7f},{74,-3.0f,9.9f},{86,3.0f,9.8f},{99,-1.5f,10.0f},{-1,0,0} };

static const SprayPt *sprayOf(int w)
{
    switch (w) {
    case W_AK: return SPRAY_AK;       case W_M4A1: return SPRAY_M4;    case W_GALIL: return SPRAY_GALIL;
    case W_FAMAS: return SPRAY_FAMAS; case W_SG552: return SPRAY_SG;   case W_AUG: return SPRAY_AUG;
    case W_MAC10: return SPRAY_MAC;   case W_TMP: return SPRAY_TMP;    case W_MP5: return SPRAY_MP5;
    case W_UMP45: return SPRAY_UMP;   case W_P90: return SPRAY_P90;    case W_M249: return SPRAY_M249;
    }
    return NULL;
}

/* polozenie we wzorze dla n-tego strzalu serii (n moze byc ulamkowe po czesciowym uspokojeniu) */
static void sprayAt(const SprayPt *p, float n, float *x, float *y)
{
    int i;
    for (i = 1; p[i].shot >= 0; i++)
        if (n <= p[i].shot) {
            float u = (n - p[i - 1].shot) / (float)(p[i].shot - p[i - 1].shot);
            *x = p[i - 1].x + (p[i].x - p[i - 1].x) * u;
            *y = p[i - 1].y + (p[i].y - p[i - 1].y) * u;
            return;
        }
    *x = p[i - 1].x; *y = p[i - 1].y;
}

/* podskok broni bez wzoru (pistolety, strzelby, snajperki), stopnie */
static float singleKick(int w) { return WEAP[w].climb * 180.0f / 3.14159265f * 1.8f; }

static float sprayN, aimX, aimY;      /* ktory strzal serii; dokad zmierza odrzut */
static float punchX, punchY;          /* gdzie jest teraz (plynnie): to widzi kamera */
static float sinceShot = 9.0f;

static void recoilReset(void) { sprayN = aimX = aimY = punchX = punchY = 0; sinceShot = 9.0f; }

/* wywolywane przy kazdym strzale: zwraca przesuniecie tego pocisku (stopnie) */
static void recoilShot(int w, float *x, float *y)
{
    const SprayPt *p = sprayOf(w);
    if (p) {
        sprayAt(p, sprayN, x, y);
        sprayN += 1;
        sprayAt(p, sprayN, &aimX, &aimY);
    } else {
        *x = aimX; *y = aimY;
        aimX += ((float)rand() / RAND_MAX - 0.5f) * singleKick(w) * 0.5f;
        aimY += singleKick(w);
        if (aimY > 12) aimY = 12;
    }
    sinceShot = 0;
}

static void recoilUpdate(int w, float dt)
{
    float ease = 1.0f - expf(-28.0f * dt);
    sinceShot += dt;
    if (!isGun(w) || sinceShot > 60.0f / WEAP[w].rpm + 0.04f || (!sprayOf(w) && sinceShot > 0.07f)) {
        float k = expf(-(sprayOf(w) ? 9.0f : 7.0f) * dt);          /* po puszczeniu spustu wraca */
        aimX *= k; aimY *= k; sprayN *= k;
        if (sprayN < 0.4f) sprayN = 0;
    }
    punchX += (aimX - punchX) * ease;
    punchY += (aimY - punchY) * ease;
}

/* o tyle (radiany) kamera jest odchylona od miejsca, w ktore celuje mysz */
static float viewKickYaw(void) { return punchX * VIEW_SHARE * 3.14159265f / 180.0f; }
static float viewKickPitch(void) { return punchY * VIEW_SHARE * 3.14159265f / 180.0f; }
