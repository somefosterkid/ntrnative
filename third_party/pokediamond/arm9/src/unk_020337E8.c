#include "unk_020337E8.h"

#include "global.h"

#include "heap.h"

extern struct DWC_Struct *SaveData_GetWiFiList(struct SaveData *save);
extern struct DWC_Struct *WiFiList_GetUserData(struct DWC_Struct *);

// DWC_init
extern s32 DWC_Init(void *);

// DWC_account
extern void DWC_CreateExchangeToken(struct DWC_Struct *, struct DWC_token *);
extern void DWC_CreateUserData(struct DWC_Struct *, s32);
extern void DWC_ClearDirtyFlag(struct DWC_Struct *);
extern BOOL DWC_CheckHasProfile(struct DWC_Struct *);
extern BOOL DWC_CheckValidConsole(struct DWC_Struct *);
extern BOOL DWC_CheckUserData(struct DWC_Struct *);
extern s32 DWC_GetGsProfileId(struct DWC_Struct *, struct DWC_token *);

s32 sub_020337E8(enum HeapID heapID) {
    void *ret = Heap_Alloc(heapID, 0x720);
    s32 ret1 = DWC_Init((void *)(((uintptr_t)ret + 0x1F) & ~(uintptr_t)0x1F));
    Heap_Free(ret);
    return ret1;
}

void sub_0203380C(struct DWC_Struct *dwc) {
    struct DWC_Struct *dwc1 = WiFiList_GetUserData(dwc);
    if (!DWC_CheckUserData(dwc1)) {
        DWC_CreateUserData(dwc1, 0x4144414A);
        DWC_ClearDirtyFlag(dwc1);
    }
}

s32 WiFiList_GetUserGsProfileId(struct DWC_Struct *dwc) {
    struct DWC_token token;

    struct DWC_Struct *dwc1 = WiFiList_GetUserData(dwc);
    DWC_CreateExchangeToken(dwc1, &token);
    return DWC_GetGsProfileId(dwc1, &token);
}

BOOL sub_0203384C(struct SaveData *save) {
    struct DWC_Struct *dwc = WiFiList_GetUserData(SaveData_GetWiFiList(save));
    return DWC_CheckHasProfile(dwc) && DWC_CheckValidConsole(dwc);
}
