#include "global.h"
#include "battle/battler_sprite_context.h"
#include "heap.h"

void ov07_0223476C(BattlerSpriteContext *battlerSpriteCtx, int param1, int param2, enum HeapID heapID);

void ov07_0223474C(BattlerSpriteContext *arg0, enum HeapID heapID);

void ov07_0223474C(BattlerSpriteContext *arg0, enum HeapID heapID) {
    ov07_0223476C(arg0, arg0->targetBattler, 0, heapID);
}

void ov07_0223475C(BattlerSpriteContext *arg0, enum HeapID heapID);

void ov07_0223475C(BattlerSpriteContext *arg0, enum HeapID heapID) {
    ov07_0223476C(arg0, arg0->sourceBattler, 1, heapID);
}
