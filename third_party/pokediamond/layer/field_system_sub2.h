#ifndef LAYER_FIELD_SYSTEM_SUB2_H
#define LAYER_FIELD_SYSTEM_SUB2_H

#include <nitro/types.h>

/* FieldSystem.unk_04's pointee (dp30): the ONE definition (D/P layout = Platinum's, 40 bytes); pointees by struct tag. */
struct FieldSystem_sub2_t {
    /* 0x00 */ BOOL unk_00;
    /* 0x04 */ struct UnkStruct_ov5_021D1A94_t *unk_04;
    /* 0x08 */ struct MapNamePopUp *mapPopup;
    /* 0x0C */ struct UnkStruct_ov5_021D5EF8_t *unk_0C;
    /* 0x10 */ struct FieldTextureManager_t *unk_10;
    /* 0x14 */ struct PoketchSystem *poketchSys;
    /* 0x18 */ struct BerryPatchManager *berryPatchManager;
    /* 0x1C */ struct HBlankSystem *hBlankSystem;
    /* 0x20 */ struct UnkStruct_ov5_021EF4F8_t *unk_20;
    /* 0x24 */ void *dynamicMapFeaturesData;
};

#endif // LAYER_FIELD_SYSTEM_SUB2_H
