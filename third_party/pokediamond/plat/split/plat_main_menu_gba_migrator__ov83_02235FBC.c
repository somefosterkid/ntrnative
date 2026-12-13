#include <nitro.h>
#include <string.h>

#include "constants/gba/global.h"
#include "constants/gba/items.h"
#include "constants/gba/pokemon.h"
#include "constants/gba/species.h"
#include "constants/graphics.h"
#include "constants/items.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "constants/species.h"

#include "applications/title_screen.h"
#include "main_menu/gba_convert_string.h"
#include "main_menu/gba_player.h"
#include "main_menu/gba_pokemon.h"
#include "main_menu/gba_save.h"
#include "main_menu/main_menu_util.h"
#include "main_menu/ov97_02235D18.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "charcode.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "main.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "pal_park_transfers.h"
#include "palette.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "trainer_info.h"
#include "unk_0209A74C.h"
#include "vram_transfer.h"
#include "yes_no_touch_menu.h"

#include "res/graphics/main_menu/main_menu_graphics.naix"
#include "res/text/bank/migrate_from_gba.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

FS_EXTERN_OVERLAY(game_opening);

enum GBAMigratorState {
    GBA_MIGRATOR_STATE_0 = 0,
    GBA_MIGRATOR_STATE_1,
    GBA_MIGRATOR_STATE_2,
    GBA_MIGRATOR_STATE_3,
    GBA_MIGRATOR_STATE_4,
    GBA_MIGRATOR_STATE_5,
    GBA_MIGRATOR_STATE_6,
    GBA_MIGRATOR_STATE_7,
    GBA_MIGRATOR_STATE_8,
    GBA_MIGRATOR_STATE_9,
    GBA_MIGRATOR_STATE_10,
    GBA_MIGRATOR_STATE_11,
    GBA_MIGRATOR_STATE_12,
    GBA_MIGRATOR_STATE_13,
    GBA_MIGRATOR_STATE_14,
    GBA_MIGRATOR_STATE_WAIT_FOR_FULL_SELECTION_TIMER,
    GBA_MIGRATOR_STATE_16,
    GBA_MIGRATOR_STATE_17,
    GBA_MIGRATOR_STATE_18,
    GBA_MIGRATOR_STATE_19,
    GBA_MIGRATOR_STATE_20,
    GBA_MIGRATOR_STATE_21,
    GBA_MIGRATOR_STATE_22,
    GBA_MIGRATOR_STATE_FADE_OUT_TO_SELECTED_MON,
    GBA_MIGRATOR_STATE_24,
};

enum GBAMonState {
    GBA_MON_STATE_NONE,
    GBA_MON_STATE_SELECTED,
    GBA_MON_STATE_DESELECTED,
    GBA_MON_STATE_EMPTY_SLOT,
    GBA_MON_STATE_IS_EGG,
    GBA_MON_STATE_HAS_HM,
    GBA_MON_STATE_HAS_INVALID_ITEM,
    GBA_MON_STATE_IS_INVALID_SPECIES,
};

enum CannotMigrateMsg {
    CAN_MIGRATE = 0,
    CANNOT_MIGRATE_GBA_PAK_READ_ERROR,
    CANNOT_MIGRATE_WAIT_FOR_FULL_DAY,
    CANNOT_MIGRATE_DIFFERENT_CONSOLE,
    CANNOT_MIGRATE_INTERNAL_CLOCK_ALTERED,
    CANNOT_MIGRATE_LESS_THAN_6_IN_GBA_BOXES,
    CANNOT_MIGRATE_ALREADY_STOCKED,
    CANNOT_MIGRATE_CLOCK_ADJUSTED,
};

typedef struct {
    Window *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int bgLayer;
    int unk_28;
    TextColor unk_2C;
    TextColor unk_30;
    int messageEntryID;
    charcode_t *unk_38;
    String *unk_3C;
    StringTemplate *unk_40;
    int unk_44;
    int unk_48;
} UnkStruct_ov97_02233DAC;

typedef struct {
    Sprite *monIconSprite;
    Sprite *heldItemSprite;
    int unk_08;
} UnkStruct_ov97_02234A2C_sub1;

typedef struct {
    Sprite *selectionSprite;
    int boxPosition;
    int boxId;
} SelectedMonData;

