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

void TVSegment_Save_CatchThatPokemonShow(FieldSystem *fieldSystem, const CaptureAttempt *captureAttempt, int resultMask)
{
    TVSegmentData segments;
    TVSegment_CatchThatPokemonShow *catchThatPokemonShow = &segments.catchThatPokemonShow;

    *catchThatPokemonShow = *captureAttempt;
    catchThatPokemonShow->resultMask = resultMask;

    if (catchThatPokemonShow->ballsThrown == 0) {
        return;
    }

    if (catchThatPokemonShow->ballsThrown > 999) {
        catchThatPokemonShow->ballsThrown = 999;
    }

    switch (resultMask) {
    case BATTLE_RESULT_CAPTURED_MON:
        FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_CATCH_THAT_POKEMON_SHOW_SUCCESS, catchThatPokemonShow);
        break;
    case BATTLE_RESULT_WIN:
    case BATTLE_RESULT_PLAYER_FLED:
    case BATTLE_RESULT_ENEMY_FLED:
        if (catchThatPokemonShow->ballsThrown > 2) {
            FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_CATCH_THAT_POKEMON_SHOW_FAILURE, catchThatPokemonShow);
        }
        break;
    }
}

int TVSegment_LoadMessage_CatchThatPokemonShow_Success(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_CatchThatPokemonShow *catchThatPokemonShow = TVEpisode_GetSegment(episode);

    if (catchThatPokemonShow->hasNickname) {
        TVSegment_SetTemplateTrainerName(template, 0, episode);
        TVSegment_SetTemplatePokemonSpecies(template, 1, catchThatPokemonShow->species, catchThatPokemonShow->gender, catchThatPokemonShow->language, catchThatPokemonShow->metGame);
        StringTemplate_SetItemName(template, 2, catchThatPokemonShow->pokeballItemID);
        StringTemplate_SetNumber(template, 3, catchThatPokemonShow->ballsThrown, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
        TVSegment_SetTemplate(template, 4, catchThatPokemonShow->nickname, catchThatPokemonShow->gender, catchThatPokemonShow->language, 1);
        return TVProgramTrainerSightings_Text_CatchThatPokemonShow_Nicknamed;
    } else {
        TVSegment_SetTemplateTrainerName(template, 0, episode);
        TVSegment_SetTemplatePokemonSpecies(template, 1, catchThatPokemonShow->species, catchThatPokemonShow->gender, catchThatPokemonShow->language, catchThatPokemonShow->metGame);
        StringTemplate_SetItemName(template, 2, catchThatPokemonShow->pokeballItemID);
        StringTemplate_SetNumber(template, 3, catchThatPokemonShow->ballsThrown, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
        return TVProgramTrainerSightings_Text_CatchThatPokemonShow_NotNicknamed;
    }
}

int TVSegment_LoadMessage_CatchThatPokemonShow_Failure(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_CatchThatPokemonShow *catchThatPokemonShow = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplateTrainerName(template, 0, episode);
    StringTemplate_SetNumber(template, 1, catchThatPokemonShow->ballsThrown, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);

    if (catchThatPokemonShow->resultMask == BATTLE_RESULT_WIN) {
        return TVProgramTrainerSightings_Text_CatchThatPokemonShow_Fainted;
    } else {
        return TVProgramTrainerSightings_Text_CatchThatPokemonShow_RanAway;
    }
}

BOOL TVSegment_IsEligible_CatchThatPokemonShow_Success(FieldSystem *fieldSystem, TVEpisode *episode)
{
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    TVSegment_CatchThatPokemonShow *catchThatPokemonShow = TVEpisode_GetSegment(episode);

    return Pokedex_HasSeenSpecies(pokedex, catchThatPokemonShow->species);
}

void TVSegment_Save_WhatsFishing(FieldSystem *fieldSystem, BOOL caughtFish, u16 fishingRodItemID, Pokemon *mon)
{
    TVSegmentData segments;
    TVSegment_WhatsFishing *whatsFishing = &segments.whatsFishing;

    if (caughtFish) {
        TVSegment_CopyPokemonValues(mon, &whatsFishing->species, &whatsFishing->gender, &whatsFishing->language, &whatsFishing->metGame);
    }

    whatsFishing->fishingRodItemID = fishingRodItemID;
    whatsFishing->caughtFish = caughtFish;

    FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_WHATS_FISHING, whatsFishing);
}

int TVSegment_LoadMessage_WhatsFishing(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_WhatsFishing *whatsFishing = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplateTrainerName(template, 0, episode);

    if (whatsFishing->caughtFish) {
        StringTemplate_SetItemName(template, 1, whatsFishing->fishingRodItemID);
        TVSegment_SetTemplatePokemonSpecies(template, 2, whatsFishing->species, whatsFishing->gender, whatsFishing->language, whatsFishing->metGame);
        return TVProgramTrainerSightings_Text_WhatsFishing_Success;
    } else {
        return TVProgramTrainerSightings_Text_WhatsFishing_Failure;
    }
}

BOOL TVSegment_IsEligible_WhatsFishing(FieldSystem *fieldSystem, TVEpisode *episode)
{
    TVSegment_WhatsFishing *whatsFishing = TVEpisode_GetSegment(episode);

    if (whatsFishing->caughtFish == FALSE) {
        return TRUE;
    }

    return Pokedex_HasSeenSpecies(SaveData_GetPokedex(fieldSystem->saveData), whatsFishing->species);
}

void TVSegment_Save_LoveThatGroupCorner(FieldSystem *fieldSystem, int segmentID)
{
    TVSegmentData segments;
    TVSegment_LoveThatGroupCorner *loveThatGroupCorner = &segments.loveThatGroupCorner;
    RecordMixedRNG *rngCollection = SaveData_GetRecordMixedRNG(fieldSystem->saveData);

    GF_ASSERT(sizeof(TVSegmentData) == TV_EPISODE_SEGMENT_SIZE);
    MI_CpuClearFast(&segments, TV_EPISODE_SEGMENT_SIZE);

    CharCode_CopyNumChars(loveThatGroupCorner->groupName, RecordMixedRNG_GetEntryName(rngCollection, RECORD_MIXED_RNG_PLAYER_OVERRIDE, RECORD_MIXED_RNG_GROUP_NAME), TEMPLATE_NAME_SIZE);
    FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, segmentID, loveThatGroupCorner);
}

