/* DanceCompetition_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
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
#include "overlay017/ov17_022492DC.h"
#include "overlay017/ov17_0224A0FC.h"
#include "overlay017/struct_ov17_0223E838.h"
#include "overlay017/struct_ov17_0224DF54.h"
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
extern void ov17_0223E4B0(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E588(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E60C(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E678(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E67C(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E76C(UnkStruct_ov17_0224DF54 *param0);
extern void ov17_0223E770(UnkStruct_ov17_0224DF54 *param0);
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

int DanceCompetition_Init(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_0224DF54 *v0;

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

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_23, 0xa0000);
    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov17_0224DF54), HEAP_ID_23);
    MI_CpuClear8(v0, sizeof(UnkStruct_ov17_0224DF54));

    v0->unk_10 = ov17_0223F140(HEAP_ID_23);
    v0->unk_00 = ApplicationManager_Args(appMan);
    v0->unk_00->unk_150 = v0;
    v0->unk_00->unk_154 = 1;
    v0->unk_14.unk_00 = &v0->unk_00->unk_00;

    ov17_0223E458(v0);
    v0->unk_14.unk_90 = PaletteData_New(HEAP_ID_23);

    PaletteData_SetAutoTransparent(v0->unk_14.unk_90, TRUE);
    PaletteData_AllocBuffer(v0->unk_14.unk_90, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_23);
    PaletteData_AllocBuffer(v0->unk_14.unk_90, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_23);
    PaletteData_AllocBuffer(v0->unk_14.unk_90, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 14, HEAP_ID_23);
    PaletteData_AllocBuffer(v0->unk_14.unk_90, PLTTBUF_SUB_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_23);

    v0->unk_1050.unk_00 = Heap_Alloc(HEAP_ID_23, 0x200);
    ov17_0224CDB4(v0, 1);
    v0->unk_14.unk_60 = BgConfig_New(HEAP_ID_23);

    VramTransfer_New(64, HEAP_ID_23);
    SetAutorepeat(4, 8);

    v0->unk_1074 = ov17_02249380(v0->unk_00, &v0->unk_14);

    ov17_0223E250(v0->unk_14.unk_60);

    EnableTouchPad();
    InitializeTouchPad(4);
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_23);

    v0->unk_14.unk_58 = SpriteSystem_Alloc(HEAP_ID_23);

    SpriteSystem_Init(v0->unk_14.unk_58, &Unk_ov17_02253008, &Unk_ov17_02252FDC, 16 + 16);
    ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DMAIN, GX_OBJVRAMMODE_CHAR_1D_64K);
    ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DMAIN);

    v0->unk_14.unk_5C = SpriteManager_New(v0->unk_14.unk_58);

    SpriteSystem_InitSprites(v0->unk_14.unk_58, v0->unk_14.unk_5C, 64 + 64);
    SpriteSystem_InitManagerWithCapacities(v0->unk_14.unk_58, v0->unk_14.unk_5C, &Unk_ov17_02252FF0);
    SetSubScreenViewRect(SpriteSystem_GetRenderer(v0->unk_14.unk_58), 0, 256 * FX32_ONE);

    v0->unk_14.unk_44 = PokemonSpriteManager_New(HEAP_ID_23);
    ov17_0223E450();

    v0->unk_14.danceMessageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 193 /* D/P msg bank: dance competition */, HEAP_ID_23);
    v0->unk_14.unk_88 = StringTemplate_Default(HEAP_ID_23);
    v0->unk_14.danceMessage = String_Init(2 * 160, HEAP_ID_23);
    v0->unk_14.unk_94 = sub_02012744(3 * 3, HEAP_ID_23);

    ov17_0223E67C(v0);
    ov17_0223E770(v0);
    ov17_0223E380(v0);
    ov17_0223E4B0(v0);
    ov17_0223E60C(v0);
    ov17_02249640(v0->unk_1074, 0, 1, NULL);

    ov17_0224A134(v0);
    ov17_0224B0CC(&v0->unk_14);
    ov17_0223E778(v0);
    ov17_0224AA38(v0);
    ov17_0224B59C(v0);

    NetworkIcon_Init();
    StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_CIRCLE_IN, FADE_TYPE_UNK_37, COLOR_BLACK, 6, 1, HEAP_ID_23);

    v0->unk_04 = SysTask_Start(ov17_0223E1FC, v0, 80000);
    v0->unk_1098 = 1;

    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_CONTEST, CONTEST_DRESSING_ROOM_sseq, 1);
    SetLockTextWithAutoScroll(v0->unk_00->isLinkContest);

    G2_SetBlendBrightness(GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD | GX_BLEND_PLANEMASK_OBJ, -6);

    Sound_PlayEffect(SEQ_SE_DP_CON_007_sseq);
    SetVBlankCallback(ov17_0223E09C, v0);

    return 1;
}
