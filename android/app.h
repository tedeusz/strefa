/* start i petla programu na Androidzie (NativeActivity + EGL + OpenGL ES 1.1) */

/* rozmiar ekranu w "pikselach gry": wysokosc 720 (na szerokich telefonach), na tabletach szerokosc 1280 */
static void setScreen(int w, int h)
{
    if (w <= 0 || h <= 0) return;
    if (w * 9 >= h * 16) { winH = 720; winW = (w * 720 + h / 2) / h; }
    else { winW = 1280; winH = (h * 1280 + w / 2) / w; }
    sgScale = (float)h / winH;
}

static void appInit(void)
{
    srand((unsigned)GetTickCount());
    sgInit();
    initFont();
    initWeaponTextures();
    initCharacters();
    initPropTextures();
    initPuffTexture();
    initHoleTexture();
    classicMode = 1; mapSet = CLASSIC;              /* domyslnie tryb klasyczny, jak w Windows */
    loadMap(0);
    initAudio();
}

static void appBeginFrame(void)
{
    memset(pressed, 0, sizeof(pressed));
    mousePressed = mousePressedR = 0;
    mouseDX = mouseDY = 0;
    wheel = 0;
}

static void appFrame(float dt)
{
    int wasPlaying = state == ST_PLAY;
    if (dt > 0.05f) dt = 0.05f;
    touchFrame();
    handleKeys();
    if (!wasPlaying) { mousePressed = mousePressedR = 0; mouseDX = mouseDY = 0; mouseDown = mouseDownR = 0; nadeArm = 0; }
    if (state == ST_PLAY) {
        updatePlayer(dt);
        if (state == ST_PLAY) updateBots(dt);
        if (state == ST_PLAY) updateRound(dt);
        if (pdead) crouchOn = 0;
    }
    if (state != ST_PAUSE) updateEffects(dt);
    pumpAudio();
    render();
}

/* gra schodzi z ekranu: pauza i puszczone palce */
static void appInterrupt(void)
{
    touchReset();
    memset(keys, 0, sizeof(keys));
    mouseDown = mouseDownR = 0;
    nadeArm = 0;
    if (state == ST_PLAY) state = ST_PAUSE;
}

#ifdef __ANDROID__
#include <android_native_app_glue.h>
#include <android/log.h>
#include <EGL/egl.h>

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "Strefa", __VA_ARGS__)

static EGLDisplay eglDpy = EGL_NO_DISPLAY;
static EGLSurface eglSurf = EGL_NO_SURFACE;
static EGLContext eglCtx = EGL_NO_CONTEXT;
static EGLConfig eglCfg;
static int appReady, appVisible, appFocus, surfW, surfH;

static int openSurface(ANativeWindow *window)
{
    EGLint format, n = 0;
    if (eglDpy == EGL_NO_DISPLAY) {
        static const EGLint want[2][11] = {
            { EGL_RENDERABLE_TYPE, EGL_OPENGL_ES_BIT, EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_DEPTH_SIZE, 24, EGL_NONE },
            { EGL_RENDERABLE_TYPE, EGL_OPENGL_ES_BIT, EGL_SURFACE_TYPE, EGL_WINDOW_BIT, EGL_RED_SIZE, 5, EGL_GREEN_SIZE, 6, EGL_DEPTH_SIZE, 16, EGL_NONE } };
        eglDpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        eglInitialize(eglDpy, NULL, NULL);
        if (!eglChooseConfig(eglDpy, want[0], &eglCfg, 1, &n) || !n) eglChooseConfig(eglDpy, want[1], &eglCfg, 1, &n);
        if (!n) { LOG("brak konfiguracji EGL"); return 0; }
    }
    eglGetConfigAttrib(eglDpy, eglCfg, EGL_NATIVE_VISUAL_ID, &format);
    ANativeWindow_setBuffersGeometry(window, 0, 0, format);
    eglSurf = eglCreateWindowSurface(eglDpy, eglCfg, window, NULL);
    if (eglCtx == EGL_NO_CONTEXT) eglCtx = eglCreateContext(eglDpy, eglCfg, EGL_NO_CONTEXT, NULL);   /* ES 1.x */
    if (eglSurf == EGL_NO_SURFACE || eglCtx == EGL_NO_CONTEXT || !eglMakeCurrent(eglDpy, eglSurf, eglSurf, eglCtx)) {
        LOG("EGL blad 0x%x", eglGetError());
        return 0;
    }
    eglSwapInterval(eglDpy, 1);
    return 1;
}

