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
void InitGlobalNetworkIcon(int x, int y, BOOL isWifi);

NetworkIcon *CreateNetworkIcon(u32 unused0, u32 heapID, int x, int y, BOOL isWifi, void *unused, enum NNS_G2D_VRAM_TYPE vramType);

void PostVBlankCallback(SysTask *task, void *data);

void NetworkIcon_Init()
{
    BOOL isWifi = FALSE;
    if (CommManager_IsConnectedToWifi()) {
        isWifi = TRUE;
    }
    InitGlobalNetworkIcon(240, 0, isWifi);
}
