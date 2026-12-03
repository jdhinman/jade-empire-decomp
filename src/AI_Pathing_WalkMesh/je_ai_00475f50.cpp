// Function: je_ai_00475f50
// Address:  0x00475f50 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:59:54.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00475f50
/*
 * Notes:
 * Computes the L1 Manhattan grid distance (|colA - colB| + |rowA - rowB|) between two linear walkmesh/pathfinding cell indices using m_nGridStride (+0x0C) cells per row. Used as a fast admissible integer heuristic during Jade Empire AI grid and walkmesh A* path queries; modders constructing custom navigation grids must ensure m_nGridStride (+0x0C) is initialized to a positive row width prior to invocation to avoid hardware divide-by-zero traps.
 */

#include "je_common.h"

struct OdysseyPathGrid {
    uint32_t vtableOrType;
    uint32_t width;
    uint32_t height;
    uint32_t gridStride;

    int sub_00475f50(uint32_t cellA, uint32_t cellB);
};

int OdysseyPathGrid::sub_00475f50(uint32_t cellA, uint32_t cellB) {
    uint32_t stride = gridStride;
    int colDiff = (int)(cellA % stride) - (int)(cellB % stride);
    if (colDiff < 0) {
        colDiff = -colDiff;
    }
    int rowDiff = (int)(cellA / stride) - (int)(cellB / stride);
    if (rowDiff < 0) {
        rowDiff = -rowDiff;
    }
    return rowDiff + colDiff;
}
