#include "applications/town_map/fly_locations.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"
#include "generated/first_arrival_to_zones.h"

#include "applications/town_map/defs.h"
#include "applications/town_map/main.h"

#include "heap.h"
#include "sprite.h"
#include "sprite_system.h"

#include "res/graphics/sprite_templates/town_map.h"

enum TownMapFlyLocationShape {
    FLY_LOCATION_SHAPE_1x1_SQUARE = 0,
    FLY_LOCATION_SHAPE_VERTICAL,
    FLY_LOCATION_SHAPE_2x2_SQUARE,
    FLY_LOCATION_SHAPE_TOP_LEFT_ANGLE,
    FLY_LOCATION_SHAPE_TOP_RIGHT_ANGLE,
    FLY_LOCATION_SHAPE_HORIZONTAL,
    FLY_LOCATION_SHAPE_SMALL_RECTANGLE,
};

enum TownMapFlyLocationPalette {
    FLY_LOCATION_PALETTE_BLUE = 0,
    FLY_LOCATION_PALETTE_RED_GREEN,
};

enum TownMapSpecialFlyLocation {
    REGULAR_FLY_LOCATION = 0,
    FLY_LOCATION_PAL_PARK,
    FLY_LOCATION_VICTORY_ROAD,
    FLY_LOCATION_POKEMON_LEAGUE,
};

/*
 * The spriteX and spriteY can be determined from the main map matrix (aka map
 * matrix 0) and some offset depending on the block shape.
 * For the ones that span multiple map matrix blocks, the following uses the
 * coordinates of the north-westernmost one.
 */
extern const TownMapFlyLocationDescriptor sFlyLocations[NUM_FLY_LOCATIONS];

TownMapAppFlyLocationsManager *TownMap_LoadFlyLocations(SpriteSystem *spriteSystem, SpriteManager *spriteMan, u8 *unlocked, short count, enum HeapID heapID)
{
    static const SpriteTemplateFromResourceHeader spriteTemplate = {
        .resourceHeaderID = TownMap_Template_FlyDestinationBlocks,
        .x = 0,
        .y = 0,
        .z = 0,
        .animIdx = 0,
        .priority = 10,
        .plttIdx = 5,
        .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
    };

    TownMapAppFlyLocationsManager *flyLocationsMan = Heap_Alloc(heapID, sizeof(TownMapAppFlyLocationsManager));
    memset(flyLocationsMan, 0, sizeof(TownMapAppFlyLocationsManager));

    flyLocationsMan->count = count;
    flyLocationsMan->flyLocationsList = Heap_Alloc(heapID, sizeof(TownMapAppFlyLocation) * flyLocationsMan->count);
    memset(flyLocationsMan->flyLocationsList, 0, sizeof(TownMapAppFlyLocation) * flyLocationsMan->count);

    const TownMapFlyLocationDescriptor *descriptors = sFlyLocations;

    for (short i = 0; i < flyLocationsMan->count; i++) {
        TownMapAppFlyLocation *flyDest = &flyLocationsMan->flyLocationsList[i];
        flyDest->descriptor.mapHeader = descriptors[i].mapHeader;
        flyDest->descriptor.blockShape = descriptors[i].blockShape;
        flyDest->descriptor.palette = descriptors[i].palette;
        flyDest->descriptor.specialFlyLocationID = descriptors[i].specialFlyLocationID;
        flyDest->descriptor.spriteX = descriptors[i].spriteX;
        flyDest->descriptor.spriteY = descriptors[i].spriteY;
        flyDest->isUnlocked = unlocked[i];
        flyDest->sprite = SpriteSystem_NewSpriteFromResourceHeader(spriteSystem, spriteMan, &spriteTemplate);

        Sprite_SetDrawFlag(flyDest->sprite, TRUE);

        if (flyDest->isUnlocked) {
            Sprite_SetExplicitPalette(flyDest->sprite, 5 + flyDest->descriptor.palette + flyDest->isUnlocked);
        } else {
            if (flyDest->descriptor.specialFlyLocationID == FLY_LOCATION_PAL_PARK || flyDest->descriptor.specialFlyLocationID == FLY_LOCATION_VICTORY_ROAD) {
                Sprite_SetDrawFlag(flyDest->sprite, FALSE);
            }
        }

        Sprite_UpdateAnim(flyDest->sprite, FX32_CONST(flyDest->descriptor.blockShape));
        Sprite_SetPositionXY(flyDest->sprite, flyDest->descriptor.spriteX + TOWN_MAP_GRID_X_OFFSET, flyDest->descriptor.spriteY + TOWN_MAP_GRID_Y_OFFSET);
    }

    return flyLocationsMan;
}

void TownMap_FreeFlyLocations(TownMapAppFlyLocationsManager *flyLocations);

TownMapAppFlyLocation *TownMap_GetFlyLocationAtPos(TownMapAppFlyLocationsManager *flyLocations, enum MapHeaderID mapHeader, int x, int z);

BOOL TownMap_UpdateHoveredFlyLocation(TownMapAppFlyLocationsManager *flyLocations, enum MapHeaderID mapHeader, int x, int y);

void TownMap_BlinkHoveredFlyLocation(TownMapAppFlyLocationsManager *flyLocations, enum TownMapMode mapMode);
