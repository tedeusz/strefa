/* wstrzas.h - co robi z graczem trafienie: z broni palnej celownik lekko schodzi, a obraz drzy; wybuch HE robi to znacznie mocniej,
 * a przy silnym trafieniu (od 1/3 obrazen granatu) przewraca i oglusza: dzwiek jest stlumiony i wraca razem z dochodzeniem do siebie.
 * Wlaczany w strefa.c zaraz po hurtFrom(); funkcje zalezne od rozgrywki sa w rzuty.h (blastStun). */

static float aimPendYaw, aimPendPitch;      /* o ile celownik jeszcze zejdzie (rad): wchodzi plynnie, zostaje jak po prawdziwym szarpnieciu */
static float shakeT, shakeDur, shakeAmp;    /* drzenie samego obrazu (nie celownika) */
static float deafT, deafDur;                /* stlumienie dzwieku po ogluszeniu: ile zostalo i ile bylo */

/* from: skad przyszlo trafienie; deg: o ile stopni celownik schodzi (kierunek z wektora trafienia), amp: sila drzenia obrazu, dur: jak dlugo */
static void hitShake(V3 from, float deg, float amp, float dur)
{
    float dx = from.x - ppos.x, dz = from.z - ppos.z, l = sqrtf(dx * dx + dz * dz), fr, ri, mag = deg * PI / 180.0f, left = shakeDur > 0 ? shakeT / shakeDur : 0;
    if (l < 0.3f) { float a = (float)rand() / (float)RAND_MAX * 2 * PI; fr = cosf(a); ri = sinf(a); }
    else { dx /= l; dz /= l; fr = dx * sinf(yaw) - dz * cosf(yaw); ri = dx * cosf(yaw) + dz * sinf(yaw); }
    /* z prawej pcha w lewo (yaw maleje), z przodu odchyla glowe w gore, z tylu w dol; do tego odrobina przypadku */
    aimPendYaw += (-ri + ((float)rand() / (float)RAND_MAX - 0.5f) * 0.5f) * mag;
    aimPendPitch += (fr * 0.7f + ((float)rand() / (float)RAND_MAX - 0.5f) * 0.6f) * mag;
    if (amp * 1.0f > shakeAmp * left * left) shakeAmp = amp;
    shakeT = shakeDur = dur;
}

/* trafienie z broni palnej o danych obrazeniach */
static void gunShake(V3 from, float dmg)
{
    float deg = 0.25f + dmg * 0.028f;
    deg = deg > 2.4f ? 2.4f : deg;
    hitShake(from, deg, 0.35f + deg * 0.35f, 0.45f);
}

/* wybuch HE: znacznie mocniej */
static void blastShake(V3 from, float dmg)
{
    float deg = 3.0f + dmg * 0.05f;
    hitShake(from, deg > 8.0f ? 8.0f : deg, 2.0f + dmg * 0.025f, 1.0f);
}

static void updateShake(float dt)
{
    float k = 1.0f - expf(-dt * 20.0f), d;
    if (pdead) { aimPendYaw = aimPendPitch = 0; shakeT = 0; return; }
    d = aimPendYaw * k; yaw += d; aimPendYaw -= d;
    d = aimPendPitch * k; pitch += d; aimPendPitch -= d;
    if (pitch > 1.5f) pitch = 1.5f;
    if (pitch < -1.5f) pitch = -1.5f;
    if (shakeT > 0) shakeT -= dt;
    if (deafT > 0) deafT -= dt;
}

/* tylko kamera: przechyl i drobne drgania w obie strony, wygasaja */
static void viewShake(float *dYaw, float *dPitch, float *roll)
{
    float u = shakeDur > 0 && shakeT > 0 ? shakeT / shakeDur : 0, env = u * u * shakeAmp;
    if (u <= 0) return;
    *roll += sinf(shakeT * 47.0f) * 1.2f * env;
    *dYaw += sinf(shakeT * 61.0f + 1.0f) * 0.30f * env * PI / 180.0f;
    *dPitch += sinf(shakeT * 53.0f) * 0.30f * env * PI / 180.0f;
}

/* 0..1: jak bardzo stlumiony jest teraz dzwiek (plynnie maleje do zera, gdy mija czas) */
static float deafLevel(void)
{
    float m;
    if (deafT <= 0 || deafDur <= 0) return 0;
    m = deafT / deafDur * 1.25f;
    return m > 1 ? 1 : m;
}

static void blastStun(int id, float dmg, V3 o);       /* w rzuty.h */
