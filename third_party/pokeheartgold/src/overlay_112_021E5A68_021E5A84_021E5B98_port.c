#include "global.h"

#include "overlay_112_ir_state.h"

// ov112_021E5B98 (asm-only on DS): PC form only. Handles one received IR packet (ov112_021FFA18) and advances the link state.
#if defined(SDK_PORT) || defined(NONMATCHING)
typedef struct Ov112IrPacket {
    u8 cmd;
    u8 arg;
    u8 pad_02[2];
    u32 id;
    u8 payload[1]; // 0x08, size - 8 bytes
} Ov112IrPacket;

typedef void (*Ov112IrConnectFunc)(void);
typedef void (*Ov112IrRecvFunc)(u8 *payload, u32 len, u8 cmd, u8 arg);

extern Ov112IrPacket ov112_021FFA18;
extern u8 _021FF500[2]; // [0] = our command, [1] = the peer's argument

u32 CARD_SpiWaitReadRange(u8 *buf);
void ov112_021E5938(void);
void ov112_021E59B4(u8 *arg0, u8 arg1, s8 arg2, s8 arg3, s32 arg4);
void ov112_021E5A80(void);
s32 ov112_021E5A84(u32 arg0);
BOOL ov112_021E5AD0(void);
s32 ov112_021E5B28(u32 arg0);
s32 ov112_021E5B98(void);

s32 ov112_021E5B98(void) {
    u32 size;
    OSTick tick;

    size = CARD_SpiWaitReadRange((u8 *)&ov112_021FFA18);
    if (ov112_021E5A84(size) != 0) {
        size = 0;
    }
    if (size == 0) {
        if (ov112_021E5AD0() != 0) {
            return 1;
        }
        return 0;
    }
    if (ov112_021E5B28(size) == 0) {
        return 0;
    }
    tick = OS_GetTick();
    _021FF9E0.unk_30 = tick;
    if (ov112_021FFA18.cmd < 0xF0) {
        if (_021FF9E0.unk_2C == 0) {
            return 0;
        }
        if (ov112_021FFA18.id != _021FF9E0.unk_04) {
            return 0;
        }
    }
    switch (ov112_021FFA18.cmd) {
    case 0xFC:
        switch (_021FF9E0.unk_28) {
        case 1:
            _021FF9E0.unk_28 = 2;
            ov112_021E59B4(NULL, 0, 0xFA, _021FF500[0], _021FF9E0.unk_20);
            break;
        }
        if (_021FF9E0.unk_24 == 0) {
            _021FF9E0.unk_24 = 1;
            _021FF9E0.unk_28 = 2;
            _021FF9E0.unk_08 = 0;
            if (size <= 1 || _021FF9E0.unk_2C != 0) {
                ov112_021E59B4(NULL, 0, 0xFA, _021FF500[0], _021FF9E0.unk_20);
                if (_021FF9E0.unk_2C != 0) {
                    ov112_021E5938();
                }
                ov112_021E5A80();
            }
        }
        break;
    case 0xFA:
        if (_021FF9E0.unk_28 == 1) {
            _021FF9E0.unk_28 = 3;
            _021FF9E0.unk_08 = 1;
            _021FF500[1] = ov112_021FFA18.arg;
            if (ov112_021FFA18.arg == 1) {
                _021FF9E0.unk_04 = ov112_021FFA18.id ^ _021FF9E0.unk_20;
                ov112_021E59B4(NULL, 0, 0xF8, _021FF500[0], _021FF9E0.unk_20);
                _021FF9E0.unk_2C = 1;
                _021FF9E0.unk_18 = 0;
                _021FF9E0.unk_24 = 0;
            }
        }
        break;
    case 0xF8:
        if (_021FF9E0.unk_28 == 2) {
            _021FF9E0.unk_28 = 4;
            _021FF500[1] = ov112_021FFA18.arg;
            _021FF9E0.unk_04 = _021FF9E0.unk_20 ^ ov112_021FFA18.id;
            _021FF9E0.unk_2C = 1;
            _021FF9E0.unk_18 = 0;
            _021FF9E0.unk_24 = 0;
            if (_021FF9E0.unk_0C != NULL) {
                ((Ov112IrConnectFunc)_021FF9E0.unk_0C)();
            }
        }
        break;
    case 0xF6:
        ov112_021E5938();
        break;
    default:
        if (_021FF9E0.unk_18 != 1 && _021FF9E0.unk_2C != 0) {
            ((Ov112IrRecvFunc)_021FF9E0.unk_1C)(ov112_021FFA18.payload, size - 8, ov112_021FFA18.cmd, ov112_021FFA18.arg);
        }
        break;
    }
    return 0;
}
#endif
