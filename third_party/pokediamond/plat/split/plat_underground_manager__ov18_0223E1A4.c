#include "underground/manager.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map.h"
#include "constants/field/map_matrix.h"
#include "constants/field_base_tiles.h"
#include "constants/map_object.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/land_data.h"
#include "overlay005/ov5_021EAFA4.h"
#include "underground/menus.h"
#include "underground/mining.h"
#include "underground/pc.h"
#include "underground/player.h"
#include "underground/records.h"
#include "underground/secret_bases.h"
#include "underground/spheres.h"
#include "underground/text_printer.h"
#include "underground/traps.h"
#include "underground/vendors.h"

#include "comm_manager.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field_system.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_flags.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "underground.h"
#include "vars_flags.h"
#include "wireless_manager.h"

#include "res/graphics/trap_effects/trap_effects.naix"
#include "res/text/bank/underground_common.h"

#define MAX_STORED_MENU_POSITIONS 20

#define COORDS_TO_EVENT_POS(x, z) (x & 0xF) * 16 + (z & 0xF)

typedef BOOL (*TouchRadarItemCheckFunc)(int x, int z);

typedef struct StoredListMenuPos {
    u16 key;
    u16 menuKey;
    u16 cursorPos;
    u16 listPos;
} StoredListMenuPos;

typedef struct UndergroundManager {
    void *currentSysTaskCtx;
    SysTask *currentSysTask;
    EndSysTaskFunc endCurrentSysTask;
    FieldSystem *fieldSystem;
    u8 padding[4];
    SysTask *sysTask;
    CoordinatesU16 touchCoordinates;
    CoordinatesU16 touchedTileCoords;
    StoredListMenuPos storedPositions[MAX_STORED_MENU_POSITIONS];
    u16 storedPositionKey;
    u8 linksTalkedTo[MAX_CONNECTED_PLAYERS];
    u8 initialized[MAX_CONNECTED_PLAYERS];
    u8 talkedToVendorMessagesQueued[MAX_CONNECTED_PLAYERS];
    String *leftUndergroundMessages[MAX_CONNECTED_PLAYERS];
    u8 touchRadarTrapResults[MAX_TOUCH_RADAR_RESULTS_OF_TYPE];
    u8 touchRadarMiningSpotResults[MAX_TOUCH_RADAR_RESULTS_OF_TYPE];
    u8 touchRadarBuriedSphereResults[MAX_TOUCH_RADAR_RESULTS_OF_TYPE];
    GetCoordinatesFunc getCoordsFunc;
    UndergroundTextPrinter *commonTextPrinter;
    UndergroundTextPrinter *captureFlagTextPrinter;
    UndergroundTextPrinter *miscTextPrinter;
    UndergroundTextPrinter *baseDecorationTextPrinter;
    UndergroundTextPrinter *itemNameTextPrinter;
    int orderedArrayLength;
    int taskCounter;
    u8 touchCooldown;
    u8 isPlayerConnected[MAX_CONNECTED_PLAYERS];
    u8 hasPlayerLeft[MAX_CONNECTED_PLAYERS];
    u8 dummyCounter;
    u8 interactCooldown;
    u8 activeRadar;
    u8 touchRadarTrapResultCount;
    u8 touchRadarMiningSpotResultCount;
    u8 touchRadarBuriedSphereResultCount;
    u8 resourcesPaused;
    u8 messageRetrieved;
} UndergroundManager;

typedef struct InteractEvent {
    u8 flags;
    u8 pos;
} InteractEvent;

typedef struct {
    u16 baseReturnX;
    u16 baseReturnZ;
    u8 baseReturnDir;
    u8 isMining;
} UndergroundPlayerState;

enum Radar {
    RADAR_NONE = 0,
    RADAR_NORMAL,
    RADAR_SPHERE,
    RADAR_TREASURE,
    RADAR_TRAP,
};

void UndergroundMan_DisconnectCallback(int netID);
void UndergroundMan_ClearPrinterIDsTask(SysTask *unused0, void *unused1);
int UndergroundMan_CountInitializedPlayers(void);

extern UndergroundManager *sUndergroundMan;

void UndergroundMan_Init(UndergroundManager *dest, FieldSystem *fieldSystem);

void UndergroundMan_Free(void);

UndergroundTextPrinter *UndergroundMan_GetCommonTextPrinter(void);

UndergroundTextPrinter *UndergroundMan_GetCaptureFlagTextPrinter(void);

UndergroundTextPrinter *UndergroundMan_GetMiscTextPrinter(void);

