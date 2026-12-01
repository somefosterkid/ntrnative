#include "global.h"
#include "overlay_80_frontier_anim.h"

#include "frontier_launch.h"
#include "overlay_80_field_frontier_dto.h"
#include "overlay_80_unk_struct_ov104_0223_c634.h"
#include "sys_task.h"
#include "overlay_12_field_battle_dto.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "pm_string.h"
#include "save.h"
#include "options.h"
#include "overlay_45_unk_struct_ov66_02234798.h"
#include "bag_types_def.h"
#include "constants/battle.h"
#include "frontier/frontier_script_manager.h"
#include "sav_chatot.h"
#include "frontier/frontier_menu_manager.h"
#include "overlay_manager.h"
#include "pokedex.h"
#include "game_stats.h"
#include "save_palpad.h"

struct OverlayManager;

struct OverlayManagerTemplate;

struct Bag;

struct BagCursor;

struct BattleFrontier;

struct BattleRecords;

struct BgConfig;

struct CaptureAttempt;

struct SOUND_CHATOT;

struct MailMessage;

struct FieldBattleDTO;

struct FieldFrontierDTO;



struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct GameStats;

struct JournalEntry;

struct Menu;

struct MsgData;

struct Options;

struct PCBoxes;

struct SavePalPad;

struct Party;

struct Pokedex;

struct Poketch;

struct SaveData;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct Trainer;

struct TrainerData;

struct PlayerProfile;

struct UnkStruct_ov63_0222BB38_t;

struct UnkStruct_ov63_0222BEC0_t;

struct UnkStruct_ov63_0222D77C_t;

struct WiFiHistory;

struct Window;

typedef struct BattleFrontier BattleFrontier;

typedef u16 charcode_t;

typedef struct Menu Menu;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef struct PCBoxes PCBoxes;

typedef BOOL (*OverlayFunc)(OverlayManager *appMan, int *state);

typedef struct UnkStruct_ov63_0222BB38_t UnkStruct_ov63_0222BB38;

typedef struct {
    const UnkStruct_ov63_0222BEC0 *unk_00;
    UnkStruct_ov63_0222BB38 *unk_04;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u16 unk_10;
    u8 unk_12;
    u8 unk_13;
} UnkStruct_ov63_0222CE44;

typedef struct UnkStruct_ov63_0222D77C_t UnkStruct_ov63_0222D77C;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02[7];
} UnkStruct_ov104_0223D8F0;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    s16 unk_06;
    s16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
    u8 unk_0C;
    UnkStruct_ov104_0223D8F0 unk_0E;
} UnkStruct_ov104_0223D570;

enum BattleBackground {
    BACKGROUND_PLAIN = 0,
    BACKGROUND_WATER,
    BACKGROUND_CITY,
    BACKGROUND_FOREST,
    BACKGROUND_MOUNTAIN,
    BACKGROUND_SNOW,
    BACKGROUND_INDOORS_1,
    BACKGROUND_INDOORS_2,
    BACKGROUND_INDOORS_3,
    BACKGROUND_CAVE_1,
    BACKGROUND_CAVE_2,
    BACKGROUND_CAVE_3,
    BACKGROUND_AARON,
    BACKGROUND_BERTHA,
    BACKGROUND_FLINT,
    BACKGROUND_LUCIAN,
    BACKGROUND_CYNTHIA,
    BACKGROUND_DISTORTION_WORLD,
    BACKGROUND_BATTLE_TOWER,
    BACKGROUND_BATTLE_FACTORY,
    BACKGROUND_BATTLE_ARCADE,
    BACKGROUND_BATTLE_CASTLE,
    BACKGROUND_BATTLE_HALL,
};

typedef struct WiFiHistory WiFiHistory;



typedef struct JournalEntry JournalEntry;

typedef struct Poketch Poketch;

enum TimeOfDay {
    TIMEOFDAY_MORNING = 0,
    TIMEOFDAY_DAY = 1,
    TIMEOFDAY_TWILIGHT = 2,
    TIMEOFDAY_NIGHT = 3,
    TIMEOFDAY_LATE_NIGHT = 4,
};

typedef struct BattleRecords {
    int totalTurns;
    int totalFainted;
    int totalDamage;
} BattleRecords;

typedef struct CaptureAttempt CaptureAttempt;


