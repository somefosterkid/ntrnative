/* ov05_021DBFF8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard_vram_transfer.h"
#include "inlines.h"
#include "nitro/os/common/functionCost.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "vram_transfer.h"

#include "../notwin/ov05_021DBF50.h"

void ov05_021DBFF8(UnkStruct_ov05_021DBEF4 *param0)
{
    int i;
    UnkStruct_ov05_021DBEF4_Entry *entry = param0->entries;

    if (param0 == NULL) {
        return;
    }

    for (i = 0; i < 11; i++, entry++) {
        if (entry->unk_0C != NULL && entry->unk_10 != NULL) {
            if (entry->unk_10->frames[entry->unk_14].unk_02 <= entry->unk_16) {
                void *buf;

                entry->unk_16 = 0;
                entry->unk_14++;

                if (entry->unk_10->frames[entry->unk_14].unk_00 == 0xFFFF) {
                    entry->unk_14 = 0;
                }

                buf = GetTextureDataVRAMBuffer(entry->unk_08, (u8)entry->unk_10->frames[entry->unk_14].unk_00);
                VramTransfer_Request(0, entry->unk_00, buf, entry->unk_04);
            } else {
                entry->unk_16++;
            }
        }
    }
}
