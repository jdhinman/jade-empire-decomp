// Function: je_crt_004e18e0
// Address:  0x004e18e0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:05:04.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e18e0
/*
 * Notes:
 * CNWTableRowRef::GetTableColumn3Int is a 2DA table lookup wrapper in Engine_Runtime_CRT.cpp (__thiscall, this in ECX holding a 16-bit row index uint16_t m_nRowIndex at offset +0x0, single int* pOutValue parameter on the stack cleaned by ret 4).
 * 
 * Algorithm and struct offsets:
 * - Loads the global rules manager pointer g_pRules (0x0076c928) and dereferences its CTwoDimArrays* pointer at offset +0x0 into ESI, then advances ESI by +0x4 to address the embedded CExoArrayList<C2DA*> m_aTables (layout: int m_nNumElements at +0x0, int m_nArraySize at +0x4, C2DA** m_pElements at +0x8).
 * - Inlines CExoArrayList<C2DA*>::operator[](12): compares m_nNumElements against 12 (0xc); if m_nNumElements <= 12, invokes g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL) via 0x006531f0 (g_pExoBase at 0x0076c588, m_pExoDebug at +0x8, line 0x72b = 1835).
 * - Loads m_pElements[12] (offset +0x30 from m_pElements) as the target C2DA* table pointer into ECX.
 * - Zero-extends the 16-bit row index from [edi] (movzx edx, WORD PTR [edi]) and calls C2DA::GetINTEntry(row, 3, pOutValue) (0x00658500), returning its boolean/int result directly in EAX.
 * 
 * Edge cases and invariants:
 * - In debug/assert builds, an out-of-bounds table index logs an assertion failure before still indexing m_pElements[12].
 * - C2DA::GetINTEntry validates row and column bounds against the loaded 2DA dimensions and writes 0 to *pOutValue when a cell is empty or out of range.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class C2DA {
public:
    int GetINTEntry(int nRow, int nColumn, int* pValue);
};

template <typename T>
struct CExoArrayList {
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex >= m_nNumElements) {
            g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CTwoDimArrays {
    uint8_t m_pad00[0x04];
    CExoArrayList<C2DA*> m_aTables;
};

struct CNWRules {
    CTwoDimArrays* m_p2DArrays;
};

extern CNWRules* g_pRules;

class CNWTableRowRef {
public:
    uint16_t m_nRowIndex;

    int GetTableColumn3Int(int* pOutValue);
};

int CNWTableRowRef::GetTableColumn3Int(int* pOutValue) {
    C2DA* pTable = g_pRules->m_p2DArrays->m_aTables[12];
    return pTable->GetINTEntry(m_nRowIndex, 3, pOutValue);
}