UndergroundTextPrinter *UndergroundMan_GetBaseDecorationTextPrinter(void);

UndergroundTextPrinter *UndergroundMan_GetItemNameTextPrinter(void);

void UndergroundMan_RemovePrinters(void);

BOOL UndergroundMan_FormatCommonStringWith2TrainerNames(TrainerInfo *trainerInfo1, TrainerInfo *trainerInfo2, int bankEntry, String *dest);

BOOL UndergroundMan_FormatCommonStringWithTrainerName(TrainerInfo *trainerInfo, int index, int bankEntry, String *dest);

BOOL UndergroundMan_GetQueuedPlayerMessage(String *dest);

// bad
// doesn't check for everything that could be at the coordinates
BOOL UndergroundMan_AreCoordinatesOccupied(int x, int z);

BOOL UndergroundMan_CheckForTouchInput(void);

int UndergroundMan_TouchRadarSearch(u8 *out, TouchRadarItemCheckFunc isItemAtCoords, CoordinatesU16 *touchedTileCoords);

void UndergroundMan_StartTouchRadar(int netID, CoordinatesU16 *touchedTileCoords);

void UndergroundMan_ProcessTouchInput(int netID, int unused1, void *data, void *unused3);

void UndergroundMan_ProcessTouchRadarTrapResults(int unused0, int size, void *data, void *unused3);

void UndergroundMan_ProcessTouchRadarMiningSpotResults(int unused0, int size, void *data, void *unused3);

int UndergroundMan_GetOrderedCoordinatesValue(CoordinatesU16 *coordinates);

int UndergroundMan_CalcCoordsIndexGet(CoordinatesU16 *coordinates);

int UndergroundMan_CalcCoordsIndexInsert(CoordinatesU16 *coordinates);

void UndergroundMan_InitCoordsOrderingState(int orderedArrayLength, GetCoordinatesFunc getCoordsFunc);

void UndergroundMan_OpenMenu(void);

void UndergroundMan_ProgressInteractCooldown(void);

void UndergroundMan_ProcessInteract(u8 flags);

int CommPacketSizeOf_InteractEvent(void);

void UndergroundMan_ProcessInteractEvent(int netID, int unused1, void *data, void *unused3);

void UndergroundMan_Process(void);

void UndergroundMan_InitAllResources(FieldSystem *fieldSystem);

void UndergroundMan_PauseResources(void);

void UndergroundMan_UnpauseResources(void);

void UndergroundMan_FreeAllResources(void)
{
    if (sUndergroundMan != NULL) {
        Underground_ClearGiftPenaltyPrimedFlag(sUndergroundMan->fieldSystem->saveData);
        SecretBasesEnv_Free();
        TrapsEnv_Free();
        CommPlayerMan_Delete(TRUE);
        SpheresEnv_Free();
        MiningEnv_Free();
        UndergroundMenuContext_Free();
        RecordsEnv_Free();
        UndergroundMan_Free();
    }
}

void UndergroundMan_ResetResources(FieldSystem *fieldSystem)
{
    if (sUndergroundMan != NULL) {
        Traps_Reinit(fieldSystem);
        CommPlayerMan_Reinit();
        SecretBases_ResetAllBaseInfo();
    }
}

BOOL UndergroundMan_GetQueuedMessage(String *dest)
{
    if (sUndergroundMan->messageRetrieved) {
        sUndergroundMan->messageRetrieved = FALSE;
        return FALSE;
    }

    if (UndergroundMan_GetQueuedPlayerMessage(dest)) {
        sUndergroundMan->messageRetrieved = TRUE;
        return TRUE;
    } else if (Traps_GetQueuedMessage(dest)) {
        sUndergroundMan->messageRetrieved = TRUE;
        return TRUE;
    } else if (Traps_GetQueuedMessage2(dest)) {
        sUndergroundMan->messageRetrieved = TRUE;
        return TRUE;
    } else if (SecretBases_GetQueuedMessage(dest)) {
        sUndergroundMan->messageRetrieved = TRUE;
        return TRUE;
    } else if (Mining_GetQueuedMessage(dest)) {
        sUndergroundMan->messageRetrieved = TRUE;
        return TRUE;
    } else if (Spheres_GetQueuedMessage(dest)) {
        sUndergroundMan->messageRetrieved = TRUE;
        return TRUE;
    }

    return FALSE;
}

SecretBase *UndergroundMan_GetCurrentOccupiedSecretBase(SaveData *saveData)
{
    if (!sUndergroundMan) {
        return NULL;
    }

    return SecretBases_GetCurrentOccupiedBase(saveData);
}

