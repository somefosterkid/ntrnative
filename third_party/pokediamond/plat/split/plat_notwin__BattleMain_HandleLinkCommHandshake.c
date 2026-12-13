/* BattleMain_HandleLinkCommHandshake: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_system.h"
#include "constants/battle.h"
#include "constants/communication/comm_error.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "heap.h"
#include "nitro/fs/file.h"
#include "overlay_manager.h"
#include "palette.h"
#include "render_window.h"
#include "screen_fade.h"
#include "struct_defs/link_battle_comm_state.h"
#include "unk_020363E8.h"
#include "unk_0207A6DC.h"

BOOL BattleMain_HandleLinkCommHandshake(ApplicationManager *appMan);

BOOL BattleMain_HandleLinkCommHandshake(ApplicationManager *appMan)
{
    LinkBattleCommState *linkBattleCommState = ApplicationManager_Data(appMan);

    CommManager_Dummy_02038A1C(HEAP_ID_BATTLE, linkBattleCommState->bgConfig);

    BOOL result = 0;

    switch (linkBattleCommState->handshakeStep) {
    case 0:
        ResetScreenMasterBrightness(DS_SCREEN_MAIN);
        linkBattleCommState->handshakeStep++;
        break;
    case 1:
        if (PaletteData_GetSelectedBuffersMask(linkBattleCommState->paletteData) == 0) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 2:
        CommTiming_StartSync(50);
        linkBattleCommState->handshakeStep++;
        break;
    case 3:
        if (CommTiming_IsSyncState(50)) {
            CommTiming_StartSync(51);
            linkBattleCommState->syncTimer = 0;
            linkBattleCommState->handshakeStep++;
        } else {
            linkBattleCommState->syncTimer++;

            if (linkBattleCommState->syncTimer > (60 * 30)) {
                CommManager_SetCommError(COMM_ERROR_RESET_SAVEPOINT);
            }
        }
        break;
    case 4:
        if (sub_0207A8F4(linkBattleCommState, 0x110) == 1) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 6:
        if (sub_0207A960(linkBattleCommState) == TRUE) {
            CommTiming_StartSync(52);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 7:
        if (sub_0207A988(linkBattleCommState) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 9:
        if (sub_0207A9CC(linkBattleCommState) == TRUE) {
            CommTiming_StartSync(53);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 10:
        if (sub_0207A9F8(linkBattleCommState) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 12:
        if (sub_0207AA38(linkBattleCommState) == TRUE) {
            CommTiming_StartSync(54);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 13:
        if (sub_0207AA5C(linkBattleCommState) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 15:
        if (sub_0207AAA0(linkBattleCommState) == TRUE) {
            CommTiming_StartSync(55);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 16:
        if (sub_0207AAC8(linkBattleCommState) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 18:
        if (sub_0207AAFC(linkBattleCommState) == TRUE) {
            CommTiming_StartSync(56);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 19:
        if (sub_0207AB58(linkBattleCommState) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 21:
        if ((linkBattleCommState->dto->battleType & BATTLE_TYPE_FRONTIER) == 0) {
            linkBattleCommState->handshakeStep = 33;
        } else {
            if (CommSys_CurNetId()) {
                CommTiming_StartSync(57);
                linkBattleCommState->handshakeStep++;
            } else if (sub_0207AB9C(linkBattleCommState, 1) == TRUE) {
                CommTiming_StartSync(57);
                linkBattleCommState->handshakeStep++;
            }
        }
        break;
    case 22:
        linkBattleCommState->recvCount = 1;

        if (CommSys_CurNetId()) {
            if (CommTiming_IsSyncState(57) == TRUE) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_0207ABD0(linkBattleCommState, 1, 57) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 24:
        if (CommSys_CurNetId()) {
            CommTiming_StartSync(58);
            linkBattleCommState->handshakeStep++;
        } else if (sub_0207AB9C(linkBattleCommState, 3) == TRUE) {
            CommTiming_StartSync(58);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 25:
        linkBattleCommState->recvCount = 1;

        if (CommSys_CurNetId()) {
            if (CommTiming_IsSyncState(58) == TRUE) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_0207ABD0(linkBattleCommState, 3, 58) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 27:
        if (CommSys_CurNetId()) {
            CommTiming_StartSync(59);
            linkBattleCommState->handshakeStep++;
        } else if (sub_0207AC28(linkBattleCommState, 1) == TRUE) {
            CommTiming_StartSync(59);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 28:
        linkBattleCommState->recvCount = 1;

        if (CommSys_CurNetId()) {
            if (CommTiming_IsSyncState(59) == TRUE) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_0207AC54(linkBattleCommState, 1, 59) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 30:
        if (CommSys_CurNetId()) {
            CommTiming_StartSync(60);
            linkBattleCommState->handshakeStep++;
        } else if (sub_0207AC28(linkBattleCommState, 3) == TRUE) {
            CommTiming_StartSync(60);
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 31:
        linkBattleCommState->recvCount = 1;

        if (CommSys_CurNetId()) {
            if (CommTiming_IsSyncState(60) == TRUE) {
                linkBattleCommState->handshakeStep++;
            }
        } else if (sub_0207AC54(linkBattleCommState, 3, 60) == TRUE) {
            linkBattleCommState->handshakeStep++;
        }
        break;
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
    case 20:
    case 23:
    case 26:
    case 29:
    case 32:
        if (linkBattleCommState->recvCount == CommSys_ConnectedCount()) {
            if (linkBattleCommState->handshakeStep == 20) {
                int i;

                for (i = 0; i < 4; i++) {
                    Heap_Free(linkBattleCommState->palPad[i]);
                }
            }

            linkBattleCommState->recvCount = 0;
            linkBattleCommState->syncTimer = 0;
            linkBattleCommState->handshakeStep++;

            if (linkBattleCommState->handshakeStep == 33) {
                PaletteData_StartFade(linkBattleCommState->paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, 0, 0, 16, 0);
            }
        } else {
            linkBattleCommState->syncTimer++;

            if (linkBattleCommState->syncTimer > (60 * 30)) {
                CommManager_SetCommError(COMM_ERROR_RESET_SAVEPOINT);
            }
        }
        break;
    case 33:
        if (PaletteData_GetSelectedBuffersMask(linkBattleCommState->paletteData) == 0) {
            result = 1;
            DestroyWaitDial(linkBattleCommState->waitDial);
            sub_02036378(0);
        }
        break;
    }

    return result;
}
