#include "global.h"

#include "overlay_80_frontier_opponent.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "constants/battle.h"
#include "sav_chatot.h"
#include "mail_message_types.h"
#include "bag_types_def.h"
#include "options.h"
#include "pokemon_types_def.h"
#include "player_data.h"
#include "pokedex.h"
#include "game_stats.h"
#include "save_palpad.h"
#include "frontier_pokemon.h"

struct Bag;
struct BagCursor;
struct CaptureAttempt;
struct SOUND_CHATOT;
struct FrontierPokemon;
struct GameStats;
struct JournalEntry;
struct Options;
struct PCBoxes;
struct SavePalPad;
struct Party;
struct Pokedex;
struct Poketch;
struct SaveData;
struct PlayerProfile;
struct WiFiHistory;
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
typedef struct TrainerData {
    u8 monDataType;
    u8 trainerType;
    u8 sprite;
    u8 partySize;
    u16 items[4];
    u32 aiMask;
    u32 battleType;
} TrainerData;
typedef u16 charcode_t;
typedef struct Trainer {
    TrainerData header;
    charcode_t name[7 + 1];
    MailMessage winMsg;
    MailMessage loseMsg;
} Trainer;
typedef struct WiFiHistory WiFiHistory;
typedef struct JournalEntry JournalEntry;
typedef struct PCBoxes PCBoxes;
typedef struct Poketch Poketch;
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
typedef struct CaptureAttempt CaptureAttempt;
typedef struct FieldBattleDTO {
    u32 battleType;
    Party *parties[4];
    int resultMask;
    int trainerIDs[4];
    Trainer trainer[4];
    PlayerProfile *trainerInfo[4];
    Bag *bag;
    BagCursor *bagCursor;
    Pokedex *pokedex;
    PCBoxes *pcBoxes;
    SOUND_CHATOT *chatotCries[4];
    Poketch *poketch;
    WiFiHistory *wiFiHistory;
    Options *options;
    CaptureAttempt *captureAttempt;
    BattleRecords battleRecords;
    GameStats *records;
    JournalEntry *journalEntry;
    SavePalPad *palPad;
    enum BattleBackground background;
    enum BattleTerrain terrain;
    int mapLabelTextID;
    int mapHeaderID;
    enum TimeOfDay timeOfDay;
    enum EvoMethod mapEvolutionMethod;
    BOOL visitedContestHall;
    BOOL metBebe;
    int caughtBattlerIdx;
    int fieldWeather;
    int leveledUpMonsMask;
    u32 systemVersion[4];
    u32 battleStatusMask;
    int countSafariBalls;
    u32 rulesetMask;
    void *postBattleData;
    u32 seed;
    int linkPlayerPositions[4];
    u16 networkID;
    u8 recordingType;
    u8 dummy18B;
    int totalTurnsElapsed;
    u8 *subscreenCursorOn;
    u8 recordedChatter[4];
    SaveData *saveData;
    u32 recordingStopped;
} FieldBattleDTO;
charcode_t *CopyU16StringArray(charcode_t *dst, const charcode_t *src);
u16 LCRandom(void);
u32 ov80_02229F6C(FrontierPokemon *mon, u16 narcIdx, u32 otID, u32 personality, u8 ivs, u8 itemIdx, BOOL alwaysFalse, enum HeapID heapID, enum NarcId narcID);
u32 ov80_0222A4EC(FrontierPokemon *frontierMon, u16 narcIdx, int unused, u8 ivs, u32 personality, enum HeapID heapID, enum NarcId narcID);

void ov80_0222A480(FieldBattleDTO *battleDTO, FrontierTrainer *trainer, int unused, int battlerId, enum HeapID heapID);
u32 ov80_0222A4EC(FrontierPokemon *frontierMon, u16 narcIdx, int unused, u8 ivs, u32 personality, enum HeapID heapID, enum NarcId narcID);
extern void ov80_0222A52C(FrontierPokemon *mons, u16 narcIdx[], u8 ivList[], u32 personalities[], u32 resultPersonalities[], int numMons, enum HeapID heapID, enum NarcId narcID);
u8 ov80_0222A5A4(u16 battleTowerID);

void ov80_0222A480(FieldBattleDTO *battleDTO, FrontierTrainer *trainer, int unused, int battlerId, enum HeapID heapID) {
    MailMessage *sentence;

    battleDTO->trainerIDs[battlerId] = trainer->trainerID;
    battleDTO->trainer[battlerId].header.trainerType = trainer->trainerType;

    CopyU16StringArray(&battleDTO->trainer[battlerId].name[0], &trainer->trainerName[0]);

    sentence = (MailMessage *)&trainer->winMsg[0];
    battleDTO->trainer[battlerId].winMsg = *sentence;

    sentence = (MailMessage *)&trainer->loseMsg[0];
    battleDTO->trainer[battlerId].loseMsg = *sentence;
}

u32 ov80_0222A4EC(FrontierPokemon *frontierMon, u16 narcIdx, int unused, u8 ivs, u32 personality, enum HeapID heapID, enum NarcId narcID) {
    u32 otID = LCRandom();
    otID |= LCRandom() << 16;
    return ov80_02229F6C(frontierMon, narcIdx, otID, personality, ivs, unused, 0, heapID, narcID);
}

void ov80_0222A52C(FrontierPokemon *mons, u16 narcIdx[], u8 ivList[], u32 personalities[], u32 resultPersonalities[], int numMons, enum HeapID heapID, enum NarcId narcID) {
    for (int i = 0; i < numMons; i++) {
        u8 ivs = ivList == 0L ? 0 : ivList[i];
        u32 personality = (personalities == 0L) ? 0 : personalities[i];
        personality = ov80_0222A4EC(&mons[i], narcIdx[i], i, ivs, personality, heapID, narcID);

        if (resultPersonalities != 0L) {
            resultPersonalities[i] = personality;
        }
    }
}

u8 ov80_0222A5A4(u16 battleTowerID) {
    u8 ivs;

    if (battleTowerID < 100) {
        ivs = 31 / 8 * 1;
    } else if (battleTowerID < 120) {
        ivs = 31 / 8 * 2;
    } else if (battleTowerID < 140) {
        ivs = 31 / 8 * 3;
    } else if (battleTowerID < 160) {
        ivs = 31 / 8 * 4;
    } else if (battleTowerID < 180) {
        ivs = 31 / 8 * 5;
    } else if (battleTowerID < 200) {
        ivs = 31 / 8 * 6;
    } else if (battleTowerID < 220) {
        ivs = 31 / 8 * 7;
    } else {
        ivs = 31;
    }

    return ivs;
}
