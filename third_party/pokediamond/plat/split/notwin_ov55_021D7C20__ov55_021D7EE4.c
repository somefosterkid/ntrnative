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

void ov55_021D7EE4(UnkStruct_ov55_021D868C *param0)
{
    int i;

    if (Window_IsInUse(&param0->unk_398)) {
        Window_Remove(&param0->unk_398);
    }

    Window_Add(param0->bgConfig, &param0->unk_398, 3, 1, 0, 13, 3, 13, 0x171);
    Window_FillTilemap(&param0->unk_398, 0);
    MessageLoader_GetString(param0->msgLoader, 0, param0->unk_C0);
    Text_AddPrinterWithParamsAndColor(&param0->unk_398, FONT_MESSAGE, param0->unk_C0, 0, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    Window_CopyToVRAM(&param0->unk_398);

    for (i = 0; i < 4; i++) {
        if (Window_IsInUse(&param0->unk_348[i])) {
            Window_Remove(&param0->unk_348[i]);
        }

        Window_Add(param0->bgConfig, &param0->unk_348[i], 3, 7, (i + 1) * 5, 21, 2, 13, 0x171 - (i + 1) * 60);
        Window_FillTilemap(&param0->unk_348[i], 0);

        if (i == 2) {
            StringTemplate_SetPlayerName(param0->strTemplate, 0, SaveData_GetTrainerInfo(param0->saveData));
            MessageLoader_GetString(param0->msgLoader, i + 1, param0->strBuf);
            StringTemplate_Format(param0->strTemplate, param0->unk_C4[i], param0->strBuf);
        } else {
            MessageLoader_GetString(param0->msgLoader, i + 1, param0->unk_C4[i]);
        }

        ov55_021D80F0(&param0->unk_348[i], param0->unk_C4[i], 0xFF, 0x90, TEXT_COLOR(1, 2, 0));
        Window_CopyToVRAM(&param0->unk_348[i]);
    }
}
