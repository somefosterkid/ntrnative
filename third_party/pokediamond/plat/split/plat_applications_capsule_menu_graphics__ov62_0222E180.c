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

void CapsuleGraphics_TaskStart(CapsuleAppManager *appMan, s8 scale, int steps)
{
    CapsuleGraphicsTask *capsuleSysTask = Heap_Alloc(HEAP_ID_53, sizeof(CapsuleGraphicsTask));
    capsuleSysTask->bgConfig = appMan->graphicsMan.bgConfig;

    s16 x, y;
    for (int i = 0; i < SEALS_PER_CAPSULE; i++) {
        if (appMan->sealRenderInfo[i].shouldRender == 0) {
            capsuleSysTask->sprites[i] = NULL;
            continue;
        }

        capsuleSysTask->sprites[i] = appMan->sealRenderInfo[i].sprite;

        ManagedSprite_GetPositionXY(capsuleSysTask->sprites[i], &x, &y);
        PosLerpContext_Init(&capsuleSysTask->transforms[i], x, x + (56 * scale), y, y + (-16 * scale), steps);
        PosLerpContext_UpdateAndApplyToSprite(&capsuleSysTask->transforms[i], capsuleSysTask->sprites[i]);
        PosLerpContext_UpdateAndApplyToSprite(&capsuleSysTask->transforms[i], capsuleSysTask->sprites[i]);
    }

    int xOffset = Bg_GetXOffset(capsuleSysTask->bgConfig, 5);
    int yOffset = Bg_GetYOffset(capsuleSysTask->bgConfig, 5);
    PosLerpContext_Init(&capsuleSysTask->transforms[8], xOffset, xOffset + (-56 * scale), yOffset, yOffset + (16 * scale), steps);

    capsuleSysTask->result = &appMan->graphicsMan.graphicsTaskResult;
    *(capsuleSysTask->result) = 1;

    SysTask_Start(CapsuleGraphics_TaskTick, capsuleSysTask, 0x1000);
}

G3DPipelineBuffers *CapsuleGraphics_PipelineInit(void)
{
    return G3DPipeline_Init(HEAP_ID_53, TEXTURE_VRAM_SIZE_256K, PALETTE_VRAM_SIZE_32K, CapsuleGraphics_G3DSetupCB);
}

void CapsuleGraphics_G3DSetupCB(void)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);

    G2_SetBG0Priority(1);
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(1);
    G3X_AlphaTest(0, 0);
    G3X_AlphaBlend(1);
    G3X_EdgeMarking(0);
    G3X_SetFog(0, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    G3X_SetClearColor(GX_RGB(0, 0, 0), 0, 0x7FFF, 63, 0);
    G3_ViewPort(0, 0, 255, 191);
}

void CapsuleGraphics_AllocTexPlttVram(void)
{
    NNSGfdTexKey texKey;
    NNSGfdPlttKey plttKey;
    u32 texKeyAddr, plttKeyAddr;

    texKey = NNS_GfdAllocTexVram(0x8000, 0, 0);
    plttKey = NNS_GfdAllocPlttVram(0x80, 0, 0);

    GF_ASSERT(texKey != NNS_GFD_ALLOC_ERROR_TEXKEY);
    GF_ASSERT(plttKey != NNS_GFD_ALLOC_ERROR_PLTTKEY);

    texKeyAddr = NNS_GfdGetTexKeyAddr(texKey);
    plttKeyAddr = NNS_GfdGetPlttKeyAddr(plttKey);

    ParticleSystem_ZeroAll();
}

void CapsuleGraphics_SwapBuffers(void)
{
    int result;

    G3_ResetG3X();

    result = ParticleSystem_DrawAll();

    if (result > 0) {
        G3_ResetG3X();
        NNS_G2dSetupSoftwareSpriteCamera();
    }

    ParticleSystem_UpdateAll();
    G3_RequestSwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
}

