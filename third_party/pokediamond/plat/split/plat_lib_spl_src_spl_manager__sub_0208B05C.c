#include "spl_manager.h"

#include <nitro/fx/fx.h>
#include <nnsys/gfd/VramManager/gfd_PlttVramMan_Types.h>
#include <nnsys/gfd/VramManager/gfd_TexVramMan_Types.h>

#include "spl_behavior.h"
#include "spl_emitter.h"
#include "spl_internal.h"
#include "spl_particle.h"

#define DECODE_WH(X) ((u16)(1 << ((X) + 3)))
// clang-format off
#define EMITTER_SHOULD_TERMINATE(emtr, header)                                                                                      \
    (((header->flags.selfMaintaining && header->emitterLifeTime != 0 && emtr->state.started && emtr->age > header->emitterLifeTime) \
    || emtr->state.terminate)                                                                                                  \
    && emtr->particles.count == 0 && emtr->childParticles.count == 0)
// clang-format on

static u32 SPLUtil_AllocTextureVRAM(u32 size, BOOL is4x4);
static u32 SPLUtil_AllocPaletteVRAM(u32 size, BOOL is4Pltt);

u32 SPLUtil_AllocTextureVRAM(u32 size, BOOL is4x4);

u32 SPLUtil_AllocPaletteVRAM(u32 size, BOOL is4Pltt);

SPLManager *SPLManager_New(SPLAllocFunc alloc, u16 maxEmitters, u16 maxParticles, u16 fixPolyID, u16 minPolyID, u16 maxPolyID);

void SPLManager_LoadResources(SPLManager *mgr, const void *data);

BOOL SPLManager_UploadTexturesEx(SPLManager *mgr, SPLTexVRAMAllocFunc vramAlloc)
{
    GX_BeginLoadTex();

    for (int i = 0; i < mgr->texCount; i++) {
        SPLTexture *textures = mgr->textures;
        SPLTexture *tex = &textures[i];
        SPLTextureResource *texRes = (SPLTextureResource *)tex->resource;

        if (texRes->param.useSharedTexture) {
            tex->texAddr = textures[texRes->param.sharedTexID].texAddr;
        } else {
            u32 addr = vramAlloc(texRes->textureSize, texRes->param.format == GX_TEXFMT_COMP4x4);
            const void *data = SPLTextureResource_GetTexData((SPLTextureResource *)tex->resource);
            GX_LoadTex(data, addr, texRes->textureSize);
            tex->texAddr = addr;
        }
    }

    GX_EndLoadTex();
    return TRUE;
}

BOOL SPLManager_UploadPalettesEx(SPLManager *mgr, SPLPalVRAMAllocFunc vramAlloc);

BOOL SPLManager_UploadTextures(SPLManager *mgr);

BOOL SPLManager_UploadPalettes(SPLManager *mgr);

void SPLManager_Update(SPLManager *mgr);

void SPLManager_Draw(SPLManager *mgr, const MtxFx43 *viewMatrix);

SPLEmitter *SPLManager_CreateEmitter(SPLManager *mgr, int resourceID, const VecFx32 *pos);

SPLEmitter *SPLManager_CreateEmitterWithCallback(SPLManager *mgr, int resourceID, SPLEmitterCallback initCallback);

SPLEmitter *SPLManager_CreateEmitterWithCallbackEx(SPLManager *mgr, int resourceID, VecFx32 *pos, void *param, SPLEmitterCallbackEx initCallback);

void SPLManager_DeleteEmitter(SPLManager *mgr, SPLEmitter *emtr);

void SPLManager_DeleteAllEmitters(SPLManager *mgr);

void SPLManager_Emit(SPLManager *mgr, SPLEmitter *emtr);

void SPLManager_EmitAt(SPLManager *mgr, SPLEmitter *emtr, VecFx32 *pos);
