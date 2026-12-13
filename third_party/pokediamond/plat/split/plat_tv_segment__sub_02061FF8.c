#include "tv_segment.h"

#include <nitro.h>

#include "constants/fieldmap.h"
#include "constants/flavor.h"
#include "constants/heap.h"
#include "constants/overworld_weather.h"
#include "constants/tv_broadcast.h"
#include "generated/first_arrival_to_zones.h"
#include "generated/natures.h"
#include "generated/pokemon_stats.h"

#include "struct_decls/tv_broadcast.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/special_encounter.h"
#include "struct_defs/struct_0202E7E4.h"
#include "struct_defs/struct_0202E7F0.h"
#include "struct_defs/struct_0202E7FC.h"
#include "struct_defs/struct_0202E808.h"
#include "struct_defs/struct_0202E810.h"
#include "struct_defs/struct_0202E81C.h"
#include "struct_defs/struct_0202E828.h"
#include "struct_defs/struct_0202E834.h"
#include "struct_defs/tv_segment_contest_hall_showcased_pokemon.h"

#include "applications/poketch/poketch_system.h"
#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay006/swarm.h"
#include "overlay006/tv_episode.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "berry_patches.h"
#include "charcode_util.h"
#include "field_battle_data_transfer.h"
#include "field_overworld_weather.h"
#include "field_system.h"
#include "heap.h"
#include "inlines.h"
#include "map_header.h"
#include "map_header_util.h"
#include "math_util.h"
#include "message.h"
#include "party.h"
#include "poffin_types.h"
#include "pokedex.h"
#include "pokemon.h"
#include "record_mixed_rng.h"
#include "ribbon.h"
#include "roaming_pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "special_encounter.h"
#include "string_gf.h"
#include "string_template.h"
#include "system_flags.h"
#include "trainer_info.h"
#include "unk_020298BC.h"
#include "unk_0202E2CC.h"
#include "unk_02054884.h"
#include "unk_0205DFC4.h"
#include "unk_02094EDC.h"
#include "vars_flags.h"

#include "res/text/bank/tv_programs_interviews.h"
#include "res/text/bank/tv_programs_records.h"
#include "res/text/bank/tv_programs_sinnoh_now.h"
#include "res/text/bank/tv_programs_trainer_sightings.h"

void FieldSystem_SaveTVSegment(FieldSystem *fieldSystem, int programTypeID, int segmentID, const void *segment);
static void SaveData_SaveTVSegment(SaveData *saveData, int programTypeID, int segmentID, const void *segment);
static u8 TVSegment_GetPokemonRibbonCount(Pokemon *mon);
static String *sub_0206F0D8(u16 param0, enum HeapID heapID);

#define TV_EPISODE_SEGMENT_SIZE 40
#define TEMPLATE_NAME_SIZE      MON_NAME_LEN + 1

typedef struct TVSegment_Dummy {
    u8 unused[TV_EPISODE_SEGMENT_SIZE];
} TVSegment_Dummy;

typedef CaptureAttempt TVSegment_CatchThatPokemonShow;

typedef struct TVSegment_WhatsFishing {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u16 fishingRodItemID;
    BOOL caughtFish;
} TVSegment_WhatsFishing;

typedef struct TVSegment_LoveThatGroupCorner {
    charcode_t groupName[TEMPLATE_NAME_SIZE];
} TVSegment_LoveThatGroupCorner;

typedef struct TVSegment_HiddenItemBreakingNews {
    u16 item;
    u16 location;
} TVSegment_HiddenItemBreakingNews;

typedef struct TVSegment_SinnohShoppingChampCorner {
    u16 item;
    u8 amount;
} TVSegment_SinnohShoppingChampCorner;

typedef struct TVSegment_HappyHappyEggClub {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u16 location;
} TVSegment_HappyHappyEggClub;

typedef struct TVSegment_RateThatNameChange {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u16 nickname[TEMPLATE_NAME_SIZE];
} TVSegment_RateThatNameChange;

typedef struct TVSegment_UndergroundTreasuresCorner {
    u16 item;
    u16 amount;
} TVSegment_UndergroundTreasuresCorner;

typedef struct TVSegment_SafariGameSpecialNewsBulletin {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 numPokemonCaught;
} TVSegment_SafariGameSpecialNewsBulletin;

typedef struct TVSegment_PokemonStorageSpecialNewsBulletin {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
} TVSegment_PokemonStorageSpecialNewsBulletin;

