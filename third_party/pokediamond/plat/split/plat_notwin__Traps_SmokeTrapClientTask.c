/* Traps_SmokeTrapClientTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "comm_player_manager.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field/field_system.h"
#include "graphics.h"
#include "gx_layers.h"
#include "math_util.h"
#include "nitro/fs/file.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "sound_playback.h"
#include "sys_task_manager.h"
#include "system.h"
#include "underground/manager.h"
#include "underground/text_printer.h"

#include "../notwin/ov18_02240658.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

extern UnkStruct_ov18_02240658_0 ov18_022513A0;
extern const UnkStruct_ov18_022500A8 ov18_022500A8;
int Traps_NotifyTrapTriggered(void);
BOOL Traps_ProcessSmoke(CoordinatesU16 *touchCoordinates, BgConfig *bgConfig, SmokeTrapContext *ctx);
void Traps_ResetSmokeTrapTouchCoords(SmokeTrapContext *ctx);
void Traps_EndSmokeTrapEffectClient(int netID, BOOL allowToolStepBack);
void Traps_StepBackFromTool(int dir);

void Traps_SmokeTrapClientTask(SysTask *sysTask, void *data)
{
    SmokeTrapContext *ctx = data;

    switch (ctx->state) {
    case 0:
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 0);
        ctx->printerID = Traps_NotifyTrapTriggered();
        ctx->state++;
        break;
    case 1:
        BrightnessController_StartTransition(1, 10, 0, GX_BLEND_PLANEMASK_BG0, 1);
        GfGfxLoader_LoadCharData(0x32, 9, ctx->bgConfig, 2, 0, 8 * 6 * 6, 0, 4);
        ctx->state++;
        break;
    case 2:
        Graphics_LoadPalette(0x32, 10, 0, 0, 0x20, 4);
        ctx->state++;
        break;
    case 3:
        BrightnessController_StartTransition(1, 0, 10, GX_BLEND_PLANEMASK_BG0, 1);

        if (ov18_022513A0.unk_04->unk_B3B == 0x13) {
            GfGfxLoader_LoadScrnData(0x32, 8, ctx->bgConfig, 2, 0, 32 * 24 * 2, 0, 4);
        } else {
            SmokePatterns smokePatterns = ov18_022500A8.patterns;
            u16 index = LCRNG_Next() % 4;

            GfGfxLoader_LoadScrnData(0x32, smokePatterns.ids[index], ctx->bgConfig, 2, 0, 32 * 24 * 2, 0, 4);
        }

        Bg_SetPriority(0, 3);
        Bg_SetPriority(1, 2);
        Bg_SetPriority(2, 1);
        Bg_SetPriority(3, 0);
        ctx->state++;
        break;
    case 4:
    case 5:
    case 6:
        ctx->timer++;

        if (ctx->timer > 30) {
            BrightnessController_StartTransition(1, -4, 0, GX_BLEND_PLANEMASK_BG0, 1);
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
            ctx->state = 7;
            UndergroundTextPrinter_PrintText(UndergroundMan_GetCommonTextPrinter(), 77, 0, 0);
            ctx->messageTimer = 0;
            Sound_PlayEffect(1633);
        }
        break;
    case 7:
        if (gSystem.touchHeld) {
            CoordinatesU16 touchCoordinates = {
                .x = gSystem.touchX,
                .y = gSystem.touchY
            };

            if (Traps_ProcessSmoke(&touchCoordinates, ctx->bgConfig, ctx)) {
                if (ctx->isTool) {
                    ctx->state = 11;
                } else {
                    CommSys_SendMessage(41);
                    ctx->state = 8;
                }
            }
        } else {
            Traps_ResetSmokeTrapTouchCoords(ctx);
        }

        if (ctx->messageTimer < 60) {
            ctx->messageTimer++;

            if (ctx->messageTimer == 60) {
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
            }
        }
        break;
    case 8:
        UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetCommonTextPrinter());
        break;
    case 9:
        Traps_EndSmokeTrapEffectClient(CommSys_CurNetId(), ctx->isTool);
        break;
    case 11:
        ctx->isTool = 0;
        CommPlayerMan_ResumeFieldSystemWithContextBit(PAUSE_BIT_TRAPS);
        Traps_StepBackFromTool(ctx->toolInitialDir);
        ctx->timer = 0;
        ctx->state = 12;
        break;
    case 12:
        ctx->timer++;

        if (ctx->timer > 8) {
            CommSys_SendMessage(41);
            ctx->state = 8;
        }
        break;
    }
}
