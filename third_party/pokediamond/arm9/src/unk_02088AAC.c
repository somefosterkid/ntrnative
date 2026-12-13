#include "unk_02088AAC.h"

#include "global.h"

#include "heap.h"
#include "overlay_manager.h"
#include "unk_020851B8.h"

extern BOOL BerryTag_Init(struct OverlayManager *, u32 *);
extern BOOL BerryTag_Main(struct OverlayManager *, u32 *);
extern BOOL BerryTag_Exit(struct OverlayManager *, u32 *);
extern BOOL ov73_021D74F0(struct OverlayManager *, u32 *);
extern BOOL ov73_021D758C(struct OverlayManager *, u32 *);
extern BOOL ov73_021D7640(struct OverlayManager *, u32 *);
extern BOOL BagApplication_Init(struct OverlayManager *, u32 *);
extern BOOL BagApplication_Main(struct OverlayManager *, u32 *);
extern BOOL BagApplication_Exit(struct OverlayManager *, u32 *);

extern BOOL PoffinBerrySelection_RunSubApplication(struct OverlayManager **r0);

u32 PoffinBerrySelection_GetBerrySelection(struct UnkStruct_02088AAC *r0, u32 *r1) {
    switch (*r1) {
    case 0:
        *r1 = sub_02088B4C(r0);
        break;
    case 1:
        *r1 = sub_02088BA8(r0);
        break;
    case 2:
        *r1 = sub_02088C3C(r0);
        break;
    case 3:
        *r1 = sub_02088CDC(r0);
        break;
    case 4:
        return 1;
    case 5:
        return 4;
    }

    return 0;
}

u32 PoffinBerrySelection_LoadPoffinCookingApp(struct UnkStruct_02088AAC *r0, int *subState) {
#pragma unused(subState)
    FS_EXTERN_OVERLAY(OVERLAY_73);

    const struct OverlayManagerTemplate OVERLAY_73_MANAGER = {
        .initFunc = ov73_021D74F0,
        .mainFunc = ov73_021D758C,
        .exitFunc = ov73_021D7640,
        .ovly = FS_OVERLAY_ID(OVERLAY_73)
    };
    r0->ovly_data = OverlayManager_New(&OVERLAY_73_MANAGER, (s32 *)r0, r0->heapID);

    return 2;
}

u32 PoffinBerrySelection_RunPoffinCookingApp(struct UnkStruct_02088AAC *r0, int *subState) {
#pragma unused(subState)
    if (!PoffinBerrySelection_RunSubApplication(&r0->ovly_data)) {
        return 2;
    }

    if (r0->unk20 == TRUE) {
        return 0;
    }

    return 3;
}

u32 PoffinBerrySelection_End(struct UnkStruct_02088AAC *r0, int *subState) {
#pragma unused(r0)
#pragma unused(subState)
    return 4;
}

u32 sub_02088B4C(struct UnkStruct_02088AAC *r0) {
    FS_EXTERN_OVERLAY(OVERLAY_75);

    static const u8 UNK_020FD6F4[] = { 0x04, 0xFF };
    const struct OverlayManagerTemplate OVERLAY_75_MANAGER = {
        .initFunc = BagApplication_Init,
        .mainFunc = BagApplication_Main,
        .exitFunc = BagApplication_Exit,
        .ovly = FS_OVERLAY_ID(OVERLAY_75)
    };
    struct BagView *bag_view = Bag_CreateView(r0->poffinCaseAppData->bag, UNK_020FD6F4, r0->heapID);

    BagContext_Init(bag_view, r0->poffinCaseAppData->saveData, (u8)((u8)r0->unk06 == 1 ? 5 : 4), r0->unk0C);

    r0->ovly_data = OverlayManager_New(&OVERLAY_75_MANAGER, (s32 *)bag_view, r0->heapID);
    r0->ovly_param = bag_view;

    return 1;
}

u32 sub_02088BA8(struct UnkStruct_02088AAC *r0) {
    if (!PoffinBerrySelection_RunSubApplication(&r0->ovly_data)) {
        return 1;
    }

    struct BagView *bag_view = BagView_New((u8)r0->heapID);

    memcpy(bag_view, r0->ovly_param, BagView_sizeof());
    Heap_Free(r0->ovly_param);

    r0->ovly_param = NULL;
    r0->item = BagContext_GetItem(bag_view);

    Heap_Free(bag_view);

    switch (BagContext_GetExitCode(bag_view)) {
    case 1:
        return 2;
    case 5:
        return 5;
    default:
        GF_AssertFail();
        r0->item = FIRST_BERRY_IDX;
    case 0:
    case 2:
    case 3:
    case 4:
        GF_ASSERT(Bag_TakeItem(r0->poffinCaseAppData->bag, (u16)r0->item, 1, r0->heapID));
        return 4;
    }
}

u32 sub_02088C3C(struct UnkStruct_02088AAC *r0) {
    FS_EXTERN_OVERLAY(OVERLAY_68);

    struct Bag *bag = r0->poffinCaseAppData->bag;
    const struct OverlayManagerTemplate OVERLAY_68_MANAGER = {
        .initFunc = BerryTag_Init,
        .mainFunc = BerryTag_Main,
        .exitFunc = BerryTag_Exit,
        .ovly = FS_OVERLAY_ID(OVERLAY_68)
    };

    r0->ovly_param = BerryTagData_Alloc((u8)r0->heapID);

    BerryTagData_Add(r0->ovly_param, (u16)r0->item, TRUE);

    u8 berry_count = 0;
    for (u8 berry_id = 0; berry_id < (u8)NUM_BERRIES; berry_id++) {
        u8 item_id = (u8)BerryToItemId(berry_id);
        if (Bag_HasItem(bag, item_id, 1, r0->heapID) == TRUE) {
            BerryTagData_Add(r0->ovly_param, item_id, 0);

            berry_count++;
        }
    }

    u8 sp5;
    u8 sp6;

    BagCursor_Field_PocketGetPosition(r0->unk0C, 4, &sp6, &sp5);
    BerryTagData_SetScroll(r0->ovly_param, sp5, sp6, (u8)(berry_count + 2));

    r0->ovly_data = OverlayManager_New(&OVERLAY_68_MANAGER, (s32 *)r0->ovly_param, r0->heapID);

    return 3;
}

u32 sub_02088CDC(struct UnkStruct_02088AAC *r0) {
    if (!PoffinBerrySelection_RunSubApplication(&r0->ovly_data)) {
        return 3;
    }

    u8 sp0;
    u8 sp1;

    BerryTagData_GetScroll(r0->ovly_param, &sp0, &sp1);
    BagCursor_Field_PocketSetPosition(r0->unk0C, 4, sp1, sp0);
    Heap_Free(r0->ovly_param);

    r0->ovly_param = NULL;

    return 0;
}
