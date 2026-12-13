#include "scrcmd_tv_broadcast.h"

#include <nitro.h>
#include <string.h>

#include "constants/map_object.h"
#include "constants/tv_broadcast.h"
#include "generated/movement_types.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/tv_broadcast.h"
#include "struct_defs/image_clips.h"
#include "struct_defs/struct_0202E7E4.h"
#include "struct_defs/struct_0202E7F0.h"
#include "struct_defs/struct_0202E7FC.h"
#include "struct_defs/struct_0202E808.h"
#include "struct_defs/struct_0202E810.h"
#include "struct_defs/struct_0202E81C.h"
#include "struct_defs/tv_segment_contest_hall_showcased_pokemon.h"

#include "applications/poketch/poketch_system.h"
#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay006/ov6_022465FC.h"
#include "overlay006/tv_commercials.h"
#include "savedata/save_table.h"

#include "field_script_context.h"
#include "game_records.h"
#include "inlines.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "poketch.h"
#include "script_manager.h"
#include "string_gf.h"
#include "string_template.h"
#include "tv_segment.h"
#include "unk_020298BC.h"
#include "unk_0202E2CC.h"
#include "unk_02054884.h"

#include "res/text/bank/tv_reporter_interviews.h"

typedef void (*TVInterview_SaveResponseFunction)(FieldSystem *, u16);
typedef void (*TVInterview_LoadMessageFunction)(FieldSystem *, StringTemplate *);
typedef BOOL (*TVInterview_IsEligibleFunction)(FieldSystem *);

typedef struct TVInterview {
    TVInterview_SaveResponseFunction saveResponseFn;
    TVInterview_LoadMessageFunction loadMessageFn;
    TVInterview_IsEligibleFunction isEligibleFn;
    u32 messageID;
} TVInterview;

int TVInterview_LoadMessage(int param0, FieldSystem *fieldSystem, StringTemplate *template);
void TVInterview_SaveResponse(FieldSystem *fieldSystem, int segmentID, u16 customMessageWord, u16 unused);
BOOL TVInterview_IsEligible(FieldSystem *fieldSystem, int param1);

BOOL ScrCmd_CallTVBroadcast(ScriptContext *ctx);

BOOL ScrCmd_SaveTVSegmentHiddenItem(ScriptContext *ctx);

BOOL ScrCmd_2B8(ScriptContext *param0);

BOOL ScrCmd_SaveTVSegmentPokemonStorageBulletin(ScriptContext *param0);

BOOL ScrCmd_SaveTVSegmentHomeAndManorNoFurniture(ScriptContext *ctx);

BOOL ScrCmd_SaveTVSegmentHomeAndManor(ScriptContext *ctx);

extern const TVInterview sInterviews[TV_PROGRAM_TYPE_INTERVIEWS_NUM_SEGMENTS];

BOOL ScrCmd_CallTVInterview(ScriptContext *ctx);

BOOL ScrCmd_CheckTVInterviewEligible(ScriptContext *ctx);

BOOL ScrCmd_27C(ScriptContext *param0);

void TVInterview_SaveResponse(FieldSystem *fieldSystem, int segmentID, u16 customMessageWord, u16 unused);

int TVInterview_LoadMessage(int segmentID, FieldSystem *fieldSystem, StringTemplate *template);

BOOL TVInterview_IsEligible(FieldSystem *fieldSystem, int segmentID);

void sub_0204922C(StringTemplate *template, int param1, const u16 *param2, int gender, int language, int param5)
{
    String *v0 = String_Init(64, HEAP_ID_FIELD1);

    String_CopyChars(v0, param2);
    StringTemplate_SetString(template, param1, v0, gender, param5, language);
    String_Free(v0);
}

void TVInterview_GetPartyFirstSpeciesName(FieldSystem *fieldSystem, StringTemplate *template)
{
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Pokemon *mon = Party_FindFirstNonEggMon(party);

    StringTemplate_SetSpeciesName(template, 0, Pokemon_GetBoxPokemon(mon));
}

void sub_02049288(FieldSystem *fieldSystem, StringTemplate *param1)
{
    int v0 = PoketchSystem_CurrentAppID(fieldSystem->unk_04->poketchSys);
    StringTemplate_SetPoketchAppName(param1, 0, v0);
}

void sub_020492A0(FieldSystem *fieldSystem, StringTemplate *template)
{
    charcode_t name[MON_NAME_LEN + 1];
    TVBroadcast *broadcast = SaveData_GetTVBroadcast(fieldSystem->saveData);
    UnkStruct_0202E7E4 *v2 = sub_0202E7E4(broadcast);

    MessageLoader_GetSpeciesName(v2->species, HEAP_ID_FIELD1, name);
    sub_0204922C(template, 0, name, GENDER_MALE, GAME_LANGUAGE, 1);
}

void sub_020492D4(FieldSystem *fieldSystem, StringTemplate *template);

void sub_02049308(FieldSystem *fieldSystem, StringTemplate *template);

BOOL sub_02049348(FieldSystem *fieldSystem)
{
    UnkStruct_0202E7FC *v0 = sub_0202E7FC(SaveData_GetTVBroadcast(fieldSystem->saveData));
    return v0->unk_00;
}

BOOL sub_02049358(FieldSystem *fieldSystem)
{
    Poketch *poketch = SaveData_GetPoketch(fieldSystem->saveData);
    return Poketch_IsEnabled(poketch);
}

BOOL sub_02049368(FieldSystem *fieldSystem)
{
    TVSegment_ContestHall_ShowcasedPokemon *v0 = TVBroadcast_GetShowcasedPokemon(SaveData_GetTVBroadcast(fieldSystem->saveData));
    return v0->unk_00;
}

BOOL sub_02049378(FieldSystem *fieldSystem)
{
    ImageClips *imageClips = SaveData_GetImageClips(fieldSystem->saveData);
    return ImageClips_DressUpPhotoHasData(imageClips, 0);
}

BOOL sub_02049388(FieldSystem *fieldSystem)
{
    UnkStruct_0202E7F0 *v0 = sub_0202E7F0(SaveData_GetTVBroadcast(fieldSystem->saveData));
    return v0->unk_00;
}

BOOL sub_02049398(FieldSystem *fieldSystem)
{
    UnkStruct_0202E7E4 *v0 = sub_0202E7E4(SaveData_GetTVBroadcast(fieldSystem->saveData));
    return v0->unk_00;
}

BOOL sub_020493A8(FieldSystem *fieldSystem);

BOOL sub_020493B8(FieldSystem *fieldSystem);

extern const TVInterview sInterviews[TV_PROGRAM_TYPE_INTERVIEWS_NUM_SEGMENTS];

BOOL ScrCmd_GetCurrentSafariGameCaughtNum(ScriptContext *ctx);

BOOL ScrCmd_GetBattleFrontierReporterPosition(ScriptContext *ctx);
