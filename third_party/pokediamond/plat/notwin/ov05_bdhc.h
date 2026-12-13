/* D/P BDHC types (k4e/k4f): the shared layout of the hand-C BDHC pieces and the BDHC loader drafts */
#ifndef DP_NOTWIN_OV05_BDHC_H
#define DP_NOTWIN_OV05_BDHC_H

#include <nitro.h>

#include "narc.h"

/* D/P BDHC: the older collision format (plates are triangles with 3 points, a per-map grid of cells -> strips ->
 * access list of plate indices); Platinum's BDHC has (x, z) bounding boxes and per-plate constants instead. */

#define BDHC_NEW_OBJECT_HEIGHT_CANDIDATES_ARRAY_SIZE 10
#define BDHC_BUFFER_SIZE 0x9000

enum BDHCSubTask {
    BDHC_LOADER_SUBTASK_PREPARE_FILE_LOAD = 0,
    BDHC_LOADER_SUBTASK_LOAD_FILE,
    BDHC_LOADER_SUBTASK_END_TASK,
};

typedef struct BDHCGrid {
    u16 width;
    u16 height;
    fx32 originX;
    fx32 originZ;
    fx32 unk_0C;
    fx32 unk_10;
    fx32 cellWidth;
    fx32 cellDepth;
} BDHCGrid;

typedef struct BDHCGridCell {
    u16 stripsCount;
    u16 firstStripIndex;
} BDHCGridCell;

typedef struct BDHCPlate {
    u16 pointIndices[3];
    u16 normalIndex;
    fx32 constant;
} BDHCPlate;

/* 10 bytes in the file: the 32-bit fields are stored as two halves */
typedef struct BDHCStrip {
    u16 accessListElementCount;
    u16 scanlineLow;
    u16 scanlineHigh;
    u16 accessListStartIndexLow;
    u16 accessListStartIndexHigh;
} BDHCStrip;

#define BDHC_STRIP_HALFWORDS 5

typedef struct BDHC {
    BDHCGrid *grid;
    BDHCPlate *plates;
    BDHCGridCell *gridCells;
    u16 *strips;
    VecFx32 *points;
    VecFx32 *normals;
    u16 *accessList;
    BOOL loaded;
} BDHC;

typedef struct BDHCHeader {
    int pointsCount;
    int normalsCount;
    int platesCount;
    int gridCellsCount;
    int accessListSize;
    int stripsSize;
    int stripsCount;
} BDHCHeader;

typedef struct BDHCLoaderTaskContext {
    u8 dummy00[0x48];
    int dummy48;
    BDHCHeader bdhcHeader;
    BOOL dummy68;
    u8 currentSubTask;
    u8 dummy6D[0x98 - 0x6D];
    u8 *buffer;
    BDHC *bdhc;
    BOOL killLoadTask;
    BOOL *loadTaskRunning;
    NARC *landDataNARC;
    int dummyAC;
    BOOL *mapModelLoadTaskRunning;
} BDHCLoaderTaskContext;

typedef struct BDHCCandidateObjectHeight {
    fx32 val;
    int dummy04;
    int dummy08;
} BDHCCandidateObjectHeight;

#endif /* DP_NOTWIN_OV05_BDHC_H */
