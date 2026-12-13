#include "names/plat_overlay022_ov22_022578F4__ov17_021D9F80.h"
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

void ov22_02257CD4(UnkStruct_ov22_02257964 *param0);

void ov22_02257CE0(UnkStruct_ov22_02257964 *param0, int *param1, int *param2);

int ov22_02257D00(UnkStruct_ov22_02257964 *param0);

void ov22_02257D04(UnkStruct_ov22_02257964 *param0, int *param1, int *param2);

void ov22_02257D70(UnkStruct_ov22_02257964 *param0, GXRgb param1);

void ov22_02257DEC(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1, BOOL param2, NNSG2dCharacterData **param3);

void ov22_02257EC8(UnkStruct_ov22_02259560 *param0, int *param1, int *param2);

/* D/P ov17_021DA2F0 = Platinum ov22_02257C88 (ov22_022578F4.c), D/P differences: unk_24 = 13;=>unk_24 = 1; */
void ov17_021DA2F0(UnkStruct_ov22_02257964 *param0, int param1, enum HeapID heapID)
{
    UnkStruct_ov22_022599A0 v0;

    v0.unk_00 = param0->unk_2C.unk_14;
    v0.narcID = NARC_INDEX_GRAPHIC__IMAGECLIP;
    v0.unk_08 = (param1) * 4 + 134;
    v0.unk_0C = (param1) * 4 + 134 + 1;
    v0.unk_10 = (param1) * 4 + 134 + 2;
    v0.unk_14 = 136;
    v0.unk_18 = 16;
    v0.unk_1C = 2;
    v0.unk_20 = 1;
    v0.unk_24 = 1;
    v0.unk_28 = 0;
    v0.heapID = heapID;

    ov22_022597BC(&param0->unk_2C.unk_1C, &v0);

    param0->unk_2C.unk_48 = param1;
}
