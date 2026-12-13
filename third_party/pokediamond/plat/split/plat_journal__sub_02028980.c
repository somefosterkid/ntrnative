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

int Journal_SaveSize(void)
{
    return sizeof(JournalEntry) * MAX_JOURNAL_ENTRIES;
}

void Journal_Init(JournalEntry *journalEntry)
{
    memset(journalEntry, 0, sizeof(JournalEntry));
}

void Journal_Init10(JournalEntry *journalEntry)
{
    memset(journalEntry, 0, sizeof(JournalEntry) * MAX_JOURNAL_ENTRIES);
}

JournalEntry *SaveData_GetJournal(SaveData *saveData)
{
    return SaveData_SaveTable(saveData, SAVE_TABLE_ENTRY_JOURNAL);
}

JournalEntry *Journal_GetSavedPage(JournalEntry *journalEntry, BOOL journalAcquired)
{
    RTCDate currDate;
    s32 i;

    if (journalAcquired != TRUE) {
        return NULL;
    }

    GetCurrentDate(&currDate);

    if (journalEntry[0].title.month != 0
        && (journalEntry[0].title.year != currDate.year || journalEntry[0].title.month != currDate.month
            || journalEntry[0].title.day != currDate.day || journalEntry[0].title.week != currDate.week)) {
        for (i = MAX_JOURNAL_ENTRIES - 1; i >= 1; i--) {
            journalEntry[i] = journalEntry[i - 1];
        }

        Journal_Init(&journalEntry[0]);
    }

    return &journalEntry[0];
}

BOOL Journal_CheckOpenOnContinue(JournalEntry *journalEntry, BOOL journalAcquired)
{
    RTCDate journalEntryTitle;
    RTCDate currDate;
    int daysDiff;

    if (journalAcquired != TRUE) {
        return FALSE;
    }

    GetCurrentDate(&currDate);

    journalEntryTitle.year = journalEntry[0].title.year;
    journalEntryTitle.month = journalEntry[0].title.month;
    journalEntryTitle.day = journalEntry[0].title.day;
    journalEntryTitle.week = journalEntry[0].title.week;

    daysDiff = DayNumberForDate(&currDate) - DayNumberForDate(&journalEntryTitle);

    if ((currDate.month == 12 && currDate.day == 31 && journalEntryTitle.month == 1 && journalEntryTitle.day == 1)
        || (currDate.month == 1 && currDate.day == 1 && journalEntryTitle.month == 12 && journalEntryTitle.day == 31)) {
        s32 yearsDiff = (s32)currDate.year - (s32)journalEntryTitle.year;

        if (yearsDiff >= 2 || yearsDiff <= -2) {
            return TRUE;
        }
    } else if (daysDiff <= -2 || daysDiff >= 2) {
        return TRUE;
    } else {
        if (currDate.year != journalEntryTitle.year) {
            return TRUE;
        }
    }

    return FALSE;
}

void JournalEntry_SaveData(JournalEntry *journalEntry, void *data, u8 dataType)
{
    if (journalEntry != NULL) {
        switch (dataType) {
        case JOURNAL_TITLE:
            JournalEntry_SaveTitle(journalEntry, data);
            break;
        case JOURNAL_LOCATION:
            JournalEntry_SaveLocationEvent(journalEntry, data);
            break;
        case JOURNAL_MON:
            JournalEntry_SaveMon(journalEntry, data);
            break;
        case JOURNAL_TRAINER:
            JournalEntry_SaveTrainer(journalEntry, data);
            break;
        case JOURNAL_ONLINE_EVENT:
            JournalEntry_SaveOnlineEvent(journalEntry, data);
            break;
        }
    }

    Heap_Free(data);
}

void JournalEntry_SaveTitle(JournalEntry *journalEntry, JournalEntryTitle *journalEntryTitle)
{
    if (journalEntry->title.year == journalEntryTitle->year && journalEntry->title.month == journalEntryTitle->month
        && journalEntry->title.day == journalEntryTitle->day && journalEntry->title.week == journalEntryTitle->week) {
        return;
    }

    journalEntry->title = *journalEntryTitle;
}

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

void *JournalEntry_CreateTitle(u16 mapID, enum HeapID heapID);

JournalEntryLocationEvent *JournalEntry_CreateLocationEvent(enum HeapID heapID);

void *JournalEntry_CreateEventRestedAtHome(enum HeapID heapID);

void *JournalEntry_CreateEventLeftResearchLab(enum HeapID heapID);

void *JournalEntry_CreateEventUsedPCBox(enum HeapID heapID);

void *JournalEntry_CreateEventShoppedAtMart(enum HeapID heapID);

void *JournalEntry_CreateEventLotsOfShopping(enum HeapID heapID);

void *JournalEntry_CreateEventSoldALittle(enum HeapID heapID);

void *JournalEntry_CreateEventSoldALot(enum HeapID heapID);