typedef struct TVSegment_HerbalMedicineTrainerSightingDummy {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u16 item;
} TVSegment_HerbalMedicineTrainerSightingDummy;

typedef struct TVSegment_PlantingAndWateringShow {
    u16 berryItemID;
    u8 yieldRating;
    u16 yieldAmount;
} TVSegment_PlantingAndWateringShow;

typedef struct TVSegment_SealClubShow {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 dummy;
    u8 ballSeal;
} TVSegment_SealClubShow;

typedef struct TVSegment_CaptureTheFlagDigest {
    int trainerInfoSize;
    u8 trainerInfo[sizeof(TrainerInfo)];
} TVSegment_CaptureTheFlagDigest;

typedef struct TVSegment_HomeAndManor_NoFurniture {
    u8 dummy;
} TVSegment_HomeAndManor_NoFurniture;

typedef struct TVSegment_HomeAndManor {
    u8 furniture;
} TVSegment_HomeAndManor;

typedef struct TVSegment_BattleTowerMaster {
    u16 record;
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 singles;
} TVSegment_BattleTowerMaster;

typedef struct TVSegment_PokemonSize {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u32 millimeters;
} TVSegment_PokemonSize;

typedef struct TVSegment_SlotGameMaster {
    u32 startCoins;
    u32 endCoins;
    u32 minutes;
} TVSegment_SlotGameMaster;

typedef struct TVSegment_RibbonMaster {
    charcode_t nickname[TEMPLATE_NAME_SIZE];
    u8 ribbonNameID;
    u8 ribbonCount;
    u8 hasNickname;
    u8 gender;
    u8 language;
    u8 metGame;
    u16 species;
} TVSegment_RibbonMaster;

typedef struct TVSegment_TrapBustingMaster {
    u16 trapID;
    u16 count;
} TVSegment_TrapBustingMaster;

typedef struct TVSegment_FlagCapturingMaster {
    u16 count;
} TVSegment_FlagCapturingMaster;

typedef struct TVSegment_BattlePointScoringMaster {
    TVBroadcast_BattlePointData data;
} TVSegment_BattlePointScoringMaster;

typedef struct TVSegment_GTSMaster {
    TVBroadcast_GTSData data;
} TVSegment_GTSMaster;

typedef struct TVSegment_BattleTowerCorner {
    UnkStruct_0202E7FC outcome;
    u16 customMessageWord;
} TVSegment_BattleTowerCorner;

typedef struct TVSegment_YourPokemonCorner {
    u16 species;
    u8 gender;
    u8 language;
    u8 metGame;
    u8 hasNickname;
    u16 nickname[TEMPLATE_NAME_SIZE];
    u16 customMessageWord;
} TVSegment_YourPokemonCorner;

typedef struct TVSegment_ThePoketchWatch {
    int appID;
    u16 customMessageWord;
} TVSegment_ThePoketchWatch;

typedef struct TVSegment_ContestHall {
    TVSegment_ContestHall_ShowcasedPokemon showcasedPokemon;
    u16 customMessageWord;
} TVSegment_ContestHall;

typedef struct TVSegment_RightOnPhotoCorner {
    u16 species;
    u16 customMessageWord;
} TVSegment_RightOnPhotoCorner;

typedef struct TVSegment_StreetCornerPersonalityCheckup {
    int pokemonType;
} TVSegment_StreetCornerPersonalityCheckup;

typedef struct TVSegment_ThreeCheersForPoffinCorner {
    UnkStruct_0202E7F0 unk_00;
    u16 customMessageWord;
} TVSegment_ThreeCheersForPoffinCorner;

typedef struct TVSegment_AmitySquareWatch {
    UnkStruct_0202E7E4 unk_00;
    u16 customWordMessage;
} TVSegment_AmitySquareWatch;

typedef struct TVSegment_BattleFrontierFrontlineNews_Single {
    UnkStruct_0202E810 unk_00;
    u16 customWordMessage;
} TVSegment_BattleFrontierFrontlineNews_Single;

typedef struct TVSegment_InYourFaceInterview_Question {
    u16 customWordMessage;
} TVSegment_InYourFaceInterview_Question;

typedef struct TVSegment_BattleFrontierFrontlineNews_Multi {
    UnkStruct_0202E81C unk_00;
    u16 customWordMessage;
} TVSegment_BattleFrontierFrontlineNews_Multi;

