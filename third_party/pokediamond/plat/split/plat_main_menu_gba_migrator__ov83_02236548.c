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

void ov97_02234E7C(GBAMigrator *migrator);

void ov97_02234ECC(GBAMigrator *migrator);

void ov97_02234F88(GBAMigrator *migrator);

void ov97_02235158(Window *window);

void ResetChosenPokemonData(GBAMigrator *migrator);

void ov97_022351F0(GBAMigrator *migrator);

void ov97_02235310(GBAMigrator *migrator);

void ov97_02235344(GBAMigrator *migrator);

void ov97_022353CC(void *param0);

int GetCanMigrateStatus(GBAMigrator *migrator)
{
    int timeDiff;
    u32 gbaTrainerId;
    MigratedPokemon *transferData = SaveData_GetPalParkTransfer(migrator->saveData);

    if (IsPalParkTransferMacAddressUnset(transferData) == FALSE) {
        if (MacAddressMatchesLastPalParkTransfer(transferData) == FALSE) {
            return CANNOT_MIGRATE_DIFFERENT_CONSOLE;
        }

        if (RtcOffsetMatchesLastPalParkTransfer(transferData) == FALSE) {
            return CANNOT_MIGRATE_INTERNAL_CLOCK_ALTERED;
        }

        gbaTrainerId = GetGBAPlayerTrainerId();
        timeDiff = PalParkTransfer_GetSecondsSinceLastTransfer(transferData, gbaTrainerId);

        if (timeDiff == 0) {
            timeDiff = (60 * 60 * 24) * 2;
        }

        if (timeDiff < (60 * 60 * 24)) {
            return CANNOT_MIGRATE_WAIT_FOR_FULL_DAY;
        }
    }

    {
        GBABoxPokemon *gbaBoxMon;
        int boxPos, boxNum, count = 0;

        for (boxNum = 0; boxNum < GBA_MAX_PC_BOXES; boxNum++) {
            for (boxPos = 0; boxPos < GBA_MAX_MONS_PER_BOX; boxPos++) {
                gbaBoxMon = &migrator->pokemonStorage->boxes[boxNum][boxPos];

                if (GBABoxPokemon_GetData(gbaBoxMon, GBA_MON_DATA_SANITY_HAS_SPECIES, NULL)) {
                    count++;
                }
            }
        }

        if (count < CATCHING_SHOW_MONS) {
            return CANNOT_MIGRATE_LESS_THAN_6_IN_GBA_BOXES;
        }
    }

    if (GetPalParkTransferMonCount(transferData) != 0) {
        return CANNOT_MIGRATE_ALREADY_STOCKED;
    }

    return CAN_MIGRATE;
}

BOOL ov97_022354C4(GBAMigrator *migrator, int canMigrateStatus)
{
    if (migrator->canMigrateStatus != CAN_MIGRATE) {
        ov97_02234ECC(migrator);
        RenderControlFlags_SetSpeedUpOnTouch(TRUE);
        migrator->unk_490.messageEntryID = sCannotMigrateMessageIDs[canMigrateStatus];
        migrator->unk_490.unk_44 = 1;
        ov97_02233DD0(migrator, &migrator->unk_490, 0x8 | 0x10);
        migrator->canMigrateStatus = CAN_MIGRATE;
    } else {
        if (Text_IsPrinterActive(migrator->unk_490.unk_48) == 0) {
            RenderControlFlags_SetSpeedUpOnTouch(FALSE);
            return TRUE;
        }
    }

    return FALSE;
}

BOOL ov97_02235528(GBAMigrator *migrator, int cannotMigrateID)
{
    if (migrator->canMigrateStatus != CAN_MIGRATE) {
        ov97_02234ECC(migrator);
        RenderControlFlags_SetSpeedUpOnTouch(TRUE);
        migrator->unk_490.messageEntryID = sCannotMigrateMessageIDs[cannotMigrateID];
        migrator->unk_490.unk_44 = 1;
        ov97_02233DD0(migrator, &migrator->unk_490, 0x8 | 0x10);
        migrator->canMigrateStatus = CAN_MIGRATE;
    } else {
        if (Text_IsPrinterActive(migrator->unk_490.unk_48) == 0) {
            ov97_02235310(migrator);
            RenderControlFlags_SetSpeedUpOnTouch(FALSE);
            return TRUE;
        }
    }

    return FALSE;
}

BOOL ov97_02235590(GBAMigrator *migrator, int param1)
{
    if (migrator->messageEntryID != -1) {
        ov97_02234ECC(migrator);
        RenderControlFlags_SetSpeedUpOnTouch(TRUE);
        migrator->unk_490.messageEntryID = migrator->messageEntryID;
        migrator->unk_490.unk_44 = param1;
        ov97_02233DD0(migrator, &migrator->unk_490, 0x8 | 0x10);
        migrator->messageEntryID = -1;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
    } else {
        if (param1) {
            if (Text_IsPrinterActive(migrator->unk_490.unk_48) == 0) {
                RenderControlFlags_SetSpeedUpOnTouch(FALSE);
                return TRUE;
            }
        } else {
            if (gSystem.touchPressed || gSystem.pressedKeys) {
                RenderControlFlags_SetSpeedUpOnTouch(FALSE);
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                return TRUE;
            }
        }
    }

    return FALSE;
}

int GBAMigrator_Init(ApplicationManager *appMan, int *state);

extern int gIgnoreCartridgeForWake;

int GBAMigrator_Main(ApplicationManager *appMan, int *state);

int GBAMigrator_Exit(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate gGBAMigratorAppTemplate;
