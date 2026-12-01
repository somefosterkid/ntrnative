#include "global.h"
#include "overlay_80_frontier_anim.h"

#include "frontier_launch.h"
#include "overlay_80_field_frontier_dto.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "constants/heap.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"
#include "overlay_manager.h"
#include "bag_cursor.h"

struct OverlayManager;

struct OverlayManagerTemplate;

struct BagCursor;

struct BattleFrontier;

struct BgConfig;

struct FieldFrontierDTO;


struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct JournalEntry;

struct ListMenu2D;

struct MsgData;

struct NamingScreenArgs;

struct Options;

struct SaveData;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct UnkStruct_ov63_0222D77C_t;

struct Window;

typedef struct BattleFrontier BattleFrontier;

typedef struct ListMenu2D ListMenu2D;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);

enum NamingScreenType {
    NAMING_SCREEN_TYPE_PLAYER,
    NAMING_SCREEN_TYPE_POKEMON,
    NAMING_SCREEN_TYPE_BOX,
    NAMING_SCREEN_TYPE_RIVAL,
    NAMING_SCREEN_TYPE_UNK4,
    NAMING_SCREEN_TYPE_GROUP,
    NAMING_SCREEN_TYPE_SHAYMIN_TABLET,
    NAMING_SCREEN_TYPE_PAL_PAD,
};

typedef struct NamingScreenArgs NamingScreenArgs;

extern const OverlayManagerTemplate gOverlayTemplate_NamingScreen;

NamingScreenArgs *NamingScreen_CreateArgs(enum HeapID heapID, int, int param, int maxLen, Options *options, void *);

typedef struct UnkStruct_ov63_0222D77C_t UnkStruct_ov63_0222D77C;

typedef struct JournalEntry JournalEntry;


typedef void (*BattleFrontierSubAppCallback)(void *);


void Frontier_LaunchApplication(BattleFrontier *frontier, const OverlayManagerTemplate *appTemplate, void *appArgs, BOOL freeArgsAfter, BattleFrontierSubAppCallback finishCallback);

void ov80_0222CB94(void *namingScreenArgs);

void ov80_0222C7B0(s16 localID, UnkStruct_ov104_0223C634 *object, const FrontierAnimCmd *animCmd, UnkStruct_ov63_0222D77C *param3, u8 *movementCount, enum HeapID heapID);

BOOL FrtCmd_052(FrontierScriptContext *ctx, s32 arg1);

BOOL FrtCmd_052(FrontierScriptContext *ctx, s32 arg1) {
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    void *namingScreenArgs = NamingScreen_CreateArgs(HEAP_ID_FIELD2, NAMING_SCREEN_TYPE_PLAYER, 0, 8, (void *)fieldData->options, NAMING_SCREEN_TYPE_PLAYER);

    Frontier_LaunchApplication(ctx->frontierSystem->frontier, &gOverlayTemplate_NamingScreen, namingScreenArgs, 0, ov80_0222CB94);

    return 1;
}