typedef union TVSegmentData {
    TVSegment_Dummy dummy1;
    // Trainer Sightings
    TVSegment_CatchThatPokemonShow catchThatPokemonShow;
    TVSegment_WhatsFishing whatsFishing;
    TVSegment_LoveThatGroupCorner loveThatGroupCorner;
    TVSegment_HiddenItemBreakingNews hiddenItemBreakingNews;
    TVSegment_SinnohShoppingChampCorner sinnohShoppingChampCorner;
    TVSegment_HappyHappyEggClub happyHappyEggClub;
    TVSegment_RateThatNameChange rateThatNameChange;
    TVSegment_UndergroundTreasuresCorner undergroundTreasuresCorner;
    TVSegment_SafariGameSpecialNewsBulletin safariGameSpecialNewsBulletin;
    TVSegment_PokemonStorageSpecialNewsBulletin pokemonStorageSpecialNewsBulletin;
    TVSegment_HerbalMedicineTrainerSightingDummy dummy2;
    TVSegment_PlantingAndWateringShow plantingAndWateringShow;
    TVSegment_SealClubShow sealClubShow;
    TVSegment_CaptureTheFlagDigest captureTheFlagDigest;
    TVSegment_HomeAndManor_NoFurniture homeAndManorNoFurniture;
    TVSegment_HomeAndManor homeAndManor;
    // Rank 'Em Up Recods
    TVSegment_BattleTowerMaster battleTowerMaster;
    TVSegment_PokemonSize pokemonSize;
    TVSegment_SlotGameMaster slotGameMaster;
    TVSegment_RibbonMaster ribbonMaster;
    TVSegment_TrapBustingMaster trapBustingMaster;
    TVSegment_FlagCapturingMaster flagCapturingMaster;
    TVSegment_BattlePointScoringMaster scoringMaster;
    TVSegment_GTSMaster gtsMaster;
    // Interviews
    TVSegment_BattleTowerCorner battleTowerCorner;
    TVSegment_YourPokemonCorner yourPokemonCorner;
    TVSegment_ThePoketchWatch thePoketchWatch;
    TVSegment_ContestHall contestHall;
    TVSegment_RightOnPhotoCorner rightOnPhotoCorner;
    TVSegment_StreetCornerPersonalityCheckup streetCornerPersonalityCheckup;
    TVSegment_ThreeCheersForPoffinCorner threeCheersForPoffinCorner;
    TVSegment_AmitySquareWatch amitySquareWatch;
    TVSegment_BattleFrontierFrontlineNews_Single battleFrontierFrontlineNewsSingle;
    TVSegment_InYourFaceInterview_Question inYourFaceInterviewQuestion;
    TVSegment_BattleFrontierFrontlineNews_Multi battleFrontierFrontlineNewsMulti;
} TVSegmentData;

typedef int (*TVSegment_LoadMessageFunction)(FieldSystem *, StringTemplate *, TVEpisode *);
typedef BOOL (*TVSegment_IsEligibleFunction)(FieldSystem *, TVEpisode *);

typedef struct TVSegment {
    TVSegment_LoadMessageFunction loadMessageFn;
    TVSegment_IsEligibleFunction isEligibleFn;
} TVSegment;

typedef struct TVProgramType {
    int programTypeID;
    u16 bankID;
    u16 numSegments;
    const TVSegment *segments;
} TVProgramType;

#define TV_PROGRAM_SEGMENT_NULL \
    {                           \
        NULL, NULL              \
    }

extern const TVSegment sTrainerSightingsSegments[TV_PROGRAM_TYPE_TRAINER_SIGHTINGS_NUM_SEGMENTS];
extern const TVSegment sRecordsSegments[TV_PROGRAM_TYPE_RECORDS_NUM_SEGMENTS];
extern const TVSegment sInterviewsSegments[TV_PROGRAM_TYPE_INTERVIEWS_NUM_SEGMENTS];
extern const TVSegment sSinnohNowSegments[TV_PROGRAM_TYPE_SINNOH_NOW_NUM_SEGMENTS];
extern const TVSegment sVarietyHourSegments[TV_PROGRAM_TYPE_VARIETY_HOUR_NUM_SEGMENTS];

extern const TVProgramType sProgramTypes[TV_PROGRAM_TYPE_MAX - 1];

const TVProgramType *TVBroadcast_GetProgramType(int programTypeID);

