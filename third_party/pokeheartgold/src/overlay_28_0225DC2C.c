#include "global.h"
#include "field_system.h"
#include "field_types_def.h"
#include "heap.h"
#include "overlay_28.h"
#include "script_manager.h"
#include "sprite.h"
#include "task.h"
#include "touchscreen.h"
#include "unk_02005D10.h"
#include "unk_02009D48.h"

extern TouchscreenHitbox ov28_0225EA88;

void ov28_0225DC2C(SysTask *task, void *env) {
    DowsingMchnApp *app = env;
    FieldSystem *fieldSystem;
    s32 v0;

    fieldSystem = app->fieldSystem;
    if ((fieldSystem->unkD2_7 != 0) && (FieldSystem_IsPlayerMovementAllowed(fieldSystem) != 0)) {
        app->fieldSystem->unkD2_7 = FALSE;
    }
    if ((app->touching == 0) && (TouchscreenHitbox_FindHitboxAtTouchNew(&ov28_0225EA88) != -1)) {
        app->touching = 1;
    }
    if ((FieldSystem_TaskIsRunning(app->fieldSystem) == 1) || (TouchscreenHitbox_FindHitboxAtTouchHeld(&ov28_0225EA88) == -1) || (v0 = app->touching, (v0 == 0))) {
        ov28_0225E31C(app, -1);
        ov28_0225E578(app, 0);
        app->needleTimerActive = 0;
        app->unk_338 = 0;
        app->unk_33A = 0;
        app->touching = 0;
        StopSE(0x93DU, 0);
    } else if (v0 == 1) {
        ov28_0225E7D4(app);
        ov28_0225E1A4(app);
        ov28_0225E31C(app, 1);
        ov28_0225E578(app, 1);
        ov28_0225E730(app);
    }
    ov28_0225E3BC(app);
    ov28_0225E43C(app);
    ov28_0225E900(app);
    ov28_0225E938(app);
    ov28_0225E9E0(app);
    SpriteList_RenderAndAnimateSprites(app->spriteList);
}

void DowsingMchn_GetHiddenItemLocs(DowsingMchnApp *app) {
    app->hiddenItems = AllocAndFetchNearbyHiddenItems(app->fieldSystem, HEAP_ID_8);
}

void DowsingMchn_FreeHiddenItemLocs(DowsingMchnApp *app) {
    void *ptr;

    ptr = app->hiddenItems;
    if (ptr != NULL) {
        Heap_Free(ptr);
        app->hiddenItems = NULL;
    }
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "math_util.h"

extern void (*const ov28_0225EAAC[])(DowsingMchnNeedle *needle);

void ov28_0225E1A4(DowsingMchnApp *app) {
    int i;
    s16 absX;
    s16 absY;

    ov28_0225DD58(app);
    if (!app->hasNearestItem) {
        ov28_0225DEB0(app);
        app->proximity = 0;
    } else {
        absX = abs(app->nearestX);
        absY = abs(app->nearestY);
        if (absX <= 8 && absY <= 8) {
            ov28_0225E0F4(app);
            app->proximity = 4;
        } else if (absX <= 12 && absY <= 12) {
            ov28_0225E060(app);
            app->proximity = 3;
        } else if (absX <= 17 && absY <= 17) {
            ov28_0225DFBC(app);
            app->proximity = 2;
        } else {
            ov28_0225DF14(app);
            app->proximity = 1;
        }
    }
    if (!app->needleTimerActive) {
        for (i = 0; i < 4; i++) {
            app->needles[i].angle = app->needles[i].targetAngle;
            app->needles[i].nextAngle = app->needles[i].targetAngle;
        }
        app->needleTimerActive = TRUE;
        app->needleTimer = 1;
        return;
    }
    for (i = 0; i < 4; i++) {
        DowsingMchnNeedle *needle = &app->needles[i];
        needle->targetAngle %= 360;
        needle->angle %= 360;
        if (abs((int)(needle->targetAngle - needle->angle)) >= 180) {
            if (needle->targetAngle > needle->angle) {
                needle->angle += 360;
            } else if (needle->targetAngle < needle->angle) {
                needle->targetAngle += 360;
            }
        }
        ov28_0225EAAC[app->proximity](needle);
    }
}

void ov28_0225E730(DowsingMchnApp *app) {
    u16 palIdx;
    u16 animSeq;
    s16 pitch;
    int dx;
    int dy;

    ov28_0225E374(app, &animSeq, &palIdx);
    pitch = ((animSeq + palIdx * 2) << 6) - 0x3C0;
    if (app->proximity == 4) {
        dy = (app->touchY >> 3) - 5;
        dx = abs((app->nearestX + 7) - ((app->touchX >> 3) - 3));
        pitch += (0x10 - (dx + abs((app->nearestY + 7) - dy))) << 6;
    }
    if (app->unk_338 == 0) {
        PlaySE_SetPitch(0x93D, pitch);
    }
    if (app->unk_338 == 10) {
        app->unk_338 = 0;
    } else {
        app->unk_338++;
    }
    if (app->unk_33A != pitch) {
        app->unk_33A = pitch;
    }
}
#endif
