#include <nitro.h>
#include "res/sound/pl_sound_data.naix"
#include "heap.h"
#include "generated/pokemon_data_params.h"
#include "sys_task.h"
#include "sound_playback.h"
#include "sys_task_manager.h"
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_02242D3C.h"
#include "../notwin/ov12_02244320.h"

void SysTask_Destroy(void *task);

void sub_02069FB0(void *chatotCry, u32 param1, u16 species, s32 param3, s32 volume, u32 param5, enum HeapID heapID);
void ov12_02240FB0(void *param0, void *param1, void *param2, int param3);
void ov12_02242CB0(UnkStruct_ov12_02242D3C *param0);
void ov12_0224324C(UnkStruct_ov12_02242D3C *param0, int param1, u8 *param2);
void ov12_022433CC(UnkStruct_ov12_02242D3C *param0, u8 param1, int param2, u8 *param3);

/* Platinum ov17_0225266C (D/P: cry without form) */
void ov12_02244320(SysTask *param0, void *param1)
{
    UnkStruct_ov12_02244320 *v0 = param1;

    switch (v0->unk_10) {
    case 0:
        ov12_02242CB0(v0->unk_00);
        ov12_0224324C(v0->unk_00, 0, &v0->unk_12);
        Sound_PlayBGM(SEQ_CO_FANFA_sseq);
        Sound_PlayEffect(SEQ_SE_DP_CON_007_sseq);
        v0->unk_10++;
        break;
    case 1:
        if (v0->unk_12 == 1) {
            v0->unk_10++;
        }
        break;
    case 2:
        ov12_022433CC(v0->unk_00, v0->winningContestantID, 0, &v0->unk_13);
        v0->unk_10++;
        break;
    case 3:
        if (v0->unk_13 == 1) {
            v0->unk_10++;
        }
        break;
    case 4: {
        int species = Pokemon_GetValue(v0->unk_00->unk_10.unk_00->unk_00[v0->winningContestantID], MON_DATA_SPECIES, NULL);
        sub_02069FB0(v0->unk_00->unk_00->chatotCry[v0->winningContestantID], 0, species, 0, 127, 0, HEAP_ID_24);
    }
        v0->unk_10++;
        break;
    case 5:
        if (Sound_IsPokemonCryPlaying() == FALSE) {
            v0->unk_10++;
        }
        break;
    case 6:
        v0->unk_14++;

        if (v0->unk_14 > 60) {
            v0->unk_14 = 0;
            v0->unk_10++;
        }
        break;
    default:
        ov12_02240FB0(v0->unk_0C, &v0->unk_04, NULL, 0);
        Heap_Free(v0);
        SysTask_Destroy(param0);
        return;
    }
}
