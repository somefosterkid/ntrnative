/* aliasfix (rn1): D/P `MapObject_GetZCoord` is NOT Platinum `Easy3DObject_IsVisible` (pair audit: contradicted). Platinum's prototype of Easy3DObject_IsVisible under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_MAPOBJECT_GETZCOORD_H
#define DPCALL_MAPOBJECT_GETZCOORD_H

#include "easy3d_object.h"

BOOL MapObject_GetZCoord(const Easy3DObject *obj);

#endif
