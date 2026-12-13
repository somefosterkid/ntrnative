#include <nitro.h>
#include <string.h>

#include "main_menu/application_template.h"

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
#include "string_gf.h"
#include "system.h"
#include "text.h"

FS_EXTERN_OVERLAY(main_menu);

typedef struct {
    enum HeapID heapID;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    String *unk_14;
    BgConfig *unk_18;
    MessageLoader *unk_1C;
    Window unk_20;
    Menu *unk_30;
    SaveData *saveData;
    void *unk_38;
    u32 unk_3C;
} UnkStruct_0209A3D0;

int sub_0209A2C4(ApplicationManager *appMan, int *param1);
int sub_0209A300(ApplicationManager *appMan, int *param1);
int sub_0209A3A4(ApplicationManager *appMan, int *param1);
void sub_0209A3D0(UnkStruct_0209A3D0 *param0);
void sub_0209A490(UnkStruct_0209A3D0 *param0);
void sub_0209A4E4(UnkStruct_0209A3D0 *param0);
void sub_0209A530(UnkStruct_0209A3D0 *param0);
BOOL sub_0209A544(UnkStruct_0209A3D0 *param0);
BOOL sub_0209A688(UnkStruct_0209A3D0 *param0, u32 param1, int param2, int param3);

extern const WindowTemplate Unk_020F8A58;

extern const ApplicationManagerTemplate Unk_020F8AB4;

int sub_0209A2C4(ApplicationManager *appMan, int *param1);

int sub_0209A300(ApplicationManager *appMan, int *param1);

int sub_0209A3A4(ApplicationManager *appMan, int *param1);

void sub_0209A3D0(UnkStruct_0209A3D0 *param0);

void sub_0209A490(UnkStruct_0209A3D0 *param0)
{
    Bg_ToggleLayer(BG_LAYER_MAIN_0, 0);
    Bg_ToggleLayer(BG_LAYER_MAIN_1, 0);
    Bg_ToggleLayer(BG_LAYER_MAIN_2, 0);
    Bg_ToggleLayer(BG_LAYER_MAIN_3, 0);
    Bg_ToggleLayer(BG_LAYER_SUB_0, 0);
    Bg_ToggleLayer(BG_LAYER_SUB_1, 0);
    Bg_ToggleLayer(BG_LAYER_SUB_2, 0);
    Bg_ToggleLayer(BG_LAYER_SUB_3, 0);
    Bg_FreeTilemapBuffer(param0->unk_18, BG_LAYER_MAIN_0);
    Heap_Free(param0->unk_18);
}

void sub_0209A4E4(UnkStruct_0209A3D0 *param0);

void sub_0209A530(UnkStruct_0209A3D0 *param0);

BOOL sub_0209A544(UnkStruct_0209A3D0 *param0);

BOOL sub_0209A688(UnkStruct_0209A3D0 *param0, u32 param1, int param2, int param3);