void *JournalEntry_CreateEventBusinessAtMart(enum HeapID heapID);

void *JournalEntry_CreateEventGymTooTough(u16 gymTooTough, enum HeapID heapID);

void *JournalEntry_CreateEventGymLeader(u16 gymDefeated, u16 trainerID, enum HeapID heapID);

void *JournalEntry_CreateEventEliteFour(u16 trainerID, enum HeapID heapID);

void *JournalEntry_CreateEventChampion(u16 trainerID, enum HeapID heapID);

void *JournalEntry_CreateEventArrivedInLocation(u16 mapID, enum HeapID heapID);

void *JournalEntry_CreateEventLeftCave(u16 mapLabelTextID, enum HeapID heapID);

void *JournalEntry_CreateEventLeftBuilding(u16 mapLabelTextID, enum HeapID heapID);

void *JournalEntry_CreateEventGameCorner(enum HeapID heapID);

void *JournalEntry_CreateEventSafariGame(enum HeapID heapID);

void *JournalEntry_CreateEventObtainedItem(u16 item, enum HeapID heapID);

void *JournalEntry_CreateEventUsedMove(u8 moveIndex, u16 mapID, enum HeapID heapID);

void *JournalEntry_CreateEventDugUnderground(enum HeapID heapID);

void *JournalEntry_CreateEventBuiltSecretBase(enum HeapID heapID);

void *JournalEntry_CreateEventBattleFacility(enum HeapID heapID, u32 eventType);

JournalEntryMon *JournalEntry_CreateMon(enum HeapID heapID);

void *JournalEntry_CreateEventMonCaught(const PlayTime *playTime, u16 species, u8 gender, u8 timeOfDay, enum HeapID heapID);

void *JournalEntry_CreateEventMonDefeated(const PlayTime *playTime, u16 species, u8 gender, u8 timeOfDay, enum HeapID heapID);

void *JournalEntry_CreateEventStandardTrainer(u16 mapID, u16 trainerID, enum HeapID heapID);

JournalEntryOnlineEvent *JournalEntry_CreateOnlineEvent(enum HeapID heapID);

void JournalEntry_StringCopy(const u16 *src, u16 *dst, u32 strLength);

void *JournalEntry_CreateEventSingleBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID);

void *JournalEntry_CreateEventDoubleBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID);

void *JournalEntry_CreateEventMultiBattle(u16 *opponentName1, u16 *opponentName2, u8 opponentGender1, u8 opponentGender2, u8 battleResult, enum HeapID heapID);

void *JournalEntry_CreateEventMixSingleBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID);

void *JournalEntry_CreateEventGreetedInUnionRoom(u16 *playerName, u8 playerGender, enum HeapID heapID);

void *JournalEntry_CreateEventGotPokemonFromTrade(u16 *otName, u8 otGender, u16 *pokemonName, u8 pokemonGender, enum HeapID heapID);

void *JournalEntry_CreateEventDrewPictures(enum HeapID heapID);

void *JournalEntry_CreateEventUnionBattle(u16 *opponentName, u8 opponentGender, u8 battleResult, enum HeapID heapID);

void *JournalEntry_CreateEventMixedRecords(enum HeapID heapID);

void *JournalEntry_CreateEventPlacedInContest(u8 placement, enum HeapID heapID);

void *JournalEntry_CreateEventMadePoffins(enum HeapID heapID);

void *JournalEntry_CreateEventGotPokemonGTS(u16 *otName, u8 otGender, u16 *pokemonName, u8 pokemonGender, enum HeapID heapID);

void *JournalEntry_CreateEventBattleRoom(enum HeapID heapID);

void *JournalEntry_CreateEventMisc(enum HeapID heapID, u32 eventType);

void *JournalEntry_CreateEventInteraction(const u16 *playerName, u8 playerGender, enum HeapID heapID, u32 eventType);

void *JournalEntry_CreateEventPlazaMinigame(int minigame, enum HeapID heapID, u32 eventType);

void JournalEntry_GetData(JournalEntry *journalEntry, void *dest, u8 dataType, u8 page);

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

void JournalEntry_CreateAndSaveEventMapTransition(TrainerInfo *trainerInfo, JournalEntry *journalEntry, u32 currMapID, u32 prevMapID, enum HeapID heapID);

u32 Journal_DoesBuildingUseExitedMessage(u32 mapLabelTextID);

u8 JournalEntry_GetGymTooTough(TrainerInfo *trainerInfo, u32 mapID);

void JournalEntry_CreateAndSaveEventArrivedInLocation(JournalEntry *journalEntry, u32 mapID, enum HeapID heapID);

void JournalEntry_CreateAndSaveEventTrainer(JournalEntry *journalEntry, u16 mapID, u16 trainerID, enum HeapID heapID);

u8 JournalEntry_TrainerType(u32 trainerID);
