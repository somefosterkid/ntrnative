/* RadarSpawnPatches: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define FieldBGM_GetEffective FieldSystem_GetOverriddenMusicId
#define FieldBGM_TryFadeOut FieldSystem_PlayOrFadeToNewMusicId
#define LCRNG_Next LCRandom
#define PlayerAvatar_GetPos PlayerAvatar_GetPositionVector

#define RadarChain_Clear RadarChain_Clear__hdr
#include "field/field_system.h"
#include "field_bgm.h"
#include "gfx_box_test.h"
#include "global/assert.h"
#include "inlines.h"
#include "nitro/fx/fx.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "pokeradar.h"
#undef RadarChain_Clear

typedef struct GrassPatch GrassPatch;
struct GrassPatch {
    int x;
    int z;
    int shakeType;
    BOOL active;
    BOOL continueChain;
    BOOL shiny;
    OverworldAnimManager *unk_18;
    VecFx32 position;
};

typedef struct RadarChain {
    int shakeType;
    int count;
    int species;
    int level;
    BOOL active;
    BOOL unk_14;
    BOOL unk_18;
    GrassPatch patch[NUM_GRASS_PATCHES];
    GFXTestBox grassPatchVolume;
    u8 unk_D0;
} RadarChain;
BOOL CheckTileIsGrass(FieldSystem *fieldSystem, const fx32 param1, const int param2, const int param3, const u8 param4, const u8 param5, GrassPatch *patch);
void RadarChain_Clear(RadarChain *chain);

BOOL RadarSpawnPatches(FieldSystem *fieldSystem, const int param1, const int param2, RadarChain *chain)
{
    u8 ringSize, ringSize2;
    u8 tileIdx;
    u8 side;
    int x, z;
    u8 grassCount;
    u8 ringTileCount[NUM_GRASS_PATCHES] = { 32, 24, 16, 8 };

    const VecFx32 *playerPos = PlayerAvatar_GetPositionVector(fieldSystem->playerAvatar);
    grassCount = 0;

    for (u8 ringCtr = 0; ringCtr < NUM_GRASS_PATCHES; ringCtr++) {
        tileIdx = LCRNG_RandMod(ringTileCount[ringCtr]);
        ringSize = 9 - (ringCtr * 2);
        ringSize2 = 9 - (ringCtr * 2);
        side = tileIdx / ringSize;

        if (side == 0) {
            x = ringCtr + tileIdx % ringSize;
            z = ringCtr;
        } else if (side == 1) {
            x = ringCtr + tileIdx % ringSize;
            z = ringCtr + ringSize2 - 1;
        } else {
            GF_ASSERT(tileIdx >= (ringSize * 2));
            side = tileIdx - (ringSize * 2);
            z = ringCtr + (side / 2) + 1;
            if (side % 2 == 0) {
                x = ringCtr;
            } else {
                x = ringCtr + ringSize - 1;
            }
        }

        if (CheckTileIsGrass(fieldSystem, playerPos->y, param1, param2, x, z, &chain->patch[ringCtr])) {
            grassCount++;
        }
    }

    if (grassCount == 0) {
        RadarChain_Clear(chain);
        FieldBGM_TryFadeOut(fieldSystem, FieldBGM_GetEffective(fieldSystem, fieldSystem->location->mapHeaderID), 1);
    } else {
        chain->active = TRUE;
    }

    return chain->active;
}
