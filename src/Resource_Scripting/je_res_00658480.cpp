// Function: je_res_00658480
// Address:  0x00658480 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:05:12.278Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658480
/*
 * Notes:
 * Subsystem: 2DA Table Resource Reader (`CTwoDA::GetFLOATEntry(int, const CExoString&, float*)`, Resource_Scripting.cpp).
 * Role: Looks up a single-precision floating-point cell in a loaded `.2da` table by zero-based row index and column header name, parsing the cell string via `sscanf("%f")` into `*pOut` and falling back to `m_sDefault.AsFLOAT()` when the row or column is invalid.
 * 
 * Parameters & Key Struct Offsets (`CTwoDA*` in `ecx`):
 * - `+0x20`: `CExoString m_sDefault` (default value converted via `CExoString::AsFLOAT` at `0x653ef0`, stored via `fstp DWORD PTR [edx]`).
 * - `+0x2c`: `int m_nNumRows` (row count bounds check).
 * - `+0x30`: `int m_nNumCols` (column count).
 * - `nRow` (`int`, `[esp+0x4]`): zero-based row index.
 * - `sColumn` (`const CExoString&`, `[esp+0x8]`): column name resolved via `GetColumnIndex` (`0x658040`).
 * - `pOut` (`float*`, `[esp+0xc]`): output float pointer (`ret 0xc`).
 * 
 * Algorithm & Edge Cases:
 * Resolves `nCol = GetColumnIndex(sColumn)`. If `0 <= nRow < m_nNumRows` and `nCol != -1`, retrieves the raw string via `GetRawEntry(nRow, nCol)` (`0x6582b0`). If empty (`sVal[0] == '\0'`), writes `0.0f` (`mov DWORD PTR [ecx], 0`) and returns `0`. Otherwise runs `sscanf(sVal, "%f", pOut)` (`0x6b29db`), resetting `*pOut = 0.0f` if conversion fails, and returns `1`. On out-of-range row or unknown column, writes `m_sDefault.AsFLOAT()` to `*pOut` and returns `0`. Third member of the `CTwoDA` typed-getter trio alongside `0x658620` and `0x6586a0`.
 */

#include <stdio.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;

    float AsFLOAT();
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
    int GetFLOATEntry(int nRow, const CExoString& sColumn, float* pOut);
};

int CTwoDA::GetFLOATEntry(int nRow, const CExoString& sColumn, float* pOut) {
    int nCol = GetColumnIndex(sColumn);
    if (nRow >= 0 && nRow < m_nNumRows && nCol != -1) {
        const char* sVal = GetRawEntry(nRow, nCol);
        if (sVal[0] == '\0') {
            *pOut = 0.0f;
            return 0;
        }
        if (sscanf(sVal, "%f", pOut) != 1) {
            *pOut = 0.0f;
        }
        return 1;
    }
    *pOut = m_sDefault.AsFLOAT();
    return 0;
}
