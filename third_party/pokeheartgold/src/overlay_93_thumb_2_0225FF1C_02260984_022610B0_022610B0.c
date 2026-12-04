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

typedef struct SpriteResourcesHeaderList {
    SpriteResourcesHeader *headers;
    int length;
} SpriteResourcesHeaderList;

ManagedSprite *SpriteSystem_NewSprite(SpriteSystem *spriteSys, SpriteManager *spriteMan, const ManagedSpriteTemplate *template);

void Sprite_TickFrame(Sprite *sprite);



void ManagedSprite_SetPositionXYWithSubscreenOffset(ManagedSprite *managedSprite, s16 x, s16 y, fx32 offset);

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

extern const ManagedSpriteTemplate ov93_02262E68;

extern const struct {
    s16 unk_00;
    s16 unk_02;
} ov93_02262CB4[4];

void ov93_022610B0(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_0226504C *param1);

void ov93_022610B0(UnkStruct_ov117_02261280_t *param0, UnkStruct_ov117_0226504C *param1) {
    ManagedSpriteTemplate v1;
    int v2;

    v1 = ov93_02262E68;

    for (v2 = 0; v2 < 4; v2++) {
        param1->unk_00[v2] = SpriteSystem_NewSprite(param0->unk_24, param0->unk_28, &v1);
        ManagedSprite_SetPositionXYWithSubscreenOffset(param1->unk_00[v2], ov93_02262CB4[v2].unk_00, ov93_02262CB4[v2].unk_02, ((192 + 160) << 12));
        ManagedSprite_SetAnim(param1->unk_00[v2], 31 + v2 / 2);
        Sprite_TickFrame(param1->unk_00[v2]->sprite);
    }

    switch (param0->unk_00->unk_30) {
    case 2:
        ManagedSprite_SetDrawFlag(param1->unk_00[2], 0);
        ManagedSprite_SetDrawFlag(param1->unk_00[3], 0);
        break;
    case 3:
        ManagedSprite_SetDrawFlag(param1->unk_00[1], 0);
        break;
    }
}
