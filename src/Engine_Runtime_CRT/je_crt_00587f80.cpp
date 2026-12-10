// Function: je_crt_00587f80
// Address:  0x00587f80 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:22:01.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00587f80
/*
 * Notes:
 * CGridPanel::HighlightCell activates a highlight timer or intensity value on a specific cell inside a 5-column grid panel backed by a CExoArrayList of 908-byte (0x38c) SGridCell entries at object offset +0x2218. Given zero-based column and row indices (nCol, nRow), it computes the linear element index nCol + nRow * 5 and performs the standard Aurora CExoArrayList::operator[] bounds check against m_nCellCount (+0x2218), reporting an assertion at line 0x72b of ../commoninclude\exobase.h through g_pEngineGlobals->m_pAssertHandler if the index is negative or out of range. It then indexes m_pCells (+0x2220) by stride 908 bytes and writes 2.0f (0x40000000) to the cell's m_fHighlight field at element offset +0x2c4. Under MSVC 7.1, multiplying by 908 (227 * 4) decomposes into shift-and-subtract lea/sub/add instructions without an imul, and the float literal is stored directly as an immediate 32-bit pattern.
 */

struct CAssertHandler {
    void ReportAssertionFailure(int nLine, const char* pFile, const char* pMessage);
};

struct CEngineGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CEngineGlobals* g_pEngineGlobals;

struct SGridCell {
    unsigned int m_pad00[177];
    float m_fHighlight;
    unsigned int m_pad2C8[49];
};

struct CGridPanel {
    unsigned int m_pad00[2182];
    int m_nCellCount;
    int m_nCellCapacity;
    SGridCell* m_pCells;

    void HighlightCell(int nCol, int nRow);
};

void CGridPanel::HighlightCell(int nCol, int nRow) {
    int nIndex = nCol + nRow * 5;
    if (nIndex < 0 || nIndex >= m_nCellCount) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x72b, "../commoninclude\\exobase.h", 0);
    }
    m_pCells[nIndex].m_fHighlight = 2.0f;
}