// refers to a 8x2 grid of secret bases, not the grid of walkable tiles
int UndergroundMan_GetSecretBaseXCoordinate(void)
{
    if (!sUndergroundMan) {
        return 0;
    }

    return SecretBases_GetBaseXCoordinate();
}

// refers to a 8x2 grid of secret bases, not the grid of walkable tiles
int UndergroundMan_GetSecretBaseZCoordinate(void)
{
    if (!sUndergroundMan) {
        return 0;
    }

    return SecretBases_GetBaseZCoordinate();
}

// also returns true for out of bounds coordinates in general
BOOL UndergroundMan_AreCoordinatesInSecretBase(int x, int z)
{
    if (x > UNDERGROUND_MAIN_AREA_START_X && z > UNDERGROUND_MAIN_AREA_START_Z && x < UNDERGROUND_MAX_X && z < UNDERGROUND_MAX_Z) {
        return FALSE;
    }

    return TRUE;
}

int UndergroundMan_GetRadarItemXCoord(int index)
{
    if (sUndergroundMan) {
        if (index < MAX_RADAR_BLIPS) {
            switch (sUndergroundMan->activeRadar) {
            case RADAR_NONE:
                return 0;
            case RADAR_NORMAL:
                if (index < MAX_NORMAL_RADAR_BLIPS) {
                    return NormalRadar_GetXCoordOfMiningSpot(index);
                }
            case RADAR_SPHERE:
                return SphereRadar_GetXCoordOfBuriedSphere(index);
            case RADAR_TRAP:
                return TrapRadar_GetXCoordOfBuriedTrap(index);
            case RADAR_TREASURE:
                return TreasureRadar_GetXCoordOfMiningSpot(index);
            }
        } else {
            SecretBase *secretBase = SaveData_GetSecretBase(sUndergroundMan->fieldSystem->saveData);
            return SecretBase_GetEntranceXCoord(secretBase);
        }
    }

    return 0;
}

int UndergroundMan_GetRadarItemZCoord(int index)
{
    if (sUndergroundMan) {
        if (index < MAX_RADAR_BLIPS) {
            switch (sUndergroundMan->activeRadar) {
            case RADAR_NONE:
                return 0;
            case RADAR_NORMAL:
                if (index < MAX_NORMAL_RADAR_BLIPS) {
                    return NormalRadar_GetZCoordOfMiningSpot(index);
                }
            case RADAR_SPHERE:
                return SphereRadar_GetZCoordOfBuriedSphere(index);
            case RADAR_TRAP:
                return TrapRadar_GetZCoordOfBuriedTrap(index);
            case RADAR_TREASURE:
                return TreasureRadar_GetZCoordOfMiningSpot(index);
            }
        } else {
            SecretBase *secretBase = SaveData_GetSecretBase(sUndergroundMan->fieldSystem->saveData);
            return SecretBase_GetEntranceZCoord(secretBase);
        }
    }

    return 0;
}

int UndergroundMan_GetRadarItemAnimID(int index)
{
    if (sUndergroundMan) {
        if (index < MAX_RADAR_BLIPS) {
            switch (sUndergroundMan->activeRadar) {
            case RADAR_NORMAL:
                if (index < MAX_NORMAL_RADAR_BLIPS) {
                    return MARKER_ANIM_MINING_SPOT;
                }
            case RADAR_SPHERE:
                return MARKER_ANIM_SPHERE;
            case RADAR_TRAP:
                return MARKER_ANIM_TRAP;
            case RADAR_TREASURE:
                return MARKER_ANIM_MINING_SPOT;
            }
        } else {
            SecretBase *secretBase = SaveData_GetSecretBase(sUndergroundMan->fieldSystem->saveData);

            if (SecretBase_IsActive(secretBase)) {
                return MARKER_ANIM_SECRET_BASE;
            }
        }
    }

    return 0;
}

void UndergroundMan_DeactivateRadar(void)
{
    sUndergroundMan->activeRadar = RADAR_NONE;
}

void UndergroundMan_SetNormalRadarActive(void)
{
    sUndergroundMan->activeRadar = RADAR_NORMAL;
}

void UndergroundMan_SetSphereRadarActive(void)
{
    sUndergroundMan->activeRadar = RADAR_SPHERE;
}

void UndergroundMan_SetTrapRadarActive(void)
{
    sUndergroundMan->activeRadar = RADAR_TRAP;
}

void UndergroundMan_SetTreasureRadarActive(void)
{
    sUndergroundMan->activeRadar = RADAR_TREASURE;
}

