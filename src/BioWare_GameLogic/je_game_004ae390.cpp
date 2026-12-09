// Function: je_game_004ae390
// Address:  0x004ae390 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:30:49.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae390
/*
 * Notes:
 * CVisibilityGrid::AllocateGrid() (0x004ae390, 231 bytes) frees any existing 2D bitmask grid and allocates a zero-initialized row-major 32-bit bitmask matrix sized m_nGridHeight by ceil(m_nGridWidth / 32.0f) in BioWare_GameLogic.cpp.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> ebx): CVisibilityGrid / area fog-of-war or line-of-sight grid instance.
 *   - +0x190 (uint32_t** m_ppRowMasks): dynamically allocated array of row pointers.
 *   - +0x194 (int32_t m_nGridWidth): grid width in cells (bits per row).
 *   - +0x198 (int32_t m_nGridHeight): grid height in rows.
 * - ClearGrid (0x004ae330): releases any previously allocated row arrays before reallocation.
 * 
 * Algorithm & Side Effects:
 * 1. Calls ClearGrid() to tear down existing storage.
 * 2. Converts m_nGridHeight and m_nGridWidth to float and returns early if either is 0.0f.
 * 3. Computes nDwordsPerRow = (int32_t)ceil((float)m_nGridWidth / 32.0f) via CRT ceil (0x006b43f0).
 * 4. Allocates m_ppRowMasks = new uint32_t*[m_nGridHeight] via operator new (0x006b27aa).
 * 5. For each row 0..m_nGridHeight-1, allocates new uint32_t[nDwordsPerRow] and zeroes it with memset(m_ppRowMasks[i], 0, nDwordsPerRow * 4).
 * 
 * Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7: fWidth / 32.0f strength-reduces to fmul 0.03125f, the (int32_t) cast emits inline x87 control-word truncation (fnstcw/or ah,0xc/fldcw/fistp/fldcw), and memset expands inline to rep stosd + rep stosb with the byte count hoisted into ebp.
 */

#include <math.h>
#include <string.h>

class CVisibilityGrid {
public:
    uint8_t    m_pad00[0x190];
    uint32_t** m_ppRowMasks;
    int32_t    m_nGridWidth;
    int32_t    m_nGridHeight;

    void ClearGrid();
    void AllocateGrid();
};

void CVisibilityGrid::AllocateGrid() {
    ClearGrid();

    if ((float)m_nGridHeight == 0.0f) {
        return;
    }

    float fWidth = (float)m_nGridWidth;
    if (fWidth == 0.0f) {
        return;
    }

    int32_t nDwordsPerRow = (int32_t)ceil(fWidth / 32.0f);
    m_ppRowMasks = new uint32_t*[m_nGridHeight];
    for (int32_t i = 0; i < m_nGridHeight; ++i) {
        m_ppRowMasks[i] = new uint32_t[nDwordsPerRow];
        memset(m_ppRowMasks[i], 0, nDwordsPerRow * sizeof(uint32_t));
    }
}
