#include <nitro.h>
#include <string.h>

#include "bg_window.h"
#include "font.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "menu.h"
#include "message.h"
#include "overlay_manager.h"
#include "render_window.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"

FS_EXTERN_OVERLAY(game_opening);

typedef struct {
    enum HeapID heapID;
    int unk_04;
    int unk_08;
    int unk_0C;
    String *unk_10;
    BgConfig *unk_14;
    MessageLoader *unk_18;
    Window unk_1C;
    Menu *unk_2C;
    SaveData *saveData;
    void *unk_34;
} UnkStruct_02099DFC;

void EnqueueApplication(FSOverlayID param0, const ApplicationManagerTemplate *param1);
int sub_02099DFC(ApplicationManager *appMan, int *param1);
int sub_020894D4(ApplicationManager *appMan, int *param1);
int sub_02099F54(ApplicationManager *appMan, int *param1);
void sub_02099F74(void *param0);
void sub_02099F80(UnkStruct_02099DFC *param0);
void sub_0209A044(UnkStruct_02099DFC *param0);
void sub_0209A098(UnkStruct_02099DFC *param0);
void sub_0209A0E0(UnkStruct_02099DFC *param0);
BOOL sub_0209A0F4(UnkStruct_02099DFC *param0);
BOOL sub_0209A200(UnkStruct_02099DFC *param0, u32 param1, int param2, int param3);

extern const ApplicationManagerTemplate gTitleScreenAppTemplate;

extern const ApplicationManagerTemplate Unk_020F8A48;

extern const WindowTemplate Unk_020F89E4;

extern const WindowTemplate Unk_020F89EC;

int sub_02099DFC(ApplicationManager *appMan, int *param1);

int sub_020894D4(ApplicationManager *appMan, int *param1)
{
    UnkStruct_02099DFC *v0 = ApplicationManager_Data(appMan);
    int v1 = 0;

    switch (*param1) {
    case 0:
        Sound_StopBGM(SEQ_TITLE01_sseq, 0);
        Sound_ConfigureBGMChannelsAndReverb(SOUND_CHANNEL_CONFIG_DEFAULT);
        Sound_SetScene(SOUND_SCENE_NONE);
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        SetVBlankCallback(NULL, NULL);
        SetHBlankCallback(NULL, NULL);
        GXLayers_DisableEngineALayers();
        GXLayers_DisableEngineBLayers();

        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);

        SetAutorepeat(4, 8);
        sub_02099F80(v0);
        sub_0209A098(v0);
        SetVBlankCallback(sub_02099F74, (void *)v0);
        GXLayers_TurnBothDispOn();
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, v0->heapID);
        *param1 = 1;
        break;
    case 1:
        if (IsScreenFadeDone() == TRUE) {
            *param1 = 2;
        }
        break;
    case 2:
        if (sub_0209A0F4(v0) == TRUE) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, v0->heapID);
            *param1 = 3;
        }
        break;
    case 3:
        if (IsScreenFadeDone() == TRUE) {
            sub_0209A0E0(v0);
            sub_0209A044(v0);
            SetVBlankCallback(NULL, NULL);
            v1 = 1;
        }
        break;
    }

    return v1;
}

int sub_02099F54(ApplicationManager *appMan, int *param1);

void sub_02099F74(void *param0);

void sub_02099F80(UnkStruct_02099DFC *param0);

void sub_0209A044(UnkStruct_02099DFC *param0);

void sub_0209A098(UnkStruct_02099DFC *param0);

void sub_0209A0E0(UnkStruct_02099DFC *param0);

BOOL sub_0209A0F4(UnkStruct_02099DFC *param0);

BOOL sub_0209A200(UnkStruct_02099DFC *param0, u32 param1, int param2, int param3);
