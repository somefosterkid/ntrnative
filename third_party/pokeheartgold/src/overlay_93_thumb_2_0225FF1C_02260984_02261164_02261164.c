#include "global.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "overlay_41_sprite_resource_collection.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "msgdata.h"
#include "struct_defs/resdat_narc_structs.h"
#include "sprite_system.h"

struct CameraPositionHistory;

struct CharTransferAllocation;

struct ManagedSprite;

struct MessageBank;

struct MessageBankEntry;





struct SPLEmitter;


struct SPLParticle;




struct SaveBlockInfo;

struct SaveDataBody;

struct SaveDataState;

struct SavePageInfo;

struct Sprite;

struct SpriteManager;

struct SpriteResourcesHeader;

struct SpriteResourcesHeaderList;

struct SpriteSystem;

struct ManagedSpriteTemplate;

struct String;

struct StringTemplateArg;

struct StringTemplateArgHeader;

struct UnkStruct_ov117_02261280_t;

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

enum AffineOverwriteMode {
    AFFINE_OVERWRITE_MODE_NONE = 0,
    AFFINE_OVERWRITE_MODE_NORMAL,
    AFFINE_OVERWRITE_MODE_DOUBLE,
};

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

ManagedSprite *SpriteSystem_NewSprite(SpriteSystem *spriteSys, SpriteManager *spriteMan, const ManagedSpriteTemplate *template);

void Sprite_TickFrame(Sprite *sprite);



void ManagedSprite_SetPositionXYWithSubscreenOffset(ManagedSprite *managedSprite, s16 x, s16 y, fx32 offset);

void ManagedSprite_SetAffineScale(ManagedSprite *managedSprite, f32 xScale, f32 yScale);

void ManagedSprite_SetOamMode(ManagedSprite *managedSprite, GXOamMode mode);

enum SaveBlockID {
    SAVE_BLOCK_ID_NORMAL = 0,
    SAVE_BLOCK_ID_BOXES,

    SAVE_BLOCK_ID_MAX
};

typedef struct SaveBlockInfo {
    u8 saveBlockID;
    u8 sectorStartPos;
    u8 sectorsInUse;
    u32 offset;
    u32 size;
} SaveBlockInfo;

typedef struct SavePageInfo {
    int pageID;
    u32 size;
    u32 location;
    u16 checksum;
    u16 blockID;
} SavePageInfo;

typedef struct SaveDataBody {
    u8 data[(0x1000) * 32];
} SaveDataBody;

typedef struct SaveDataState {
    BOOL fullSaveMode;
    int startBlock;
    int currentBlock;
    int endBlock;
    s32 lockID;
    int mainSequence;
    u32 globalCounterBackup;
    u32 blockCounterBackup[SAVE_BLOCK_ID_MAX];
    volatile BOOL locked;
} SaveDataState;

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

fx32 GF_SinDegFX32(fx32 degrees);

fx32 GF_CosDegFX32(fx32 degrees);

void ov93_02262444(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_02266344 *param1);

extern const ManagedSpriteTemplate ov93_02262E9C;

extern const ManagedSpriteTemplate ov93_02262ED0;

extern const ManagedSpriteTemplate ov93_02262F04;

extern const u16 ov93_02262C7A[4];

void ov93_02261164(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_022653F4 *param1);

void ov93_02261164(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_022653F4 *param1) {
    ManagedSpriteTemplate v0;
    int v1;
    fx32 v3, v4;

    v0 = ov93_02262E9C;

    for (v1 = 0; v1 < 3; v1++) {
        v3 = 256 / 2 + FX_MulInline(GF_SinDegFX32(param1->unk_E4 + param1->unk_00[v1].unk_0C), 76);
        v4 = 196 / 2 + (-FX_MulInline(GF_CosDegFX32(param1->unk_E4 + param1->unk_00[v1].unk_0C), (64 + 4)));

        param1->unk_00[v1].unk_00 = SpriteSystem_NewSprite(param0->unk_24, param0->unk_28, &v0);
        ManagedSprite_SetPositionXYWithSubscreenOffset(param1->unk_00[v1].unk_00, v3, v4 + -24, ((192 + 160) << 12));
        ManagedSprite_SetAnim(param1->unk_00[v1].unk_00, ov93_02262C7A[v1 + 1]);
        Sprite_TickFrame(param1->unk_00[v1].unk_00->sprite);
        ManagedSprite_SetDrawFlag(param1->unk_00[v1].unk_00, 0);

        param1->unk_00[v1].unk_04 = SpriteSystem_NewSprite(param0->unk_24, param0->unk_28, &ov93_02262ED0);
        ManagedSprite_SetPositionXYWithSubscreenOffset(param1->unk_00[v1].unk_04, 0, 0, ((192 + 160) << 12));
        ManagedSprite_SetAnim(param1->unk_00[v1].unk_04, 33);
        Sprite_TickFrame(param1->unk_00[v1].unk_04->sprite);
        ManagedSprite_SetDrawFlag(param1->unk_00[v1].unk_04, 0);

        param1->unk_00[v1].unk_08 = SpriteSystem_NewSprite(param0->unk_24, param0->unk_28, &ov93_02262F04);
        ManagedSprite_SetPositionXYWithSubscreenOffset(param1->unk_00[v1].unk_08, v3, v4 + -24 + 24, ((192 + 160) << 12));
        ManagedSprite_SetOamMode(param1->unk_00[v1].unk_08, GX_OAM_MODE_XLU);
        ManagedSprite_SetAffineOverwriteMode(param1->unk_00[v1].unk_08, AFFINE_OVERWRITE_MODE_NORMAL);
        ManagedSprite_SetAffineScale(param1->unk_00[v1].unk_08, 1.0f, 1.0f);
        ManagedSprite_SetAnim(param1->unk_00[v1].unk_08, 34 + v1);
        Sprite_TickFrame(param1->unk_00[v1].unk_08->sprite);
        ManagedSprite_SetDrawFlag(param1->unk_00[v1].unk_08, 0);

        ov93_02262444(param0, &param1->unk_00[v1].unk_30);
    }

    ManagedSprite_SetDrawFlag(param1->unk_00[0].unk_00, 1);
    ManagedSprite_SetDrawFlag(param1->unk_00[0].unk_08, 1);
}
