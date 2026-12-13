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

void UndergroundMap_InitPlayerPositions(CoordinatesInt playerCoords[], PlayerMarkerData markerData[]);

void UndergroundMap_FetchPlayerPositions(PlayerAvatar *const playerAvatar, CoordinatesInt playerCoords[], PlayerMarkerData markerData[]);

void UndergroundMap_DrawPlayerMarkers(PlayerMarkerData markerData[], Sprite *sprites[]);

void UndergroundMap_FetchRadarAndBaseInfo(OtherMarkerData markerData[]);

void UndergroundMap_DrawRadarAndBaseMarkers(OtherMarkerData markerData[], Sprite *sprites[]);

UndergroundTopScreenContext *UndergroundTopScreen_StartTask(FieldSystem *fieldSystem);

void UndergroundTopScreen_EndTask(UndergroundTopScreenContext *ctx);

void UndergroundTopScreen_FreeBackgrounds(BgConfig *bgConfig);

void UndergroundTopScreen_InitBackgrounds(BgConfig *bgConfig, Window *window);

void UndergroundMap_InitSpriteResources(UndergroundTopScreenContext *ctx);

void UndergroundTopScreen_HandleMessageQueue(BgConfig *unused, Window *window, int *printerID, int *state, int *timer, MessageQueue *queue)
{
    while (UndergroundMan_GetQueuedMessage(queue->tempString)) {
        MessageQueue_TryEnqueue(queue, queue->tempString);
    }

    switch (*state) {
    case MESSAGE_STATE_FETCH_AND_PRINT:
        String *message;
        if ((message = MessageQueue_Dequeue(queue)) != NULL) {
            *printerID = Text_AddPrinterWithParams(window, FONT_MESSAGE, message, 0, 16, TEXT_SPEED_FAST, NULL);
            *state = MESSAGE_STATE_WAIT_FOR_PRINTER;
        }
        break;
    case MESSAGE_STATE_WAIT_FOR_PRINTER:
        if (FieldMessage_FinishedPrinting(*printerID)) {
            *state = MESSAGE_STATE_WAIT_FOR_NEW_MESSAGE;
            *timer = 0;
        }
        break;
    case MESSAGE_STATE_WAIT_FOR_NEW_MESSAGE:
        if (!MessageQueue_IsEmpty(queue)) {
            Window_Scroll(window, SCROLL_DIRECTION_UP, 2, 0);
            Window_CopyToVRAM(window);

            if (++(*timer) >= 8) {
                *timer = 0;
                *state = MESSAGE_STATE_FETCH_AND_PRINT;
            }
        }
        break;
    }
}

void MessageQueue_Init(MessageQueue *queue)
{
    for (int i = 0; i < MAX_QUEUE_SIZE; i++) {
        queue->queuedLines[i] = String_Init(50 * 2, HEAP_ID_FIELD1);
    }

    queue->endIndex = 0;
    queue->currentIndex = 0;
    queue->tempString = String_Init(50 * 2, HEAP_ID_FIELD1);

    for (int i = 0; i < SNELEMS(queue->tempStringLines); i++) {
        queue->tempStringLines[i] = String_Init(TEMP_STRING_SIZE, HEAP_ID_FIELD1);
    }
}

void MessageQueue_Free(MessageQueue *queue)
{
    for (int i = 0; i < MAX_QUEUE_SIZE; i++) {
        String_Free(queue->queuedLines[i]);
    }

    String_Free(queue->tempString);

    for (int i = 0; i < SNELEMS(queue->tempStringLines); i++) {
        String_Free(queue->tempStringLines[i]);
    }
}

int MessageQueue_SplitMessage(MessageQueue *queue, String *message)
{
    String_ToChars(message, queue->tempStringChars, TEMP_STRING_SIZE);

    int newlineCount = 0;
    int i = 0;
    int newlineIndex;

    while (queue->tempStringChars[i] != CHAR_EOS) {
        if (queue->tempStringChars[i] == CHAR_CR) {
            newlineCount++;
            newlineIndex = i;
        }

        i++;
    }

    GF_ASSERT(newlineCount < SNELEMS(queue->tempStringLines));

    if (newlineCount == 0) {
        String_Copy(queue->tempStringLines[0], message);
        return 1;
    } else {
        queue->tempStringChars[newlineIndex] = CHAR_EOS;
        String_CopyChars(queue->tempStringLines[0], queue->tempStringChars);
        String_CopyChars(queue->tempStringLines[1], &queue->tempStringChars[newlineIndex + 1]);
        return 2;
    }
}

BOOL MessageQueue_TryEnqueue(MessageQueue *queue, String *message)
{
    int lineCount = MessageQueue_SplitMessage(queue, message);
    int index = queue->endIndex;

    for (int i = 0; i < lineCount; i++) {
        if (++index == MAX_QUEUE_SIZE) {
            index = 0;
        }

        if (index == queue->currentIndex) {
            return FALSE;
        }
    }

    for (int i = 0; i < lineCount; i++) {
        String_Copy(queue->queuedLines[queue->endIndex], queue->tempStringLines[i]);
        queue->endIndex++;

        if (queue->endIndex == MAX_QUEUE_SIZE) {
            queue->endIndex = 0;
        }
    }

    return TRUE;
}

String *MessageQueue_Dequeue(MessageQueue *queue)
{
    if (queue->endIndex != queue->currentIndex) {
        int index = queue->currentIndex;

        if (++queue->currentIndex == MAX_QUEUE_SIZE) {
            queue->currentIndex = 0;
        }

        return queue->queuedLines[index];
    }

    return NULL;
}

BOOL MessageQueue_IsEmpty(MessageQueue *queue)
{
    return queue->endIndex == queue->currentIndex;
}
