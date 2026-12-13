/* ov56_02212164: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay_manager.h"
#include "screen_fade.h"
#include "sprite.h"

#include "../notwin/ov56_02212164.h"

void *OverlayManager_GetData(ApplicationManager *appMan);

extern s32 (*const ov56_022164E0[])(UnkStruct_ov56_02212164 *, s32);

BOOL ov56_02212164(ApplicationManager *man, int *state) {
    UnkStruct_ov56_02212164 *data = OverlayManager_GetData(man);
    s32 (*func)(UnkStruct_ov56_02212164 *, s32);

    switch (*state) {
    case 0:
        if (IsScreenFadeDone()) {
            *state = 1;
        }
        break;
    case 1:
        func = ov56_022164E0[data->unk_3B0];
        if (func != NULL) {
            *state = func(data, *state);
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            return TRUE;
        }
        break;
    }
    if (data->unk_184 != NULL) {
        SpriteList_Update(data->unk_184);
    }
    return FALSE;
}
