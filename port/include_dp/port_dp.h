// port/include_dp/port_dp.h: the PC build's prefix header for Pokemon Diamond/Pearl (the D/P fork's C, build/pokediamond:
// tools/pokedp_gen.py, tools/pokedp_cc.py: -include port_dp.h before every file's own lines), as port_hgss.h is for
// HeartGold. Two kinds of file read it: pret D/P's C, and (BWPORT_DP_PLAT) the Platinum pieces, which then include
// their names/<piece>.h and Platinum's pch. The SDK spellings libntr (TwlSDK 5) and lib/nnsys spell otherwise or lack
// go here or, when Platinum and HeartGold share them, in port/include_gen4. Behind the meson option `dp` (off).
#ifndef BWPORT_PORT_DP_H
#define BWPORT_PORT_DP_H

// win64: libntr's nitro/types.h makes u32/s32 unsigned long/long there (Black's choice); the D/P tree's types.h has them as
// int, as Linux's SDK_BUILD_LINUX does. Both are 32 bits; only the one spelling may exist (typedef redefinition otherwise)
#if defined(_WIN32) && !defined(SDK_BUILD_LINUX)
#define SDK_BUILD_LINUX
#endif

#include <nitro.h>
#include <nnsys.h>
#include "nnsys_gen4.h"

// u64/s64 are 4-aligned in the game's structs, as MWCC lays them out on the DS (port_hgss.h has the same rule)
_Static_assert(_Alignof(u64) == 4 && _Alignof(s64) == 4 && sizeof(u64) == 8, "u64/s64: the DS's 4-byte alignment");

#include <stdint.h>
#undef HW_DTCM
#define HW_DTCM ((uintptr_t)SDK_AUTOLOAD_DTCM_START)

// the V-blank waits and the resets: the port's hooks, as port_hgss.h's (port/src/main_threads.c, reset.c)
void PortDp_WaitIrq(BOOL clear, OSIrqMask irqFlags);
#define OS_WaitIrq(clear, irqFlags) PortDp_WaitIrq(clear, irqFlags)
void PORT_ResetSystem(u32 parameter, const char *caller);
#define OS_ResetSystem(parameter) PORT_ResetSystem(parameter, __func__)
// Platinum's name for the D/P build's GF_ASSERT failure call (G3X_ResetMtxStack_2: tools/pokedp_cc.py's PRAGMAS)
#define ErrorHandling_AssertFail GF_AssertFail


// the online side is stubbed: lib/dwc's and lib/nitrowifi's socket structs are untagged names (port_plat.h's lines)
typedef struct SOCInAddr SOCInAddr;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct SOCHostEnt SOCHostEnt;
typedef struct SOCSockAddr SOCSockAddr;

// NitroSystem 2007's struct for a model set's dictionary data (lib/nnsys reads the offset itself)
typedef struct {
    u32 offset;
} NNSG3dResDictMdlSetData;

// the same: a model's material dictionary
typedef struct {
    u32 offset;
} NNSG3dResDictMatData;

// Diamond and Pearl are one module: the version is a value (port/game/game_table.c sets it before the game starts)
extern int gPortDpVersion;
#define PORT_DP_DIAMOND (gPortDpVersion == 10)   // VERSION_DIAMOND
#ifndef BWPORT_DP_PLAT
// pret's spellings (its include/nitro, left out)
struct Mtx22 { fx32 _00, _01, _10, _11; };   // (MtxFx22's and VecFx32's tags there: math_util.c)
struct Vecx32 { fx32 x, y, z; };
#define OS_DTCM        DpOsDtcm        // game_init.h's own struct (libntr has the SDK's)
#define OS_IE_VBLANK   OS_IE_V_BLANK
#define OS_IE_HBLANK   OS_IE_H_BLANK
#define mapingType     mappingType     // NNSG2dCharacterData's field
#define MIC_SamplingData MICAutoParam_
#endif

// a pad array sized from the DS size of its members goes negative once they hold 8-byte pointers (port_hgss.h)
#define PORT_PAD(n) ((n) > 0xFFFF ? 1 : (n))

#ifndef FX32_INT_SHIFT
#define FX32_INT_SHIFT FX32_SHIFT      // NitroSDK 3's name
#endif
#ifndef FX32_MUL
#define FX32_MUL(a, b) FX_Mul(a, b)
#endif
#ifndef ALIGN_4
#define ALIGN_4 __attribute__((aligned(4)))   // (Platinum's pch: struct_defs/species.h and item.h are read without it too)
#endif

#ifndef GX_PLANEMASK_ALL
#define GX_PLANEMASK_ALL 0x1f
#endif

// FS_OVERLAY_ID(name): on the DS the address of the linker's SDK_OVERLAY_<name>_ID; here the overlay's number from
// arm9.lsf (tools/pokedp_gen.py's gen/dp_overlay_ids.h defines SDK_OVERLAY_OVERLAY_NN_ID). A piece's Platinum overlay
// name reaches it through its names header's SDK_OVERLAY_<plat name>_ID define. FS_EXTERN_OVERLAY declares nothing used
#include "dp_overlay_ids.h"
#undef FS_OVERLAY_ID
#define FS_OVERLAY_ID(name) ((u32)(SDK_OVERLAY_##name##_ID))
#undef FS_EXTERN_OVERLAY
#define FS_EXTERN_OVERLAY(name) extern char PortDp_Overlay_##name
#ifdef BWPORT_DP_PLAT
// a piece's Platinum overlay names D/P lacks (only in the TU's dead tables): SDK_OVERLAY_INVALID_ID (gen/dp_plat_overlays.h)
#include "dp_plat_overlays.h"
#endif

#ifndef BWPORT_DP_PLAT
// pret D/P's MW-only spellings (include-mw/code16.h, code32.h, function_target.h: thumb/ARM pragmas, enum width)
#define ENUMS_ALWAYS_INT_ON
#define ENUMS_ALWAYS_INT_OFF
#define ENUMS_ALWAYS_INT_RESET
#define ALIGN(num) __attribute__((aligned(num)))
// MWCC lets the code take a register variable's address (filesystem.c and 3 more files); a hint only, so dropped
#define register
#endif

// tools/pokedp_assets.py's blanks (zeros the ROM fills at start) stay in plain writable data, not .bss, which an overlay load zeroes:
// `__attribute__((section(BWPORT_DATA_SECTION)))`. Mach-O names a section with its segment
#ifdef __APPLE__
#define BWPORT_DATA_SECTION "__DATA,__data"
#else
#define BWPORT_DATA_SECTION ".data"
#endif

#endif // BWPORT_PORT_DP_H
