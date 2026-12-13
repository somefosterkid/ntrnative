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

int ContestFinalScoring_Main(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_0224FCA0 *v0 = ApplicationManager_Data(appMan);
    int v1;

    Contest_GetRNGNext(v0->unk_00);

    switch (*param1) {
    case 0:
        if (IsScreenFadeDone() == TRUE) {
            SetHBlankCallback(ov17_0224FAAC, v0);
            v0->unk_848 = ov17_0223F70C(HEAP_ID_24, v0->unk_10.unk_C0, Unk_ov17_02254AB4, NELEMS(Unk_ov17_02254AB4), 0xff, 50000 + 5000);
            *param1 = 1;
        }
        break;
    case 1:
        if (sub_02094EDC(v0->unk_00) == TRUE) {
            v1 = Unk_ov17_02254B54[v0->unk_84E](v0, &v0->unk_1270);

            if ((v1 == 1) || (v1 == 2)) {
                if (v1 == 1) {
                    v0->unk_84E++;
                } else {
                    v0->unk_84E = v0->unk_1270.unk_02;
                }

                MI_CpuClear8(&v0->unk_1270, sizeof(UnkStruct_ov17_0224FECC));
            } else if (v1 == 3) {
                *param1 = 2;
                MI_CpuClear8(&v0->unk_1270, sizeof(UnkStruct_ov17_0224FECC));
                break;
            }
        }

        ov17_0224F35C(&v0->unk_85C);
        ov17_0224F3D8(&v0->unk_85C, v0);

        if (v0->unk_1278 == 1) {
            *param1 = 2;
            MI_CpuClear8(&v0->unk_1270, sizeof(UnkStruct_ov17_0224FECC));
        }
        break;
    case 2:
        if (IsScreenFadeDone() == TRUE) {
            return 1;
        }
        break;
    }

    return 0;
}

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
