// Function: je_res_00658620
// Address:  0x00658620 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:04:03.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658620
/*
 * Notes:
 * Subsystem: 2DA Table Resource Reader (`CTwoDA::GetINTEntry(int, const CExoString&, int*)`, Resource_Scripting.cpp).
 * Role: Looks up an integer cell in a loaded `.2da` table by zero-based row index and column header name, parsing decimal/octal/hexadecimal text via `sscanf("%i")` into `*pOut` and falling back to the table's default integer value when out of bounds.
 * 
 * Parameters & Key Struct Offsets (`CTwoDA*` in `ecx`):
 * - `+0x20`: `CExoString m_sDefault` (default cell string converted via `CExoString::AsINT` at `0x653ed0` on invalid row/column).
 * - `+0x2c`: `int m_nNumRows` (total row count in table).
 * - `+0x30`: `int m_nNumCols` (total column count in table).
 * - `nRow` (`int`, `[esp+0x4]`): zero-based row index.
 * - `sColumn` (`const CExoString&`, `[esp+0x8]`): column header label resolved via `GetColumnIndex` (`0x658040`).
 * - `pOut` (`int*`, `[esp+0xc]`): output integer pointer (`ret 0xc`).
 * 
 * Algorithm & Edge Cases:
 * Resolves `nCol = GetColumnIndex(sColumn)`. If `0 <= nRow < m_nNumRows` and `nCol != -1`, fetches the raw cell C-string via `GetRawEntry(nRow, nCol)` (`0x6582b0`). If the cell is empty (`sVal[0] == '\0'`, representing `****`), sets `*pOut = 0` and returns `0`. Otherwise calls `sscanf(sVal, "%i", pOut)` (`0x6b29db`), zeroing `*pOut` if parsing fails, and returns `1`. For out-of-bounds rows or unknown columns, assigns `*pOut = m_sDefault.AsINT()` and returns `0`. Companion to `GetINTEntry(const CExoString&, int, int*)` (`0x6586a0`) and `GetFLOATEntry` (`0x658480`). Modders editing `.2da` files can rely on `"%i"` accepting `0x`-prefixed hex literals as well as base-10 integers.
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

    int GetColumnIndex(const CExoString& sColumn);
    const char* GetRawEntry(int nRow, int nCol);
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOut);
};

int CTwoDA::GetINTEntry(int nRow, const CExoString& sColumn, int* pOut) {
    int nCol = GetColumnIndex(sColumn);
    if (nRow >= 0 && nRow < m_nNumRows && nCol != -1) {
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
