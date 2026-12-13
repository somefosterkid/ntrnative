#include "applications/capsule_menu/main.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/tv_broadcast.h"
#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/graphics.h"
#include "applications/capsule_menu/manager.h"
#include "applications/capsule_menu/placement.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "field/field_system.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "ball_seal_info.h"
#include "bg_window.h"
#include "field_task.h"
#include "field_transition.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_overlay.h"
#include "gx_layers.h"
#include "heap.h"
#include "mail.h"
#include "narc.h"
#include "overlay_manager.h"
#include "palette.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "system.h"
#include "touch_pad.h"
#include "touch_screen_actions.h"
#include "tv_segment.h"
#include "vram_transfer.h"

#include "constdata/const_020F64C0.h"

FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
FS_EXTERN_OVERLAY(capsule_menu);

typedef struct {
    int unk_00;
} UnkStruct_02097F38_sub1;

typedef struct {
    CapsuleAppManager *capsuleAppMan;
    UnkStruct_02097F38_sub1 *unk_04;
    CapsuleAppData *appData;
    PartyMenu *partyMenu;
    SaveData *saveData;
    int state;
} CapsuleMenuFieldTask;

int CapsuleMenu_Init(ApplicationManager *appMan, int *unused);
int CapsuleMenu_Main(ApplicationManager *appMan, int *field);
int CapsuleMenu_Exit(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate appManTemplate;

int CapsuleMenu_Init(ApplicationManager *appMan, int *unused);

int CapsuleMenu_Main(ApplicationManager *appMan, int *field);

int CapsuleMenu_Exit(ApplicationManager *appMan, int *unused);

Pokemon *CapsuleMenu_GetPokemonIndex(CapsuleAppData *appData, int index)
{
    int index_dupe = index;

    if (appData->partySize < index_dupe) {
        GF_ASSERT(FALSE);
        index_dupe = 0;
    }

    return appData->pokemon[index_dupe];
}

u8 CapsuleMenu_GetCapsuleIndex(CapsuleAppData *appData)
{
    return appData->capsuleIndex;
}

void CapsuleMenu_SetCapsuleIndex(CapsuleAppData *appData, u8 value)
{
    appData->capsuleIndex = value;
}

u8 CapsuleMenu_GetAction(CapsuleAppData *appData)
{
    return appData->action;
}

void CapsuleMenu_SetAction(CapsuleAppData *appData, u8 value)
{
    appData->action = value;
}

BOOL CapsuleMenu_FieldTaskCB(FieldTask *fieldTask)
{
    CapsuleMenuFieldTask *capsuleFieldTask = FieldTask_GetEnv(fieldTask);
    CapsuleAppData *appData = capsuleFieldTask->appData;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);

    switch (capsuleFieldTask->state) {
    case CAPSULE_MENU_INIT_STATE_ID:
        FieldTransition_FinishMap(fieldTask);
        appData->sealCase = SaveData_GetSealCase(capsuleFieldTask->saveData);
        CapsuleMenu_SetCapsuleIndex(appData, 0);

        {
            int i;
            appData->party = SaveData_GetParty(capsuleFieldTask->saveData);
            int partySize = Party_GetCurrentCount(appData->party);
            appData->partySize = partySize;

            for (i = 0; i < partySize; i++) {
                appData->pokemon[i] = Party_GetPokemonBySlotIndex(appData->party, i);
            }

            for (; i < MAX_PARTY_SIZE; i++) {
                appData->pokemon[i] = NULL;
            }
        }
        capsuleFieldTask->state = CAPSULE_MENU_RUN_APP_STATE_ID;
        break;
    case CAPSULE_MENU_RUN_APP_STATE_ID:
        FieldTask_RunApplication(fieldTask, &appManTemplate, appData);
        capsuleFieldTask->state = CAPSULE_MENU_SWITCH_ACTION_STATE_ID;
        break;
    case CAPSULE_MENU_SWITCH_ACTION_STATE_ID: {
        u8 action = CapsuleMenu_GetAction(capsuleFieldTask->appData);

        switch (action) {
        default:
            GF_ASSERT(FALSE);
        case CAPSULE_MENU_GO_TO_FIELD:
            capsuleFieldTask->state = CAPSULE_MENU_START_MAP_STATE_ID;
            break;

        case CAPSULE_MENU_GO_TO_PARTY_MENU:
            capsuleFieldTask->state = CAPSULE_MENU_PARTY_MENU_STATE_ID;
            break;
        }
    } break;
    case CAPSULE_MENU_PARTY_MENU_STATE_ID: {
        PartyMenu *partyMenu = capsuleFieldTask->partyMenu;

        partyMenu->party = appData->party;
        partyMenu->bag = SaveData_GetBag(capsuleFieldTask->saveData);
        partyMenu->mailbox = SaveData_GetMailbox(capsuleFieldTask->saveData);
        partyMenu->selectedMonSlot = 0;
        partyMenu->type = PARTY_MENU_TYPE_BASIC;
        partyMenu->mode = PARTY_MENU_MODE_BALL_SEAL;
        partyMenu->options = appData->options;

        FieldTask_RunApplication(fieldTask, &gPokemonPartyAppTemplate, partyMenu);
        capsuleFieldTask->state = CAPSULE_MENU_ATTACH_CAPSULE_STATE_ID;
    } break;
    case CAPSULE_MENU_ATTACH_CAPSULE_STATE_ID: {
        PartyMenu *partyMenu = capsuleFieldTask->partyMenu;
        int capsuleID = CapsuleMenu_GetCapsuleIndex(capsuleFieldTask->appData) + 1;

        if (partyMenu->selectedMonSlot != PARTY_MENU_SLOT_CANCEL) {
            Pokemon *pokemon = CapsuleMenu_GetPokemonIndex(capsuleFieldTask->appData, partyMenu->selectedMonSlot);

            Pokemon_SetValue(pokemon, 0xa1, (u8 *)&capsuleID);
            Pokemon_SetValue(pokemon, 0xaa, SealCase_GetCapsuleById(appData->sealCase, capsuleID - 1));

            BallCapsule *capsule = SealCase_GetCapsuleById(appData->sealCase, capsuleID - 1);
            BallSeal *seal = BallCapsule_GetBallSeals(capsule, 0);
            int sealType = BallSeal_GetSealType(seal);
            int sealIndex = CapsuleMenu_GetSealNameIndex(sealType);
            TVBroadcast *broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);

            TVSegment_Save_SealClubShow(broadcast, pokemon, sealIndex);
        }
    }
        capsuleFieldTask->state = CAPSULE_MENU_RUN_APP_STATE_ID;
        break;
    case CAPSULE_MENU_START_MAP_STATE_ID:
        FieldTransition_StartMap(fieldTask);
        capsuleFieldTask->state = CAPSULE_MENU_FREE_STATE_ID;
        break;
    case CAPSULE_MENU_FREE_STATE_ID:
        Heap_Free(capsuleFieldTask->partyMenu);
        Heap_Free(capsuleFieldTask->appData);
        Heap_Free(capsuleFieldTask);
        return 1;
    }

    return 0;
}

