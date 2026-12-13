#include "applications/capsule_menu/graphics.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "struct_defs/seal_case.h"
#include "struct_defs/struct_020127E8.h"

#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/main.h"
#include "applications/capsule_menu/manager.h"
#include "battle_anim/battle_anim_helpers.h"

#include "ball_seal_info.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "font.h"
#include "g3d_pipeline.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "touch_screen.h"
#include "unk_02012744.h"
#include "unk_0202419C.h"

#define CAPSULE_MENU_EDIT           0
#define CAPSULE_MENU_QUIT           1
#define CAPSULE_MENU_SET            2
#define CAPSULE_MENU_REMOVE         3
#define CAPSULE_MENU_SHIFT          4
#define CAPSULE_MON_X_OFFSET        -16
#define CAPSULE_MON_Y_OFFSET        12
#define MESSAGE_BOX_PLTT_OFFSET     15
#define MESSAGE_BOX_TILE_OFFSET     1
#define SEAL_COUNT_TEXT_XOFFSET     7
#define SPRITE_SYSTEM_MAX_SPRITES   128
#define SPRITE_SYSTEM_PLTT_CAPACITY 32
#define STD_WINDOW_PLTT_OFFSET      13
#define STD_WINDOW_TILE_OFFSET      31
#define WINDOW_BGLAYER              6
#define WINDOW_PALETTE              11

typedef struct {
    XYTransformContext transforms[9];
    ManagedSprite *sprites[8];
    BgConfig *bgConfig;
    int bgOffset;
    BOOL *result;
} CapsuleGraphicsTask;

void CapsuleGraphics_OffsetSprite(TouchScreenRect *rect, ManagedSprite *sprite, int xOffset, int yOffset);

void CapsuleGraphics_InitFontOAMManager(CapsuleAppManager *appMan);

void CapsuleGraphics_FreeFonts(CapsuleAppManager *appMan);

void CapsuleGraphics_LoadPaletteBuffer(CapsuleAppManager *appMan);

void ov76_0223B940(CapsuleAppManager *appMan);

void CapsuleGraphics_SetFontOAMDrawFlag(CapsuleAppManager *appMan, BOOL flag);

void ov76_0223B98C(CapsuleAppManager *appMan, int index, int param2, int param3, int param4);

void CapsuleGraphics_PopulateSealPage(CapsuleAppManager *appMan, int pageCutoff);

void CapsuleGraphics_LoadPageSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_InitPageSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_FreePageSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_TaskTick(SysTask *sysTask, void *capsuleSysTask);

void CapsuleGraphics_TaskStart(CapsuleAppManager *appMan, s8 scale, int steps);

G3DPipelineBuffers *CapsuleGraphics_PipelineInit(void);

void CapsuleGraphics_G3DSetupCB(void);

void CapsuleGraphics_AllocTexPlttVram(void);

void CapsuleGraphics_SwapBuffers(void);

void CapsuleGraphics_OpenCapsuleSelectionMenu(BgConfig *bgConfig, Window *window, int bgLayer, CapsuleAppManager *appMan, int capsuleIndex);

void CapsuleGraphics_GetCapsuleGridLocation(int index, s16 *x, s16 *y);

void CapsuleGraphics_LoadPokemonIcons(CapsuleAppManager *appMan);

void CapsuleGraphics_InitPokemonIcons(CapsuleAppManager *appMan);

void CapsuleGraphics_SetPokemonSpritesPosition(CapsuleAppManager *appMan);

void CapsuleGraphics_TickPokemonSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_FreePokemonSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_AssignCapsules(CapsuleAppManager *appMan);

void CapsuleGraphics_InitSpriteManager(CapsuleGraphicsManager *graphicsMan);

void CapsuleGraphics_FreeSpriteSystem(CapsuleGraphicsManager *graphicsMan);

void LoadSelectionResources(CapsuleAppManager *appMan);

void CapsuleGraphics_InitSelectionIndicator(CapsuleAppManager *appMan);

void CapsuleGraphics_TickSelectionIndicator(CapsuleAppManager *appMan);

void CapsuleGraphics_SetSelectionIndicatorDrawFlags(CapsuleAppManager *appMan, int flag);

void CapsuleGraphics_FreeSelectionIndicator(CapsuleAppManager *appMan);

void CapsuleGraphics_LoadCapsuleSprites(SpriteSystem *spriteSystem, SpriteManager *spriteManager, PaletteData *paletteData, int memberIdx1, int memberIdx2, int memberIdx3, int memberIdx4, int vramType, int bufferId, int paletteIdx, NARC *narc);

void InitCapsuleSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_SetCapsuleSpriteAnim(CapsuleAppManager *appMan);

