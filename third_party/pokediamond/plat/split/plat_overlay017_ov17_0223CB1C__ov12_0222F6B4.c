#include "overlay017/ov17_0223CB1C.h"

#include <nitro.h>
#include <string.h>

#include "overlay011/particle_helper.h"
#include "overlay017/ov17_0223F118.h"
#include "overlay017/ov17_022476F8.h"
#include "overlay017/ov17_02247A48.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_0223D60C.h"
#include "overlay017/struct_ov17_02247A48.h"
#include "overlay022/ov22_0225AF8C.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "contest.h"
#include "font.h"
#include "game_options.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon_sprite.h"
#include "render_window.h"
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

void ov17_0223D0C8(void *param0);
void ov17_0223D164(SysTask *param0, void *param1);
void ov17_0223D1B8(BgConfig *param0);
void ov17_0223D324(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D390(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D3B8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D434(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D468(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D498(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D4A8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D5AC(UnkStruct_ov17_02247A48 *param0);
void ov17_0223D5B0(UnkStruct_ov17_02247A48 *param0, NARC *param1);
void ov17_0223D608(UnkStruct_ov17_02247A48 *param0);
int ov17_0223D60C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D640(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D99C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223DA78(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
void ov17_0223D350(void);
int ov17_0223D6B8(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D7DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D82C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D8DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D96C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D71C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
int ov17_0223D78C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

extern int (*const Unk_ov17_02252F44[11])(UnkStruct_ov17_02247A48 *, UnkStruct_ov17_0223D60C *);

extern const RenderOamTemplate Unk_ov17_02252EFC;

extern const CharTransferTemplateWithModes Unk_ov17_02252EB4;

extern const SpriteResourceCapacities Unk_ov17_02252EC8;

int VisualCompetitionScoring_Init(ApplicationManager *appMan, int *param1);

int VisualCompetitionScoring_Main(ApplicationManager *appMan, int *param1);

int VisualCompetitionScoring_Exit(ApplicationManager *appMan, int *param1);

void ov17_0223D0C8(void *param0);

void ov17_0223D164(SysTask *param0, void *param1);

void ov17_0223D1B8(BgConfig *param0);

void ov17_0223D324(UnkStruct_ov17_02247A48 *param0)
{
    Window_Add(param0->unk_0C.unk_24, &param0->unk_0C.unk_28[0], 1, 0x2, 0x13, 27, 4, 13, (18 + 12) + 1);
}

void ov17_0223D350(void)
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

void ov17_0223D390(UnkStruct_ov17_02247A48 *param0)
{
    int v0;

    GF_ASSERT(param0->unk_00 != NULL);

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_D2.unk_00[v0] = 4 - 1 - v0;
    }

    ov17_02247A48(param0);
}

void ov17_0223D3B8(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D434(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D468(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D498(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D4A8(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D5AC(UnkStruct_ov17_02247A48 *param0);

void ov17_0223D5B0(UnkStruct_ov17_02247A48 *param0, NARC *param1);

void ov17_0223D608(UnkStruct_ov17_02247A48 *param0);

int ov17_0223D60C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D640(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D6B8(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D71C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D78C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D7DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D82C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D8DC(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D96C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223D99C(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);

int ov17_0223DA78(UnkStruct_ov17_02247A48 *param0, UnkStruct_ov17_0223D60C *param1);
