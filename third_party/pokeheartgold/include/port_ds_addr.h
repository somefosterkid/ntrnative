#ifndef POKEHEARTGOLD_PORT_DS_ADDR_H
#define POKEHEARTGOLD_PORT_DS_ADDR_H

#include "global.h"

// PC only: a host pointer saved into a DS-sized (4 byte) slot is stored as a DS address (0x02000000 + the offset in
// the emulated main memory), so the saved bytes do not depend on where the binary is loaded. Defined by the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
u32 PortHg_DsAddr(const void *host);
void *PortHg_HostAddr(u32 dsAddr);
#endif

#endif // POKEHEARTGOLD_PORT_DS_ADDR_H
