#include "global.h"
#include "save_layout.h"
#include "overlay_80_battle_factory.h"
#include "seal_case.h"
#include "bag_types_def.h"
#include "options.h"
#include "overlay_12_field_battle_dto.h"
#include "mail_message_types.h"
#include "sav_chatot.h"
#include "player_data.h"
#include "save_palpad.h"
#include "battle_castle_save.h"
#include "save_frontier.h"
#include "overlay_55.h"
#include "constants/battle.h"
#include "game_stats.h"

struct Bag;

struct BagCursor;

struct BagItem;

struct BallCapsule;

struct BallSeal;

struct BattleArcadeSave;

struct BattleArcadeStreakFlags;

struct BattleBagCursor;

struct BattleCastlePersistentSave;

struct BattleCastleSave;

struct BattleFactory;

struct BattleFactorySave;

struct BattleFactoryStreakFlags;

struct FrontierSave;

struct BattleFrontierStats;

struct BattleHallSave;

struct BattleHallStreakFlags;

struct BattleRecords;

struct BattleTowerPartnerData;

struct BattleTowerSave;

struct BoxPokemon;

struct CaptureAttempt;

struct SOUND_CHATOT;

struct MailMessage;

struct EncodingSeed;

struct FieldBagCursor;

struct FieldBattleDTO;

struct FrontierEasyChatMessages;

struct FrontierOpponent;

struct FrontierPokemon;

struct FrontierTrainer;

struct GameStats;

struct JournalEntry;

struct JournalEntryMon;

struct JournalEntryTitle;

struct JournalEntryTrainer;

struct Mail;

struct Options;

struct PCBoxes;

struct SavePalPad;

struct Party;

struct PartyPokemon;

struct Pokedex;

struct Pokemon;

struct PokemonDataBlockA;

struct PokemonDataBlockB;

struct PokemonDataBlockC;

struct PokemonDataBlockD;

struct Poketch;

struct SaveBlockInfo;

struct SaveData;

struct SaveDataBody;

struct SaveDataState;

struct SavePageInfo;

struct SysTask;

struct SysTaskQueue;

struct Trainer;

struct TrainerData;

struct PlayerProfile;

struct WiFiHistory;

struct WifiBattleTowerDownloadData;

struct WifiBattleTowerMatchCandidate;

struct WifiBattleTowerRecord;

struct WifiTrainerRecord;



typedef struct BallSeal {
    u8 type;
    u8 x;
    u8 y;
} BallSeal;

typedef u16 charcode_t;

enum SaveBlockID {
    SAVE_BLOCK_ID_NORMAL = 0,
    SAVE_BLOCK_ID_BOXES,

    SAVE_BLOCK_ID_MAX
};

enum SaveTableEntryID {
    SAVE_TABLE_ENTRY_SYSTEM = 0,
    SAVE_TABLE_ENTRY_PLAYER,
    SAVE_TABLE_ENTRY_PARTY,
    SAVE_TABLE_ENTRY_BAG,
    SAVE_TABLE_ENTRY_VARS_FLAGS,
    SAVE_TABLE_ENTRY_POKETCH,
    SAVE_TABLE_ENTRY_FIELD_PLAYER_STATE,
    SAVE_TABLE_ENTRY_POKEDEX,
    SAVE_TABLE_ENTRY_DAYCARE,
    SAVE_TABLE_ENTRY_PAL_PAD,
    SAVE_TABLE_ENTRY_MISC,
    SAVE_TABLE_ENTRY_FIELD_OVERWORLD_STATE,
    SAVE_TABLE_ENTRY_UNDERGROUND,
    SAVE_TABLE_ENTRY_REGULATION_BATTLES,
    SAVE_TABLE_ENTRY_IMAGE_CLIPS,
    SAVE_TABLE_ENTRY_MAILBOX,
    SAVE_TABLE_ENTRY_POFFINS,
    SAVE_TABLE_ENTRY_RECORD_MIXED_RNG,
    SAVE_TABLE_ENTRY_JOURNAL,
    SAVE_TABLE_ENTRY_TRAINER_CASE,
    SAVE_TABLE_ENTRY_GAME_RECORDS,
    SAVE_TABLE_ENTRY_SEAL_CASE,
    SAVE_TABLE_ENTRY_CHATOT,
    SAVE_TABLE_ENTRY_FRONTIER,
    SAVE_TABLE_ENTRY_RIBBONS,
    SAVE_TABLE_ENTRY_ENCOUNTERS,
    SAVE_TABLE_ENTRY_GLOBAL_TRADE,
    SAVE_TABLE_ENTRY_TV_BROADCAST,
    SAVE_TABLE_ENTRY_RANKINGS,
    SAVE_TABLE_ENTRY_WIFI_LIST,
    SAVE_TABLE_ENTRY_WIFI_HISTORY,
    SAVE_TABLE_ENTRY_MYSTERY_GIFT,
    SAVE_TABLE_ENTRY_PAL_PARK_TRANSFER,
    SAVE_TABLE_ENTRY_LINK_CONTEST_RECORDS,
    SAVE_TABLE_ENTRY_UNLOCKED_EASY_CHAT_WORDS,
    SAVE_TABLE_ENTRY_EMAIL,
    SAVE_TABLE_ENTRY_WIFI_PLAZA_QUESTIONS,
    SAVE_TABLE_ENTRY_PC_BOXES,

