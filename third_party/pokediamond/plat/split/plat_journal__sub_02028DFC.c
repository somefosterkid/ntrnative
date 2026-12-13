#include "journal.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"
#include "generated/badges.h"
#include "generated/journal_location_events.h"
#include "generated/journal_online_events.h"
#include "generated/trainers.h"

#include "heap.h"
#include "map_header.h"
#include "play_time.h"
#include "rtc.h"
#include "savedata.h"
#include "trainer_info.h"

#include "res/text/bank/location_names.h"

#define LOCATION_EVENT(locationID, trainerID, eventType) ((locationID << 16) | ((trainerID & 0x3ff) << 6) | (eventType & 0x3f))

#define LOCATION_EVENT_TYPE(locationEvent)        (locationEvent & 0x3f)
#define LOCATION_EVENT_TRAINER_ID(locationEvent)  ((locationEvent >> 6) & 0x3ff)
#define LOCATION_EVENT_LOCATION_ID(locationEvent) ((locationEvent >> 16) & 0xffff)
#define LOCATION_EVENT_ITEM(locationEvent)        ((locationEvent >> 16) & 0xffff)

#define CHAR_NONE 0xffff

#define GYM_NONE 0xff

#define TRAINER_TYPE_ELITE_FOUR 8
#define TRAINER_TYPE_CHAMPION   9
#define TRAINER_TYPE_STANDARD   10

typedef struct {
    u32 mapLabelTextID;
    u32 useExited;
} MapInfo;

typedef struct {
    u32 trainerID;
    u16 mapID;
    u16 badge;
} GymInfo;

