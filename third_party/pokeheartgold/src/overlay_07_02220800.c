#include "global.h"

struct SPLEmitter;
typedef struct SPLEmitter SPLEmitter;

void ov07_022207D0(SPLEmitter *emitter, int behaviorMode, int targetMode);

void ov07_02220800(SPLEmitter *emitter);

void ov07_02220800(SPLEmitter *emitter) {
    ov07_022207D0(emitter, 0L, 0);
}
