/* CommManUnderground_InitUnderground: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "field/field_system_decl.h"
#include "field_comm_manager.h"
#include "field_system.h"
#include "heap.h"
#include "savedata.h"
#include "system_flags.h"
#include "vars_flags.h"

#include "../notwin/sub_0204FC5C.h"

VarsFlags *Save_VarsFlags_Get(SaveData *saveData);

void sub_02031824(SaveData *saveData);
s32 sub_02031924(void);
extern UnkStruct_sub_0204FC5C *sFieldCommMan;

void CommManUnderground_InitUnderground(FieldSystem *arg0) {
    if (sFieldCommMan == NULL) {
        sub_02031824(FieldSystem_GetSaveData(arg0));
        FieldCommManager_Init(arg0);
        Heap_Create(HEAP_ID_MAIN, HEAP_ID_33, 0xE800U);
        if (SystemFlag_CheckHasSeenUndergroundRoarkIntro(Save_VarsFlags_Get(sFieldCommMan->unk_18->unk_0C)) == 0) {
            sub_02031924();
        }
    }
}