void CapsuleMenu_StartFieldTask(FieldTask *task, SaveData *saveData)
{
    CapsuleMenuFieldTask *capsuleFieldTask = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(CapsuleMenuFieldTask));

    memset(capsuleFieldTask, 0, sizeof(CapsuleMenuFieldTask));
    capsuleFieldTask->saveData = saveData;
    capsuleFieldTask->appData = Heap_Alloc(HEAP_ID_FIELD2, sizeof(CapsuleAppData));
    memset(capsuleFieldTask->appData, 0, sizeof(CapsuleAppData));
    capsuleFieldTask->appData->options = SaveData_GetOptions(saveData);
    capsuleFieldTask->appData->saveData = saveData;
    capsuleFieldTask->partyMenu = Heap_Alloc(HEAP_ID_FIELD2, sizeof(PartyMenu));
    memset(capsuleFieldTask->partyMenu, 0, sizeof(PartyMenu));

    FieldTask_InitCall(task, CapsuleMenu_FieldTaskCB, capsuleFieldTask);
}

typedef struct {
    u16 memberIdx;
    u8 nameIndex;
    u8 unused;
    u8 particleIndex;
    u8 isAlphabetSeal;
    u16 price;
    u8 nonAlphabetIndex; // index, ignores alphabet seals in the count
} SealTypeValues;

extern const SealTypeValues sealTypeValues[SEAL_ID_MAX];

int CapsuleMenu_GetSealMemberIdx(u8 index)
{
    GF_ASSERT(index < (sizeof(sealTypeValues)));
    return sealTypeValues[index].memberIdx;
}

int CapsuleMenu_GetSealNameIndex(u8 index)
{
    GF_ASSERT(index < (sizeof(sealTypeValues)));
    return sealTypeValues[index].nameIndex;
}

int CapsuleMenu_GetSealParticleIndex(u8 index)
{
    GF_ASSERT(index < (sizeof(sealTypeValues)));
    return sealTypeValues[index].particleIndex;
}

int CapsuleMenu_IsAlphabetSeal(u8 index)
{
    GF_ASSERT(index < (sizeof(sealTypeValues)));
    return sealTypeValues[index].isAlphabetSeal;
}

int CapsuleMenu_GetSealPrice(u8 index)
{
    GF_ASSERT(index < (sizeof(sealTypeValues)));
    return sealTypeValues[index].price;
}

int CapsuleMenu_GetSealNonAlphabetIndex(u8 index)
{
    GF_ASSERT(index < (sizeof(sealTypeValues)));
    return sealTypeValues[index].nonAlphabetIndex;
}