    SAVE_TABLE_ENTRY_MAX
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

int Party_GetCount(const Party *party);

Pokemon *Party_GetMonByIndex(const Party *party, int slot);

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


enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};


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



void sub_02030964(BattleFactorySave *save, BOOL didSave);

void sub_02030978(BattleFactorySave *save, u8 field, u8 index, const void *value);

void sub_02030AA4(BattleFactoryStreakFlags *flags, u8 field, u8 challengeType, u8 *value);

BattleFactoryStreakFlags *sub_02030AE8(SaveData *saveData);














u8 ov80_02236DD4(u8 challengeType);

u8 ov80_02236DF8(u8 challengeType, BOOL param1);

enum BattleFrontierStatsIndex sub_0205BFF0(u8 isOpenLevel, u8 challengeType);

#if defined(SDK_PORT) || defined(NONMATCHING)
s32 sub_0205C01C(s32 isOpenLevel, u32 challengeType);
#else
enum BattleFrontierStatsIndex sub_0205C01C(s32 isOpenLevel, u32 challengeType);
#endif

enum BattleFrontierStatsIndex sub_0205C048(u8 isOpenLevel, u8 challengeType);

#if defined(SDK_PORT) || defined(NONMATCHING)
s32 sub_0205C074(s32 isOpenLevel, u32 challengeType);
#else
enum BattleFrontierStatsIndex sub_0205C074(s32 isOpenLevel, u32 challengeType);
#endif

int sub_0205C268(u32 statIndex);

FrontierSave *Save_Frontier_GetStatic(SaveData *saveData);

u16 FrontierSave_GetStat(FrontierSave *frontier, enum BattleFrontierStatsIndex statIndex, int hostFriendID);

u16 sub_02031108(FrontierSave *frontier, enum BattleFrontierStatsIndex statIndex, int hostFriendID, u16 newValue);

u16 sub_0203126C(FrontierSave *frontier, enum BattleFrontierStatsIndex statIndex, int hostFriendID, u16 newValue);

void ov80_0223049C(BattleFactory *factory, u8 saveType);