typedef struct {
    int unk_00;
    int unk_04;
    void *unk_08;
} UnkStruct_ov97_02233B8C;

typedef struct {
    int unk_00;
    int unk_04;
    Sprite *iconSprite;
    u8 unk_0C[512];
} UnkStruct_ov97_0223F434;

typedef struct {
    int gbaVersion;
    int canMigrateStatus;
    int messageEntryID;
    int unk_0C;
    SaveData *saveData;
    TrainerInfo *trainerInfo;
    Options *options;
    int messageBoxFrame;
    BgConfig *bgConfig;
    int unk_24;
    SpriteList *unk_28;
    G2dRenderer unk_2C;
    SpriteResourceCollection *unk_1B8[6];
    SpriteResource *unk_1D0[6];
    SpriteResourcesHeader unk_1E8;
    UnkStruct_ov97_02234A2C_sub1 unk_20C[GBA_MAX_MONS_PER_BOX];
    TouchScreenRect touchScreenRects[GBA_MAX_MONS_PER_BOX + 4];
    Sprite *unk_3FC[4];
    Sprite *unk_40C[4];
    Sprite *unk_41C[4];
    SelectedMonData selectedMonData[CATCHING_SHOW_MONS];
    int selectedCount;
    Sprite *selectedMonIcons[CATCHING_SHOW_MONS];
    UnkStruct_ov97_02233DAC unk_490;
    Window unk_4DC;
    Window unk_4EC;
    Window unk_4FC;
    int unk_50C;
    int unk_510;
    GBASaveSlot saveSlot;
    GBAPokemonStorage *pokemonStorage;
    int currentBox;
    int fullSelectionTimer; // Used track how long to wait until fade out once all 6 mon have been selected.
    YesNoTouchMenu *yesNoTouchMenu;
    UnkStruct_ov97_02233B8C unk_E8F0;
    UnkStruct_ov97_0223F434 unk_E8FC[GBA_MAX_MONS_PER_BOX];
    void (*unk_12664)(void);
    String *unk_12668;
    String *unk_1266C;
} GBAMigrator;

void ov97_02234A2C(GBAMigrator *migrator, int boxNum);
void ov97_022349E0(GBAMigrator *migrator);
void ov97_02234ECC(GBAMigrator *migrator);
void ov97_02235310(GBAMigrator *migrator);
void CopySelectedMonToPalParkTransfer(GBAMigrator *migrator);
void String_CopyNumChars(String *param0, const u16 *param1, u32 param2);
void String_CopyChars(String *param0, const u16 *param1);
void BoxMonGBAToBoxMon(GBABoxPokemon *gbaBoxMon, BoxPokemon *boxMon);

extern UnkStruct_ov97_0223F434 *Unk_ov97_0223F434;

extern int sGBAHMMoves[8];

extern int sMigrateFromGBAGameMessageIDs[];

extern int sSavingOnGBAGameAndPlatinumMessageIDs[];

extern u8 sGBAGameRectPalettes[];

extern int sCannotMigrateMessageIDs[];

BOOL IsGBASpeciesInvalid(int speciesGBA);

void ov97_02233B44(GBAMigrator *migrator);

int ov97_02233B8C(GBAMigrator *migrator);

void ov97_02233CE4(GBAMigrator *migrator);

void CopySelectedMonToPalParkTransfer(GBAMigrator *migrator);

int ov97_02233DAC(UnkStruct_ov97_02233DAC *param0, String *param1, int param2);

void ov97_02233DD0(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

void ov97_02233F74(void);

void ov97_02233FA4(GBAMigrator *migrator);

void ov97_022340B0(GBAMigrator *migrator);

void ov97_022340FC(AffineSpriteListTemplate *param0, GBAMigrator *migrator, SpriteResourcesHeader *param2, int param3);

int GetGBABoxMonSpeciesInBox(GBAMigrator *migrator, int boxId, int boxPosition);

int IsGBABoxMonEggInBox(GBAMigrator *migrator, int boxId, int boxPosition);

int GetGBABoxMonPersonalityInBox(GBAMigrator *migrator, int boxId, int boxPosition);

void ov97_02234190(TouchScreenRect *rect, int param1, int param2, int param3, int param4);

void *ov97_022341B4(u32 narcID, u32 memberIndex, NNSG2dCharacterData **param2, enum HeapID heapID);

void ov97_022341EC(u32 memberIndex, NNSG2dCharacterData **param1, void *param2, NARC *param3);

#define NUM_UNOWN_FORMS 28

#define GET_UNOWN_LETTER_FROM_PERSONALITY(personality) ((                                          \
                                                            (((personality) & 0x03000000) >> 18)   \
                                                            | (((personality) & 0x00030000) >> 12) \
                                                            | (((personality) & 0x00000300) >> 6)  \
                                                            | (((personality) & 0x00000003) >> 0)) \
    % NUM_UNOWN_FORMS)

