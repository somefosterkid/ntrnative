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

UndergroundTextPrinter *UndergroundMan_GetCommonTextPrinter(void)
{
    return sUndergroundMan->commonTextPrinter;
}

UndergroundTextPrinter *UndergroundMan_GetCaptureFlagTextPrinter(void)
{
    return sUndergroundMan->captureFlagTextPrinter;
}

UndergroundTextPrinter *UndergroundMan_GetMiscTextPrinter(void)
{
    return sUndergroundMan->miscTextPrinter;
}

UndergroundTextPrinter *UndergroundMan_GetBaseDecorationTextPrinter(void)
{
    return sUndergroundMan->baseDecorationTextPrinter;
}

UndergroundTextPrinter *UndergroundMan_GetItemNameTextPrinter(void)
{
    return sUndergroundMan->itemNameTextPrinter;
}

void UndergroundMan_RemovePrinters(void)
{
    UndergroundTextPrinter_RemovePrinter(sUndergroundMan->commonTextPrinter);
    UndergroundTextPrinter_RemovePrinter(sUndergroundMan->captureFlagTextPrinter);
    UndergroundTextPrinter_RemovePrinter(sUndergroundMan->miscTextPrinter);
    UndergroundTextPrinter_RemovePrinter(sUndergroundMan->baseDecorationTextPrinter);
    UndergroundTextPrinter_RemovePrinter(sUndergroundMan->itemNameTextPrinter);
}

BOOL UndergroundMan_FormatCommonStringWith2TrainerNames(TrainerInfo *trainerInfo1, TrainerInfo *trainerInfo2, int bankEntry, String *dest)
{
    if (trainerInfo1 && trainerInfo2) {
        StringTemplate *template = StringTemplate_Default(HEAP_ID_FIELD1);
        String *fmtString = String_Init(50 * 2, HEAP_ID_FIELD1);

        StringTemplate_SetPlayerName(template, 0, trainerInfo1);
        StringTemplate_SetPlayerName(template, 1, trainerInfo2);
        MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetCommonTextPrinter()), bankEntry, fmtString);
        StringTemplate_Format(template, dest, fmtString);
        String_Free(fmtString);
        StringTemplate_Free(template);

        return TRUE;
    }

    return FALSE;
}

BOOL UndergroundMan_FormatCommonStringWithTrainerName(TrainerInfo *trainerInfo, int index, int bankEntry, String *dest)
{
    if (trainerInfo) {
        StringTemplate *template = StringTemplate_Default(HEAP_ID_FIELD1);
        String *fmtString = String_Init(50 * 2, HEAP_ID_FIELD1);

        StringTemplate_SetPlayerName(template, index, trainerInfo);
        MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetCommonTextPrinter()), bankEntry, fmtString);
        StringTemplate_Format(template, dest, fmtString);
        String_Free(fmtString);
        StringTemplate_Free(template);

        return TRUE;
    }

    return FALSE;
}

BOOL UndergroundMan_GetQueuedPlayerMessage(String *dest)
{
    if (!sUndergroundMan) {
        return FALSE;
    }

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        if (sub_02032DE0(netID)) {
            TrainerInfo *trainerInfo = CommInfo_TrainerInfo(netID);
            CommInfo_SetReceiveEnd(netID);

            if (UndergroundMan_FormatCommonStringWithTrainerName(trainerInfo, 1, UndergroundCommon_Text_PlayerHasEntered, dest)) {
                return TRUE;
            }
        }

        if (sUndergroundMan->linksTalkedTo[netID] != NETID_NONE) {
            TrainerInfo *trainerInfo = CommInfo_TrainerInfo(netID);
            TrainerInfo *linkInfo = CommInfo_TrainerInfo(sUndergroundMan->linksTalkedTo[netID]);

            sUndergroundMan->linksTalkedTo[netID] = NETID_NONE;

            if (UndergroundMan_FormatCommonStringWith2TrainerNames(trainerInfo, linkInfo, UndergroundCommon_Text_PlayerTalkedWithPlayer, dest)) {
                return TRUE;
            }
        }

        if (sUndergroundMan->talkedToVendorMessagesQueued[netID] != (u8)-1) {
            TrainerInfo *trainerInfo = CommInfo_TrainerInfo(netID);
            sUndergroundMan->talkedToVendorMessagesQueued[netID] = -1;

            if (UndergroundMan_FormatCommonStringWithTrainerName(trainerInfo, 0, UndergroundCommon_Text_PlayerTalkedWithSomeone, dest)) {
                return TRUE;
            }
        }

        if (sUndergroundMan->hasPlayerLeft[netID] == TRUE) {
            if (sUndergroundMan->leftUndergroundMessages[netID]) {
                String_Copy(dest, sUndergroundMan->leftUndergroundMessages[netID]);
                String_Free(sUndergroundMan->leftUndergroundMessages[netID]);
                sUndergroundMan->leftUndergroundMessages[netID] = NULL;
            }

            sUndergroundMan->hasPlayerLeft[netID] = FALSE;
            return TRUE;
        }
    }

    return FALSE;
}

// bad
// doesn't check for everything that could be at the coordinates
BOOL UndergroundMan_AreCoordinatesOccupied(int x, int z)
{
    CoordinatesU16 coordinates = {
        .x = x,
        .z = z
    };

    if (TerrainCollisionManager_CheckCollision(sUndergroundMan->fieldSystem, x, z)) {
        return TRUE;
    }

    if (Traps_IsTrapAtCoordinates(x, z)) {
        return TRUE;
    }

    if (UndergroundPC_GetPCOwnerNetIDAtCoordinates(&coordinates, DIR_NONE) != NETID_NONE) {
        return TRUE;
    }

    return FALSE;
}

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
