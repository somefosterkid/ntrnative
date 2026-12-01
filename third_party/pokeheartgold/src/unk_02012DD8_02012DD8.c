#include "global.h"

#include "error_handling.h"
#include "heap.h"
#include "unk_02012DD8.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_02012DD8(ScreenFade *screen, const CircleWipeParam *param) {
    screen->data = Heap_Alloc(screen->heapID, sizeof(CircleWipe));
    sub_02012E6C(screen->data, param, screen->steps, screen->framesPerStep, screen->screen, screen->hwSettings, screen->hblanks, screen->heapID);
    screen->state++;
}

BOOL sub_02012E10(ScreenFade *screen) {
    BOOL done;
    CircleWipe *wipe;

    done = FALSE;
    wipe = screen->data;
    switch (screen->state) {
    case 1:
        if (sub_02012F54(wipe) == TRUE) {
            sub_02010F34(wipe->unk_34, wipe->unk_44, screen->screen);
            screen->state++;
        }
        break;
    case 2:
        sub_02010EC8(&wipe->unk_00);
        Heap_Free(screen->data);
        screen->data = NULL;
        done = TRUE;
        screen->state++;
        break;
    case 3:
        done = TRUE;
        break;
    default:
        GF_AssertFail();
        break;
    }
    return done;
}
