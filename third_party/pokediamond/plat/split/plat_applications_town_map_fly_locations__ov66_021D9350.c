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

TownMapAppFlyLocationsManager *TownMap_LoadFlyLocations(SpriteSystem *spriteSystem, SpriteManager *spriteMan, u8 *unlocked, short count, enum HeapID heapID);

void TownMap_FreeFlyLocations(TownMapAppFlyLocationsManager *flyLocations)
{
    for (short i = 0; i < flyLocations->count; i++) {
        TownMapAppFlyLocation *flyLocation = &flyLocations->flyLocationsList[i];
        Sprite_SetAffineZRotationEx(flyLocation->sprite, 0, AFFINE_OVERWRITE_MODE_NONE);
        Sprite_Delete(flyLocation->sprite);
    }

    Heap_Free(flyLocations->flyLocationsList);
    Heap_Free(flyLocations);
}

TownMapAppFlyLocation *TownMap_GetFlyLocationAtPos(TownMapAppFlyLocationsManager *flyLocations, enum MapHeaderID mapHeader, int x, int z)
{
    for (short i = 0; i < flyLocations->count; i++) {
        TownMapAppFlyLocation *flyLocation = &(flyLocations->flyLocationsList[i]);

        if (flyLocation->descriptor.mapHeader != mapHeader) {
            continue;
        }

        // Some map headers span several tiles but have a fly location that takes up a single tile
        // For these, we need to check for the fly location's exact position
        switch (flyLocation->descriptor.specialFlyLocationID) {
        case REGULAR_FLY_LOCATION:
            return flyLocation;
        case FLY_LOCATION_PAL_PARK:
            if (x == 9 && z == 28) {
                return flyLocation;
            }
            break;
        case FLY_LOCATION_VICTORY_ROAD:
            if (x == 26 && z == 18) {
                return flyLocation;
            }
            break;
        case FLY_LOCATION_POKEMON_LEAGUE:
            if (x == 26 && z == 17) {
                return flyLocation;
            }
            break;
        }
    }

    return NULL;
}

BOOL TownMap_UpdateHoveredFlyLocation(TownMapAppFlyLocationsManager *flyLocations, enum MapHeaderID mapHeader, int x, int y)
{
    if (flyLocations == NULL) {
        return FALSE;
    }

    TownMapAppFlyLocation *hoveredFlyDest = TownMap_GetFlyLocationAtPos(flyLocations, mapHeader, x, y);

    if (hoveredFlyDest == NULL || hoveredFlyDest->isUnlocked == FALSE) {
        if (flyLocations->hovered != NULL) {
            Sprite_SetExplicitPalette(flyLocations->hovered->sprite, 5 + flyLocations->hovered->descriptor.palette + flyLocations->hovered->isUnlocked);
        }

        flyLocations->hovered = NULL;
        return FALSE;
    }

    if (flyLocations->hovered == NULL) {
        flyLocations->blinkTimer = 0;
        flyLocations->blinkState = 0;
    } else {
        if (hoveredFlyDest->descriptor.specialFlyLocationID == FLY_LOCATION_VICTORY_ROAD
            || hoveredFlyDest->descriptor.specialFlyLocationID == FLY_LOCATION_POKEMON_LEAGUE) {
            Sprite_SetExplicitPalette(flyLocations->hovered->sprite, 5 + flyLocations->hovered->descriptor.palette + flyLocations->hovered->isUnlocked);
        }
    }

    flyLocations->hovered = hoveredFlyDest;
    return TRUE;
}

void TownMap_BlinkHoveredFlyLocation(TownMapAppFlyLocationsManager *flyLocations, enum TownMapMode mapMode)
{
    if (flyLocations->hovered == NULL || mapMode != TOWN_MAP_MODE_FLY) {
        return;
    }

    if (flyLocations->blinkState == 0) {
        Sprite_SetExplicitPalette(flyLocations->hovered->sprite, 8 + flyLocations->hovered->descriptor.palette);
    } else {
        Sprite_SetExplicitPalette(flyLocations->hovered->sprite, 5 + flyLocations->hovered->descriptor.palette + flyLocations->hovered->isUnlocked);
    }

    flyLocations->blinkTimer++;

    if (flyLocations->blinkTimer == 16) {
        flyLocations->blinkTimer = 0;
        flyLocations->blinkState ^= 1;
    }
}
