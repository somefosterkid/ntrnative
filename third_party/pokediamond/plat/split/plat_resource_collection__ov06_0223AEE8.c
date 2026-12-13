#include "resource_collection.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "heap.h"
#include "system.h"

#define RESOURCE_ID_INVALID (-1)

static Resource *ResourceCollection_AllocResource(ResourceCollection *collection);
static void Resource_Init(Resource *resource);
TextureResource *TextureResourceManager_AllocTexture(const TextureResourceManager *texMgr);
void TextureResource_Init(TextureResource *texResource);
void TexRes_AllocVRam(const NNSG3dResTex *texRes, NNSGfdTexKey *texKey, NNSGfdTexKey *tex4x4Key, NNSGfdPlttKey *paletteKey);
NNSG3dResTex *TextureResource_GetTexRes(const TextureResource *texResource);
NNSG3dResTex *TextureResource_GetTexResWithData(const TextureResource *texResource);
static void TexRes_UploadToVRam(NNSG3dResTex *texRes, TextureResource *texResource);
static void TexRes_AssignVRamKeys(NNSG3dResTex *texRes, NNSGfdTexKey texKey, NNSGfdTexKey tex4x4Key, NNSGfdPlttKey paletteKey);
static void TexRes_ReleaseVRamKeys(NNSG3dResTex *texRes);
static void *CreateStrippedTexture(void *resFile, enum HeapID heapID);
static u32 GetStrippedTextureResourceSize(const void *resFile);

ResourceCollection *ResourceCollection_New(s32 capacity, enum HeapID heapID);

void ResourceCollection_Delete(ResourceCollection *collection);

BOOL ResourceCollection_IsIDUnused(ResourceCollection *collection, int id);

Resource *ResourceCollection_Add(ResourceCollection *collection, void *data, int id);

Resource *ResourceCollection_AddFromFile(ResourceCollection *collection, const char *filename, int id, enum HeapID heapID);

void ResourceCollection_Remove(ResourceCollection *collection, Resource *resource);

void ResourceCollection_Clear(ResourceCollection *resMgr);

Resource *ResourceCollection_FindResource(ResourceCollection *collection, int id);

void *Resource_GetData(Resource *resource);

void Resource_SetData(Resource *resource, void *data);

int Resource_GetID(Resource *resource);

Resource *ResourceCollection_AllocResource(ResourceCollection *collection);

void Resource_Init(Resource *resource);

TextureResourceManager *TextureResourceManager_New(s32 maxTextures, enum HeapID heapID);

void TextureResourceManager_Delete(TextureResourceManager *texMgr);

BOOL TextureResourceManager_IsIDUnused(const TextureResourceManager *texMgr, int id);

TextureResource *TextureResourceManager_AddTexture(const TextureResourceManager *texMgr, void *data, int id, enum TextureResourceMode mode, enum HeapID heapID);

TextureResource *TextureResourceManager_AddTextureAndAllocVRam(TextureResourceManager *texMgr, void *data, int id, enum TextureResourceMode mode, enum HeapID heapID);

void TextureResourceManager_RemoveTexture(TextureResourceManager *texMgr, TextureResource *texResource);

void TextureResourceManager_RemoveTextureWithID(TextureResourceManager *texMgr, int id);

void TextureResourceManager_Clear(TextureResourceManager *texMgr);

TextureResource *TextureResourceManager_FindTextureResource(const TextureResourceManager *texMgr, int id);

int TextureResource_GetID(const TextureResource *texResource);

NNSG3dResTex *TextureResource_GetUnderlyingResource(const TextureResource *texResource);

void TextureResource_UploadToVRam(TextureResource *texResource);

void TextureResourceManager_UploadResourceToVRam(TextureResourceManager *texMgr, int id);

// Discards the texture data of a texture resource. Only do this after the texture has been uploaded to VRAM.
// Only allowed for TEX_RESOURCE_MODE_SEPARATED resources.
void TextureResource_DiscardTextureData(TextureResource *texResource);

void TextureResourceManager_DiscardTextureData(TextureResourceManager *texMgr, int id);

void TextureResource_AllocVRam(TextureResource *texResource);

NNSGfdTexKey TextureResource_GetTexKey(const TextureResource *texResource);

NNSGfdTexKey TextureResource_GetTex4x4Key(const TextureResource *texResource);

NNSGfdPlttKey TextureResource_GetPaletteKey(const TextureResource *texResource);

u32 Utility_GetStrippedTextureResourceSize(NNSG3dResFileHeader *resFile);

TextureResource *TextureResourceManager_AllocTexture(const TextureResourceManager *texMgr);

void TextureResource_Init(TextureResource *texResource);

NNSG3dResTex *TextureResource_GetTexRes(const TextureResource *texResource)
{
    return NNS_G3dGetTex(Resource_GetData(texResource->resource));
}

NNSG3dResTex *TextureResource_GetTexResWithData(const TextureResource *texResource);

void TexRes_AllocVRam(const NNSG3dResTex *texRes, NNSGfdTexKey *texKey, NNSGfdTexKey *tex4x4Key, NNSGfdPlttKey *paletteKey);

void TexRes_UploadToVRam(NNSG3dResTex *texRes, TextureResource *texResource);

void TexRes_AssignVRamKeys(NNSG3dResTex *texRes, NNSGfdTexKey texKey, NNSGfdTexKey tex4x4Key, NNSGfdPlttKey paletteKey);

void TexRes_ReleaseVRamKeys(NNSG3dResTex *texRes);

// Duplicates a texture resource without the actual texture data
void *CreateStrippedTexture(void *resFile, enum HeapID heapID);

// Calculates the size of a texture resource without the actual texture data
u32 GetStrippedTextureResourceSize(const void *resFile);