u8 GetSpeciesGBAForm(int speciesNDS, u32 personality, int gbaVersion);

void ov97_02234278(int species, int isEgg, u32 personality, int gbaVersion, int param4, Sprite *iconSprite);

// speciesGBA is reused to store NDS species
void ov97_022342E4(int speciesGBA, int isEgg, int form, int param3, Sprite *monIconSprite, void *param5, NARC *param6);

void ov97_02234364(void);

void ov97_022343A8(GBAMigrator *migrator);

void InitBoxPokemonSprites(GBAMigrator *migrator);

Sprite *ov97_02234638(GBAMigrator *migrator, int param1, int param2, int param3, int param4);

void ov97_0223468C(GBAMigrator *migrator);

BOOL BoxMonGBAIsEgg(GBAMigrator *migrator, int boxPosition);

BOOL BoxMonGBAHasHM(GBAMigrator *migrator, int boxPosition);

extern u16 sInvalidGBAItems[146];

BOOL BoxMonGBAHasInvalidItem(GBAMigrator *migrator, int boxPosition);

BOOL IsBoxMonGBAInvalidSpecies(GBAMigrator *migrator, int boxPosition);

int GBAMigrator_TrySelectGBABoxMon(GBAMigrator *migrator, int boxPosition);

void ov97_022349E0(GBAMigrator *migrator);

void ov97_02234A2C(GBAMigrator *migrator, int boxNum);

void ov97_02234AB4(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon);

void PrintGBABoxMonInfo(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon);

void ov97_02234CC4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov97_02234CF4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov97_02234D28(BgConfig *bgConfig);

void ov97_02234DFC(GBAMigrator *migrator);

void ov97_02234E7C(GBAMigrator *migrator)
{
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__MYSTERY, gba_migration_box_NSCR_lz, migrator->bgConfig, 2, 0, 32 * 24 * 2, 1, HEAP_ID_MIGRATE_FROM_GBA);
    Bg_ChangeTilemapRectPalette(migrator->bgConfig, 2, 0, 0, 32, 24, sGBAGameRectPalettes[migrator->gbaVersion]);
    Bg_CopyTilemapBufferToVRAM(migrator->bgConfig, 2);
}

void ov97_02234ECC(GBAMigrator *migrator)
{
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(14), HEAP_ID_MIGRATE_FROM_GBA);
    LoadStandardWindowGraphics(migrator->bgConfig, BG_LAYER_MAIN_0, 0x3F0, 14, 0, HEAP_ID_MIGRATE_FROM_GBA);
    LoadMessageBoxGraphics(migrator->bgConfig, BG_LAYER_MAIN_0, 0x3F0 - (18 + 12), 13, migrator->messageBoxFrame, HEAP_ID_MIGRATE_FROM_GBA);

    memset(&migrator->unk_490, 0, sizeof(UnkStruct_ov97_02233DAC));

    migrator->unk_490.unk_00 = &migrator->unk_4FC;
    migrator->unk_490.unk_08 = 2;
    migrator->unk_490.unk_0C = 1;
    migrator->unk_490.unk_10 = 27;
    migrator->unk_490.unk_14 = 4;
    migrator->unk_490.bgLayer = BG_LAYER_MAIN_0;
    migrator->unk_490.unk_28 = 1;
    migrator->unk_490.unk_20 = 0 + 1;
    migrator->unk_490.unk_2C = TEXT_COLOR(1, 2, 15);
    migrator->unk_490.unk_30 = TEXT_COLOR(15, 2, 15);
    migrator->unk_490.unk_38 = NULL;
    migrator->unk_490.unk_3C = NULL;
}

