/* ov55_021D7C20: no Platinum/HGSS twin; hand-decompiled (k2c) */
#include <nitro.h>
#include <nnsys.h>

#include "bg_window.h"
#include "gx_layers.h"
#include "message.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "text.h"
#include "trainer_info.h"

#include "../notwin/ov55_021D868C.h"

/* string_template.h pulls pokemon.h (species.h ALIGN_4 fails under these flags) */
void StringTemplate_SetPlayerName(struct StringTemplate *template, u32 idx, const TrainerInfo *playerInfo);
void StringTemplate_Format(const struct StringTemplate *template, String *dst, const String *fmtString);
TrainerInfo *SaveData_GetTrainerInfo(SaveData *saveData);

void ov55_021D80F0(Window *window, String *string, u32 param2, s32 param3, u32 color);

void ov55_021D7C20(UnkStruct_ov55_021D868C *param0);

void ov55_021D7DA0(UnkStruct_ov55_021D868C *param0);

void ov55_021D8044(UnkStruct_ov55_021D868C *param0)
{
    UnkStruct_ov55_021DA298_Rect rect = ov55_021DA298.menuRect;
    u16 *tilemap = Bg_GetTilemapBuffer(param0->bgConfig, 1);
    int cursor = param0->cursor;
    int i, y, x, palette, pos;

    for (i = 0; i < 4; i++) {
        if (cursor == i) {
            palette = 0x1000;
        } else {
            palette = 0;
        }

        for (y = rect.y; y < rect.y + rect.height; y++) {
            pos = y * 32 + rect.x;

            for (x = 0; x < rect.width; x++) {
                tilemap[pos + x] = (tilemap[pos + x] & 0xFFF) + palette;
            }
        }

        rect.y += 5;
    }

    Bg_CopyTilemapBufferToVRAM(param0->bgConfig, 1);
}
