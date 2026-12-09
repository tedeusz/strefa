/* to, czego kod gry oczekuje od Windowsa, na Androidzie (i na Linuksie przy testach) */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <time.h>
#ifdef __ANDROID__
#include <GLES/gl.h>
#else
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>
#endif
#include "glshim.h"

/* te same numery klawiszy co w Windows */
enum { VK_RETURN = 13, VK_SHIFT = 16, VK_CONTROL = 17, VK_ESCAPE = 27, VK_SPACE = 32, VK_TAB = 9,
       VK_LEFT = 37, VK_UP = 38, VK_RIGHT = 39, VK_DOWN = 40, VK_NUMPAD0 = 96,
       VK_F1 = 112, VK_F2 = 113, VK_F3 = 114, VK_F4 = 115, VK_F5 = 116, VK_F6 = 117, VK_F7 = 118, VK_F8 = 119, VK_F11 = 122,
       VK_LMENU = 164,
       VK_OEM_COMMA = 188, VK_OEM_PERIOD = 190, VK_OEM_4 = 219, VK_OEM_6 = 221 };
typedef unsigned DWORD;
#define FW_SEMIBOLD 600
#define FW_BOLD 700

static unsigned GetTickCount(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (unsigned)(t.tv_sec * 1000u + t.tv_nsec / 1000000);
}
static void toggleFullscreen(void) { }

static float joyF, joyR;            /* galka ruchu: do przodu i w prawo, -1..1 */