void TVSegment_Save_LoveThatGroupCorner_NewGroup(FieldSystem *fieldSystem)
{
    TVSegment_Save_LoveThatGroupCorner(fieldSystem, TV_PROGRAM_SEGMENT_LOVE_THAT_GROUP_CORNER_NEW_GROUP);
}

void TVSegment_Save_LoveThatGroupCorner_SwitchGroup(FieldSystem *fieldSystem)
{
    TVSegment_Save_LoveThatGroupCorner(fieldSystem, TV_PROGRAM_SEGMENT_LOVE_THAT_GROUP_CORNER_SWITCH_GROUP);
}

int TVSegment_LoadMessage_LoveThatGroupCorner_SwitchGroup(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_LoveThatGroupCorner *loveThatGroupCorner = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplate(template, 1, loveThatGroupCorner->groupName, GENDER_MALE, TVEpisode_GetLanguage(episode), 1);
    TVSegment_SetTemplateTrainerName(template, 0, episode);

    return TVProgramTrainerSightings_Text_LoveThatGroupCorner_SwitchGroup;
}

int TVSegment_LoadMessage_LoveThatGroupCorner_NewGroup(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_LoveThatGroupCorner *loveThatGroupCorner = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplate(template, 1, loveThatGroupCorner->groupName, GENDER_MALE, TVEpisode_GetLanguage(episode), 1);
    TVSegment_SetTemplateTrainerName(template, 0, episode);

    return TVProgramTrainerSightings_Text_LoveThatGroupCorner_NewGroup;
}

void TVSegment_Save_HiddenItemBreakingNews(FieldSystem *fieldSystem, u16 item)
{
    TVSegmentData segments;
    TVSegment_HiddenItemBreakingNews *hiddenItemBreakingNews = &segments.hiddenItemBreakingNews;

    hiddenItemBreakingNews->item = item;
    hiddenItemBreakingNews->location = MapHeader_GetMapLabelTextID(fieldSystem->location->mapHeaderID);

    FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_HIDDEN_ITEM_BREAKING_NEWS, hiddenItemBreakingNews);
}

