
#include "constants/items.h"

#include "application/bag_app.h"

#include "bag_cursor.h"
#include "bag_view.h"
#include "berry_pots_app.h"
#include "overlay_16.h"
#include "poke_overlay.h"

FS_EXTERN_OVERLAY(OVY_15);
FS_EXTERN_OVERLAY(OVY_17);

extern BOOL BerryPotsApp_Initialize(OverlayManager *, int *);
extern BOOL BerryPotsApp_Run(OverlayManager *, int *);
extern BOOL BerryPotsApp_Exit(OverlayManager *, int *);

extern const u8 sPocketList_Berries[2];

extern const u8 sPocketList_Mulch[2];

extern const OverlayManagerTemplate ov16_02201B68;

extern const OverlayManagerTemplate ov16_02201B78;

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const u8 *sDebug_PocketsList __asm__("dp_hg_overlay_16_02201948_sDebug_PocketsList");
#else
extern const u8 *sDebug_PocketsList;
#endif

typedef struct UnkStruct_ov16_0220196C {
    enum HeapID heapID;
    BerryPotsArgs *args;
    OverlayManager *ovyManager;
    u8 unkC[0x10 - 0xC];
    BagView *bagView;
    u8 unk14;
    u16 unk16;
    BagCursor *berriesPocketCursor;
    BagCursor *itemsPocketCursor;
} UnkStruct_ov16_0220196C; // size: 0x20

BOOL ov16_02201948(OverlayManager **manager);
static void ov16_02201A34(UnkStruct_ov16_0220196C *unk);
static void ov16_02201A4C(UnkStruct_ov16_0220196C *unk);
static u32 ov16_02201A60(UnkStruct_ov16_0220196C *unk);
static u32 ov16_02201A78(UnkStruct_ov16_0220196C *unk);
static u32 ov16_02201AA0(UnkStruct_ov16_0220196C *unk);
static u32 ov16_02201B24(UnkStruct_ov16_0220196C *unk);

BOOL ov16_02201948(OverlayManager **manager) {
    if (*manager != NULL && OverlayManager_Run(*manager)) {
        OverlayManager_Delete(*manager);
        *manager = NULL;
        return TRUE;
    }

    return FALSE;
}

BOOL BerryPots_Init(OverlayManager *manager, int *state);

BOOL BerryPots_Main(OverlayManager *manager, int *state);

BOOL BerryPots_Exit(OverlayManager *manager, int *state);

void ov16_02201A34(UnkStruct_ov16_0220196C *unk);

void ov16_02201A4C(UnkStruct_ov16_0220196C *unk);

u32 ov16_02201A60(UnkStruct_ov16_0220196C *unk);

u32 ov16_02201A78(UnkStruct_ov16_0220196C *unk);

u32 ov16_02201AA0(UnkStruct_ov16_0220196C *unk);

u32 ov16_02201B24(UnkStruct_ov16_0220196C *unk);
