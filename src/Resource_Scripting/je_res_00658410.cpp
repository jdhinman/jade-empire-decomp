// Function: je_res_00658410
// Address:  0x00658410 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:57:03.014Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658410
/*
 * Notes:
 * Subsystem: Resource & Scripting / 2DA (Two-Dimensional Array) Data Table Reader (Resource_Scripting.cpp).
 * Role: CTwoDA::GetFLOATEntry(int nRow, int nCol, float* pOutValue) reads a 2DA table cell by zero-based row and column index and parses its string contents into a 32-bit float via sscanf "%f".
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CTwoDA* table instance.
 * - +0x20: CTwoDADefault m_default (embedded default provider whose GetDefaultFloat() at 0x653ef0 returns the out-of-bounds fallback float in ST(0)).
 * - +0x2c: int m_nNumRows (valid row upper bound).
 * - +0x30: int m_nNumCols (valid column upper bound).
 * - nRow, nCol: zero-based row and column indices.
 * - pOutValue (float*): output pointer receiving the parsed float (or 0.0f / default float on failure).
 * 
 * Algorithm & Side Effects:
 * 1. Bounds check: if nRow < 0 || nRow >= m_nNumRows || nCol < 0 || nCol >= m_nNumCols, stores m_default.GetDefaultFloat() into *pOutValue and returns 0.
 * 2. Fetches cell string via GetCellString(nRow, nCol) (0x6582b0); if empty (*pszCell == '\0', e.g. "****" blank cell), writes 0.0f into *pOutValue and returns 0.
 * 3. Parses with sscanf(pszCell, "%f", pOutValue); if sscanf fails to match 1 float, resets *pOutValue to 0.0f, and returns 1.
 * 
 * Edge Cases & Modding Notes:
 * - Exact float counterpart of CTwoDA::GetINTEntry (0x658500); non-empty malformed strings still return 1 with *pOutValue = 0.0f, whereas blank or out-of-bounds cells return 0.
 * - Compiler codegen: matches all 38 instructions verbatim, storing 0.0f as integer immediate 0x0 and storing GetDefaultFloat() via fstp DWORD PTR [ecx] in the tail out-of-bounds block.
 */

extern "C" int __cdecl sscanf(const char* str, const char* fmt, ...);

class CTwoDADefault {
public:
    unsigned char m_pad00[0x0c];
    float GetDefaultFloat();
};

class CTwoDA {
public:
    unsigned char m_pad00[0x20];
    CTwoDADefault m_default;
    int m_nNumRows;
    int m_nNumCols;

    const char* GetCellString(int nRow, int nCol);
    int GetFLOATEntry(int nRow, int nCol, float* pOutValue);
};

int CTwoDA::GetFLOATEntry(int nRow, int nCol, float* pOutValue) {
    if (nRow < 0 || nRow >= m_nNumRows || nCol < 0 || nCol >= m_nNumCols) {
        *pOutValue = m_default.GetDefaultFloat();
        return 0;
    }

    const char* pszCell = GetCellString(nRow, nCol);
    if (*pszCell == 0) {
        *pOutValue = 0.0f;
        return 0;
    }

    if (sscanf(pszCell, "%f", pOutValue) != 1) {
        *pOutValue = 0.0f;
    }
    return 1;
}
