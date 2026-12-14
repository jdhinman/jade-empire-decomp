// Function: je_game_004adfd0
// Address:  0x004adfd0 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:50:25.972Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004adfd0
/*
 * Notes:
 * Queries whether a fog-of-war (FOW) cell at integer grid coordinates (nX, nY) has been revealed in CArea::GetFOWCellByCellIndex (carea.cpp).
 * 
 * Parameters & Struct Layout:
 * - this (CArea* in ECX): uint32_t** m_ppFOWGrid (+0x190, row-major array of 32-bit bitmask rows), int m_nFOWWidth (+0x194), int m_nFOWHeight (+0x198).
 * - nX, nY (int): zero-based column and row indices into the FOW grid.
 * - g_pDebugSystem (global CDebugSystem*): CAssertHandler* m_pAssertHandler at +0x8.
 * - Return value (int): non-zero bitmask (1 << (nX & 31)) if the cell is revealed, or 0 if uninitialized, out of bounds, or unrevealed.
 * 
 * Algorithm & Side Effects:
 * - Returns 0 immediately if m_ppFOWGrid is NULL.
 * - Asserts nX >= 0 && nY >= 0 via g_pDebugSystem->m_pAssertHandler->AssertFailed(0xd13, ".\\carea.cpp", ...).
 * - Returns 0 if nY >= m_nFOWHeight or nX >= m_nFOWWidth.
 * - Computes word index (nX >> 5) and bit mask (1 << (nX & 31)) and returns m_ppFOWGrid[nY][nX >> 5] & (1 << (nX & 31)).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 keeps the early m_ppFOWGrid == NULL return before pushing EBX/ESI, uses signed sar edx, 5 for nX >> 5 and and ecx, 0x1f / shl esi, cl for the bit mask.
 */

#include "je_common.h"

struct CAssertHandler {
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssertHandler;
};

extern CDebugSystem* g_pDebugSystem;

class CArea {
public:
    unsigned char m_pad00[0x190];
    uint32_t** m_ppFOWGrid;
    int m_nFOWWidth;
    int m_nFOWHeight;

    int GetFOWCellByCellIndex(int nX, int nY);
};

int CArea::GetFOWCellByCellIndex(int nX, int nY) {
    if (m_ppFOWGrid == NULL) {
        return 0;
    }
    if (nX < 0 || nY < 0) {
        g_pDebugSystem->m_pAssertHandler->AssertFailed(
            0xd13, ".\\carea.cpp", "GetFOWCellByCellIndex(): Invalid values. Need Engine/Tool Assert!");
    }
    if (nY >= m_nFOWHeight || nX >= m_nFOWWidth) {
        return 0;
    }
    return m_ppFOWGrid[nY][nX >> 5] & (1 << (nX & 0x1f));
}
