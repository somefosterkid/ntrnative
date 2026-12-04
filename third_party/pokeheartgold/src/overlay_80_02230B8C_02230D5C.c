#include "global.h"
#include "overlay_82_battle_hall_app.h"

#include "heap.h"
#include "overlay_80_02230B8C.h"
#include "pokemon_types_def.h"
#include "save.h"

struct BattleHall;
typedef struct BattleHall BattleHall;
void ov80_022314DC(BattleHall *battleHall, void *args);

void ov80_02230D5C(void *data) {
    BattleHallAppArgs *args = data;
    ov80_022314DC(args->battleHall, data);
    Heap_Free(data);
}
