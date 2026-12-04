#include "global.h"
#include "save_layout.h"
#include "sprite_resources_header.h"
#include "bg_window.h"
#include "overlay_05_unk_struct_ov10_0221_fb28_t.h"
#include "constants/heap.h"
#include "struct_defs/resdat_narc_structs.h"
#include "pm_string.h"
#include "save.h"
#include "bag_types_def.h"
#include "options.h"
#include "seal_case.h"
#include "palette.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "sprite_system.h"
#include "player_data.h"
#include "overlay_12_field_battle_dto.h"
#include "unk_02013534.h"
#include "camera.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "particle_system.h"
#include "sav_chatot.h"
#include "mail_message_types.h"
#include "save_palpad.h"
#include "constants/battle.h"
#include "trainer_data.h"
#include "overlay_55.h"
#include "overlay_80_frontier_brain_encounter.h"
#include "list_menu_items.h"
#include "game_stats.h"
#include "battle/trainer_intro_data.h"
#include "list_menu_2d.h"

struct Background;

struct Bag;

struct BagCursor;

struct BagItem;

struct BallCapsule;

struct BallSeal;

struct BattleBagCursor;

struct BattleRecords;

struct BgConfig;

struct BoxPokemon;

struct Camera;

struct CameraAngle;

struct CameraLookAt;

struct CameraPerspective;

struct CameraPositionHistory;

struct CaptureAttempt;

struct SOUND_CHATOT;

struct ListMenuCursor;

struct MailMessage;

struct EncodingSeed;

struct FieldBagCursor;

struct FieldBattleDTO;

struct TextOBJ;

struct G3DPipelineBuffers;

struct GameStats;

struct JournalEntry;

struct JournalEntryMon;

struct JournalEntryTitle;

struct JournalEntryTrainer;

struct Mail;

struct ManagedSprite;

struct ListMenu2D;

struct ListMenu2DTemplate;

struct MessageBank;

struct MessageBankEntry;

struct MsgData;

struct NARC;

struct Options;

struct PCBoxes;

struct SavePalPad;

struct PaletteBuffer;

struct PaletteData;

struct SelectedPaletteData;

struct ParticleSystem;

struct Party;

struct PartyPokemon;

struct Pokedex;

struct Pokemon;

struct PokemonDataBlockA;

struct PokemonDataBlockB;

struct PokemonDataBlockC;

struct PokemonDataBlockD;

struct Poketch;

struct GF_2DGfxRawResObj;

struct GF_2DGfxRawResMan;





struct SPLEmitter;

struct SPLEmitterList;


struct SPLManager;

struct SPLParticle;

struct SPLParticleList;

struct SPLResource;




struct SPLTexture;

struct SaveBlockInfo;

struct SaveData;

struct SaveDataBody;

struct SaveDataState;

struct SavePageInfo;

struct SpriteManager;

struct GF_2DGfxResObjList;

struct GF_2DGfxResHeader;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct SpriteSystem;

struct String;

struct ListMenuItem;

struct MessageFormat;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct Trainer;

struct TrainerData;

struct PlayerProfile;

struct TrainerIntroData;

struct UnkStruct_ov10_0221FB28_t;

struct WiFiHistory;

struct Window;

enum BattleBackground {
    BACKGROUND_PLAIN = 0,
    BACKGROUND_WATER,
    BACKGROUND_CITY,
    BACKGROUND_FOREST,
    BACKGROUND_MOUNTAIN,
    BACKGROUND_SNOW,
    BACKGROUND_INDOORS_1,
    BACKGROUND_INDOORS_2,
    BACKGROUND_INDOORS_3,
    BACKGROUND_CAVE_1,
    BACKGROUND_CAVE_2,
    BACKGROUND_CAVE_3,
    BACKGROUND_AARON,
    BACKGROUND_BERTHA,
    BACKGROUND_FLINT,
    BACKGROUND_LUCIAN,
    BACKGROUND_CYNTHIA,
    BACKGROUND_DISTORTION_WORLD,
    BACKGROUND_BATTLE_TOWER,
    BACKGROUND_BATTLE_FACTORY,
    BACKGROUND_BATTLE_ARCADE,
    BACKGROUND_BATTLE_CASTLE,
    BACKGROUND_BATTLE_HALL,
};

typedef u16 charcode_t;

typedef struct WiFiHistory {
    u32 unused_00;
    u8 hasInteractedOutsideOfJapan;
    u8 country;
    u8 region;
    u8 geonetCommunicationMap[4080];
} WiFiHistory;

