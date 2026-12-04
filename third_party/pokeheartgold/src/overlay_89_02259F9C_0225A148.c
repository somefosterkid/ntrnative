#include "global.h"
#include "bg_window.h"
#include "message_format.h"
#include "msgdata.h"
#include "overlay_45_wifi_plaza_system.h"

void ov89_0225C724(MsgData *, MessageFormat *, Window *, WiFiPlazaSystem *, u32);

void ov89_0225A148(void *arg0, s32 arg1);

void ov89_0225A148(void *arg0, s32 arg1) {
    ov89_0225C724(*(void **)((u8 *)arg0 + 0x30), *(void **)((u8 *)arg0 + 0x2C), arg0 + 0x34, **(WiFiPlazaSystem ***)arg0, arg1);
}

void ov89_0225C818(void *, u32);

void ov89_0225A160(u8 *arg0, u32 arg1);

void ov89_0225A160(u8 *arg0, u32 arg1) {
    ov89_0225C818(arg0 + 0x34, arg1);
}
