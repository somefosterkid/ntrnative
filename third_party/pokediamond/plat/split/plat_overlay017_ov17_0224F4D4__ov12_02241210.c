#include "overlay017/ov17_0224F4D4.h"

#include <nitro.h>
#include <string.h>

#include "overlay011/particle_helper.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/ov17_02250744.h"
#include "overlay017/ov17_02251D6C.h"
#include "overlay017/struct_ov17_0224FCA0.h"
#include "overlay017/struct_ov17_0224FECC.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "contest.h"
#include "font.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon_sprite.h"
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

void ov17_0224FA24(void *param0);
static void ov17_0224FAAC(void *param0);
void ov17_0224FAFC(SysTask *param0, void *param1);
void ov17_0224FB34(BgConfig *param0);
void ov17_0224FCA0(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE1C(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE48(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE50(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE58(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE5C(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE60(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE68(UnkStruct_ov17_0224FCA0 *param0);
void ov17_0224FE70(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FEC8(UnkStruct_ov17_0224FCA0 *param0);
static int ov17_0224FECC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250000(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250084(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_022504E4(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250548(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_0225062C(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_022506AC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
void ov17_0224FDDC(void);
static int ov17_022500E8(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250178(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250284(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_022503B0(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
void ov17_0224FAE4(SysTask *param0, void *param1);

extern int (*const Unk_ov17_02254B54[11])(UnkStruct_ov17_0224FCA0 *, UnkStruct_ov17_0224FECC *);

extern const RenderOamTemplate Unk_ov17_02254B0C;

extern const CharTransferTemplateWithModes Unk_ov17_02254AC4;

extern const SpriteResourceCapacities Unk_ov17_02254AD8;

extern __attribute__((aligned(4))) const u16 Unk_ov17_02254AB4[8];

int ContestFinalScoring_Init(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_0224FCA0 *v0;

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

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_24, 0x70000);

    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov17_0224FCA0), HEAP_ID_24);
    MI_CpuClear8(v0, sizeof(UnkStruct_ov17_0224FCA0));

    v0->unk_0C = ov17_0223F140(HEAP_ID_24);
    v0->unk_00 = ApplicationManager_Args(appMan);
    v0->unk_00->unk_150 = v0;
    v0->unk_00->unk_154 = 3;
    v0->unk_10.unk_00 = &v0->unk_00->unk_00;

    ov17_0224FE1C(v0);

    v0->unk_127B = 0;
    v0->unk_10.unk_C0 = PaletteData_New(HEAP_ID_24);

    PaletteData_SetAutoTransparent(v0->unk_10.unk_C0, TRUE);
    PaletteData_AllocBuffer(v0->unk_10.unk_C0, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_24);
    PaletteData_AllocBuffer(v0->unk_10.unk_C0, PLTTBUF_SUB_BG, PALETTE_SIZE_BYTES * 16, HEAP_ID_24);
    PaletteData_AllocBuffer(v0->unk_10.unk_C0, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 14, HEAP_ID_24);
    PaletteData_AllocBuffer(v0->unk_10.unk_C0, PLTTBUF_SUB_OBJ, PALETTE_SIZE_BYTES * 16, HEAP_ID_24);

    v0->unk_10.unk_20 = BgConfig_New(HEAP_ID_24);

    VramTransfer_New(64, HEAP_ID_24);
    SetAutorepeat(4, 8);

    ov17_0224FB34(v0->unk_10.unk_20);

    EnableTouchPad();
    InitializeTouchPad(4);
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_24);

    v0->unk_10.unk_18 = SpriteSystem_Alloc(HEAP_ID_24);

    SpriteSystem_Init(v0->unk_10.unk_18, &Unk_ov17_02254B0C, &Unk_ov17_02254AC4, 16 + 16);
    ReserveVramForWirelessIconChars(NNS_G2D_VRAM_TYPE_2DMAIN, GX_OBJVRAMMODE_CHAR_1D_64K);
    ReserveSlotsForWirelessIconPalette(NNS_G2D_VRAM_TYPE_2DMAIN);

    v0->unk_10.unk_1C = SpriteManager_New(v0->unk_10.unk_18);
    SpriteSystem_InitSprites(v0->unk_10.unk_18, v0->unk_10.unk_1C, 64 + 64);
    SpriteSystem_InitManagerWithCapacities(v0->unk_10.unk_18, v0->unk_10.unk_1C, &Unk_ov17_02254AD8);
    v0->unk_10.unk_04 = PokemonSpriteManager_New(HEAP_ID_24);

    ov17_0224FDDC();

    v0->unk_10.contestResultsMessages = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0xcc, HEAP_ID_24);
    v0->unk_10.contestResultsTemplate = StringTemplate_Default(HEAP_ID_24);
    v0->unk_10.unk_BC = String_Init(2 * 160, HEAP_ID_24);
    v0->unk_10.unk_C4 = sub_02012744(10, HEAP_ID_24);

    ov17_0224FE60(v0);
    ov17_0224FE70(v0);
    ov17_0224FCA0(v0);
    ov17_0224FE48(v0);
    ov17_0224FE58(v0);
    ov17_02250744(v0);

    NetworkIcon_Init();
    StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_UNK_33, FADE_TYPE_UNK_33, COLOR_BLACK, 6, 1, HEAP_ID_24);

    v0->unk_04 = SysTask_Start(ov17_0224FAFC, v0, 80000);
    v0->unk_850 = 1;

    GXLayers_TurnBothDispOn();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_CONTEST, CONTEST_DRESSING_ROOM_sseq, 1);
    SetLockTextWithAutoScroll(v0->unk_00->isLinkContest);
    SetVBlankCallback(ov17_0224FA24, v0);

    v0->unk_08 = SysTask_ExecuteOnVBlank(ov17_0224FAE4, v0, 10);
    Sound_PlayEffect(SEQ_SE_DP_CON_007_sseq);

    return 1;
}

int ContestFinalScoring_Main(ApplicationManager *appMan, int *param1);

int ContestFinalScoring_Exit(ApplicationManager *appMan, int *param1);

void ov17_0224FA24(void *param0);

void ov17_0224FAAC(void *param0);

void ov17_0224FAE4(SysTask *param0, void *param1);

void ov17_0224FAFC(SysTask *param0, void *param1);

void ov17_0224FB34(BgConfig *param0);

void ov17_0224FCA0(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FDDC(void);

void ov17_0224FE1C(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE48(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE50(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE58(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE5C(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE60(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE68(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FE70(UnkStruct_ov17_0224FCA0 *param0);

void ov17_0224FEC8(UnkStruct_ov17_0224FCA0 *param0);

int ov17_0224FECC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_02250000(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_02250084(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_022500E8(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_02250178(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_02250284(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_022503B0(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_022504E4(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_02250548(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_0225062C(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);

int ov17_022506AC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
