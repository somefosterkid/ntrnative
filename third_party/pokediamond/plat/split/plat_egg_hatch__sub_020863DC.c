#include "egg_hatch.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"
#include "generated/species.h"

#include "applications/naming_screen.h"
#include "cutscenes/egg_hatch/graphics.h"
#include "cutscenes/egg_hatch/main.h"
#include "field/field_system.h"
#include "overlay005/daycare.h"

#include "bg_window.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_header.h"
#include "narc.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "save_catchrecords.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "system.h"
#include "trainer_info.h"
#include "unk_02092494.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(egg_hatch_cutscene);

BOOL EggHatch_Init(ApplicationManager *appMan, int *state);
BOOL EggHatch_Main(ApplicationManager *appMan, int *state);
BOOL EggHatch_Exit(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate sEggHatchAppTemplate;

BOOL EggHatch_Init(ApplicationManager *appMan, int *state);

BOOL EggHatch_Main(ApplicationManager *appMan, int *state);

BOOL EggHatch_Exit(ApplicationManager *appMan, int *state);

BOOL FieldTask_HatchEgg(FieldTask *fieldTask);

void EggHatch_HatchEgg(FieldTask *task, void *args)
{
    EggHatchApp *app = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(EggHatchApp));
    memset(app, 0, sizeof(EggHatchApp));

    app->args = *(EggHatchArgs *)args;

    FieldTask_InitCall(task, FieldTask_HatchEgg, app);
}