void CapsuleGraphics_OpenCapsuleSelectionMenu(BgConfig *bgConfig, Window *window, int bgLayer, CapsuleAppManager *appMan, int capsuleIndex)
{
    MenuTemplate menuTemplate;
    int field;
    int tilemapLeft, tilemapTop, width, height, baseTile, ySize;
    int stringIDs[4];

    field = CapsuleManager_CapsuleSelectionField(appMan, capsuleIndex);
    baseTile = ((9 * 8) + ((27 * 2) + (0 + ((1 + (18 + 12)) + 9))));
    tilemapLeft = 21;
    width = 9;

    switch (field) {
    case CAPSULE_MENU_EMPTY_CAPSULE:
        tilemapTop = (15 - 2);
        height = 6;
        stringIDs[0] = CAPSULE_MENU_EDIT;
        stringIDs[1] = CAPSULE_MENU_SHIFT;
        stringIDs[2] = CAPSULE_MENU_QUIT;
        break;
    case CAPSULE_MENU_HAS_SEALS:
        tilemapTop = 11;
        height = 8;
        stringIDs[0] = CAPSULE_MENU_SET;
        stringIDs[1] = CAPSULE_MENU_EDIT;
        stringIDs[2] = CAPSULE_MENU_SHIFT;
        stringIDs[3] = CAPSULE_MENU_QUIT;
        break;
    case CAPSULE_MENU_HAS_POKEMON:
        tilemapTop = 11;
        height = 8;
        stringIDs[0] = CAPSULE_MENU_REMOVE;
        stringIDs[1] = CAPSULE_MENU_EDIT;
        stringIDs[2] = CAPSULE_MENU_SHIFT;
        stringIDs[3] = CAPSULE_MENU_QUIT;
        break;
    case CAPSULE_MENU_UNREACHABLE_CASE:
        tilemapTop = 11;
        height = 8;
        stringIDs[0] = CAPSULE_MENU_SET;
        stringIDs[1] = CAPSULE_MENU_EDIT;
        stringIDs[2] = CAPSULE_MENU_SHIFT;
        stringIDs[3] = CAPSULE_MENU_QUIT;
        break;
    }

    ySize = (height / 2);

    Window_Init(window);
    Window_Add(bgConfig, window, bgLayer, tilemapLeft, tilemapTop, width, height, 14, baseTile);

    appMan->graphicsMan.stringList = StringList_New(ySize, HEAP_ID_53);

    String *string;
    MessageLoader *messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_UNK_0008, HEAP_ID_53);

    for (int i = 0; i < ySize; i++) {
        string = MessageLoader_GetNewString(messageLoader, gSealListMenuEntries[stringIDs[i]].index);

        StringList_AddFromString(appMan->graphicsMan.stringList, string, gSealListMenuEntries[stringIDs[i]].func);
        String_Free(string);
    }

    MessageLoader_Free(messageLoader);

    menuTemplate.choices = appMan->graphicsMan.stringList;
    menuTemplate.fontID = FONT_SYSTEM;
    menuTemplate.window = window;
    menuTemplate.xSize = 1;
    menuTemplate.ySize = ySize;
    menuTemplate.lineSpacing = 0;
    menuTemplate.suppressCursor = FALSE;
    menuTemplate.loopAround = TRUE;

    Window_DrawStandardFrame(window, 1, 31, 13);
    appMan->graphicsMan.menu = Menu_NewAndCopyToVRAM(&menuTemplate, 8, 0, 0, HEAP_ID_53, PAD_BUTTON_B);
}

void CapsuleGraphics_GetCapsuleGridLocation(int index, s16 *x, s16 *y)
{
    int tile = (index % 4);
    *x = 32 + 8 + (tile * 56);
    tile = (index >> 2);
    *y = 27 + (tile * 53);
}

void CapsuleGraphics_LoadPokemonIcons(CapsuleAppManager *appMan)
{
    SpriteSystem *spriteSystem = appMan->graphicsMan.spriteSystem;
    SpriteManager *spriteManager = appMan->graphicsMan.spriteManager;
    PaletteData *paletteData = appMan->graphicsMan.paletteData;

    SpriteSystem_LoadPaletteBuffer(paletteData, 2, spriteSystem, spriteManager, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIconPalettesFileIndex(), 0, 3, NNS_G2D_VRAM_TYPE_2DMAIN, 16000);

    int iconIndex = PokeIcon64KCellsFileIndex();
    SpriteSystem_LoadCellResObj(spriteSystem, spriteManager, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, iconIndex, 0, 17000);

    iconIndex = PokeIcon64KAnimationFileIndex();
    SpriteSystem_LoadAnimResObj(spriteSystem, spriteManager, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, iconIndex, 0, 18000);
}

