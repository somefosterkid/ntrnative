
#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"

#include "overlay005/map_prop_animation.h"
#include "overlay005/map_prop_material_shape.h"

#include "easy3d.h"
#include "heap.h"
#include "narc.h"


/* D/P layout of Platinum's overlay005/area_data.h (550 prop model slots instead of 768) */
#define MAX_MAP_PROP_MODEL_FILES 550

typedef struct AreaDataManagerLoadData {
    int areaDataArchiveID;
    MapPropAnimationManager *mapPropAnimMan;
    u16 mapPropModelIDsCount;
    int dummy0C;
} AreaDataManagerLoadData;

typedef struct AreaDataFile {
    u16 mapPropArchivesID;
    u16 mapTextureArchiveID;
    u16 dummy04;
    u16 areaLightArchiveID;
} AreaDataFile;

typedef struct AreaDataManager {
    int dummy00;
    NNSG3dResFileHeader *mapPropModelFiles[MAX_MAP_PROP_MODEL_FILES];
    void *mapTextureFile;
    void *mapPropTextureFile;
    NNSG3dResTex *mapTexture;
    NNSG3dResTex *mapPropTexture;
    MapPropMaterialShape *mapPropMatShp;
    AreaDataFile areaData;
    AreaDataManagerLoadData *loadData;
    u16 *mapPropModelIDs;
} AreaDataManager;

/* D/P archive ids (include/filesystem.h) */
#define NARC_FIELDDATA_BUILD_MODEL_BUILD_MODEL                 40
#define NARC_FIELDDATA_AREADATA_AREA_DATA                      42
#define NARC_FIELDDATA_AREADATA_AREA_BUILD_MODEL_AREA_BUILD    43
#define NARC_FIELDDATA_AREADATA_AREA_MAP_TEX_MAP_TEX_SET       44
#define NARC_FIELDDATA_AREADATA_AREA_BUILD_MODEL_AREABM_TEXSET 71

extern const GXRgb sIndoorsEdgeMarkings[8];
extern const GXRgb sOutdoorsEdgeMarkings[8];

void AreaData_StripTextureData(void *resourceFile, NNSG3dResTex *texture);

