#include "bg_window.h"
#include "nitro/fs/overlay.h"
#include "nitro/gx/gx.h"
#include "nitro/mi/memory.h"
#include "screen_fade.h"
#include "sound.h"
#include "constants/narc.h"
#include "constants/heap.h"
#include "font.h"
#include "gx_layers.h"

#include "heap.h"
#include "message.h"
#include "network_icon.h"
#include "pokemon.h"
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
#include "vram_transfer.h"
#include "battle_anim/battle_anim_system.h"

#include "../notwin/ov12_0222D5C0.h"

void SetKeyRepeatTimers(int continueDelay, int startDelay);
void SetLockTextWithAutoScroll(BOOL lockTextWithAutoScroll);
#include "unk_02012744.h"
void Main_SetVBlankIntrCB(Callback cb, void *data);
struct Contest;
extern const RenderOamTemplate ov12_022449C8;
extern const CharTransferTemplateWithModes ov12_0224499C;
extern const SpriteResourceCapacities ov12_022449B0;
void ov12_0222DB18(SysTask *task, void *data);
void ov12_0222DAE4(void *data);
G3DPipelineBuffers *ov12_022312D8(enum HeapID heapID);
void ov12_0222DCEC(UnkStruct_ActingCompetition *data);
void *ov12_02231A24(struct Contest *contest, UnkStruct_ov12_02233A8C *p, void *q);
void ov12_0222DB50(BgConfig *bgConfig);
void ov12_0222DCAC(void);
void ov12_0222DFC4(UnkStruct_ActingCompetition *data);
void ov12_0222E0F8(UnkStruct_ActingCompetition *data);
void ov12_0222DC80(UnkStruct_ActingCompetition *data);
void ov12_022335B0(UnkStruct_ActingCompetition *data);
void ov12_0222DD20(UnkStruct_ActingCompetition *data);
void ov12_0222DE30(UnkStruct_ActingCompetition *data);
void ov12_02232C08(void *p, u16 *moves);
void ov12_02231B4C(void *p, int a, int b, int c);
void ov12_02233758(UnkStruct_ov12_02233A8C *p);

BOOL ActingCompetition_Init(ApplicationManager *appMan) {
    UnkStruct_ActingCompetition *data;
    u16 moves[4];
    int i;

    Main_SetVBlankIntrCB(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_BlendNone();
    G2S_BlendNone();

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_21, 0x70000);

    data = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ActingCompetition), HEAP_ID_21);
    MI_CpuFill8(data, 0, sizeof(UnkStruct_ActingCompetition));

    data->unk_08 = ov12_022312D8(HEAP_ID_21);
    data->unk_00 = ApplicationManager_Args(appMan);
    data->unk_00->unk_16C = data;
    data->unk_00->unk_170 = 2;
    data->unk_0C.unk_00 = (UnkStruct_ov12_02233A8C_2 *)data->unk_00;

    ov12_0222DCEC(data);

    data->unk_0C.unk_50 = PaletteData_New(HEAP_ID_21);
    PaletteData_SetAutoTransparent(data->unk_0C.unk_50, TRUE);
    PaletteData_AllocBuffer(data->unk_0C.unk_50, PLTTBUF_MAIN_BG, 0x200, HEAP_ID_21);
    PaletteData_AllocBuffer(data->unk_0C.unk_50, PLTTBUF_SUB_BG, 0x200, HEAP_ID_21);
    PaletteData_AllocBuffer(data->unk_0C.unk_50, PLTTBUF_MAIN_OBJ, 0x1C0, HEAP_ID_21);
    PaletteData_AllocBuffer(data->unk_0C.unk_50, PLTTBUF_SUB_OBJ, 0x200, HEAP_ID_21);

    data->unk_0C.unk_24 = BgConfig_New(HEAP_ID_21);
    VramTransfer_New(0x40, HEAP_ID_21);
    SetKeyRepeatTimers(4, 8);

    data->unk_81C = ov12_02231A24(data->unk_00, &data->unk_0C, data->unk_230);
    ov12_0222DB50(data->unk_0C.unk_24);
    EnableTouchPad();
    InitializeTouchPad(4);
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_21);

    data->unk_0C.unk_18 = SpriteSystem_Alloc(HEAP_ID_21);
    SpriteSystem_Init(data->unk_0C.unk_18, &ov12_022449C8, &ov12_0224499C, 0x20);
    ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DMAIN, GX_OBJVRAMMODE_CHAR_1D_64K);
    ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DMAIN);
    data->unk_0C.unk_1C = SpriteManager_New(data->unk_0C.unk_18);
    SpriteSystem_InitSprites(data->unk_0C.unk_18, data->unk_0C.unk_1C, 0x80);
    SpriteSystem_InitManagerWithCapacities(data->unk_0C.unk_18, data->unk_0C.unk_1C, &ov12_022449B0);
    SetSubScreenViewRect(SpriteSystem_GetRenderer(data->unk_0C.unk_18), 0, 0x110000);

    data->unk_0C.unk_04 = PokemonSpriteManager_New(HEAP_ID_21);
    ov12_0222DCAC();

    data->unk_0C.unk_20 = BattleAnimSystem_New(HEAP_ID_21);
    BattleAnimSystem_SetIsContest(data->unk_0C.unk_20, TRUE);

    data->unk_0C.unk_38 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0xBF, HEAP_ID_21);
    data->unk_0C.unk_3C = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0xC0, HEAP_ID_21);
    data->unk_0C.unk_40 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0xC5, HEAP_ID_21);
    data->unk_0C.unk_44 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0xC6, HEAP_ID_21);
    data->unk_0C.unk_54 = sub_02012744(8, HEAP_ID_21);
    data->unk_0C.unk_48 = StringTemplate_Default(HEAP_ID_21);
    data->unk_0C.unk_4C = String_Init(0x1E0, HEAP_ID_21);

    ov12_0222DFC4(data);
    ov12_0222E0F8(data);
    ov12_0222DC80(data);
    ov12_022335B0(data);
    ov12_0222DD20(data);
    ov12_0222DE30(data);

    for (i = 0; i < 4; i++) {
        moves[i] = Pokemon_GetValue(data->unk_00->unk_00[data->unk_00->unk_123], 54 + i, NULL);
    }

    ov12_02232C08(data->unk_81C, moves);
    ov12_02231B4C(data->unk_81C, 0, 1, 0);
    ov12_02233758(&data->unk_0C);
    NetworkIcon_Init();

    StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_UNK_31, FADE_TYPE_UNK_31, 0, 6, 1, HEAP_ID_21);
    data->unk_04 = SysTask_Start(ov12_0222DB18, data, 60000);
    data->unk_824 = 1;
    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, GX_PLANEMASK_BG0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, GX_PLANEMASK_BG0);
    Sound_SetSceneAndPlayBGM(6, 0x46F, 1);
    SetLockTextWithAutoScroll(data->unk_00->unk_171);
    Main_SetVBlankIntrCB(ov12_0222DAE4, data);
    return TRUE;
}
