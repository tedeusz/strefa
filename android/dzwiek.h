/* wyjscie dzwieku przez OpenSL ES; ten sam mikser co w Windows, pompowany z petli gry */
static void mixBuffer(short *out)
{
    int i;
    for (i = 0; i < BUFS; i++) {
        float s = mixSample();
        if (fabsf(s) > 24000.0f)                      /* miekkie obciecie przy wielu strzalach naraz */
            s = (s > 0 ? 1.0f : -1.0f) * (24000.0f + 8000.0f * tanhf((fabsf(s) - 24000.0f) / 8000.0f));
        out[i] = (short)clampf(s, -32000, 32000);
    }
}

#ifdef __ANDROID__
#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>

static SLObjectItf slEngine, slMix, slPlayer;
static SLPlayItf slPlay;
static SLAndroidSimpleBufferQueueItf slQueue;
static int slNext;

static int slOpen(void)
{
    SLEngineItf eng;
    SLDataLocator_AndroidSimpleBufferQueue loc = { SL_DATALOCATOR_ANDROIDSIMPLEBUFFERQUEUE, NBUF };
    SLDataFormat_PCM fmt = { SL_DATAFORMAT_PCM, 1, RATE * 1000, SL_PCMSAMPLEFORMAT_FIXED_16, SL_PCMSAMPLEFORMAT_FIXED_16,
                             SL_SPEAKER_FRONT_CENTER, SL_BYTEORDER_LITTLEENDIAN };
    SLDataSource src = { &loc, &fmt };
    SLDataLocator_OutputMix out = { SL_DATALOCATOR_OUTPUTMIX, NULL };
    SLDataSink sink = { &out, NULL };
    const SLInterfaceID ids[1] = { SL_IID_ANDROIDSIMPLEBUFFERQUEUE };
    const SLboolean need[1] = { SL_BOOLEAN_TRUE };

    if (slCreateEngine(&slEngine, 0, NULL, 0, NULL, NULL) != SL_RESULT_SUCCESS) return 0;
    if ((*slEngine)->Realize(slEngine, SL_BOOLEAN_FALSE) != SL_RESULT_SUCCESS) return 0;
    if ((*slEngine)->GetInterface(slEngine, SL_IID_ENGINE, &eng) != SL_RESULT_SUCCESS) return 0;
    if ((*eng)->CreateOutputMix(eng, &slMix, 0, NULL, NULL) != SL_RESULT_SUCCESS) return 0;
    if ((*slMix)->Realize(slMix, SL_BOOLEAN_FALSE) != SL_RESULT_SUCCESS) return 0;
    out.outputMix = slMix;
    if ((*eng)->CreateAudioPlayer(eng, &slPlayer, &src, &sink, 1, ids, need) != SL_RESULT_SUCCESS) return 0;
    if ((*slPlayer)->Realize(slPlayer, SL_BOOLEAN_FALSE) != SL_RESULT_SUCCESS) return 0;
    if ((*slPlayer)->GetInterface(slPlayer, SL_IID_PLAY, &slPlay) != SL_RESULT_SUCCESS) return 0;
    if ((*slPlayer)->GetInterface(slPlayer, SL_IID_ANDROIDSIMPLEBUFFERQUEUE, &slQueue) != SL_RESULT_SUCCESS) return 0;
    (*slPlay)->SetPlayState(slPlay, SL_PLAYSTATE_PLAYING);
    return 1;
}

static void slPause(int paused)
{
    if (audioOk) (*slPlay)->SetPlayState(slPlay, paused ? SL_PLAYSTATE_PAUSED : SL_PLAYSTATE_PLAYING);
}

static void pumpAudio(void)
{
    SLAndroidSimpleBufferQueueState st;
    int n;
    if (!audioOk) return;
    updateFootSounds();
    updateMusic();
    if ((*slQueue)->GetState(slQueue, &st) != SL_RESULT_SUCCESS) return;
    for (n = (int)st.count; n < NBUF; n++) {
        mixBuffer(wbuf[slNext]);
        if ((*slQueue)->Enqueue(slQueue, wbuf[slNext], BUFS * sizeof(short)) != SL_RESULT_SUCCESS) break;
        slNext = (slNext + 1) % NBUF;
    }
}
#else
/* proba na Linuksie: miksujemy i wyrzucamy */
static long mixedBuffers;
static int slOpen(void) { return 1; }
static void pumpAudio(void)
{
    if (!audioOk) return;
    updateFootSounds();
    updateMusic();
    mixBuffer(wbuf[0]);
    mixedBuffers++;
}
#endif
