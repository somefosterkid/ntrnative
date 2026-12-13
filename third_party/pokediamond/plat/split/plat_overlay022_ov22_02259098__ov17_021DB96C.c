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

int ov22_0225936C(char *param0, int param1)
{
    int v0, v1;
    int v2;
    int v3;
    u8 v4;

    for (v0 = 0; v0 < 80; v0++) {
        for (v1 = 0; v1 < 80; v1++) {
            v2 = ((v1 * param1) + v0) / 2;
            v3 = ((v1 * param1) + v0) % 2;
            v4 = 0xf << (4 * v3);

            if ((param0[v2] & v4) != 0) {
                return v0;
            }
        }
    }

    return 80;
}

void ov22_022593B8(char *param0, int param1, int param2, UnkStruct_ov22_022596B0 *param3);

void ov22_02259448(TouchScreenRect *rect, int param1, int param2, int param3, int param4)
{
    if ((param2 - param4) >= 0) {
        rect->rect.top = param2 - param4;
    } else {
        rect->rect.top = 0;
    }

    if ((param2 + param4) <= 191) {
        rect->rect.bottom = param2 + param4;
    } else {
        rect->rect.bottom = 191;
    }

    if ((param1 - param3) >= 0) {
        rect->rect.left = param1 - param3;
    } else {
        rect->rect.left = 0;
    }

    if ((param1 + param3) <= 255) {
        rect->rect.right = param1 + param3;
    } else {
        rect->rect.right = 255;
    }
}