enum ItemBattleCategory {
    ITEM_BATTLE_CATEGORY_RECOVER_HP = 0,
    ITEM_BATTLE_CATEGORY_RECOVER_STATUS = 1,
    ITEM_BATTLE_CATEGORY_POKE_BALLS = 2,
    ITEM_BATTLE_CATEGORY_BATTLE_ITEMS = 3,
    ITEM_BATTLE_CATEGORY_MAX = 4,
};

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

typedef struct BagItem {
    u16 item;
    u16 quantity;
} BagItem;

typedef struct FieldBagCursor {
    u8 scroll[8];
    u8 index[8];
    u16 pocket;
    u16 dummy12;
} FieldBagCursor;

typedef struct BattleBagCursor {
    u8 scroll[ITEM_BATTLE_CATEGORY_MAX + 1];
    u8 index[ITEM_BATTLE_CATEGORY_MAX + 1];
    u16 lastUsedItemID;
    u16 lastUsedCategory;
    u16 currentCategory;
} BattleBagCursor;

typedef struct BallSeal {
    u8 type;
    u8 x;
    u8 y;
} BallSeal;

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

typedef struct EncodingSeed {
    u16 byteSum;
    u16 modifier;
} EncodingSeed;

typedef struct JournalEntryTitle {
    u32 year : 7;
    u32 month : 4;
    u32 week : 3;
    u32 day : 5;
    u32 mapID : 13;
} JournalEntryTitle;

typedef struct JournalEntryMon {
    u8 battleResult;
    u8 stringVariant : 2;
    u8 timeOfDay : 4;
    u8 gender : 2;
    u16 species;
} JournalEntryMon;

typedef struct JournalEntryTrainer {
    u16 standard : 1;
    u16 trainerID : 15;
    u16 mapID;
} JournalEntryTrainer;

typedef struct JournalEntry {
    JournalEntryTitle title;
    u32 locationEvents[4];
    JournalEntryMon mon;
    JournalEntryTrainer trainer;
    u8 onlineEvents[2][42];
} JournalEntry;

typedef struct PCBoxes {
    u32 currentBoxID;
    BoxPokemon boxMons[18][(5 * 6)];
    u16 names[18][20];
    u8 wallpapers[18];
    u8 unlockedWallpapers;
} PCBoxes;

typedef struct Poketch {
    u8 poketchEnabled : 1;
    u8 pedometerEnabled : 1;
    u8 dotArtModifiedByPlayer : 1;
    u8 screenColor : 3;

    s8 appCount;
    s8 appIndex;
    u8 appRegistry[32];

    u32 stepCount;

    u16 alarmSet : 1;
    u16 alarmHour : 5;
    u16 alarmMinute : 6;

    u8 dotArtData[120];

    u32 calendarMarkBitmap;
    u8 calendarMonth;

    struct {
        u8 x;
        u8 y;
    } markMapPositions[6];

    struct {
        u16 species;
        u16 icon;
        u32 form;
    } pokemonHistoryQueue[12];
} Poketch;

enum TimeOfDay {
    TIMEOFDAY_MORNING = 0,
    TIMEOFDAY_DAY = 1,
    TIMEOFDAY_TWILIGHT = 2,
    TIMEOFDAY_NIGHT = 3,
    TIMEOFDAY_LATE_NIGHT = 4,
};

typedef struct BattleRecords {
    int totalTurns;
    int totalFainted;
    int totalDamage;
} BattleRecords;

typedef struct CaptureAttempt {
    int resultMask;
    u16 ballsThrown;
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 hasNickname;
    u16 nickname[11];
    u16 pokeballItemID;
} CaptureAttempt;

typedef struct G3DPipelineBuffers {
    enum HeapID heapID;
    void *paletteBuffer;
    void *textureBuffer;
} G3DPipelineBuffers;

typedef struct ListMenuCursor {
    TextColor color;
    String *string;
} ListMenuCursor;

typedef struct MessageBankEntry {
    u32 offset;
    u32 length;
} MessageBankEntry;

typedef struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
} MessageBank;

typedef struct CameraPositionHistory {
    int historySize;
    int currentHistoryIndex;
    int nextHistoryIndex;
    int delay;
    BOOL delayReached;
    BOOL delayX;
    BOOL delayY;
    BOOL delayZ;
    VecFx32 *positions;
} CameraPositionHistory;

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

