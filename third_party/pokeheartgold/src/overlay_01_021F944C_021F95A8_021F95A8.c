#include "global.h"

#include "map_object.h"
#include "overlay_01_021F944C.h"


void ov01_021F95A8(LocalMapObject *object, Billboard **billboard) {
    ov01_021F9688(object);
    if (*billboard != NULL) {
        ov01_021F9574(object, billboard, MapObject_GetSpriteID(object));
    }
}
