#include "overlay022/ov22_02259560.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_020298D8.h"

#include "overlay022/ov22_02254DE0.h"
#include "overlay022/ov22_02259098.h"
#include "overlay022/struct_ov22_02255040.h"
#include "overlay022/struct_ov22_02259560.h"
#include "overlay022/struct_ov22_022596B0.h"

void ov22_02259560(UnkStruct_ov22_02259560 *param0, int param1);

BOOL ov22_02259578(UnkStruct_ov22_02259560 *param0, int param1, int param2);

BOOL ov22_022595AC(UnkStruct_ov22_02259560 *param0, int *param1, int *param2, NNSG2dCharacterData **param3);

void ov22_022595F8(UnkStruct_ov22_02259560 *param0, int param1, int param2);

void ov22_02259648(UnkStruct_ov22_02259560 *param0, int *param1, int *param2);

void ov22_02259698(UnkStruct_ov22_02259560 *param0, int *param1, int *param2);

void ov22_022596B0(UnkStruct_ov22_02259560 *param0, int *param1, int *param2, int *param3, int *param4);

void ov22_022596EC(UnkStruct_ov22_02259560 *param0, int param1, int param2)
{
    UnkStruct_ov22_02259560 *v0;
    int v1, v2;

    v0 = param0->unk_08;

    while (v0 != param0) {
        ov22_02259648(v0, &v1, &v2);

        v1 += param1;
        v2 += param2;

        ov22_022595F8(v0, v1, v2);

        v0 = v0->unk_08;
    }
}

void ov22_02259724(UnkStruct_ov22_02259560 *param0, int *param1, int *param2, int *param3, int *param4);

void ov22_02259780(UnkStruct_ov22_02259560 *param0, int *param1, int *param2);