const TVSegment *TVProgramType_GetSegment(const TVProgramType *programType, const TVEpisode *episode);

int TVSegment_LoadMessage(int programTypeID, FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode, u16 *bankDestVar);

BOOL TVSegment_IsEligible(int programTypeID, FieldSystem *fieldSystem, TVEpisode *episode);

void sub_0206CD58(SaveData *saveData, int param1, int param2, const void *param3);

void FieldSystem_SaveTVSegment(FieldSystem *fieldSystem, int programTypeID, int segmentID, const void *segment);

void SaveData_SaveTVSegment(SaveData *saveData, int programTypeID, int segmentID, const void *segment);

void TVSegment_SetTemplate(StringTemplate *template, int idx, const charcode_t *cstr, int gender, int language, int unused5);

void TVSegment_SetTemplateTrainerName(StringTemplate *template, int idx, const TVEpisode *episode);

void TVSegment_GetPokemonNickname(enum HeapID heapID, charcode_t *dst, Pokemon *mon);

void TVSegment_CopyPokemonValues(Pokemon *mon, u16 *species, u8 *gender, u8 *language, u8 *metGame);

void TVSegment_SetTemplatePokemonSpecies(StringTemplate *template, int idx, u16 species, u8 gender, u8 language, u8 metGameUnused);

void TVSegment_SetTemplateOwnPokemonSpecies(StringTemplate *template, int idx, u16 species);

void TVSegment_TryGetPokemonNickname(enum HeapID heapID, Pokemon *mon, u8 *hasNickname, charcode_t *dst);

void TVBroadcast_SetContestHallShowInfo(TVBroadcast *broadcast, Pokemon *mon, enum PokemonContestType contestType, enum PokemonContestRank contestRank, int contestPlacement);

void sub_0206CF48(TVBroadcast *broadcast, Pokemon *mon, enum HeapID heapID);

void sub_0206CF9C(TVBroadcast *broadcast, int param1);

void sub_0206CFB4(TVBroadcast *broadcast, int param1);

void sub_0206CFCC(TVBroadcast *broadcast, int param1);

void sub_0206CFE4(TVBroadcast *broadcast, BOOL didWin, u16 streak);

void TVBroadcast_ResetSafariGameData(TVBroadcast *broadcast);

void TVBroadcast_UpdateSafariGameData(TVBroadcast *broadcast, Pokemon *mon);

void sub_0206D048(TVBroadcast *broadcast, Pokemon *mon);

void sub_0206D088(TVBroadcast *broadcast, u8 param1, const TrainerInfo *param2);

void TVBroadcast_UpdateBattlePointData(TVBroadcast *broadcast, u16 battlePoints);

void TVBroadcast_ResetBattlePointData(TVBroadcast *broadcast);

void TVBroadcast_UpdateGTSData(TVBroadcast *broadcast);

void TVBroadcast_ResetGTSData(TVBroadcast *broadcast);

CaptureAttempt *CaptureAttempt_New(enum HeapID heapID);

void CaptureAttempt_Free(CaptureAttempt *captureAttempt);

void CaptureAttempt_Init(CaptureAttempt *captureAttempt, Pokemon *mon, int resultMask, int ballsThrown, enum HeapID heapID);

void TVSegment_Save_CatchThatPokemonShow(FieldSystem *fieldSystem, const CaptureAttempt *captureAttempt, int resultMask);

