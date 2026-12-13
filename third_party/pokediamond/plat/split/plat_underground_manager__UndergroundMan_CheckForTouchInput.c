#include "pch/global_pch.h"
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


BOOL UndergroundMan_CheckForTouchInput(void)
{
    if (sUndergroundMan->interactCooldown != 0 && sUndergroundMan->touchCooldown != 0) {
        return FALSE;
    }

    if (gSystem.touchPressed) {
        sUndergroundMan->touchCooldown = 30;

        if (!sUndergroundMan->resourcesPaused) {
            if (CommPlayerMan_IsFieldSystemActive() && !UndergroundPlayer_IsAffectedByTrap(CommSys_CurNetId())) {
                if (CommSys_CheckError()) {
                    return FALSE;
                }

                if (CommPlayer_GetMovementTimer(CommSys_CurNetId()) != 0) {
                    return FALSE;
                }

                VecFx32 pos;
                pos = ov5_GetPositionFromTouchCoordinates(gSystem.touchX, gSystem.touchY, sUndergroundMan->fieldSystem->unk_8C);
                int x, z;
                LandData_ObjectPosToTilePos(pos.x, pos.z, &x, &z);
                CoordinatesU16 touchedTileCoords = {
                    .x = x,
                    .z = z
                };

                sUndergroundMan->touchCoordinates.x = gSystem.touchX;
                sUndergroundMan->touchCoordinates.y = gSystem.touchY;
                sUndergroundMan->touchedTileCoords.x = x;
                sUndergroundMan->touchedTileCoords.z = z;

                CommSys_SendData(48, &touchedTileCoords, sizeof(CoordinatesU16));

                return TRUE;
            }
        }
    }

    if (sUndergroundMan->touchCooldown > 0) {
        sUndergroundMan->touchCooldown--;
    }

    return FALSE;
}