int TVSegment_LoadMessage_HiddenItemBreakingNews(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_HiddenItemBreakingNews *hiddenItemBreakingNews = TVEpisode_GetSegment(episode);

    StringTemplate_SetLocationName(template, 0, hiddenItemBreakingNews->location);
    TVSegment_SetTemplateTrainerName(template, 1, episode);
    StringTemplate_SetItemName(template, 2, hiddenItemBreakingNews->item);

    return TVProgramTrainerSightings_Text_HiddenItemBreakingNews;
}

void TVSegment_Save_SinnohShoppingChampCorner(SaveData *saveData, u16 item, u8 amount);

int TVSegment_LoadMessage_SinnohShoppingChampCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

void TVSegment_Save_HappyHappyEggClub(FieldSystem *fieldSystem, Pokemon *mon)
{
    TVSegmentData segments;
    TVSegment_HappyHappyEggClub *happyHappyEggClub = &segments.happyHappyEggClub;

    TVSegment_CopyPokemonValues(mon, &happyHappyEggClub->species, &happyHappyEggClub->gender, &happyHappyEggClub->language, &happyHappyEggClub->metGame);
    happyHappyEggClub->location = MapHeader_GetMapLabelTextID(fieldSystem->location->mapHeaderID);
    FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_HAPPY_HAPPY_EGG_CLUB, happyHappyEggClub);
}

int TVSegment_LoadMessage_HappyHappyEggClub(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_HappyHappyEggClub *happyHappyEggClub = TVEpisode_GetSegment(episode);

    StringTemplate_SetLocationName(template, 1, happyHappyEggClub->location);
    TVSegment_SetTemplateTrainerName(template, 0, episode);
    TVSegment_SetTemplatePokemonSpecies(template, 2, happyHappyEggClub->species, happyHappyEggClub->gender, happyHappyEggClub->language, happyHappyEggClub->metGame);

    return TVProgramTrainerSightings_Text_HappyHappyEggClub;
}

BOOL TVSegment_IsEligible_HappyHappyEggClub(FieldSystem *fieldSystem, TVEpisode *episode)
{
    TVSegment_HappyHappyEggClub *happyHappyEggClub = TVEpisode_GetSegment(episode);
    return Pokedex_HasSeenSpecies(SaveData_GetPokedex(fieldSystem->saveData), happyHappyEggClub->species);
}

void TVSegment_Save_RateThatNameChange(FieldSystem *fieldSystem, Pokemon *mon)
{
    TVSegmentData segments;
    TVSegment_RateThatNameChange *rateThatNameChange = &segments.rateThatNameChange;

    TVSegment_CopyPokemonValues(mon, &rateThatNameChange->species, &rateThatNameChange->gender, &rateThatNameChange->language, &rateThatNameChange->metGame);
    TVSegment_GetPokemonNickname(HEAP_ID_FIELD1, rateThatNameChange->nickname, mon);
    FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_RATE_THAT_NAME_CHANGE, rateThatNameChange);
}

int TVSegment_LoadMessage_RateThatNameChange(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_RateThatNameChange *rateThatNameChange = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplateTrainerName(template, 0, episode);
    TVSegment_SetTemplatePokemonSpecies(template, 1, rateThatNameChange->species, rateThatNameChange->gender, rateThatNameChange->language, rateThatNameChange->metGame);
    TVSegment_SetTemplate(template, 2, rateThatNameChange->nickname, rateThatNameChange->gender, rateThatNameChange->language, 1);

    return TVProgramTrainerSightings_Text_RateThatNameChange_MoreAttractive + LCRNG_RandMod(5);
}

BOOL TVSegment_IsEligible_RateThatNameChange(FieldSystem *fieldSystem, TVEpisode *episode)
{
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    TVSegment_RateThatNameChange *rateThatNameChange = TVEpisode_GetSegment(episode);

    return Pokedex_HasSeenSpecies(pokedex, rateThatNameChange->species);
}

