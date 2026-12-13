/* VisualCompetitionScoring_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "constants/colors.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "generated/fade_types.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "network_icon.h"
#include "nitro/fx/fx_const.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "nnsys/g2d/g2d_Image.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/struct_ov17_0223D60C.h"
#include "overlay017/struct_ov17_02247A48.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "sprite_util.h"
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
extern void ov17_0223D3B8(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D434(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D468(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D498(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D4A8(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D5AC(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D5B0(UnkStruct_ov17_02247A48 *param0);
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

int VisualCompetitionScoring_Init(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_02247A48 *v0;

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_BlendNone();
    G2S_BlendNone();

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_22, 0x70000);

    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov17_02247A48), HEAP_ID_22);
    MI_CpuClear8(v0, sizeof(UnkStruct_ov17_02247A48));

    v0->unk_08 = ov17_0223F140(HEAP_ID_22);
    v0->unk_00 = ApplicationManager_Args(appMan);
    v0->unk_00->unk_150 = v0;
    v0->unk_00->unk_154 = 0;
    v0->unk_0C.unk_00 = &v0->unk_00->unk_00;

    ov17_0223D390(v0);
    v0->unk_0C.unk_44 = PaletteData_New(HEAP_ID_22);

    PaletteData_SetAutoTransparent(v0->unk_0C.unk_44, TRUE);
    PaletteData_AllocBuffer(v0->unk_0C.unk_44, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_22);
    PaletteData_AllocBuffer(v0->unk_0C.unk_44, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_22);
    PaletteData_AllocBuffer(v0->unk_0C.unk_44, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 14, HEAP_ID_22);
    PaletteData_AllocBuffer(v0->unk_0C.unk_44, PLTTBUF_SUB_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_22);

    v0->unk_0C.unk_24 = BgConfig_New(HEAP_ID_22);

    VramTransfer_New(64, HEAP_ID_22);
    SetAutorepeat(4, 8);

    ov17_0223D1B8(v0->unk_0C.unk_24);

    EnableTouchPad();
    InitializeTouchPad(4);
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_22);

    v0->unk_0C.unk_1C = SpriteSystem_Alloc(HEAP_ID_22);

    SpriteSystem_Init(v0->unk_0C.unk_1C, &Unk_ov17_02252EFC, &Unk_ov17_02252EB4, 16 + 16);
    ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DMAIN, GX_OBJVRAMMODE_CHAR_1D_64K);
    ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DMAIN);

    v0->unk_0C.unk_20 = SpriteManager_New(v0->unk_0C.unk_1C);

    SpriteSystem_InitSprites(v0->unk_0C.unk_1C, v0->unk_0C.unk_20, 64 + 64);
    SpriteSystem_InitManagerWithCapacities(v0->unk_0C.unk_1C, v0->unk_0C.unk_20, &Unk_ov17_02252EC8);
    SetSubScreenViewRect(SpriteSystem_GetRenderer(v0->unk_0C.unk_1C), 0, 256 * FX32_ONE);

    v0->unk_0C.unk_04 = PokemonSpriteManager_New(HEAP_ID_22);
    ov17_0223D350();

    v0->unk_0C.visualCompetitionMessages = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 196 /* D/P msg bank: visual competition */, HEAP_ID_22);
    v0->unk_0C.unk_3C = StringTemplate_Default(HEAP_ID_22);
    v0->unk_0C.unk_40 = String_Init(2 * 160, HEAP_ID_22);

    ov17_0223D4A8(v0);
    ov17_0223D5B0(v0);
    ov17_0223D324(v0);
    ov17_0223D3B8(v0);
    ov17_0223D468(v0);

    PaletteData_FillBufferRange(v0->unk_0C.unk_44, PLTTBUF_MAIN_BG, PLTTSEL_FADED, 0x7fff, 1, 16 * 16);
    PaletteData_FillBufferRange(v0->unk_0C.unk_44, PLTTBUF_SUB_BG, PLTTSEL_FADED, 0x7fff, 1, 16 * 16);
    PaletteData_FillBufferRange(v0->unk_0C.unk_44, PLTTBUF_MAIN_OBJ, PLTTSEL_FADED, 0x7fff, 0, (16 - 2) * 16);
    PaletteData_FillBufferRange(v0->unk_0C.unk_44, PLTTBUF_SUB_OBJ, PLTTSEL_FADED, 0x7fff, 0, 16 * 16);
    NetworkIcon_Init();
    StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_UNK_27, FADE_TYPE_UNK_27, COLOR_BLACK, 6, 1, HEAP_ID_22);

    v0->unk_04 = SysTask_Start(ov17_0223D164, v0, 60000);
    v0->unk_4F6 = 1;

    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
    Sound_SetScene(SOUND_SCENE_NONE);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_CONTEST, CONTEST_DRESSING_ROOM_sseq, 1);
    SetLockTextWithAutoScroll(v0->unk_00->isLinkContest);
    SetVBlankCallback(ov17_0223D0C8, v0);
    Sound_PlayEffect(SEQ_SE_DP_DOOR_OPEN_sseq);

    return 1;
}