static void closeSurface(void)
{
    if (eglDpy == EGL_NO_DISPLAY) return;
    eglMakeCurrent(eglDpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    if (eglSurf != EGL_NO_SURFACE) eglDestroySurface(eglDpy, eglSurf);
    eglSurf = EGL_NO_SURFACE;                  /* kontekst zostaje, wiec tekstury przetrwaja */
}

static void querySize(void)
{
    EGLint w = 0, h = 0;
    eglQuerySurface(eglDpy, eglSurf, EGL_WIDTH, &w);
    eglQuerySurface(eglDpy, eglSurf, EGL_HEIGHT, &h);
    surfW = w;
    surfH = h;
    setScreen(w, h);
}

static void onCommand(struct android_app *app, int32_t cmd)
{
    switch (cmd) {
    case APP_CMD_INIT_WINDOW:
        if (app->window && openSurface(app->window)) {
            querySize();
            appVisible = 1;
            if (!appReady) {
                unsigned t0 = GetTickCount();
                appInit();
                appReady = 1;
                LOG("start: ekran %dx%d, gra %dx%d, %u ms, OpenGL %s, %s", surfW, surfH, winW, winH, GetTickCount() - t0,
                    (const char *)glGetString(GL_VERSION), (const char *)glGetString(GL_RENDERER));
            } else LOG("wznowienie okna");
        } else ANativeActivity_finish(app->activity);
        break;
    case APP_CMD_TERM_WINDOW:
        appVisible = 0;
        appInterrupt();
        closeSurface();
        break;
    case APP_CMD_GAINED_FOCUS:
        appFocus = 1;
        if (appReady) slPause(0);
        break;
    case APP_CMD_LOST_FOCUS:
    case APP_CMD_PAUSE:
        appFocus = 0;
        if (appReady) { appInterrupt(); slPause(1); }
        break;
    case APP_CMD_RESUME:
        if (appReady && appFocus) slPause(0);
        break;
    }
}

static int32_t onInput(struct android_app *app, AInputEvent *ev)
{
    (void)app;
    if (AInputEvent_getType(ev) == AINPUT_EVENT_TYPE_KEY) {
        int code = AKeyEvent_getKeyCode(ev);
        if ((code == AKEYCODE_VOLUME_UP || code == AKEYCODE_VOLUME_DOWN) && appReady) {
            int down = AKeyEvent_getAction(ev) == AKEY_EVENT_ACTION_DOWN, repeat = AKeyEvent_getRepeatCount(ev);
            int used = volumeKey(code == AKEYCODE_VOLUME_DOWN, down, repeat);
            if (down && !repeat) LOG("glosnosc %d: %d", code == AKEYCODE_VOLUME_DOWN, used);
            return used;                          /* 0: system sam zmienia glosnosc */
        }
        if (code != AKEYCODE_BACK) return 0;
        if (AKeyEvent_getAction(ev) == AKEY_EVENT_ACTION_UP) pressed[VK_ESCAPE] = 1;   /* "wstecz" = Esc */
        return 1;
    }
    if (AInputEvent_getType(ev) == AINPUT_EVENT_TYPE_MOTION && appReady) {
        int action = AMotionEvent_getAction(ev), what = action & AMOTION_EVENT_ACTION_MASK;
        int index = (action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
        int i, n = (int)AMotionEvent_getPointerCount(ev);
        float k = 1.0f / sgScale;
        if (what == AMOTION_EVENT_ACTION_DOWN || what == AMOTION_EVENT_ACTION_POINTER_DOWN) {
            LOG("dotyk %d %d", (int)(AMotionEvent_getX(ev, index) * k), (int)(AMotionEvent_getY(ev, index) * k));
            touchDown(AMotionEvent_getPointerId(ev, index), AMotionEvent_getX(ev, index) * k, AMotionEvent_getY(ev, index) * k);
        } else if (what == AMOTION_EVENT_ACTION_MOVE) {
            for (i = 0; i < n; i++) touchMove(AMotionEvent_getPointerId(ev, i), AMotionEvent_getX(ev, i) * k, AMotionEvent_getY(ev, i) * k);
        } else if (what == AMOTION_EVENT_ACTION_UP || what == AMOTION_EVENT_ACTION_POINTER_UP) {
            touchUp(AMotionEvent_getPointerId(ev, index));
        } else if (what == AMOTION_EVENT_ACTION_CANCEL) {
            for (i = 0; i < n; i++) touchUp(AMotionEvent_getPointerId(ev, i));
        }
        return 1;
    }
    return 0;
}

void android_main(struct android_app *app)
{
    struct timespec last, now;
    long frames = 0;
    unsigned statT = GetTickCount();
    int lastState = -1;

    app->onAppCmd = onCommand;
    app->onInputEvent = onInput;
    appVisible = appFocus = 0;      /* po odtworzeniu okna przez system zmienne (i tekstury) sa jeszcze w pamieci */
    clock_gettime(CLOCK_MONOTONIC, &last);
    appBeginFrame();
    for (;;) {
        struct android_poll_source *source;
        int events, active = appReady && appVisible && appFocus;
        while (ALooper_pollOnce(active ? 0 : -1, NULL, &events, (void **)&source) >= 0) {
            if (source) source->process(app, source);
            if (app->destroyRequested) {
                /* system potrafi zniszczyc i od razu odtworzyc okno (np. po zmianie rozmiaru czcionki albo motywu).
                   Wychodzimy z watku, ale zostawiamy kontekst graficzny: nastepny android_main gra dalej. */
                if (appReady) { appInterrupt(); slPause(1); }
                closeSurface();
                eglReleaseThread();
                LOG("okno zniszczone");
                return;
            }
            active = appReady && appVisible && appFocus;
        }
        if (!(appReady && appVisible)) continue;
        clock_gettime(CLOCK_MONOTONIC, &now);
        {
            float dt = (float)(now.tv_sec - last.tv_sec) + (float)(now.tv_nsec - last.tv_nsec) * 1e-9f;
            last = now;
            querySize();
            appFrame(active ? dt : 0);
        }
        eglSwapBuffers(eglDpy, eglSurf);
#ifdef SG_DEBUG
        glGetError();           /* w emulatorze samo pokazanie klatki zostawia blad 0x502 (obraz jest dobry) */
#endif
        appBeginFrame();
        frames++;
        if (state != lastState) { LOG("ekran: %d", state); lastState = state; }
        if (GetTickCount() - statT >= 5000) {
            LOG("gra: faza %d, pozycja %.2f %.2f, kierunek %.2f, naboje %d", phase, ppos.x, ppos.z, yaw, mag[weapon]);
            LOG("klatki/s %.1f, stan %d, wywolan rysowania %ld, wierzcholkow %ld (na klatke), glError 0x%x", frames * 1000.0f / (GetTickCount() - statT),
                state, sgDrawCalls / frames, sgVertices / frames, glGetError());
            frames = 0;
            sgDrawCalls = sgVertices = 0;
            statT = GetTickCount();
        }
        if (!running) { ANativeActivity_finish(app->activity); running = 1; state = ST_MENU; }
    }
}
#endif
