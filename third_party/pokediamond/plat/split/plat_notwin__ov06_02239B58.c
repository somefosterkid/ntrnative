/* ov06_02239B58: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_02239B58.h"
#include "constants/heap.h"
#include "field/field_system.h"
#include "overlay006/ov6_0223E140.h"
#include "overlay006/struct_ov6_02240C44_decl.h"

#include "field/field_system.h"
#include "overlay006/ov6_0223E140.h"
#include "notwin/ov06_02239B58.h"
void ov06_022396A0(void *param0, FieldSystem *fieldSystem, int param2, int param3);
void ov06_022396BC(void *param0);
int ov06_02239728(void *param0);
void ov06_02239714(void *param0);
void ov06_022398D8(FieldSystem *fieldSystem, u32 param1, BOOL param2);
UnkStruct_ov6_02240C44 *ov06_0223B828(enum HeapID heapID, FieldSystem *fieldSystem);
void ov06_02239D18(UnkStruct_ov06_02239D18 *param0, void *param1, void *param2, void *param3);
BOOL ov06_02239D2C(UnkStruct_ov06_02239D18 *param0);
void ov06_02239E60(UnkStruct_ov06_02239E60 *param0, void *param1);
BOOL ov06_02239E6C(UnkStruct_ov06_02239E60 *param0);
void ov06_0223A6DC(void *param0);

void ov06_02239B58(void *unused, FieldSystem *fieldSystem, UnkStruct_ov06_02239B58 *state)
{
    BOOL r5, r6;

    switch (state->state) {
    case 0:
        ov06_022396A0(state->unk_08, fieldSystem, 8, 8);
        state->state++;
        break;
    case 1:
        ov06_022396BC(state->unk_08);

        if (ov06_02239728(state->unk_08) == 2) {
            state->state++;
        }
        break;
    case 2:
        ov6_022401D0(state->unk_44, 5);
        state->counter = 240;
        state->state++;
        break;
    case 3:
        state->counter--;

        if (state->counter < 0) {
            ov06_02239D18(&state->unk_54, state->unk_48, state->unk_4C, fieldSystem->camera);
            state->state++;
        }
        break;
    case 4:
        r5 = ov06_02239D2C(&state->unk_54);
        r6 = ov6_02240214(state->unk_44);

        if (r5 == 1 && r6 == 1) {
            ov06_02239E60(&state->unk_68, state->unk_4C);
            state->state++;
        }
        break;
    case 5:
        r6 = ov06_02239E6C(&state->unk_68);

        if (state->unk_68.unk_00 == 3 && ov6_02240060(state->unk_68.unk_08) == 13) {
            state->unk_50 = ov06_0223B828(4, fieldSystem);
        }

        if (r6 == 1) {
            state->state++;
        }
        break;
    case 6:
        ov06_02239714(state->unk_08);
        state->state++;
        break;
    case 7:
        ov06_022396BC(state->unk_08);

        if (ov06_02239728(state->unk_08) == 5) {
            state->state++;
        }
        break;
    case 8:
        ov6_02240C44(state->unk_50, 5);
        state->counter = 72;
        state->state++;
        break;
    case 9:
        state->counter--;

        if (state->counter <= 0) {
            ov06_022398D8(fieldSystem, 5, TRUE);
            state->state++;
        }
    case 10:
        if (ov6_02240C7C(state->unk_50) == TRUE) {
            ov06_022398D8(fieldSystem, 5, FALSE);
            state->state++;
        }
        break;
    case 11:
        break;
    }

    ov6_02240228(state->unk_44);
    ov6_0223FE9C(state->unk_48);
    ov06_0223A6DC(state->unk_4C);
}
