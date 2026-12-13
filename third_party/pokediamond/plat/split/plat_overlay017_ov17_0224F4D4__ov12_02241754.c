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
static void ov17_0224FAFC(SysTask *param0, void *param1);
static void ov17_0224FB34(BgConfig *param0);
static void ov17_0224FCA0(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE1C(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE48(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE50(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE58(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE5C(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE60(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE68(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FE70(UnkStruct_ov17_0224FCA0 *param0);
static void ov17_0224FEC8(UnkStruct_ov17_0224FCA0 *param0);
static int ov17_0224FECC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250000(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250084(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_022504E4(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250548(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_0225062C(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_022506AC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static void ov17_0224FDDC(void);
static int ov17_022500E8(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250178(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_02250284(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static int ov17_022503B0(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
static void ov17_0224FAE4(SysTask *param0, void *param1);

extern int (*const Unk_ov17_02254B54[11])(UnkStruct_ov17_0224FCA0 *, UnkStruct_ov17_0224FECC *);

extern const RenderOamTemplate Unk_ov17_02254B0C;

extern const CharTransferTemplateWithModes Unk_ov17_02254AC4;

extern const SpriteResourceCapacities Unk_ov17_02254AD8;

extern __attribute__((aligned(4))) const u16 Unk_ov17_02254AB4[8];

int ContestFinalScoring_Init(ApplicationManager *appMan, int *param1);

int ContestFinalScoring_Main(ApplicationManager *appMan, int *param1);

int ContestFinalScoring_Exit(ApplicationManager *appMan, int *param1);

void ov17_0224FA24(void *param0)
{
    UnkStruct_ov17_0224FCA0 *v0 = param0;

    {
        G2_SetWnd0Position(v0->unk_851, v0->unk_852, v0->unk_853, v0->unk_854);
        G2_SetWnd1Position(v0->unk_855, v0->unk_856, v0->unk_857, v0->unk_858);
    }

    PokemonSpriteManager_UpdateCharAndPltt(v0->unk_10.unk_04);
    VramTransfer_Process();
    SpriteSystem_TransferOam();
    PaletteData_CommitFadedBuffers(v0->unk_10.unk_C0);
    Bg_RunScheduledUpdates(v0->unk_10.unk_20);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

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
