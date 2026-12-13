/* sub_02087820: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "gx_layers.h"
#include "palette.h"
#include "pltt_transfer.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_02087610.h"

void RowanIntro_FadeBgLayer(UnkStruct_sub_02087820 *arg0, s32 arg1);

BOOL sub_02087820(UnkStruct_sub_02087820 *arg0) {
    s16 x;
    s16 y;
    s32 done;
    s32 pal;

    switch (arg0->unk_64) {
    case 0:
        EggHatchParticleSystem_CreateEmitter(arg0->unk_40, 0);
        EggHatchParticleSystem_CreateEmitter(arg0->unk_40, 1);
        EggHatchParticleSystem_CreateEmitter(arg0->unk_40, 2);
        EggHatchParticleSystem_CreateEmitter(arg0->unk_40, 3);
        GXLayers_EngineAToggleLayers(2, 0);
        arg0->unk_64++;
        break;
    case 1:
        switch (arg0->unk_60) {
        case 0x19:
            Sound_PlayEffect(0x806);
            break;
        case 0x50:
            Sound_PlayEffect(0x7AA);
            break;
        case 0x8E:
            Sound_PlayEffect(0x815);
            break;
        }
        arg0->unk_60++;
        if (arg0->unk_60 >= 0xA0) {
            arg0->unk_60 = 0;
            PaletteData_StartFade(arg0->unk_08, 1, 0xFFFF, 0, 0, 16, 0xFFFF);
            pal = PlttTransfer_GetPlttOffset(Sprite_GetPaletteProxy(arg0->unk_70->sprite), 1);
            PaletteData_StartFade(arg0->unk_08, 4, (u16)(0xFFFF ^ (1 << pal)), 0, 0, 16, 0xFFFF);
            PokemonSprite_StartFade(arg0->unk_68, 0, 16, 0, 0xFFFF);
            arg0->unk_64++;
        }
        break;
    case 2:
        done = 0;
        ManagedSprite_GetPositionXY(arg0->unk_70, &x, &y);
        if (y > -0x30) {
            ManagedSprite_OffsetPositionXY(arg0->unk_70, 0, -4);
        } else {
            done++;
        }
        ManagedSprite_GetPositionXY(arg0->unk_74, &x, &y);
        if (y < 0xC0) {
            ManagedSprite_OffsetPositionXY(arg0->unk_74, 0, 4);
        } else {
            done++;
        }
        if (PaletteData_GetSelectedBuffersMask(arg0->unk_08) == 0 && done == 2 && PokemonSprite_IsFadeActive(arg0->unk_68) == 0) {
            RowanIntro_FadeBgLayer(arg0, 0);
            GXLayers_EngineAToggleLayers(2, 1);
            ManagedSprite_SetDrawFlag(arg0->unk_6C, 0);
            ManagedSprite_SetDrawFlag(arg0->unk_70, 0);
            ManagedSprite_SetDrawFlag(arg0->unk_74, 0);
            arg0->unk_64++;
        }
        break;
    case 3:
        arg0->unk_60++;
        if (arg0->unk_60 >= 0x19) {
            arg0->unk_60 = 0;
            PokemonSprite_StartFade(arg0->unk_68, 16, 0, 0, 0xFFFF);
            PaletteData_StartFade(arg0->unk_08, 1, 0xFFFF, 0, 16, 0, 0xFFFF);
            PaletteData_StartFade(arg0->unk_08, 4, 0xFFFF, 0, 16, 0, 0xFFFF);
            arg0->unk_64++;
        }
        break;
    case 4:
        if (PaletteData_GetSelectedBuffersMask(arg0->unk_08) == 0 && PokemonSprite_IsFadeActive(arg0->unk_68) == 0) {
            arg0->unk_64++;
        }
        break;
    default:
        arg0->unk_64 = 0;
        arg0->unk_60 = 0;
        return FALSE;
    }
    return TRUE;
}
