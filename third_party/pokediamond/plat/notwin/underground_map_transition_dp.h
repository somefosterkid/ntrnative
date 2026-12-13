#ifndef NOTWIN_UNDERGROUND_MAP_TRANSITION_DP_H
#define NOTWIN_UNDERGROUND_MAP_TRANSITION_DP_H

#include <nitro.h>

#include "sprite.h"
#include "sprite_resource.h"

typedef struct UGMapTransitionSpriteData {
    SpriteList *spriteList;
    SpriteResourcesHeaderList *resourceHeaders;
    SpriteResourceCollection *spriteResourceCollection[MAX_SPRITE_RESOURCE_GEN4];
    SpriteResourceList *resourceLists[2];
    int dummy[MAX_SPRITE_RESOURCE_GEN4];
} UGMapTransitionSpriteData;

#endif
