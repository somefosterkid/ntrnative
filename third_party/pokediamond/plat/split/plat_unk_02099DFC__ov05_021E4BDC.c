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
int sub_02099E38(ApplicationManager *appMan, int *param1);
int sub_02099F54(ApplicationManager *appMan, int *param1);
void sub_02099F74(void *param0);
static void sub_02099F80(UnkStruct_02099DFC *param0);
static void sub_0209A044(UnkStruct_02099DFC *param0);
static void sub_0209A098(UnkStruct_02099DFC *param0);
static void sub_0209A0E0(UnkStruct_02099DFC *param0);
static BOOL sub_0209A0F4(UnkStruct_02099DFC *param0);
static BOOL sub_0209A200(UnkStruct_02099DFC *param0, u32 param1, int param2, int param3);

extern const ApplicationManagerTemplate gTitleScreenAppTemplate;

extern const ApplicationManagerTemplate Unk_020F8A48;

extern const WindowTemplate Unk_020F89E4;

extern const WindowTemplate Unk_020F89EC;

int sub_02099DFC(ApplicationManager *appMan, int *param1);

int sub_02099E38(ApplicationManager *appMan, int *param1);

int sub_02099F54(ApplicationManager *appMan, int *param1);

void sub_02099F74(void *param0)
{
    UnkStruct_02099DFC *v0 = param0;
    Bg_RunScheduledUpdates(v0->unk_14);
}

void sub_02099F80(UnkStruct_02099DFC *param0);

void sub_0209A044(UnkStruct_02099DFC *param0);

void sub_0209A098(UnkStruct_02099DFC *param0);

void sub_0209A0E0(UnkStruct_02099DFC *param0);

BOOL sub_0209A0F4(UnkStruct_02099DFC *param0);

BOOL sub_0209A200(UnkStruct_02099DFC *param0, u32 param1, int param2, int param3);