void ov97_02234F88(GBAMigrator *migrator)
{
    int i, species, isEgg, gbaVersion;
    u32 personality;
    AffineSpriteListTemplate v5;

    for (i = 0; i < GBA_MAX_MONS_PER_BOX; i++) {
        Sprite_SetDrawFlag(migrator->unk_20C[i].monIconSprite, FALSE);
        Sprite_SetDrawFlag(migrator->unk_20C[i].heldItemSprite, FALSE);
    }

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        Sprite_SetDrawFlag(migrator->selectedMonData[i].selectionSprite, FALSE);
    }

    Sprite_SetDrawFlag(migrator->unk_3FC[0], FALSE);
    Sprite_SetDrawFlag(migrator->unk_41C[0], FALSE);
    Sprite_SetDrawFlag(migrator->unk_40C[0], FALSE);

    ov97_022340FC(&v5, migrator, &migrator->unk_1E8, NNS_G2D_VRAM_TYPE_2DMAIN);

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        v5.position.x = FX32_ONE * (i * 40 + 28);
        v5.position.y = FX32_ONE * 142;

        migrator->selectedMonIcons[i] = SpriteList_AddAffine(&v5);

        Sprite_SetAnimateFlag(migrator->selectedMonIcons[i], 1);
        Sprite_SetAnim(migrator->selectedMonIcons[i], 10 + i);
        Sprite_SetExplicitPriority(migrator->selectedMonIcons[i], 1);
        Sprite_SetDrawFlag(migrator->selectedMonIcons[i], TRUE);

        species = GetGBABoxMonSpeciesInBox(migrator, migrator->selectedMonData[i].boxId, migrator->selectedMonData[i].boxPosition);
        isEgg = IsGBABoxMonEggInBox(migrator, migrator->selectedMonData[i].boxId, migrator->selectedMonData[i].boxPosition);
        personality = GetGBABoxMonPersonalityInBox(migrator, migrator->selectedMonData[i].boxId, migrator->selectedMonData[i].boxPosition);
        gbaVersion = gSystem.gbaCartridgeVersion;

        ov97_02234278(species, isEgg, personality, gbaVersion, i, migrator->selectedMonIcons[i]);
    }

    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__MYSTERY, gba_migration_confirm_NSCR_lz, migrator->bgConfig, 2, 0, 32 * 24 * 2, 1, HEAP_ID_MIGRATE_FROM_GBA);
    Bg_ChangeTilemapRectPalette(migrator->bgConfig, BG_LAYER_MAIN_2, 0, 0, 32, 24, sGBAGameRectPalettes[migrator->gbaVersion]);
    Bg_CopyTilemapBufferToVRAM(migrator->bgConfig, BG_LAYER_MAIN_2);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(14), HEAP_ID_MIGRATE_FROM_GBA);
    LoadStandardWindowGraphics(migrator->bgConfig, BG_LAYER_MAIN_0, 0x3F0, 14, 0, HEAP_ID_MIGRATE_FROM_GBA);
    LoadMessageBoxGraphics(migrator->bgConfig, BG_LAYER_MAIN_0, 0x3F0 - (18 + 12), 13, migrator->messageBoxFrame, HEAP_ID_MIGRATE_FROM_GBA);

    ov97_02234ECC(migrator);
    migrator->unk_490.messageEntryID = MigrateFromGBA_Text_SixChosenWillMigrate;
    ov97_02233DD0(migrator, &migrator->unk_490, 0x8 | 0x10);
}

void ov97_02235158(Window *window)
{
    if (window->bgConfig != NULL) {
        Window_EraseMessageBox(window, 0);
        Window_ClearAndCopyToVRAM(window);
        Window_Remove(window);
    }
}

void ResetChosenPokemonData(GBAMigrator *migrator)
{
    int i;

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        Sprite_Delete(migrator->selectedMonIcons[i]);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 1);
    ov97_02235158(&migrator->unk_4FC);

    Sprite_SetDrawFlag(migrator->unk_3FC[0], TRUE);
    Sprite_SetDrawFlag(migrator->unk_41C[0], TRUE);
    Sprite_SetDrawFlag(migrator->unk_40C[0], TRUE);

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        migrator->selectedMonData[i].boxPosition = -1;
        migrator->selectedMonData[i].boxId = GBA_MAX_PC_BOXES;
    }

    migrator->selectedCount = 0;
}