void AreaDataManager_Load(AreaDataManager *areaDataManager)
{
    AreaDataManagerLoadData *loadData = areaDataManager->loadData;

    NARC_ReadWholeMemberByIndexPair(&areaDataManager->areaData, NARC_FIELDDATA_AREADATA_AREA_DATA, loadData->areaDataArchiveID);
    areaDataManager->mapPropModelIDs = NARC_AllocAndReadWholeMemberByIndexPair(NARC_FIELDDATA_AREADATA_AREA_BUILD_MODEL_AREA_BUILD, areaDataManager->areaData.mapPropArchivesID, HEAP_ID_FIELD1);
    loadData->mapPropModelIDsCount = areaDataManager->mapPropModelIDs[0];

    GF_ASSERT(loadData->mapPropModelIDsCount < MAX_MAP_PROP_MODEL_FILES);

    areaDataManager->mapTexture = NULL;
    areaDataManager->mapTextureFile = NARC_AllocAndReadWholeMemberByIndexPair(NARC_FIELDDATA_AREADATA_AREA_MAP_TEX_MAP_TEX_SET, areaDataManager->areaData.mapTextureArchiveID, HEAP_ID_FIELD1);
    areaDataManager->mapPropTextureFile = NARC_AllocAndReadWholeMemberByIndexPair(NARC_FIELDDATA_AREADATA_AREA_BUILD_MODEL_AREABM_TEXSET, areaDataManager->areaData.mapPropArchivesID, HEAP_ID_FIELD1);
    areaDataManager->mapTexture = NNS_G3dGetTex((NNSG3dResFileHeader *)areaDataManager->mapTextureFile);

    if (loadData->mapPropModelIDsCount != 0) {
        areaDataManager->mapPropTexture = NNS_G3dGetTex((NNSG3dResFileHeader *)areaDataManager->mapPropTextureFile);
    } else {
        areaDataManager->mapPropTexture = NULL;
    }

    {
        BOOL textureUploaded = Easy3D_UploadTextureToVRAM(areaDataManager->mapTexture);
        GF_ASSERT(textureUploaded);
    }

    AreaData_StripTextureData(areaDataManager->mapTextureFile, areaDataManager->mapTexture);

    if (areaDataManager->mapPropTexture != NULL) {
        BOOL textureUploaded = Easy3D_UploadTextureToVRAM(areaDataManager->mapPropTexture);
        GF_ASSERT(textureUploaded);
        AreaData_StripTextureData(areaDataManager->mapPropTextureFile, areaDataManager->mapPropTexture);
    }

    {
        int i;

        for (i = 0; i < MAX_MAP_PROP_MODEL_FILES; i++) {
            areaDataManager->mapPropModelFiles[i] = NULL;
        }
    }

    areaDataManager->mapPropMatShp = NULL;

    {
        NARC *narc = NARC_ctor(NARC_FIELDDATA_BUILD_MODEL_BUILD_MODEL, HEAP_ID_FIELD1);
        int i;
        int mapPropModelAnimeListNARCFileCount = MapPropAnimationManager_GetAnimeListNARCFileCount(loadData->mapPropAnimMan);

        for (i = 0; i < loadData->mapPropModelIDsCount; i++) {
            u16 mapPropModelID = areaDataManager->mapPropModelIDs[i + 1];

            GF_ASSERT(areaDataManager->mapPropModelFiles[mapPropModelID] == NULL);
            areaDataManager->mapPropModelFiles[mapPropModelID] = NARC_AllocAndReadWholeMember(narc, mapPropModelID, HEAP_ID_FIELD1);

            if (mapPropModelID < mapPropModelAnimeListNARCFileCount) {
                NNSG3dResMdlSet *mapPropModelSet = NNS_G3dGetMdlSet(areaDataManager->mapPropModelFiles[mapPropModelID]);
                // NNS_G3dGetMdlByIdx(mapPropModelSet, 0) of the D/P-era NitroSystem (no index bounds check)
                NNSG3dResMdl *mapPropModel = (NNSG3dResMdl *)((u8 *)mapPropModelSet + ((const NNSG3dResDictMdlSetData *)((const NNSG3dResDictEntryHeader *)((u8 *)&mapPropModelSet->dict + mapPropModelSet->dict.ofsEntry))->data)->offset);
                MapPropAnimationManager_LoadPropAnimations(mapPropModelID, mapPropModel, areaDataManager->mapPropTexture, loadData->mapPropAnimMan);
            }

            {
                BOOL textureBound = Easy3D_BindTextureToResource(areaDataManager->mapPropModelFiles[mapPropModelID], areaDataManager->mapPropTexture);
                GF_ASSERT(textureBound);
            }
        }

        if (areaDataManager->mapPropModelFiles[0] == NULL) {
            NNSG3dResTex *texture;

            areaDataManager->mapPropModelFiles[0] = NARC_AllocAndReadWholeMember(narc, 0, HEAP_ID_FIELD1);
            texture = NNS_G3dGetTex(areaDataManager->mapPropModelFiles[0]);

            if (texture != NULL) {
                BOOL res = Easy3D_UploadTextureToVRAM(texture);
                GF_ASSERT(res);
                res = Easy3D_BindTextureToResource(areaDataManager->mapPropModelFiles[0], texture);
                GF_ASSERT(res);
            }
        }

        NARC_dtor(narc);
    }

    G3X_EdgeMarking(TRUE);

    if (areaDataManager->areaData.areaLightArchiveID == 0) {
        G3X_SetEdgeColorTable(sIndoorsEdgeMarkings);
    } else {
        G3X_SetEdgeColorTable(sOutdoorsEdgeMarkings);
    }

    {
        char mapPropMaterialShapeFilePath[256];

        areaDataManager->mapPropMatShp = MapPropMaterialShape_Alloc();
        sprintf(mapPropMaterialShapeFilePath, "fielddata/build_model/build_model_matshp.dat");
        MapPropMaterialShape_Load(mapPropMaterialShapeFilePath, areaDataManager->mapPropMatShp);
    }

    Heap_Free(areaDataManager->loadData);
    areaDataManager->loadData = NULL;
}