void ov05_0221D6C4(UnkStruct_ov10_0221FB28 *param0, int param1, int param2);

void ov05_0221D6C4(UnkStruct_ov10_0221FB28 *param0, int param1, int param2) {
    if (param0->trainerIntroData->playerSide == 1) {
        param0->unk_B64[0] = (24 - 4);
        param0->unk_B68[0] = (140 + 6) + param1;
        param0->unk_B64[1] = ((24 - 4) + 19 * 3 + 4);
        param0->unk_B68[1] = ((140 + 6) + 16) + param1;
        param0->unk_B64[2] = (136 - 4 - 4);
        param0->unk_B68[2] = 44 + param2;
        param0->unk_B64[3] = ((136 - 4 - 4) + 19 * 3 + 4);
        param0->unk_B68[3] = (44 + 16) + param2;
        param0->unk_B6C[0] = (15 - 4);
        param0->unk_B70[0] = (114 + 6) + param1;
        param0->unk_B6C[1] = 76;
        param0->unk_B70[1] = (130 + 6) + param1;
        param0->unk_B6C[2] = (123 - 4);
        param0->unk_B70[2] = 18 + param2;
        param0->unk_B6C[3] = 184;
        param0->unk_B70[3] = 34 + param2;
    } else {
        param0->unk_B64[0] = 24;
        param0->unk_B68[0] = 160 + param1;
        param0->unk_B64[1] = (24 + 19 * 3);
        param0->unk_B68[1] = 160 + param1;
        param0->unk_B64[2] = 136;
        param0->unk_B68[2] = 48 + param2;
        param0->unk_B64[3] = (136 + 19 * 3);
        param0->unk_B68[3] = 48 + param2;
        param0->unk_B6C[0] = 15;
        param0->unk_B70[0] = 134 + param1;
        param0->unk_B6C[2] = 128;
        param0->unk_B70[2] = 22 + param2;
    }
}

typedef union SpriteResourceCapacities {
    int asArray[GF_GFX_RES_TYPE_MAX];
    struct {
        int charCapacity;
        int plttCapacity;
        int cellCapacity;
        int animCapacity;
        int mcellCapacity;
        int manimCapacity;
    } asStruct;
} SpriteResourceCapacities;

void ov05_0221CD24(UnkStruct_ov10_0221FB28 *param0, SpriteResourceCapacities *param1, int param2);

ManagedSprite *ov05_0221CDC4(UnkStruct_ov10_0221FB28 *param0, const u32 *param1);

void ov05_0221D318(UnkStruct_ov10_0221FB28 *param0);

void ov05_0221D3AC(UnkStruct_ov10_0221FB28 *param0, u8 param1, s16 param2, s16 param3);

void ov05_0221D4D0(UnkStruct_ov10_0221FB28 *param0);

void ov05_0221D5DC(UnkStruct_ov10_0221FB28 *param0);

void ov05_0221D664(UnkStruct_ov10_0221FB28 *param0, u32 param1, s16 param2, s16 param3);

void ov05_0221D890(UnkStruct_ov10_0221FB28 *param0);

void ov05_0221D904(UnkStruct_ov10_0221FB28 *param0);

extern const u32 ov05_0221EDA4[14][7];

void ov05_0221D7AC(UnkStruct_ov10_0221FB28 *param0);

extern const SpriteResourceCapacities ov05_0221EAD4;

void ov05_0221D7AC(UnkStruct_ov10_0221FB28 *param0) {
    SpriteResourceCapacities v0 = ov05_0221EAD4;
    u32 v1;

    ov05_0221CD24(param0, &v0, 14 + 8 + 1);
    ov05_0221D318(param0);
    ov05_0221D890(param0);

    for (v1 = 0; v1 < 14; v1++) {
        param0->unk_198[v1] = ov05_0221CDC4(param0, &ov05_0221EDA4[v1][0]);
    }

    ov05_0221D3AC(param0, 0, -256, 0);
    ov05_0221D3AC(param0, 1, -256, 0);
    ov05_0221D3AC(param0, 2, 256, 0);
    ov05_0221D3AC(param0, 3, 256, 0);
    ov05_0221D4D0(param0);
    ov05_0221D904(param0);
    ov05_0221D5DC(param0);
    ov05_0221D664(param0, 0, -256, 0);
    ov05_0221D664(param0, 1, -256, 0);
    ov05_0221D664(param0, 2, 256, 0);
    ov05_0221D664(param0, 3, 256, 0);

    param0->unk_210 = 14;
}
