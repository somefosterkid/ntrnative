#include "global.h"
#include "overlay_74_gbamigrator.h"

#include "overlay_manager.h"
#include "sprite_resources_header.h"
#include "overlay_41_sprite_resource_collection.h"
#include "g2d_renderer.h"
#include "sys_task.h"
#include "constants/heap.h"
#include "screen_fade.h"
#include "save.h"
#include "options.h"
#include "pm_string.h"
#include "sprite.h"
#include "screen_fade_internal.h"
#include "touch_hitbox_controller.h"
#include "gf_gfx_planes.h"
#include "struct_defs/resdat_narc_structs.h"
#include "bg_window.h"
#include "player_data.h"
#include "message_format.h"
#include "yes_no_prompt.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"
#include "overlay_80_frontier_brain_encounter.h"

struct OverlayManager;

struct OverlayManagerTemplate;

struct Background;

struct BgConfig;

struct GBABoxPokemon;

struct GBAPokemonSubstruct0;

struct GBAPokemonSubstruct1;

struct GBAPokemonSubstruct2;

struct GBAPokemonSubstruct3;

struct Options;

struct SaveBlockInfo;

struct SaveData;

struct SaveDataBody;

struct SaveDataState;

struct SavePageInfo;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct SysTask;

struct SysTaskQueue;

struct TouchHitboxController;

struct TouchScreenHitTableActionStateInternal;

struct PlayerProfile;

struct Window;

struct YesNoButtonAnimData;

struct YesNoButtonSprite;

struct YesNoPrompt;

typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);

typedef u16 charcode_t;

enum SaveBlockID {
    SAVE_BLOCK_ID_NORMAL = 0,
    SAVE_BLOCK_ID_BOXES,

    SAVE_BLOCK_ID_MAX
};

typedef struct SaveBlockInfo {
    u8 saveBlockID;
    u8 sectorStartPos;
    u8 sectorsInUse;
    u32 offset;
    u32 size;
} SaveBlockInfo;

typedef struct SavePageInfo {
    int pageID;
    u32 size;
    u32 location;
    u16 checksum;
    u16 blockID;
} SavePageInfo;

typedef struct SaveDataBody {
    u8 data[(0x1000) * 32];
} SaveDataBody;

typedef struct SaveDataState {
    BOOL fullSaveMode;
    int startBlock;
    int currentBlock;
    int endBlock;
    s32 lockID;
    int mainSequence;
    u32 globalCounterBackup;
    u32 blockCounterBackup[SAVE_BLOCK_ID_MAX];
    volatile BOOL locked;
} SaveDataState;

void Save_Cancel(SaveData *saveData);

typedef struct StringTemplateArgHeader {
    u8 unused_00;
    u8 unused_01;
    u8 unused_02;
    u8 unused_03;
} StringTemplateArgHeader;

typedef struct StringTemplateArg {
    StringTemplateArgHeader header;
    String *string;
} StringTemplateArg;

int PmAgbCartridgeGetOffsets(GBASaveSlot *saveSlot);

void ResetLoadedGBACartInfo(void);

int ov97_022360D8(void);

GBAPokemonStorage *ov74_02233F4C(void);

void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);

void *WaitingIcon_New(Window *window, u32 baseTile);

void sub_0200F450(void *taskData);

void Main_SetVBlankIntrCB(Callback cb, void *data);

BOOL IsPaletteFadeFinished(void);

BOOL PlaySE(u16 seqID);

extern int TouchScreen_CheckRectanglePressed(const TouchscreenHitbox rects[]);

void sub_0209A8E0(enum HeapID heapID);

typedef struct TouchScreenHitTableActionStateInternal TouchScreenHitTableActionStateInternal;

enum YesNoTouchButton {
    BUTTON_YES = 0,
    BUTTON_NO,
    BUTTON_COUNT,
    BUTTON_NONE,
};

typedef struct YesNoButtonAnimData {
    const fx32 *frameThresholds;
    u32 frameCount;
    fx32 frameProgress;
} YesNoButtonAnimData;

