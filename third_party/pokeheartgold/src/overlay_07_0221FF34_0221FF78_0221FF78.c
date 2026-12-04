#include "global.h"

#include "battle/battler_sprite_context.h"
#include "overlay_07_battle_anim_funcs.h"
#include "sprite_resources_header.h"
#include "overlay_07_battle_anim_system.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "struct_defs/resdat_narc_structs.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "bg_window.h"
#include "palette.h"
#include "pokepic.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "sprite_system.h"
#include "camera.h"
#include "particle_system.h"
#include "overlay_07_bg_scroll_context.h"
#include "sav_chatot.h"
#include "overlay_07_battle_anim_context.h"
#include "overlay_07_battle_bg_anim.h"
#include "overlay_07_battle_anim_tracking.h"
#include "overlay_07.h"

struct BattleAnimContext;

struct BattleAnimScriptLoop;

struct BattleAnimSystem;

struct BattleBackgroundReference;

struct BattleBgAnim;

struct BgConfig;

struct BgTrackingTask;

struct BgWaveStrip;

struct Camera;

struct CameraAngle;

struct CameraPerspective;

struct CameraPositionHistory;

struct SOUND_CHATOT;

struct CustomBgScrollContext;

struct ManagedSprite;

struct SelectedPaletteData;

struct ParticleSystem;

struct Pokepic;

struct PokemonSpriteDrawContext;

struct PokepicShadow;

struct PokemonSpriteTrackingTask;

struct PokepicDrawParam;





struct SPLEmitter;


struct SPLParticle;




struct SpriteAnimFrame;

struct SpriteManager;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct SpriteSystem;

struct SpriteTrackingTask;

struct SysTask;

struct SysTaskQueue;

struct WaveAnimContext;

typedef struct SpriteAnimFrame {
    s8 spriteFrame;
    u8 frameDelay;
    s8 xOffset;
    s8 yOffset;
} SpriteAnimFrame;

typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

typedef struct BattleBackgroundReference {
    int narcID;
    int tilesNarcMemberIdx;
    int paletteNarcMemberIdx;
    int tilemapNarcMemberIdx;
    int paletteDestStart;
    int paletteSrcSize;
} BattleBackgroundReference;

enum CameraProjection {
    CAMERA_PROJECTION_PERSPECTIVE = 0,
    CAMERA_PROJECTION_ORTHOGRAPHIC,
    CAMERA_PROJECTION_COUNT
};

typedef struct CameraPositionHistory {
    int historySize;
    int currentHistoryIndex;
    int nextHistoryIndex;
    int delay;
    BOOL delayReached;
    BOOL delayX;
    BOOL delayY;
    BOOL delayZ;
    VecFx32 *positions;
} CameraPositionHistory;

void Camera_SetAnglePos(const CameraAngle *angle, Camera *camera);

extern void *sub_02015504(void);

Camera *sub_02015524(ParticleSystem *particleSystem);

extern u8 sub_02015530(ParticleSystem *particleSystem);

typedef struct BattleAnimScriptLoop {
    u32 *startPos;
    u8 curIteration;
    u8 maxIterations;
    BOOL isActive;
} BattleAnimScriptLoop;

typedef struct PokemonSpriteDrawContext {
    struct BattleAnimSystem *battleAnimSys;
    SpriteManager *spriteManager;
    ManagedSprite *sprite;
    BOOL active;
} PokemonSpriteDrawContext;


enum Battler {
    BTLSCR_ALL_BATTLERS = 0,
    BTLSCR_ATTACKER = 1,
    BTLSCR_DEFENDER = 2,
    BTLSCR_PLAYER = 3,
    BTLSCR_ENEMY = 4,
    BTLSCR_FAINTED_MON = 5,
    BTLSCR_SWITCHED_MON = 6,
    BTLSCR_SIDE_EFFECT_MON = 7,
    BTLSCR_ABILITY_MON = 8,
    BTLSCR_PLAYER_SLOT_1 = 9,
    BTLSCR_ENEMY_SLOT_1 = 10,
    BTLSCR_PLAYER_SLOT_2 = 11,
    BTLSCR_ENEMY_SLOT_2 = 12,
    BTLSCR_UNUSED_13 = 13,
    BTLSCR_MSG_ATTACKER = 14,
    BTLSCR_MSG_DEFENDER = 15,
    BTLSCR_ATTACKER_PARTNER = 16,
    BTLSCR_DEFENDER_PARTNER = 17,
    BTLSCR_FORCED_OUT = 18,
    BTLSCR_ATTACKER_ENEMY = 19,
    BTLSCR_DEFENDER_ENEMY = 20,
    BTLSCR_MSG_BATTLER_TEMP = 21,
    BTLSCR_SWITCHED_MON_AFTER = 22,
};


extern enum Battler ov07_0223192C(BattleAnimSystem *system, int battler);

extern int ov07_022319E0(int battler);


extern void ov07_02231B90(BattleAnimSystem *system, int battler, VecFx32 *pos);

void ov07_02231DE8(int param0, VecFx32 *param1);

void ov07_0221FF78(SPLEmitter *emitter);

void ov07_0221FF78(SPLEmitter *emitter) {

    BattleAnimSystem *system = sub_02015504();
    (void)(ov07_0221C468(system));
    (void)(ov07_0221C470(system));
    int attacker = 1;
    int defender = 0;
    ParticleSystem *ps = ov07_0221C478(system);

    VecFx32 destination, attackerPos;
    if (ov07_0223192C(system, attacker) == BTLSCR_PLAYER) {
        ov07_02231B90(system, attacker, &destination);
    } else {
        int attackerType = ov07_02231924(system, attacker);
        int opposingType = ov07_022319E0(attackerType);
        enum CameraProjection projection = (enum CameraProjection)(sub_02015530(ps));
        BOOL isContest = ov07_0221BFC0(system);

        ov07_02231AD0(opposingType, &destination, isContest, projection);
        ov07_02231AD0(attackerType, &attackerPos, isContest, projection);
    }

    SPL_SetEmitterPositionX(emitter, destination.x);
    SPL_SetEmitterPositionY(emitter, destination.y);
    SPL_SetEmitterPositionZ(emitter, destination.z);

    VecFx32 up;
    ov07_02231DE8(attacker, &up);

    Camera *camera = sub_02015524(ps);
    CameraAngle angle;

    switch (attacker) {
    case 2:
    default:
        angle = Camera_GetAngle(camera);
        Camera_SetAnglePos(&angle, camera);
        break;
    case 3:
        angle = Camera_GetAngle(camera);
        angle.x += (((180) * 0xFFFF) / 360) + 1;
        angle.y += (((180) * 0xFFFF) / 360) + 1;
        Camera_SetAnglePos(&angle, camera);
        break;
    }
}
