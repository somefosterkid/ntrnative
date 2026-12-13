/* ov56_02213194: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "list_menu.h"
#include "nitro/mi/memory.h"
#include "savedata.h"
#include "sprite.h"
#include "string_list.h"

#include "../notwin/ov56_02213194.h"

void *WirelessDriver_IsReady(const UnkStruct_ov56_02213194 *app);
void BgClearTilemapBufferAndCommit(BgConfig *bgConfig, u8 bgId);
void GfGfxLoader_LoadScrnData(u32 narcId, s32 memberNo, BgConfig *bgConfig, u32 layer, u32 tileOffset, u32 szByte, BOOL isCompressed, u32 heapId);
void RemoveWindow(Window *window);
void DestroyListMenu(struct ListMenu *list, u16 *cursorPos, u16 *itemsAbove);
void ListMenuItems_Delete(struct StringList *items);
void MI_CpuFill8(void *dest, u8 data, u32 size);
void Sprite_SetDrawFlag(Sprite *sprite, BOOL draw);
void *sub_0203346C(struct SaveData *save, u32 param1);
struct WaitingIcon *WaitingIcon_New(Window *window, u32 param1);
void ov56_022128A4(UnkStruct_ov56_02213194 *app);
void ov56_02215EA4(UnkStruct_ov56_02213194 *app, u32 ret, u32 unused2);

s32 ov56_02213194(UnkStruct_ov56_02213194 *app, s32 ret)
{
    s32 i;

    if (WirelessDriver_IsReady(app) == NULL) {
        BgClearTilemapBufferAndCommit(app->unk_C0, 3);
        GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__WIFIP2PMATCH, 4, app->unk_C0, 0, 0, 0, FALSE, HEAP_ID_54);

        if (app->unk_B0 != NULL) {
            RemoveWindow(&app->unk_37C);
            DestroyListMenu(app->unk_B4, NULL, NULL);
            app->unk_B4 = NULL;
            ListMenuItems_Delete(app->unk_B0);
            app->unk_B0 = NULL;
        }

        MI_CpuFill8(app->unk_0C, 0, sizeof(app->unk_0C));
        MI_CpuFill8(app->unk_2C, 0, sizeof(app->unk_2C));

        for (i = 0; i < 5; i++) {
            Sprite_SetDrawFlag(app->unk_328[i], FALSE);
        }

        ov56_022128A4(app);
        app->unk_04 = sub_0203346C(app->unk_C4, 0x4A4);
        ov56_02215EA4(app, 0x16, 1);
        app->unk_180 = WaitingIcon_New(&app->unk_33C, 0x1E2);
        app->unk_3B0 = 0xE;
    }

    return ret;
}
