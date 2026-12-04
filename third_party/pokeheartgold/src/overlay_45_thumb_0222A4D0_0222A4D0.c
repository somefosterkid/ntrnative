#include "global.h"

#include "sound_02004A44.h"
#include "overlay_45_wifi_plaza_api.h"

void ov45_0222BC84(const UnkStruct_ov66_0222FB64 *param0);

void ov45_0222A4D0(const WiFiPlazaSystem *param0) {
    if ((param0->unk_1FC.unk_00_4 == 1) && (param0->unk_1FC.unk_0A <= 0)) {
        Sound_SetSceneAndPlayBGM(0x15U, 0x481U, 0);
        ov45_0222BC84(&param0->unk_1FC);
        return;
    }
    Sound_SetSceneAndPlayBGM(0x15U, 0x47FU, 0);
    ov45_0222BC84(&param0->unk_1FC);
}
