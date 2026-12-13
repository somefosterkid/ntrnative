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

void CapsuleGraphics_OffsetSprite(TouchScreenRect *rect, ManagedSprite *sprite, int xOffset, int yOffset)
{
    s16 x, y;

    ManagedSprite_GetPositionXY(sprite, &x, &y);

    rect->rect.top = y - yOffset;
    rect->rect.bottom = y + yOffset;
    rect->rect.left = x - xOffset;
    rect->rect.right = x + xOffset;
}

void CapsuleGraphics_InitFontOAMManager(CapsuleAppManager *appMan)
{
    appMan->graphicsMan.fontOAMManager = sub_02012744(2, HEAP_ID_53);
    Font_InitManager(FONT_SUBSCREEN, HEAP_ID_53);
}

void CapsuleGraphics_FreeFonts(CapsuleAppManager *appMan)
{
    Font_Free(FONT_SUBSCREEN);
    sub_02012870(appMan->graphicsMan.fontOAM[0]);
    CharTransfer_ClearRange(&appMan->graphicsMan.charTransfer[0]);
    sub_02012870(appMan->graphicsMan.fontOAM[1]);
    CharTransfer_ClearRange(&appMan->graphicsMan.charTransfer[1]);
    sub_020127BC(appMan->graphicsMan.fontOAMManager);
}

void CapsuleGraphics_LoadPaletteBuffer(CapsuleAppManager *appMan)
{
    SpriteSystem_LoadPaletteBuffer(appMan->graphicsMan.paletteData, PLTTBUF_SUB_OBJ, appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, NARC_INDEX_GRAPHIC__PL_FONT, 7, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, 30000);
}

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

void CapsuleGraphics_InitMessageWindow(BgConfig *bgConfig, Window *window, int bgLayer, int tilemapLeft, int tilemapTop, int width, int height, int baseTile);

void CapsuleGraphics_InitWindow(BgConfig *bgConfig, Window *window, int bgLayer, int tilemapLeft, int tilemapTop, int width, int height, int baseTile, int palette);

void CapsuleGraphics_InitWindows(CapsuleAppManager *appMan);

void CapsuleGraphics_UpdateAllSealCountText(CapsuleAppManager *appMan);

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
