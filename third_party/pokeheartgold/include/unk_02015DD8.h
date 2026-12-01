#ifndef POKEHEARTGOLD_UNK_02015DD8_H
#define POKEHEARTGOLD_UNK_02015DD8_H

#include "global.h"

struct SoftwareSprite;
struct SoftwareSpriteTemplate;

struct SoftwareSprite *sub_02015F8C(const struct SoftwareSpriteTemplate *template);

NNSG2dSVec2 sub_02015FCC(struct SoftwareSprite *sprite);

NNSGfdTexKey sub_02016170(NNSG2dCharacterData *charsData);
NNSGfdPlttKey sub_02016184(int paletteSlot);
void sub_02016198(NNSG2dCharacterData *charsData, NNSGfdTexKey vramKey, NNSG2dImageProxy *proxy);
void sub_020161A8(NNSG2dPaletteData *paletteData, NNSGfdPlttKey vramKey, NNSG2dImagePaletteProxy *proxy);

#endif // POKEHEARTGOLD_UNK_02015DD8_H
