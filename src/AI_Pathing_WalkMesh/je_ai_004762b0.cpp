// Function: je_ai_004762b0
// Address:  0x004762b0 (412 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:39:09.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004762b0
/*
 * Notes:
 * CWalkGrid::GetNeighbor resolves one of six hex-grid neighbours of a cell id. this+0x08 holds the row count and this+0x0C the column count; row = id/cols and col = id%cols both come from a single unsigned div, because the id parameter is unsigned (MSVC emits div, not idiv) while row and col stay int, which is why the %2 tests appear as the sign-corrected and 0x80000001 / dec / or 0xFFFFFFFE / inc idiom instead of a plain test al,1. Rows are stored back to back with an odd row shifted half a cell to the right, so SE/SW add the row stride plus a +/-1 column fixup chosen by row parity, NE/NW subtract it the same way, and E/W are plain +/-1. The function returns -1 whenever the neighbour falls off the map: id == 0xFFFFFFFF, the column sits on the edge the direction needs (col == cols-1 for E/SE/NE, col == 0 for W/SW/NW), or the row is above/below the map (row <= 0 for the north moves, row >= rows-1 for the south moves). Case 0 additionally rejects an odd row at the last column, because that cell has no south-east neighbour in a right-shifted layout. MSVC 2003 gives the single exit variable EDI, dir EBP, the row count EBX and the column count ECX, which is why all four callee-saved registers are pushed before the switch dispatch. Callers are the AI walkmesh pathing code, so a -1 return means 'no such neighbour, stop expanding this direction'.
 */

#include "je_common.h"

// Hex-grid walkmesh cell map. Rows are stored back to back with an odd-row
// half-cell shift to the right, so the six hex directions mix a row step with
// a column fixup that depends on row parity.
struct CWalkGrid {
    char pad[8];
    int m_nRows;   // +0x08
    int m_nCols;   // +0x0C

    int GetNeighbor(unsigned int id, int dir);
};

int CWalkGrid::GetNeighbor(unsigned int id, int dir)
{
    int result = -1;

    if (id != (unsigned int)-1) {
        int rows = m_nRows;
        int cols = m_nCols;
        int row = id / cols;
        int col = id % cols;

        switch (dir) {
        case 0: // south-east
            if (col != cols - 1) {
                if (row >= rows - 1)
                    break;
                if (row % 2 == 0) {
                    result = id + cols;
                    break;
                }
                result = id + cols + 1;
                break;
            }
            if (row % 2 != 0)
                break;
            if (row >= rows - 1)
                break;
            result = id + cols;
            break;

        case 1: // east
            if (col == cols - 1)
                break;
            result = id + 1;
            break;

        case 2: // north-east
            if (row <= 0)
                break;
            if (col != cols - 1) {
                if (row % 2 == 0) {
                    result = id - cols;
                    break;
                }
                result = id - cols + 1;
                break;
            }
            if (row % 2 != 0)
                break;
            result = id - cols;
            break;

        case 3: // north-west
            if (col > 0) {
                if (row <= 0)
                    break;
                if (row % 2 != 0) {
                    result = id - cols;
                    break;
                }
                result = id - cols - 1;
                break;
            }
            if (row % 2 == 0)
                break;
            result = id - cols;
            break;

        case 4: // west
            if (col <= 0)
                break;
            result = id - 1;
            break;

        case 5: // south-west
            if (col > 0) {
                if (row >= rows - 1)
                    break;
                if (row % 2 != 0) {
                    result = id + cols;
                    break;
                }
                result = id + cols - 1;
                break;
            }
            if (row % 2 == 0)
                break;
            if (row >= rows - 1)
                break;
            result = id + cols;
            break;
        }
    }

    return result;
}
