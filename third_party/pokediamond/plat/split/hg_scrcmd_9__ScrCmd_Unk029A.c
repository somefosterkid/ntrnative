#include "scrcmd_9.h"

#include "global.h"

#include "assert.h"
#include "error_handling.h"
#include "field_system.h"
#include "filesystem.h"
#include "frontier_data.h"
#include "game_stats.h"
#include "heap.h"
#include "launch_application.h"
#include "math_util.h"
#include "message_format.h"
#include "msgdata.h"
#include "party.h"
#include "player_avatar.h"
#include "player_data.h"
#include "pm_string.h"
#include "pokedex.h"
#include "pokemon.h"
#include "save_local_field_data.h"
#include "save_vars_flags.h"
#include "scrcmd.h"
#include "script.h"
#include "script_manager.h"
#include "sys_flags.h"
#include "sys_vars.h"
#include "unk_0202D230.h"
#include "unk_02030A98.h"
#include "unk_02035900.h"
#include "unk_020379A0.h"
#include "unk_0204A3F4.h"
#include "unk_0204B538.h"
#include "unk_02066EDC.h"
#include "unk_02096910.h"

static BOOL sub_0204A1E8(ScriptContext *ctx);
static u32 FrontierFieldSystem_0204A2A8(FrontierFieldSystem *frontierFsys, u8 a1);

extern const u16 StatTrainerOverworlds[5];

BOOL ScrCmd_410(ScriptContext *ctx);

BOOL ScrCmd_409(ScriptContext *ctx);

BOOL ScrCmd_411(ScriptContext *ctx);

BOOL ScrCmd_412(ScriptContext *ctx);

BOOL ScrCmd_413(ScriptContext *ctx);

BOOL ScrCmd_414(ScriptContext *ctx);

BOOL ScrCmd_415(ScriptContext *ctx);

BOOL ScrCmd_416(ScriptContext *ctx);

BOOL ScrCmd_417(ScriptContext *ctx);

BOOL sub_0204A1E8(ScriptContext *ctx);

BOOL ScrCmd_418(ScriptContext *ctx);

BOOL ScrCmd_419(ScriptContext *ctx);

u32 FrontierFieldSystem_0204A2A8(FrontierFieldSystem *frontierFsys, u8 a1);

BOOL ScrCmd_554(ScriptContext *ctx);

BOOL ScrCmd_555(ScriptContext *ctx);

BOOL ScrCmd_556(ScriptContext *ctx);

BOOL ScrCmd_CheckBattlePoints(ScriptContext *ctx) {
    SaveData *saveData = ctx->fieldSystem->saveData;
    u16 unk = ScriptGetVar(ctx);
    u16 *unkPtr = ScriptGetVarPointer(ctx);
    if (FrontierData_BattlePointAction(Save_FrontierData_Get(saveData), 0, 0) < unk) {
        *unkPtr = FALSE;
    } else {
        *unkPtr = TRUE;
    }
    return FALSE;
}
