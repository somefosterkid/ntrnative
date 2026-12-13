/* Traps_EnableTrapGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"
#include "overlay005/ov5_021EAFA4.h"

#include "../notwin/ov18_0223E958.h"

s32 Traps_LoadCurrentPlayerPlacedTraps(void);
s32 Traps_InitRadarSpriteResources(void);
extern UnkStruct_ov18_0223EA44 ov18_022513A0;

void Traps_EnableTrapGraphics(void) {
    ov18_022513A0.unk_04->unk_40->unk_88 = ov5_021EB0C8(ov18_022513A0.unk_04->unk_40->unk_20);
    ov18_022513A0.unk_04->unk_B46 = 0;
    Traps_LoadCurrentPlayerPlacedTraps();
    Traps_InitRadarSpriteResources();
}
