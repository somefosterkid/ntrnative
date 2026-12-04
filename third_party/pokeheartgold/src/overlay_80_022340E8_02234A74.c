#include "global.h"
#include "save_layout.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "library/spl_emitter.h"
#include "library/spl_manager.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_texture.h"

#include "bag_cursor.h"
#include "bg_window.h"
#include "camera.h"
#include "gf_3d_loader.h"
#include "gf_3d_vramman.h"
#include "options.h"
#include "overlay_42.h"
#include "palette.h"
#include "sav_chatot.h"
#include "save.h"
#include "seal_case.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_02014DA0.h"
#include "overlay_80_battle_arcade.h"
#include "particle_system.h"
#include "frontier_graphics.h"
#include "bag_types_def.h"
#include "overlay_12_field_battle_dto.h"
#include "mail_message_types.h"
#include "player_data.h"
#include "save_palpad.h"
#include "overlay_87_scratch_off_card_app.h"
#include "save_frontier.h"
#include "overlay_55.h"
#include "constants/battle.h"
#include "game_stats.h"

struct BattleArcadeSave;
struct BattleFrontier;
struct FieldBattleDTO;
struct FrontierParticleSystem;
struct Party;
struct UnkStruct_ov63_0222BCE8_t;
struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222D1C0_t;
struct UnkStruct_ov42_022299C0;
struct UnkStruct_ov63_0222D848_t;
typedef u16 charcode_t;
Pokemon *Party_GetMonByIndex(const Party *party, int slot);
typedef struct BattleFrontier BattleFrontier;
typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct FrontierParticleSystem FrontierParticleSystem;
struct FrontierParticleSystem {
    ParticleSystem *particleSys[8];
    u16 heapID;
};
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
typedef struct BagItem {
    u16 item;
    u16 quantity;
} BagItem;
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
u8 BattleArcade_GetMonCount(u8 challengeType, BOOL includePartnerMons);
u8 BattleArcade_GetOpponentMonCount(u8 challengeType, BOOL includeBothOpponents);
ManagedSprite *ov80_0222F29C(FrontierGraphics *graphics, Pokemon *mon, int resourceID, int x, int y);
extern const CoordinatesS16 ov80_0223BEB8[4];
extern const CoordinatesS16 ov80_0223BEC8[4];
void ov80_0222F324(FrontierGraphics *graphics, ManagedSprite *sprite, int resourceID);
ManagedSprite *ov80_0222F3FC(FrontierGraphics *graphics, int x, int y);
void ov80_0222F440(FrontierGraphics *graphics, ManagedSprite *sprite);

void ov80_02234A74(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent);
void ov80_02234B24(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent);
void ov80_02234B7C(BattleArcade *arcade, FrontierGraphics *graphics, u16 draw, u16 index);
void ov80_02234BB4(BattleArcade *arcade, FrontierGraphics *graphics, u16 draw, u16 index);
void ov80_02234BEC(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent);
void ov80_02234CB0(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent);
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov80_02234D04(BattleArcade *arcade, FrontierGraphics *graphics, u32 isOpponent, u32 slot, u32 drawItem);
#else
void ov80_02234D04(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent, u16 slot, u16 drawItem);
#endif

void ov80_02234A74(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent) {
    u8 playerPartySize = BattleArcade_GetMonCount(arcade->challengeType, 1);
    u8 opponentPartySize = BattleArcade_GetOpponentMonCount(arcade->challengeType, 1);

    if (!isOpponent) {
        for (int i = 0; i < playerPartySize; i++) {
            Pokemon *mon = Party_GetMonByIndex(arcade->playersParty, i);
            arcade->playerMonSprites[i] = ov80_0222F29C(graphics, mon, i, ov80_0223BEB8[i].x, ov80_0223BEB8[i].y);
            Sprite_SetAnimActiveFlag(arcade->playerMonSprites[i]->sprite, 0);
        }
    } else {
        for (int i = 0; i < opponentPartySize; i++) {
            Pokemon *mon = Party_GetMonByIndex(arcade->opponentsParty, i);
            arcade->opponentMonSprites[i] = ov80_0222F29C(graphics, mon, i + playerPartySize, ov80_0223BEC8[i].x, ov80_0223BEC8[i].y);
            Sprite_SetAnimActiveFlag(arcade->opponentMonSprites[i]->sprite, 0);
        }
    }
}

void ov80_02234B24(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent) {
    u8 playerPartySize = BattleArcade_GetMonCount(arcade->challengeType, 1);
    u8 opponentPartySize = BattleArcade_GetOpponentMonCount(arcade->challengeType, 1);

    if (!isOpponent) {
        for (int i = 0; i < playerPartySize; i++) {
            ov80_0222F324(graphics, arcade->playerMonSprites[i], i);
        }
    } else {
        for (int i = 0; i < opponentPartySize; i++) {
            ov80_0222F324(graphics, arcade->opponentMonSprites[i], i + playerPartySize);
        }
    }
}

