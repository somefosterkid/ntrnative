/* sub_02087248: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "error_handling.h"
#include "menu.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite_system.h"

void RowanIntro_FadeBgLayer(EggHatchCutscene *eggHatch, int arg1);
void RowanIntro_FreeYesNoTouchMenu(EggHatchCutscene *eggHatch);
u32 sub_02005578(u16 species);
u8 sub_0201BD70(u8 textPrinterNumber);
BOOL sub_02087820(EggHatchCutscene *eggHatch);

BOOL sub_02087248(EggHatchCutscene *eggHatch) {
    BOOL ret = TRUE;
    EggHatchParticleSystemArgs args;
    int sel;

    switch (eggHatch->state) {
    case 0:
        EggHatch_LoadMainBackground(eggHatch->graphics.bgConfig, eggHatch->graphics.plttData);
        EggHatch_LoadSubScreenBackground(eggHatch->graphics.bgConfig, eggHatch->graphics.plttData);
        EggHatch_LoadMessageBoxGraphics(eggHatch->graphics.bgConfig, eggHatch->graphics.plttData, eggHatch->graphics.frame);
        EggHatch_CreateMessageWindow(eggHatch->graphics.bgConfig, &eggHatch->graphics.windows[0], 1, 2, 0x13, 0x1B, 4, 0x3B, 0xE);
        EggHatch_LoadSpriteResources(eggHatch);
        EggHatch_CreateSprites(eggHatch);
        ManagedSprite_SetDrawFlag(eggHatch->eggSprite, 0);
        EggHatch_CreateMonSprite(eggHatch);
        RowanIntro_FadeBgLayer(eggHatch, 1);
        args.heapID = 0x47;
        args.narcIdx = 1;
        eggHatch->graphics.eps = EggHatchParticleSystem_New(&args);
        eggHatch->state++;
        break;
    case 1:
        EggHatch_FadeIn();
        eggHatch->state++;
    case 2:
        if (IsScreenFadeDone() != 1) {
            break;
        }
        Sound_SetSceneAndPlayBGM(0xD, 0x475, 1);
        eggHatch->state++;
        break;
    case 3:
        if (sub_02087820(eggHatch) != 0) {
            break;
        }
        EggHatch_PlayMonAnim(eggHatch);
        sub_02005578(Pokemon_GetValue(eggHatch->app->args.mon, 5, NULL));
        eggHatch->graphics.printerID = EggHatch_PrintMessage(&eggHatch->graphics.windows[0], 0, eggHatch->app->args.mon, eggHatch->graphics.renderDelay);
        eggHatch->state = 8;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        ErrorHandling_AssertFail();
        break;
    case 8:
        if (Sound_IsPokemonCryPlaying() != 0) {
            break;
        }
        Sound_PlayFanfare(0x484);
        eggHatch->state++;
    case 9:
        if (Sound_IsBGMPausedByFanfare() != 0) {
            break;
        }
        eggHatch->state++;
    case 10:
        if (sub_0201BD70(eggHatch->graphics.printerID) != 0) {
            break;
        }
        eggHatch->graphics.printerID = EggHatch_PrintMessage(&eggHatch->graphics.windows[0], 1, eggHatch->app->args.mon, eggHatch->graphics.renderDelay);
        eggHatch->state++;
    case 11:
        if (sub_0201BD70(eggHatch->graphics.printerID) != 0) {
            break;
        }
        if (PokemonAnimManager_HasAnimCompleted(eggHatch->graphics.animMan, 0) != 1) {
            break;
        }
        if (PokemonSprite_IsAnimActive(eggHatch->monSprite) != 0) {
            break;
        }
        EggHatch_CreateYesNoMenu(eggHatch, eggHatch->graphics.bgConfig, &eggHatch->graphics.windows[1], 1, 0x19, 0xD, 6, 4, 0xA7, 0xE);
        eggHatch->state++;
        break;
    case 12:
        sel = Menu_ProcessInput(eggHatch->graphics.yesNoMenu);
        switch (sel) {
        case -2:
            eggHatch->app->nicknameMon = FALSE;
            eggHatch->state++;
            break;
        case -1:
            break;
        default:
            eggHatch->app->nicknameMon = (sel == 0) ? TRUE : FALSE;
            eggHatch->state++;
            break;
        }
        break;
    case 13:
        EggHatch_FreeMenu(eggHatch);
        eggHatch->state++;
        break;
    case 14:
        eggHatch->state++;
        break;
    case 15:
        EggHatch_FadeOut();
        eggHatch->state++;
    case 16:
        if (IsScreenFadeDone() == 1) {
            eggHatch->state++;
        }
        break;
    case 17:
    default:
        RowanIntro_FreeYesNoTouchMenu(eggHatch);
        EggHatch_DeleteSprites(eggHatch);
        EggHatch_FreeWindow(&eggHatch->graphics.windows[0]);
        EggHatchParticleSystem_FreeParticleSystem(eggHatch->graphics.eps->ps);
        EggHatchParticleSystem_Free(eggHatch->graphics.eps);
        ret = FALSE;
        break;
    }
    SpriteSystem_DrawSprites(eggHatch->graphics.spriteMan);
    return ret;
}
