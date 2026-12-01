#include "global.h"

#include "fx_util.h"
#include "overlay_01_loaded_map.h"

typedef struct {
    fx32 height;
    s32 unk4;
    s32 unk8;
} MeshHit;

BOOL ov01_021FAD1C(const BdhcPoint *a, const BdhcPoint *b, const BdhcPoint *p);

void ov01_021FAD6C(const Bdhc *mesh, u16 faceIdx, BdhcPoint *out);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov01_021FAD9C(const Bdhc *mesh, u16 faceIdx, VecFx32 *out);
#else
void ov01_021FAD9C(const Bdhc *mesh, int faceIdx, VecFx32 *out);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov01_021FADBC(const Bdhc *mesh, u16 faceIdx, fx32 *out);
#else
void ov01_021FADBC(const Bdhc *mesh, int faceIdx, fx32 *out);
#endif

void ov01_021FADD4(MeshHit *hits);

int ov01_021FADEC(const BdhcStrip *table, const u16 count, fx32 key, u16 *out);

int ov01_021FAE50(int mode, fx32 arg1, fx32 x, fx32 z, const Bdhc *mesh, fx32 *out);

int ov01_021FAE50(int mode, fx32 arg1, fx32 x, fx32 z, const Bdhc *mesh, fx32 *out) {
    MeshHit hits[10];
    BdhcPoint corners[2];
    VecFx32 normal;
    BdhcPoint query;
    fx32 planeConst;
    u16 bucketIdx;
    int validCount;
    u16 j;
    int bestIdx;
    u16 i;

    if (mesh->loaded == 0) {
        return FALSE;
    }
    query.x = x;
    query.z = z;
    validCount = 0;
    ov01_021FADD4(hits);
    {
        BdhcStrip *buckets = mesh->strips;
        if (!ov01_021FADEC(buckets, (u16)mesh->stripsCount, query.z, &bucketIdx)) {
            return validCount;
        }
        {
            u16 count = buckets[bucketIdx].count;
            u16 start = buckets[bucketIdx].offset;
            for (j = 0; j < count; j++) {
                int faceIdx = mesh->accessList[start + j];
                ov01_021FAD6C(mesh, faceIdx, corners);
                if (ov01_021FAD1C(&corners[0], &corners[1], &query) == 1) {
                    ov01_021FAD9C(mesh, faceIdx, &normal);
                    ov01_021FADBC(mesh, faceIdx, &planeConst);
                    hits[validCount].height = FX_Div(-(planeConst + (FX_Mul(normal.x, query.x) + FX_Mul(normal.z, query.z))), normal.y);
                    validCount++;
                    if (validCount >= 10) {
                        break;
                    }
                }
            }
        }
    }
    if (validCount > 1) {
        bestIdx = 0;
        switch (mode) {
        case 1: {
            fx32 best = 0xFF000000;
            u16 k;
            for (k = 0; k < validCount; k++) {
                if (best < hits[k].height) {
                    best = hits[k].height;
                    bestIdx = k;
                }
            }
            break;
        }
        case 2: {
            u16 k;
            fx32 best = 0x01000000;
            for (k = 0; k < validCount; k++) {
                if (best > hits[k].height) {
                    best = hits[k].height;
                    bestIdx = k;
                }
            }
            break;
        }
        case 0:
        default: {
            fx32 bestDist = FX_Max(arg1, hits[0].height) - FX_Min(arg1, hits[0].height);
            for (i = 1; i < validCount; i++) {
                fx32 dist = FX_Max(arg1, hits[i].height) - FX_Min(arg1, hits[i].height);
                if (bestDist > dist) {
                    bestDist = dist;
                    bestIdx = i;
                }
            }
            break;
        }
        }
        *out = hits[bestIdx].height;
        return TRUE;
    }
    if (validCount == 1) {
        *out = hits[0].height;
        return TRUE;
    }
    if (validCount != 0) {
        *out = hits[0].height;
        return TRUE;
    }
    return FALSE;
}
