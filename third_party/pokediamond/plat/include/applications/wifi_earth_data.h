#ifndef POKEPLATINUM_APPLICATIONS_WIFI_EARTH_DATA_H
#define POKEPLATINUM_APPLICATIONS_WIFI_EARTH_DATA_H

/* Diamond/Pearl WiFiEarth application data (ov77); the layout the D/P-only functions of the overlay use */

#include <nitro.h>

#include "struct_defs/wi_fi_history.h"

#include "bg_window.h"
#include "camera.h"
#include "coordinates.h"
#include "game_options.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"

typedef struct WiFiEarthMarker {
    s16 x;
    s16 y;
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

#endif // POKEPLATINUM_APPLICATIONS_WIFI_EARTH_DATA_H
