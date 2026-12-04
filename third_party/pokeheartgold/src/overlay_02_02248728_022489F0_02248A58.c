#include "global.h"
#include "unk_0200A090.h"
#include "save_layout.h"

#include "overlay_02_fly_landing.h"

#include "constants/heap.h"

#include "wild_encounter.h"
#include "struct_defs/resdat_narc_structs.h"
#include "seal_case.h"
#include "mail_message_types.h"
#include "overlay_55.h"

typedef enum HeapID HeapID;

struct BallCapsule;

struct BallSeal;

struct BoxPokemon;

struct MailMessage;

struct FlyResources;

struct Mail;

struct NARC;

struct PartyPokemon;

struct Pokemon;

struct PokemonDataBlockA;

struct PokemonDataBlockB;

struct PokemonDataBlockC;

struct PokemonDataBlockD;

struct PokepicTemplate;

struct GF_2DGfxRawResObj;

struct GF_2DGfxRawResMan;

struct SpriteResourceWithLocation;

typedef struct BallSeal {
    u8 type;
    u8 x;
    u8 y;
} BallSeal;

typedef u16 charcode_t;

typedef struct SpriteResourceWithLocation {
    s16 resourceId;
    s16 memberIdx;
    SpriteResource *spriteResource;
} SpriteResourceWithLocation;

void *CutIn_GetPokemonSpriteSource(Pokemon *mon, PokepicTemplate *spriteTemplate, enum HeapID heapID);

void *ov02_0224A800(PokepicTemplate *spriteTemplate, enum HeapID heapID);

void ov02_02248A58(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId);

void ov02_02248A58(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId) {
    for (int i = 0; i < flyResources->resource1Count; i++) {
        if (flyResources->paletteSourceWrapper[i].resourceId == flyResources->resource2ID) {
            flyResources->paletteSourceWrapper[i].resourceId = resourceId;
            flyResources->paletteSourceWrapper[i].memberIdx = 0;
            flyResources->paletteSourceWrapper[i].spriteResource = (struct SpriteResource *)(AddPlttResObjFromOpenNarc(flyResources->paletteLocation, narc, memberIdx, 0, resourceId, NNS_G2D_VRAM_TYPE_2DMAIN, 1, (HeapID)(4)));
            return;
        }
    }

    ((0) ? (void)0 : GF_AssertFail());
}