typedef void (*BattleFrontierSubAppCallback)(void *);


void Frontier_LaunchApplication(BattleFrontier *frontier, const OverlayManagerTemplate *appTemplate, void *appArgs, BOOL freeArgsAfter, BattleFrontierSubAppCallback finishCallback);

enum SoundScene {
    SOUND_SCENE_NONE = 0,
    SOUND_SCENE_TITLE_SCREEN,
    SOUND_SCENE_2,
    SOUND_SCENE_3,
    SOUND_SCENE_FIELD,
    SOUND_SCENE_BATTLE,
    SOUND_SCENE_CONTEST,
    SOUND_SCENE_7,
    SOUND_SCENE_8,
    SOUND_SCENE_9,
    SOUND_SCENE_10,
    SOUND_SCENE_11,
    SOUND_SCENE_12,
    SOUND_SCENE_13,
    SOUND_SCENE_14,
    SOUND_SCENE_15,
    SOUND_SCENE_16,
    SOUND_SCENE_17,
    SOUND_SCENE_18,
    SOUND_SCENE_19,
    SOUND_SCENE_20,
    SOUND_SCENE_21,
    SOUND_SCENE_VILLA_MUSIC_BOX,
    SOUND_SCENE_23,
    SOUND_SCENE_24,
    SOUND_SCENE_25,
    SOUND_SCENE_26,
    SOUND_SCENE_27,
    SOUND_SCENE_28,
    SOUND_SCENE_29,
    SOUND_SCENE_30,
    SOUND_SCENE_31,
    SOUND_SCENE_32,
    SOUND_SCENE_33,
    SOUND_SCENE_34,
    SOUND_SCENE_35,
    SOUND_SCENE_36,
    SOUND_SCENE_37,
    SOUND_SCENE_38,
    SOUND_SCENE_39,
    SOUND_SCENE_40,
    SOUND_SCENE_41,
    SOUND_SCENE_42,
    SOUND_SCENE_43,
    SOUND_SCENE_44,
    SOUND_SCENE_45,
    SOUND_SCENE_46,
    SOUND_SCENE_47,
    SOUND_SCENE_48,
    SOUND_SCENE_49,
    SOUND_SCENE_50,
    SOUND_SCENE_MAX,

    SOUND_SCENE_SUB_BAG = SOUND_SCENE_MAX,
    SOUND_SCENE_SUB_52,
    SOUND_SCENE_SUB_53,
    SOUND_SCENE_SUB_54,
    SOUND_SCENE_SUB_55,
    SOUND_SCENE_SUB_56,
    SOUND_SCENE_SUB_57,
    SOUND_SCENE_SUB_58,
    SOUND_SCENE_SUB_59,
    SOUND_SCENE_SUB_60,
    SOUND_SCENE_SUB_61,
    SOUND_SCENE_SUB_62,
    SOUND_SCENE_SUB_63,
    SOUND_SCENE_SUB_64,
    SOUND_SCENE_SUB_65,
    SOUND_SCENE_SUB_66,
    SOUND_SCENE_SUB_67,
    SOUND_SCENE_SUB_68,
};

BOOL Sound_SetSceneAndPlayBGM(u8 scene, u16 bgmID, int unused);

BOOL sub_0202FC90(SaveData *saveData, int param1, int *param2, FieldBattleDTO *param3, int param4);

extern const OverlayManagerTemplate gOverlayTemplate_Battle;

void ov80_0222C7B0(s16 localID, UnkStruct_ov104_0223C634 *object, const FrontierAnimCmd *animCmd, UnkStruct_ov63_0222D77C *param3, u8 *movementCount, enum HeapID heapID);

BOOL FrtCmd_110(FrontierScriptContext *ctx, s32 arg1);

BOOL FrtCmd_110(FrontierScriptContext *ctx, s32 arg1) {
    int v0;
    FieldBattleDTO *dto;
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);

    dto = Heap_Alloc(HEAP_ID_FIELD2, sizeof(FieldBattleDTO));
    MI_CpuClear8(dto, sizeof(FieldBattleDTO));

    sub_0202FC90(fieldData->saveData, 11, &v0, dto, 0);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_BATTLE, 1117, 1);
    Frontier_LaunchApplication(ctx->frontierSystem->frontier, &gOverlayTemplate_Battle, dto, 1, 0L);

    return 1;
}
