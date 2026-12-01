/* port/vcore piece 19: clear image, edge marking, fog, toon / highlight, antialiasing (docs/vcore.md, piece 19). OWNED BY PIECE 19: its own state lives here; the
 * functions other pieces call are declared in vc_shared.h. */
#ifndef VC_P19_H
#define VC_P19_H

#include "vc_types.h"

typedef struct VC_P19 {
  int unused; /* add the piece's state here */
} VC_P19;

struct VCoreState;
u32 vc_p19_fog_density(const struct VCoreState *s, u32 d15);
/* BWPORT_AA_INNER (antialiasing, p19 and p21): 1 (default) an unmarked opaque edge pixel with no 4-neighbour behind it stays
 * as drawn; 0 (a value starting with '0') = the old rule (alpha = its coverage, as if the clear plane lay behind). -1 = not read
 * yet (on). vc_aa_inner_init reads the variable once (vcore_create); tests set vc_aa_inner itself. */
extern int vc_aa_inner;
void vc_aa_inner_init(void);
int vc_aa_inner_on(void);

#endif
