#include <nitro.h>
void ov06_0224CFDC(u8 *data, u8 size, u8 count)
{
    u8 carry;
    u8 i;
    while (count--) {
        carry = (data[0] >> 7) & 1;
        for (i = 0; i < size - 1; i++) {
            data[i] <<= 1;
            data[i] |= (data[i + 1] >> 7) & 1;
        }
        data[i] <<= 1;
        data[i] |= carry;
    }
}
