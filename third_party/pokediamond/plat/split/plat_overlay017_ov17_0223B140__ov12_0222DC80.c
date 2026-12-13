#include "overlay017/ov17_0223B140.h"

#include <nitro.h>
#include <string.h>

#include "battle_anim/battle_anim_system.h"
#include "overlay011/particle_helper.h"
#include "overlay017/const_ov17_022536B4.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_0223F7E4.h"
#include "overlay017/ov17_02241270.h"
#include "overlay017/ov17_022413D8.h"
#include "overlay017/ov17_02243AC4.h"
#include "overlay017/ov17_02243C28.h"
#include "overlay017/ov17_02245F14.h"
#include "overlay017/ov17_02246ECC.h"
#include "overlay017/ov17_0224F080.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_0223BCE8.h"
#include "overlay017/struct_ov17_0223BE58.h"
#include "overlay017/struct_ov17_02246F24.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "contest.h"
#include "font.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "screen_fade.h"
#include "sound.h"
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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(overlay22);

void ov17_0223B728(BgConfig *param0);
void ov17_0223B858(UnkStruct_ov17_02246F24 *param0);
void ov17_0223B884(void);
void ov17_0223B6F0(SysTask *param0, void *param1);
void ov17_0223B6BC(void *param0);
void ov17_0223B8C4(UnkStruct_ov17_02246F24 *param0);
static int ov17_0223BCE8(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BD58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BDCC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BE58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BF1C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BFB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C004(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C068(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C100(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C2DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C330(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C350(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223BE54(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C81C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223C888(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
static int ov17_0223CA30(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
void ov17_0223B8F8(UnkStruct_ov17_02246F24 *param0, NARC *param1);
void ov17_0223B9A4(UnkStruct_ov17_02246F24 *param0);
void ov17_0223BA10(UnkStruct_ov17_02246F24 *param0, NARC *param1);
void ov17_0223BAD0(UnkStruct_ov17_02246F24 *param0);
void ov17_0223BBA8(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223BCDC(UnkStruct_ov17_02246F24 *param0);
static void ov17_0223BCE0(UnkStruct_ov17_02246F24 *param0, NARC *param1);
static void ov17_0223BCE4(UnkStruct_ov17_02246F24 *param0);
void ov17_0223BB14(UnkStruct_ov17_02246F24 *param0, int param1, int param2);

extern int (*const Unk_ov17_02252E10[16])(UnkStruct_ov17_02246F24 *, UnkStruct_ov17_0223BCE8 *);

extern const RenderOamTemplate Unk_ov17_02252DC8;

extern const CharTransferTemplateWithModes Unk_ov17_02252D9C;

extern const SpriteResourceCapacities Unk_ov17_02252DB0;

int ActingCompetition_Init(ApplicationManager *appMan, int *param1);

int ActingCompetition_Main(ApplicationManager *appMan, int *param1);

int ActingCompetition_Exit(ApplicationManager *appMan, int *param1);

void ov17_0223B6BC(void *param0);

void ov17_0223B6F0(SysTask *param0, void *param1);

void ov17_0223B728(BgConfig *param0);

void ov17_0223B858(UnkStruct_ov17_02246F24 *param0)
{
    Window_Add(param0->unk_0C.unk_24, &param0->unk_0C.unk_28[0], 1, 11, 0x13, 20, 4, 0xd, (0x8000 - 0x2000) / 32);
}

void ov17_0223B884(void)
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

void ov17_0223B8C4(UnkStruct_ov17_02246F24 *param0)
{
    int v0;

    GF_ASSERT(param0->unk_00 != NULL);

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_220.unk_01[v0] = param0->unk_00->unk_156[v0];
    }

    ov17_02243C28(param0);
}

void ov17_0223B8F8(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223B9A4(UnkStruct_ov17_02246F24 *param0);

void ov17_0223BA10(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223BAD0(UnkStruct_ov17_02246F24 *param0);

void ov17_0223BB14(UnkStruct_ov17_02246F24 *param0, int param1, int param2);

void ov17_0223BBA8(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223BCDC(UnkStruct_ov17_02246F24 *param0);

void ov17_0223BCE0(UnkStruct_ov17_02246F24 *param0, NARC *param1);

void ov17_0223BCE4(UnkStruct_ov17_02246F24 *param0);

int ov17_0223BCE8(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BD58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BDCC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BE54(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BE58(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BF1C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223BFB0(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C004(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C068(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C100(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C2DC(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C330(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C350(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C81C(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223C888(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);

int ov17_0223CA30(UnkStruct_ov17_02246F24 *param0, UnkStruct_ov17_0223BCE8 *param1);
