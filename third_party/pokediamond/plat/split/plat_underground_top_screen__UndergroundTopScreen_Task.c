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


void UndergroundTopScreen_Task(SysTask *sysTask, void *data)
{
    UndergroundTopScreenContext *ctx = data;
    BgConfig *bgConfig = ctx->bgConfig;

    sUnused = ctx;

    switch (ctx->state) {
    case TOP_SCREEN_STATE_INIT:
        UndergroundTopScreen_InitBackgrounds(bgConfig, &ctx->window);
        UndergroundMap_InitPlayerPositions(ctx->playerCoords, ctx->playerMarkers);
        MessageQueue_Init(&ctx->messageQueue);
        ctx->state++;
        break;
    case TOP_SCREEN_STATE_INIT_SPRITES:
        UndergroundMap_InitSpriteResources(ctx);
        SpriteResourcesHeader_Init(
            &ctx->resourceData,
            UG_TOP_SCREEN_RESOURCE_ID,
            UG_TOP_SCREEN_RESOURCE_ID,
            UG_TOP_SCREEN_RESOURCE_ID,
            UG_TOP_SCREEN_RESOURCE_ID,
            -1,
            -1,
            FALSE,
            0,
            ctx->spriteResourceCollection[SPRITE_RESOURCE_CHAR],
            ctx->spriteResourceCollection[SPRITE_RESOURCE_PLTT],
            ctx->spriteResourceCollection[SPRITE_RESOURCE_CELL],
            ctx->spriteResourceCollection[SPRITE_RESOURCE_ANIM],
            NULL,
            NULL);

        AffineSpriteListTemplate template;

        template.list = ctx->spriteList;
        template.resourceData = &ctx->resourceData;
        template.position.x = FX32_CONST(32);
        template.position.y = FX32_CONST(96) + (HW_LCD_HEIGHT << FX32_SHIFT);
        template.position.z = 0;
        template.affineScale.x = FX32_ONE;
        template.affineScale.y = FX32_ONE;
        template.affineScale.z = FX32_ONE;
        template.affineZRotation = 0;
        template.priority = 0;
        template.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
        template.heapID = HEAP_ID_FIELD1;

        for (int netID = 0; netID < MAX_CONNECTED_PLAYERS; netID++) {
            ctx->playerMarkerSprites[netID] = SpriteList_AddAffine(&template);
            Sprite_SetAnimateFlag(ctx->playerMarkerSprites[netID], TRUE);
            Sprite_SetDrawFlag(ctx->playerMarkerSprites[netID], FALSE);

            // 0 refers to the current player here, not the host
            // the relevant indices are swapped in UndergroundMap_FetchPlayerPositions below
            if (netID == 0) {
                Sprite_SetAnim(ctx->playerMarkerSprites[netID], MARKER_ANIM_CURRENT_PLAYER);
            }
        }

        for (int i = 0; i < MAX_RADAR_BLIPS + 1; i++) {
            ctx->otherMarkerSprites[i] = SpriteList_AddAffine(&template);
            Sprite_SetAnimateFlag(ctx->otherMarkerSprites[i], TRUE);
            Sprite_SetDrawFlag(ctx->otherMarkerSprites[i], FALSE);
            Sprite_SetAnim(ctx->otherMarkerSprites[i], MARKER_ANIM_PINK_DOT_UNUSED);
        }

        GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, TRUE);
        ctx->state++;
        break;
    case TOP_SCREEN_STATE_FRAME_DELAY:
        ctx->state++;
        break;
    case TOP_SCREEN_STATE_TOGGLE_LAYERS:
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, TRUE);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, FALSE);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, FALSE);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, TRUE);
        Bg_MaskPalette(BG_LAYER_SUB_0, 0);
        ctx->state++;
        break;
    case TOP_SCREEN_STATE_FRAME_DELAY_2:
        ctx->state++;
        break;
    case TOP_SCREEN_STATE_MAIN:
        UndergroundMap_FetchPlayerPositions(ctx->parent->playerAvatar, ctx->playerCoords, ctx->playerMarkers);
        UndergroundMap_DrawPlayerMarkers(ctx->playerMarkers, ctx->playerMarkerSprites);
        UndergroundMap_FetchRadarAndBaseInfo(ctx->otherMarkers);
        UndergroundMap_DrawRadarAndBaseMarkers(ctx->otherMarkers, ctx->otherMarkerSprites);
        UndergroundTopScreen_HandleMessageQueue(ctx->bgConfig, &ctx->window, &ctx->printerID, &ctx->messageState, &ctx->messageTimer, &ctx->messageQueue);
        SpriteList_Update(ctx->spriteList);
        break;
    case TOP_SCREEN_STATE_FINISH_AFTER_TEXT:
        if (FieldMessage_FinishedPrinting(ctx->printerID)) {
            ctx->state++;
        }
        break;
    case TOP_SCREEN_STATE_CLEANUP:
        SpriteTransfer_ResetCharTransfer(ctx->spriteResources[SPRITE_RESOURCE_CHAR]);
        SpriteTransfer_ResetPlttTransfer(ctx->spriteResources[SPRITE_RESOURCE_PLTT]);

        for (int resourceType = SPRITE_RESOURCE_CHAR; resourceType < MAX_SPRITE_RESOURCE_GEN4; resourceType++) {
            SpriteResourceCollection_Delete(ctx->spriteResourceCollection[resourceType]);
        }

        SpriteList_Delete(ctx->spriteList);
        Window_EraseMessageBox(&ctx->window, FALSE);
        Window_Remove(&ctx->window);
        Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_SUB_3);

        UndergroundTopScreen_FreeBackgrounds(bgConfig);
        MessageQueue_Free(&ctx->messageQueue);

        ctx->state++;
        break;
    case TOP_SCREEN_STATE_EXIT:
        ctx->parent->ugTopScreenCtx = NULL;
        SysTask_FinishAndFreeParam(sysTask);
        break;
    }
}
