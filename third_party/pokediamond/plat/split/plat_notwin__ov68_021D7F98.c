/* BerryTag_ChangeBerry: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "berry_data.h"
#include "bg_window.h"
#include "heap.h"

#include "../notwin/ov68_021D7F98.h"

s32 BerryTag_PrintStrings(void *);
s32 BerryTag_LoadBerryGraphics(void *);
s32 BerryTag_InitMaxAndDeltaRects(void *);

void BerryTag_ChangeBerry(UnkStruct_ov68_021D7F98 *arg0) {
    Heap_Free(arg0->unk_1FC);
    arg0->unk_1FC = BerryData_Load((u32) arg0->unk_1F8->unk_08, 0x24U);
    BerryTag_PrintStrings(arg0);
    BerryTag_LoadBerryGraphics(arg0);
    BerryTag_InitMaxAndDeltaRects(arg0);
    Bg_CopyTilemapBufferToVRAM(arg0->unk_00, 1U);
}
