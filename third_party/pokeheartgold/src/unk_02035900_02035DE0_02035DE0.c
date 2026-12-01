#include "global.h"

#include "unk_02035900_work.h"

void sub_02035DE0(int netId);

// Asm-only on the DS (asm/unk_02035900_02035DE0.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void sub_02033AE0(CommRing *ring, void *buffer, s16 size);
u8 sub_02033FC4(u16 arg0);
u8 sub_0203993C(void);

// Resets the per-machine rings and the receive package of machine netId.
void sub_02035DE0(int netId) {
    CommunicationSystem *comm = _021D4140.sCommunicationSystem;
    int perMachine;

    comm->unk_696[netId] = 0;
    comm->unk_69E[netId] = 1;
    comm->unk_66C[netId] = 0;
    perMachine = comm->allocSize / (sub_02033FC4(sub_0203993C()) + 1);
    sub_02033AE0(&comm->unk_4B0[netId], &comm->unk_488[netId * perMachine], perMachine);
    sub_02033AE0(&comm->sendRingClient[netId], &comm->recvBufferRingServer[netId * perMachine], perMachine);
    comm->commRecvServer[netId].unk_0A = 0xEE;
    comm->commRecvServer[netId].unk_08 = 0xFFFF;
    comm->commRecvServer[netId].unk_04 = NULL;
    comm->commRecvServer[netId].unk_00 = 0;
}
#endif
