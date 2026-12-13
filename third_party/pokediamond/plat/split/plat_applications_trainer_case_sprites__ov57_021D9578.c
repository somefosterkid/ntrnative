#include "applications/trainer_case/sprites.h"

#include <nitro.h>

#include "applications/trainer_case/defs.h"

#include "badges.h"
#include "char_transfer.h"
#include "coordinates.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

#include "res/graphics/trainer_case/trainer_case.naix"

extern const u8 sSpriteResourceCapacities[MAX_SPRITE_RESOURCE_GEN4];

extern const CoordinatesInt sBadgeCoordinates[];

extern const CoordinatesInt sSparkleCoordinates[];

void TrainerCaseApp_InitCharPlttTransferBuffers(void);

void TrainerCaseApp_InitSpriteData(TrainerCaseSpriteData *spriteData, NARC *narc);

void TrainerCase_DrawBadgeCaseSprites(TrainerCaseSpriteData *spriteData, u8 *badgesObtained);

void TrainerCase_FreeSprites(TrainerCaseSpriteData *spriteData);

void TrainerCase_DrawBadgeDirt(TrainerCaseSpriteData *spriteData, u8 badgeID, u8 dirtLevel);

void TrainerCaseApp_InitCharPlttTransferBuffers(void)
{
    CharTransferTemplate template = {
        .maxTasks = 1,
        .sizeMain = 2048,
        .sizeSub = 0,
        .heapID = HEAP_ID_TRAINER_CASE
    };

    CharTransfer_Init(&template);

    PlttTransfer_Init(2, HEAP_ID_TRAINER_CASE);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
}