typedef struct YesNoButtonSprite {
    BgConfig *bgConfig;
    enum GFBgLayer bgLayer;
    void *nscrBuffers[4];
    NNSG2dScreenData *screenData[4];
    YesNoButtonAnimData animData;
    u8 tilemapLeft;
    u8 tilemapTop;
    u8 animFrame;
} YesNoButtonSprite;

void YesNoPrompt_Reset(YesNoPrompt *menu);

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

void ov97_02235310(GBAMigrator *migrator);

extern int ov74_0223C968[6];

void ov97_02233B44(GBAMigrator *migrator);

int ov97_02233B8C(GBAMigrator *migrator);

void ov97_02233CE4(GBAMigrator *migrator);

void ov97_02233DD0(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

void ov97_02233F74(void);

void ov97_02233FA4(GBAMigrator *migrator);

void ov74_02231CFC(GBAMigrator *migrator);

void *ov74_02231E00(u32 narcID, u32 memberIndex, NNSG2dCharacterData **param2, enum HeapID heapID);

void ov97_022343A8(GBAMigrator *migrator);

void InitBoxPokemonSprites(GBAMigrator *migrator);

void ov97_0223468C(GBAMigrator *migrator);

int GBAMigrator_TrySelectGBABoxMon(GBAMigrator *migrator, int boxPosition);

void PrintGBABoxMonInfo(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon);

void ov97_02234CC4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov97_02234CF4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov97_02234DFC(GBAMigrator *migrator);

void ov97_02234E7C(GBAMigrator *migrator);

void ov97_02234F88(GBAMigrator *migrator);

void ov97_02235158(Window *window);

void ResetChosenPokemonData(GBAMigrator *migrator);

void ov97_022351F0(GBAMigrator *migrator);

void ov97_02235344(GBAMigrator *migrator);

void ov74_02233024(void *param0);

int GetCanMigrateStatus(GBAMigrator *migrator);

BOOL ov97_022354C4(GBAMigrator *migrator, int canMigrateStatus);

BOOL ov97_02235528(GBAMigrator *migrator, int cannotMigrateID);

BOOL ov97_02235590(GBAMigrator *migrator, int param1);

extern int _02111864;

int ov74_022332F4(OverlayManager *appMan, int *state);

void ShowGBACartRemovedError(enum HeapID heapID);

void PmAgbCartridgeUnlinkSpec(void);

u16 ov74_02233CE4(void);

void ov74_02231790(GBAMigrator *migrator);

void ov74_02232A48(GBAMigrator *migrator);

void ov74_02231BC0(void);

void ov74_02231BF0(GBAMigrator *migrator);

void ov74_022322D8(GBAMigrator *migrator);

void ov74_02232910(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov74_02232F9C(GBAMigrator *migrator);

void ov74_02232940(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

BOOL ov74_0223319C(GBAMigrator *migrator, int param1);

void ov74_02232F5C(GBAMigrator *migrator);

int ov74_02233060(GBAMigrator *migrator);

BOOL ov74_02233134(GBAMigrator *migrator, int cannotMigrateID);

void ov74_02231A1C(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

void ov74_02231930(GBAMigrator *migrator);

BOOL ov74_022330D0(GBAMigrator *migrator, int canMigrateStatus);

void ov74_02232DA4(Window *window);

void ov74_02232AC8(GBAMigrator *migrator);

void ov74_02232154(GBAMigrator *migrator);

void ov74_02231FF4(GBAMigrator *migrator);

void ov74_02232758(GBAMigrator *migrator, GBABoxPokemon *gbaBoxMon);

int ov74_022324A0(GBAMigrator *migrator, int boxPosition);

void ov74_02232BD4(GBAMigrator *migrator);

void ov74_02232DC4(GBAMigrator *migrator);

int ov74_022317D8(GBAMigrator *migrator);

void ov74_02232E3C(GBAMigrator *migrator);

int ov74_022332F4(OverlayManager *appMan, int *state) {
    int boxPos, gbaMonValidity, v2;
    GBAMigrator *migrator = OverlayManager_GetData(appMan);

    CTRDG_IsExisting();

    if ((CTRDG_IsPulledOut() == 1) || _02111864) {
        UnkStruct_ov97_02233B8C *v4 = &migrator->unk_E8F0;

        if ((v4->unk_00 == 3) || (v4->unk_00 == 4)) {
            Save_Cancel(migrator->saveData);
        }

        ShowGBACartRemovedError(HEAP_ID_76);
    }

    migrator->unk_0C++;

    switch (*state) {
    case GBA_MIGRATOR_STATE_0:
        PmAgbCartridgeUnlinkSpec();
        migrator->unk_4A8 = PmAgbCartridgeGetOffsets(&migrator->saveSlot);

        if (migrator->unk_4A8 == 0) {
            migrator->unk_4AC = ov74_02233CE4();

            if (migrator->unk_4AC == 0) {
                migrator->pokemonStorage = ov74_02233F4C();
                migrator->currentBox = migrator->pokemonStorage->currentBox;
            } else {
                migrator->canMigrateStatus = CANNOT_MIGRATE_GBA_PAK_READ_ERROR;
            }
        } else {
            (void)0;
        }

        ov74_02231790(migrator);
        *state = GBA_MIGRATOR_STATE_1;
        break;

    case GBA_MIGRATOR_STATE_1:
        ov74_02232A48(migrator);
        ov74_02231BC0();
        ov74_02231BF0(migrator);
        ov74_02231CFC(migrator);
        ov74_022322D8(migrator);

        Main_SetVBlankIntrCB(ov74_02233024, migrator);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, 0);

        if (migrator->canMigrateStatus == CANNOT_MIGRATE_GBA_PAK_READ_ERROR) {
            ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_IN, 11, state);
        } else {
            *state = GBA_MIGRATOR_STATE_2;
        }
        break;
    case GBA_MIGRATOR_STATE_2:
        ov74_02232F9C(migrator);
        ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_IN, 3, state);
        break;
    case GBA_MIGRATOR_STATE_3:
        boxPos = YesNoPrompt_HandleInput(migrator->yesNoTouchMenu);

        switch (boxPos) {
        case 1:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
#ifdef HEARTGOLD
            migrator->messageEntryID = 34;
#else
            migrator->messageEntryID = 35;
#endif
            *state = GBA_MIGRATOR_STATE_4;
            break;
        case 2:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            ov74_02232940(migrator, FADE_TYPE_BRIGHTNESS_OUT, 24, state);
            break;
        }
        break;
    case GBA_MIGRATOR_STATE_4:
        if (ov74_0223319C(migrator, 1)) {
            ov74_02232F5C(migrator);
            *state = GBA_MIGRATOR_STATE_5;
        }
        break;
    case GBA_MIGRATOR_STATE_5:
        boxPos = YesNoPrompt_HandleInput(migrator->yesNoTouchMenu);

        switch (boxPos) {
        case 1:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);

            migrator->canMigrateStatus = ov74_02233060(migrator);

            if (migrator->canMigrateStatus != CAN_MIGRATE) {
                if ((migrator->canMigrateStatus == CANNOT_MIGRATE_DIFFERENT_CONSOLE)
                    || (migrator->canMigrateStatus == CANNOT_MIGRATE_INTERNAL_CLOCK_ALTERED)) {
                    *state = GBA_MIGRATOR_STATE_8;
                } else {
                    *state = GBA_MIGRATOR_STATE_11;
                }
            } else {
                migrator->messageEntryID = 6;
                *state = GBA_MIGRATOR_STATE_6;
            }
            break;
        case 2:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            ov74_02232940(migrator, FADE_TYPE_BRIGHTNESS_OUT, 24, state);
            break;
        }
        break;
    case GBA_MIGRATOR_STATE_6:
        if (ov74_0223319C(migrator, 1)) {
            *state = GBA_MIGRATOR_STATE_7;
        }
        break;
    case GBA_MIGRATOR_STATE_7:
        if (gSystem.touchNew || gSystem.newKeys) {
            ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_OUT, 12, state);
        }
        break;
    case GBA_MIGRATOR_STATE_8:
        if (ov74_02233134(migrator, migrator->canMigrateStatus)) {
            *state = GBA_MIGRATOR_STATE_9;
        }
        break;
    case GBA_MIGRATOR_STATE_9:
        boxPos = YesNoPrompt_HandleInput(migrator->yesNoTouchMenu);

        switch (boxPos) {
        case 1:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            migrator->unk_42C.unk_44 = 0;
            migrator->unk_42C.messageEntryID = 40;
            ov74_02231A1C(migrator, &migrator->unk_42C, 0);
            migrator->unk_E8F0.unk_08 = WaitingIcon_New(&migrator->unk_498, 0x3F0 - (18 + 12));
            *state = GBA_MIGRATOR_STATE_10;
            break;
        case 2:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            ov74_02232940(migrator, FADE_TYPE_BRIGHTNESS_OUT, 24, state);
            break;
        }
        break;
    case GBA_MIGRATOR_STATE_10:
        ov74_02231930(migrator);
        sub_0200F450(migrator->unk_E8F0.unk_08);
        migrator->canMigrateStatus = CANNOT_MIGRATE_CLOCK_ADJUSTED;
        *state = GBA_MIGRATOR_STATE_11;
        break;
    case GBA_MIGRATOR_STATE_11:
        if (ov74_022330D0(migrator, migrator->canMigrateStatus)) {
            *state = GBA_MIGRATOR_STATE_22;
        }
        break;
    case GBA_MIGRATOR_STATE_12:
        ov74_02232DA4(&migrator->unk_498);
        ov74_02232AC8(migrator);
        ov74_02232154(migrator);
        ov74_02231FF4(migrator);

        Main_SetVBlankIntrCB(ov74_02233024, migrator);
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, 1);

        ov74_02232758(migrator, 0L);
        ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_IN, 13, state);

        break;
    case GBA_MIGRATOR_STATE_13:
        boxPos = TouchscreenHitbox_FindRectAtTouchNew((const TouchscreenHitbox *)migrator->touchScreenRects);

        if (boxPos != -1) {
            if (boxPos < (5 * 6)) {
                gbaMonValidity = ov74_022324A0(migrator, boxPos);

                if (gbaMonValidity == GBA_MON_STATE_SELECTED) {
                    ov74_02232758(migrator, &(migrator->pokemonStorage->boxes[migrator->currentBox][boxPos]));

                    if (migrator->selectedCount == 6) {
                        migrator->fullSelectionTimer = 45;
                        *state = GBA_MIGRATOR_STATE_WAIT_FOR_FULL_SELECTION_TIMER;
                    }
                } else if (gbaMonValidity == GBA_MON_STATE_DESELECTED) {
                    ov74_02232758(migrator, 0L);
                } else if (gbaMonValidity == GBA_MON_STATE_IS_EGG) {
                    migrator->messageEntryID = 8;
                    *state = GBA_MIGRATOR_STATE_14;
                } else if (gbaMonValidity == GBA_MON_STATE_HAS_HM) {
                    migrator->messageEntryID = 9;
                    *state = GBA_MIGRATOR_STATE_14;
                } else if (gbaMonValidity == GBA_MON_STATE_HAS_INVALID_ITEM) {
                    migrator->messageEntryID = 38;
                    *state = GBA_MIGRATOR_STATE_14;
                } else if (gbaMonValidity == GBA_MON_STATE_IS_INVALID_SPECIES) {
                    migrator->messageEntryID = 38;
                    *state = GBA_MIGRATOR_STATE_14;
                }
            } else {
                switch (boxPos) {
                case ((5 * 6) + 1):
                    if (migrator->currentBox == 0) {
                        migrator->currentBox = 14 - 1;
                    } else {
                        migrator->currentBox--;
                    }

                    ov74_02231FF4(migrator);
                    PlaySE(1500);
                    break;
                case ((5 * 6) + 2):
                    if (++migrator->currentBox == 14) {
                        migrator->currentBox = 0;
                    }

                    ov74_02231FF4(migrator);
                    PlaySE(1500);
                    break;
                case ((5 * 6) + 0):
                    ov74_02232940(migrator, FADE_TYPE_BRIGHTNESS_OUT, 24, state);
                    PlaySE(1500);
                    break;
                }
            }
        }
        break;
    case GBA_MIGRATOR_STATE_14:
        if (ov74_0223319C(migrator, 0)) {
            ov74_02232DA4(&migrator->unk_498);
            *state = GBA_MIGRATOR_STATE_13;
        }
        break;
    case GBA_MIGRATOR_STATE_WAIT_FOR_FULL_SELECTION_TIMER:
        if (--migrator->fullSelectionTimer == 0) {
            ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_OUT, 16, state);
        }
        break;
    case GBA_MIGRATOR_STATE_16:
        ov74_02232BD4(migrator);
        ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_IN, 17, state);
        ov74_02232F5C(migrator);

        break;
    case GBA_MIGRATOR_STATE_17:
        boxPos = YesNoPrompt_HandleInput(migrator->yesNoTouchMenu);

        switch (boxPos) {
        case 1:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            *state = GBA_MIGRATOR_STATE_18;
            break;
        case 2:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_OUT, 20, state);
            break;
        }
        break;
    case GBA_MIGRATOR_STATE_18: {

        migrator->unk_42C.messageEntryID = 11;

        ov74_02231A1C(migrator, &migrator->unk_42C, 0);
        ov74_02232F5C(migrator);

        PlaySE(1500);
        *state = GBA_MIGRATOR_STATE_19;
    } break;
    case GBA_MIGRATOR_STATE_19:
        boxPos = YesNoPrompt_HandleInput(migrator->yesNoTouchMenu);

        switch (boxPos) {
        case 1:
            migrator->unk_42C.messageEntryID = ov74_0223C968[migrator->gbaVersion];
            ov74_02231A1C(migrator, &migrator->unk_42C, 0);
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            migrator->unk_E8F0.unk_00 = 0;
            migrator->unk_E8F0.unk_08 = WaitingIcon_New(&migrator->unk_498, 0x3F0 - (18 + 12));
            *state = GBA_MIGRATOR_STATE_21;
            sub_0201A728(1 << 2);
            break;
        case 2:
            YesNoPrompt_Reset(migrator->yesNoTouchMenu);
            ov74_02232910(migrator, FADE_TYPE_BRIGHTNESS_OUT, 20, state);
            break;
        }
        break;
    case GBA_MIGRATOR_STATE_20:
        ov74_02232DC4(migrator);
        *state = GBA_MIGRATOR_STATE_12;
        break;
    case GBA_MIGRATOR_STATE_21:
        v2 = ov74_022317D8(migrator);

        if (v2 != 10) {
            sub_0200F450(migrator->unk_E8F0.unk_08);
            PlaySE(1562);

            if (v2 == 11) {
#ifdef HEARTGOLD
                migrator->unk_42C.messageEntryID = 29;
#else
                migrator->unk_42C.messageEntryID = 30;
#endif
            } else {
                migrator->unk_42C.messageEntryID = 36;
            }

            ov74_02231A1C(migrator, &migrator->unk_42C, 0);
            *state = GBA_MIGRATOR_STATE_22;
            sub_0201A738(1 << 2);
        }
        break;
    case GBA_MIGRATOR_STATE_22:
        if (gSystem.touchNew || gSystem.newKeys) {
            ov74_02232940(migrator, FADE_TYPE_BRIGHTNESS_OUT, 24, state);
            PlaySE(1500);
        }
        break;
    case GBA_MIGRATOR_STATE_FADE_OUT_TO_SELECTED_MON:
        if (IsPaletteFadeFinished()) {
            *state = migrator->unk_24;
        }
        break;
    case GBA_MIGRATOR_STATE_24:
        ov74_02232E3C(migrator);
        return 1;
        break;
    }

    if (migrator->unk_28 != 0L) {
        SpriteList_RenderAndAnimateSprites(migrator->unk_28);
    }

    return 0;
}
