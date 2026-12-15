// Function: je_crt_0056e2f0
// Address:  0x0056e2f0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:30:35.177Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e2f0
/*
 * Notes:
 * Subsystem & Role:
 * Stack/array-list top-element accessor in Engine_Runtime_CRT.cpp (CGuiPanelStack::GetTopPanel). Returns the last pointer stored in an embedded CExoArrayList<void*> member (used by 5 callers in the UI/runtime subsystem), or NULL when the list is empty.
 * 
 * Parameters & Struct Layout:
 * __thiscall member function taking no stack arguments (plain ret, this in ECX). Accesses an embedded CExoArrayList<void*> at byte offset +0x1004:
 * - +0x1004: int m_nNumElements
 * - +0x1008: int m_nArraySize
 * - +0x100c: void** m_pElements
 * On bounds violation, accesses global CExoBase* g_pExoBase -> CExoDebug* m_pExoDebug (+0x8) to call CExoDebug::Assert(1835, "../commoninclude\\exobase.h", 0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes pResult = NULL and computes nIndex = m_aPanels.m_nNumElements - 1.
 * 2. If nIndex >= 0, indexes m_aPanels[nIndex] via CExoArrayList::operator[], which asserts if nIndex >= m_nNumElements and reads m_pElements[nIndex].
 * 3. Returns pResult (NULL when empty, otherwise the top element pointer).
 * 
 * Edge Cases & Codegen Notes:
 * Empty lists (m_nNumElements <= 0) safely return NULL. Using a single return variable pResult = 0 causes MSVC 7.1 (/O2 /G7) to hoist xor eax, eax, share the epilogue on js, reuse eax for push 0 in the assert call, and emit sub esi, 1, matching all 20 instructions and 61 bytes identically.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex >= m_nNumElements) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiPanelStack {
public:
    unsigned char m_pad00[0x1004];
    CExoArrayList<void*> m_aPanels;

    void* GetTopPanel();
};

void* CGuiPanelStack::GetTopPanel() {
    void* pResult = 0;
    int nIndex = m_aPanels.m_nNumElements - 1;
    if (nIndex >= 0) {
        pResult = m_aPanels[nIndex];
    }
    return pResult;
}
