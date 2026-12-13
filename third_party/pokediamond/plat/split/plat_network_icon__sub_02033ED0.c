#include "network_icon.h"

#include <nitro.h>

#include "constants/graphics.h"

#include "comm_manager.h"
#include "communication_system.h"
#include "heap.h"
#include "palette.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_02033200.h"

#define UPPER_SCREEN 1
#define LOWER_SCREEN 2

extern const u16 sUnused5[10];
extern const u16 sUnused1[4];
extern const u16 sUnused2[4];
extern const u16 sUnused3[4];
extern const u16 sUnused4[4];
extern const u16 *sUnused[5];

static enum NNS_G2D_VRAM_TYPE inline GetVramType(NetworkIcon *networkIcon);
static int inline GetStrengthOAMOffset(enum NNS_G2D_VRAM_TYPE vramType, int strength);
void PostVBlankCallback(SysTask *task, void *data);
void LoadIconPalette(enum NNS_G2D_VRAM_TYPE vramType, BOOL unusedIsWifi, u32 offset, enum HeapID heapID);
void LoadIconGraphic(enum NNS_G2D_VRAM_TYPE vramType, BOOL isWifi, enum HeapID heapID);
static void UpdateOAM(NetworkIcon *icon);
void SetNetworkIconStrength(NetworkIcon *icon, int networkStrength);
void DestroyNetworkIcon(NetworkIcon *icon);
NetworkIcon *CreateNetworkIcon(u32 unused0, u32 heapID, int x, int y, BOOL isWifi, void *unused, enum NNS_G2D_VRAM_TYPE vramType);
void InitGlobalNetworkIcon(int x, int y, BOOL isWifi, enum NNS_G2D_VRAM_TYPE vramType);

NetworkIcon *CreateNetworkIcon(u32 unused0, u32 heapID, int x, int y, BOOL isWifi, void *unused, enum NNS_G2D_VRAM_TYPE vramType);

void PostVBlankCallback(SysTask *task, void *data);

static enum NNS_G2D_VRAM_TYPE inline GetVramType(NetworkIcon *networkIcon)
{
    switch (networkIcon->screenId) {
    case UPPER_SCREEN:
        return GX_GetDispSelect() == GX_DISP_SELECT_MAIN_SUB ? NNS_G2D_VRAM_TYPE_2DMAIN : NNS_G2D_VRAM_TYPE_2DSUB;
    case LOWER_SCREEN:
        return GX_GetDispSelect() == GX_DISP_SELECT_MAIN_SUB ? NNS_G2D_VRAM_TYPE_2DSUB : NNS_G2D_VRAM_TYPE_2DMAIN;
    default:
        return NNS_G2D_VRAM_TYPE_2DMAIN;
    }
}

static int inline GetStrengthOAMOffset(enum NNS_G2D_VRAM_TYPE vramType, int strength)
{
    int ramMode, gxBank;
    if (vramType == NNS_G2D_VRAM_TYPE_2DMAIN) {
        ramMode = GX_GetOBJVRamModeChar();
        gxBank = GX_GetBankForOBJ();
    } else {
        ramMode = GXS_GetOBJVRamModeChar();
        gxBank = GX_GetBankForSubOBJ();
    }

    switch (ramMode) {
    case GX_OBJVRAMMODE_CHAR_1D_32K:
        if (gxBank == GX_VRAM_OBJ_16_G || gxBank == GX_VRAM_OBJ_16_F) {
            return 512 - 16 + 4 * strength;
        } else {
            return 1024 - 16 + 4 * strength;
        }
    case GX_OBJVRAMMODE_CHAR_1D_128K:
        if (gxBank == GX_VRAM_OBJ_80_EF || gxBank == GX_VRAM_OBJ_80_EG) {
            return 640 - 4 + 1 * strength;
        } else if (gxBank == GX_VRAM_OBJ_64_E) {
            return 512 - 4 + 1 * strength;
        } else {
            return 1024 - 4 + 1 * strength;
        }
    default:
        return 1024 - 8 + 2 * strength;
    }
}

static inline void ClearOAM(GXOamAttr *oam)
{
    G2_SetOBJAttr(oam, 0, 0, 0, GX_OAM_MODE_NORMAL, 0, GX_OAM_EFFECT_NODISPLAY, GX_OAM_SHAPE_16x16, GX_OAM_COLORMODE_16, 0, 0, 0);
}

void SetNetworkIconStrength(NetworkIcon *icon, int networkStrength);

void DestroyNetworkIcon(NetworkIcon *icon);

void CreateIconOnSubScreen(NetworkIcon *icon, BOOL isUpperScreen, enum HeapID heapID);

void *NetworkIcon_GetPalette(enum HeapID heapID);

void LoadIconPalette(enum NNS_G2D_VRAM_TYPE vramType, BOOL unusedIsWifi, u32 offset, enum HeapID heapID);

void LoadIconGraphic(enum NNS_G2D_VRAM_TYPE vramType, BOOL isWifi, enum HeapID heapID);

extern NetworkIcon *sGlobalNetworkIcon;

void UpdateOAM(NetworkIcon *icon);

void NetworkIcon_Update();

void NetworkIcon_Init();

void InitGlobalNetworkIcon(int x, int y, BOOL isWifi, enum NNS_G2D_VRAM_TYPE vramType);

void NetworkIcon_Destroy()
{
    if (sGlobalNetworkIcon) {
        DestroyNetworkIcon(sGlobalNetworkIcon);
        sGlobalNetworkIcon = NULL;
    }
}

void NetworkIcon_SetStrength(int networkStrength)
{
    if (sGlobalNetworkIcon) {
        SetNetworkIconStrength(sGlobalNetworkIcon, networkStrength);
    }
}

void NetworkIcon_CreateOnSubScreen(BOOL isUpperScreen, u32 heapID)
{
    if (sGlobalNetworkIcon) {
        CreateIconOnSubScreen(sGlobalNetworkIcon, isUpperScreen, heapID);
    }
}

void NetworkIcon_InitIfConnected()
{
    if (CommSys_IsInitialized()) {
        if (CommSys_ConnectedCount() > 1 || CommManager_IsConnectedToWifi()) {
            NetworkIcon_Init();
        }
    } else if (CommManager_IsConnectedToWifi()) {
        NetworkIcon_Init();
    }
}
