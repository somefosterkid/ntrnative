#include "global.h"

#include "constants/heap.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "sys_task.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "overlay_45_wifi_plaza_system.h"
#include "bg_window.h"
#include "camera.h"
#include "gf_3d_loader.h"
#include "filesystem_files_def.h"
#include "struct_defs/resdat_narc_structs.h"
#include "filesystem.h"
#include "field/overlay_01_021FB878.h"
#include "sprite.h"
#include "message_format.h"
#include "gf_gfx_loader.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"

struct Camera;

struct CameraAngle;

struct CameraPositionHistory;

struct Field3dModel;

struct Field3dObject;

struct G3DPipelineBuffers;

struct MessageBank;

struct MessageBankEntry;

struct NARC;

struct PlaceRecord;

struct Sprite;

struct SpriteResource;

struct String;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct SysTask;

struct UnkStruct_ov69_0225C980_t;

struct Window;

typedef struct PlaceRecord {
    u16 type;
    s16 x;
    s16 y;
} PlaceRecord;

typedef struct UnkStruct_ov69_0225C980_t {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov69_0225C980;

typedef struct CameraPositionHistory {
    int historySize;
    int currentHistoryIndex;
    int nextHistoryIndex;
    int delay;
    BOOL delayReached;
    BOOL delayX;
    BOOL delayY;
    BOOL delayZ;
    VecFx32 *positions;
} CameraPositionHistory;

NARC *NARC_New(enum NarcId narcID, enum HeapID heapID);

void NARC_Delete(NARC *narc);



typedef struct G3DPipelineBuffers {
    enum HeapID heapID;
    void *paletteBuffer;
    void *textureBuffer;
} G3DPipelineBuffers;

u32 GeonetLocations_GetLocationListCount(void);

u32 GeonetLocations_GetCountry(u32 index);

u32 GeonetLocations_GetNarcMemberIndex(u32 index);

void Heap_Free(void *ptr);

typedef struct MessageBankEntry {
    u32 offset;
    u32 length;
} MessageBankEntry;

typedef struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
} MessageBank;

typedef struct StringTemplateArgHeader {
    u8 unused_00;
    u8 unused_01;
    u8 unused_02;
    u8 unused_03;
} StringTemplateArgHeader;

typedef struct StringTemplateArg {
    StringTemplateArgHeader header;
    String *string;
} StringTemplateArg;




typedef struct {
    u16 unk_00[2];
    u16 unk_04;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
} UnkStruct_ov69_0225F118;

typedef struct {
    u32 unk_00_0 : 1;
    u32 unk_00_1 : 1;
    u32 : 30;
    u32 unk_04_0 : 31;
    u32 : 1;
} UnkStruct_ov69_0225DA74;


typedef struct {
    Camera *camera;
    CameraAngle unk_04;
    fx32 unk_0C;
    u16 unk_10;
    u16 unk_12;
} UnkStruct_ov69_0225DAEC;








void ov69_0225CA7C(UnkStruct_ov69_0225CA7C *param0, u32 param1, s16 param2, s16 param3, u16 param4, u16 param5, const UnkStruct_ov66_02231560 *param6);

void ov48_02259BC0(UnkStruct_ov69_0225DAEC *param0, UnkStruct_ov69_0225DA74 param1, enum HeapID heapID);

void ov69_0225DEC0(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225D35C *param1, UnkStruct_ov69_0225EF54 *param2, enum HeapID heapID);

void ov48_0225A894(UnkStruct_ov69_0225E7DC *param0, UnkStruct_ov69_0225D35C *param1, const UnkStruct_ov69_0225F118 *param2, u16 param3, enum HeapID heapID);

void ov48_02258A80(UnkStruct_ov69_0225CA7C *param0, const UnkStruct_ov66_02231560 *param1, enum HeapID heapID);

void ov48_02258B7C(UnkStruct_ov69_0225CA7C *param0, u32 param1, s16 param2, s16 param3, u16 param4, u16 param5, const UnkStruct_ov66_02231560 *param6);

void ov48_02258A80(UnkStruct_ov69_0225CA7C *param0, const UnkStruct_ov66_02231560 *param1, enum HeapID heapID) {
    NARC *narc = NARC_New(NARC_a_0_9_8, heapID);

    param0->unk_00.unk_00 = 0;

    {
        void *v1;
        PlaceRecord *v2;
        u32 v3;
        int v4, v5;

        v1 = GfGfxLoader_LoadFromOpenNarc_GetSizeOut(narc, 18, FALSE, heapID, FALSE, &v3);
        v2 = (PlaceRecord *)v1;
        v5 = v3 / 6;

        v2++;

        for (v4 = 1; v4 < v5; v4++) {
            if (v2->type != 2) {
                ov48_02258B7C(param0, param0->unk_00.unk_00, v2->x, v2->y, v4, 0, param1);
                param0->unk_00.unk_00++;
            }

            v2++;
        }

        Heap_Free(v1);
    }
    {
        void *v6;
        UnkStruct_ov69_0225C980 *v7;
        u32 v8, v9;
        int v10, v11, v12, v13;

        v12 = 1;
        v11 = GeonetLocations_GetLocationListCount();

        while (v12 < v11) {
            v9 = GeonetLocations_GetNarcMemberIndex(v12);
            v6 = GfGfxLoader_LoadFromOpenNarc_GetSizeOut(narc, v9, FALSE, heapID, FALSE, &v8);
            v7 = (UnkStruct_ov69_0225C980 *)v6;
            v13 = v8 / 4;

            v7++;

            for (v10 = 1; v10 < v13; v10++) {
                ov48_02258B7C(param0, param0->unk_00.unk_00, v7->unk_00, v7->unk_02, GeonetLocations_GetCountry(v12), v10, param1);
                param0->unk_00.unk_00++;
                v7++;
            }

            Heap_Free(v6);
            v12++;
        }
    }

    NARC_Delete(narc);
}
