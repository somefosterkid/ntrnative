#ifndef POKEHEARTGOLD_OVERLAY_74_GBAMIGRATOR_H
#define POKEHEARTGOLD_OVERLAY_74_GBAMIGRATOR_H
#include "sprite_resources_header.h"

#include "g2d_renderer.h"
#include "bg_window.h"
#include "touchscreen.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"

// GBAMigrator (Pal Park migration, overlay 74): the 0x12610-byte app object
// (OverlayManager_CreateAndGetData in ov74_02233230) and the GBA save layout it reads.

struct GF_2DGfxResMan;
struct MessageFormat;
struct Options;
struct PlayerProfile;
struct SaveData;
struct Sprite;
struct SpriteList;
struct SpriteResource;
struct String;
struct YesNoPrompt;

// The GBA (Gen 3) box Pokemon and its four encrypted substructs, as stored on the cartridge.
typedef struct GBAPokemonSubstruct0 {
    u16 species;
    u16 heldItem;
    u32 experience;
    u8 ppBonuses;
    u8 friendship;
    u16 padding;
} GBAPokemonSubstruct0;

typedef struct GBAPokemonSubstruct1 {
    u16 moves[4];
    u8 pp[4];
} GBAPokemonSubstruct1;

typedef struct GBAPokemonSubstruct2 {
    u8 hpEV;
    u8 attackEV;
    u8 defenseEV;
    u8 speedEV;
    u8 spAttackEV;
    u8 spDefenseEV;
    u8 cool;
    u8 beauty;
    u8 cute;
    u8 smart;
    u8 tough;
    u8 sheen;
} GBAPokemonSubstruct2;

typedef struct GBAPokemonSubstruct3 {
    u32 pokerus : 8;
    u32 metLocation : 8;
    u32 metLevel : 7;
    u32 metGame : 4;
    u32 pokeball : 4;
    u32 otGender : 1;
    u32 hpIV : 5;
    u32 attackIV : 5;
    u32 defenseIV : 5;
    u32 speedIV : 5;
    u32 spAttackIV : 5;
    u32 spDefenseIV : 5;
    u32 isEgg : 1;
    u32 abilityNum : 1;
    u32 coolRibbon : 3;
    u32 beautyRibbon : 3;
    u32 cuteRibbon : 3;
    u32 smartRibbon : 3;
    u32 toughRibbon : 3;
    u32 championRibbon : 1;
    u32 winningRibbon : 1;
    u32 victoryRibbon : 1;
    u32 artistRibbon : 1;
    u32 effortRibbon : 1;
    u32 marineRibbon : 1;
    u32 landRibbon : 1;
    u32 skyRibbon : 1;
    u32 countryRibbon : 1;
    u32 nationalRibbon : 1;
    u32 earthRibbon : 1;
    u32 worldRibbon : 1;
    u32 unusedRibbons : 4;
    u32 modernFatefulEncounter : 1;
} GBAPokemonSubstruct3;

union GBAPokemonSubstruct {
    GBAPokemonSubstruct0 type0;
    GBAPokemonSubstruct1 type1;
    GBAPokemonSubstruct2 type2;
    GBAPokemonSubstruct3 type3;
    u16 raw[6];
};

typedef struct GBABoxPokemon {
    u32 personality;
    u32 otId;
    u8 nickname[10];
    u8 language;
    u8 isBadEgg : 1;
    u8 hasSpecies : 1;
    u8 isEgg : 1;
    u8 unused : 5;
    u8 otName[7];
    u8 markings;
    u16 checksum;
    u16 unknown;
    union {
        u32 raw[12];
        union GBAPokemonSubstruct substructs[4];
    } secure;
} GBABoxPokemon;

