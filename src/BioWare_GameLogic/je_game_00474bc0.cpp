// Function: je_game_00474bc0
// Address:  0x00474bc0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:55:49.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474bc0
/*
 * Notes:
 * Subsystem: Game Logic / Animation Transition Table (BioWare_GameLogic.cpp).
 * Role: CAnimTransitionTable::GetNthValidColumn scans a single row of a 2D integer lookup table and returns the column index of the Nth non-empty (entry != -1) cell, or -1 if fewer than nTargetIndex + 1 valid entries exist in that row.
 * 
 * Parameters & Struct Layout (__thiscall, ret 0x8):
 * - this (ECX): CAnimTransitionTable
 *   +0x00: m_nFlags (uint32_t)
 *   +0x04: m_nNumRows (int)
 *   +0x08: m_nNumColumns (int) — row stride and column count
 *   +0x0C: m_pEntries (int*) — flat row-major matrix of m_nNumRows * m_nNumColumns entries, where -1 marks an empty slot
 * - nRow (int): 0-based row index to scan.
 * - nTargetIndex (int): 0-based ordinal among valid (non-(-1)) entries in the row.
 * 
 * Algorithm & Codegen:
 * Initializes nCol = 0, nResult = -1, nValidCount = 0, and computes pRow = m_pEntries + nRow * m_nNumColumns. Loops while (nResult == -1 && nCol < m_nNumColumns): for each entry != -1, sets nResult = nCol when nValidCount == nTargetIndex and increments nValidCount; always increments nCol. Placing nResult == -1 first lets MSVC 7.1 (/O2 /G7) omit the pre-loop bounds test, check nCol < m_nNumColumns at loop entry (cmp edx, esi; jge), and test nResult == -1 at loop latch (cmp eax, -1; je), with exact register coloring (esi=m_nNumColumns, ecx=pRow, edx=nCol, edi=nValidCount, ebx=nTargetIndex, eax=nResult).
 */

#include "je_common.h"

class CAnimTransitionTable {
public:
    uint32_t m_nFlags;
    int m_nNumRows;
    int m_nNumColumns;
    int* m_pEntries;

    int GetNthValidColumn(int nRow, int nTargetIndex);
};

int CAnimTransitionTable::GetNthValidColumn(int nRow, int nTargetIndex) {
    int nCol = 0;
    int nResult = -1;
    int nValidCount = 0;
    int* pRow = m_pEntries + nRow * m_nNumColumns;
    while (nResult == -1 && nCol < m_nNumColumns) {
        if (pRow[nCol] != -1) {
            if (nValidCount == nTargetIndex) {
                nResult = nCol;
            }
            nValidCount++;
        }
        nCol++;
    }
    return nResult;
}
