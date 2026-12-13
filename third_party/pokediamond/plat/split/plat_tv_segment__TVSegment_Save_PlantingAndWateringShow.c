#include "pch/global_pch.h"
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

/* D/P-only Records segment: a perfect berry harvest (yield rating 5); Platinum dropped it */
#define TV_PROGRAM_SEGMENT_PERFECT_BERRY_HARVEST_DP 6

void sub_02060D74(FieldSystem *fieldSystem, int programTypeID, int segmentID, const void *segment);
void TVSegment_SetTemplateTrainerName(StringTemplate *template, int idx, const TVEpisode *episode);

void sub_02060D74(FieldSystem *fieldSystem, int programTypeID, int segmentID, const void *segment);

void TVSegment_Save_PlantingAndWateringShow(FieldSystem *fieldSystem, u16 berryItemID, u8 yieldRating, u16 yieldAmount)
{
    TVSegmentData segments;
    TVSegment_PlantingAndWateringShow *plantingAndWateringShow = &segments.plantingAndWateringShow;

    plantingAndWateringShow->berryItemID = berryItemID;
    plantingAndWateringShow->yieldRating = yieldRating;
    plantingAndWateringShow->yieldAmount = yieldAmount;

    if (yieldRating == 5) {
        sub_02060D74(fieldSystem, TV_PROGRAM_TYPE_RECORDS, TV_PROGRAM_SEGMENT_PERFECT_BERRY_HARVEST_DP, plantingAndWateringShow);
    } else if (yieldRating == 4) {
        sub_02060D74(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_PLANTING_AND_WATERING_SHOW, plantingAndWateringShow);
    } else if (yieldRating == 0) {
        sub_02060D74(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_PLANTING_AND_WATERING_SHOW_NO_BERRIES, plantingAndWateringShow);
    }
}

int sub_02061750(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);
