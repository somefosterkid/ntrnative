/* ov83_0223976C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "main_menu/ov97_02238534.h"
#include "nitro/os/ARM9/cache.h"
#include "nitro/wm/common/wm.h"

#include "../notwin/ov83_0223976C.h"

extern UnkStruct_ov83_0223976C_2 ov83_0223CAD4;
extern const char ov83_0223B818[];
void ov83_022395D0(int errcode);
void ov83_02239580(int state);
BOOL ov83_022398A4(void);
BOOL ov83_02239670(void);
void ov83_02239B00(void *gameInfo);
BOOL ov83_02239B80(void *gameInfo);

void ov83_0223976C(WMstartScanCallback *v0)
{
    if (v0->errcode != WM_ERRCODE_SUCCESS) {
        ov83_022395D0(v0->errcode);
        ov83_02239580(9);

        if (ov83_0223CAD4.unk_00->unk_117C != NULL) {
            ov83_0223CAD4.unk_00->unk_117C(4);
        }

        return;
    }

    if (ov83_0223CAD4.unk_00->unk_1150 != 2) {
        if (!ov83_022398A4()) {
            ov83_02239580(9);

            if (ov83_0223CAD4.unk_00->unk_117C != NULL) {
                ov83_0223CAD4.unk_00->unk_117C(4);
            }
        }

        return;
    }

    switch (v0->state) {
    case WM_STATECODE_SCAN_START:
        return;
    case WM_STATECODE_PARENT_NOT_FOUND:
        break;
    case WM_STATECODE_PARENT_FOUND:
        DC_InvalidateRange(ov83_0223CAD4.unk_00->unk_0F00, sizeof(WMbssDesc));

        if ((v0->gameInfoLength < 8) || (v0->gameInfo.ggid != 0x400318)) {
            if (ov83_0223CAD4.unk_04) {
                ov83_0223CAD4.unk_04(ov83_0223B818, v0->gameInfo.ggid, 0x400318);
            }
            break;
        }

        ov83_0223CAD4.unk_00->unk_116C = v0->linkLevel;

        if (ov83_0223CAD4.unk_00->unk_1158 == 2) {
            int i;

            ov83_02239B00(&v0->gameInfo.userGameInfo[0]);

            for (i = 0; i < 6; i++) {
                ov83_0223CAD4.unk_00->unk_1170[i] = v0->macAddress[i];
            }

            ov83_0223CAD4.unk_00->unk_1176 = (u16)(ov83_0223CAD4.unk_00->unk_1176 - 16 + 1);

            if (ov83_0223CAD4.unk_00->unk_117C != NULL) {
                ov83_0223CAD4.unk_00->unk_117C(1);
            }
        }

        if (ov83_02239B80(&v0->gameInfo.userGameInfo[0])) {
            ov83_0223CAD4.unk_00->unk_1158 = 4;
            ov97_022389C8();

            return;
        }
        break;
    }

    if (!ov83_02239670()) {
        ov83_02239580(9);

        if (ov83_0223CAD4.unk_00->unk_117C != NULL) {
            ov83_0223CAD4.unk_00->unk_117C(4);
        }
    }
}
