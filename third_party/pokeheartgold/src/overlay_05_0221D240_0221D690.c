#include "global.h"

#include "unk_02013534.h"
#include "overlay_05_unk_struct_ov10_0221_fb28_t.h"
#include "battle/trainer_intro_data.h"

void ov05_0221D690(UnkStruct_ov10_0221FB28 *arg0);

void ov05_0221D690(UnkStruct_ov10_0221FB28 *arg0) {
    u32 i;

    if (arg0->trainerIntroData->mode != 0) {
        for (i = 0; i < 4U; i++) {
            FontOAM_Delete(arg0->unk_B48[i]);
        }
        sub_020135AC(arg0->unk_B44);
    }
}
