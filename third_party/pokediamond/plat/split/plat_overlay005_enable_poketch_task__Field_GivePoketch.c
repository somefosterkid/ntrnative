#include "overlay005/enable_poketch_task.h"

#include <nitro.h>

#include "applications/poketch/poketch_system.h"
#include "applications/poketch/unavailable/graphics.h"
#include "field/field_system.h"
#include "field/field_system_sub2_t.h"

#include "brightness_controller.h"
#include "field_task.h"
#include "game_overlay.h"
#include "heap.h"
#include "poketch.h"
#include "render_oam.h"

FS_EXTERN_OVERLAY(poketch_unavailable);
FS_EXTERN_OVERLAY(poketch);

typedef struct EnablePoketchTask {
    int state;
} EnablePoketchTask;

BOOL FieldTask_EnablePoketch(FieldTask *task);

void FieldSystem_EnablePoketch(FieldTask *task)
{
    EnablePoketchTask *taskState = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(EnablePoketchTask));

    taskState->state = 0;
    FieldTask_InitCall(task, FieldTask_EnablePoketch, taskState);
}
