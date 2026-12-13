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
static void sub_0209A490(UnkStruct_0209A3D0 *param0);
static void sub_0209A4E4(UnkStruct_0209A3D0 *param0);
static void sub_0209A530(UnkStruct_0209A3D0 *param0);
static BOOL sub_0209A544(UnkStruct_0209A3D0 *param0);
static BOOL sub_0209A688(UnkStruct_0209A3D0 *param0, u32 param1, int param2, int param3);

extern const WindowTemplate Unk_020F8A58;

extern const ApplicationManagerTemplate Unk_020F8AB4;

int sub_0209A2C4(ApplicationManager *appMan, int *param1);

int sub_0209A300(ApplicationManager *appMan, int *param1);

int sub_0209A3A4(ApplicationManager *appMan, int *param1)
{
    UnkStruct_0209A3D0 *v0 = ApplicationManager_Data(appMan);
    int heapID = v0->heapID;

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(heapID);
    EnqueueApplication(FS_OVERLAY_ID(main_menu), &gMainMenuAppTemplate);

    return 1;
}

void sub_0209A3D0(UnkStruct_0209A3D0 *param0)
{
    {
        GXBanks v0 = {
            GX_VRAM_BG_256_AB,
            GX_VRAM_BGEXTPLTT_NONE,
            GX_VRAM_SUB_BG_NONE,
            GX_VRAM_SUB_BGEXTPLTT_NONE,
            GX_VRAM_OBJ_NONE,
            GX_VRAM_OBJEXTPLTT_NONE,
            GX_VRAM_SUB_OBJ_NONE,
            GX_VRAM_SUB_OBJEXTPLTT_NONE,
            GX_VRAM_TEX_NONE,
            GX_VRAM_TEXPLTT_NONE
        };
        GXLayers_SetBanks(&v0);
    }
    {
        param0->unk_18 = BgConfig_New(param0->heapID);
    }
    {
        GraphicsModes v1 = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_2D
        };
        SetAllGraphicsModes(&v1);
    }
    {
        BgTemplate v2 = {
            .x = 0x0,
            .y = 0x0,
            .bufferSize = 0x800,
            .baseTile = 0x0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0x0000,
            .charBase = GX_BG_CHARBASE_0x18000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0x1,
            .areaOver = 0x0,
            .mosaic = FALSE,
        };
        Bg_InitFromTemplate(param0->unk_18, BG_LAYER_MAIN_0, &v2, 0);
        Bg_ClearTilemap(param0->unk_18, BG_LAYER_MAIN_0);
    }
    LoadMessageBoxGraphics(param0->unk_18, BG_LAYER_MAIN_0, 512 - (18 + 12), 2, 0, param0->heapID);
    LoadStandardWindowGraphics(param0->unk_18, BG_LAYER_MAIN_0, (512 - (18 + 12)) - 9, 3, 0, param0->heapID);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(1), param0->heapID);
    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, param0->heapID);
    Bg_MaskPalette(BG_LAYER_MAIN_0, 0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0);
}

void sub_0209A490(UnkStruct_0209A3D0 *param0);

void sub_0209A4E4(UnkStruct_0209A3D0 *param0);

void sub_0209A530(UnkStruct_0209A3D0 *param0);

BOOL sub_0209A544(UnkStruct_0209A3D0 *param0);

BOOL sub_0209A688(UnkStruct_0209A3D0 *param0, u32 param1, int param2, int param3);
