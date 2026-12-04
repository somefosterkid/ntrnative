#include "global.h"
#include "link_battle_comm_state.h"
#include "save_layout.h"
#include "constants/heap.h"
#include "palette.h"
#include "bg_window.h"
#include "constants/battle.h"
#include "sav_chatot.h"
#include "trainer_data.h"
#include "bag_types_def.h"
#include "options.h"
#include "overlay_55.h"
#include "save_palpad.h"
#include "overlay_12_field_battle_dto.h"
#include "game_stats.h"

struct OverlayManager;

struct OverlayManagerTemplate;

struct Bag;

struct BagCursor;

struct BagItem;

struct BallCapsule;

struct BallSeal;

struct BattleBagCursor;

struct BattleRecords;

struct BgConfig;

struct BoxPokemon;

struct CaptureAttempt;

struct SOUND_CHATOT;

struct MailMessage;

struct EncodingSeed;

struct FieldBagCursor;

struct FieldBattleDTO;

struct GameStats;

struct JournalEntry;

struct JournalEntryMon;

struct JournalEntryTitle;

struct JournalEntryTrainer;

struct LinkBattleCommState;

struct Mail;

struct Options;

struct PCBoxes;

struct SavePalPad;

struct PaletteData;

struct SelectedPaletteData;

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

struct Trainer;

struct TrainerData;

struct PlayerProfile;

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


void Heap_Free(void *ptr);

typedef struct BallSeal {
    u8 type;
    u8 x;
    u8 y;
} BallSeal;

u8 PaletteData_BeginPaletteFade(PaletteData *paletteData, u16 buffersToFade, u16 palettesToFade, s8 wait, u8 cur, u8 end, u16 target);

u16 PaletteData_GetSelectedBuffersBitmask(PaletteData *paletteData);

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

typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);

void *OverlayManager_GetData(OverlayManager *appMan);

void sub_0200F450(void *taskData);

void sub_020399FC(int unused_0, BgConfig *bgConfig);

BOOL sub_02039AD8(int error);

int sub_02037454(void);

u16 sub_0203769C(void);

void sub_02037930(BOOL param0);

void SetMasterBrightnessNeutral(enum GFScreen screen);

void sub_02037AC0(u8 syncNo);

BOOL sub_02037B38(u8 syncState);

BOOL sub_02075074(LinkBattleCommState *linkBattleCommState, u32 param1);

BOOL sub_020750E0(LinkBattleCommState *linkBattleCommState);

