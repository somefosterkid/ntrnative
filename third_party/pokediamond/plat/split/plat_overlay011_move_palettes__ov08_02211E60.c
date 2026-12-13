#include "overlay011/move_palettes.h"

#include "constants/graphics.h"
#include "generated/pokemon_types.h"

extern ALIGN_4 const u16 sMovePaletteNormal[16];

extern ALIGN_4 const u16 sMovePaletteFighting[16];

extern ALIGN_4 const u16 sMovePaletteFlying[16];

extern ALIGN_4 const u16 sMovePalettePoison[16];

extern ALIGN_4 const u16 sMovePaletteGround[16];

extern ALIGN_4 const u16 sMovePaletteRock[16];

extern ALIGN_4 const u16 sMovePaletteBug[16];

extern ALIGN_4 const u16 sMovePaletteGhost[16];

extern ALIGN_4 const u16 sMovePaletteSteel[16];

extern ALIGN_4 const u16 sMovePaletteMystery[16];

extern ALIGN_4 const u16 sMovePaletteFire[16];

extern ALIGN_4 const u16 sMovePaletteWater[16];

extern ALIGN_4 const u16 sMovePaletteGrass[16];

extern ALIGN_4 const u16 sMovePaletteElectric[16];

extern ALIGN_4 const u16 sMovePalettePsychic[16];

extern ALIGN_4 const u16 sMovePaletteIce[16];

extern ALIGN_4 const u16 sMovePaletteDragon[16];

extern ALIGN_4 const u16 sMovePaletteDark[16];

extern ALIGN_4 const u16 sMovePaletteNone[16];

extern ALIGN_4 const u16 Unk_ov11_0221FBAC[18];

extern ALIGN_4 const u16 *const sMovePaletteTable[18];

void include_unk_ov11_0221FBAC();

void include_unk_ov11_0221FBAC();

const u16 *GetMoveTypePalette(int moveType)
{
    const u16 *paletteSourceAdr;

    if (moveType != -1) {
        paletteSourceAdr = sMovePaletteTable[moveType];
    } else {
        paletteSourceAdr = sMovePaletteNone;
    }

    return paletteSourceAdr;
}

void LoadMoveSelectPltt(PaletteData *paletteSys, enum PokemonType moveType, int unused, enum PaletteBufferID bufferID, int paletteDest)
{
    const u16 *paletteSource = GetMoveTypePalette(moveType);
    PaletteData_LoadBuffer(paletteSys, paletteSource, bufferID, PLTT_DEST(paletteDest), PALETTE_SIZE_BYTES);
}
