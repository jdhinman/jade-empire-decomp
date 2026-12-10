// Function: je_res_006586a0
// Address:  0x006586a0 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:04:39.624Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006586a0
/*
 * Notes:
 * Subsystem: 2DA Table Resource Reader (`CTwoDA::GetINTEntry(const CExoString&, int, int*)`, Resource_Scripting.cpp).
 * Role: Looks up an integer cell in a loaded `.2da` table by row label string and zero-based column index, parsing the cell text with `sscanf("%i")` into `*pOut` and falling back to `m_sDefault.AsINT()` when the row is not found or the column index is out of range.
 * 
 * Parameters & Key Struct Offsets (`CTwoDA*` in `ecx`):
 * - `+0x20`: `CExoString m_sDefault` (default value parsed via `CExoString::AsINT` at `0x653ed0`).
 * - `+0x2c`: `int m_nNumRows`, `+0x30`: `int m_nNumCols` (column bounds check).
 * - `sRow` (`const CExoString&`, `[esp+0x4]`): row label resolved via `GetRowIndex` (`0x657f90`).
 * - `nCol` (`int`, `[esp+0x8]`): zero-based column index (`0 <= nCol < m_nNumCols`).
 * - `pOut` (`int*`, `[esp+0xc]`): output integer pointer (`ret 0xc`).
 * 
 * Algorithm & Edge Cases:
 * Resolves `nRow = GetRowIndex(sRow)`. If `nRow != -1` and `0 <= nCol < m_nNumCols`, reads the raw cell string via `GetRawEntry(nRow, nCol)` (`0x6582b0`). Returns `0` with `*pOut = 0` for empty (`****`) cells; otherwise parses via `sscanf(sVal, "%i", pOut)` (`0x6b29db`), clearing `*pOut = 0` on parse failure, and returns `1`. On invalid row or column, writes `m_sDefault.AsINT()` to `*pOut` and returns `0`. Directly paired with `GetINTEntry(int, const CExoString&, int*)` (`0x658620`) and `GetFLOATEntry` (`0x658480`).
 */

#include <stdio.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;

    int AsINT();
};

class CTwoDA {
public:
    unsigned char m_pad00[0x20];
    CExoString m_sDefault;            // +0x20
    unsigned char m_pad28[0x4];
    int m_nNumRows;                   // +0x2c
    int m_nNumCols;                   // +0x30

    int GetRowIndex(const CExoString& sRow);
    const char* GetRawEntry(int nRow, int nCol);
    int GetINTEntry(const CExoString& sRow, int nCol, int* pOut);
};

int CTwoDA::GetINTEntry(const CExoString& sRow, int nCol, int* pOut) {
    int nRow = GetRowIndex(sRow);
    if (nRow != -1 && nCol >= 0 && nCol < m_nNumCols) {
        const char* sVal = GetRawEntry(nRow, nCol);
        if (sVal[0] == '\0') {
            *pOut = 0;
            return 0;
        }
        if (sscanf(sVal, "%i", pOut) != 1) {
            *pOut = 0;
        }
        return 1;
    }
    *pOut = m_sDefault.AsINT();
    return 0;
}
