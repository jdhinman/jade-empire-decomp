// Function: je_crt_004747b0
// Address:  0x004747b0 (292 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:04:33.041Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004747b0
/*
 * Notes:
 * CPathGrid::AllocateGrid (Engine_Runtime_CRT.cpp, 0x004747b0, 292 bytes) frees existing navigation/pathfinding grid buffers and reallocates all grid tables for a new (nWidth x nHeight) layout, initializing sentinel and zero states.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CPathGrid* instance:
 *   - +0x04: m_nWidth (int32_t) grid width / primary count.
 *   - +0x08: m_nHeight (int32_t) grid height / secondary count.
 *   - +0x0C: m_pCells (int32_t*) flat nWidth * nHeight cell index table, initialized to -1.
 *   - +0x10: m_pColumns (SPathGridSpan*) array of nWidth 24-byte descriptors, zero-initialized.
 *   - +0x14: m_pRows (SPathGridSpan*) array of nHeight 24-byte descriptors, zero-initialized.
 *   - +0x18: m_pRowIndices (int32_t*) array of nWidth int32_t entries, initialized to -1.
 *   - +0x1C: m_pVisited (uint8_t*) array of nWidth visited flag bytes, zero-initialized.
 * - nWidth, nHeight (int32_t): dimensions of the grid to allocate.
 * 
 * Algorithm & Side Effects:
 * Deletes and reallocates m_pCells[nWidth * nHeight] filled with -1; updates m_nWidth and m_nHeight; deletes and reallocates m_pColumns[nWidth] and m_pRows[nHeight] (24 bytes per element, zeroed via memset); deletes and reallocates m_pRowIndices[nWidth] filled with -1; deletes and reallocates m_pVisited[nWidth] zeroed via memset; returns the newly allocated m_pCells pointer.
 * 
 * Compiler Codegen Notes:
 * Using 24-byte SPathGridSpan arrays makes MSVC 7.1 (/O2) emit lea r, [r+r*2]; add r,r; add r,r; add r,r for both column and row byte counts, and /Oi intrinsic memset expands into inline rep stosd + rep stosb sequences across all 107 instructions.
 */

#include "je_common.h"

struct SPathGridSpan {
    uint32_t m_aData[6];
};

class CPathGrid {
public:
    uint32_t m_nField00;
    int32_t m_nWidth;
    int32_t m_nHeight;
    int32_t* m_pCells;
    SPathGridSpan* m_pColumns;
    SPathGridSpan* m_pRows;
    int32_t* m_pRowIndices;
    uint8_t* m_pVisited;

    int32_t* AllocateGrid(int32_t nWidth, int32_t nHeight);
};

int32_t* CPathGrid::AllocateGrid(int32_t nWidth, int32_t nHeight) {
    delete[] m_pCells;
    int32_t nTotal = nWidth * nHeight;
    m_pCells = new int32_t[nTotal];
    for (int32_t i = 0; i < nTotal; ++i) {
        m_pCells[i] = -1;
    }

    m_nWidth = nWidth;
    m_nHeight = nHeight;

    delete[] m_pColumns;
    delete[] m_pRows;

    m_pColumns = new SPathGridSpan[nWidth];
    m_pRows = new SPathGridSpan[nHeight];
    memset(m_pColumns, 0, nWidth * sizeof(SPathGridSpan));
    memset(m_pRows, 0, nHeight * sizeof(SPathGridSpan));

    delete[] m_pRowIndices;
    m_pRowIndices = new int32_t[nWidth];
    for (int32_t i = 0; i < nWidth; ++i) {
        m_pRowIndices[i] = -1;
    }

    delete[] m_pVisited;
    m_pVisited = new uint8_t[nWidth];
    memset(m_pVisited, 0, nWidth);

    return m_pCells;
}
