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

void UndergroundMap_InitPlayerPositions(CoordinatesInt playerCoords[], PlayerMarkerData markerData[])
{
    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        playerCoords[netID].x = 0;
        playerCoords[netID].z = 0;
        markerData[netID].x = 0;
        markerData[netID].z = 0;
        markerData[netID].lifetime = 0;

        positionsDummy[netID][0] = LCRNG_Next() % 500 + 50;
        positionsDummy[netID][1] = LCRNG_Next() % 500 + 50;
    }
}

void UndergroundMap_FetchPlayerPositions(PlayerAvatar *const playerAvatar, CoordinatesInt playerCoords[], PlayerMarkerData markerData[])
{
    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        playerCoords[netID].x = CommPlayer_GetXIfActive(netID);
        playerCoords[netID].z = CommPlayer_GetZIfActive(netID);
    }

    if (CommSys_IsInitialized()) {
        if (!CommSys_IsPlayerConnected(CommSys_CurNetId())) {
            playerCoords[0].x = PlayerAvatar_GetXPos(playerAvatar);
            playerCoords[0].z = PlayerAvatar_GetZPos(playerAvatar);
        } else {
            int xTemp = playerCoords[0].x;
            int zTemp = playerCoords[0].z;
            playerCoords[0].x = playerCoords[CommSys_CurNetId()].x;
            playerCoords[0].z = playerCoords[CommSys_CurNetId()].z;
            playerCoords[CommSys_CurNetId()].x = xTemp;
            playerCoords[CommSys_CurNetId()].z = zTemp;
        }
    }

    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        if (!UndergroundMan_AreCoordinatesInSecretBase(playerCoords[netID].x, playerCoords[netID].z)) {
            markerData[netID].x = playerCoords[netID].x - UNDERGROUND_MAIN_AREA_START_X;
            markerData[netID].z = playerCoords[netID].z - UNDERGROUND_MAIN_AREA_START_Z;
            markerData[netID].lifetime = 60;
        } else {
            if (markerData[netID].lifetime != 0) {
                if (markerData[netID].x >= 0) {
                    markerData[netID].lifetime--;
                }
            }
        }
    }
}

void UndergroundMap_DrawPlayerMarkers(PlayerMarkerData markerData[], Sprite *sprites[])
{
    for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
        if (markerData[netID].lifetime != 0) {
            VecFx32 pos;

            pos.x = (MAP_MIN_X + markerData[netID].x * MAP_WIDTH / (UNDERGROUND_MAIN_AREA_WIDTH + 1)) * FX32_ONE;
            pos.y = (MAP_MIN_Y + markerData[netID].z * MAP_HEIGHT / (UNDERGROUND_MAIN_AREA_DEPTH + 1)) * FX32_ONE + (HW_LCD_HEIGHT << FX32_SHIFT);
            pos.z = FX32_ONE;

            Sprite_SetPosition(sprites[netID], &pos);
            Sprite_SetDrawFlag(sprites[netID], TRUE);
        } else {
            Sprite_SetDrawFlag(sprites[netID], FALSE);
        }
    }
}

void UndergroundMap_FetchRadarAndBaseInfo(OtherMarkerData markerData[])
{
    for (int i = 0; i < MAX_RADAR_BLIPS + 1; i++) {
        int x = UndergroundMan_GetRadarItemXCoord(i);
        int z = UndergroundMan_GetRadarItemZCoord(i);
        int animID = UndergroundMan_GetRadarItemAnimID(i);

        if (!UndergroundMan_AreCoordinatesInSecretBase(x, z)) {
            markerData[i].x = x - UNDERGROUND_MAIN_AREA_START_X;
            markerData[i].z = z - UNDERGROUND_MAIN_AREA_START_Z;
            markerData[i].animID = animID;
        } else {
            markerData[i].x = 0;
            markerData[i].z = 0;
            markerData[i].animID = 0;
        }
    }
}

void UndergroundMap_DrawRadarAndBaseMarkers(OtherMarkerData markerData[], Sprite *sprites[])
{
    for (int i = 0; i < MAX_RADAR_BLIPS + 1; i++) {
        if (markerData[i].x != 0) {
            VecFx32 pos;

            pos.x = (MAP_MIN_X + markerData[i].x * MAP_WIDTH / (UNDERGROUND_MAIN_AREA_WIDTH + 1)) * FX32_ONE;
            pos.y = (MAP_MIN_Y + markerData[i].z * MAP_HEIGHT / (UNDERGROUND_MAIN_AREA_DEPTH + 1)) * FX32_ONE + (HW_LCD_HEIGHT << FX32_SHIFT);
            pos.z = FX32_ONE;

            Sprite_SetPosition(sprites[i], &pos);

            if (markerData[i].animID != markerData[i].prevAnimID) {
                if (markerData[i].animID != 0) {
                    Sprite_SetAnim(sprites[i], markerData[i].animID);
                    Sprite_SetDrawFlag(sprites[i], TRUE);
                } else {
                    Sprite_SetDrawFlag(sprites[i], FALSE);
                }
            }
        } else {
            Sprite_SetDrawFlag(sprites[i], FALSE);
        }

        markerData[i].prevAnimID = markerData[i].animID;
    }
}

UndergroundTopScreenContext *UndergroundTopScreen_StartTask(FieldSystem *fieldSystem)
{
    SysTask *sysTask = SysTask_StartAndAllocateParam(UndergroundTopScreen_Task, sizeof(UndergroundTopScreenContext), 4, HEAP_ID_FIELD1);
    UndergroundTopScreenContext *ctx = SysTask_GetParam(sysTask);

    ctx->parent = fieldSystem;
    ctx->bgConfig = fieldSystem->bgConfig;

    return ctx;
}

void UndergroundTopScreen_EndTask(UndergroundTopScreenContext *ctx)
{
    if (ctx->state == TOP_SCREEN_STATE_MAIN) {
        ctx->state = TOP_SCREEN_STATE_FINISH_AFTER_TEXT;
    } else {
        GF_ASSERT("FALSE");
    }
}

void UndergroundTopScreen_FreeBackgrounds(BgConfig *bgConfig)
{
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_SUB_0);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_SUB_1);
}

void UndergroundTopScreen_InitBackgrounds(BgConfig *bgConfig, Window *window);

void UndergroundMap_InitSpriteResources(UndergroundTopScreenContext *ctx);

void UndergroundTopScreen_HandleMessageQueue(BgConfig *unused, Window *window, int *printerID, int *state, int *timer, MessageQueue *queue);

void MessageQueue_Init(MessageQueue *queue);

void MessageQueue_Free(MessageQueue *queue);

int MessageQueue_SplitMessage(MessageQueue *queue, String *message);

BOOL MessageQueue_TryEnqueue(MessageQueue *queue, String *message);

String *MessageQueue_Dequeue(MessageQueue *queue);

BOOL MessageQueue_IsEmpty(MessageQueue *queue);
