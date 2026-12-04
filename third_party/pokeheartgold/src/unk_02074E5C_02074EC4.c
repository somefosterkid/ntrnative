#include "global.h"

#include "comm_cmd_manager.h"
#include "link_battle_comm_state.h"
#include "save_layout.h"

#include "unk_02033AE0.h"
#include "constants/heap.h"
#include "bag_cursor.h"
#include "bag_types_def.h"
#include "bg_window.h"
#include "options.h"
#include "palette.h"
#include "sav_chatot.h"
#include "save.h"
#include "seal_case.h"
#include "sys_task.h"
#include "overlay_12_field_battle_dto.h"
#include "mail_message_types.h"
#include "player_data.h"
#include "save_palpad.h"
#include "trainer_data.h"
#include "constants/battle.h"
#include "overlay_55.h"
#include "game_stats.h"

extern const CommCmdTable _020FFE30[];

void sub_02074EC4(void *arg0);

int sub_02074ED8(void);
u32 PlayerProfile_sizeof(void);
u32 sub_02074EDC(void);
u32 PartyCore_sizeof(void);
u32 sub_02074EE4(void);
s32 sub_02074EEC(void);
typedef u16 charcode_t;
int sub_02074EF4(void);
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
u8 *sub_02074EF8(int param0, void *commState, int param2);
u8 *sub_02074F18(int param0, void *commState, int param2);
u8 *sub_02074F38(int param0, void *commState, int param2);
u8 *sub_02074F54(int param0, void *commState, int param2);

void sub_02074EC4(void *arg0) {
    sub_0203410C(_020FFE30, 0xC, arg0);
}

int sub_02074ED8(void) {
    return sizeof(u32);
}

u32 sub_02074EDC(void) {
    return PlayerProfile_sizeof();
}

u32 sub_02074EE4(void) {
    return PartyCore_sizeof();
}

s32 sub_02074EEC(void) {
    return 0x3E8;
}

int sub_02074EF4(void) {
    return sizeof(Trainer);
}

u8 *sub_02074EF8(int param0, void *commState, int param2) {
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & (1 << 7)) {
        return (u8 *)linkBattleCommState->dto->trainerInfo[param0 * 2];
    } else {
        return (u8 *)linkBattleCommState->dto->trainerInfo[param0];
    }
}

u8 *sub_02074F18(int param0, void *commState, int param2) {
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & (1 << 7)) {
        return (u8 *)&linkBattleCommState->dto->trainer[param0 * 2];
    } else {
        return (u8 *)&linkBattleCommState->dto->trainer[param0];
    }
}

u8 *sub_02074F38(int param0, void *commState, int param2) {
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & (1 << 7)) {
        return (u8 *)linkBattleCommState->dto->parties[param0 * 2];
    } else {
        return (u8 *)linkBattleCommState->dto->parties[param0];
    }
}

u8 *sub_02074F54(int param0, void *commState, int param2) {
    LinkBattleCommState *linkBattleCommState = commState;

    if (linkBattleCommState->dto->battleType & (1 << 7)) {
        return (u8 *)linkBattleCommState->dto->chatotCries[param0 * 2];
    } else {
        return (u8 *)linkBattleCommState->dto->chatotCries[param0];
    }
}
