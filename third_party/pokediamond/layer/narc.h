#ifndef LAYER_NARC_H
#define LAYER_NARC_H

#include <nitro/types.h>

typedef struct NARC {
    FSFile file;
    union { u32 fatbStart; u32 btaf_start; };
    union { u32 fimgStart; u32 gmif_start; };
    union { u16 numFiles; u16 num_files; };
} NARC;

#endif // LAYER_NARC_H
