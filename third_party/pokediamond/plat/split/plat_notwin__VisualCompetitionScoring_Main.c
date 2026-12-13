/* VisualCompetitionScoring_Main: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "char_transfer.h"
#include "constants/colors.h"
#include "constants/heap.h"
#include "contest.h"
#include "generated/fade_types.h"
#include "inlines.h"
#include "narc.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_0223D60C.h"
#include "overlay017/struct_ov17_02247A48.h"
#include "overlay_manager.h"
#include "palette.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "sys_task_manager.h"
#include "unk_02094EDC.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(overlay22);
extern void ov17_0223D0C8(void *param0);
extern void ov17_0223D164(SysTask *param0, void *param1);
extern void ov17_0223D1B8(BgConfig *param0);
extern void ov17_0223D324(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D390(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D3B8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
extern void ov17_0223D434(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D468(UnkStruct_ov17_02247A48 *param0, NARC *param1);
extern void ov17_0223D498(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D4A8(UnkStruct_ov17_02247A48 *param0, NARC *param1);
extern void ov17_0223D5AC(UnkStruct_ov17_02247A48 *param0);
extern void ov17_0223D5B0(UnkStruct_ov17_02247A48 *param0, NARC *param1);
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

int VisualCompetitionScoring_Main(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_02247A48 *v0 = ApplicationManager_Data(appMan);
    int v1;

    Contest_GetRNGNext(v0->unk_00);

    switch (*param1) {
    case 0:
        if (IsScreenFadeDone() == TRUE) {
            PaletteData_StartFade(v0->unk_0C.unk_44, 0x1, 0xffff, 6, 16, 0, 0x7fff);
            PaletteData_StartFade(v0->unk_0C.unk_44, 0x2, 0xffff, 6, 16, 0, 0x7fff);
            PaletteData_StartFade(v0->unk_0C.unk_44, 0x4, 0x3fff, 6, 16, 0, 0x7fff);
            PaletteData_StartFade(v0->unk_0C.unk_44, 0x8, 0xffff, 6, 16, 0, 0x7fff);
            Sound_PlayEffect(SEQ_SE_DP_CON_007_sseq);
            *param1 = 1;
        }
        break;
    case 1:
        if (sub_02094EDC(v0->unk_00) == TRUE) {
            v1 = Unk_ov17_02252F44[v0->unk_4F4](v0, &v0->unk_F0C);

            if ((v1 == 1) || (v1 == 2)) {
                if (v1 == 1) {
                    v0->unk_4F4++;
                } else {
                    v0->unk_4F4 = v0->unk_F0C.unk_02;
                }

                MI_CpuClear8(&v0->unk_F0C, sizeof(UnkStruct_ov17_0223D60C));
            } else if (v1 == 3) {
                *param1 = 2;
                MI_CpuClear8(&v0->unk_F0C, sizeof(UnkStruct_ov17_0223D60C));
                StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_UNK_36, COLOR_BLACK, 6, 1, HEAP_ID_22);
                break;
            }
        }

        ov17_0224F35C(&v0->unk_4F8);
        ov17_0224F3D8(&v0->unk_4F8, v0);

        if (v0->unk_F14 == 1) {
            *param1 = 2;
            MI_CpuClear8(&v0->unk_F0C, sizeof(UnkStruct_ov17_0223D60C));
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_UNK_36, COLOR_BLACK, 6, 1, HEAP_ID_22);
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
