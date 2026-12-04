#include "global.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"





struct SPLEmitter;


struct SPLParticle;

struct SPLParticleList;

struct SPLResource;




void ov59_0223C4EC(SPLEmitter *emitter);

void ov59_0223C4EC(SPLEmitter *emitter) {
    VecFx32 v0 = { 0, 0, 0 };
    v0.y = -0x1020;
    v0.x = 0x3310;
    v0.z = -0x1AE0;
    SPL_SetEmitterPosition(emitter, &v0);
}
