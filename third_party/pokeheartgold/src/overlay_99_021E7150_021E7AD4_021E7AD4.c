#include "global.h"

#include "sprite.h"
#include "sprite_system.h"
#include "unk_02005D10.h"
#include "unk_02019BA4.h"

#include "overlay_99.h"
#include "overlay_99_pokeathlon_medals.h"

s32 ov99_021E7C58(PokeathlonMedals *, s32);

void ov99_021E7AD4(PokeathlonMedals *data, BOOL decrement, BOOL arg2);

void ov99_021E7AD4(PokeathlonMedals *data, BOOL decrement, BOOL arg2) {
    u32 prev;
    u8 input;
    u32 cur;
    u32 max;

    prev = data->flags.page;
    if (decrement) {
        data->flags.page = prev + 1;
    } else if (prev != 0) {
        data->flags.page = prev - 1;
    }
    max = data->flags.maxPage;
    cur = data->flags.page;
    if (cur <= max) {
        max = cur;
    }
    data->flags.page = max;
    if (data->flags.page != prev) {
        PlaySE(1500);
        data->flags.scrollBackward = decrement == FALSE ? 1 : 0;
        data->flags.scrolling = 1;
        input = 0;
        cur = GridInputHandler_GetNextInput(data->grid);
        if (arg2) {
            if (cur == 30) {
                input = cur;
            }
        } else {
            u8 in = cur;
            if (decrement) {
                input = in - 5;
            } else {
                input = in + 5;
            }
        }
        GridInputHandler_SetNextInput(data->grid, input);
        ov99_021E7C58(data, input);
        ManagedSprite_SetDrawFlag(data->sprites[0], FALSE);
    }
}
