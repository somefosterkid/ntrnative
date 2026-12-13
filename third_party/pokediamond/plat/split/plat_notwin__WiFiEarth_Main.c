/* WiFiEarth_Main: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/wifi_earth.h"
#include "applications/wifi_earth_data.h"
#include "bg_window.h"
#include "constants/colors.h"
#include "constants/menu.h"
#include "constants/narc.h"
#include "generated/fade_types.h"
#include "geonet_locations.h"
#include "gx_layers.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "nitro/gx/gx.h"
#include "nitro/pad/common/pad.h"
#include "overlay_manager.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "system.h"
#include "wifi_history_save_data.h"

extern const WindowTemplate ov77_021D8F18;
extern const WindowTemplate ov77_021D8F20;
extern const WindowTemplate ov77_021D8F38;
extern const ListMenuTemplate ov77_021D8FB4;
extern const ListMenuTemplate ov77_021D8FD4;
extern const WiFiEarthMenuItem ov77_021D8F64[];
void WiFiEarth_CreateListMenu(WiFiEarthData *wifiEarth, Window *window, const WindowTemplate *windowTemplate, const ListMenuTemplate *listMenuTemplate, const WiFiEarthMenuItem *items);
void WiFiEarth_CreateListMenuFromBank(WiFiEarthData *wifiEarth, Window *window, const WindowTemplate *windowTemplate, const ListMenuTemplate *listMenuTemplate, u32 bankId, const u8 *itemIds, u32 itemCount);
void WiFiEarth_Draw3DScene(WiFiEarthData *wifiEarth);
void WiFiEarth_FocusPlayerLocation(WiFiEarthData *wifiEarth);
void WiFiEarth_Free3DModels(WiFiEarthData *wifiEarth);
void WiFiEarth_FreeGraphics(WiFiEarthData *wifiEarth);
void WiFiEarth_FreeListMenu(WiFiEarthData *wifiEarth);
void WiFiEarth_FreeLocationInfo(WiFiEarthData *wifiEarth);
BOOL WiFiEarth_HandleRotationInput(WiFiEarthData *wifiEarth, int pressedKeys, int heldKeys);
void WiFiEarth_InitCamera(WiFiEarthData *wifiEarth);
void WiFiEarth_InitLighting(WiFiEarthData *wifiEarth);
void WiFiEarth_Load3DModels(WiFiEarthData *wifiEarth);
void WiFiEarth_LoadGraphics(WiFiEarthData *wifiEarth);
void WiFiEarth_ResetGlobeTransform(WiFiEarthData *wifiEarth);
void WiFiEarth_ShowLocationInfo(WiFiEarthData *wifiEarth, int country, int region);
BOOL WiFiEarth_ShowMessage(WiFiEarthData *wifiEarth, u32 entryId, BOOL autoConfirm);
void WiFiEarth_ShowNearestMarker(WiFiEarthData *wifiEarth);
void WiFiEarth_ShowPlayerLocation(WiFiEarthData *wifiEarth);
void WiFiEarth_UpdateTouchInput(WiFiEarthData *wifiEarth);
BOOL WiFiEarth_UpdateZoomTransition(WiFiEarthData *wifiEarth);

BOOL WiFiEarth_Main(ApplicationManager *appMan, int *state)
{
    WiFiEarthData *wifiEarth = ApplicationManager_Data(appMan);
    BOOL done = FALSE;

    switch (*state) {
    case WIFI_EARTH_STATE_INIT:
        wifiEarth->messageLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x13E, wifiEarth->heapID);

        WiFiEarth_Load3DModels(wifiEarth);
        WiFiEarth_LoadGraphics(wifiEarth);

        wifiEarth->unread_BAEC = 0;

        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, wifiEarth->heapID);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 1);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 1);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 1);
        *state = WIFI_EARTH_STATE_FADE_IN;
        break;
    case WIFI_EARTH_STATE_FADE_IN:
        if (IsScreenFadeDone() == TRUE) {
            *state = WIFI_EARTH_STATE_SHOW_WELCOME_MESSAGE;
        }
        break;
    case WIFI_EARTH_STATE_SHOW_WELCOME_MESSAGE:
        if (WiFiEarth_ShowMessage(wifiEarth, 0, TRUE) == TRUE) {
            if (wifiEarth->country1 == 0) {
                *state = WIFI_EARTH_STATE_SHOW_MENU_PROMPT;
            } else {
                *state = WIFI_EARTH_STATE_ENTER_GLOBE_VIEW;
            }
        }
        break;
    case WIFI_EARTH_STATE_SHOW_MENU_PROMPT:
        if (WiFiEarth_ShowMessage(wifiEarth, 1, TRUE) == TRUE) {
            WiFiEarth_CreateListMenu(wifiEarth, &wifiEarth->listMenuWindow, &ov77_021D8F18, &ov77_021D8FB4, ov77_021D8F64);
            *state = WIFI_EARTH_STATE_MENU_INPUT;
        }
        break;
    case WIFI_EARTH_STATE_MENU_INPUT: {
        int choice = ListMenu_ProcessInput(wifiEarth->listMenu);

        if (choice == MENU_NOTHING_CHOSEN) {
            break;
        }

        WiFiEarth_FreeListMenu(wifiEarth);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        switch (choice) {
        default:
        case WIFI_EARTH_MENU_VIEW:
            *state = WIFI_EARTH_STATE_ENTER_GLOBE_VIEW;
            break;
        case WIFI_EARTH_MENU_REGISTER:
            *state = WIFI_EARTH_STATE_SHOW_JAPAN_PROMPT;
            break;
        case MENU_CANCEL:
        case WIFI_EARTH_MENU_CANCEL:
            *state = WIFI_EARTH_STATE_FADE_OUT;
            break;
        }
        break;
    }
    case WIFI_EARTH_STATE_SHOW_JAPAN_PROMPT:
        if (WiFiEarth_ShowMessage(wifiEarth, 2, TRUE) == 1) {
            wifiEarth->menu = Menu_MakeYesNoChoice(wifiEarth->bgConfig, &ov77_021D8F38, 0x1D9, 7, wifiEarth->heapID);
            *state = WIFI_EARTH_STATE_JAPAN_PROMPT_INPUT;
        }
        break;
    case WIFI_EARTH_STATE_JAPAN_PROMPT_INPUT: {
        u32 yesNoChoice = Menu_ProcessInputAndHandleExit(wifiEarth->menu, wifiEarth->heapID);

        switch (yesNoChoice) {
        case 0:
            if (wifiEarth->isJapanese == TRUE) {
                wifiEarth->country2 = 0x67;
                *state = WIFI_EARTH_STATE_SHOW_REGION_PROMPT;
            } else {
                *state = WIFI_EARTH_STATE_SHOW_COUNTRY_PROMPT;
            }
            break;
        case 0xFFFFFFFE:
            *state = WIFI_EARTH_STATE_SHOW_MENU_PROMPT;
            break;
        }
        break;
    }
    case WIFI_EARTH_STATE_SHOW_COUNTRY_PROMPT:
        if (WiFiEarth_ShowMessage(wifiEarth, 3, TRUE) == 1) {
            wifiEarth->country2 = 0;

            WiFiEarth_CreateListMenuFromBank(wifiEarth, &wifiEarth->listMenuWindow, &ov77_021D8F20, &ov77_021D8FD4, 0x264, GeonetLocations_GetLocationList(0), GeonetLocations_GetLocationCount(0));
            *state = WIFI_EARTH_STATE_COUNTRY_INPUT;
        }
        break;
    case WIFI_EARTH_STATE_COUNTRY_INPUT: {
        int country = ListMenu_ProcessInput(wifiEarth->listMenu);

        if (country == MENU_NOTHING_CHOSEN) {
            break;
        }

        WiFiEarth_FreeListMenu(wifiEarth);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        if (country != MENU_CANCEL) {
            country = GeonetLocations_GetLocationList(0)[country];
        }

        switch (country) {
        default: {
            wifiEarth->country2 = country;

            if (WiFiEarth_CountryHasRegions(wifiEarth->country2) == TRUE) {
                *state = WIFI_EARTH_STATE_SHOW_REGION_PROMPT;
            } else {
                wifiEarth->region2 = 0;
                *state = WIFI_EARTH_STATE_SHOW_LOCATION_INFO;
            }
            break;
        }
        case MENU_CANCEL:

            *state = WIFI_EARTH_STATE_SHOW_MENU_PROMPT;
            break;
        }
        break;
    }
    case WIFI_EARTH_STATE_SHOW_REGION_PROMPT:
        if (WiFiEarth_ShowMessage(wifiEarth, 4, TRUE) == TRUE) {
            wifiEarth->region2 = 0;

            {
                u32 countryIndex = GeonetLocations_GetIndexFromCountry(wifiEarth->country2);
                WiFiEarth_CreateListMenuFromBank(wifiEarth, &wifiEarth->listMenuWindow, &ov77_021D8F20, &ov77_021D8FD4, GeonetLocations_GetBankID(countryIndex), GeonetLocations_GetLocationList(countryIndex), GeonetLocations_GetLocationCount(countryIndex));
            }
            *state = WIFI_EARTH_STATE_REGION_INPUT;
        }
        break;
    case WIFI_EARTH_STATE_REGION_INPUT: {
        int region = ListMenu_ProcessInput(wifiEarth->listMenu);

        if (region == MENU_NOTHING_CHOSEN) {
            break;
        }

        WiFiEarth_FreeListMenu(wifiEarth);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        if (region != MENU_CANCEL) {
            u32 countryIndex = GeonetLocations_GetIndexFromCountry(wifiEarth->country2);
            region = GeonetLocations_GetLocationList(countryIndex)[region];
        }

        switch (region) {
        default:
            wifiEarth->region2 = region;
            *state = WIFI_EARTH_STATE_SHOW_LOCATION_INFO;
            break;
        case MENU_CANCEL:
            if (wifiEarth->isJapanese == TRUE) {
                *state = WIFI_EARTH_STATE_SHOW_MENU_PROMPT;
            } else {
                *state = WIFI_EARTH_STATE_SHOW_COUNTRY_PROMPT;
            }
        }
        break;
    }
    case WIFI_EARTH_STATE_SHOW_LOCATION_INFO:
        WiFiEarth_ShowLocationInfo(wifiEarth, wifiEarth->country2, wifiEarth->region2);
        *state = WIFI_EARTH_STATE_SHOW_CONFIRM_PROMPT;
        break;
    case WIFI_EARTH_STATE_SHOW_CONFIRM_PROMPT:
        if (WiFiEarth_ShowMessage(wifiEarth, 5, TRUE) == 1) {
            wifiEarth->menu = Menu_MakeYesNoChoice(wifiEarth->bgConfig, &ov77_021D8F38, 0x1D9, 7, wifiEarth->heapID);
            *state = WIFI_EARTH_STATE_CONFIRM_INPUT;
        }
        break;
    case WIFI_EARTH_STATE_CONFIRM_INPUT: {
        u32 confirmChoice = Menu_ProcessInputAndHandleExit(wifiEarth->menu, wifiEarth->heapID);

        switch (confirmChoice) {
        case 0:
            WiFiEarth_FreeLocationInfo(wifiEarth);
            WiFiHistory_SetCountryAndRegion(wifiEarth->wiFiHistory, wifiEarth->country2, wifiEarth->region2);

            wifiEarth->country1 = wifiEarth->country2;
            wifiEarth->region1 = wifiEarth->region2;
            *state = WIFI_EARTH_STATE_ENTER_GLOBE_VIEW;
            break;
        case 0xFFFFFFFE:
            WiFiEarth_FreeLocationInfo(wifiEarth);
            *state = WIFI_EARTH_STATE_SHOW_MENU_PROMPT;
            break;
        }
        break;
    }
    case WIFI_EARTH_STATE_ENTER_GLOBE_VIEW:
        if (wifiEarth->isJapanese == TRUE && !wifiEarth->hasInteractedOutsideJapan) {
            wifiEarth->canRotateFreely = FALSE;
        } else {
            wifiEarth->canRotateFreely = TRUE;
        }

        WiFiEarth_ResetGlobeTransform(wifiEarth);
        WiFiEarth_FocusPlayerLocation(wifiEarth);
        WiFiEarth_InitCamera(wifiEarth);
        WiFiEarth_InitLighting(wifiEarth);

        Window_FillRectWithColor(&wifiEarth->messageWindow, 15, 0, 0, 27 * 8, 4 * 8);
        Window_DrawStandardFrame(&wifiEarth->exitButtonWindow, 0, 0x1D9, 7);

        if (wifiEarth->country1 != 0) {
            WiFiEarth_ShowPlayerLocation(wifiEarth);
        }

        WiFiEarth_ShowNearestMarker(wifiEarth);

        wifiEarth->inspectMode = FALSE;
        wifiEarth->renderMode = WIFI_EARTH_RENDER_SCENE;
        *state = WIFI_EARTH_STATE_GLOBE_VIEW;
        break;
    case WIFI_EARTH_STATE_GLOBE_VIEW: {
        u16 prevZoomMode = wifiEarth->zoomMode;
        WiFiEarth_UpdateTouchInput(wifiEarth);

        if ((gSystem.pressedKeys & PAD_BUTTON_B) || (wifiEarth->touchKeys & PAD_BUTTON_B)) {
            Window_EraseStandardFrame(&wifiEarth->exitButtonWindow, 0);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            Window_FillRectWithColor(&wifiEarth->messageWindow, 15, 0, 0, 27 * 8, 4 * 8);

            if (wifiEarth->country1 == 0) {
                wifiEarth->renderMode = WIFI_EARTH_RENDER_RESET;
                *state = WIFI_EARTH_STATE_SHOW_MENU_PROMPT;
            } else {
                WiFiEarth_FreeLocationInfo(wifiEarth);
                *state = WIFI_EARTH_STATE_FADE_OUT;
            }
        } else {
            if ((gSystem.pressedKeys & PAD_BUTTON_X) && (wifiEarth->inspectMode == FALSE)) {
                wifiEarth->inspectMode = TRUE;
                WiFiEarth_ShowNearestMarker(wifiEarth);

                if (wifiEarth->inspectMode == TRUE) {
                    Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                }
                break;
            }

            if ((gSystem.pressedKeys & (PAD_BUTTON_X | PAD_BUTTON_A | PAD_BUTTON_B)) && (wifiEarth->inspectMode == TRUE)) {
                wifiEarth->inspectMode = FALSE;
                WiFiEarth_ShowNearestMarker(wifiEarth);
                break;
            }

            {
                BOOL inputHandled;

                inputHandled = WiFiEarth_HandleRotationInput(wifiEarth, gSystem.pressedKeys, gSystem.heldKeys);

                if (inputHandled == TRUE && wifiEarth->inspectMode == TRUE) {
                    wifiEarth->inspectMode = FALSE;
                    WiFiEarth_ShowNearestMarker(wifiEarth);
                }
            }

            if (prevZoomMode != wifiEarth->zoomMode) {
                *state = WIFI_EARTH_STATE_ZOOM_TRANSITION;
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            }
        }
        break;
    }
    case WIFI_EARTH_STATE_ZOOM_TRANSITION: {
        BOOL zoomDone = WiFiEarth_UpdateZoomTransition(wifiEarth);

        if (zoomDone == 1) {
            *state = WIFI_EARTH_STATE_GLOBE_VIEW;
        }
        break;
    }
    case WIFI_EARTH_STATE_FADE_OUT:
        wifiEarth->unread_BAEC = 0;
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, wifiEarth->heapID);
        *state = WIFI_EARTH_STATE_EXIT;
        break;
    case WIFI_EARTH_STATE_EXIT:
        if (IsScreenFadeDone() == TRUE) {
            wifiEarth->renderMode = WIFI_EARTH_RENDER_SCENE;

            WiFiEarth_FreeGraphics(wifiEarth);
            WiFiEarth_Free3DModels(wifiEarth);
            MessageLoader_Free(wifiEarth->messageLoader);
            *state = WIFI_EARTH_STATE_INIT;
            done = TRUE;
        }
        break;
    }

    WiFiEarth_Draw3DScene(wifiEarth);

    return done;
}
