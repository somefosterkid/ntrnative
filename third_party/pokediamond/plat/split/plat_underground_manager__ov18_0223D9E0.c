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

int UndergroundMan_TouchRadarSearch(u8 *out, TouchRadarItemCheckFunc isItemAtCoords, CoordinatesU16 *touchedTileCoords)
{
    int index = 1;

    int minX = touchedTileCoords->x - TOUCH_RADAR_RADIUS;
    int minZ = touchedTileCoords->z - TOUCH_RADAR_RADIUS;

    TouchRadarSearchContext ctx;
    TouchRadarSearch_Init(&ctx, TOUCH_RADAR_RADIUS);

    CoordinatesS16 radarCoords;
    while (TouchRadarSearch_GetNextCoords(&ctx, &radarCoords)) {
        int x = touchedTileCoords->x + radarCoords.x;
        int z = touchedTileCoords->z + radarCoords.z;

        if (isItemAtCoords(x, z)) {
            out[index] = x - minX + (z - minZ) * 16;

            if (index == MAX_TOUCH_RADAR_RESULTS_OF_TYPE) {
                index++;
                break;
            }

            index++;
        }
    }

    return index;
}

void UndergroundMan_StartTouchRadar(int netID, CoordinatesU16 *touchedTileCoords)
{
    u8 buffer[MAX_TOUCH_RADAR_RESULTS_OF_TYPE + 1];
    int size = 1;

    buffer[0] = netID;

    size = UndergroundMan_TouchRadarSearch(buffer, Traps_IsTrapAtCoordinates, touchedTileCoords);
    CommSys_SendDataServer(49, buffer, size);

    size = UndergroundMan_TouchRadarSearch(buffer, Mining_IsMiningSpotAtCoordinates, touchedTileCoords);
    CommSys_SendDataServer(50, buffer, size);
}

void UndergroundMan_ProcessTouchInput(int netID, int unused1, void *data, void *unused3)
{
    CoordinatesU16 *touchedTileCoords = data;

    if (!CommPlayerMan_IsMovementEnabled(netID)) {
        return;
    }

    if (UndergroundPlayer_IsAffectedByTrap(netID)) {
        return;
    }

    CommPlayerMan_SetMovementEnabled(netID, FALSE);
    UndergroundMan_StartTouchRadar(netID, touchedTileCoords);
}

void UndergroundMan_ProcessTouchRadarTrapResults(int unused0, int size, void *data, void *unused3)
{
    u8 *buffer = data;

    if (CommSys_CurNetId() != buffer[0]) {
        return;
    }

    MI_CpuCopy8(&buffer[1], sUndergroundMan->touchRadarTrapResults, size - 1);
    sUndergroundMan->touchRadarTrapResultCount = size - 1;
}

void UndergroundMan_ProcessTouchRadarMiningSpotResults(int unused0, int size, void *data, void *unused3)
{
    u8 *buffer = data;
    u8 sphereResults[MAX_TOUCH_RADAR_RESULTS_OF_TYPE + 1];

    if (CommSys_CurNetId() != buffer[0]) {
        return;
    }

    MI_CpuCopy8(&buffer[1], sUndergroundMan->touchRadarMiningSpotResults, size - 1);
    sUndergroundMan->touchRadarMiningSpotResultCount = size - 1;

    sUndergroundMan->touchRadarBuriedSphereResultCount = UndergroundMan_TouchRadarSearch(sphereResults, Spheres_IsBuriedSphereAtCoordinates, &sUndergroundMan->touchedTileCoords);
    sUndergroundMan->touchRadarBuriedSphereResultCount -= 1;

    MI_CpuCopy8(&sphereResults[1], sUndergroundMan->touchRadarBuriedSphereResults, sUndergroundMan->touchRadarBuriedSphereResultCount);
    TouchRadar_StartTask(sUndergroundMan->fieldSystem, sUndergroundMan->touchedTileCoords.x, sUndergroundMan->touchedTileCoords.z, sUndergroundMan->touchCoordinates.x, sUndergroundMan->touchCoordinates.y, sUndergroundMan->touchRadarTrapResults, sUndergroundMan->touchRadarTrapResultCount, sUndergroundMan->touchRadarMiningSpotResults, sUndergroundMan->touchRadarMiningSpotResultCount, sUndergroundMan->touchRadarBuriedSphereResults, sUndergroundMan->touchRadarBuriedSphereResultCount);
}

