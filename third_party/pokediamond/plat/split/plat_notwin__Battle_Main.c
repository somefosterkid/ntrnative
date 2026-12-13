/* Battle_Main: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "comm_manager.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "evolution.h"
#include "field_battle_data_transfer.h"
#include "game_overlay.h"
#include "game_records.h"
#include "generated/game_records.h"
#include "heap.h"
#include "nitro/fs/overlay.h"
#include "overlay_manager.h"
#include "party.h"
#include "struct_defs/pokemon.h"
#include "unk_020363E8.h"
#include "unk_02038F8C.h"

#include "struct_decls/battle_system.h"
#include "battle/battle_controller.h"
#include "battle/battle_main.h"
#include "field_battle_data_transfer.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "constants/communication/comm_error.h"
#include "generated/game_records.h"
#include "game_overlay.h"
#include "heap.h"
#include "evolution.h"
#include "party.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"
#include "unk_02038F8C.h"
#include "overlay_manager.h"
FS_EXTERN_OVERLAY(overlay10);
FS_EXTERN_OVERLAY(overlay11);
FS_EXTERN_OVERLAY(battle_anim);
enum BattleState {
    BATTLE_STATE_CREATE_HEAP,
    BATTLE_STATE_INIT_LINK_COMM,
    BATTLE_STATE_WAIT_LINK_COMM,
    BATTLE_STATE_INIT_PARTNER_INTRO,
    BATTLE_STATE_WAIT_PARTNER_INTRO,
    BATTLE_STATE_INIT_TRAINER_INTRO,
    BATTLE_STATE_WAIT_TRAINER_INTRO,
    BATTLE_STATE_SYNC_BATTLE_START,
    BATTLE_STATE_INIT_GRAPHICS,
    BATTLE_STATE_MAIN,
    BATTLE_STATE_HANDLE_BATTLE_RESULT,
    BATTLE_STATE_LINK_BATTLE_END,
    BATTLE_STATE_LINK_BATTLE_FINISH,
    BATTLE_STATE_CHECK_EVOLUTION,
    BATTLE_STATE_WAIT_FOR_EVOLUTION,
    BATTLE_STATE_FINISH,
};
void BattleMain_InitGraphics(ApplicationManager *appMan);
int BattleMain_ExecuteBattlerCommands(ApplicationManager *appMan);
void BattleMain_CopyBattleSysToDTOAndFree(ApplicationManager *appMan);
BOOL BattleMain_InitPartnerIntro(ApplicationManager *appMan);
BOOL BattleMain_WaitPartnerIntro(ApplicationManager *appMan);
BOOL BattleMain_InitTrainerIntro(ApplicationManager *appMan);
BOOL BattleMain_WaitTrainerIntro(ApplicationManager *appMan);
BOOL BattleMain_HandleLinkBattleResult(ApplicationManager *appMan);
BOOL BattleMain_WaitLinkBattleEnd(ApplicationManager *appMan);
void BattleMain_InitLinkCommScreen(ApplicationManager *appMan, FieldBattleDTO *dto);
BOOL BattleMain_HandleLinkCommHandshake(ApplicationManager *appMan);
void BattleMain_FreeeLinkCommScreen(ApplicationManager *appMan);
BOOL Battle_Main(ApplicationManager *appMan, int *state);

BOOL Battle_Main(ApplicationManager *appMan, int *state)
{
    FieldBattleDTO *dto = ApplicationManager_Args(appMan);

    switch (*state) {
    case BATTLE_STATE_CREATE_HEAP:
        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_BATTLE, 0xB0000);

        if (dto->battleType & BATTLE_TYPE_LINK) {
            *state = BATTLE_STATE_INIT_LINK_COMM;
        } else {
            *state = BATTLE_STATE_INIT_PARTNER_INTRO;
        }
        break;
    case BATTLE_STATE_INIT_LINK_COMM:
        BattleMain_InitLinkCommScreen(appMan, dto);
        WiFiHistory_FlagGeonetLinkInfo(dto->wiFiHistory);

        if (!CommManager_IsConnectedToWifi()) {
            GameRecords_IncrementRecordValue(dto->records, RECORD_UNK_020);
        } else {
            GameRecords_IncrementRecordValue(dto->records, RECORD_UNK_025);
        }
        *state = BATTLE_STATE_WAIT_LINK_COMM;
        break;
    case BATTLE_STATE_WAIT_LINK_COMM:
        if (BattleMain_HandleLinkCommHandshake(appMan) == TRUE) {
            BattleMain_FreeeLinkCommScreen(appMan);
            *state = BATTLE_STATE_INIT_PARTNER_INTRO;
        }
        break;
    case BATTLE_STATE_INIT_PARTNER_INTRO:
        if (BattleMain_InitPartnerIntro(appMan) == TRUE) {
            *state = BATTLE_STATE_WAIT_PARTNER_INTRO;
        } else {
            *state = BATTLE_STATE_INIT_TRAINER_INTRO;
        }
        break;
    case BATTLE_STATE_WAIT_PARTNER_INTRO:
        if (BattleMain_WaitPartnerIntro(appMan) == TRUE) {
            *state = BATTLE_STATE_INIT_TRAINER_INTRO;
        }
        break;
    case BATTLE_STATE_INIT_TRAINER_INTRO:
        if (BattleMain_InitTrainerIntro(appMan) == TRUE) {
            *state = BATTLE_STATE_WAIT_TRAINER_INTRO;
        } else {
            *state = BATTLE_STATE_INIT_GRAPHICS;
        }
        break;
    case BATTLE_STATE_WAIT_TRAINER_INTRO:
        if (BattleMain_WaitTrainerIntro(appMan) == TRUE) {
            Overlay_UnloadByID((u32)(uintptr_t)&SDK_OVERLAY_overlay10_ID);
            *state = BATTLE_STATE_SYNC_BATTLE_START;
            CommTiming_StartSync(61);
        }
        break;
    case BATTLE_STATE_SYNC_BATTLE_START:
        if (CommTiming_IsSyncState(61)) {
            *state = BATTLE_STATE_INIT_GRAPHICS;
        }
        break;
    case BATTLE_STATE_INIT_GRAPHICS:
        Overlay_LoadByID((u32)(uintptr_t)&SDK_OVERLAY_battle_anim_ID, OVERLAY_LOAD_ASYNC);
        BattleMain_InitGraphics(appMan);
        *state = BATTLE_STATE_MAIN;
        break;
    case BATTLE_STATE_MAIN:
        if (BattleMain_ExecuteBattlerCommands(appMan) == TRUE) {
            BattleMain_CopyBattleSysToDTOAndFree(appMan);
            *state = BATTLE_STATE_HANDLE_BATTLE_RESULT;
        }
        break;
    case BATTLE_STATE_HANDLE_BATTLE_RESULT:
        if (BattleMain_HandleLinkBattleResult(appMan) == TRUE) {
            *state = BATTLE_STATE_LINK_BATTLE_END;
        } else {
            Heap_Destroy(HEAP_ID_BATTLE);
            *state = BATTLE_STATE_CHECK_EVOLUTION;
        }
        break;
    case BATTLE_STATE_LINK_BATTLE_END:
        if (BattleMain_WaitLinkBattleEnd(appMan) == TRUE) {
            Overlay_UnloadByID((u32)(uintptr_t)&SDK_OVERLAY_overlay10_ID);
            Heap_Destroy(HEAP_ID_BATTLE);
            CommTiming_StartSync(62);
            *state = BATTLE_STATE_LINK_BATTLE_FINISH;
        }
        break;
    case BATTLE_STATE_LINK_BATTLE_FINISH:
        if (CommTiming_IsSyncState(62)) {
            *state = BATTLE_STATE_FINISH;
        }
        break;
    case BATTLE_STATE_CHECK_EVOLUTION: {
        int slot;
        int evoType;
        int targetSpecies = Battle_FindEvolvingPartyMember(dto, &slot, &evoType);
        Pokemon *mon;

        if (targetSpecies) {
            Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_EVOLUTION, HEAP_SIZE_EVOLUTION);
            mon = Party_GetPokemonBySlotIndex(dto->parties[0], slot);
            dto->postBattleData = Evolution_Begin(dto->parties[0], mon, targetSpecies, dto->options, dto->visitedContestHall, dto->pokedex, dto->bag, dto->records, dto->poketch, evoType, 0x1 | 0x2, HEAP_ID_EVOLUTION);
            *state = BATTLE_STATE_WAIT_FOR_EVOLUTION;
        } else {
            *state = BATTLE_STATE_FINISH;
        }
    } break;
    case BATTLE_STATE_WAIT_FOR_EVOLUTION: {
        EvolutionData *evolutionData = (EvolutionData *)dto->postBattleData;

        if (Evolution_IsDone(evolutionData) == TRUE) {
            Evolution_Free(evolutionData);
            Heap_Destroy(HEAP_ID_EVOLUTION);
            *state = BATTLE_STATE_CHECK_EVOLUTION;
        }
    } break;
    case BATTLE_STATE_FINISH:
        return TRUE;
    }

    return FALSE;
}
