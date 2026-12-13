/* StartMenu_OpenPokedex: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_main.h"
#include "field/field_system.h"
#include "field_task.h"
#include "generated/hidden_locations.h"
#include "heap.h"
#include "pokedex.h"
#include "save_player.h"
#include "system_vars.h"
#include "trainer_info.h"
#include "unk_020559DC.h"
#include "vars_flags.h"

#include "../notwin/sub_02035D34.h"

extern s32 StartMenu_ExitPokedex;
VarsFlags *Save_VarsFlags_Get(SaveData *saveData);
void *TaskManager_GetEnvironment(FieldTask *task);
FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);
BOOL sub_02038690(FieldSystem *fieldSystem, PokedexOverlayArgs *args);

s32 StartMenu_OpenPokedex(FieldTask *arg0) {
    TrainerInfo *sp4;
    Pokedex *sp0;
    FieldSystem *temp_r5;
    Pokedex *temp_r0;
    PokedexOverlayArgs *temp_r4;
    TrainerInfo *temp_r0_2;
    VarsFlags *temp_r7;
    UnkStruct_StartMenu_OpenPokedex *temp_r6;

    temp_r5 = TaskManager_GetFieldSystem(arg0);
    temp_r6 = TaskManager_GetEnvironment(arg0);
    temp_r4 = Heap_Alloc(0xBU, 0x20U);
    temp_r0 = SaveData_GetPokedex(temp_r5->saveData);
    sp0 = temp_r0;
    temp_r0_2 = SaveData_GetTrainerInfo(temp_r5->saveData);
    sp4 = temp_r0_2;
    temp_r7 = Save_VarsFlags_Get(temp_r5->saveData);
    temp_r4->pokedex = temp_r0;
    temp_r4->trainerInfo = temp_r0_2;
    temp_r4->timeOfDay = FieldSystem_GetTimeOfDay(temp_r5);
    temp_r4->fullmoonIslandVisible = SystemVars_CheckHiddenLocation(temp_r7, HIDDEN_LOCATION_FULLMOON_ISLAND);
    temp_r4->newmoonIslandVisible = SystemVars_CheckHiddenLocation(temp_r7, HIDDEN_LOCATION_NEWMOON_ISLAND);
    temp_r4->springPathVisible = SystemVars_CheckHiddenLocation(temp_r7, HIDDEN_LOCATION_SPRING_PATH);
    temp_r4->seabreakPathVisible = SystemVars_CheckHiddenLocation(temp_r7, HIDDEN_LOCATION_SEABREAK_PATH);
    temp_r4->pokedexMemory = temp_r5->unk_B0;
    sub_02038690(temp_r5, temp_r4);
    temp_r6->unk_1F8 = temp_r4;
    temp_r6->unk_1C8 = &StartMenu_ExitPokedex;
    return 0;
}
