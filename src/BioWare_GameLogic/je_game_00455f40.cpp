// Function: je_game_00455f40
// Address:  0x00455f40 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:54:52.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00455f40
/*
 * Notes:
 * CFactionReputationTable::GetReputation(int nFactionA, int nFactionB) looks up a byte-sized reputation value in a 2D faction reputation matrix, returning neutral (`50` / `0x32`) for any out-of-range coordinates (`BioWare_GameLogic.cpp`).
 * 
 * Parameters and object layout:
 * - Implicit `this` (`ECX`): `CFactionReputationTable*`:
 *   - `+0x00`: `unsigned short m_nNumColumns` (stride width per row).
 *   - `+0x02`: `unsigned short m_nNumRows` (maximum valid row index).
 *   - `+0x04`: `unsigned char* m_pTable` (flat row-major byte array).
 * - Stack arguments (`ret 0x8`): `nFactionA` (`[esp+0x4]`, 1-based column index) and `nFactionB` (`[esp+0x8]`, 0-based row index).
 * 
 * Algorithm and edge cases:
 * 1. Returns `50` (`0x32`, neutral reputation) if `nFactionA < 1` or `nFactionB < 0`.
 * 2. Returns `50` if `nFactionA - 1 > m_nNumColumns` or `nFactionB > m_nNumRows` (using inclusive upper bounds against the zero-extended 16-bit dimensions).
 * 3. Computes `m_pTable[nFactionB * m_nNumColumns + nFactionA - 1]` and returns the byte in `AL`.
 * 
 * Codegen notes:
 * MSVC .NET 2003 (`/O2`) shrink-wraps `push edi` after the lower-bound checks so the upper-bound failure path emits `pop edi; mov al, 0x32; pop esi; ret 0x8` while the lower-bound failure path emits `mov al, 0x32; pop esi; ret 0x8`, and folds the `- 1` column adjustment into the `[eax+edx*1-0x1]` addressing mode.
 */

class CFactionReputationTable
{
public:
    unsigned short m_nNumColumns;
    unsigned short m_nNumRows;
    unsigned char* m_pTable;

    unsigned char GetReputation(int nFactionA, int nFactionB);
};

unsigned char CFactionReputationTable::GetReputation(int nFactionA, int nFactionB)
{
    if (nFactionA < 1 || nFactionB < 0)
    {
        return 50;
    }

    if (nFactionA - 1 > m_nNumColumns || nFactionB > m_nNumRows)
    {
        return 50;
    }

    return m_pTable[nFactionB * m_nNumColumns + nFactionA - 1];
}