int UndergroundMan_GetOrderedCoordinatesValue(CoordinatesU16 *coordinates)
{
    int x = 0, z = 0;

    if (coordinates == NULL) {
        return MAP_MATRIX_MAX_WIDTH * MAP_TILES_COUNT_X * MAP_MATRIX_MAX_HEIGHT * MAP_TILES_COUNT_Z;
    }

    x = coordinates->x;
    z = coordinates->z;

    return (z * MAP_MATRIX_MAX_WIDTH * MAP_TILES_COUNT_X) + x;
}

int UndergroundMan_CalcCoordsIndexGet(CoordinatesU16 *coordinates)
{
    int index = 0;
    int max = sUndergroundMan->orderedArrayLength - 1;
    int orderedValue = UndergroundMan_GetOrderedCoordinatesValue(coordinates);
    CoordinatesU16 _;
    GetCoordinatesFunc getCoordsFunc = sUndergroundMan->getCoordsFunc;

    while (index < max) {
        int midpoint = (index + max) / 2;

        if (UndergroundMan_GetOrderedCoordinatesValue(getCoordsFunc(&_, midpoint)) < orderedValue) {
            index = midpoint + 1;
        } else {
            max = midpoint;
        }
    }

    if (UndergroundMan_GetOrderedCoordinatesValue(getCoordsFunc(&_, index)) == orderedValue) {
        return index;
    }

    return -1;
}

int UndergroundMan_CalcCoordsIndexInsert(CoordinatesU16 *coordinates)
{
    int index = 0;
    int max = sUndergroundMan->orderedArrayLength - 2;
    int orderedValue = UndergroundMan_GetOrderedCoordinatesValue(coordinates);
    CoordinatesU16 _;
    GetCoordinatesFunc getCoordsFunc = sUndergroundMan->getCoordsFunc;

    max++; // why?

    while (index < max) {
        int midpoint = (index + max) / 2;

        if (UndergroundMan_GetOrderedCoordinatesValue(getCoordsFunc(&_, midpoint)) < orderedValue) {
            index = midpoint + 1;
        } else {
            max = midpoint;
        }
    }

    return index;
}

void UndergroundMan_InitCoordsOrderingState(int orderedArrayLength, GetCoordinatesFunc getCoordsFunc)
{
    sUndergroundMan->getCoordsFunc = getCoordsFunc;
    sUndergroundMan->orderedArrayLength = orderedArrayLength;
}

void UndergroundMan_OpenMenu(void)
{
    if (CommPlayer_GetMovementTimer(CommSys_CurNetId()) == 0) {
        CommSys_SendMessage(27);
        CommSys_Dummy();
    }
}

void UndergroundMan_ProgressInteractCooldown(void)
{
    if (sUndergroundMan->interactCooldown != 0) {
        sUndergroundMan->interactCooldown--;
    }
}