void TVSegment_Save_UndergroundTreasuresCorner(FieldSystem *fieldSystem, int item, int amount)
{
    TVSegmentData segments;
    TVSegment_UndergroundTreasuresCorner *undergroundTreasuresCorner = &segments.undergroundTreasuresCorner;

    undergroundTreasuresCorner->item = item;
    undergroundTreasuresCorner->amount = amount;

    FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_UNDERGROUND_TREASURES_CORNER, undergroundTreasuresCorner);
}

int TVSegment_LoadMessage_UndergroundTreasuresCorner(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_UndergroundTreasuresCorner *undergroundTreasuresCorner = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplateTrainerName(template, 0, episode);
    StringTemplate_SetUndergroundItemName(template, 1, undergroundTreasuresCorner->item);
    StringTemplate_SetNumber(template, 2, undergroundTreasuresCorner->amount, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);

    return TVProgramTrainerSightings_Text_UndergroundTreasuresCorner;
}

void TVSegment_Save_SafariGameSpecialNewsBulletin(FieldSystem *fieldSystem)
{
    TVSegmentData segments;
    TVSegment_SafariGameSpecialNewsBulletin *safariGameSpecialNewsBulletin = &segments.safariGameSpecialNewsBulletin;
    TVBroadcast *broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);
    UnkStruct_0202E808 *safariGame = TVBroadcast_GetSafariGameData(broadcast);

    if (safariGame->numPokemonCaught == 0) {
        return;
    }

    safariGameSpecialNewsBulletin->species = safariGame->species;
    safariGameSpecialNewsBulletin->gender = safariGame->gender;
    safariGameSpecialNewsBulletin->language = safariGame->language;
    safariGameSpecialNewsBulletin->metGame = safariGame->metGame;
    safariGameSpecialNewsBulletin->numPokemonCaught = safariGame->numPokemonCaught;

    FieldSystem_SaveTVSegment(fieldSystem, TV_PROGRAM_TYPE_TRAINER_SIGHTINGS, TV_PROGRAM_SEGMENT_SAFAR_GAME_SPECIAL_NEWS_BULLETIN, safariGameSpecialNewsBulletin);
}

int TVSegment_LoadMessage_SafariGameSpecialNewsBulletin(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode)
{
    TVSegment_SafariGameSpecialNewsBulletin *safariGameSpecialNewsBulletin = TVEpisode_GetSegment(episode);

    TVSegment_SetTemplateTrainerName(template, 0, episode);
    TVSegment_SetTemplatePokemonSpecies(template, 1, safariGameSpecialNewsBulletin->species, safariGameSpecialNewsBulletin->gender, safariGameSpecialNewsBulletin->language, safariGameSpecialNewsBulletin->metGame);
    StringTemplate_SetNumber(template, 2, safariGameSpecialNewsBulletin->numPokemonCaught, 2, PADDING_MODE_NONE, CHARSET_MODE_EN);

    return TVProgramTrainerSightings_Text_SafariGameSpecialNewsBulletin;
}

BOOL TVSegment_IsEligible_SafariGameSpecialNewsBulletin(FieldSystem *fieldSystem, TVEpisode *episode)
{
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    TVSegment_SafariGameSpecialNewsBulletin *safariGameSpecialNewsBulletin = TVEpisode_GetSegment(episode);

    return Pokedex_HasSeenSpecies(pokedex, safariGameSpecialNewsBulletin->species);
}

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

int TVSegment_LoadMessage_AmitySquareWatch(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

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

int RecordMixedRNG_CountValidEntries(RecordMixedRNG *rngCollection);

int TVSegment_LoadMessage_DiscoveringGroups(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL TVSegment_IsEligible_DiscoveringGroups(FieldSystem *fieldSystem, TVEpisode *episode);

extern u16 sOnTheSpotWeatherLocations[5];

int TVSegment_LoadMessage_OnTheSpotWeather(FieldSystem *fieldSystem, StringTemplate *template, TVEpisode *episode);

BOOL FieldSystem_AlwaysTrue(FieldSystem *fieldSystem, TVEpisode *episode);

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
