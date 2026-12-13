#include <nitro.h>

void Billboard_Delete(void *billboard);
void *MapObject_GetManager(void *mapObj);
BOOL ov05_021F2284(void *mapObjMan, void *mapObj, int param2);
void *ov05_021F2F3C(void *mapObj);
void ov05_021F2240(void *param0, int param1);

void ov05_021F202C(void *mapObj, void **billboard, int param2)
{
    Billboard_Delete(*billboard);
    *billboard = NULL;

    if (ov05_021F2284(MapObject_GetManager(mapObj), mapObj, param2) == FALSE) {
        ov05_021F2240(ov05_021F2F3C(mapObj), param2);
    }
}
