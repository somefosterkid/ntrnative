#ifndef POKEHEARTGOLD_LINK_BATTLE_COMM_STATE_H
#define POKEHEARTGOLD_LINK_BATTLE_COMM_STATE_H

#include "global.h"

struct BgConfig;
struct FieldBattleDTO;
struct PaletteData;
struct SavePalPad;
struct Window;

// Work of the link battle comm handshake (unk_02074E5C / ov12_02239C28).
typedef struct LinkBattleCommState {
    struct FieldBattleDTO *dto;
    struct BgConfig *bgConfig;
    struct Window *window;
    struct PaletteData *paletteData;
    struct SavePalPad *palPad[4];
    u8 sendBuffer[0x1000];
    u8 recvCount;
    u8 handshakeStep;
    u16 syncTimer;
    void *waitDial;
} LinkBattleCommState;

#endif // POKEHEARTGOLD_LINK_BATTLE_COMM_STATE_H
