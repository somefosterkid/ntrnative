#include "global.h"
#include "touchscreen.h"
#include "system.h"
#include "sys_task.h"
#include "yes_no_prompt.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"
#include "filesystem_files_def.h"
#include "constants/heap.h"
#include "gf_gfx_planes.h"
#include "bg_window.h"
#include "sprite.h"
#include "unk_0200A090.h"
#include "g2d_renderer.h"
#include "struct_defs/resdat_narc_structs.h"

struct BgConfig;

struct GBABoxPokemon;

struct GBAPokemonSubstruct0;

struct GBAPokemonSubstruct1;

struct GBAPokemonSubstruct2;

struct GBAPokemonSubstruct3;

struct Options;

struct GF_2DGfxRawResObj;

struct GF_2DGfxRawResMan;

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

struct SysTaskManager;

struct TouchHitboxController;

struct TouchScreenHitTableActionStateInternal;

struct PlayerProfile;

struct Window;

struct YesNoButtonAnimData;

struct YesNoButtonSprite;

struct YesNoPrompt;

typedef u16 charcode_t;

enum FadeType {
    FADE_TYPE_BRIGHTNESS_OUT = 0,
    FADE_TYPE_BRIGHTNESS_IN = 1,
    FADE_TYPE_DOWNWARD_OUT = 2,
    FADE_TYPE_DOWNWARD_IN = 3,
    FADE_TYPE_UPWARD_OUT = 4,
    FADE_TYPE_UNK_5 = 5,
    FADE_TYPE_UNK_6 = 6,
    FADE_TYPE_UNK_7 = 7,
    FADE_TYPE_UNK_8 = 8,
    FADE_TYPE_UNK_9 = 9,
    FADE_TYPE_UNK_10 = 10,
    FADE_TYPE_UNK_11 = 11,
    FADE_TYPE_UNK_12 = 12,
    FADE_TYPE_UNK_13 = 13,
    FADE_TYPE_UNK_14 = 14,
    FADE_TYPE_UNK_15 = 15,
    FADE_TYPE_CIRCLE_OUT = 16,
    FADE_TYPE_CIRCLE_IN = 17,
    FADE_TYPE_TOP_HALF_CIRCLE_OUT = 18,
    FADE_TYPE_TOP_HALF_CIRCLE_IN = 19,
    FADE_TYPE_UNK_20 = 20,
    FADE_TYPE_UNK_21 = 21,
    FADE_TYPE_UNK_22 = 22,
    FADE_TYPE_UNK_23 = 23,
    FADE_TYPE_UNK_24 = 24,
    FADE_TYPE_UNK_25 = 25,
    FADE_TYPE_UNK_26 = 26,
    FADE_TYPE_UNK_27 = 27,
    FADE_TYPE_UNK_28 = 28,
    FADE_TYPE_UNK_29 = 29,
    FADE_TYPE_UNK_30 = 30,
    FADE_TYPE_UNK_31 = 31,
    FADE_TYPE_UNK_32 = 32,
    FADE_TYPE_UNK_33 = 33,
    FADE_TYPE_UNK_34 = 34,
    FADE_TYPE_UNK_35 = 35,
    FADE_TYPE_UNK_36 = 36,
    FADE_TYPE_UNK_37 = 37,
    FADE_TYPE_UNK_38 = 38,
    FADE_TYPE_UNK_39 = 39,
    FADE_TYPE_CLAMP_OUT = 40,
    FADE_TYPE_CLAMP_IN = 41,
    FADE_TYPE_MAX = 42,
};

void BgCommitTilemapBufferToVram(BgConfig *bgConfig, u8 bgLayer);

void BgTilemapRectChangePalette(BgConfig *bgConfig, u8 bgLayer, u8 x, u8 y, u8 width, u8 height, u8 palette);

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

typedef struct SaveData SaveData;

typedef struct Options {
    u16 textSpeed : 4;
    u16 soundMode : 2;
    u16 battleStyle : 1;
    u16 battleScene : 1;
    u16 buttonMode : 2;
    u16 frame : 5;
    u16 : 1;
} Options;

typedef struct String {
    u16 maxsize;
    u16 size;
    u32 magic;
    u16 data[0];
} String;

void GfGfxLoader_LoadScrnData(enum NarcId narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, enum HeapID heapID);

void LoadFontPal0(enum GFPalLoadLocation palLocation, u32 palSlotOffset, enum HeapID heapID);

typedef u32 TextColor;

typedef struct SysTaskManager SysTaskManager;

typedef struct PlayerProfile {
    charcode_t name[7 + 1];
    u32 id;
    u32 money;
    u8 gender;
    u8 language;
    u8 johtoBadges;
    u8 avatar;
    u8 version;
    u8 gameClear : 1;
    u8 natDex : 1;
    u8 dummy;
    u8 kantoBadges;
} PlayerProfile;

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

typedef struct MessageFormat {
    u32 maxArgs;
    enum HeapID heapID;
    StringTemplateArg *args;
    String *templateBuf;
} MessageFormat;

void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);

void LoadUserFrameGfx1(BgConfig *bgConfig, GFBgLayer bgLayer, u16 tileOffset, u8 palOffset, u8 standardWindowType, u32 heapID);

