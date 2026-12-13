/* ov06_0224D03C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

u32 sub_02089368(void);
int sub_02089394(u32 word);
void ov06_0224CFDC(u8 *data, u8 size, u8 count);

s32 ov06_0224D03C(u16 trainerID, u16 word1, u16 word2, u16 word3, u16 word4)
{
    u32 total;
    s16 vals[4];
    u8 bytes[4];
    s32 i;
    s32 diff;
    u8 key;

    total = sub_02089368();
    vals[0] = sub_02089394(word1);
    vals[1] = sub_02089394(word2);
    vals[2] = sub_02089394(word3);
    vals[3] = sub_02089394(word4);

    for (i = 0; i < 4; i++) {
        if (vals[i] < 0) {
            return -1;
        }

        if (i > 0) {
            if (vals[i] >= vals[i - 1]) {
                diff = vals[i] - vals[i - 1];
                if (diff > 0xFF) {
                    return -1;
                }
                bytes[i] = diff;
            } else {
                diff = total - (vals[i - 1] - vals[i]);
                if (diff > 0xFF) {
                    return -1;
                }
                bytes[i] = diff;
            }
        } else {
            if (vals[0] > 0xFF) {
                return -1;
            }
            bytes[0] = vals[0];
        }
    }

    ov06_0224CFDC(bytes, 4, 7);

    for (i = 0; i < 3; i++) {
        bytes[i] ^= (bytes[3] >> 4) | (bytes[3] & 0xF0);
    }

    ov06_0224CFDC(bytes, 3, bytes[3] & 0xF);

    key = bytes[0];
    if (key >= 8) {
        return -1;
    }

    bytes[1] ^= key;
    bytes[2] ^= key;

    if (trainerID != ((bytes[1] << 8) | bytes[2])) {
        return -1;
    }

    return key;
}