void CapsuleGraphics_SwapCapsules(CapsuleAppManager *appMan, int capsuleIdx1, int capsuleIdx2);

void CapsuleGraphics_TickCursor(CapsuleAppManager *appMan);

void CapsuleGraphics_FreeCapsuleSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_LoadMainWindow(BgConfig *bgConfig, PaletteData *paletteData, int messageBoxFrame);

void CapsuleGraphics_LoadSubWindow(BgConfig *bgConfig, PaletteData *paletteData, int messageBoxFrame);

void CapsuleGraphics_PrintMessage(Window *window, int entryID);

void CapsuleGraphics_InitMessageWindow(BgConfig *bgConfig, Window *window, int bgLayer, int tilemapLeft, int tilemapTop, int width, int height, int baseTile)
{
    Window_Init(window);
    Window_Add(bgConfig, window, bgLayer, tilemapLeft, tilemapTop, width, height, 14, baseTile);
    Window_DrawMessageBoxWithScrollCursor(window, 1, 1, 12);
    Window_FillTilemap(window, 15);
    Window_CopyToVRAM(window);
}

void CapsuleGraphics_InitWindow(BgConfig *bgConfig, Window *window, int bgLayer, int tilemapLeft, int tilemapTop, int width, int height, int baseTile, int palette)
{
    Window_Init(window);
    Window_Add(bgConfig, window, bgLayer, tilemapLeft, tilemapTop, width, height, palette, baseTile);
    Window_FillTilemap(window, 15);
    Window_CopyToVRAM(window);
}

void CapsuleGraphics_InitWindows(CapsuleAppManager *appMan)
{
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[3], WINDOW_BGLAYER, 3, 2, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_1, WINDOW_PALETTE);
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[4], WINDOW_BGLAYER, 10, 2, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_2, WINDOW_PALETTE);
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[5], WINDOW_BGLAYER, 3, 5, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_3, WINDOW_PALETTE);
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[6], WINDOW_BGLAYER, 10, 5, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_4, WINDOW_PALETTE);
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[7], WINDOW_BGLAYER, 3, 8, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_5, WINDOW_PALETTE);
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[8], WINDOW_BGLAYER, 10, 8, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_6, WINDOW_PALETTE);
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[9], WINDOW_BGLAYER, 3, 11, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_7, WINDOW_PALETTE);
    CapsuleGraphics_InitWindow(appMan->graphicsMan.bgConfig, &appMan->graphicsMan.windows[10], WINDOW_BGLAYER, 10, 11, CAPSULE_WINDOW_WIDTH, CAPSULE_WINDOW_HEIGHT, CAPSULE_BASE_TILE_8, WINDOW_PALETTE);
}

void CapsuleGraphics_UpdateAllSealCountText(CapsuleAppManager *appMan)
{
    int index;
    int sealID;
    int sealCount;
    String *string;
    Window *window;

    for (int i = 3; i < CAPSULE_MENU_WINDOW_NUM; i++) {
        window = &appMan->graphicsMan.windows[i];
        index = i - 3;
        sealID = appMan->sealPages.sealIDs[index];

        if (sealID == 0) {
            Window_FillTilemap(window, 0xEE);
            Window_CopyToVRAM(window);
            continue;
        }

        Window_FillTilemap(window, 0);

        string = String_Init(100, HEAP_ID_53);
        sealCount = SealCase_GetSealCount(appMan->sealCount, sealID - 1);

        String_FormatInt(string, sealCount, 3, 1, 1);
        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, SEAL_COUNT_TEXT_XOFFSET, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
        Window_CopyToVRAM(window);
        String_Free(string);
    }
}

void CapsuleGraphics_UpdateSealCountText(CapsuleAppManager *appMan, int index);

void CapsuleGraphics_FreeSealCountWindows(CapsuleAppManager *appMan);

void CapsuleGraphics_UpdateSealNameText(Window *window, int entryID);

void CapsuleGraphics_StartDisplay(void);

void CapsuleGraphics_FadeIn(void);

void CapsuleGraphics_FadeOut(void);

void LoadBgLayer2Tilemap(CapsuleAppManager *appMan);

void LoadBgLayer5Tilemap(CapsuleAppManager *appMan);

void LoadBgLayer7Tilemap(CapsuleAppManager *appMan);

void LoadCapsuleUI(CapsuleAppManager *appMan);

void CapsuleGraphics_InitCapsuleUI(CapsuleAppManager *appMan);

void CapsuleGraphics_SetPageSpritesDrawFlag(CapsuleAppManager *appMan, int flag);

void CapsuleGraphics_Dummy(CapsuleAppManager *appMan);

void CapsuleGraphics_FreeUISprites(CapsuleAppManager *appMan);
