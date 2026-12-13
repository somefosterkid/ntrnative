#include "pch/global_pch.h"
#include "underground/spheres.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"
#include "generated/sphere_types.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F575C.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/mining.h"
#include "underground/text_printer.h"

#include "comm_player_manager.h"
#include "communication_system.h"
#include "coordinates.h"
#include "field_system.h"
#include "game_records.h"
#include "heap.h"
#include "message.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "terrain_collision_manager.h"
#include "underground.h"
#include "vars_flags.h"

#include "res/text/bank/underground_common.h"

typedef struct BuriedSphere {
    u16 x;
    u16 z;
    u8 initialSize;
    u8 growth;
    u8 type;
} BuriedSphere;

typedef struct SphereRadarContext {
    u8 unused;
    u16 timer;
} SphereRadarContext;

typedef struct SpheresEnv {
    BuriedSphere buriedSpheres[MAX_BURIED_SPHERES];
    BuriedSphere *buriedSpheresByCoordinates[MAX_BURIED_SPHERES];
    u8 padding[16];
    SysTask *sphereRadarTask;
    SphereRadarContext *sphereRadarContext;
    FieldSystem *fieldSystem;
    u8 retrievedSpheres[MAX_CONNECTED_PLAYERS];
    int sparkleTimer;
    u8 padding2[2];
    u8 disableBuriedSphereSparkles;
} SpheresEnv;

void Spheres_RemoveBuriedSphere(BuriedSphere *sphere);
void Spheres_AddBuriedSphere(BuriedSphere *sphere);
void Spheres_AddBuriedSphereToCoordinatesOrdering(BuriedSphere *sphere);

extern SpheresEnv *spheresEnv;


void SphereRadar_TimerTask(SysTask *sysTask, void *data)
{
    SphereRadarContext *ctx = data;

    ctx->timer++;

    if (ctx->timer > MAX_BURIED_SPHERES) {
        Sound_PlayEffect(SEQ_SE_DP_UG_006_sseq);
        ctx->timer = 0;
    }
}
