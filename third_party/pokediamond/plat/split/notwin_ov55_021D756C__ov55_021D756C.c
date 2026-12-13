/* ov55_021D756C: no Platinum/HGSS twin; hand-decompiled (k2e) */
#include "pch/global_pch.h"
#include <nitro.h>

#include "char_transfer.h"
#include "heap.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021DA27C(s32 param0);
void ov55_021D7994(UnkStruct_ov55_021D868C *param0);
void ov55_021D7504(UnkStruct_ov55_021D868C *param0);
void ov55_021D7EE4(UnkStruct_ov55_021D868C *param0);
void ov55_021D8044(UnkStruct_ov55_021D868C *param0);

extern int (*const ov55_021DA4A0[])(UnkStruct_ov55_021D868C *, int);

int ov55_021D756C(ApplicationManager *appMan, int *state)
{
    UnkStruct_ov55_021D868C *param0;

    switch (*state) {
    case 0:
        SetScreenColorBrightness(DS_SCREEN_MAIN, 0);
        SetScreenColorBrightness(DS_SCREEN_SUB, 0);
        ov55_021DA27C(0);
        Heap_Create(HEAP_ID_APPLICATION, 52, 0x40000);

        param0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov55_021D868C), 52);
        MI_CpuFill8(param0, 0, sizeof(UnkStruct_ov55_021D868C));
        param0->saveData = ApplicationManager_Args(appMan);

        ov55_021D7994(param0);
        StartScreenFade(0, 17, 17, 0, 6, 1, 52);
        ov55_021D7504(param0);
        ov55_021D7EE4(param0);
        ov55_021D8044(param0);
        ov55_021DA27C(1);
        (*state)++;
        break;
    case 1:
        ApplicationManager_Data(appMan);
        *state = 0;
        return TRUE;
    }

    return FALSE;
}

int ov55_021D7614(ApplicationManager *appMan, int *state)
{
    UnkStruct_ov55_021D868C *param0;

    switch (*state) {
    case 0:
        SetScreenColorBrightness(DS_SCREEN_MAIN, 0);
        SetScreenColorBrightness(DS_SCREEN_SUB, 0);
        Heap_Create(HEAP_ID_APPLICATION, 52, 0x40000);

        param0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov55_021D868C), 52);
        MI_CpuFill8(param0, 0, sizeof(UnkStruct_ov55_021D868C));
        param0->saveData = ApplicationManager_Args(appMan);

        ov55_021D7994(param0);
        ov55_021DA27C(0);
        StartScreenFade(0, 17, 17, 0, 6, 1, 52);
        ov55_021D7504(param0);
        ov55_021D7EE4(param0);
        ov55_021D8044(param0);
        ov55_021DA27C(1);
        (*state)++;
        break;
    case 1:
        ApplicationManager_Data(appMan);
        *state = 0;
        return TRUE;
    }

    return FALSE;
}

int ov55_021D76BC(ApplicationManager *appMan, int *state)
{
    UnkStruct_ov55_021D868C *param0 = ApplicationManager_Data(appMan);

    switch (*state) {
    case 0:
        if (IsScreenFadeDone()) {
            *state = 1;
        }
        break;
    case 1:
        if (ov55_021DA4A0[param0->state] != NULL) {
            *state = ov55_021DA4A0[param0->state](param0, *state);
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            ov55_021DA27C(0);
            return TRUE;
        }
        break;
    }

    if (param0->spriteList != NULL) {
        SpriteList_Update(param0->spriteList);
    }

    return FALSE;
}

void ov55_021D7720(UnkStruct_ov55_021D868C *param0)
{
    int i;

    SpriteTransfer_ResetCharTransfer(param0->spriteResources[1][0]);
    SpriteTransfer_ResetCharTransfer(param0->spriteResources[0][0]);
    SpriteTransfer_ResetPlttTransfer(param0->spriteResources[1][1]);
    SpriteTransfer_ResetPlttTransfer(param0->spriteResources[0][1]);

    for (i = 0; i < 4; i++) {
        SpriteResourceCollection_Delete(param0->spriteResourceCollections[i]);
    }

    SpriteList_Delete(param0->spriteList);
    param0->spriteList = NULL;

    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();
    Heap_Free(param0->trainerPalettes);
}
