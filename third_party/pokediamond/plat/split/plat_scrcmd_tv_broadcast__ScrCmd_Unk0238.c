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

BOOL ScrCmd_CheckTVInterviewEligible(ScriptContext *ctx)
{
    u16 segmentID;
    u16 *destVar;

    segmentID = ScriptContext_GetVar(ctx);
    destVar = ScriptContext_GetVarPointer(ctx);
    *destVar = TVInterview_IsEligible(ctx->fieldSystem, segmentID);

    return FALSE;
}

BOOL ScrCmd_27C(ScriptContext *param0)
{
    TVBroadcast *broadcast = SaveData_GetTVBroadcast(param0->fieldSystem->saveData);

    switch (ScriptContext_ReadHalfWord(param0)) {
    case 0: {
        Party *party = SaveData_GetParty(param0->fieldSystem->saveData);
        Pokemon *v2 = Party_GetPokemonBySlotIndex(party, ScriptContext_GetVar(param0));

        sub_0206CF48(broadcast, v2, HEAP_ID_FIELD1);
    } break;
    case 1:
        sub_0206CFB4(broadcast, ScriptContext_GetVar(param0));
        break;
    case 2:
        sub_0206CF9C(broadcast, ScriptContext_GetVar(param0));
        break;
    }

    return FALSE;
}

void TVInterview_SaveResponse(FieldSystem *fieldSystem, int segmentID, u16 customMessageWord, u16 unused)
{
    TVInterview_SaveResponseFunction saveResponseFn = sInterviews[segmentID - 1].saveResponseFn;

    if (saveResponseFn != NULL) {
        saveResponseFn(fieldSystem, customMessageWord);
    }
}

int TVInterview_LoadMessage(int segmentID, FieldSystem *fieldSystem, StringTemplate *template);

BOOL TVInterview_IsEligible(FieldSystem *fieldSystem, int segmentID);

void sub_0204922C(StringTemplate *template, int param1, const u16 *param2, int gender, int language, int param5);

void TVInterview_GetPartyFirstSpeciesName(FieldSystem *fieldSystem, StringTemplate *template);

void sub_02049288(FieldSystem *fieldSystem, StringTemplate *param1);

void sub_020492A0(FieldSystem *fieldSystem, StringTemplate *template);

void sub_020492D4(FieldSystem *fieldSystem, StringTemplate *template);

void sub_02049308(FieldSystem *fieldSystem, StringTemplate *template);

BOOL sub_02049348(FieldSystem *fieldSystem);

BOOL sub_02049358(FieldSystem *fieldSystem);

BOOL sub_02049368(FieldSystem *fieldSystem);

BOOL sub_02049378(FieldSystem *fieldSystem);

BOOL sub_02049388(FieldSystem *fieldSystem);

BOOL sub_02049398(FieldSystem *fieldSystem);

BOOL sub_020493A8(FieldSystem *fieldSystem);

BOOL sub_020493B8(FieldSystem *fieldSystem);

extern const TVInterview sInterviews[TV_PROGRAM_TYPE_INTERVIEWS_NUM_SEGMENTS];

BOOL ScrCmd_GetCurrentSafariGameCaughtNum(ScriptContext *ctx);

BOOL ScrCmd_GetBattleFrontierReporterPosition(ScriptContext *ctx);
