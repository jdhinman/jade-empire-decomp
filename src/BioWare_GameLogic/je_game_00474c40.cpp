// Function: je_game_00474c40
// Address:  0x00474c40 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:03:42.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474c40
/*
 * Notes:
 * Sets the fixed-width 24-byte row label for a row index in an Aurora engine game table (`CGameTable::SetRowLabel`, 93 bytes at 0x00474c40, called during table loading/setup).
 * 
 * Parameters and struct layout:
 * - `this` (`ecx`): table object with `m_nRowCount` (`int` at `+0x04`) and `m_pRowLabels` (`CTableLabelEntry*` at `+0x10`, array of 24-byte char buffers).
 * - `nRow` (`int`): zero-based row index; returns `0` if `nRow < 0 || nRow >= m_nRowCount`.
 * - `szLabel` (`const char*`): null-terminated label string.
 * 
 * Algorithm and modding caveats:
 * - Computes `nLen = strlen(szLabel)` and rejects `nLen >= 24` (`0x18`) with return value `0`, reserving at least one byte for null termination.
 * - Copies `nLen` bytes via `strncpy(m_pRowLabels[nRow].m_szName, szLabel, nLen)` and returns `1`. Because `nLen` (not `24`) is passed to `strncpy`, the destination slot must be pre-zeroed; overwriting a longer existing label in place leaves trailing bytes behind.
 * 
 * Codegen notes (MSVC 7.1 `/O2 /Oi`):
 * - `strlen` expands inline (`lea ebx, [eax+1]` / `sub eax, ebx`), while `strncpy` calls the CRT directly. The 24-byte stride compiles to `esi*3*8`, and inlining `CopyLabel24` reproduces the exact `ebx`/`edi` coloring and `jae` branch layout.
 */

#include <string.h>

struct CTableLabelEntry {
    char m_szName[24];
};

class CGameTable {
public:
    unsigned char m_pad00[4];
    int m_nRowCount;
    unsigned char m_pad08[8];
    CTableLabelEntry* m_pRowLabels;

    int SetRowLabel(int nRow, const char* szLabel);
};

static inline int CopyLabel24(char* szDest, const char* szSrc) {
    size_t nLen = strlen(szSrc);
    if (nLen < 24) {
        strncpy(szDest, szSrc, nLen);
        return 1;
    }
    return 0;
}

int CGameTable::SetRowLabel(int nRow, const char* szLabel) {
    if (nRow < 0 || nRow >= m_nRowCount) {
        return 0;
    }
    return CopyLabel24(m_pRowLabels[nRow].m_szName, szLabel);
}
