/* VisualCompetitionScoring_Exit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "char_transfer.h"
#include "constants/heap.h"
#include "font.h"
#include "game_overlay.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "nitro/fs/overlay.h"
#include "nitro/gx/gx.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_022476F8.h"
#include "overlay017/struct_ov17_0223D60C.h"
#include "overlay017/struct_ov17_02247A48.h"
#include "overlay022/ov22_0225AF8C.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "touch_pad.h"
#include "unk_02094EDC.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(overlay22);
extern void ov17_0223D0C8(void *param0);
extern void ov17_0223D164(SysTask *param0, void *param1);
extern void ov17_0223D1B8(BgConfig *param0);
extern void ov17_0223D324(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D390(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D3B8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
extern void ov17_0223D434(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D468(UnkStruct_ov17_02247A48 *param0, NARC *param1);
extern void ov17_0223D498(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D4A8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
extern void ov17_0223D5AC(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D5B0(UnkStruct_ov17_02247A48 *param0, NARC *param1);
extern void ov17_0223D608(UnkStruct_ov17_02247A48 *param0);
extern int ov17_0223D60C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D640(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D99C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223DA78(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern void ov17_0223D350(void);
extern int ov17_0223D6B8(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D7DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D82C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D8DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D96C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D71C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int ov17_0223D78C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
extern int (*const Unk_ov17_02252F44[11])(UnkStruct_ov17_02247A48 *, UnkStruct_ov17_0223D60C *);
extern const RenderOamTemplate Unk_ov17_02252EFC;
extern const CharTransferTemplateWithModes Unk_ov17_02252EB4;
extern const SpriteResourceCapacities Unk_ov17_02252EC8;

int VisualCompetitionScoring_Exit(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_02247A48 *v0 = ApplicationManager_Data(appMan);
    int v1;

    ParticleSystem_FreeAll();

    ov17_0223D434(v0);
    ov17_0223D498(v0);
    ov17_0223D5AC(v0);
    ov17_0223D608(v0);

    for (v1 = 0; v1 < 1; v1++) {
        Window_Remove(&v0->unk_0C.unk_28[v1]);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
    Bg_FreeTilemapBuffer(v0->unk_0C.unk_24, 1);
    Bg_FreeTilemapBuffer(v0->unk_0C.unk_24, 2);
    Bg_FreeTilemapBuffer(v0->unk_0C.unk_24, 3);
    Bg_ToggleLayer(BG_LAYER_SUB_0, 0);
    Bg_FreeTilemapBuffer(v0->unk_0C.unk_24, 4);
    SpriteSystem_FreeResourcesAndManager(v0->unk_0C.unk_1C, v0->unk_0C.unk_20);
    SpriteSystem_Free(v0->unk_0C.unk_1C);
    VramTransfer_Free();

    for (v1 = 0; v1 < 4; v1++) {
        if (v0->unk_F18[v1].unk_00 != NULL) {
            ov22_0225B020(v0->unk_F18[v1].unk_00);
        }
    }

    ov17_02247734(&v0->unk_0C);
    ov17_02247918(v0);

    PokemonSpriteManager_Free(v0->unk_0C.unk_04);
    Font_Free(FONT_SUBSCREEN);
    PaletteData_FreeBuffer(v0->unk_0C.unk_44, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffer(v0->unk_0C.unk_44, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffer(v0->unk_0C.unk_44, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffer(v0->unk_0C.unk_44, PLTTBUF_SUB_OBJ);
    PaletteData_Free(v0->unk_0C.unk_44);
    StringTemplate_Free(v0->unk_0C.unk_3C);
    String_Free(v0->unk_0C.unk_40);
    MessageLoader_Free(v0->unk_0C.visualCompetitionMessages);
    Heap_Free(v0->unk_0C.unk_24);
    SysTask_Done(v0->unk_04);

    ov17_0223F1E0(v0->unk_08);

    DisableTouchPad();
    ApplicationManager_FreeData(appMan);
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    Heap_Destroy(HEAP_ID_22);
    LockTextSpeed();
    NetworkIcon_Destroy();
    Overlay_UnloadByID(FS_OVERLAY_ID(overlay11));
    Overlay_UnloadByID(FS_OVERLAY_ID(battle_anim));

    return 1;
}