BOOL sub_02075108(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207514C(LinkBattleCommState *linkBattleCommState);

BOOL sub_02075178(LinkBattleCommState *linkBattleCommState);

BOOL sub_020751B8(LinkBattleCommState *linkBattleCommState);

BOOL sub_020751DC(LinkBattleCommState *linkBattleCommState);

BOOL sub_02075220(LinkBattleCommState *linkBattleCommState);

BOOL sub_02075248(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207527C(LinkBattleCommState *linkBattleCommState);

BOOL sub_020752D8(LinkBattleCommState *linkBattleCommState);

BOOL sub_0207531C(LinkBattleCommState *linkBattleCommState, int param1);

BOOL sub_02075350(LinkBattleCommState *linkBattleCommState, int param1, int param2);

BOOL sub_020753A8(LinkBattleCommState *linkBattleCommState, int param1);

BOOL sub_020753D4(LinkBattleCommState *linkBattleCommState, int param1, int param2);

BOOL ov12_02239C28(OverlayManager *appMan);

BOOL ov12_02239C28(OverlayManager *appMan) {
    LinkBattleCommState *linkBattleCommState = OverlayManager_GetData(appMan);

    sub_020399FC(HEAP_ID_BATTLE, linkBattleCommState->bgConfig);

    BOOL result = 0;

    switch (linkBattleCommState->handshakeStep) {
    case 0:
        SetMasterBrightnessNeutral(SCREEN_MAIN);
        sub_02037930(1);
        linkBattleCommState->handshakeStep++;
        break;
    case 1:
        if (PaletteData_GetSelectedBuffersBitmask(linkBattleCommState->paletteData) == 0) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 2:
        sub_02037AC0(50);
        linkBattleCommState->handshakeStep++;
        break;
    case 3:
        if (sub_02037B38(50)) {
            sub_02037AC0(51);
            linkBattleCommState->syncTimer = 0;
            linkBattleCommState->handshakeStep++;
        } else {
            linkBattleCommState->syncTimer++;

            if (linkBattleCommState->syncTimer > (60 * 30)) {
                sub_02039AD8(1);
            }
        }
        break;
    case 4:
        if (sub_02075074(linkBattleCommState, 0x140) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 6:
        if (sub_020750E0(linkBattleCommState) == 1) {
            sub_02037AC0(52);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 7:
        if (sub_02075108(linkBattleCommState) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 9:
        if (sub_0207514C(linkBattleCommState) == 1) {
            sub_02037AC0(53);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 10:
        if (sub_02075178(linkBattleCommState) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 12:
        if (sub_020751B8(linkBattleCommState) == 1) {
            sub_02037AC0(54);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 13:
        if (sub_020751DC(linkBattleCommState) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 15:
        if (sub_02075220(linkBattleCommState) == 1) {
            sub_02037AC0(55);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 16:
        if (sub_02075248(linkBattleCommState) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 18:
        if (sub_0207527C(linkBattleCommState) == 1) {
            sub_02037AC0(56);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 19:
        if (sub_020752D8(linkBattleCommState) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 21:
        if ((linkBattleCommState->dto->battleType & (1 << 7)) == 0) {
            linkBattleCommState->handshakeStep = 33;
        } else {
            if (sub_0203769C()) {
                sub_02037AC0(57);
                linkBattleCommState->handshakeStep++;
            } else if (sub_0207531C(linkBattleCommState, 1) == 1) {
                sub_02037AC0(57);
                linkBattleCommState->handshakeStep++;
            }
        }
        break;
    case 22:
        linkBattleCommState->recvCount = 1;

        if (sub_0203769C()) {
            if (sub_02037B38(57) == 1) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_02075350(linkBattleCommState, 1, 57) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 24:
        if (sub_0203769C()) {
            sub_02037AC0(58);
            linkBattleCommState->handshakeStep++;
        } else if (sub_0207531C(linkBattleCommState, 3) == 1) {
            sub_02037AC0(58);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 25:
        linkBattleCommState->recvCount = 1;

        if (sub_0203769C()) {
            if (sub_02037B38(58) == 1) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_02075350(linkBattleCommState, 3, 58) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 27:
        if (sub_0203769C()) {
            sub_02037AC0(59);
            linkBattleCommState->handshakeStep++;
        } else if (sub_020753A8(linkBattleCommState, 1) == 1) {
            sub_02037AC0(59);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 28:
        linkBattleCommState->recvCount = 1;

        if (sub_0203769C()) {
            if (sub_02037B38(59) == 1) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_020753D4(linkBattleCommState, 1, 59) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 30:
        if (sub_0203769C()) {
            sub_02037AC0(60);
            linkBattleCommState->handshakeStep++;
        } else if (sub_020753A8(linkBattleCommState, 3) == 1) {
            sub_02037AC0(60);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 31:
        linkBattleCommState->recvCount = 1;

        if (sub_0203769C()) {
            if (sub_02037B38(60) == 1) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_020753D4(linkBattleCommState, 3, 60) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
    case 20:
    case 23:
    case 26:
    case 29:
    case 32:
        if (linkBattleCommState->recvCount == sub_02037454()) {
            if (linkBattleCommState->handshakeStep == 20) {
                int i;

                for (i = 0; i < 4; i++) {
                    Heap_Free(linkBattleCommState->palPad[i]);
                }
            }

            linkBattleCommState->recvCount = 0;
            linkBattleCommState->syncTimer = 0;
            linkBattleCommState->handshakeStep++;

            if (linkBattleCommState->handshakeStep == 33) {
                PaletteData_BeginPaletteFade(linkBattleCommState->paletteData, (1 << PLTTBUF_MAIN_BG) | (1 << PLTTBUF_MAIN_OBJ), 0xFFFF, 0, 0, 16, 0);
            }
        } else {
            linkBattleCommState->syncTimer++;

            if (linkBattleCommState->syncTimer > (60 * 30)) {
                sub_02039AD8(1);
            }
        }
        break;
    case 33:
        if (PaletteData_GetSelectedBuffersBitmask(linkBattleCommState->paletteData) == 0) {
            result = 1;
            sub_0200F450(linkBattleCommState->waitDial);
            sub_02037930(0);
        }
        break;
    }

    return result;
}
