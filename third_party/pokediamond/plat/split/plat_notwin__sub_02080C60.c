/* sub_02080C60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "constants/heap.h"
#include "contest.h"
#include "field/field_system.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "global/assert.h"
#include "heap.h"
#include "overlay_manager.h"
#include "party.h"
#include "save_player.h"
#include "string_gf.h"
#include "struct_defs/contest_player_mon_dto.h"
#include "struct_defs/pokemon.h"
#include "trainer_info.h"
#include "unk_020298BC.h"
#include "unk_020363E8.h"

#include "../notwin/sub_02080C60.h"

extern const ApplicationManagerTemplate VisualCompetitionAppTemplate;
extern const ApplicationManagerTemplate VisualCompetitionScoringAppTemplate;
extern const ApplicationManagerTemplate DanceCompetitionAppTemplate;
extern const ApplicationManagerTemplate ActingCompetitionAppTemplate;
void Contest_GetVisualCompetitionAppArgs(Contest *contest);
void Contest_VisualCompetitionAppArgsFree(Contest *contest);
BOOL Contest_IsCommTaskDoneInternal(Contest *contest);
void sub_020944E8(Contest *contest);

BOOL sub_02080C60(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    UnkStruct_sub_02080C60 *taskEnv = FieldTask_GetEnv(fieldTask);

    switch (taskEnv->state) {
    case 0:
        FieldTransition_FinishMap(fieldTask);
        taskEnv->state++;
        break;
    case 1: {
        Pokemon *mon = Party_GetPokemonBySlotIndex(SaveData_GetParty(fieldSystem->saveData), 0);
        TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(FieldSystem_GetSaveData(fieldSystem));
        String *trainerName = TrainerInfo_NameNewString(trainerInfo, HEAP_ID_FIELD2);
        PlayerMonContestDTO playerMonContestDTO;

        playerMonContestDTO.contestType = 0;
        playerMonContestDTO.contestRank = 0;
        playerMonContestDTO.competitionType = 2;
        playerMonContestDTO.mon = mon;
        playerMonContestDTO.trainerName = trainerName;
        playerMonContestDTO.trainerInfo = trainerInfo;
        playerMonContestDTO.imageClips = SaveData_GetImageClips(fieldSystem->saveData);
        playerMonContestDTO.options = SaveData_GetOptions(fieldSystem->saveData);
        taskEnv->contest = Contest_Init(&playerMonContestDTO);
        String_Free(trainerName);
        Contest_SetUpLinkContest(taskEnv->contest);
        taskEnv->state++;
    } break;
    case 2:
        if (Contest_IsCommTaskDone(taskEnv->contest) == TRUE) {
            taskEnv->state++;
        }
        break;
    case 3:
        CommTiming_StartSync(1);
        taskEnv->state++;
        break;
    case 4:
        if (CommTiming_IsSyncState(1) == TRUE) {
            taskEnv->state++;
        }
        break;
    case 5:
        Contest_GetVisualCompetitionAppArgs(taskEnv->contest);
        FieldTask_RunApplication(fieldTask, &VisualCompetitionAppTemplate, taskEnv->contest->visualCompetitionAppArgs);
        taskEnv->state++;
        break;
    case 6:
        Contest_VisualCompetitionAppArgsFree(taskEnv->contest);
        sub_020944E8(taskEnv->contest);
        taskEnv->state++;
        break;
    case 7:
        if (Contest_IsCommTaskDoneInternal(taskEnv->contest) == TRUE) {
            taskEnv->state++;
        }
        break;
    case 8:
        FieldTask_RunApplication(fieldTask, &VisualCompetitionScoringAppTemplate, taskEnv->contest);
        taskEnv->state++;
        break;
    case 9:
        FieldTask_RunApplication(fieldTask, &DanceCompetitionAppTemplate, taskEnv->contest);
        taskEnv->state++;
        break;
    case 10:
        FieldTask_RunApplication(fieldTask, &ActingCompetitionAppTemplate, taskEnv->contest);
        taskEnv->state++;
        break;
    case 11:
        Contest_Free(taskEnv->contest);
        taskEnv->state++;
        break;
    case 12:
        taskEnv->state++;
        break;
    case 13:
        FieldTransition_StartMap(fieldTask);
        taskEnv->state++;
        break;
    default:
        GF_ASSERT(FALSE);
    case 14:
        Heap_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}
