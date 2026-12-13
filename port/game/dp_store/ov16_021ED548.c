// ov16_021ED548 (with the label ov16_021ED54C the decomp's split puts inside it: the asm pushes r3-r4/lr and reserves a
// word at 0x021ED548, then the body starts at 0x021ED54C; no caller enters at the second label). Stands for
// arm9/overlays/16/asm/ov16_021ED548.s: the Pokedex's cursor transform, called through the graphics handle at the
// first word of its argument, the other three register arguments and the first stack argument passed on.
#include "applications/pokedex/pokedex_graphics.h"

void ov16_021ED548(PokedexGraphicData **graphics, int x, int y, int width, int height)
{
    PokedexGraphics_TransformCursor(*graphics, x, y, width, height);
}