void JournalEntry_SaveTitle(JournalEntry *journalEntry, JournalEntryTitle *journalEntryTitle);
void JournalEntry_SaveLocationEvent(JournalEntry *journalEntry, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveMon(JournalEntry *journalEntry, JournalEntryMon *journalEntryMon);
void JournalEntry_SaveTrainer(JournalEntry *journalEntry, JournalEntryTrainer *journalEntryTrainer);
void JournalEntry_SaveOnlineEvent(JournalEntry *journalEntry, JournalEntryOnlineEvent *journalEntryOnlineEvent);
u32 *JournalEntry_GetEmptyLocationEvent(u32 *locationEvents);
u8 *JournalEntry_GetEmptyOnlineEvent(JournalEntry *journalEntry);
void JournalEntry_SaveLocationEventMisc(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveLocationEventChampion(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveLocationEventEliteFour(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveLocationEventGym(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveLocationEventTravel(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveLocationEventItem(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveLocationEventMove(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_SaveOnlineEventBattle(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_SaveOnlineEventInteraction(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_SaveOnlineEventTrade(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_SaveOnlineEventMisc(JournalEntry *journalEntry, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_SaveOnlineEventMinigame(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_StringCopy(const u16 *src, u16 *dst, u32 strLength);
void JournalEntry_GetTitle(JournalEntry *journalEntry, JournalEntryTitle *journalEntryTitle);
void JournalEntry_GetLocationEvent(JournalEntry *journalEntry, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_GetMon(JournalEntry *journalEntry, JournalEntryMon *journalEntryMon);
void JournalEntry_GetTrainer(JournalEntry *journalEntry, JournalEntryTrainer *journalEntryTrainer);
void JournalEntry_GetOnlineEvent(JournalEntry *journalEntry, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_GetLocationEventMisc(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_GetLocationEventTrainer(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_GetLocationEventTravel(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_GetLocationEventItem(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_GetLocationEventMove(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);
void JournalEntry_GetOnlineEventBattle(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_GetOnlineEventInteraction(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_GetOnlineEventTrade(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_GetOnlineEventMisc(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
void JournalEntry_GetOnlineEventMinigame(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);
u8 JournalEntry_GetGymTooTough(TrainerInfo *trainerInfo, u32 mapID);
u8 JournalEntry_TrainerType(u32 trainerID);

// clang-format off
extern const MapInfo sMapsInfo[27];

extern const GymInfo sGymsInfo[8];
// clang-format on

int Journal_SaveSize(void);

void Journal_Init(JournalEntry *journalEntry);

void Journal_Init10(JournalEntry *journalEntry);

JournalEntry *SaveData_GetJournal(SaveData *saveData);

JournalEntry *Journal_GetSavedPage(JournalEntry *journalEntry, BOOL journalAcquired);

BOOL Journal_CheckOpenOnContinue(JournalEntry *journalEntry, BOOL journalAcquired);

void JournalEntry_SaveData(JournalEntry *journalEntry, void *data, u8 dataType);

void JournalEntry_SaveTitle(JournalEntry *journalEntry, JournalEntryTitle *journalEntryTitle);

void JournalEntry_SaveLocationEvent(JournalEntry *journalEntry, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_SaveMon(JournalEntry *journalEntry, JournalEntryMon *journalEntryMon);

void JournalEntry_SaveTrainer(JournalEntry *journalEntry, JournalEntryTrainer *journalEntryTrainer);

void JournalEntry_SaveOnlineEvent(JournalEntry *journalEntry, JournalEntryOnlineEvent *journalEntryOnlineEvent);

u32 *JournalEntry_GetEmptyLocationEvent(u32 *locationEvents);

u8 *JournalEntry_GetEmptyOnlineEvent(JournalEntry *journalEntry);

void JournalEntry_SaveLocationEventMisc(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_SaveLocationEventChampion(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_SaveLocationEventEliteFour(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_SaveLocationEventGym(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_SaveLocationEventTravel(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    u32 *locationEvent;
    u32 i;

    for (i = 0; i < MAX_JOURNAL_LOCATION_EVENTS; i++) {
        if (locationEvents[i] == 0) {
            break;
        }
    }

    if (i != 0
        && LOCATION_EVENT_TYPE(locationEvents[i - 1]) == journalEntryLocationEvent->eventType
        && (locationEvents[i - 1] >> 16) == journalEntryLocationEvent->locationID) {
        return;
    }

    locationEvent = JournalEntry_GetEmptyLocationEvent(locationEvents);
    *locationEvent = LOCATION_EVENT(journalEntryLocationEvent->locationID, 0, journalEntryLocationEvent->eventType);
}

void JournalEntry_SaveLocationEventItem(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    u32 *locationEvent;
    u32 i;

    for (i = 0; i < MAX_JOURNAL_LOCATION_EVENTS; i++) {
        if (locationEvents[i] == 0) {
            break;
        }
    }

    if (i != 0
        && LOCATION_EVENT_TYPE(locationEvents[i - 1]) == journalEntryLocationEvent->eventType
        && (locationEvents[i - 1] >> 16) == journalEntryLocationEvent->item) {
        return;
    }

    locationEvent = JournalEntry_GetEmptyLocationEvent(locationEvents);
    *locationEvent = LOCATION_EVENT(journalEntryLocationEvent->item, 0, journalEntryLocationEvent->eventType);
}

void JournalEntry_SaveLocationEventMove(u32 *locationEvents, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    u32 *locationEvent;
    u32 i;

    for (i = 0; i < MAX_JOURNAL_LOCATION_EVENTS; i++) {
        if (locationEvents[i] == 0) {
            break;
        }
    }

    if (i != 0
        && LOCATION_EVENT_TYPE(locationEvents[i - 1]) == journalEntryLocationEvent->eventType
        && (locationEvents[i - 1] >> 16) == journalEntryLocationEvent->locationID) {
        return;
    }

    locationEvent = JournalEntry_GetEmptyLocationEvent(locationEvents);
    *locationEvent = LOCATION_EVENT(journalEntryLocationEvent->locationID, 0, journalEntryLocationEvent->eventType);
}

void JournalEntry_SaveOnlineEventBattle(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    onlineEvent[0] = journalEntryOnlineEvent->eventType;
    onlineEvent[1] = (journalEntryOnlineEvent->result << 2) | (journalEntryOnlineEvent->unused1 << 1) | (journalEntryOnlineEvent->unused2);
    JournalEntry_StringCopy(journalEntryOnlineEvent->playerName1, (u16 *)&onlineEvent[2], TRAINER_NAME_LEN + 1);
    JournalEntry_StringCopy(journalEntryOnlineEvent->playerName2, (u16 *)&onlineEvent[18], TRAINER_NAME_LEN + 1);
}

void JournalEntry_SaveOnlineEventInteraction(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    onlineEvent[0] = journalEntryOnlineEvent->eventType;
    onlineEvent[1] = journalEntryOnlineEvent->unused1;

    JournalEntry_StringCopy(journalEntryOnlineEvent->playerName1, (u16 *)&onlineEvent[2], TRAINER_NAME_LEN + 1);
}

void JournalEntry_SaveOnlineEventTrade(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    onlineEvent[0] = journalEntryOnlineEvent->eventType;
    onlineEvent[1] = (journalEntryOnlineEvent->unused1 << 2) | (journalEntryOnlineEvent->unused3);

    JournalEntry_StringCopy(journalEntryOnlineEvent->playerName1, (u16 *)&onlineEvent[2], TRAINER_NAME_LEN + 1);
    JournalEntry_StringCopy(journalEntryOnlineEvent->pokemonName, (u16 *)&onlineEvent[18], 12);
}

void JournalEntry_SaveOnlineEventMisc(JournalEntry *journalEntry, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    u32 i;
    u8 *onlineEvent;

    for (i = 0; i < MAX_JOURNAL_ONLINE_EVENTS; i++) {
        if (journalEntry->onlineEvents[i][0] == ONLINE_EVENT_NONE) {
            break;
        }
    }

    if (i != 0 && journalEntry->onlineEvents[i - 1][0] == journalEntryOnlineEvent->eventType) {
        return;
    }

    onlineEvent = JournalEntry_GetEmptyOnlineEvent(journalEntry);
    onlineEvent[0] = journalEntryOnlineEvent->eventType;
}

void JournalEntry_SaveOnlineEventMinigame(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    onlineEvent[0] = journalEntryOnlineEvent->eventType;
    onlineEvent[1] = journalEntryOnlineEvent->result;
}

void *JournalEntry_CreateTitle(u16 mapID, enum HeapID heapID)
{
    JournalEntryTitle *journalEntryTitle = Heap_Alloc(heapID, sizeof(JournalEntryTitle));
    RTCDate currDate;

    GetCurrentDate(&currDate);

    journalEntryTitle->year = currDate.year;
    journalEntryTitle->month = currDate.month;
    journalEntryTitle->day = currDate.day;
    journalEntryTitle->week = currDate.week;
    journalEntryTitle->mapID = mapID;

    return journalEntryTitle;
}

JournalEntryLocationEvent *JournalEntry_CreateLocationEvent(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = Heap_Alloc(heapID, sizeof(JournalEntryLocationEvent));

    memset(journalEntryLocationEvent, 0, sizeof(JournalEntryLocationEvent));
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventRestedAtHome(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_RESTED_AT_HOME;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventLeftResearchLab(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_LEFT_RESEARCH_LAB;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventUsedPCBox(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_USED_PC_BOX;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventShoppedAtMart(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_SHOPPED_AT_MART;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventLotsOfShopping(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_LOTS_OF_SHOPPING;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventSoldALittle(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_SOLD_A_LITTLE;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventSoldALot(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_SOLD_A_LOT;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventBusinessAtMart(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_BUSINESS_AT_MART;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventGymTooTough(u16 gymTooTough, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_GYM_WAS_TOO_TOUGH;
    journalEntryLocationEvent->locationID = gymTooTough;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventGymLeader(u16 gymDefeated, u16 trainerID, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_BEAT_GYM_LEADER;
    journalEntryLocationEvent->locationID = gymDefeated;
    journalEntryLocationEvent->trainerID = trainerID;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventEliteFour(u16 trainerID, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_BEAT_ELITE_FOUR_MEMBER;
    journalEntryLocationEvent->trainerID = trainerID;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventChampion(u16 trainerID, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_BEAT_CHAMPION;
    journalEntryLocationEvent->trainerID = trainerID;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventArrivedInLocation(u16 mapID, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_ARRIVED_IN_LOCATION;
    journalEntryLocationEvent->locationID = mapID;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventLeftCave(u16 mapLabelTextID, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_LEFT_CAVE;
    journalEntryLocationEvent->locationID = mapLabelTextID;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventLeftBuilding(u16 mapLabelTextID, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_LEFT_BUILDING;
    journalEntryLocationEvent->locationID = mapLabelTextID;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventGameCorner(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_GAME_CORNER;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventSafariGame(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_SAFARI_GAME;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventObtainedItem(u16 item, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_ITEM_WAS_OBTAINED;
    journalEntryLocationEvent->item = item;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventUsedMove(u8 moveIndex, u16 mapID, enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_USED_CUT + moveIndex;
    journalEntryLocationEvent->locationID = mapID;

    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventDugUnderground(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_DUG_UNDERGROUND;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventBuiltSecretBase(enum HeapID heapID)
{
    JournalEntryLocationEvent *journalEntryLocationEvent = JournalEntry_CreateLocationEvent(heapID);

    journalEntryLocationEvent->eventType = LOCATION_EVENT_BUILT_SECRET_BASE;
    return journalEntryLocationEvent;
}

void *JournalEntry_CreateEventBattleFacility(enum HeapID heapID, u32 eventType);

JournalEntryMon *JournalEntry_CreateMon(enum HeapID heapID)
{
    JournalEntryMon *journalEntryMon = Heap_Alloc(heapID, sizeof(JournalEntryMon));

    memset(journalEntryMon, 0, sizeof(JournalEntryMon));
    return journalEntryMon;
}

void *JournalEntry_CreateEventMonCaught(const PlayTime *playTime, u16 species, u8 gender, u8 timeOfDay, enum HeapID heapID)
{
    JournalEntryMon *journalEntryMon = JournalEntry_CreateMon(heapID);
    u8 v1;

    journalEntryMon->battleResult = POKEMON_CAUGHT;
    journalEntryMon->species = species;
    journalEntryMon->gender = gender;
    journalEntryMon->timeOfDay = timeOfDay;

    v1 = PlayTime_GetMinutes(playTime) / 10;

    if (v1 == 0 || v1 == 2 || v1 == 4) {
        journalEntryMon->stringVariant = 0;
    } else if (v1 == 1 || v1 == 3) {
        journalEntryMon->stringVariant = 1;
    } else {
        journalEntryMon->stringVariant = 2;
    }

    return journalEntryMon;
}

void *JournalEntry_CreateEventMonDefeated(const PlayTime *playTime, u16 species, u8 gender, u8 timeOfDay, enum HeapID heapID)
{
    JournalEntryMon *journalEntryMon = JournalEntry_CreateMon(heapID);
    u8 v1;

    journalEntryMon->battleResult = POKEMON_DEFEATED;
    journalEntryMon->species = species;
    journalEntryMon->gender = gender;
    journalEntryMon->timeOfDay = timeOfDay;

    v1 = PlayTime_GetMinutes(playTime) / 10;

    if (v1 == 1 || v1 == 3 || v1 == 5) {
        journalEntryMon->stringVariant = 0;
    } else if (v1 == 2 || v1 == 4) {
        journalEntryMon->stringVariant = 1;
    } else {
        journalEntryMon->stringVariant = 2;
    }

    return journalEntryMon;
}

void *JournalEntry_CreateEventStandardTrainer(u16 mapID, u16 trainerID, enum HeapID heapID)
{
    JournalEntryTrainer *journalEntryTrainer = Heap_Alloc(heapID, sizeof(JournalEntryTrainer));

    journalEntryTrainer->standard = 1;
    journalEntryTrainer->mapID = mapID;
    journalEntryTrainer->trainerID = trainerID;

    return journalEntryTrainer;
}

JournalEntryOnlineEvent *JournalEntry_CreateOnlineEvent(enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = Heap_Alloc(heapID, sizeof(JournalEntryOnlineEvent));

    memset(journalEntryOnlineEvent, 0, sizeof(JournalEntryOnlineEvent));
    return journalEntryOnlineEvent;
}

void JournalEntry_StringCopy(const u16 *src, u16 *dst, u32 strLength)
{
    u32 i;

    for (i = 0; i < strLength; i++) {
        dst[i] = CHAR_NONE;
    }

    for (i = 0; i < strLength; i++) {
        if (src[i] == CHAR_NONE) {
            break;
        }

        dst[i] = src[i];
    }
}

void *JournalEntry_CreateEventSingleBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_SINGLE_BATTLE;
    journalEntryOnlineEvent->result = battleResult;
    journalEntryOnlineEvent->unused1 = opponentGender;

    JournalEntry_StringCopy(opponentName, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventDoubleBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_DOUBLE_BATTLE;
    journalEntryOnlineEvent->result = battleResult;
    journalEntryOnlineEvent->unused1 = opponentGender;

    JournalEntry_StringCopy(opponentName, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventMultiBattle(u16 *opponentName1, u16 *opponentName2, u8 opponentGender1, u8 opponentGender2, u8 battleResult, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_MULTI_BATTLE;
    journalEntryOnlineEvent->result = battleResult;
    journalEntryOnlineEvent->unused1 = opponentGender1;
    journalEntryOnlineEvent->unused2 = opponentGender2;

    JournalEntry_StringCopy(opponentName1, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    JournalEntry_StringCopy(opponentName2, journalEntryOnlineEvent->playerName2, TRAINER_NAME_LEN + 1);

    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventMixSingleBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_MIX_SINGLE_BATTLE;
    journalEntryOnlineEvent->result = battleResult;
    journalEntryOnlineEvent->unused1 = opponentGender;

    JournalEntry_StringCopy(opponentName, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventGreetedInUnionRoom(u16 *playerName, u8 playerGender, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_GREETED_IN_UNION_ROOM;
    journalEntryOnlineEvent->unused1 = playerGender;

    JournalEntry_StringCopy(playerName, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventGotPokemonFromTrade(u16 *otName, u8 otGender, u16 *pokemonName, u8 pokemonGender, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_GOT_POKEMON_FROM_TRADE;
    journalEntryOnlineEvent->unused1 = otGender;
    journalEntryOnlineEvent->unused3 = pokemonGender;

    JournalEntry_StringCopy(otName, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    JournalEntry_StringCopy(pokemonName, journalEntryOnlineEvent->pokemonName, 12);

    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventDrewPictures(enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_DREW_PICTURES;
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventUnionBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_UNION_BATTLE;
    journalEntryOnlineEvent->result = battleResult;
    journalEntryOnlineEvent->unused1 = opponentGender;

    JournalEntry_StringCopy(opponentName, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventMixedRecords(enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_MIXED_RECORDS;
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventPlacedInContest(u8 placement, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_PLACED_IN_CONTEST;
    journalEntryOnlineEvent->result = placement;

    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventMadePoffins(enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_MADE_POFFINS;
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventGotPokemonGTS(u16 *otName, u8 otGender, u16 *pokemonName, u8 pokemonGender, enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_GOT_POKEMON_GTS;
    journalEntryOnlineEvent->unused1 = otGender;
    journalEntryOnlineEvent->unused3 = pokemonGender;

    JournalEntry_StringCopy(otName, journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    JournalEntry_StringCopy(pokemonName, journalEntryOnlineEvent->pokemonName, 12);

    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventBattleRoom(enum HeapID heapID)
{
    JournalEntryOnlineEvent *journalEntryOnlineEvent = JournalEntry_CreateOnlineEvent(heapID);

    journalEntryOnlineEvent->eventType = ONLINE_EVENT_BATTLE_ROOM;
    return journalEntryOnlineEvent;
}

void *JournalEntry_CreateEventMisc(enum HeapID heapID, u32 eventType);

void *JournalEntry_CreateEventInteraction(const u16 *playerName, u8 playerGender, enum HeapID heapID, u32 eventType);

void *JournalEntry_CreateEventPlazaMinigame(int minigame, enum HeapID heapID, u32 eventType);

void JournalEntry_GetData(JournalEntry *journalEntry, void *dest, u8 dataType, u8 page)
{
    switch (dataType) {
    case JOURNAL_TITLE:
        JournalEntry_GetTitle(&journalEntry[page], dest);
        break;
    case JOURNAL_LOCATION:
        JournalEntry_GetLocationEvent(&journalEntry[page], dest);
        break;
    case JOURNAL_MON:
        JournalEntry_GetMon(&journalEntry[page], dest);
        break;
    case JOURNAL_TRAINER:
        JournalEntry_GetTrainer(&journalEntry[page], dest);
        break;
    case JOURNAL_ONLINE_EVENT:
        JournalEntry_GetOnlineEvent(&journalEntry[page], dest);
        break;
    }
}

void JournalEntry_GetTitle(JournalEntry *journalEntry, JournalEntryTitle *journalEntryTitle)
{
    *journalEntryTitle = journalEntry->title;
}

void JournalEntry_GetLocationEvent(JournalEntry *journalEntry, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_GetMon(JournalEntry *journalEntry, JournalEntryMon *journalEntryMon);

void JournalEntry_GetTrainer(JournalEntry *journalEntry, JournalEntryTrainer *journalEntryTrainer);

void JournalEntry_GetOnlineEvent(JournalEntry *journalEntry, JournalEntryOnlineEvent *journalEntryOnlineEvent);

void JournalEntry_GetLocationEventMisc(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_GetLocationEventTrainer(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_GetLocationEventTravel(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_GetLocationEventItem(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_GetLocationEventMove(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent);

void JournalEntry_GetOnlineEventBattle(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);

void JournalEntry_GetOnlineEventInteraction(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);

void JournalEntry_GetOnlineEventTrade(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);

void JournalEntry_GetOnlineEventMisc(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);

void JournalEntry_GetOnlineEventMinigame(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent);

void JournalEntry_CreateAndSaveEventMapTransition(TrainerInfo *trainerInfo, JournalEntry *journalEntry, u32 currMapID, u32 prevMapID, enum HeapID heapID);

u32 Journal_DoesBuildingUseExitedMessage(u32 mapLabelTextID);

u8 JournalEntry_GetGymTooTough(TrainerInfo *trainerInfo, u32 mapID);

void JournalEntry_CreateAndSaveEventArrivedInLocation(JournalEntry *journalEntry, u32 mapID, enum HeapID heapID);

void JournalEntry_CreateAndSaveEventTrainer(JournalEntry *journalEntry, u16 mapID, u16 trainerID, enum HeapID heapID);

u8 JournalEntry_TrainerType(u32 trainerID);