void UndergroundMan_SetLinkTalkedTo(int netID, int targetNetID)
{
    if (sUndergroundMan) {
        sUndergroundMan->linksTalkedTo[netID] = targetNetID;
    }
}

void UndergroundMan_QueueTalkedToVendorMessage(int netID)
{
    if (sUndergroundMan) {
        sUndergroundMan->talkedToVendorMessagesQueued[netID] = TRUE;
    }
}

void UndergroundMan_SetLeftUndergroundMessage(int netID)
{
    if (sUndergroundMan) {
        if (sUndergroundMan->leftUndergroundMessages[netID] == NULL) {
            sUndergroundMan->leftUndergroundMessages[netID] = String_Init(50 * 2, HEAP_ID_COMMUNICATION);

            StringTemplate *template = StringTemplate_Default(HEAP_ID_FIELD2);
            String *fmtString = String_Init(50 * 2, HEAP_ID_FIELD2);

            StringTemplate_SetPlayerName(template, 0, CommInfo_TrainerInfo(netID));
            MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetCommonTextPrinter()), UndergroundCommon_Text_PlayerLeftUnderground, fmtString);
            StringTemplate_Format(template, sUndergroundMan->leftUndergroundMessages[netID], fmtString);
            String_Free(fmtString);
            StringTemplate_Free(template);
        }
    }
}

void UndergroundMan_SetPlayerLeft(int netID)
{
    sUndergroundMan->hasPlayerLeft[netID] = TRUE;
}

void UndergroundMan_SetStoredPosKey(u16 key)
{
    sUndergroundMan->storedPositionKey = key;
}

void UndergroundMan_StoreCursorAndListPos(u16 menuKey, u16 cursorPos, u16 listPos)
{
    int i;

    if (sUndergroundMan->storedPositionKey == UNDERGROUND_STORED_POS_NONE) {
        return;
    }

    for (i = 0; i < MAX_STORED_MENU_POSITIONS; i++) {
        if (sUndergroundMan->storedPositionKey == sUndergroundMan->storedPositions[i].key) {
            if (sUndergroundMan->storedPositions[i].menuKey == menuKey) {
                sUndergroundMan->storedPositions[i].cursorPos = cursorPos;
                sUndergroundMan->storedPositions[i].listPos = listPos;
                return;
            }
        }
    }

    for (i = 0; i < MAX_STORED_MENU_POSITIONS; i++) {
        if (sUndergroundMan->storedPositions[i].key == UNDERGROUND_STORED_POS_NONE) {
            sUndergroundMan->storedPositions[i].key = sUndergroundMan->storedPositionKey;
            sUndergroundMan->storedPositions[i].menuKey = menuKey;
            sUndergroundMan->storedPositions[i].cursorPos = cursorPos;
            sUndergroundMan->storedPositions[i].listPos = listPos;
            return;
        }
    }

    GF_ASSERT(FALSE);
}

u16 UndergroundMan_GetStoredListPos(u16 menuKey)
{
    for (int i = 0; i < MAX_STORED_MENU_POSITIONS; i++) {
        if (sUndergroundMan->storedPositionKey == sUndergroundMan->storedPositions[i].key) {
            if (sUndergroundMan->storedPositions[i].menuKey == menuKey) {
                return sUndergroundMan->storedPositions[i].listPos;
            }
        }
    }

    return 0;
}

u16 UndergroundMan_GetStoredCursorPos(u16 menuKey)
{
    for (int i = 0; i < MAX_STORED_MENU_POSITIONS; i++) {
        if (sUndergroundMan->storedPositionKey == sUndergroundMan->storedPositions[i].key) {
            if (sUndergroundMan->storedPositions[i].menuKey == menuKey) {
                return sUndergroundMan->storedPositions[i].cursorPos;
            }
        }
    }

    return 0;
}

void UndergroundMan_ProcessVendorTalkRequest(int unused0, int unused1, void *data, void *unused3)
{
    u8 *buffer = data;
    int netID = *buffer;

    if (netID == CommSys_CurNetId()) {
        UndergroundVendors_StartShopMenuTask(sUndergroundMan->fieldSystem);
        CommSys_SendMessage(25);
        CommPlayerMan_PauseFieldSystem();
    }
}

void UndergroundMan_SetCurrentSysTask(void *ctx, SysTask *sysTask, EndSysTaskFunc endFunc)
{
    sUndergroundMan->currentSysTaskCtx = ctx;
    sUndergroundMan->currentSysTask = sysTask;
    sUndergroundMan->endCurrentSysTask = endFunc;
}

