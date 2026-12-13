#include "math_util.h"

#include <nitro/math/crc.h>

#include "heap.h"

static u16 LCRNG_NextFrom(u32 *seed);

fx32 CalcSineDegrees(u16 degrees);

fx32 CalcCosineDegrees(u16 degrees);

fx32 CalcSineDegrees_Wraparound(u16 degrees);

fx32 CalcCosineDegrees_Wraparound(u16 degrees);

u16 CalcAngleRotationIdx(u16 degrees);

u16 CalcAngleRotationIdx_Wraparound(u16 degrees);

fx32 CalcSineDegrees_FX32(fx32 degrees);

fx32 CalcCosineDegrees_FX32(fx32 degrees);

/* dp81: D/P keeps this TU's statics in one .bss block at ov83_0223B888 (the unk_ gaps are other statics of D/P's TU) */
extern struct DPStatics_ov83_0223B888 {
    unsigned char unk_00[4];
    u32 sLCRNGState;
} ov83_0223B888;


u32 LCRNG_GetSeed();

void LCRNG_SetSeed(u32 seed)
{
    ov83_0223B888.sLCRNGState = seed;
}

u16 LCRNG_Next();


#define MT19937_N 624 // degree of recurrence (number of total words)
#define MT19937_M 397 // middle word offset
#define MT19937_W 32 // word size (number of bits)
#define MT19937_R 31 // separation point of a single word; number of bits of the lower bitmask
#define MT19937_F 1812433253 // additional initialization constant
#define MT19937_A 0x9908B0DF // coefficient of the rational normal form twist matrix
#define MT19937_B 0x9D2C5680 // tempering bitmask
#define MT19937_C 0xEFC60000 // tempering bitmask
#define MT19937_S 7 // tempering bitshift (masked against B)
#define MT19937_T 15 // tempering bitshift (masked against C)
#define MT19937_U 11 // tempering bitshift (not masked)
#define MT19937_L 18 // tempering bitshift (not masked)

#define MT19937_UMASK        (0xFFFFFFFF << MT19937_R)
#define MT19937_LMASK        (0xFFFFFFFF >> (MT19937_W - MT19937_R))
#define MT19937_DEFAULT_SEED 5489

u32 ARNG_Next(u32 seed);

#if defined(SDK_PORT) || defined(NONMATCHING)
u32 sMTRNGState[MT19937_N] __asm__("dp_plat_math_util_sMTRNGState") __attribute__((weak));
#else
static u32 sMTRNGState[MT19937_N];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
int sMTRNGIndex __asm__("dp_plat_math_util_sMTRNGIndex") __attribute__((weak)) = MT19937_N + 1;
#else
static int sMTRNGIndex = MT19937_N + 1;
#endif
extern u32 sMTRNGXor[2];

void MTRNG_SetSeed(u32 seed);

u32 MTRNG_Next();

void CreateAffineTransformationMatrix(MtxFx22 *matrix, u16 degrees, fx32 xScale, fx32 yScale, u8 mode);

static inline void CalcCrossProduct(const VecFx32 *a, const VecFx32 *b, VecFx32 *outResult)
{
    outResult->x = 0;
    outResult->y = 0;
    outResult->z = FX_Mul(a->x, b->y) - FX_Mul(b->x, a->y);
}

s32 ApproximateArcLength(s32 x0, s32 y0, s32 x1, s32 y1, u32 unused);

s32 CalcRadialAngle(u16 radius, s32 distance);

u32 SumBytes(const void *data, u32 size);

void EncodeData(void *data, u32 size, u32 seed);

void DecodeData(void *data, u32 size, u32 seed);

u16 LCRNG_NextFrom(u32 *seed);

#if defined(SDK_PORT) || defined(NONMATCHING)
MATHCRC16Table *sCRC16Table __asm__("dp_plat_math_util_sCRC16Table") __attribute__((weak)) = NULL;
#else
static MATHCRC16Table *sCRC16Table = NULL;
#endif

u16 CalcCRC16Checksum(const void *data, u32 dataLen);

void InitCRC16Table(enum HeapID heapID);
