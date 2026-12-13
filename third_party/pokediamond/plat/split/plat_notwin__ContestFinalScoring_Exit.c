/* ContestFinalScoring_Exit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "font.h"
#include "g3d_pipeline.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "network_icon.h"
#include "nitro/fs/overlay.h"
#include "nitro/gx/gx.h"
#include "nitro/hw/ARM7/mmap_global.h"
#include "nitro/mi/memory.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_decls/struct_02012744_decl.h"
#include "sys_task_manager.h"
#include "system.h"
#include "touch_pad.h"
#include "unk_02094EDC.h"
#include "vram_transfer.h"

#include "../notwin/ov12_022415A8.h"

void ov12_02241B80(UnkStruct_ContestFinalScoring_Exit *data);
void ov12_02241B8C(UnkStruct_ContestFinalScoring_Exit *data);
void ov12_02241B98(UnkStruct_ContestFinalScoring_Exit *data);
void ov12_02241BF8(UnkStruct_ContestFinalScoring_Exit *data);
void ov12_022424D4(void *data);
void ov12_02231378(void *data);
FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
void DestroyMsgData(MessageLoader *loader);
void FreeBgTilemapBuffer(BgConfig *bgConfig, u8 bgLayer);
void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);
void Main_SetVBlankIntrCB(Callback cb, void *data);
void MessageFormat_Delete(StringTemplate *template);
void OverlayManager_FreeData(ApplicationManager *appMan);
void *OverlayManager_GetData(ApplicationManager *appMan);
void PaletteData_FreeBuffers(PaletteData *paletteData, enum PaletteBufferID bufferID);
void RemoveWindow(Window *window);
void String_Delete(String *string);
void SysTask_Destroy(SysTask *task);
void ToggleBgLayer(u8 bgLayer, u8 enable);
void UnloadOverlayByID(const FSOverlayID overlayID);
void sub_020072E8(PokemonSpriteManager *monSpriteMan);
void sub_020117BC(UnkStruct_02012744 *param0);

BOOL ContestFinalScoring_Exit(ApplicationManager *appMan, int *state) {
    UnkStruct_ContestFinalScoring_Exit *data = OverlayManager_GetData(appMan);
    int i;

    ParticleSystem_FreeAll();
    ov12_02241B80(data);
    ov12_02241B8C(data);
    ov12_02241B98(data);
    ov12_02241BF8(data);

    for (i = 0; i < 9; i++) {
        RemoveWindow(&data->unk_34[i]);
    }

    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, GX_PLANEMASK_NONE);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG1, GX_PLANEMASK_NONE);
    FreeBgTilemapBuffer(data->unk_30, 1);
    FreeBgTilemapBuffer(data->unk_30, 2);
    FreeBgTilemapBuffer(data->unk_30, 3);
    ToggleBgLayer(4, 0);
    FreeBgTilemapBuffer(data->unk_30, 4);
    SpriteSystem_FreeResourcesAndManager(data->unk_28, data->unk_2C);
    SpriteSystem_Free(data->unk_28);
    VramTransfer_Free();
    ov12_022424D4(&data->unk_10);
    sub_020072E8(data->unk_14);
    sub_020117BC(data->unk_D4);
    Font_Free(FONT_SUBSCREEN);
    PaletteData_FreeBuffers(data->unk_D0, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffers(data->unk_D0, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffers(data->unk_D0, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffers(data->unk_D0, PLTTBUF_SUB_OBJ);
    PaletteData_Free(data->unk_D0);
    String_Delete(data->unk_CC);
    MessageFormat_Delete(data->unk_C8);
    DestroyMsgData(data->unk_C4);
    Heap_Free(data->unk_30);
    SysTask_Destroy(data->unk_04);
    SysTask_Destroy(data->unk_08);
    ov12_02231378(data->unk_0C);
    DisableTouchPad();
    OverlayManager_FreeData(appMan);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    Main_SetVBlankIntrCB(NULL, NULL);
    DisableHBlank();
    Heap_Destroy(HEAP_ID_24);
    LockTextSpeed();
    MIi_CpuClear16(0x7FFF, (void *)HW_BG_PLTT, 0x200);
    MIi_CpuClear16(0x7FFF, (void *)(HW_BG_PLTT + 0x200), 0x200);
    MIi_CpuClear16(0x7FFF, (void *)(HW_BG_PLTT + 0x400), 0x200);
    MIi_CpuClear16(0x7FFF, (void *)(HW_BG_PLTT + 0x600), 0x200);
    NetworkIcon_Destroy();
    UnloadOverlayByID(FS_OVERLAY_ID(overlay11));
    UnloadOverlayByID(FS_OVERLAY_ID(battle_anim));
    return TRUE;
}
