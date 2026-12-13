#include <nitro.h>

#include "overworld_anim_manager.h"
#include "sound_playback.h"

typedef struct UnkStruct_ov05_021E79A8_2 UnkStruct_ov05_021E79A8_2;
typedef struct UnkStruct_ov05_021E79A8_3 UnkStruct_ov05_021E79A8_3;

typedef struct UnkStruct_ov05_021E79A8_1 {
    int unk_00;
    UnkStruct_ov05_021E79A8_3 *unk_04;
    UnkStruct_ov05_021E79A8_2 *unk_08;
    int unk_0C;
} UnkStruct_ov05_021E79A8_1;

typedef struct UnkStruct_ov05_021E79A8 {
    u8 unk_00[0x24];
    VecFx32 unk_24;
    UnkStruct_ov05_021E79A8_1 unk_30;
    void *unk_40;
} UnkStruct_ov05_021E79A8;

void ov05_021E7954(UnkStruct_ov05_021E79A8_2 *param0, int param1);
void *ov05_021E797C(UnkStruct_ov05_021E79A8_3 *param0, int param1, const VecFx32 *param2);
void ov05_021E77F0(UnkStruct_ov05_021E79A8_2 *param0, int param1);

int ov05_021E79A8(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_ov05_021E79A8 *v1;
    const UnkStruct_ov05_021E79A8_1 *v2;

    v1 = param1;
    v2 = OverworldAnimManager_GetUserData(param0);
    v1->unk_30 = *v2;
    v1->unk_24.y = FX32_ONE * 6;

    ov05_021E7954(v1->unk_30.unk_08, v1->unk_30.unk_00);
    OverworldAnimManager_GetPosition(param0, &v0);

    v1->unk_40 = ov05_021E797C(v1->unk_30.unk_04, v1->unk_30.unk_00, &v0);
    ov05_021E77F0(v1->unk_30.unk_08, v1->unk_30.unk_00);

    if (OverworldAnimManager_GetUserInt(param0) == 1) {
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
    }

    return 1;
}
