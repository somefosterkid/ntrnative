#include "pch/global_pch.h"
#include "underground/top_screen.h"

#include <nitro.h>
#include <string.h>

#include "constants/charcode.h"

#include "field/field_system.h"
#include "underground/manager.h"
#include "underground/struct_underground_top_screen_context_decl.h"

#include "bg_window.h"
#include "comm_player_manager.h"
#include "communication_system.h"
#include "field_message.h"
#include "graphics.h"
#include "gx_layers.h"
#include "math_util.h"
#include "narc.h"
#include "player_avatar.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/trap_effects/trap_effects.naix"
#include "res/graphics/underground_top_screen/underground_top_screen.naix"

#define MAX_QUEUE_SIZE 32

#define MAP_MIN_X (TILE_WIDTH_PIXELS * 7 + 4)
#define MAP_MIN_Y (TILE_HEIGHT_PIXELS + 1)

#define MAP_WIDTH  (TILE_WIDTH_PIXELS * 17 + 2)
#define MAP_HEIGHT (TILE_HEIGHT_PIXELS * 16)

#define TEMP_STRING_SIZE 80

#define UG_TOP_SCREEN_RESOURCE_ID 1000

enum TopScreenState {
    TOP_SCREEN_STATE_INIT = 0,
    TOP_SCREEN_STATE_INIT_SPRITES,
    TOP_SCREEN_STATE_FRAME_DELAY,
    TOP_SCREEN_STATE_TOGGLE_LAYERS,
    TOP_SCREEN_STATE_FRAME_DELAY_2,
    TOP_SCREEN_STATE_MAIN,
    TOP_SCREEN_STATE_FINISH_AFTER_TEXT,
    TOP_SCREEN_STATE_CLEANUP,
    TOP_SCREEN_STATE_EXIT,
};

enum MessageState {
    MESSAGE_STATE_FETCH_AND_PRINT = 0,
    MESSAGE_STATE_WAIT_FOR_PRINTER,
    MESSAGE_STATE_WAIT_FOR_NEW_MESSAGE,
};

typedef struct MessageQueue {
    String *queuedLines[MAX_QUEUE_SIZE];
    String *tempString;
    String *tempStringLines[2];
    int endIndex;
    int currentIndex;
    charcode_t tempStringChars[TEMP_STRING_SIZE];
} MessageQueue;

typedef struct PlayerMarkerData {
    int x;
    int z;
    int lifetime;
} PlayerMarkerData;

typedef struct OtherMarkerData {
    int x;
    int z;
    int animID;
    int prevAnimID;
} OtherMarkerData;

struct UndergroundTopScreenContext_t {
    int state;
    CoordinatesInt playerCoords[MAX_CONNECTED_PLAYERS];
    PlayerMarkerData playerMarkers[MAX_CONNECTED_PLAYERS];
    OtherMarkerData otherMarkers[MAX_RADAR_BLIPS + 1];
    FieldSystem *parent;
    BgConfig *bgConfig;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    SpriteResourceCollection *spriteResourceCollection[MAX_SPRITE_RESOURCE_GEN4];
    SpriteResource *spriteResources[MAX_SPRITE_RESOURCE_GEN4];
    SpriteResourcesHeader resourceData;
    Sprite *playerMarkerSprites[MAX_CONNECTED_PLAYERS];
    Sprite *otherMarkerSprites[MAX_RADAR_BLIPS + 1];
    Window window;
    int printerID;
    int messageState;
    int messageTimer;
    MessageQueue messageQueue;
};

extern int positionsDummy[MAX_CONNECTED_PLAYERS][2];

void UndergroundTopScreen_InitBackgrounds(BgConfig *bgConfig, Window *window);
void UndergroundMap_InitSpriteResources(UndergroundTopScreenContext *ctx);
void UndergroundMap_FetchPlayerPositions(PlayerAvatar *const playerAvatar, CoordinatesInt playerCoords[], PlayerMarkerData markerData[]);
void UndergroundMap_InitPlayerPositions(CoordinatesInt playerCoords[], PlayerMarkerData markerData[]);
void UndergroundMap_DrawPlayerMarkers(PlayerMarkerData markerData[], Sprite *sprites[]);
void UndergroundTopScreen_FreeBackgrounds(BgConfig *bgConfig);
void UndergroundTopScreen_HandleMessageQueue(BgConfig *unused, Window *window, int *printerID, int *state, int *timer, MessageQueue *queue);
void MessageQueue_Init(MessageQueue *queue);
void MessageQueue_Free(MessageQueue *queue);
BOOL MessageQueue_TryEnqueue(MessageQueue *queue, String *message);
String *MessageQueue_Dequeue(MessageQueue *queue);
BOOL MessageQueue_IsEmpty(MessageQueue *queue);
void UndergroundMap_DrawRadarAndBaseMarkers(OtherMarkerData markerData[], Sprite *sprites[]);
void UndergroundMap_FetchRadarAndBaseInfo(OtherMarkerData markerData[]);

extern UndergroundTopScreenContext *sUnused;

void UndergroundTopScreen_Task(SysTask *sysTask, void *data);


void UndergroundTopScreen_InitBackgrounds(BgConfig *bgConfig, Window *window);

void UndergroundMap_InitSpriteResources(UndergroundTopScreenContext *ctx)
{
    ctx->spriteList = SpriteList_InitRendering(MAX_CONNECTED_PLAYERS + MAX_RADAR_BLIPS + 1, &ctx->g2dRenderer, HEAP_ID_FIELD1);

    for (int resourceType = SPRITE_RESOURCE_CHAR; resourceType < MAX_SPRITE_RESOURCE_GEN4; resourceType++) {
        ctx->spriteResourceCollection[resourceType] = SpriteResourceCollection_New(1, resourceType, HEAP_ID_FIELD1);
    }

    ctx->spriteResources[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTiles(ctx->spriteResourceCollection[SPRITE_RESOURCE_CHAR], NARC_INDEX_DATA__UNDERG_RADAR, map_markers_NCGR, FALSE, 1000, NNS_G2D_VRAM_TYPE_2DSUB, HEAP_ID_FIELD1);
    ctx->spriteResources[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPalette(ctx->spriteResourceCollection[SPRITE_RESOURCE_PLTT], NARC_INDEX_DATA__UNDERG_RADAR, map_markers_NCLR, FALSE, 1000, NNS_G2D_VRAM_TYPE_2DSUB, 2, HEAP_ID_FIELD1);
    ctx->spriteResources[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_Add(ctx->spriteResourceCollection[SPRITE_RESOURCE_CELL], NARC_INDEX_DATA__UNDERG_RADAR, map_markers_cell_NCER, FALSE, 1000, SPRITE_RESOURCE_CELL, HEAP_ID_FIELD1);
    ctx->spriteResources[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_Add(ctx->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NARC_INDEX_DATA__UNDERG_RADAR, map_markers_anim_NANR, FALSE, 1000, SPRITE_RESOURCE_ANIM, HEAP_ID_FIELD1);

    SpriteTransfer_RequestCharAtEnd(ctx->spriteResources[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_RequestPlttFreeSpace(ctx->spriteResources[SPRITE_RESOURCE_PLTT]);
}