void CapsuleGraphics_InitPokemonIcons(CapsuleAppManager *appMan)
{
    int isEgg;
    int species;
    int paletteIndex;
    int form;
    Pokemon *pokemon;
    SpriteTemplate spriteTemplate;

    for (int i = 0; i < appMan->appData->partySize; i++) {
        pokemon = appMan->appData->pokemon[i];

        SpriteSystem_LoadCharResObjAtEndWithHardwareMappingType(appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, Pokemon_IconSpriteIndex(pokemon), FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, i + 15000);

        spriteTemplate.x = 0;
        spriteTemplate.y = 0;
        spriteTemplate.z = 0;
        spriteTemplate.animIdx = 0;
        spriteTemplate.priority = 10;
        spriteTemplate.plttIdx = 0;
        spriteTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
        spriteTemplate.bgPriority = 2;
        spriteTemplate.vramTransfer = FALSE;
        spriteTemplate.resources[0] = i + 15000;
        spriteTemplate.resources[1] = 16000;
        spriteTemplate.resources[2] = 17000;
        spriteTemplate.resources[3] = 18000;
        spriteTemplate.resources[4] = SPRITE_RESOURCE_NONE;
        spriteTemplate.resources[5] = SPRITE_RESOURCE_NONE;

        appMan->pokemonSprites[i] = SpriteSystem_NewSprite(appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, &spriteTemplate);

        species = Pokemon_GetValue(pokemon, MON_DATA_SPECIES, NULL);
        isEgg = Pokemon_GetValue(pokemon, MON_DATA_IS_EGG, NULL);
        form = Pokemon_GetValue(pokemon, MON_DATA_FORM, NULL);
        paletteIndex = PokeIconPaletteIndex(species, form, isEgg);

        Sprite_SetExplicitPaletteOffsetAutoAdjust(appMan->pokemonSprites[i]->sprite, paletteIndex);
        ManagedSprite_SetAnim(appMan->pokemonSprites[i], 1);
    }
}

void CapsuleGraphics_SetPokemonSpritesPosition(CapsuleAppManager *appMan)
{
    int i;
    int index;
    s16 x, y;

    for (i = 0; i < appMan->appData->partySize; i++) {
        ManagedSprite_SetDrawFlag(appMan->pokemonSprites[i], 0);
    }

    for (i = 0; i < CAPSULE_NUM; i++) {
        index = appMan->capsules[i].pokemonIndex;

        if (index != 0xFF) {
            CapsuleGraphics_GetCapsuleGridLocation(i, &x, &y);
            ManagedSprite_SetPositionXY(appMan->pokemonSprites[index], x + CAPSULE_MON_X_OFFSET, y + CAPSULE_MON_Y_OFFSET);
            ManagedSprite_SetDrawFlag(appMan->pokemonSprites[index], 1);
        }
    }
}

void CapsuleGraphics_TickPokemonSprites(CapsuleAppManager *appMan)
{
    for (int i = 0; i < appMan->appData->partySize; i++) {
        ManagedSprite_TickFrame(appMan->pokemonSprites[i]);
    }
}

void CapsuleGraphics_FreePokemonSprites(CapsuleAppManager *appMan)
{
    for (int i = 0; i < appMan->appData->partySize; i++) {
        Sprite_DeleteAndFreeResources(appMan->pokemonSprites[i]);
    }
}

void CapsuleGraphics_AssignCapsules(CapsuleAppManager *appMan)
{
    int dummy = 0;
    BallCapsule *capsule;

    for (int i = 0; i < CAPSULE_NUM; i++) {
        capsule = appMan->capsules[i].capsule;
        appMan->capsuleSprites[i].animIdx = CapsuleManager_AnySealsOnCapsule(capsule);
        appMan->capsuleSprites[i].pokemonIndex = appMan->capsules[i].pokemonIndex;

        if ((appMan->capsuleSprites[i].animIdx == 0) && (appMan->capsuleSprites[i].pokemonIndex != 0xFF)) {
            CapsuleManager_AssignCapsuleMon(appMan, i);
        }
    }
}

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
