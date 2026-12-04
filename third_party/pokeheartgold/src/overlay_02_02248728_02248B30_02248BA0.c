#include "global.h"
#include "unk_0200A090.h"
#include "save_layout.h"

#include "overlay_02_fly_landing.h"
#include "overlay_41_sprite_resource_collection.h"
#include "mail_message_types.h"
#include "constants/heap.h"
#include "struct_defs/resdat_narc_structs.h"
#include "seal_case.h"
#include "overlay_55.h"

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

void ov02_02248BA0(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId);

void ov02_02248BA0(FlyResources *flyResources, NARC *narc, int memberIdx, int resourceId) {
    for (int i = 0; i < flyResources->resource1Count; i++) {
        if (flyResources->animSourceWrapper[i].resourceId == flyResources->resource4ID) {
            flyResources->animSourceWrapper[i].resourceId = resourceId;
            flyResources->animSourceWrapper[i].memberIdx = 0;
            flyResources->animSourceWrapper[i].spriteResource = AddCellOrAnimResObjFromOpenNarc(flyResources->animLocation, narc, memberIdx, 0, resourceId, (GfGfxResType)(3), (enum HeapID)(4));
            return;
        }
    }

    ((0) ? (void)0 : GF_AssertFail());
}
