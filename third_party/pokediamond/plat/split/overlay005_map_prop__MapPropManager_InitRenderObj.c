#include "overlay005/map_prop.h"
#include <nitro.h>
#include <string.h>
#include "constants/heap.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop_animation.h"
#include "overlay005/map_prop_material_shape.h"
#include "overlay005/model_attributes.h"
#include "easy3d.h"
#include "fx_util.h"
#include "gfx_box_test.h"
#include "heap.h"
#include "narc.h"

void MapPropManager_InitRenderObj(const int modelID, AreaDataManager *const areaDataManager, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model)
{
    NNSG3dResFileHeader **modelFile = AreaDataManager_GetMapPropModelFile(modelID, areaDataManager);
    /* the D/P NitroSystem NNS_G3dGetMdlByIdx(set, 0): no NULL / bounds checks */
    NNSG3dResMdlSet *mdlSet = NNS_G3dGetMdlSet(*modelFile);
    NNSG3dResDictEntryHeader *mdlEntries = (NNSG3dResDictEntryHeader *)((u8 *)&mdlSet->dict + mdlSet->dict.ofsEntry);

    *model = (NNSG3dResMdl *)((u8 *)mdlSet + ((NNSG3dResDictMdlSetData *)mdlEntries->data)->offset);
    NNS_G3dRenderObjInit(renderObj, *model);
}