void ov80_0223049C(BattleFactory *factory, u8 saveType) {
    u8 u8Ptr[4];
    u16 u16Ptr[4];
    u32 u32Ptr[4];
    BattleFactorySave *factorySave = factory->factorySave;
    BattleFactoryStreakFlags *streakFlags = sub_02030AE8(factory->saveData);

    FrontierSave *frontier = Save_Frontier_GetStatic(factory->saveData);
    (void)(ov80_02236DD4(factory->challengeType));
    (void)(ov80_02236DF8(factory->challengeType, 1));

    u8Ptr[0] = factory->isOpenLevel;
    sub_02030978(factory->factorySave, 0, 0, u8Ptr);

    u8Ptr[0] = factory->challengeType;
    sub_02030978(factory->factorySave, 1, 0, u8Ptr);
    sub_02030964(factory->factorySave, 1);

    u8Ptr[0] = factory->currentBattle;
    sub_02030978(factory->factorySave, 2, 0, u8Ptr);
    sub_02031108(frontier, sub_0205C048(factory->isOpenLevel, factory->challengeType), sub_0205C268(sub_0205C048(factory->isOpenLevel, factory->challengeType)), factory->tradeCount);
    sub_02031108(frontier, sub_0205BFF0(factory->isOpenLevel, factory->challengeType), sub_0205C268(sub_0205BFF0(factory->isOpenLevel, factory->challengeType)), factory->currentStreak);

    if (saveType != 2) {
        u16 recordStreak = FrontierSave_GetStat(frontier, sub_0205C01C(factory->isOpenLevel, factory->challengeType), sub_0205C268(sub_0205C01C(factory->isOpenLevel, factory->challengeType)));
        u32 newRecord = sub_0203126C(frontier, sub_0205C01C(factory->isOpenLevel, factory->challengeType), sub_0205C268(sub_0205C01C(factory->isOpenLevel, factory->challengeType)), factory->currentStreak);
        u16 latestStreak = FrontierSave_GetStat(frontier, sub_0205C01C(factory->isOpenLevel, factory->challengeType), sub_0205C268(sub_0205C01C(factory->isOpenLevel, factory->challengeType)));

        if (factory->currentStreak == recordStreak) {
            sub_0203126C(frontier, sub_0205C074(factory->isOpenLevel, factory->challengeType), sub_0205C268(sub_0205C074(factory->isOpenLevel, factory->challengeType)), factory->tradeCount);
        } else if (recordStreak < latestStreak) {
            sub_02031108(frontier, sub_0205C074(factory->isOpenLevel, factory->challengeType), sub_0205C268(sub_0205C074(factory->isOpenLevel, factory->challengeType)), factory->tradeCount);
        }

        u8Ptr[0] = factory->saveStreak;
        sub_02030AA4(streakFlags, 10, (factory->isOpenLevel * 4) + factory->challengeType, u8Ptr);

        if (factory->challengeType == 3) {
            u32 statIndex = !factory->isOpenLevel ? STAT_FACTORY_50_WFC_STREAK_ACTIVE : STAT_FACTORY_OPEN_WFC_STREAK_ACTIVE;
            sub_02031108((struct FrontierSave *)((frontier)), (enum BattleFrontierStatsIndex)(statIndex), sub_0205C268(statIndex), factory->saveStreak);
        }
    }

    for (u16 i = 0; i < 7 * 2; i++) {
        u16Ptr[0] = factory->trainerIDs[i];
        sub_02030978(factory->factorySave, 3, i, u16Ptr);
    }

    u32 partySize = Party_GetCount(factory->playersParty);

    for (u16 i = 0; i < partySize; i++) {
        Pokemon *mon = Party_GetMonByIndex(factory->playersParty, i);

        u16Ptr[0] = factory->playerMonSetIDs[i];
        sub_02030978(factory->factorySave, 4, i, u16Ptr);

        u8Ptr[0] = GetMonData(mon, MON_DATA_ATK_IV, 0L);
        sub_02030978(factory->factorySave, 5, i, u8Ptr);

        u32Ptr[0] = GetMonData(mon, MON_DATA_PERSONALITY, 0L);
        sub_02030978(factory->factorySave, 6, i, u32Ptr);
    }

    partySize = Party_GetCount(factory->opponentsParty);

    for (u16 i = 0; i < partySize; i++) {
        Pokemon *mon = Party_GetMonByIndex(factory->opponentsParty, i);

        u16Ptr[0] = factory->opponentMonSetIDs[i];
        sub_02030978(factory->factorySave, 7, i, u16Ptr);

        u8Ptr[0] = GetMonData(mon, MON_DATA_ATK_IV, 0L);
        sub_02030978(factory->factorySave, 8, i, u8Ptr);

        u32Ptr[0] = GetMonData(mon, MON_DATA_PERSONALITY, 0L);
        sub_02030978(factory->factorySave, 9, i, u32Ptr);
    }
}
