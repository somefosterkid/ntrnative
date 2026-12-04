#include "global.h"
#include "sprite_resources_header.h"
#include "field_system_def.h"
#include "overlay_85_ov109_021D5140.h"
#include "save.h"
#include "options.h"
#include "overlay_41_sprite_resource_collection.h"
#include "player_data.h"
#include "msgdata.h"
#include "game_stats.h"
#include "overlay_85_ov109_021D0F70.h"
#include "unk_struct_0209_c194.h"
#include "unk_02037C94.h"
#include "unk_020379A0.h"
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

void ov85_021E943C(void *);

int ov85_021E9AB0(UnkStruct_ov109_021D5140 *param0, int param1);

int ov85_021E9AB0(UnkStruct_ov109_021D5140 *param0, int param1) {
    if (sub_02037B38(202)) {
        sub_020398D4(0, 0);
        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, (((0) << 10) | ((0) << 5) | (0)), 16, 1, HEAP_ID_102);
        param1 = 3;
    }

    ov85_021E943C(param0);
    return param1;
}