void UndergroundMan_ClearCurrentSysTaskInfo(void)
{
    sUndergroundMan->currentSysTaskCtx = NULL;
    sUndergroundMan->currentSysTask = NULL;
    sUndergroundMan->endCurrentSysTask = NULL;
}

BOOL UndergroundMan_ForceEndCurrentSysTask(void)
{
    BOOL taskEnded = FALSE;

    if (sUndergroundMan->currentSysTask) {
        sUndergroundMan->endCurrentSysTask(sUndergroundMan->currentSysTask, sUndergroundMan->currentSysTaskCtx);
        UndergroundMan_ClearCurrentSysTaskInfo();
        taskEnded = TRUE;
    }

    UndergroundMan_RemovePrinters();
    UndergroundTextPrinter_EraseMessageBoxWindow(sUndergroundMan->commonTextPrinter);
    UndergroundTextPrinter_EraseMessageBoxWindow(sUndergroundMan->captureFlagTextPrinter);
    UndergroundTextPrinter_EraseMessageBoxWindow(sUndergroundMan->miscTextPrinter);
    UndergroundTextPrinter_EraseMessageBoxWindow(sUndergroundMan->baseDecorationTextPrinter);
    UndergroundTextPrinter_EraseMessageBoxWindow(sUndergroundMan->itemNameTextPrinter);
    UndergroundTextPrinter_EraseMessageBoxWindow(sUndergroundMan->commonTextPrinter);

    return taskEnded;
}

BOOL UndergroundMan_ShouldFieldSystemBeResumed(int netID)
{
    if (sUndergroundMan->currentSysTask) {
        return FALSE;
    }

    if (sUndergroundMan->fieldSystem->task) {
        sUndergroundMan->taskCounter++;

        if (sUndergroundMan->taskCounter > 100) {
            GF_ASSERT(FALSE);
        }

        return FALSE;
    }

    if (UndergroundPlayer_IsAffectedByTrap(netID)) {
        return FALSE;
    }

    int x = CommPlayer_GetX(netID);
    int z = CommPlayer_GetZ(netID);

    if (UndergroundMan_AreCoordinatesInSecretBase(x, z) && netID != 0) {
        return FALSE;
    }

    sUndergroundMan->taskCounter = 0;

    return TRUE;
}

void UndergroundMan_ClearPrinterIDsTask(SysTask *unused0, void *unused1)
{
    UndergroundTextPrinter_ClearPrinterID(sUndergroundMan->commonTextPrinter);
    UndergroundTextPrinter_ClearPrinterID(sUndergroundMan->captureFlagTextPrinter);
    UndergroundTextPrinter_ClearPrinterID(sUndergroundMan->miscTextPrinter);
    UndergroundTextPrinter_ClearPrinterID(sUndergroundMan->baseDecorationTextPrinter);
    UndergroundTextPrinter_ClearPrinterID(sUndergroundMan->itemNameTextPrinter);
}

void UndergroundMan_SendPlayerState(void)
{
    UndergroundPlayerState playerState = {
        .baseReturnX = SecretBases_GetCurrentBaseReturnXCoord(),
        .baseReturnZ = SecretBases_GetCurrentBaseReturnZCoord(),
        .baseReturnDir = SecretBases_GetCurrentBaseReturnDir(),
        .isMining = Mining_IsMiningGameTaskActive()
    };

    CommSys_SendDataFixedSize(70, &playerState);
}

void UndergroundMan_ProcessPlayerState(int netID, int unused1, void *data, void *unused3)
{
    UndergroundPlayerState *playerState = data;

    SecretBases_SetBaseReturnXCoord(netID, playerState->baseReturnX);
    SecretBases_SetBaseReturnZCoord(netID, playerState->baseReturnZ);
    SecretBases_SetBaseReturnDir(netID, playerState->baseReturnDir);
    Mining_SetPlayerMiningStatus(netID, playerState->isMining);
}

int CommPacketSizeOf_UndergroundPlayerState(void)
{
    return sizeof(UndergroundPlayerState);
}

void UndergroundMan_ProcessAllDataSentMessage(int netID, int unused1, void *unused2, void *unused3)
{
    sUndergroundMan->initialized[netID] = TRUE;
}

int UndergroundMan_CountInitializedPlayers(void)
{
    int count = 0;

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        if (sUndergroundMan->initialized[netID]) {
            count++;
        }
    }

    return count;
}

void UndergroundMan_DisconnectCallback(int netID)
{
    sUndergroundMan->initialized[netID] = FALSE;
    SecretBases_ClearBaseEntranceData(netID);
}
