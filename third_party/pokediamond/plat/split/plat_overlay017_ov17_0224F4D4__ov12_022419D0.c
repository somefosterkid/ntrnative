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
void ov17_0224FAAC(void *param0);
void ov17_0224FAFC(SysTask *param0, void *param1);
void ov17_0224FB34(BgConfig *param0);
void ov17_0224FCA0(UnkStruct_ov17_0224FCA0 *param0);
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
int ov17_022504E4(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250548(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_0225062C(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_022506AC(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
void ov17_0224FDDC(void);
int ov17_022500E8(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250178(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_02250284(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
int ov17_022503B0(UnkStruct_ov17_0224FCA0 *param0, UnkStruct_ov17_0224FECC *param1);
void ov17_0224FAE4(SysTask *param0, void *param1);

extern int (*const Unk_ov17_02254B54[11])(UnkStruct_ov17_0224FCA0 *, UnkStruct_ov17_0224FECC *);

extern const RenderOamTemplate Unk_ov17_02254B0C;

extern const CharTransferTemplateWithModes Unk_ov17_02254AC4;

extern const SpriteResourceCapacities Unk_ov17_02254AD8;

extern __attribute__((aligned(4))) const u16 Unk_ov17_02254AB4[8];

int ContestFinalScoring_Init(ApplicationManager *appMan, int *param1);

int ContestFinalScoring_Main(ApplicationManager *appMan, int *param1);

int ContestFinalScoring_Exit(ApplicationManager *appMan, int *param1);

void ov17_0224FA24(void *param0);

void ov17_0224FAAC(void *param0);

void ov17_0224FAE4(SysTask *param0, void *param1);

void ov17_0224FAFC(SysTask *param0, void *param1);

void ov17_0224FB34(BgConfig *param0);

void ov17_0224FCA0(UnkStruct_ov17_0224FCA0 *param0)
{
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[0], 1, 0x2, 0x13, 27, 4, 13, (18 + 12) + 1);
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[1], 1, 6, 1 + 4 * 0, 8, 3, 13, ((18 + 12) + 1) + (27 * 4));
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[2], 1, 6, 1 + 4 * 1, 8, 3, 13, (((18 + 12) + 1) + (27 * 4)) + (8 * 3));
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[3], 1, 6, 1 + 4 * 2, 8, 3, 13, ((((18 + 12) + 1) + (27 * 4)) + (8 * 3)) + (8 * 3));
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[4], 1, 6, 1 + 4 * 3, 8, 3, 13, (((((18 + 12) + 1) + (27 * 4)) + (8 * 3)) + (8 * 3)) + (8 * 3));
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[5], 1, 0x10, 1 + 4 * 0, 8, 3, 13, ((((((18 + 12) + 1) + (27 * 4)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3));
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[6], 1, 0x10, 1 + 4 * 1, 8, 3, 13, (((((((18 + 12) + 1) + (27 * 4)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3));
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[7], 1, 0x10, 1 + 4 * 2, 8, 3, 13, ((((((((18 + 12) + 1) + (27 * 4)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3));
    Window_Add(param0->unk_10.unk_20, &param0->unk_10.unk_24[8], 1, 0x10, 1 + 4 * 3, 8, 3, 13, (((((((((18 + 12) + 1) + (27 * 4)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3)) + (8 * 3));
}

void ov17_0224FDDC(void)
{
    NNSGfdTexKey v0;
    NNSGfdPlttKey v1;
    u32 v2, v3;

    v0 = NNS_GfdAllocTexVram(0x2000 * 4, 0, 0);
    v1 = NNS_GfdAllocPlttVram(0x20 * 4, 0, 0);

    GF_ASSERT(v0 != NNS_GFD_ALLOC_ERROR_TEXKEY);
    GF_ASSERT(v1 != NNS_GFD_ALLOC_ERROR_PLTTKEY);

    v2 = NNS_GfdGetTexKeyAddr(v0);
    v3 = NNS_GfdGetPlttKeyAddr(v1);

    ParticleSystem_ZeroAll();
}

void ov17_0224FE1C(UnkStruct_ov17_0224FCA0 *param0)
{
    int v0;

    GF_ASSERT(param0->unk_00 != NULL);

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_39A.unk_30[v0] = 4 - 1 - v0;
    }

    ov17_02251D6C(param0);
}

void ov17_0224FE48(UnkStruct_ov17_0224FCA0 *param0)
{
    ov17_02250A88(param0);
}

void ov17_0224FE50(UnkStruct_ov17_0224FCA0 *param0)
{
    ov17_02250D8C(param0);
}

void ov17_0224FE58(UnkStruct_ov17_0224FCA0 *param0)
{
    return;
}

void ov17_0224FE5C(UnkStruct_ov17_0224FCA0 *param0)
{
    return;
}

void ov17_0224FE60(UnkStruct_ov17_0224FCA0 *param0)
{
    ov17_022509AC(param0);
}

void ov17_0224FE68(UnkStruct_ov17_0224FCA0 *param0)
{
    ov17_02250D24(param0);
}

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
