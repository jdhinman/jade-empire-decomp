// Function: je_crt_004352e0
// Address:  0x004352e0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:12:38.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004352e0
/*
 * Notes:
 * Subsystem: Engine Runtime / 2D Dynamic Grid Lookup Table (Engine_Runtime_CRT.cpp).
 * Role: CGridTable::GetCellValue(int nRow, int nGroupIndex) validates a row index in [0..5], scales nGroupIndex by 7 to obtain a column index, bounds-checks both the outer row array and inner column list, and dereferences the matching integer element (or returns 0 if out of range).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGridTable* (CExoArrayList<CExoArrayList<int>> layout: +0x00 int m_nNumRows, +0x04 int m_nArraySize, +0x08 CCellRow* m_pRows).
 * - CCellRow (size 12 bytes): +0x00 int m_nCount, +0x04 int m_nArraySize, +0x08 int* m_pValues; GetElementPtr(int) at 0x40a8e0.
 * - CGridTable::GetRowPtr(int) at 0x478740.
 * - g_pExoBase (0x76c588): +0x08 holds CExoDebug* whose Assert(0x72b, "../commoninclude\\exobase.h", 0) (0x6531f0) fires if nRow >= m_nNumRows.
 * - nRow (int): outer row index (valid range 0..5); nGroupIndex (int): 7-stride column group index.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and checks `nRow >= 0 && nRow <= 5`.
 * 2. Computes `nCol = nGroupIndex * 7` and asserts `nRow < m_nNumRows` via exobase.h line 0x72b.
 * 3. If `nCol < m_pRows[nRow].m_nCount`, fetches `GetRowPtr(nRow)->GetElementPtr(nCol)` and loads its integer value into nResult.
 * 4. Returns nResult.
 * 
 * Edge Cases & Modding Notes:
 * - Returns 0 safely whenever nRow is outside 0..5 or nGroupIndex * 7 exceeds the row's populated count.
 * - Compiler codegen: initializing `int nResult = 0` and returning `nResult` at the end keeps 0 in EBP (reused for `push ebp` on Assert and `mov eax, ebp` on both fallback epilogues), matching all 49 instructions verbatim.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CCellRow {
public:
    int m_nCount;
    int m_nArraySize;
    int* m_pValues;

    int* GetElementPtr(int nIndex);
};

class CGridTable {
public:
    int m_nNumRows;
    int m_nArraySize;
    CCellRow* m_pRows;

    CCellRow* GetRowPtr(int nRow);
    int GetCellValue(int nRow, int nGroupIndex);
};

int CGridTable::GetCellValue(int nRow, int nGroupIndex) {
    int nResult = 0;
    if (nRow >= 0 && nRow <= 5) {
        int nCol = nGroupIndex * 7;
        if (nRow >= m_nNumRows) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }

        if (nCol < m_pRows[nRow].m_nCount) {
            nResult = *GetRowPtr(nRow)->GetElementPtr(nCol);
        }
    }
    return nResult;
}
