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

static int TVInterview_LoadMessage(int param0, FieldSystem *fieldSystem, StringTemplate *template);
static void TVInterview_SaveResponse(FieldSystem *fieldSystem, int segmentID, u16 customMessageWord, u16 unused);
static BOOL TVInterview_IsEligible(FieldSystem *fieldSystem, int param1);

BOOL ScrCmd_CallTVBroadcast(ScriptContext *ctx)
{
    switch (ScriptContext_ReadHalfWord(ctx)) {
    case TV_BROADCAST_CALL_CHECK_STATUS: {
        u16 *statusDestVar = ScriptContext_GetVarPointer(ctx);

        *statusDestVar = TVBroadcast_GetPendingBroadcastType(ctx->fieldSystem);
    } break;
    case TV_BROADCAST_CALL_LOAD_FRAMING_MESSAGE: {
        u16 framingMessageType = ScriptContext_ReadHalfWord(ctx);
        u16 *bankDestVar = ScriptContext_GetVarPointer(ctx);
        u16 *messageDestVar = ScriptContext_GetVarPointer(ctx);

        *bankDestVar = 0x233;
        *messageDestVar = TVBroadcast_GetProgramFramingMessage(ctx->fieldSystem, framingMessageType);
    } break;
    case TV_BROADCAST_CALL_LOAD_SEGMENT: {
        StringTemplate **template = FieldSystem_GetScriptMemberPtr(ctx->fieldSystem, SCRIPT_MANAGER_STR_TEMPLATE);
        u16 segmentID = ScriptContext_GetVar(ctx);
        u16 *bankDestVar = ScriptContext_GetVarPointer(ctx);
        u16 *messageDestVar = ScriptContext_GetVarPointer(ctx);

        TVBroadcast_LoadSegmentMessage(ctx->fieldSystem, *template, segmentID, bankDestVar, messageDestVar);
    } break;
    case TV_BROADCAST_CALL_FINISH_PROGRAM:
        FieldSystem_SetTVProgramFinished(ctx->fieldSystem);
        break;
    case TV_BROADCAST_CALL_LOAD_COMMERCIAL: {
        u16 *bankDestVar = ScriptContext_GetVarPointer(ctx);
        u16 *messageDestVar = ScriptContext_GetVarPointer(ctx);

        *bankDestVar = 0x234;
        *messageDestVar = ov06_022491FC(ctx->fieldSystem);
    } break;
    case TV_BROADCAST_CALL_UNUSED: {
        u16 v10 = ScriptContext_GetVar(ctx);
        u16 v11 = ScriptContext_GetVar(ctx);
        u16 *v12 = ScriptContext_GetVarPointer(ctx);

        *v12 = ov06_02248F70(ctx->fieldSystem, v10, v11);
    } break;
    case TV_BROADCAST_CALL_GET_NEXT_SEGMENT_ID: {
        u16 *segmentDestVar = ScriptContext_GetVarPointer(ctx);
        *segmentDestVar = TVBroadcast_GetNextSegmentID(ctx->fieldSystem);
    } break;
    }

    return FALSE;
}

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
