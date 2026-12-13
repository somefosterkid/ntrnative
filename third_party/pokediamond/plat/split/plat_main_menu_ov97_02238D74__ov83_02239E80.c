#include "main_menu/ov97_02238D74.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/net.h"

#include "main_menu/mystery_gift_app.h"
#include "nintendo_wfc/main.h"

#include "comm_manager.h"
#include "heap.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "system.h"
#include "unk_02033200.h"
#include "wifi_overlays.h"

extern BOOL Unk_ov97_02240400;
extern int Unk_ov97_0224040C;
extern BOOL Unk_ov97_02240404;
extern Unk_ov97_02240408;
extern DWCNdFileInfo Unk_ov97_02240414[10];

void ov97_02238E88(void);

void *ov97_02238D74(DWCAllocType param0, u32 param1, int param2);

void ov97_02238D94(DWCAllocType param0, void *param1, u32 param2);

extern volatile BOOL Unk_ov97_02240410;

int ov97_02238DA4(MysteryGiftAppData *param0);

BOOL ov97_02238DF8(MysteryGiftAppData *param0)
{
    DWCApInfo v0;
    DWCError v1;
    int v2, v3;

    switch (DWC_GetInetStatus()) {
    case DWC_CONNECTINET_STATE_ERROR:
        break;
    case DWC_CONNECTINET_STATE_FATAL_ERROR:
        break;
    case DWC_CONNECTINET_STATE_CONNECTED:

        if (DWC_GetApInfo(&v0) == 1) {
            (void)0;
        } else {
            (void)0;
        }

        return 1;
        break;
    }

    return 0;
}

void ov97_02238E20(MysteryGiftAppData *param0, int *param1, int param2);

void ov97_02238E44(MysteryGiftAppData *param0, int param1, int *param2, int param3, int param4);

void ov97_02238E78(DWCNdCallbackReason param0, DWCNdError param1, int param2);

void ov97_02238E88(void);

void ov97_02238E94(void);

int ov97_02238EAC(ApplicationManager *appMan, int *param1);
