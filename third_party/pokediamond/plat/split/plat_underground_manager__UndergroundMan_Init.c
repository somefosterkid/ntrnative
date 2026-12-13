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

#define DP_BASE_TILE_SCROLLING_MESSAGE_BOX (BASE_TILE_SCROLLING_MESSAGE_BOX - 512) // 0x1E2; Platinum: 0x3E2
#define DP_TEXT_BANK_UNDERGROUND_BASE_DECORATION 578 // Platinum: 637
#define DP_TEXT_BANK_UNDERGROUND_CAPTURE_FLAG 579 // Platinum: 638
#define DP_TEXT_BANK_UNDERGROUND_COMMON 575 // Platinum: 634
#define DP_TEXT_BANK_UNDERGROUND_NPCS 577 // Platinum: 636
#define DP_TEXT_BANK_UNDERGROUND_TRAPS 571 // Platinum: 630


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


void UndergroundMan_Init(UndergroundManager *dest, FieldSystem *fieldSystem)
{
    u8 renderDelay = Options_TextFrameDelay(SaveData_GetOptions(fieldSystem->saveData));

    sUndergroundMan = dest;
    MI_CpuFill8(sUndergroundMan, 0, sizeof(UndergroundManager));

    sUndergroundMan->fieldSystem = fieldSystem;
    sUndergroundMan->touchCooldown = 0;
    sUndergroundMan->touchedTileCoords.x = 0;
    sUndergroundMan->touchedTileCoords.z = 0;
    sUndergroundMan->resourcesPaused = 0;
    sUndergroundMan->activeRadar = RADAR_NORMAL;
    sUndergroundMan->commonTextPrinter = UndergroundTextPrinter_New(DP_TEXT_BANK_UNDERGROUND_COMMON, HEAP_ID_UNDERGROUND, fieldSystem->bgConfig, renderDelay, 500);
    sUndergroundMan->captureFlagTextPrinter = UndergroundTextPrinter_New(DP_TEXT_BANK_UNDERGROUND_CAPTURE_FLAG, HEAP_ID_UNDERGROUND, fieldSystem->bgConfig, renderDelay, 0);
    sUndergroundMan->miscTextPrinter = UndergroundTextPrinter_New(DP_TEXT_BANK_UNDERGROUND_NPCS, HEAP_ID_UNDERGROUND, fieldSystem->bgConfig, renderDelay, 1000);
    sUndergroundMan->baseDecorationTextPrinter = UndergroundTextPrinter_New(DP_TEXT_BANK_UNDERGROUND_BASE_DECORATION, HEAP_ID_UNDERGROUND, fieldSystem->bgConfig, renderDelay, 0);
    sUndergroundMan->itemNameTextPrinter = UndergroundTextPrinter_New(DP_TEXT_BANK_UNDERGROUND_TRAPS, HEAP_ID_UNDERGROUND, fieldSystem->bgConfig, renderDelay, 0);

    LoadMessageBoxGraphics(sUndergroundMan->fieldSystem->bgConfig, BG_LAYER_MAIN_3, DP_BASE_TILE_SCROLLING_MESSAGE_BOX, 10, 0, HEAP_ID_FIELD1);
    Graphics_LoadPalette(NARC_INDEX_DATA__UG_TRAP, text_window_NCLR, 0, PLTT_OFFSET(10), 4 * PALETTE_SIZE_BYTES, HEAP_ID_FIELD1);
    LoadStandardWindowGraphics(sUndergroundMan->fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_UNDERGROUND, HEAP_ID_FIELD1);

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        sUndergroundMan->linksTalkedTo[netID] = NETID_NONE;
        sUndergroundMan->talkedToVendorMessagesQueued[netID] = -1;
        sUndergroundMan->leftUndergroundMessages[netID] = NULL;
    }

    SystemFlag_SetEnteredUnderground(SaveData_GetVarsFlags(sUndergroundMan->fieldSystem->saveData));
    sUndergroundMan->sysTask = SysTask_Start(UndergroundMan_ClearPrinterIDsTask, NULL, 0);
    WirelessManager_SetDisconnectCallback(UndergroundMan_DisconnectCallback);
}
