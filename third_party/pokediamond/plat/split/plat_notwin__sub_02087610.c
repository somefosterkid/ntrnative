/* sub_02087610: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "gx_layers.h"
#include "nitro/gx/gx.h"
#include "nitro/hw/common/lcd.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "pltt_transfer.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"

BOOL sub_02087610(EggHatchCutscene *eggHatch)
{
    switch (eggHatch->subState) {
    case 0:
        if (EggHatchParticleSystem_EmittersActive(eggHatch->graphics.eps) == TRUE) {
            break;
        }

        ManagedSprite_SetAnimationFrame(eggHatch->eggSprite, 4);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
        eggHatch->subState++;
        break;
    case 1: {
        int shakeProgress = EggHatch_ShakeEgg(eggHatch, EGG_EXPLOSIVE_SHAKE);

        if (shakeProgress == EGG_SHAKE_HALF_OVER) {
            ManagedSprite_SetAnimationFrame(eggHatch->eggSprite, 5);
            Sound_PlayEffect(0x707);
            EggHatchParticleSystem_CreateEmitter(eggHatch->graphics.eps, 2);
            EggHatchParticleSystem_CreateEmitter(eggHatch->graphics.eps, 3);
        }

        if (shakeProgress == EGG_SHAKE_FINISHED) {
            ManagedSprite_SetDrawFlag(eggHatch->eggSprite, FALSE);
            eggHatch->subStateTimer = 0;
            eggHatch->subState++;
        }
    } break;
    case 2:
        if (++eggHatch->subStateTimer >= 10) {
            eggHatch->subStateTimer = 0;

            PaletteData_StartFade(eggHatch->graphics.plttData, PLTTBUF_MAIN_BG_F, 0xFFFF, 0, 0, 16, 0xFFFF);

            NNSG2dImagePaletteProxy *proxy = Sprite_GetPaletteProxy(eggHatch->topBarSprite->sprite);
            int palIndex = PlttTransfer_GetPlttOffset(proxy, NNS_G2D_VRAM_TYPE_2DMAIN);

            PaletteData_StartFade(eggHatch->graphics.plttData, PLTTBUF_MAIN_OBJ_F, 0xFFFF ^ (1 << palIndex), 0, 0, 16, 0xFFFF);

            PokemonSprite_StartFade(eggHatch->monSprite, 0, 16, 0, 0xFFFF);
            eggHatch->subState++;
        }
        break;
    case 3: {
        s16 x, y;
        int barsOffScreen = 0;

        ManagedSprite_GetPositionXY(eggHatch->topBarSprite, &x, &y);

        if (y > -48) {
            ManagedSprite_OffsetPositionXY(eggHatch->topBarSprite, 0, -4);
        } else {
            barsOffScreen++;
        }

        ManagedSprite_GetPositionXY(eggHatch->bottomBarSprite, &x, &y);

        if (y < HW_LCD_HEIGHT) {
            ManagedSprite_OffsetPositionXY(eggHatch->bottomBarSprite, 0, +4);
        } else {
            barsOffScreen++;
        }

        if (PaletteData_GetSelectedBuffersMask(eggHatch->graphics.plttData) != 0 || barsOffScreen != 2 || PokemonSprite_IsFadeActive(eggHatch->monSprite) != 0) {
            break;
        }

        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, TRUE);
        EggHatch_HideMonSprite(eggHatch, FALSE);
        ManagedSprite_SetDrawFlag(eggHatch->eggSprite, FALSE);
        ManagedSprite_SetDrawFlag(eggHatch->topBarSprite, FALSE);
        ManagedSprite_SetDrawFlag(eggHatch->bottomBarSprite, FALSE);

        eggHatch->subState++;
    } break;
    case 4:
        if (++eggHatch->subStateTimer >= 25) {
            eggHatch->subStateTimer = 0;

            PokemonSprite_StartFade(eggHatch->monSprite, 16, 0, 0, 0xFFFF);
            PaletteData_StartFade(eggHatch->graphics.plttData, PLTTBUF_MAIN_BG_F, 0xFFFF, 0, 16, 0, 0xFFFF);
            PaletteData_StartFade(eggHatch->graphics.plttData, PLTTBUF_MAIN_OBJ_F, 0xFFFF, 0, 16, 0, 0xFFFF);

            eggHatch->subState++;
        }
        break;
    case 5:
        if (PaletteData_GetSelectedBuffersMask(eggHatch->graphics.plttData) != 0 || PokemonSprite_IsFadeActive(eggHatch->monSprite) != 0) {
            break;
        }

        eggHatch->subState++;
        break;
    default:
        if (EggHatchParticleSystem_EmittersActive(eggHatch->graphics.eps) == TRUE) {
            break;
        }

        eggHatch->subState = 0;
        eggHatch->subStateTimer = 0;

        return FALSE;
    }

    return TRUE;
}
