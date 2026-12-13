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

#include "../notwin/ov17_021DBC20.h"

/* D/P ov17_021DA528: Platinum ov22_02257EC8; the D/P ov17_021DBC20 returns one offset pair */
void ov17_021DA528(UnkStruct_ov22_02259560 *param0, int *param1, int *param2)
{
    int v0, v1;
    int v2, v3;
    int v4, v5;
    int v8, v9, v10, v11;
    int v12, v13, v14, v15;

    ov22_02259698(param0, &v0, &v1);
    ov22_02259648(param0, &v2, &v3);
    ov17_021DBC20(param0, &v4, &v5);

    v8 = v3 + v5;
    v9 = v3 + v1 - v5;
    v10 = v2 + v4;
    v11 = v2 + v0 - v4;
    v14 = (136 + 2) - v10;
    v15 = v11 - ((136 + 2) + (112 - (2 * 2)));
    v12 = (16 + 2) - v8;
    v13 = v9 - ((16 + 2) + (129 - (2 * 2)));

    if (v14 > 0) {
        *param1 = v14;
    } else if (v15 > 0) {
        *param1 = -v15;
    } else {
        *param1 = 0;
    }

    if (v12 > 0) {
        *param2 = v12;
    } else if (v13 > 0) {
        *param2 = -v13;
    } else {
        *param2 = 0;
    }
}
