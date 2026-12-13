/* ov51_02255690: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "field/field_system.h"
#include "heap.h"
#include "inlines.h"
#include "mail.h"
#include "trainer_info.h"
#include "union_room.h"

#include "../notwin/ov51_02255690.h"

UnkStruct_ov51_02255690_2 *sub_0202EF18(int param0);
extern UnkStruct_ov51_02255690_4 ov51_02255800;
int ov51_022555C0(UnkStruct_ov51_02255690_3 *param0, EasyChatSentence *param1, int param2);
void ov51_02255640(UnkStruct_ov51_02255690_3 *param0, TrainerInfo *param1, EasyChatSentence *param2, u32 param3);

void ov51_02255690(UnkStruct_ov51_02255690_3 *param0)
{
    int v0;
    UnkStruct_ov51_02255690_2 *v2;
    UnkStruct_ov51_02255690_1 *v3;
    EasyChatSentence *v4;
    TrainerInfo *v5;

    if (!sub_0204646C(param0->unk_0C)) {
        v5 = PlayerProfile_New(HEAP_ID_FIELD1);
        for (v0 = 0; v0 < 16; v0++) {
            v2 = sub_0202EF18(v0);
            if (v2 != NULL) {
                v3 = &v2->unk_50;
                v4 = (EasyChatSentence *)v3->unk_08;
                ov51_02255800.unk_04 = v3;
                ov51_02255800.unk_00 = v4;
                PlayerProfile_Copy((TrainerInfo *)v3->unk_10, v5);
                if (ov51_022555C0(param0, v4, v3->unk_00)) {
                    ov51_02255640(param0, v5, v4, v3->unk_00);
                }
            }
        }
        v4 = UnionRoom_TakePendingSentence(param0->unk_08);
        if (v4 != NULL) {
            ov51_02255640(param0, param0->unk_10, v4, PlayerProfile_GetTrainerID(param0->unk_10));
        }
        Heap_Free(v5);
    }
}
