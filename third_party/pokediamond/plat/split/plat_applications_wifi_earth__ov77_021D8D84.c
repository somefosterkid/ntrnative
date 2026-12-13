#include "applications/wifi_earth.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/menu.h"
#include "constants/versions.h"

#include "struct_defs/place_record.h"
#include "struct_defs/wi_fi_history.h"

#include "bg_window.h"
#include "camera.h"
#include "coordinates.h"
#include "easy3d.h"
#include "font.h"
#include "game_options.h"
#include "geonet_locations.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "unk_0202419C.h"
#include "wifi_history_save_data.h"

#include "res/text/bank/country_names.h"
#include "res/text/bank/wifi_earth.h"

#define WIFI_EARTH_BASE_TILE_SCROLLING_MESSAGE_BOX (512 - SCROLLING_MESSAGE_BOX_TILE_COUNT)
#define WIFI_EARTH_BASE_TILE_STANDARD_WINDOW_FRAME (WIFI_EARTH_BASE_TILE_SCROLLING_MESSAGE_BOX - STANDARD_WINDOW_TILE_COUNT)

typedef struct WiFiEarthMarker {
    CoordinatesS16 position;
    MtxFx33 transform;
    u16 recency;
    u16 country;
    u16 region;
} WiFiEarthMarker;

typedef struct WiFiEarthMarkerList {
    u32 count;
    WiFiEarthMarker markers[1024];
} WiFiEarthMarkerList;

typedef struct WiFiEarthData {
    enum HeapID heapID;
    WiFiHistory *wiFiHistory;
    Options *options;
    WiFiEarthMarkerList markers;
    BgConfig *bgConfig;
    Window messageWindow;
    Window listMenuWindow;
    Window exitButtonWindow;
    Window locationWindow;
    ListMenu *listMenu;
    StringList *menuChoices;
    Menu *menu;
    MessageLoader *messageLoader;
    int messageState;
    int messagePrinter;
    String *messageText;
    StringTemplate *locationTemplate;
    NNSG3dRenderObj globeRenderObj;
    NNSG3dResMdl *globeModel;
    NNSG3dResFileHeader *globeResource;
    NNSG3dRenderObj markerRenderObjs[5];
    NNSG3dResMdl *markerModels[5];
    NNSG3dResFileHeader *markerResources[5];
    VecFx32 renderOrigin;
    VecFx32 globeScale;
    VecFx32 rotationAngle;
    VecFx32 markerScale;
    Camera *camera;
    CameraAngle unused_BAD0;
    u16 zoomMode;
    VecFx32 lightVector;
    int renderMode;
    BOOL unread_BAEC;
    BOOL isJapanese;
    u16 canRotateFreely;
    u16 unused_BAF6;
    int touchKeys;
    int touchDragPhase;
    int lastTouchX;
    int lastTouchY;
    int touchDragX;
    int touchDragY;
    int touchHoldTimer;
    int country1;
    int region1;
    int country2;
    int region2;
    BOOL hasInteractedOutsideJapan;
    BOOL inspectMode;
} WiFiEarthData;

typedef struct WiFiEarthMenuItem {
    u32 messageId;
    u32 value;
} WiFiEarthMenuItem;

enum WiFiEarthState {
    WIFI_EARTH_STATE_INIT = 0,
    WIFI_EARTH_STATE_FADE_IN,
    WIFI_EARTH_STATE_SHOW_WELCOME_MESSAGE,
    WIFI_EARTH_STATE_SHOW_MENU_PROMPT,
    WIFI_EARTH_STATE_MENU_INPUT,
    WIFI_EARTH_STATE_SHOW_JAPAN_PROMPT,
    WIFI_EARTH_STATE_JAPAN_PROMPT_INPUT,
    WIFI_EARTH_STATE_SHOW_COUNTRY_PROMPT,
    WIFI_EARTH_STATE_COUNTRY_INPUT,
    WIFI_EARTH_STATE_SHOW_REGION_PROMPT,
    WIFI_EARTH_STATE_REGION_INPUT,
    WIFI_EARTH_STATE_SHOW_LOCATION_INFO,
    WIFI_EARTH_STATE_SHOW_CONFIRM_PROMPT,
    WIFI_EARTH_STATE_CONFIRM_INPUT,
    WIFI_EARTH_STATE_ENTER_GLOBE_VIEW,
    WIFI_EARTH_STATE_GLOBE_VIEW,
    WIFI_EARTH_STATE_ZOOM_TRANSITION,
    WIFI_EARTH_STATE_FADE_OUT,
    WIFI_EARTH_STATE_EXIT,
};

enum WiFiEarthMessageState {
    WIFI_EARTH_MESSAGE_STATE_START = 0,
    WIFI_EARTH_MESSAGE_STATE_PRINTING,
    WIFI_EARTH_MESSAGE_STATE_CONFIRM,
};

enum WiFiEarthZoomMode {
    WIFI_EARTH_ZOOM_OUT = 0,
    WIFI_EARTH_ZOOM_IN,
};

