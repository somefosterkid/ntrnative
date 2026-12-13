#include "names/plat_overlay022_ov22_02259098__ov17_021DB7C0.h"
#include "overlay022/ov22_02259098.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_020298D8.h"

#include "overlay022/ov22_02255094.h"
#include "overlay022/struct_ov22_022596B0.h"
#include "overlay022/struct_ov22_0225A0E4.h"

#include "graphics.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "system.h"
#include "touch_screen.h"

int ov22_0225936C(char *param0, int param1);
void ov22_02259448(TouchScreenRect *rect, int param1, int param2, int param3, int param4);
static void ov22_022593B8(char *param0, int param1, int param2, UnkStruct_ov22_022596B0 *param3);

void ov22_02259098(UnkStruct_ov22_0225A0E4 *param0, PokemonSpriteTemplate *param1);

void ov22_022590C0(UnkStruct_020298D8 *param0, PokemonSpriteManager *param1, Pokemon *param2, PokemonSpriteTemplate *param3, int param4);

void ov22_022590D4(UnkStruct_020298D8 *param0, PokemonSpriteManager *param1, Pokemon *param2, PokemonSpriteTemplate *param3, int param4, BOOL param5);

void ov22_022591B8(UnkStruct_020298D8 *param0);

void ov22_022591D0(UnkStruct_020298D8 *param0, int param1);

int ov22_022591E0(UnkStruct_020298D8 *param0);

void ov22_022591EC(UnkStruct_020298D8 *param0, int param1, int param2);

BOOL ov22_02259238(UnkStruct_020298D8 *param0);

BOOL ov22_02259244(UnkStruct_020298D8 *param0, int param1, int param2);

void ov22_02259250(UnkStruct_020298D8 *param0, int *xCenter, int *yCenter);

void ov22_02259270(UnkStruct_020298D8 *param0, int *param1, int *param2);

BOOL ov22_02259278(UnkStruct_020298D8 *param0, int *param1, int *param2, NNSG2dCharacterData *param3);

BOOL ov22_022592F0(UnkStruct_020298D8 *param0, int param1, int param2, NNSG2dCharacterData *param3);

void ov22_02259358(UnkStruct_020298D8 *param0, UnkStruct_ov22_022596B0 *param1);

int ov22_0225936C(char *param0, int param1);

void ov22_022593B8(char *param0, int param1, int param2, UnkStruct_ov22_022596B0 *param3);

void ov22_02259448(TouchScreenRect *rect, int param1, int param2, int param3, int param4);

/* D/P ov17_021DB700 = Platinum ov22_022590D4 (ov22_02259098.c), D/P differences: PokemonSprite_Decrypt((u8 *)v5->pRawData, param3->narcID);=>PokemonSprite_DecryptDP((u8 *)v5->pRawData);; if (param5 == 0) {
            ov22_022593B8(v5->pRawData, v5->W * 8, v5->H * 8, &param0->unk_08);
        } else {
            param0->unk_08.unk_00 = ov22_0225936C(v5->pRawData, v5->W * 8);
            param0->unk_08.unk_01 = param0->unk_08.unk_00;
            param0->unk_08.unk_03 = v3;
            param0->unk_08.unk_02 = v3;
        }=>param0->unk_08.unk_00 = ov22_0225936C(v5->pRawData, v5->W * 8);
        param0->unk_08.unk_01 = v3; */
void ov17_021DB700(UnkStruct_020298D8 *param0, PokemonSpriteManager *param1, Pokemon *param2, PokemonSpriteTemplate *param3, int param4, BOOL param5)
{
    int v0 = Pokemon_GetValue(param2, MON_DATA_SPECIES, NULL);

    Pokemon_BuildSpriteTemplateDP(param3, param2, 2);
    param0->unk_00 = PokemonSpriteManager_CreateSprite(param1, param3, 192, 56, 0, 0, NULL, NULL);

    {
        int v1, v2;

        ov22_02259270(param0, &v1, &v2);

        v1 /= 2;
        v2 /= 2;

        param0->unk_04.rect.top = 56 - v2;
        param0->unk_04.rect.bottom = 56 + v2;
        param0->unk_04.rect.left = 192 - v1;
        param0->unk_04.rect.right = 192 + v1;

        ov22_02259448(&param0->unk_04, 192, 56, v1, v2);
    }

    {
        u8 v3 = Pokemon_DPSpriteYOffset(param2, 2);
        void *v4;
        NNSG2dCharacterData *v5;

        v4 = LoadMemberFromNARC(param3->narcID, param3->character, 0, param4, 0);

        NNS_G2dGetUnpackedCharacterData(v4, &v5);
        PokemonSprite_DecryptDP((u8 *)v5->pRawData);

        param0->unk_08.unk_00 = ov22_0225936C(v5->pRawData, v5->W * 8);
        param0->unk_08.unk_01 = v3;

        Heap_Free(v4);
    }

    param0->unk_0C = param2;
}
