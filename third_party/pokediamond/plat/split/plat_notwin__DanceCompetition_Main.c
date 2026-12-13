/* DanceCompetition_Main: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/colors.h"
#include "constants/heap.h"
#include "contest.h"
#include "generated/fade_types.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_0223E838.h"
#include "overlay017/struct_ov17_0224DF54.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "unk_02094EDC.h"

extern int (*const Unk_ov17_02253050[13])(UnkStruct_ov17_0224DF54 *, UnkStruct_ov17_0223E838 *);

int DanceCompetition_Main(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov17_0224DF54 *v0 = ApplicationManager_Data(appMan);
    int v1;

    Contest_GetRNGNext(v0->unk_00);

    switch (*param1) {
    case 0:
        if (IsScreenFadeDone() == TRUE) {
            *param1 = 1;
        }
        break;
    case 1:
        if (sub_02094EDC(v0->unk_00) == TRUE) {
            v1 = Unk_ov17_02253050[v0->unk_1096](v0, &v0->unk_1B1C);

            if ((v1 == 1) || (v1 == 2)) {
                if (v1 == 1) {
                    v0->unk_1096++;
                } else {
                    v0->unk_1096 = v0->unk_1B1C.unk_02;
                }

                MI_CpuClear8(&v0->unk_1B1C, sizeof(UnkStruct_ov17_0223E838));
            } else if (v1 == 3) {
                *param1 = 2;
                MI_CpuClear8(&v0->unk_1B1C, sizeof(UnkStruct_ov17_0223E838));
                StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_UNK_30, FADE_TYPE_UNK_30, COLOR_BLACK, 6, 1, HEAP_ID_23);
                break;
            }
        }

        ov17_0224F35C(&v0->unk_109C);
        ov17_0224F3D8(&v0->unk_109C, v0);

        if (v0->unk_1B24 == 1) {
            *param1 = 2;
            MI_CpuClear8(&v0->unk_1B1C, sizeof(UnkStruct_ov17_0223E838));
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_UNK_30, FADE_TYPE_UNK_30, COLOR_BLACK, 6, 1, HEAP_ID_23);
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
