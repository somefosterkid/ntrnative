/* PlayMonCry: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sound_chatot.h"
#include "struct_defs/chatot_cry.h"

#include "../notwin/sub_0207AB0C.h"

s32 sub_02005578(u16);

void PlayMonCry(UnkStruct_sub_0207AF20 *arg0) {
    u16 temp_r3;

    if (((u32) (arg0->unk_2A0 * 8) >> 0x1F) == 0) {
        temp_r3 = arg0->unk_25C;
        if (temp_r3 == 0x1B9) {
            Sound_PlayChatotCry(arg0->unk_24C->unk_28, 0U, 0x64, 0);
            return;
        }
        sub_02005578(temp_r3);
    }
}
