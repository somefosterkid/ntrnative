/* EndCreditsApp_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov84_end_credits.h"
#include "cutscenes/end_credits/strings.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "nitro/gx/gx.h"
#include "nnsys/g2d/g2d_OAM.h"
#include "overlay_manager.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

#include "../notwin/ov84_end_credits.h"
void ov84_021D7950(void *data);
void ov84_021D7958(SysTask *task, void *data);
void ov84_021D7F94(DpEndCreditsApp *app);
void GfGfx_DisableEngineBPlanes(void);
void *OverlayManager_GetData(ApplicationManager *appMan);
void *OverlayManager_GetField18(ApplicationManager *appMan);

BOOL EndCreditsApp_Init(ApplicationManager *appMan, int *state)
{
    DpEndCreditsApp *app;

    switch (*state) {
    case 0:
        Heap_Create(3, 0x4b, 0x30000);
        app = ApplicationManager_NewData(appMan, sizeof(DpEndCreditsApp), 0x4b);
        if (app != NULL) {
            SetVBlankCallback(NULL, NULL);
            DisableHBlank();
            GXLayers_DisableEngineALayers();
            GfGfx_DisableEngineBPlanes();
            GX_SetVisiblePlane(0);
            GXS_SetVisiblePlane(0);
            app->args = OverlayManager_GetField18(appMan);
            app->unk_1C = 0;
            NNS_G2dInitOamManagerModule();
            RenderOam_Init(0, 0x80, 0, 0x20, 0, 0x80, 0, 0x20, 0x4b);
            app->spriteList = SpriteList_InitRendering(0x80, &app->renderer, 0x4b);
            SetMainScreenViewRect(&app->renderer, 0, 0xd << 16);
            SetSubScreenViewRect(&app->renderer, 0, 0);
            app->appMan = appMan;
            ov84_021D7968(app);
            ov84_021D7AA0(app);
            ov84_021D7F94(app);
            ov84_021D82B8(app);
            app->msgLoader = MessageLoader_Init(0, 0x1a, 0x1ed, 0x4b);
            app->stringsTop = EndCreditsStrings_CreateManager(app->bgConfig, -240, 1, 0, app->msgLoader);
            app->stringsBottom = EndCreditsStrings_CreateManager(app->bgConfig, -448, 5, 0, app->msgLoader);
            app->unk_10 = 0;
            app->sceneIndex = 0;
            app->sceneState = 0;
            app->scene = ov84_021DA6C8.funcs[0].create(app, app->bgConfig);
            Sound_SetSceneAndPlayBGM(0xe, 0x4a2, 1);
            app->vblankTask = SysTask_ExecuteOnVBlank(ov84_021D7958, app, 1);
            SetVBlankCallback(ov84_021D7950, app);
        }
        (*state)++;
        break;
    case 1:
        app = OverlayManager_GetData(appMan);
        if (ov84_021DA6C8.funcs[0].unk_04(app->scene, &app->sceneState)) {
            app->sceneState = 0;
            StartScreenFade(0, 1, 1, 0, 0x20, 1, 0x4b);
            (*state)++;
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
