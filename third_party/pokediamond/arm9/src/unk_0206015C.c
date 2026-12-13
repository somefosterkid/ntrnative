#include "unk_0206015C.h"

#include "global.h"

#include "constants/sndseq.h"

#include "heap.h"
#include "main.h"
#include "map_object.h"
#include "save_vars_flags.h"
#include "unk_020051F4.h"
#include "unk_0204AF24.h"

/*  Note to future reader, there might be some errors
    in the return type / parameters. They are right for this code
    but they might not be for every code, please do not blindly
    trust these prototypes if you are decompiling these functions. */
extern struct GreatMarshLookoutSpriteManager *GreatMarshLookout_AllocSpriteManager(enum HeapID);
extern void GreatMarshLookout_FreeSpriteManager(struct GreatMarshLookoutSpriteManager *);
extern void GreatMarshLookout_CreateMonSprite(struct GreatMarshLookoutSpriteManager *, int);
extern void GreatMarshLookout_ShowMonSprite(struct GreatMarshLookoutSpriteManager *);
extern void GreatMarshLookout_StopShowingMonSprite(struct GreatMarshLookoutSpriteManager *);
extern BOOL GreateMarshLookout_IsSpriteTaskFinished(struct GreatMarshLookoutSpriteManager *);
extern void GreatMarshLookout_FreeSpriteResources(struct GreatMarshLookoutSpriteManager *);
extern int GreatMarshBinoculars_GetMonSpecies(struct FieldSystem *fieldSystem);
extern struct GreatMarshBinoculars *GreatMarshBinoculars_InitData(enum HeapID, struct FieldSystem *);
extern void GreatMarshBinoculars_FreeData(struct GreatMarshBinoculars *);
extern void GreatMarshBinoculars_SetNextLocationWithCoords(u8, struct GreatMarshBinoculars *);
extern struct Location *GreatMarshBinoculars_GetLocation(struct GreatMarshBinoculars *);

extern void FieldTask_ChangeMapByLocation(struct FieldTask *taskManager, struct Location *);
extern void sub_0204C1B4(struct FieldTask *taskManager, u32, u32, u32, u32, u32, u32, u32);
extern void sub_0205F1C4(struct SaveVarsFlags *);
extern void sub_0205F1D4(struct SaveVarsFlags *);
extern void FieldSystem_SetTemporaryMapChange(struct FieldSystem *, u32);

void CallTask_UseGreatMarshBinoculars(struct FieldSystem *fieldSystem) {
    struct UnkStruct_0206015C *unkStruct = Heap_AllocAtEnd(HEAP_ID_FIELD, sizeof(struct UnkStruct_0206015C));
    unkStruct->unk0 = GreatMarshLookout_AllocSpriteManager(HEAP_ID_FIELD);
    unkStruct->unk4 = GreatMarshBinoculars_InitData(HEAP_ID_FIELD, fieldSystem);
    unkStruct->unkC = 0;
    unkStruct->unkD = 0;

    TaskManager_Call(fieldSystem->task, Task_UseGreatMarshBinoculars, (u32 *)unkStruct);
}

BOOL Task_UseGreatMarshBinoculars(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    struct UnkStruct_0204652C *unkStruct1 = (struct UnkStruct_0204652C *)TaskManager_GetEnvironment(taskManager);

    switch (unkStruct1->action) {
    case 0:
        FieldSystem_SetTemporaryMapChange(fieldSystem, 1);
        GreatMarshBinoculars_SetNextLocationWithCoords(unkStruct1->unkD, unkStruct1->unk4);
        unkStruct1->unk8 = GreatMarshBinoculars_GetLocation(unkStruct1->unk4);
        CallTask_FadeToBlack(taskManager);
        unkStruct1->action = 1;
        break;

    case 1:
        FieldTransition_FinishMap(taskManager);
        unkStruct1->action = 2;
        break;

    case 2:
        struct SaveVarsFlags *scrState = Save_VarsFlags_Get(fieldSystem->saveData);
        u8 unkD = unkStruct1->unkD;
        if (unkD == 0) {
            sub_0205F1C4(scrState);
        } else if (unkD == 5) {
            sub_0205F1D4(scrState);
        }
        FieldTask_ChangeMapByLocation(taskManager, unkStruct1->unk8);
        unkStruct1->action = 3;
        break;

    case 3:
        CallTask_RestoreOverworld(taskManager);
        unkStruct1->action = 4;
        break;

    case 4:
        LocalMapObject *playerObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        unkStruct1->unkD += 1;
        if (unkStruct1->unkD <= 5) {
            int unkAddr = GreatMarshBinoculars_GetMonSpecies(fieldSystem);
            MapObject_SetVisible(playerObject, TRUE);
            GreatMarshLookout_CreateMonSprite(unkStruct1->unk0, unkAddr);
            GreatMarshLookout_ShowMonSprite(unkStruct1->unk0);
            unkStruct1->unkE = 0;
            PlaySE(SEQ_SE_DP_KASYA);
            sub_0204C1B4(taskManager, 0x3, 0x11, 0x0000FFFF, 0, 6, 1, 0xb);
            unkStruct1->action = 5;
        } else {
            MapObject_SetVisible(playerObject, FALSE);
            CallTask_FadeFromBlack(taskManager);
            unkStruct1->action = 8;
        }
        break;

    case 5:
        unkStruct1->unkE += 1;
        if (unkStruct1->unkE < 0x3c && !(gSystem.newKeys & 1)) {
            break;
        }

        GreatMarshBinoculars_SetNextLocationWithCoords(unkStruct1->unkD, unkStruct1->unk4);
        unkStruct1->unk8 = GreatMarshBinoculars_GetLocation(unkStruct1->unk4);

        PlaySE(SEQ_SE_DP_KASYA);
        sub_0204C1B4(taskManager, 0x3, 0x10, 0x0000FFFF, 0, 6, 1, 0xb);
        unkStruct1->action = 6;
        break;

    case 6:
        GreatMarshLookout_StopShowingMonSprite(unkStruct1->unk0);
        unkStruct1->action = 7;
        break;

    case 7:
        if (GreateMarshLookout_IsSpriteTaskFinished(unkStruct1->unk0)) {
            GreatMarshLookout_FreeSpriteResources(unkStruct1->unk0);
            unkStruct1->action = 1;
        }
        break;

    case 8:
        FieldSystem_SetTemporaryMapChange(fieldSystem, 0);
        GreatMarshBinoculars_FreeData(unkStruct1->unk4);
        GreatMarshLookout_FreeSpriteManager(unkStruct1->unk0);
        Heap_Free(unkStruct1);
        return TRUE;

    default:
        break;
    }
    return FALSE;
}
