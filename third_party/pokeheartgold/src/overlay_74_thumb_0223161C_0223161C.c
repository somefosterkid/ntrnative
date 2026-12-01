#include "global.h"

#include "overlay_74_wifi_state.h"

void ov74_02230590(void *arg);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov74_02231448(WMErrCode param0);
#define ov74_02231448() ov74_02231448((WMErrCode)0)
#else
void ov74_02231448();
#endif

s32 ov74_0223161C(void);

s32 ov74_0223161C(void) {
    if (WM_EndScan(ov74_02230590) != WM_ERRCODE_OPERATING) {
        ov74_02231448();
        return 0;
    }
    return 1;
}

void ov74_022305E4(void *arg);

WMbssDesc *ov74_02231100(void);

UnkStruct_ov97_022339EC *ov74_022311E8(void);

s32 ov74_02231638(void);

s32 ov74_02231638(void) {
    UnkStruct_ov97_022339EC *ssid;

    ssid = ov74_022311E8();
    if (WM_StartConnectEx(ov74_022305E4, ov74_02231100(), (u8 *)ssid, 1, 0U) != WM_ERRCODE_OPERATING) {
        ov74_02231448();
        return 0;
    }
    return 1;
}
