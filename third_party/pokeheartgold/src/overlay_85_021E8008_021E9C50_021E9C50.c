#include "global.h"
#include "sprite_resources_header.h"
#include "field_system_def.h"
#include "overlay_85_ov109_021D5140.h"
#include "unk_0205A44C.h"
#include "save.h"
#include "options.h"
#include "overlay_41_sprite_resource_collection.h"
#include "player_data.h"
#include "msgdata.h"
#include "game_stats.h"
#include "overlay_85_ov109_021D0F70.h"
#include "unk_struct_0209_c194.h"
#include "unk_0205C22C.h"
#include "screen_fade.h"

struct BgConfig;

struct GameStats;

struct JournalEntry;

struct ListMenu2D;

struct MsgData;

struct Options;

struct SaveData;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct PlayerProfile;

struct UnkStruct_0205C22C_t;

struct UnkStruct_ov109_021D0F70_t;

struct Window;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef struct JournalEntry JournalEntry;

void BeginNormalPaletteFade(enum FadeMode mode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID);

enum UnionRoomStatus {
    UR_STATUS_NONE = 0,
    UR_STATUS_DRAWING,
    UR_STATUS_MIXING_RECORDS,
    UR_STATUS_UNK_03,
    UR_STATUS_BUSY,
    UR_STATUS_SHOWING_TRAINER_CASE,
    UR_STATUS_BATTLING,
    UR_STATUS_TRADING,
    UR_STATUS_UNK_08,
    UR_STATUS_UNK_09,
    UR_STATUS_UNK_10,
    UR_STATUS_UNK_11,
    UR_STATUS_UNK_12,
    UR_STATUS_SPIN_TRADING,
};

void ov85_021E943C(void *);

int ov85_021E9C50(UnkStruct_ov109_021D5140 *param0, int param1);

int ov85_021E9C50(UnkStruct_ov109_021D5140 *param0, int param1) {
    sub_0205A904(UR_STATUS_UNK_12);
    BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, (((0) << 10) | ((0) << 5) | (0)), 16, 1, HEAP_ID_102);

    param0->unk_08 = 1;
    param1 = 3;

    ov85_021E943C(param0);
    return param1;
}
