#include "global.h"

#include "constants/heap.h"

#include "heap.h"
#include "overlay_01_021EA6C4.h"

BuildModelShapes *ov01_021EA724(void) {
    BuildModelShapes *propMatShp = Heap_Alloc(HEAP_ID_FIELD1, sizeof(BuildModelShapes));
    ((propMatShp != 0L) ? (void)0 : GF_AssertFail());

    return propMatShp;
}

void ov01_021EA73C(const char *path, BuildModelShapes *propMatShp) {
    FSFile file;
    FS_InitFile(&file);

    if (FS_OpenFile(&file, path)) {
        u16 idsLocatorsCount;
        int readLength = FS_ReadFile(&file, &idsLocatorsCount, 2);
        ((readLength >= 0) ? (void)0 : GF_AssertFail());

        u16 idsCount;
        readLength = FS_ReadFile(&file, &idsCount, 2);
        ((readLength >= 0) ? (void)0 : GF_AssertFail());

        int idsLocatorsSize = sizeof(MapPropMaterialShapeIDsLocator) * idsLocatorsCount;
        int idsSize = sizeof(MapPropMaterialShapeIDs) * idsCount;

        propMatShp->idsLocators = Heap_Alloc(HEAP_ID_FIELD1, idsLocatorsSize);
        ((propMatShp->idsLocators != 0L) ? (void)0 : GF_AssertFail());

        propMatShp->ids = Heap_Alloc(HEAP_ID_FIELD1, idsSize);
        ((propMatShp->ids != 0L) ? (void)0 : GF_AssertFail());

        readLength = FS_ReadFile(&file, propMatShp->idsLocators, idsLocatorsSize);
        ((readLength >= 0) ? (void)0 : GF_AssertFail());

        readLength = FS_ReadFile(&file, propMatShp->ids, idsSize);
        ((readLength >= 0) ? (void)0 : GF_AssertFail());

        FS_CloseFile(&file);
    } else {
        ((0) ? (void)0 : GF_AssertFail());
    }
}

void ov01_021EA7E0(BuildModelShapes *propMatShp) {
    Heap_Free(propMatShp->ids);
    Heap_Free(propMatShp->idsLocators);
    Heap_Free(propMatShp);
}
