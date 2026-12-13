/* DanceCompetition_Exit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "char_transfer.h"
#include "constants/heap.h"
#include "font.h"
#include "game_overlay.h"
#include "global/assert.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "nitro/fs/overlay.h"
#include "nitro/gx/gx.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_022492DC.h"
#include "overlay017/ov17_0224A0FC.h"
#include "overlay017/struct_ov17_0223E838.h"
#include "overlay017/struct_ov17_0224DF54.h"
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
#include "unk_02012744.h"
#include "unk_02094EDC.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(overlay22);
extern void ov17_0223E09C(void *param0);
extern void ov17_0223E1FC(SysTask *param0, void *param1);
extern void ov17_0223E250(BgConfig *param0);
extern void ov17_0223E380(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E458(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E4B0(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
extern void ov17_0223E588(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E60C(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
extern void ov17_0223E678(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E67C(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
extern void ov17_0223E76C(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E770(UnkStruct_ov17_0224DF54 *param0, NARC *param1);
extern void ov17_0223E774(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E778(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E7E0(UnkStruct_ov17_0224DF54 *param0);
extern int ov17_0223E838(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223E8AC(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223E954(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223EE54(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223EEB8(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223F03C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223E9A4(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223EBB0(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223EC20(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223EC74(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223ECC8(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223ED1C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern int ov17_0223ED9C(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0223E838 *param1);
extern BOOL ov17_0223E3CC(UnkStruct_ov17_0224DF54 *param0, int *param1, int *param2);
extern void ov17_0223E450(void);
extern u32 ov17_0223E800(u32 param0, BOOL param1);
extern u32 ov17_0223E81C(u32 param0, BOOL param1);
extern int (*const Unk_ov17_02253050[13])(UnkStruct_ov17_0224DF54 *, UnkStruct_ov17_0223E838 *);
extern const RenderOamTemplate Unk_ov17_02253008;
extern const CharTransferTemplateWithModes Unk_ov17_02252FDC;
extern const SpriteResourceCapacities Unk_ov17_02252FF0;

int DanceCompetition_Exit(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_0224DF54 *v0 = ApplicationManager_Data(appMan);
    int v1;

    GF_ASSERT(ParticleSystem_GetActiveEmitterCount(v0->unk_0C) == 0);

    ov17_0223E7E0(v0);
    ParticleSystem_FreeAll();

    ov17_0224A95C(&v0->unk_14);
    ov17_0224AA58(v0);
    ov17_0224B5B8(v0);
    ov17_0224BD00(v0);
    ov17_0223E588(v0);
    ov17_0223E678(v0);
    ov17_0223E76C(v0);
    ov17_0223E774(v0);

    for (v1 = 0; v1 < 2; v1++) {
        Window_Remove(&v0->unk_14.unk_64[v1]);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
    Bg_FreeTilemapBuffer(v0->unk_14.unk_60, 1);
    Bg_FreeTilemapBuffer(v0->unk_14.unk_60, 2);
    Bg_FreeTilemapBuffer(v0->unk_14.unk_60, 3);

    ov17_02249358(v0->unk_14.unk_60);
    ov17_022493A4(v0->unk_1074);

    SpriteSystem_FreeResourcesAndManager(v0->unk_14.unk_58, v0->unk_14.unk_5C);
    SpriteSystem_Free(v0->unk_14.unk_58);
    VramTransfer_Free();

    ov17_0224A1EC(&v0->unk_14);

    PokemonSpriteManager_Free(v0->unk_14.unk_44);
    sub_020127BC(v0->unk_14.unk_94);
    Font_Free(FONT_SUBSCREEN);
    Heap_Free(v0->unk_1050.unk_00);
    PaletteData_FreeBuffer(v0->unk_14.unk_90, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffer(v0->unk_14.unk_90, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffer(v0->unk_14.unk_90, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffer(v0->unk_14.unk_90, PLTTBUF_SUB_OBJ);
    PaletteData_Free(v0->unk_14.unk_90);
    String_Free(v0->unk_14.danceMessage);
    StringTemplate_Free(v0->unk_14.unk_88);
    MessageLoader_Free(v0->unk_14.danceMessageLoader);
    Heap_Free(v0->unk_14.unk_60);
    SysTask_Done(v0->unk_04);

    ov17_0223F1E0(v0->unk_10);

    DisableTouchPad();
    ApplicationManager_FreeData(appMan);
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    Heap_Destroy(HEAP_ID_23);
    LockTextSpeed();
    NetworkIcon_Destroy();
    Overlay_UnloadByID(FS_OVERLAY_ID(overlay11));
    Overlay_UnloadByID(FS_OVERLAY_ID(battle_anim));

    return 1;
}