enum WiFiEarthRenderMode {
    WIFI_EARTH_RENDER_NONE = 0,
    WIFI_EARTH_RENDER_SCENE,
    WIFI_EARTH_RENDER_RESET,
};

enum WiFiEarthMenuChoice {
    WIFI_EARTH_MENU_VIEW = 0,
    WIFI_EARTH_MENU_REGISTER,
    WIFI_EARTH_MENU_CANCEL,
};

enum WiFiEarthMarkerRecency {
    WIFI_EARTH_RECENCY_NONE = 0,
    WIFI_EARTH_RECENCY_TODAY,
    WIFI_EARTH_RECENCY_PAST,
    WIFI_EARTH_RECENCY_SELF,
};

static void WiFiEarth_SetupGXBanks(void);
static void WiFiEarth_SetupGraphicsModes(void);
static void WiFiEarth_LoadGraphics(WiFiEarthData *wifiEarth, NARC *narc);
static void WiFiEarth_FreeGraphics(WiFiEarthData *wifiEarth);
static void WiFiEarth_LoadLocationMarkers(WiFiEarthData *wifiEarth);
static void WiFiEarth_AddLocationMarker(WiFiEarthData *wifiEarth, u32 index, s16 x, s16 y, u16 country, u16 region);
static void WiFiEarth_FocusPlayerLocation(WiFiEarthData *wifiEarth);
static int WiFiEarth_GetCountryIndex(int country);
static void WiFiEarth_UpdateTouchInput(WiFiEarthData *wifiEarth);
static void WiFiEarth_GetTouchDragDelta(int lastTouchX, int lastTouchY, int *xKey, int *xMagnitude, int *yKey, int *yMagnitude);
static BOOL WiFiEarth_ShowMessage(WiFiEarthData *wifiEarth, u32 entryId, BOOL autoConfirm);
static void WiFiEarth_CreateListMenu(WiFiEarthData *wifiEarth, Window *window, const WindowTemplate *windowTemplate, const ListMenuTemplate *listMenuTemplate, const WiFiEarthMenuItem *items);
static void WiFiEarth_CreateListMenuFromBank(WiFiEarthData *wifiEarth, Window *window, const WindowTemplate *windowTemplate, const ListMenuTemplate *listMenuTemplate, u32 bankId, const u8 *itemIds, u32 itemCount);
static void WiFiEarth_FreeListMenu(WiFiEarthData *wifiEarth);
static void WiFiEarth_ShowPlayerLocation(WiFiEarthData *wifiEarth);
static void WiFiEarth_ShowLocationInfo(WiFiEarthData *wifiEarth, int country, int region);
static void WiFiEarth_FreeLocationInfo(WiFiEarthData *wifiEarth);
static void WiFiEarth_ShowNearestMarker(WiFiEarthData *wifiEarth);
static void WiFiEarth_Load3DModels(WiFiEarthData *wifiEarth, NARC *narc);
static void WiFiEarth_Free3DModels(WiFiEarthData *wifiEarth);
static void WiFiEarth_ResetGlobeTransform(WiFiEarthData *wifiEarth);
static void WiFiEarth_InitCamera(WiFiEarthData *wifiEarth);
static void WiFiEarth_InitLighting(WiFiEarthData *wifiEarth);
static BOOL WiFiEarth_HandleRotationInput(WiFiEarthData *wifiEarth, int pressedKeys, int heldKeys);
static BOOL WiFiEarth_UpdateZoomTransition(WiFiEarthData *wifiEarth);
void WiFiEarth_Draw3DScene(WiFiEarthData *wifiEarth);
void WiFiEarth_BuildViewRotationMatrix(MtxFx33 *matrix, VecFx32 *angle);
static void WiFiEarth_BuildMarkerOrientationMatrix(MtxFx33 *matrix, VecFx32 *position);
static void WiFiEarth_NormalizeAngle(Vec2s32 *angle);
static u32 WiFiEarth_GetAngularDistance(const Vec2s32 *a, const Vec2s32 *b);
void sub_02000EC4(FSOverlayID param0, const ApplicationManagerTemplate *param1);

extern const BgTemplate sWindowBgTemplate;

extern const BgTemplate sBackgroundBgTemplate;

extern const WindowTemplate sMessageWindowTemplate;

extern const WindowTemplate sYesNoWindowTemplate;

extern const WindowTemplate sMainMenuWindowTemplate;

extern const WindowTemplate sSelectionListWindowTemplate;

extern const WindowTemplate sLocationInfoWindowTemplate;

extern const WindowTemplate sExitButtonWindowTemplate;

extern const WiFiEarthMenuItem sMainMenuItems[3];

extern const ListMenuTemplate sMainMenuListTemplate;

extern const ListMenuTemplate sSelectionListTemplate;

BOOL WiFiEarth_Init(ApplicationManager *appMan, int *unused);

BOOL WiFiEarth_Main(ApplicationManager *appMan, int *state);

BOOL WiFiEarth_Exit(ApplicationManager *appMan, int *unused);

void WiFiEarth_SetupGXBanks(void);

