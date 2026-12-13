/* sub_02086FBC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "cutscenes/egg_hatch/graphics.h"
#include "generated/pokemon_data_params.h"
#include "menu.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "text.h"

void sub_02005578(u16 species);
BOOL sub_0208749C(EggHatchCutscene *eggHatch);
BOOL sub_020874E4(EggHatchCutscene *eggHatch);
BOOL sub_02087554(EggHatchCutscene *eggHatch);
BOOL sub_020875AC(EggHatchCutscene *eggHatch);
BOOL sub_02087610(EggHatchCutscene *eggHatch);

BOOL sub_02086FBC(EggHatchCutscene *eggHatch)
{
    BOOL inProgress = TRUE;

    switch (eggHatch->state) {
    case 0:
        EggHatch_LoadMainBackground(eggHatch->graphics.bgConfig, eggHatch->graphics.plttData);
        EggHatch_LoadSubScreenBackground(eggHatch->graphics.bgConfig, eggHatch->graphics.plttData);

        EggHatch_LoadMessageBoxGraphics(eggHatch->graphics.bgConfig, eggHatch->graphics.plttData, eggHatch->graphics.frame);
        EggHatch_CreateMessageWindow(eggHatch->graphics.bgConfig, &eggHatch->graphics.windows[WINDOW_MESSAGE_BOX], BG_LAYER_MAIN_1, 2, 19, 27, 4, 59, 14);

        EggHatch_LoadSpriteResources(eggHatch);
        EggHatch_CreateSprites(eggHatch);

        EggHatch_CreateMonSprite(eggHatch);
        EggHatch_HideMonSprite(eggHatch, TRUE);

        EggHatchParticleSystemArgs epsArgs;

        epsArgs.heapID = HEAP_ID_EGG_HATCH;
        epsArgs.narcIdx = 0;

        eggHatch->graphics.eps = EggHatchParticleSystem_New(&epsArgs);

        eggHatch->state++;
        break;
    case 1:
        EggHatch_FadeIn();
        eggHatch->state++;
    case 2:
        if (IsScreenFadeDone() == TRUE) {
            Sound_StopWaveOutAndSequences();
            Sound_SetSceneAndPlayBGM(13, 0x475, 1);
            eggHatch->state++;
        }
        break;
    case 3:
        if (!sub_0208749C(eggHatch)) {
            eggHatch->state++;
        }
        break;
    case 4:
        if (!sub_020874E4(eggHatch)) {
            eggHatch->state++;
        }
        break;
    case 5:
        if (!sub_02087554(eggHatch)) {
            eggHatch->state++;
        }
        break;
    case 6:
        if (!sub_020875AC(eggHatch)) {
            eggHatch->state++;
        }
        break;
    case 7:
        if (!sub_02087610(eggHatch)) {
            EggHatch_PlayMonAnim(eggHatch);
            sub_02005578((u16)Pokemon_GetValue(eggHatch->app->args.mon, MON_DATA_SPECIES, NULL));
            eggHatch->graphics.printerID = EggHatch_PrintMessage(&eggHatch->graphics.windows[WINDOW_MESSAGE_BOX], 0, eggHatch->app->args.mon, eggHatch->graphics.renderDelay);
            eggHatch->state++;
        }
        break;
    case 8:
        if (Sound_IsPokemonCryPlaying()) {
            break;
        }

        Sound_PlayFanfare(0x484);
        eggHatch->state++;
    case 9:
        if (Sound_IsBGMPausedByFanfare()) {
            break;
        }

        eggHatch->state++;
    case 10:
        if (Text_IsPrinterActive(eggHatch->graphics.printerID)) {
            break;
        }

        eggHatch->graphics.printerID = EggHatch_PrintMessage(&eggHatch->graphics.windows[WINDOW_MESSAGE_BOX], 1, eggHatch->app->args.mon, eggHatch->graphics.renderDelay);
        eggHatch->state++;
    case 11:
        if (Text_IsPrinterActive(eggHatch->graphics.printerID)) {
            break;
        }

        if (PokemonAnimManager_HasAnimCompleted(eggHatch->graphics.animMan, 0) != TRUE) {
            break;
        }

        if (PokemonSprite_IsAnimActive(eggHatch->monSprite)) {
            break;
        }

        EggHatch_CreateYesNoMenu(eggHatch, eggHatch->graphics.bgConfig, &eggHatch->graphics.windows[WINDOW_MENU], BG_LAYER_MAIN_1, 25, 13, 6, 4, 167, 14);
        eggHatch->state++;
        break;
    case 12: {
        u32 input = Menu_ProcessInput(eggHatch->graphics.yesNoMenu);

        switch (input) {
        case MENU_CANCEL:
            eggHatch->app->nicknameMon = FALSE;
            eggHatch->state++;
            break;
        case MENU_NOTHING_CHOSEN:
            break;
        default:
            if (input == MENU_YES) {
                eggHatch->app->nicknameMon = TRUE;
            } else {
                eggHatch->app->nicknameMon = FALSE;
            }

            eggHatch->state++;
            break;
        }
    } break;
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
        if (IsScreenFadeDone() == TRUE) {
            eggHatch->state++;
        }
        break;
    case 17:
    default:
        EggHatch_DeleteMonSprite(eggHatch);
        EggHatch_DeleteSprites(eggHatch);
        EggHatch_FreeWindow(&eggHatch->graphics.windows[WINDOW_MESSAGE_BOX]);
        EggHatchParticleSystem_FreeParticleSystem(eggHatch->graphics.eps->ps);
        EggHatchParticleSystem_Free(eggHatch->graphics.eps);
        inProgress = FALSE;
        break;
    }

    SpriteSystem_DrawSprites(eggHatch->graphics.spriteMan);

    return inProgress;
}