void ov80_02234B7C(BattleArcade *arcade, FrontierGraphics *graphics, u16 draw, u16 index) {
    u8 partySize = BattleArcade_GetMonCount(arcade->challengeType, 1);

    if (index >= partySize) {
        return;
    }

    if (draw == 1) {
        Sprite_SetDrawFlag(arcade->playerMonSprites[index]->sprite, 1);
    } else {
        Sprite_SetDrawFlag(arcade->playerMonSprites[index]->sprite, 0);
    }
}

void ov80_02234BB4(BattleArcade *arcade, FrontierGraphics *graphics, u16 draw, u16 index) {
    u8 partySize = BattleArcade_GetOpponentMonCount(arcade->challengeType, 1);

    if (index >= partySize) {
        return;
    }

    if (draw == 1) {
        Sprite_SetDrawFlag(arcade->opponentMonSprites[index]->sprite, 1);
    } else {
        Sprite_SetDrawFlag(arcade->opponentMonSprites[index]->sprite, 0);
    }
}

void ov80_02234BEC(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent) {
    u8 playerPartySize = BattleArcade_GetMonCount(arcade->challengeType, 1);
    u8 opponentPartySize = BattleArcade_GetOpponentMonCount(arcade->challengeType, 1);

    if (!isOpponent) {
        for (int i = 0; i < playerPartySize; i++) {
            arcade->playerItemSprites[i] = ov80_0222F3FC(graphics, ov80_0223BEB8[i].x + 8, ov80_0223BEB8[i].y + 4);

            Pokemon *mon = Party_GetMonByIndex(arcade->playersParty, i);

            if (GetMonData(mon, MON_DATA_HELD_ITEM, 0L) == ITEM_NONE) {
                Sprite_SetDrawFlag(arcade->playerItemSprites[i]->sprite, 0);
            }
        }
    } else {
        for (int i = 0; i < opponentPartySize; i++) {
            arcade->opponentItemSprites[i] = ov80_0222F3FC(graphics, ov80_0223BEC8[i].x + 8, ov80_0223BEC8[i].y + 4);

            Pokemon *mon = Party_GetMonByIndex(arcade->opponentsParty, i);

            if (GetMonData(mon, MON_DATA_HELD_ITEM, 0L) == ITEM_NONE) {
                Sprite_SetDrawFlag(arcade->opponentItemSprites[i]->sprite, 0);
            }
        }
    }
}

void ov80_02234CB0(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent) {
    u8 playerPartySize = BattleArcade_GetMonCount(arcade->challengeType, 1);
    u8 opponentPartySize = BattleArcade_GetOpponentMonCount(arcade->challengeType, 1);

    if (!isOpponent) {
        for (int i = 0; i < playerPartySize; i++) {
            ov80_0222F440(graphics, arcade->playerItemSprites[i]);
        }
    } else {
        for (int i = 0; i < opponentPartySize; i++) {
            ov80_0222F440(graphics, arcade->opponentItemSprites[i]);
        }
    }
}

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov80_02234D04(BattleArcade *arcade, FrontierGraphics *graphics, u32 isOpponent, u32 slot, u32 drawItem) {
#else
void ov80_02234D04(BattleArcade *arcade, FrontierGraphics *graphics, u16 isOpponent, u16 slot, u16 drawItem) {
#endif
    u8 playerPartySize = BattleArcade_GetMonCount(arcade->challengeType, 1);
    u8 opponentPartySize = BattleArcade_GetOpponentMonCount(arcade->challengeType, 1);

    if (!isOpponent) {
        if (slot >= playerPartySize) {
            return;
        }

        Pokemon *mon = Party_GetMonByIndex(arcade->playersParty, slot);
        u32 item = GetMonData(mon, MON_DATA_HELD_ITEM, 0L);

        if (drawItem == 1) {
            if (item == ITEM_NONE) {
                Sprite_SetDrawFlag(arcade->playerItemSprites[slot]->sprite, 0);
            } else {
                Sprite_SetDrawFlag(arcade->playerItemSprites[slot]->sprite, 1);
            }
        } else {
            Sprite_SetDrawFlag(arcade->playerItemSprites[slot]->sprite, 0);
        }
    } else {
        if (slot >= opponentPartySize) {
            return;
        }

        Pokemon *mon = Party_GetMonByIndex(arcade->opponentsParty, slot);
        u32 item = GetMonData(mon, MON_DATA_HELD_ITEM, 0L);

        if (drawItem == 1) {
            if (item == ITEM_NONE) {
                Sprite_SetDrawFlag(arcade->opponentItemSprites[slot]->sprite, 0);
            } else {
                Sprite_SetDrawFlag(arcade->opponentItemSprites[slot]->sprite, 1);
            }
        } else {
            Sprite_SetDrawFlag(arcade->opponentItemSprites[slot]->sprite, 0);
        }
    }
}