void UndergroundMan_ProcessInteract(u8 flags)
{
    Underground *underground = SaveData_GetUnderground(sUndergroundMan->fieldSystem->saveData);

    if (sUndergroundMan->interactCooldown != 0 && sUndergroundMan->touchCooldown != 0) {
        return;
    }

    if (CommPlayer_GetMovementTimer(CommSys_CurNetId()) != 0) {
        return;
    }

    if (Underground_GetTrapCount(underground) == MAX_TRAP_SLOTS) {
        flags |= FLAG_TRAPS_FULL;
    }

    int x = CommPlayer_GetXInFrontOfPlayer(CommSys_CurNetId());
    int z = CommPlayer_GetZInFrontOfPlayer(CommSys_CurNetId());

    if (Spheres_IsBuriedSphereAtCoordinates(x, z)) {
        flags |= FLAG_BURIED_SPHERE_IN_FRONT;
    }

    InteractEvent event = {
        .flags = flags,
        .pos = COORDS_TO_EVENT_POS(x, z)
    };

    CommSys_SendDataFixedSize(28, &event);
    CommSys_Dummy();

    sUndergroundMan->interactCooldown = 8;
}

int CommPacketSizeOf_InteractEvent(void)
{
    return sizeof(InteractEvent);
}

void UndergroundMan_ProcessInteractEvent(int netID, int unused1, void *data, void *unused3)
{
    TalkEvent talkEvent;
    InteractEvent *event = data;
    CoordinatesU16 coordinates;
    u8 netIDBuffer = netID;
    coordinates.x = CommPlayer_GetXInFrontOfPlayerServer(netID);
    coordinates.z = CommPlayer_GetZInFrontOfPlayerServer(netID);

    if ((CommPlayer_GetXServerIfActive(netID) == 0xffff) && (CommPlayer_GetZServerIfActive(netID) == 0xffff)) {
        return;
    }

    if (!CommPlayerMan_IsMovementEnabled(netID)) {
        return;
    }

    if (UndergroundPlayer_IsAffectedByTrap(netID)) {
        return;
    }

    int linkNetID = CommPlayerMan_GetLinkNetIDAtLocation(coordinates.x, coordinates.z);

    if (linkNetID != NETID_NONE) {
        if (SecretBases_IsPlayerMidBaseTransition(linkNetID)) {
            return;
        } else if (Mining_IsPlayerMining(linkNetID)) {
            talkEvent.result = TALK_RESULT_MINING;
            talkEvent.talkTargetNetID = linkNetID;
            talkEvent.netID = netID;

            CommSys_SendDataServer(30, &talkEvent, sizeof(talkEvent));
            CommPlayerMan_SetMovementEnabled(netID, FALSE);
        } else if (UndergroundPlayer_TalkHeldFlagCheck(netID, linkNetID, FALSE)) {
            return;
        } else if (UndergroundPlayer_IsAffectedByTrap(linkNetID)) {
            if (!Traps_HasPlayerTriggeredTool(linkNetID)) {
                Traps_HelpLink(netID, linkNetID);
            } else {
                talkEvent.result = TALK_RESULT_FAIL;
                talkEvent.talkTargetNetID = linkNetID;
                talkEvent.netID = netID;

                CommSys_SendDataServer(30, &talkEvent, sizeof(talkEvent));
                CommPlayerMan_SetMovementEnabled(netID, FALSE);
            }
        } else if (!CommPlayerMan_IsMovementEnabled(netID)) {
            return;
        } else if (!CommPlayerMan_IsMovementEnabled(linkNetID) || CommPlayer_GetMovementTimerServer(linkNetID) != 0) {
            talkEvent.result = TALK_RESULT_FAIL;
            talkEvent.talkTargetNetID = linkNetID;
            talkEvent.netID = netID;

            CommSys_SendDataServer(30, &talkEvent, sizeof(talkEvent));
            CommPlayerMan_SetMovementEnabled(netID, FALSE);
        } else {
            talkEvent.result = TALK_RESULT_SUCCESS;
            talkEvent.talkTargetNetID = linkNetID;
            talkEvent.netID = netID;

            if (CommPlayerMan_IsMovementEnabled(linkNetID)) {
                if (CommSys_SendDataServer(30, &talkEvent, sizeof(talkEvent))) {
                    CommPlayerMan_SetMovementEnabled(netID, FALSE);
                    CommPlayerMan_SetMovementEnabled(linkNetID, FALSE);
                    CommPlayer_LookTowardsServer(netID, linkNetID);
                }
            }
        }

        return;
    }

    if (Traps_TryDisengageTrap(netID, &coordinates, event->flags)) {
        CommPlayerMan_SetMovementEnabled(netID, FALSE);
        return;
    }

    if (Mining_CheckForMiningSpotInteract(netID, &coordinates)) {
        CommPlayerMan_SetMovementEnabled(netID, FALSE);
        return;
    }

    if (UndergroundPC_TryUsePC(netID, &coordinates)) {
        CommPlayerMan_SetMovementEnabled(netID, FALSE);
        return;
    }

    if (SecretBases_CheckForInteractableGood(netID, &coordinates)) {
        CommPlayerMan_SetMovementEnabled(netID, FALSE);
        return;
    }

    if (CommPlayer_CheckNPCCollision(coordinates.x, coordinates.z)) {
        if (UndergroundPlayer_TalkHeldFlagCheck(netID, NETID_NONE, FALSE)) {
            return;
        }

        CommSys_SendDataFixedSizeServer(24, &netIDBuffer);
        CommPlayerMan_SetMovementEnabled(netID, FALSE);

        return;
    }

    if (event->flags & FLAG_BURIED_SPHERE_IN_FRONT) {
        if (UndergroundPlayer_BuriedObjectHeldFlagCheck(netID)) {
            return;
        }

        if (event->pos == COORDS_TO_EVENT_POS(coordinates.x, coordinates.z)) {
            CommSys_SendDataFixedSizeServer(63, &netIDBuffer);
            CommPlayerMan_SetMovementEnabled(netID, FALSE);
        }
    }
}

