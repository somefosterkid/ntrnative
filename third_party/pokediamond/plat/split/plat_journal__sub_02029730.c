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

void JournalEntry_GetLocationEventMisc(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    journalEntryLocationEvent->eventType = LOCATION_EVENT_TYPE(locationEvent);
}

void JournalEntry_GetLocationEventTrainer(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    journalEntryLocationEvent->eventType = LOCATION_EVENT_TYPE(locationEvent);
    journalEntryLocationEvent->trainerID = LOCATION_EVENT_TRAINER_ID(locationEvent);
    journalEntryLocationEvent->locationID = LOCATION_EVENT_LOCATION_ID(locationEvent);
}

void JournalEntry_GetLocationEventTravel(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    journalEntryLocationEvent->eventType = LOCATION_EVENT_TYPE(locationEvent);
    journalEntryLocationEvent->locationID = LOCATION_EVENT_LOCATION_ID(locationEvent);
}

void JournalEntry_GetLocationEventItem(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    journalEntryLocationEvent->eventType = LOCATION_EVENT_TYPE(locationEvent);
    journalEntryLocationEvent->item = LOCATION_EVENT_ITEM(locationEvent);
}

void JournalEntry_GetLocationEventMove(u32 locationEvent, JournalEntryLocationEvent *journalEntryLocationEvent)
{
    journalEntryLocationEvent->eventType = LOCATION_EVENT_TYPE(locationEvent);
    journalEntryLocationEvent->locationID = LOCATION_EVENT_LOCATION_ID(locationEvent);
}

void JournalEntry_GetOnlineEventBattle(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    journalEntryOnlineEvent->eventType = onlineEvent[0];
    journalEntryOnlineEvent->result = (onlineEvent[1] >> 2) & 0x1f;
    journalEntryOnlineEvent->unused1 = (onlineEvent[1] >> 1) & 1;
    journalEntryOnlineEvent->unused2 = onlineEvent[1] & 1;

    JournalEntry_StringCopy((u16 *)&onlineEvent[2], journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    JournalEntry_StringCopy((u16 *)&onlineEvent[18], journalEntryOnlineEvent->playerName2, TRAINER_NAME_LEN + 1);
}

void JournalEntry_GetOnlineEventInteraction(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    journalEntryOnlineEvent->eventType = onlineEvent[0];
    journalEntryOnlineEvent->unused1 = onlineEvent[1];

    JournalEntry_StringCopy((u16 *)&onlineEvent[2], journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
}

void JournalEntry_GetOnlineEventTrade(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    journalEntryOnlineEvent->eventType = onlineEvent[0];
    journalEntryOnlineEvent->unused1 = (onlineEvent[1] >> 2) & 1;
    journalEntryOnlineEvent->unused3 = onlineEvent[1] & 3;

    JournalEntry_StringCopy((u16 *)&onlineEvent[2], journalEntryOnlineEvent->playerName1, TRAINER_NAME_LEN + 1);
    JournalEntry_StringCopy((u16 *)&onlineEvent[18], journalEntryOnlineEvent->pokemonName, 12);
}

void JournalEntry_GetOnlineEventMisc(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    journalEntryOnlineEvent->eventType = onlineEvent[0];
}

void JournalEntry_GetOnlineEventMinigame(u8 *onlineEvent, JournalEntryOnlineEvent *journalEntryOnlineEvent)
{
    journalEntryOnlineEvent->eventType = onlineEvent[0];
    journalEntryOnlineEvent->result = onlineEvent[1];
}

void JournalEntry_CreateAndSaveEventMapTransition(TrainerInfo *trainerInfo, JournalEntry *journalEntry, u32 currMapID, u32 prevMapID, enum HeapID heapID)
{
    void *data = NULL;
    u32 i;

    if (MapHeader_IsCave(prevMapID) == TRUE) {
        if (MapHeader_IsOutdoors(currMapID) == TRUE) {
            data = JournalEntry_CreateEventLeftCave((u16)MapHeader_GetMapLabelTextID(prevMapID), heapID);
        }
    } else if (MapHeader_IsBuilding(prevMapID) == TRUE) {
        if (MapHeader_IsOutdoors(currMapID) == TRUE) {
            if (prevMapID == MAP_HEADER_TWINLEAF_TOWN_PLAYER_HOUSE_1F) {
                data = JournalEntry_CreateEventRestedAtHome(heapID);
            } else if (prevMapID == MAP_HEADER_SANDGEM_TOWN_POKEMON_RESEARCH_LAB) {
                data = JournalEntry_CreateEventLeftResearchLab(heapID);
            } else {
                u32 mapLabelTextID = MapHeader_GetMapLabelTextID(prevMapID);

                for (i = 0; i < NELEMS(sMapsInfo); i++) {
                    if (mapLabelTextID != sMapsInfo[i].mapLabelTextID) {
                        continue;
                    }

                    data = JournalEntry_CreateEventLeftBuilding((u16)mapLabelTextID, heapID);
                }
            }
        }
    } else if (MapHeader_IsOutdoors(prevMapID) == TRUE) {
        if (MapHeader_IsBuilding(currMapID) == TRUE) {
            u8 gymTooTough = JournalEntry_GetGymTooTough(trainerInfo, currMapID);

            if (gymTooTough != GYM_NONE) {
                data = JournalEntry_CreateEventGymTooTough(gymTooTough, heapID);
            }
        }
    }

    if (data != NULL) {
        JournalEntry_SaveData(journalEntry, data, JOURNAL_LOCATION);
    }
}

u32 Journal_DoesBuildingUseExitedMessage(u32 mapLabelTextID);

u8 JournalEntry_GetGymTooTough(TrainerInfo *trainerInfo, u32 mapID);

void JournalEntry_CreateAndSaveEventArrivedInLocation(JournalEntry *journalEntry, u32 mapID, enum HeapID heapID);

void JournalEntry_CreateAndSaveEventTrainer(JournalEntry *journalEntry, u16 mapID, u16 trainerID, enum HeapID heapID);

u8 JournalEntry_TrainerType(u32 trainerID);