enum GbaPokemonAttribute {
    GBA_MON_DATA_PERSONALITY,
    GBA_MON_DATA_OT_ID,
    GBA_MON_DATA_NICKNAME,
    GBA_MON_DATA_LANGUAGE,
    GBA_MON_DATA_SANITY_IS_BAD_EGG,
    GBA_MON_DATA_SANITY_HAS_SPECIES,
    GBA_MON_DATA_SANITY_IS_EGG,
    GBA_MON_DATA_OT_NAME,
    GBA_MON_DATA_MARKINGS,
    GBA_MON_DATA_CHECKSUM,
    GBA_MON_DATA_ENCRYPT_SEPARATOR,
    GBA_MON_DATA_SPECIES,
    GBA_MON_DATA_HELD_ITEM,
    GBA_MON_DATA_MOVE1,
    GBA_MON_DATA_MOVE2,
    GBA_MON_DATA_MOVE3,
    GBA_MON_DATA_MOVE4,
    GBA_MON_DATA_PP1,
    GBA_MON_DATA_PP2,
    GBA_MON_DATA_PP3,
    GBA_MON_DATA_PP4,
    GBA_MON_DATA_PP_BONUSES,
    GBA_MON_DATA_COOL,
    GBA_MON_DATA_BEAUTY,
    GBA_MON_DATA_CUTE,
    GBA_MON_DATA_EXP,
    GBA_MON_DATA_HP_EV,
    GBA_MON_DATA_ATK_EV,
    GBA_MON_DATA_DEF_EV,
    GBA_MON_DATA_SPEED_EV,
    GBA_MON_DATA_SPATK_EV,
    GBA_MON_DATA_SPDEF_EV,
    GBA_MON_DATA_FRIENDSHIP,
    GBA_MON_DATA_SMART,
    GBA_MON_DATA_POKERUS,
    GBA_MON_DATA_MET_LOCATION,
    GBA_MON_DATA_MET_LEVEL,
    GBA_MON_DATA_MET_GAME,
    GBA_MON_DATA_POKEBALL,
    GBA_MON_DATA_HP_IV,
    GBA_MON_DATA_ATK_IV,
    GBA_MON_DATA_DEF_IV,
    GBA_MON_DATA_SPEED_IV,
    GBA_MON_DATA_SPATK_IV,
    GBA_MON_DATA_SPDEF_IV,
    GBA_MON_DATA_IS_EGG,
    GBA_MON_DATA_ABILITY_NUM,
    GBA_MON_DATA_TOUGH,
    GBA_MON_DATA_SHEEN,
    GBA_MON_DATA_OT_GENDER,
    GBA_MON_DATA_COOL_RIBBON,
    GBA_MON_DATA_BEAUTY_RIBBON,
    GBA_MON_DATA_CUTE_RIBBON,
    GBA_MON_DATA_SMART_RIBBON,
    GBA_MON_DATA_TOUGH_RIBBON,
    GBA_MON_DATA_STATUS,
    GBA_MON_DATA_LEVEL,
    GBA_MON_DATA_HP,
    GBA_MON_DATA_MAX_HP,
    GBA_MON_DATA_ATK,
    GBA_MON_DATA_DEF,
    GBA_MON_DATA_SPEED,
    GBA_MON_DATA_SPATK,
    GBA_MON_DATA_SPDEF,
    GBA_MON_DATA_MAIL,
    GBA_MON_DATA_SPECIES_OR_EGG,
    GBA_MON_DATA_IVS,
    GBA_MON_DATA_CHAMPION_RIBBON,
    GBA_MON_DATA_WINNING_RIBBON,
    GBA_MON_DATA_VICTORY_RIBBON,
    GBA_MON_DATA_ARTIST_RIBBON,
    GBA_MON_DATA_EFFORT_RIBBON,
    GBA_MON_DATA_MARINE_RIBBON,
    GBA_MON_DATA_LAND_RIBBON,
    GBA_MON_DATA_SKY_RIBBON,
    GBA_MON_DATA_COUNTRY_RIBBON,
    GBA_MON_DATA_NATIONAL_RIBBON,
    GBA_MON_DATA_EARTH_RIBBON,
    GBA_MON_DATA_WORLD_RIBBON,
    GBA_MON_DATA_UNUSED_RIBBONS,
    GBA_MON_DATA_MODERN_FATEFUL_ENCOUNTER,
    GBA_MON_DATA_KNOWN_MOVES,
    GBA_MON_DATA_RIBBON_COUNT,
    GBA_MON_DATA_RIBBONS,
    GBA_MON_DATA_ATK2,
    GBA_MON_DATA_DEF2,
    GBA_MON_DATA_SPEED2,
    GBA_MON_DATA_SPATK2,
    GBA_MON_DATA_SPDEF2,
};