void UndergroundMan_Process(void)
{
    if (CommSys_CurNetId() == 0) {
        for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
            if (CommInfo_TrainerInfo(netID) && !sUndergroundMan->isPlayerConnected[netID]) {
                SecretBases_ClearBaseEntranceData(netID);
            }

            if (CommInfo_TrainerInfo(netID)) {
                sUndergroundMan->isPlayerConnected[netID] = TRUE;
            } else {
                sUndergroundMan->isPlayerConnected[netID] = FALSE;
            }
        }

        CommManager_SetMaxNumConnections(UndergroundMan_CountInitializedPlayers() + 2);
    }

    sUndergroundMan->dummyCounter++;

    if (CommSys_CurNetId() == 0) {
        if (CommInfo_ServerSendArray()) {
            CommPlayer_SendPos(TRUE);
        }
    }

    Spheres_AdvanceBuriedSphereSparkleTimer();
    Traps_SendTrapRadarResults();
    Mining_SendRadarResults();

    if (!sUndergroundMan->resourcesPaused) {
        Traps_Dummy2(sUndergroundMan->fieldSystem->bgConfig);
    }
}

void UndergroundMan_InitAllResources(FieldSystem *fieldSystem)
{
    void *resource;

    if (sUndergroundMan == NULL) {
        resource = Heap_Alloc(HEAP_ID_COMMUNICATION, sizeof(UndergroundManager));
        UndergroundMan_Init(resource, fieldSystem);

        resource = Heap_Alloc(HEAP_ID_COMMUNICATION, CommPlayer_Size());
        CommPlayerMan_Init(resource, fieldSystem, TRUE);

        resource = Heap_Alloc(HEAP_ID_COMMUNICATION, TrapsEnv_Size());
        TrapsEnv_Init(resource, fieldSystem);

        resource = Heap_Alloc(HEAP_ID_COMMUNICATION, SecretBasesEnv_Size());
        SecretBasesEnv_Init(resource, fieldSystem);

        resource = Heap_Alloc(HEAP_ID_COMMUNICATION, SpheresEnv_Size());
        SpheresEnv_Init(resource, fieldSystem);

        resource = Heap_Alloc(HEAP_ID_COMMUNICATION, MiningEnv_Size());
        MiningEnv_Init(resource, fieldSystem);

        resource = Heap_Alloc(HEAP_ID_COMMUNICATION, RecordsEnv_Size());
        RecordsEnv_Init(resource, SaveData_GetUndergroundRecord(FieldSystem_GetSaveData(fieldSystem)), FieldSystem_GetSaveData(fieldSystem));

        UndergroundMenuContext_Init(SaveData_GetUnderground(FieldSystem_GetSaveData(fieldSystem)));
    }
}