int TVSegment_LoadMessage_CatchThatPokemonShow_Success(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

int TVSegment_LoadMessage_CatchThatPokemonShow_Failure(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_CatchThatPokemonShow_Success(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_WhatsFishing(FieldSystem *fieldSystem, BOOL caughtFish, u16 fishingRodItemID, Pokemon *mon);

int TVSegment_LoadMessage_WhatsFishing(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_WhatsFishing(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_LoveThatGroupCorner(FieldSystem *fieldSystem, int segmentID);

void TVSegment_Save_LoveThatGroupCorner_NewGroup(FieldSystem *fieldSystem);

void TVSegment_Save_LoveThatGroupCorner_SwitchGroup(FieldSystem *fieldSystem);

int TVSegment_LoadMessage_LoveThatGroupCorner_SwitchGroup(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

int TVSegment_LoadMessage_LoveThatGroupCorner_NewGroup(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_HiddenItemBreakingNews(FieldSystem *fieldSystem, u16 item);

int TVSegment_LoadMessage_HiddenItemBreakingNews(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_SinnohShoppingChampCorner(SaveData *saveData, u16 item, u8 amount);

int TVSegment_LoadMessage_SinnohShoppingChampCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_HappyHappyEggClub(FieldSystem *fieldSystem, Pokemon *mon);

int TVSegment_LoadMessage_HappyHappyEggClub(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_HappyHappyEggClub(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_RateThatNameChange(FieldSystem *fieldSystem, Pokemon *mon);

int TVSegment_LoadMessage_RateThatNameChange(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_RateThatNameChange(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_UndergroundTreasuresCorner(FieldSystem *fieldSystem, int item, int amount);

int TVSegment_LoadMessage_UndergroundTreasuresCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_SafariGameSpecialNewsBulletin(FieldSystem *fieldSystem);

int TVSegment_LoadMessage_SafariGameSpecialNewsBulletin(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_SafariGameSpecialNewsBulletin(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_PokemonStorageSpecialNewsBulletin(FieldSystem *fieldSystem);

int TVSegment_LoadMessage_PokemonStorageSpecialNewsBulletin(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_PokemonStorageSpecialNewsBulletin(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_HerbalMedicineTrainerSightingDummy(TVBroadcast *broadcast, Pokemon *mon, u16 item);

BOOL TVSegment_IsEligible_HerbalMedicineTrainerSightingDummy(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_PlantingAndWateringShow(FieldSystem *fieldSystem, u16 berryItemID, u8 yieldRating, u16 yieldAmount);

int TVSegment_LoadMessage_PlantingAndWateringShow(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

int TVSegment_LoadMessage_PlantingAndWateringShow_NoBerries(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_SealClubShow(TVBroadcast *broadcast, Pokemon *param1, u8 ballSeal);

int TVSegment_LoadMessage_SealClubShow(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_SealClubShow(FieldSystem *fieldSystem, TVEpisode *episode);

void sub_0206DA6C(TVSegment_CaptureTheFlagDigest *captureTheFlagDigest, const TrainerInfo *param1);

void TVSegment_LoadMessage_CaptureTheFlagDigest(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_CaptureTheFlagDigest_TakeFlag(FieldSystem *fieldSystem, const TrainerInfo *trainerInfo);

void TVSegment_Save_CaptureTheFlagDigest_LoseFlag(FieldSystem *fieldSystem, const TrainerInfo *trainerInfo);

int TVSegment_LoadMessage_CaptureTheFlagDigest_TakeFlag(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

int TVSegment_LoadMessage_CaptureTheFlagDigest_LoseFlag(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_HasExplorerKit(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_HomeAndManor_NoFurniture(FieldSystem *fieldSystem);

int TVSegment_LoadMessage_HomeAndManor_NoFurniture(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_HomeAndManor_NoFurniture(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_HomeAndManor(FieldSystem *fieldSystem, u8 furniture);

int TVSegment_LoadMessage_HomeAndManor(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_HomeAndManor(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_BattleTowerMaster(SaveData *saveData, u32 streak, Pokemon *mon, BOOL singles);

int TVSegment_LoadMessage_BattleTowerMaster(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_BattleTowerMaster(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_RecordsPokemonSize(FieldSystem *fieldSystem, u32 newRecord, Pokemon *mon);

#define MM_TO_TENTH_OF_INCH(length) (((length * 1000) / 254 + 5) / 10)

int TVSegment_LoadMessage_PokemonSize(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_PokemonSize(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_RecordsSlotGameMaster(FieldSystem *fieldSystem, u32 startCoins, u32 endCoins, u32 minutes);

int TVSegment_LoadMessage_SlotGameMaster(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_RibbonMaster(SaveData *saveData, Pokemon *mon, u32 monDataParam);

extern const u16 sRibbonMonDataParams[39];

u8 TVSegment_GetPokemonRibbonCount(Pokemon *mon);

int TVSegment_LoadMessage_RibbonMaster(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_TrapBustingMaster(FieldSystem *fieldSystem, u16 trapID, u16 count);

int TVSegment_LoadMessage_TrapBustingMaster(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_FlagCapturingMaster(FieldSystem *fieldSystem, u16 flagCount);

int TVSegment_LoadMessage_FlagCapturingMaster(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_TrapBustingFlagCapturingMaster(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_BattlePointScoringMaster(SaveData *saveData);

int TVSegment_LoadMessage_BattlePointScoringMaster(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_BattlePointScoringMaster(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_GTSMaster(SaveData *saveData);

int TVSegment_LoadMessage_GTSMaster(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_GTSMaster(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_BattleTowerCorner(FieldSystem *fieldSystem, u16 customMessageWord);

int TVSegment_LoadMessage_BattleTowerCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_BattleTowerCorner(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_YourPokemonCorner(FieldSystem *fieldSystem, u16 customMessageWord);

int TVSegment_LoadMessage_YourPokemonCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_YourPokemonCorner(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_ThePoketchWatch(FieldSystem *fieldSystem, u16 customMessageWord);

int TVSegment_LoadMessage_ThePoketchWatch(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_ContestHall(FieldSystem *fieldSystem, u16 customMessageWord);

int TVSegment_LoadMessage_ContestHall(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_ContestHall(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_RightOnPhotoCorner(FieldSystem *fieldSystem, u16 customMessageWord);

int TVSegment_LoadMessage_RightOnPhotoCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_RightOnPhotoCorner(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_StreetCornerPersonalityCheckup(FieldSystem *fieldSystem, u16 pokemonType);

int TVSegment_LoadMessage_StreetCornerPersonalityCheckup(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_ThreeCheersForPoffinCorner(FieldSystem *fieldSystem, u16 customMessageWord);

int TVSegment_LoadMessage_ThreeCheersForPoffinCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_AmitySquareWatch(FieldSystem *fieldSystem, u16 customWordMessage);

int TVSegment_LoadMessage_AmitySquareWatch(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_AmitySquareWatch *amitySquareWatch = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplateTrainerName(template, 0, episode);
    TVSegment_SetTemplatePokemonSpecies(template, 1, amitySquareWatch->unk_00.species, amitySquareWatch->unk_00.gender, amitySquareWatch->unk_00.language, amitySquareWatch->unk_00.metGame);
    StringTemplate_SetNatureName(template, 2, amitySquareWatch->unk_00.nature);
    StringTemplate_SetEasyChatWord(template, 5, amitySquareWatch->customWordMessage);

    switch (amitySquareWatch->unk_00.unk_1F) {
    case 0:
        return TVProgramInterviews_Text_AmitySquareWatch;
    case 2:
        StringTemplate_SetContestAccessoryName(template, 3, amitySquareWatch->unk_00.unk_20);
        return TVProgramInterviews_Text_AmitySquareWatch_FoundAccessory;
    case 1:
        StringTemplate_SetItemName(template, 3, amitySquareWatch->unk_00.unk_22);
        return TVProgramInterviews_Text_AmitySquareWatch_FoundItem;
    }

    return TVProgramInterviews_Text_AmitySquareWatch;
}

void TVSegment_Save_BattleFrontierFrontlineNews_Single(FieldSystem *fieldSystem, u16 customWordMessage);

int TVSegment_LoadMessage_BattleFrontierFrontlineNews_Single(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_BattleFrontierFrontlineNews_Single(FieldSystem *fieldSystem, TVEpisode *episode);

void TVSegment_Save_InYourFaceInterview_Question1(FieldSystem *fieldSystem, u16 customWordMessage);

int TVSegment_LoadMessage_InYourFaceInterview_Question1(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_InYourFaceInterview_Question2(FieldSystem *fieldSystem, u16 customWordMessage);

int TVSegment_LoadMessage_InYourFaceInterview_Question2(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_InYourFaceInterview_Question3(FieldSystem *fieldSystem, u16 customWordMessage);

int TVSegment_LoadMessage_InYourFaceInterview_Question3(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_InYourFaceInterview_Question4(FieldSystem *fieldSystem, u16 customWordMessage);

int TVSegment_LoadMessage_InYourFaceInterview_Question4(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_BattleFrontierFrontlineNews_Multi(FieldSystem *fieldSystem, u16 customWordMessage);

int TVSegment_LoadMessage_BattleFrontierFrontlineNews_Multi(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_BattleFrontierFrontlineNews_Multi(FieldSystem *fieldSystem, TVEpisode *episode);

extern const u8 sGroupRNGEntries[5];

int RecordMixedRNG_CountValidEntries(RecordMixedRNG *rngCollection)
{
    int i, count;

    for (i = 0, count = 0; i < NELEMS(sGroupRNGEntries); i++) {
        if (RecordMixedRNG_IsEntryValid(rngCollection, sGroupRNGEntries[i])) {
            count++;
        }
    }

    return count;
}

int TVSegment_LoadMessage_DiscoveringGroups(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    int i, validEntries, entry;
    enum PokemonType type;
    RecordMixedRNG *rngCollection = SaveData_GetRecordMixedRNG(fieldSystem->saveData);

    validEntries = RecordMixedRNG_CountValidEntries(rngCollection);
    GF_ASSERT(validEntries > 0);

    if (validEntries > 1) {
        validEntries = MTRNG_Next() % validEntries;
    } else {
        validEntries = 0;
    }

    for (i = 0; i < NELEMS(sGroupRNGEntries); i++) {
        if (RecordMixedRNG_IsEntryValid(rngCollection, sGroupRNGEntries[i])) {
            if (validEntries == 0) {
                entry = sGroupRNGEntries[i];
                break;
            } else {
                validEntries--;
            }
        }
    }

    GF_ASSERT(validEntries == 0);

    type = LCRNG_RandMod(NUM_POKEMON_TYPES - 1);

    if (type >= TYPE_MYSTERY) {
        type++;
    }

    StringTemplate_SetUnionGroupName(template, fieldSystem->saveData, entry, 0, 1);
    StringTemplate_SetUnionGroupName(template, fieldSystem->saveData, entry, 1, 0);
    StringTemplate_SetPokemonTypeName(template, 2, type);

    return TVProgramSinnohNow_Text_DiscoveringGroups;
}

BOOL TVSegment_IsEligible_DiscoveringGroups(FieldSystem *fieldSystem, TVEpisode *episode)
{
    RecordMixedRNG *rngCollection = SaveData_GetRecordMixedRNG(fieldSystem->saveData);

    if (RecordMixedRNG_CountValidEntries(rngCollection) != 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

extern u16 sOnTheSpotWeatherLocations[5];

int TVSegment_LoadMessage_OnTheSpotWeather(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    int mapHeaderID = sOnTheSpotWeatherLocations[LCRNG_RandMod(NELEMS(sOnTheSpotWeatherLocations))];
    int weather = FieldSystem_GetWeather(fieldSystem, mapHeaderID);
    StringTemplate_SetLocationName(template, 0, MapHeader_GetMapLabelTextID(mapHeaderID));

    switch (weather) {
    case OVERWORLD_WEATHER_CLEAR:
        switch (LCRNG_RandMod(4)) {
        case 0:
            return TVProgramSinnohNow_Text_OnTheSpotWeather_Clear1;
        case 1:
            return TVProgramSinnohNow_Text_OnTheSpotWeather_Clear2;
        case 2:
            return TVProgramSinnohNow_Text_OnTheSpotWeather_Clear3;
        case 3:
            return TVProgramSinnohNow_Text_OnTheSpotWeather_Clear4;
        }
    case OVERWORLD_WEATHER_CLOUDY:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_Cloudy;
    case OVERWORLD_WEATHER_RAINING:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_Raining;
    case OVERWORLD_WEATHER_HEAVY_RAIN:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_HeavyRain;
    case OVERWORLD_WEATHER_SNOWING:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_Snowing;
    case OVERWORLD_WEATHER_HEAVY_SNOW:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_HeavySnow;
    case OVERWORLD_WEATHER_BLIZZARD:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_Blizzard;
    case OVERWORLD_WEATHER_THUNDERSTORM:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_Thunderstorm;
    case OVERWORLD_WEATHER_HAILING:
        return TVProgramSinnohNow_Text_OnTheSpotWeather_Hailing;
    default:
        GF_ASSERT(FALSE);
    }

    return TVProgramSinnohNow_Text_OnTheSpotWeather_Clear1;
}

BOOL FieldSystem_AlwaysTrue(FieldSystem *fieldSystem, TVEpisode *episode)
{
    return TRUE;
}

// Skips Marts, Gyms and Pokémon Centers
int TVSegment_LoadMessage_YourTownsBestThree(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

int TVSegment_LoadMessage_SwarmNewsFlash(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_SwarmNewsFlash(FieldSystem *fieldSystem, TVEpisode *episode);

// Leftover from DP
BOOL MatchupChannelDummy(FieldSystem *fieldSystem, TVEpisode *episode);

enum BerryLookoutArrival {
    BERRY_LOOKOUT_ARRIVAL_TWINLEAF_TOWN,
    BERRY_LOOKOUT_ARRIVAL_SANDGEM_TOWN,
    BERRY_LOOKOUT_ARRIVAL_FLOAROMA_TOWN,
    BERRY_LOOKOUT_ARRIVAL_SOLACEON_TOWN,
    BERRY_LOOKOUT_ARRIVAL_CELESTIC_TOWN,
    BERRY_LOOKOUT_ARRIVAL_SURVIVAL_AREA,
    BERRY_LOOKOUT_ARRIVAL_RESORT_AREA,
    BERRY_LOOKOUT_ARRIVAL_JUBILIFE_CITY,
    BERRY_LOOKOUT_ARRIVAL_CANALAVE_CITY,
    BERRY_LOOKOUT_ARRIVAL_OREBURGH_CITY,
    BERRY_LOOKOUT_ARRIVAL_ETERNA_CITY,
    BERRY_LOOKOUT_ARRIVAL_HEARTHOME_CITY,
    BERRY_LOOKOUT_ARRIVAL_PASTORIA_CITY,
    BERRY_LOOKOUT_ARRIVAL_VEILSTONE_CITY,
    BERRY_LOOKOUT_ARRIVAL_SUNYSHORE_CITY,
    BERRY_LOOKOUT_ARRIVAL_SNOWPOINT_CITY,
    BERRY_LOOKOUT_ARRIVAL_OUTSIDE_VICTORY_ROAD,
    BERRY_LOOKOUT_ARRIVAL_FIGHT_AREA,
    BERRY_LOOKOUT_ARRIVAL_COUNT
};

// clang-format off
extern const u16 sBerryLookoutArrivalFlags[BERRY_LOOKOUT_ARRIVAL_COUNT];

extern const u16 sBerryLookoutPatchInfo[236];
// clang-format on

int BerryLookout_GetVisitedPatch(FieldSystem *fieldSystem);

int TVSegment_LoadMessage_BerryLookout(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_BerryLookout(FieldSystem *fieldSystem, TVEpisode *episode);

// Leftover from DP
BOOL PokemonResearchCornerDummy(FieldSystem *fieldSystem, TVEpisode *episode);

int TVSegment_LoadMessage_RichBoyNatureCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

int TVSegment_LoadMessage_RoamerNewsFlash(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_RoamerNewsFlash(FieldSystem *fieldSystem, TVEpisode *episode);

int ImageClips_CountDressUpPhotosWithData(ImageClips *imageClips);

int TVSegment_LoadMessage_PokemonPhotoRating(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_PokemonPhotoRating(FieldSystem *fieldSystem, TVEpisode *episode);

int sub_0206EF7C(FieldSystem *fieldSystem, StringTemplate *param1, TVEpisode *episode);

int sub_0206F01C(FieldSystem *fieldSystem, StringTemplate *param1, TVEpisode *episode);

String *sub_0206F0D8(u16 param0, enum HeapID heapID);

BOOL sub_0206F100(FieldSystem *fieldSystem, TVEpisode *episode);

int sub_0206F118(FieldSystem *fieldSystem, StringTemplate *param1, TVEpisode *episode);

int sub_0206F13C(FieldSystem *fieldSystem, StringTemplate *param1, TVEpisode *episode);

int sub_0206F160(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL sub_0206F260(FieldSystem *fieldSystem, TVEpisode *episode);

int sub_0206F278(FieldSystem *fieldSystem, StringTemplate *param1, TVEpisode *episode);

int sub_0206F27C(FieldSystem *fieldSystem, StringTemplate *param1, TVEpisode *episode);

BOOL sub_0206F280(FieldSystem *fieldSystem, TVEpisode *episode);

int sub_0206F29C(FieldSystem *fieldSystem, StringTemplate *param1, TVEpisode *episode);

extern const TVSegment sTrainerSightingsSegments[TV_PROGRAM_TYPE_TRAINER_SIGHTINGS_NUM_SEGMENTS];

extern const TVSegment sRecordsSegments[TV_PROGRAM_TYPE_RECORDS_NUM_SEGMENTS];

extern const TVSegment sInterviewsSegments[TV_PROGRAM_TYPE_INTERVIEWS_NUM_SEGMENTS];

extern const TVSegment sSinnohNowSegments[TV_PROGRAM_TYPE_SINNOH_NOW_NUM_SEGMENTS];

extern const TVSegment sVarietyHourSegments[TV_PROGRAM_TYPE_VARIETY_HOUR_NUM_SEGMENTS];

void sub_0206F2F0(SaveData *saveData);
