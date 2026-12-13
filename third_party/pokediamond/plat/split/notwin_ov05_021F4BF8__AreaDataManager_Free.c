#include <nitro.h>

typedef struct AreaDataManagerDP {
    void *unk_00;
    void *mapPropModelFiles[550];
    void *mapTextureFile;
    void *mapPropTextureFile;
    u8 unk_8A4[0x8];
    void *mapPropMatShp;
    u8 unk_8B0[0xC];
    u16 *mapPropModelIDs;
} AreaDataManagerDP;

void Heap_Free(void *ptr);
void MapPropMaterialShape_Free(void *propMatShp);

void AreaDataManager_Free(AreaDataManagerDP **areaDataManager)
{
    int i;

    if ((*areaDataManager)->mapPropMatShp != NULL) {
        MapPropMaterialShape_Free((*areaDataManager)->mapPropMatShp);
    }

    for (i = 0; i < 550; i++) {
        if ((*areaDataManager)->mapPropModelFiles[i] != NULL) {
            Heap_Free((*areaDataManager)->mapPropModelFiles[i]);
        }
    }

    Heap_Free((*areaDataManager)->mapPropModelIDs);
    Heap_Free((*areaDataManager)->mapTextureFile);

    (*areaDataManager)->mapTextureFile = NULL;
    Heap_Free((*areaDataManager)->mapPropTextureFile);

    (*areaDataManager)->mapPropTextureFile = NULL;
    Heap_Free(*areaDataManager);

    (*areaDataManager) = NULL;
}