void UndergroundMan_PauseResources(void)
{
    if (sUndergroundMan) {
        UndergroundRecords_ForceExitTrainerCase();
        Spheres_DisableBuriedSphereSparkles();
        SecretBases_DisableBaseEntranceGraphics();
        Traps_DisableTrapGraphics();
        CommPlayerMan_Disable();
        Mining_Dummy();
        UndergroundMan_RemovePrinters();

        sUndergroundMan->resourcesPaused = TRUE;
    }
}

void UndergroundMan_UnpauseResources(void);

void UndergroundMan_FreeAllResources(void);

void UndergroundMan_ResetResources(FieldSystem *fieldSystem);

BOOL UndergroundMan_GetQueuedMessage(String *dest);

SecretBase *UndergroundMan_GetCurrentOccupiedSecretBase(SaveData *saveData);

// refers to a 8x2 grid of secret bases, not the grid of walkable tiles
int UndergroundMan_GetSecretBaseXCoordinate(void);

// refers to a 8x2 grid of secret bases, not the grid of walkable tiles
int UndergroundMan_GetSecretBaseZCoordinate(void);

// also returns true for out of bounds coordinates in general
BOOL UndergroundMan_AreCoordinatesInSecretBase(int x, int z);

int UndergroundMan_GetRadarItemXCoord(int index);

int UndergroundMan_GetRadarItemZCoord(int index);

int UndergroundMan_GetRadarItemAnimID(int index);

void UndergroundMan_DeactivateRadar(void);

void UndergroundMan_SetNormalRadarActive(void);

void UndergroundMan_SetSphereRadarActive(void);

void UndergroundMan_SetTrapRadarActive(void);

void UndergroundMan_SetTreasureRadarActive(void);

void UndergroundMan_SetLinkTalkedTo(int netID, int targetNetID);

void UndergroundMan_QueueTalkedToVendorMessage(int netID);

void UndergroundMan_SetLeftUndergroundMessage(int netID);

void UndergroundMan_SetPlayerLeft(int netID);

void UndergroundMan_SetStoredPosKey(u16 key);

void UndergroundMan_StoreCursorAndListPos(u16 menuKey, u16 cursorPos, u16 listPos);

u16 UndergroundMan_GetStoredListPos(u16 menuKey);

u16 UndergroundMan_GetStoredCursorPos(u16 menuKey);

void UndergroundMan_ProcessVendorTalkRequest(int unused0, int unused1, void *data, void *unused3);

void UndergroundMan_SetCurrentSysTask(void *ctx, SysTask *sysTask, EndSysTaskFunc endFunc);

void UndergroundMan_ClearCurrentSysTaskInfo(void);

BOOL UndergroundMan_ForceEndCurrentSysTask(void);

BOOL UndergroundMan_ShouldFieldSystemBeResumed(int netID);

void UndergroundMan_ClearPrinterIDsTask(SysTask *unused0, void *unused1);

void UndergroundMan_SendPlayerState(void);

void UndergroundMan_ProcessPlayerState(int netID, int unused1, void *data, void *unused3);

int CommPacketSizeOf_UndergroundPlayerState(void);

void UndergroundMan_ProcessAllDataSentMessage(int netID, int unused1, void *unused2, void *unused3);

int UndergroundMan_CountInitializedPlayers(void);

void UndergroundMan_DisconnectCallback(int netID);