void LoadUserFrameGfx2(BgConfig *bgConfig, GFBgLayer bgLayer, u16 tileOffset, u8 palOffset, u8 messageBoxFrame, u32 heapID);

typedef void (*TouchScreenHitTableAction)(u32, enum TouchScreenButtonState, void *);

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

void ov97_02234ECC(GBAMigrator *migrator);

extern u8 ov74_0223C960[6];

void ov97_02233DD0(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

void ov97_022340FC(SpriteTemplate *param0, GBAMigrator *migrator, SpriteResourcesHeader *param2, int param3);

int ov74_02231D70(GBAMigrator *migrator, int boxId, int boxPosition);

int ov74_02231D94(GBAMigrator *migrator, int boxId, int boxPosition);

int ov74_02231DB8(GBAMigrator *migrator, int boxId, int boxPosition);

void *ov74_02231E00(u32 narcID, u32 memberIndex, NNSG2dCharacterData **param2, enum HeapID heapID);

void ov97_02234278(int species, int isEgg, u32 personality, int gbaVersion, int param4, Sprite *iconSprite);

void ov97_02234CC4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov97_02234CF4(GBAMigrator *migrator, enum FadeType fadeType, int param2, int *state);

void ov74_02232BD4(GBAMigrator *migrator);

void ov74_02231EC4(int species, int isEgg, u32 personality, int gbaVersion, int param4, Sprite *iconSprite);

void ov74_02232B18(GBAMigrator *migrator);

void ov74_02231D48(SpriteTemplate *param0, GBAMigrator *migrator, SpriteResourcesHeader *param2, NNS_G2D_VRAM_TYPE param3);

void ov74_02231A1C(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);

void ov74_02232BD4(GBAMigrator *migrator) {
    int i, species, isEgg, gbaVersion;
    u32 personality;
    SpriteTemplate v5;

    for (i = 0; i < (5 * 6); i++) {
        Sprite_SetDrawFlag(migrator->unk_20C[i].monIconSprite, 0);
        Sprite_SetDrawFlag(migrator->unk_20C[i].heldItemSprite, 0);
    }

    for (i = 0; i < 6; i++) {
        Sprite_SetDrawFlag(migrator->selectedMonData[i].selectionSprite, 0);
    }

    Sprite_SetDrawFlag(migrator->unk_3FC[0], 0);
    Sprite_SetDrawFlag(migrator->unk_41C[0], 0);
    Sprite_SetDrawFlag(migrator->unk_40C[0], 0);

    ov74_02231D48(&v5, migrator, &migrator->unk_1E8, NNS_G2D_VRAM_TYPE_2DMAIN);

    for (i = 0; i < 6; i++) {
        v5.position.x = ((fx32)0x0000000000001000L) * (i * 40 + 28);
        v5.position.y = ((fx32)0x0000000000001000L) * 142;

        migrator->selectedMonIcons[i] = Sprite_CreateAffine(&v5);

        Sprite_SetAnimActiveFlag(migrator->selectedMonIcons[i], 1);
        Sprite_SetAnimCtrlSeq(migrator->selectedMonIcons[i], 10 + i);
        Sprite_SetPriority(migrator->selectedMonIcons[i], 1);
        Sprite_SetDrawFlag(migrator->selectedMonIcons[i], 1);

        species = ov74_02231D70(migrator, migrator->selectedMonData[i].boxId, migrator->selectedMonData[i].boxPosition);
        isEgg = ov74_02231D94(migrator, migrator->selectedMonData[i].boxId, migrator->selectedMonData[i].boxPosition);
        personality = ov74_02231DB8(migrator, migrator->selectedMonData[i].boxId, migrator->selectedMonData[i].boxPosition);
        gbaVersion = gSystem.unk6A;

        ov74_02231EC4(species, isEgg, personality, gbaVersion, i, migrator->selectedMonIcons[i]);
    }

    GfGfxLoader_LoadScrnData((enum NarcId)113, 25, migrator->bgConfig, 2, 0, 32 * 24 * 2, 1, HEAP_ID_76);
    BgTilemapRectChangePalette(migrator->bgConfig, GF_BG_LYR_MAIN_2, 0, 0, 32, 24, ov74_0223C960[migrator->gbaVersion]);
    BgCommitTilemapBufferToVram(migrator->bgConfig, GF_BG_LYR_MAIN_2);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG1, 0);
    LoadFontPal0(GF_PAL_LOCATION_MAIN_BG, ((14) * ((16) * sizeof(u16))), HEAP_ID_76);
    LoadUserFrameGfx1(migrator->bgConfig, GF_BG_LYR_MAIN_0, 0x3F0, 14, 0, HEAP_ID_76);
    LoadUserFrameGfx2(migrator->bgConfig, GF_BG_LYR_MAIN_0, 0x3F0 - (18 + 12), 13, migrator->messageBoxFrame, HEAP_ID_76);

    ov74_02232B18(migrator);
    migrator->unk_42C.messageEntryID = 10;
    ov74_02231A1C(migrator, &migrator->unk_42C, 0x8 | 0x10);
}
