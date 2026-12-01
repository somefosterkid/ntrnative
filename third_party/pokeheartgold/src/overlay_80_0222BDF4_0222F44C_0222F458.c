#include "global.h"

#include "frontier_launch.h"
#include "overlay_80_field_frontier_dto.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "msgdata.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"
#include "bag_cursor.h"

struct BagCursor;

struct BattleFrontier;

struct BgConfig;

struct FrontierMenuManager;

struct FrontierMessageOptions;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct JournalEntry;

struct ListMenu2D;

struct MessageBank;

struct Options;

struct SaveData;

struct String;

struct MessageFormat;

typedef struct BattleFrontier BattleFrontier;

typedef struct MessageBank MessageBank;

struct MsgData;

void DestroyMsgData(struct MsgData *loader);

typedef struct ListMenu2D ListMenu2D;

typedef struct FrontierMessageOptions FrontierMessageOptions;

void ov80_0222E268(FrontierScriptManager *scriptMan, const struct MsgData *msgLoader, u32 messageID, u8 canSpeedUp, FrontierMessageOptions *msgOptions);

void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);

typedef struct JournalEntry JournalEntry;


Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);

void ov80_0222E3B8(FrontierScriptManager *scriptMan, u8 renderDelay, u16 sentenceType, u16 sentenceID, u16 word1, s16 word2, u8 canSpeedUp);

BOOL ov80_0222F4D0(FrontierScriptContext *ctx);

void ov80_0222F458(FrontierScriptContext *ctx, u16 *args, u32 bankID);

void ov80_0222F458(FrontierScriptContext *ctx, u16 *args, u32 bankID) {
    struct MsgData *msgLoader;
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);

    if (args[0] == 0xFFFF) {
        msgLoader = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, (enum NarcId)27, bankID, HEAP_ID_FIELD3);

        ov80_0222E268(ctx->frontierSystem, msgLoader, args[1], 1, 0L);
        DestroyMsgData(msgLoader);
    } else {
        u8 frameDelay = Options_GetTextFrameDelay(Save_PlayerData_GetOptionsAddr(fieldData->saveData));
        ov80_0222E3B8(ctx->frontierSystem, frameDelay, args[0], args[1], args[2], args[3], 1);
    }

    FrontierScriptContext_Pause(ctx, ov80_0222F4D0);
}
