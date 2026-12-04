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

void *sub_02015504(void);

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


void ov07_02220230(SPLEmitter *emitter);

static s16 hgasset_ov07_02220230_posTableX[6][6] __attribute__((section(BWPORT_DATA_SECTION))) = {

        { 0,    0,    0, 0, 0, 0 },
        { 0,    0,    0, 0, 0, 0 },
        { 0, 0, 0, -0,  0, -0  },
        { 0, 0, +0,  0, +0,  0 },
        { 0, 0, 0, +0,  0, +0   },
        { 0, 0, -0,  0, 0,    0 }
    };

static s16 hgasset_ov07_02220230_posTableY[6][6] __attribute__((section(BWPORT_DATA_SECTION))) = {

        { 0,    0,    0, 0, 0, 0 },
        { 0,    0,    0, 0, 0, 0 },
        { 0, 0, 0, +0,  0, +0  },
        { 0, 0, 0,    0, 0,    0 },
        { 0, 0, 0, 0,    0, 0    },
        { 0, 0, +0,  0, +0,  0 }
    };

void ov07_02220230(SPLEmitter *emitter) {
    s16 unused[6] = { 0, 0, 0, 0, 0, 0 };

    __typeof__(hgasset_ov07_02220230_posTableX) posTableX; __builtin_memcpy((void *)&posTableX, &hgasset_ov07_02220230_posTableX, sizeof(posTableX));
    __typeof__(hgasset_ov07_02220230_posTableY) posTableY; __builtin_memcpy((void *)&posTableY, &hgasset_ov07_02220230_posTableY, sizeof(posTableY));

    BattleAnimSystem *system = sub_02015504();
    int attacker = ov07_0221C468(system);
    int defender = ov07_0221C470(system);
    int attackerType = ov07_02231924(system, attacker);
    int defenderType = ov07_02231924(system, defender);
    int posX = ((posTableX[attackerType][defenderType]) * 172);
    int posY = ((posTableY[attackerType][defenderType]) * 172);

    VecFx32 pos;
    VEC_Set(&pos, posX, posY, 0);

    SPL_SetEmitterPositionX(emitter, pos.x);
    SPL_SetEmitterPositionY(emitter, pos.y);
    SPL_SetEmitterPositionZ(emitter, pos.z);
}

// tools/hg_assets.py: the tables above are blanks, port/src/asset_load.c fills them from the ROM at start
void PORT_AssetAdd(const char *game, const char *name, void *p, unsigned long size, const char *layout);
__attribute__((constructor)) static void hgasset_register_src_overlay_07_0221FF34_0221FF78_02220160_02220230_c_0(void) {
    PORT_AssetAdd("IPKE", "src/overlay_07_0221FF34_0221FF78_02220160_02220230.c:hgasset_ov07_02220230_posTableX", (void *)&hgasset_ov07_02220230_posTableX, sizeof(hgasset_ov07_02220230_posTableX), "u8");
    PORT_AssetAdd("IPGE", "src/overlay_07_0221FF34_0221FF78_02220160_02220230.c:hgasset_ov07_02220230_posTableX", (void *)&hgasset_ov07_02220230_posTableX, sizeof(hgasset_ov07_02220230_posTableX), "u8");
    PORT_AssetAdd("IPKE", "src/overlay_07_0221FF34_0221FF78_02220160_02220230.c:hgasset_ov07_02220230_posTableY", (void *)&hgasset_ov07_02220230_posTableY, sizeof(hgasset_ov07_02220230_posTableY), "u8");
    PORT_AssetAdd("IPGE", "src/overlay_07_0221FF34_0221FF78_02220160_02220230.c:hgasset_ov07_02220230_posTableY", (void *)&hgasset_ov07_02220230_posTableY, sizeof(hgasset_ov07_02220230_posTableY), "u8");
}