void ov97_022351F0(GBAMigrator *migrator)
{
    int i;

    SetVBlankCallback(NULL, NULL);

    for (i = 0; i < GBA_MAX_MONS_PER_BOX; i++) {
        if (migrator->unk_20C[i].monIconSprite != NULL) {
            Sprite_Delete(migrator->unk_20C[i].monIconSprite);
        }

        if (migrator->unk_20C[i].heldItemSprite != NULL) {
            Sprite_Delete(migrator->unk_20C[i].heldItemSprite);
        }
    }

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        if (migrator->selectedMonData[i].selectionSprite) {
            Sprite_Delete(migrator->selectedMonData[i].selectionSprite);
        }
    }

    if (migrator->unk_3FC[0]) {
        Sprite_Delete(migrator->unk_3FC[0]);
    }

    if (migrator->unk_41C[0]) {
        Sprite_Delete(migrator->unk_41C[0]);
    }

    if (migrator->unk_40C[0]) {
        Sprite_Delete(migrator->unk_40C[0]);
    }

    ov97_02235158(&migrator->unk_4DC);
    ov97_02235158(&migrator->unk_4EC);
    ov97_02235158(&migrator->unk_4FC);

    Font_Free(FONT_SUBSCREEN);
    SpriteTransfer_ResetCharTransfer(migrator->unk_1D0[0]);
    SpriteTransfer_ResetPlttTransfer(migrator->unk_1D0[1]);

    for (i = 0; i < 6; i++) {
        SpriteResourceCollection_Delete(migrator->unk_1B8[i]);
    }

    SpriteList_Delete(migrator->unk_28);
    migrator->unk_28 = NULL;

    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();

    YesNoTouchMenu_Free(migrator->yesNoTouchMenu);
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();

    Bg_FreeTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_0);
    Bg_FreeTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(migrator->bgConfig, BG_LAYER_MAIN_3);
}

void ov97_02235310(GBAMigrator *migrator)
{
    YesNoTouchMenuParams v0;

    v0.bgConfig = migrator->bgConfig;
    v0.bgLayer = BG_LAYER_MAIN_0;
    v0.baseTile = 512;
    v0.palette = 8;
    v0.tilemapLeft = 25;
    v0.tilemapTop = 7;

    YesNoTouchMenu_InitWithParams(migrator->yesNoTouchMenu, &v0);
}

void ov97_02235344(GBAMigrator *migrator)
{
    UnkStruct_ov97_02233DAC v0;
    StringTemplate *strTemplate;
    String *string;
    u16 playerName[GBA_PLAYER_NAME_LEN + 1];

    GBA_ConvertStringToDS(GetGBAPlayerName(), playerName, GBA_PLAYER_NAME_LEN + 1, GBACart_GetLanguage());

    strTemplate = StringTemplate_Default(HEAP_ID_MIGRATE_FROM_GBA);
    string = String_Init(GBA_PLAYER_NAME_LEN + 1, HEAP_ID_MIGRATE_FROM_GBA);

    String_CopyChars(string, playerName);
    StringTemplate_SetString(strTemplate, 1, string, 0, 1, GAME_LANGUAGE);

    ov97_02234ECC(migrator);

    migrator->unk_490.messageEntryID = sMigrateFromGBAGameMessageIDs[migrator->gbaVersion];
    migrator->unk_490.unk_40 = strTemplate;

    ov97_02233DD0(migrator, &migrator->unk_490, 0x8 | 0x10);

    String_Free(string);
    StringTemplate_Free(strTemplate);

    ov97_02235310(migrator);
}

void ov97_022353CC(void *param0);

int GetCanMigrateStatus(GBAMigrator *migrator);

BOOL ov97_022354C4(GBAMigrator *migrator, int canMigrateStatus);

BOOL ov97_02235528(GBAMigrator *migrator, int cannotMigrateID);

BOOL ov97_02235590(GBAMigrator *migrator, int param1);

int GBAMigrator_Init(ApplicationManager *appMan, int *state);

extern int gIgnoreCartridgeForWake;

int GBAMigrator_Main(ApplicationManager *appMan, int *state);

int GBAMigrator_Exit(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate gGBAMigratorAppTemplate;