// Reads one field of a GBA box mon; data receives strings (nickname / OT name), else the value is returned.
u32 AGB_GetBoxMonData(GBABoxPokemon *gbaBoxMon, int field, u8 *data);

#define GBA_TOTAL_BOXES_COUNT 14
#define GBA_IN_BOX_COUNT      30
#define GBA_BOX_NAME_LENGTH   8

typedef struct GBAPokemonStorage {
    u8 currentBox;
    GBABoxPokemon boxes[GBA_TOTAL_BOXES_COUNT][GBA_IN_BOX_COUNT];
    u8 boxNames[GBA_TOTAL_BOXES_COUNT][GBA_BOX_NAME_LENGTH + 1];
    u8 boxWallpapers[GBA_TOTAL_BOXES_COUNT];
} GBAPokemonStorage;

typedef struct GBASaveSlot {
    u32 unk_00[1024];
    u8 saveBlock2[0x1000];
    u8 saveBlock1[0x4000];
    GBAPokemonStorage pokemonStorage;
} GBASaveSlot;

// The message box state (unk_42C).
typedef struct UnkStruct_ov97_02233DAC {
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
    u32 unk_2C; // TextColor
    u32 unk_30; // TextColor
    int messageEntryID;
    u16 *unk_38;
    struct String *unk_3C;
    struct MessageFormat *unk_40;
    int unk_44;
    int unk_48;
} UnkStruct_ov97_02233DAC;

typedef struct UnkStruct_ov97_02234A2C_sub1 {
    struct Sprite *monIconSprite;
    struct Sprite *heldItemSprite;
    int unk_08;
} UnkStruct_ov97_02234A2C_sub1;

typedef struct SelectedMonData {
    struct Sprite *selectionSprite;
    int boxPosition;
    int boxId;
} SelectedMonData;

typedef struct UnkStruct_ov97_02233B8C {
    int unk_00;
    int unk_04;
    void *unk_08;
} UnkStruct_ov97_02233B8C;

typedef struct GBAMigrator {
    int gbaVersion;
    int canMigrateStatus;
    int messageEntryID;
    int unk_0C;
    struct SaveData *saveData;
    struct PlayerProfile *trainerInfo;
    struct Options *options;
    int messageBoxFrame;
    struct BgConfig *bgConfig;
    int unk_24;
    struct SpriteList *unk_28;
    G2dRenderer unk_2C;
    struct GF_2DGfxResMan *unk_1B8[6];
    struct SpriteResource *unk_1D0[6];
    SpriteResourcesHeader unk_1E8;
    UnkStruct_ov97_02234A2C_sub1 unk_20C[GBA_IN_BOX_COUNT];
    TouchscreenHitbox touchScreenRects[GBA_IN_BOX_COUNT + 4];
    struct Sprite *unk_3FC[4];
    struct Sprite *unk_40C[4];
    struct Sprite *unk_41C[4];
    SelectedMonData selectedMonData[6];
    int selectedCount;
    struct Sprite *selectedMonIcons[6];
    UnkStruct_ov97_02233DAC unk_42C;
    Window unk_478;
    Window unk_488;
    Window unk_498;
    int unk_4A8;
    int unk_4AC;
    GBASaveSlot saveSlot;
    GBAPokemonStorage *pokemonStorage;
    int currentBox;
    int fullSelectionTimer;
    struct YesNoPrompt *yesNoTouchMenu;
    UnkStruct_ov97_02233B8C unk_E8F0;
    UnkStruct_ov97_0223F434 unk_E8FC[GBA_IN_BOX_COUNT];
    void (*unk_12664)(void);
    struct String *unk_12668;
    struct String *unk_1266C;
} GBAMigrator;

// DS: sizeof(GBAMigrator) == 0x12610

#endif // POKEHEARTGOLD_OVERLAY_74_GBAMIGRATOR_H