void WiFiEarth_SetupGraphicsModes(void);

void WiFiEarth_LoadLocationMarkers(WiFiEarthData *wifiEarth);

void WiFiEarth_AddLocationMarker(WiFiEarthData *wifiEarth, u32 index, s16 x, s16 y, u16 country, u16 region);

void WiFiEarth_FocusPlayerLocation(WiFiEarthData *wifiEarth);

int WiFiEarth_GetCountryIndex(int country);

void WiFiEarth_UpdateTouchInput(WiFiEarthData *wifiEarth);

void WiFiEarth_GetTouchDragDelta(int lastTouchX, int lastTouchY, int *xKey, int *xMagnitude, int *yKey, int *yMagnitude);

void WiFiEarth_LoadGraphics(WiFiEarthData *wifiEarth, NARC *narc);

void WiFiEarth_FreeGraphics(WiFiEarthData *wifiEarth);

BOOL WiFiEarth_ShowMessage(WiFiEarthData *wifiEarth, u32 entryId, BOOL autoConfirm);

void WiFiEarth_SetCursorPos(ListMenu *listMenu, u32 unused, u8 mute);

void WiFiEarth_CreateListMenu(WiFiEarthData *wifiEarth, Window *window, const WindowTemplate *windowTemplate, const ListMenuTemplate *listMenuTemplate, const WiFiEarthMenuItem *items);

void WiFiEarth_CreateListMenuFromBank(WiFiEarthData *wifiEarth, Window *window, const WindowTemplate *windowTemplate, const ListMenuTemplate *listMenuTemplate, u32 bankId, const u8 *itemIds, u32 itemCount);

void WiFiEarth_FreeListMenu(WiFiEarthData *wifiEarth);

void WiFiEarth_ShowPlayerLocation(WiFiEarthData *wifiEarth);

void WiFiEarth_ShowLocationInfo(WiFiEarthData *wifiEarth, int country, int region);

void WiFiEarth_FreeLocationInfo(WiFiEarthData *wifiEarth);

void WiFiEarth_ShowNearestMarker(WiFiEarthData *wifiEarth);

void WiFiEarth_Load3DModels(WiFiEarthData *wifiEarth, NARC *narc);

void WiFiEarth_Free3DModels(WiFiEarthData *wifiEarth);

void WiFiEarth_ResetGlobeTransform(WiFiEarthData *wifiEarth);

void WiFiEarth_InitCamera(WiFiEarthData *wifiEarth);

void WiFiEarth_InitLighting(WiFiEarthData *wifiEarth);

void WiFiEarth_BuildViewRotationMatrix(MtxFx33 *matrix, VecFx32 *angle);

void WiFiEarth_BuildMarkerOrientationMatrix(MtxFx33 *matrix, VecFx32 *position);

BOOL WiFiEarth_HandleRotationInput(WiFiEarthData *wifiEarth, int pressedKeys, int heldKeys);

BOOL WiFiEarth_UpdateZoomTransition(WiFiEarthData *wifiEarth);

void WiFiEarth_Draw3DScene(WiFiEarthData *wifiEarth)
{
    MtxFx33 viewRotation = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };

    switch (wifiEarth->renderMode) {
    case WIFI_EARTH_RENDER_NONE:
        break;
    case WIFI_EARTH_RENDER_RESET:
        G3_ResetG3X();
        G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
        wifiEarth->renderMode = WIFI_EARTH_RENDER_NONE;
        break;
    case WIFI_EARTH_RENDER_SCENE:
        G3_ResetG3X();
        Camera_ComputeViewMatrix();

        WiFiEarth_BuildViewRotationMatrix(&viewRotation, &wifiEarth->rotationAngle);
        Easy3D_DrawRenderObj(&wifiEarth->globeRenderObj, &wifiEarth->renderOrigin, &viewRotation, &wifiEarth->globeScale);

        MtxFx33 identity = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };
        Easy3D_DrawRenderObj(&wifiEarth->markerRenderObjs[4], &wifiEarth->renderOrigin, &identity, &wifiEarth->markerScale);

        MtxFx33 markerTransform = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };

        for (int i = 0; i < wifiEarth->markers.count; i++) {
            MTX_Concat33(&wifiEarth->markers.markers[i].transform, &viewRotation, &markerTransform);

            if (wifiEarth->markers.markers[i].recency != WIFI_EARTH_RECENCY_NONE) {
                Easy3D_DrawRenderObj(&wifiEarth->markerRenderObjs[wifiEarth->markers.markers[i].recency], &wifiEarth->renderOrigin, &markerTransform, &wifiEarth->markerScale);
            }
        }

        G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
        break;
    }
}

BOOL WiFiEarth_GetLocationNames(int country, int region, String *countryName, String *regionName, enum HeapID heapID);

BOOL WiFiEarth_CountryHasRegions(int country);

void WiFiEarth_NormalizeAngle(Vec2s32 *angle);

u32 WiFiEarth_GetAngularDistance(const Vec2s32 *a, const Vec2s32 *b);
