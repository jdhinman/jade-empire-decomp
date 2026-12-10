// Function: je_res_00658500
// Address:  0x00658500 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:34:28.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658500
/*
 * Notes:
 * Subsystem: Resource & Scripting / 2DA (Two-Dimensional Array) Data Table Reader (Resource_Scripting.cpp).
 * Role: CTwoDA::GetINTEntry(int nRow, int nCol, int* pOutValue) reads a 2DA table cell by row and column index and parses its string value as an integer (supporting decimal, octal, and 0x hex via sscanf "%i").
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CTwoDA* table instance.
 * - +0x20: CTwoDADefault m_default (embedded default-value provider whose GetDefaultInt() at 0x653ed0 supplies the out-of-bounds fallback).
 * - +0x2c: int m_nNumRows (valid row upper bound).
 * - +0x30: int m_nNumCols (valid column upper bound).
 * - nRow, nCol: zero-based row and column indices.
 * - pOutValue (int*): output pointer receiving the parsed integer (or 0 / default on failure).
 * 
 * Algorithm & Side Effects:
 * 1. Bounds check: if nRow < 0 || nRow >= m_nNumRows || nCol < 0 || nCol >= m_nNumCols, writes m_default.GetDefaultInt() to *pOutValue and returns 0.
 * 2. Calls GetCellString(nRow, nCol) (0x6582b0); if the cell string is empty (*pszCell == '\0', e.g. "****" blank cell), writes 0 to *pOutValue and returns 0.
 * 3. Parses the cell string with sscanf(pszCell, "%i", pOutValue); if sscanf fails to match 1 item, resets *pOutValue to 0, and returns 1.
 * 
 * Edge Cases & Modding Notes:
 * - Because sscanf uses "%i" (not "%d"), leading "0x" values parse as hexadecimal and leading "0" values in custom 2DA files parse as octal — an important pitfall for 2DA modders.
 * - Malformed non-empty cells still return 1 (success) with *pOutValue = 0, whereas blank or out-of-bounds cells return 0.
 * - Compiler codegen: all 38 instructions match verbatim, including early-return tail placement for the out-of-bounds default path and ESI preservation only across the sscanf branch.
 */

extern "C" int __cdecl sscanf(const char* str, const char* fmt, ...);

class CTwoDADefault {
public:
    unsigned char m_pad00[0x0c];
    int GetDefaultInt();
};

class CTwoDA {
public:
    unsigned char m_pad00[0x20];
    CTwoDADefault m_default;
    int m_nNumRows;
    int m_nNumCols;

    const char* GetCellString(int nRow, int nCol);
    int GetINTEntry(int nRow, int nCol, int* pOutValue);
};

int CTwoDA::GetINTEntry(int nRow, int nCol, int* pOutValue) {
    if (nRow < 0 || nRow >= m_nNumRows || nCol < 0 || nCol >= m_nNumCols) {
        *pOutValue = m_default.GetDefaultInt();
        return 0;
    }

    const char* pszCell = GetCellString(nRow, nCol);
    if (*pszCell == 0) {
        *pOutValue = 0;
        return 0;
    }

    if (sscanf(pszCell, "%i", pOutValue) != 1) {
        *pOutValue = 0;
    }
    return 1;
}
