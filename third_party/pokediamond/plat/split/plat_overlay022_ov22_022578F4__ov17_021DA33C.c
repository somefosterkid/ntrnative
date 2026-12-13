#include "overlay022/ov22_022578F4.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_020298D8.h"

#include "overlay022/ov22_02254DE0.h"
#include "overlay022/ov22_02255D44.h"
#include "overlay022/ov22_02259098.h"
#include "overlay022/ov22_02259484.h"
#include "overlay022/ov22_02259560.h"
#include "overlay022/ov22_022597BC.h"
#include "overlay022/struct_ov22_0225500C.h"
#include "overlay022/struct_ov22_02255040.h"
#include "overlay022/struct_ov22_02257964.h"
#include "overlay022/struct_ov22_02259560.h"
#include "overlay022/struct_ov22_022599A0.h"
#include "overlay022/struct_ov22_0225B388.h"

#include "pokemon.h"
#include "pokemon_sprite.h"
#include "software_sprite.h"
#include "touch_screen.h"

void ov22_02257DEC(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1, BOOL param2, NNSG2dCharacterData **param3);
void ov22_02257EC8(UnkStruct_ov22_02259560 *param0, int *param1, int *param2);

void ov22_022578F4(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_0225B388 *param1);

void ov22_02257948(UnkStruct_ov22_02257964 *param0);

void ov22_02257964(UnkStruct_ov22_02257964 *param0, Pokemon *param1, PokemonSpriteTemplate *param2, int param3, int param4, int param5, int param6);

void ov22_02257998(UnkStruct_ov22_02257964 *param0, Pokemon *param1, PokemonSpriteTemplate *param2, int param3);

void ov22_022579B4(UnkStruct_ov22_02257964 *param0, Pokemon *param1, PokemonSpriteTemplate *param2, int param3);

void ov22_022579D8(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1);

void ov22_022579E8(UnkStruct_ov22_02259560 *param0);

void ov22_022579F0(UnkStruct_ov22_02257964 *param0);

BOOL ov22_022579FC(UnkStruct_ov22_02257964 *param0, int param1, int param2, int param3, int param4);

BOOL ov22_02257A5C(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1, NNSG2dCharacterData **param2);

void ov22_02257A80(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1);

void ov22_02257A98(UnkStruct_ov22_02257964 *param0);

void ov22_02257AB0(UnkStruct_ov22_02257964 *param0, int param1, int param2);

void ov22_02257ACC(UnkStruct_ov22_02257964 *param0, int param1, int param2);

void ov22_02257AD8(UnkStruct_ov22_02257964 *param0, int param1, int param2, int param3, int param4);

void ov22_02257B10(UnkStruct_ov22_02257964 *param0);

void ov22_02257B1C(UnkStruct_ov22_02257964 *param0, int param1);

void ov22_02257B74(UnkStruct_ov22_02257964 *param0, int param1);

BOOL ov22_02257BE8(UnkStruct_ov22_02257964 *param0);

BOOL ov22_02257C04(UnkStruct_ov22_02257964 *param0, int param1, int param2);

UnkStruct_ov22_02259560 *ov22_02257C20(UnkStruct_ov22_02257964 *param0, int *param1, int *param2, NNSG2dCharacterData **param3);

void ov22_02257C88(UnkStruct_ov22_02257964 *param0, int param1, enum HeapID heapID);

void ov22_02257CD4(UnkStruct_ov22_02257964 *param0)
{
    ov22_02259804(&param0->unk_2C.unk_1C);
}

void ov22_02257CE0(UnkStruct_ov22_02257964 *param0, int *param1, int *param2)
{
    *param1 = PokemonSprite_GetAttribute(param0->unk_2C.unk_4C.unk_00, MON_SPRITE_X_CENTER);
    *param2 = PokemonSprite_GetAttribute(param0->unk_2C.unk_4C.unk_00, MON_SPRITE_Y_CENTER);
}

int ov22_02257D00(UnkStruct_ov22_02257964 *param0)
{
    return param0->unk_00.unk_24;
}

void ov22_02257D04(UnkStruct_ov22_02257964 *param0, int *param1, int *param2)
{
    int v0;
    int v1;
    int v2;
    int v3;
    UnkStruct_ov22_02259560 *v4 = param0->unk_00.unk_14.unk_08;
    v0 = 0;
    v1 = 0;

    while (v4 != &param0->unk_00.unk_14) {
        ov22_02257EC8(v4, &v2, &v3);

        if (MATH_ABS(v2) > MATH_ABS(v0)) {
            v0 = v2;
        }

        if (MATH_ABS(v3) > MATH_ABS(v1)) {
            v1 = v3;
        }

        v4 = v4->unk_08;
    }

    *param1 = v0;
    *param2 = v1;
}

void ov22_02257D70(UnkStruct_ov22_02257964 *param0, GXRgb param1)
{
    UnkStruct_ov22_02259560 *v0 = param0->unk_00.unk_14.unk_08;

    while (v0 != &param0->unk_00.unk_14) {
        if (v0->unk_04 == 0) {
            UnkStruct_ov22_02255040 *v1 = v0->unk_00;

            SoftwareSprite_SetDiffuse(v1->unk_04, param1);
        } else {
            UnkStruct_020298D8 *v2 = v0->unk_00;

            PokemonSprite_SetAttribute(v2->unk_00, MON_SPRITE_DIFFUSE_R, (param1 >> 10) & 0x1f);
            PokemonSprite_SetAttribute(v2->unk_00, MON_SPRITE_DIFFUSE_G, (param1 >> 5) & 0x1f);
            PokemonSprite_SetAttribute(v2->unk_00, MON_SPRITE_DIFFUSE_B, (param1 >> 0) & 0x1f);
        }

        v0 = v0->unk_08;
    }

    v0 = param0->unk_00.unk_04.unk_08;

    while (v0 != &param0->unk_00.unk_04) {
        UnkStruct_ov22_02255040 *v3 = v0->unk_00;

        SoftwareSprite_SetDiffuse(v3->unk_04, param1);
        v0 = v0->unk_08;
    }
}

void ov22_02257DEC(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1, BOOL param2, NNSG2dCharacterData **param3);

void ov22_02257EC8(UnkStruct_ov22_02259560 *param0, int *param1, int *param2);
