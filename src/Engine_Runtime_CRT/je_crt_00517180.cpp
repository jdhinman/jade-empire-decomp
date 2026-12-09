// Function: je_crt_00517180
// Address:  0x00517180 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:14:12.962Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517180
/*
 * Notes:
 * CGuiListContainer::ClearEntries (0x00517180, 162 bytes, __thiscall, 0 stack args) destroys the owned sub-element pointer inside each entry of a polymorphic CExoArrayList<CGuiListEntry> and then frees the array buffer and resets its count and capacity to zero.
 * 
 * Object layout & callees:
 * - CGuiListContainer: CExoArrayList<CGuiListEntry> m_aEntries at +0xA84 (m_nNum at +0xA84, m_nArraySize at +0xA88, m_pElement at +0xA8C).
 * - CGuiListEntry (0x1F0 = 496 bytes): virtual destructor at vtable slot 0 (+0x00), CGuiSubElement* m_pSubElement at +0x4C.
 * - CGuiSubElement: non-virtual destructor ~CGuiSubElement() (0x005145b0).
 * - g_pExoBase->m_pDebug (+0x08): receives bounds-check assertions for "../commoninclude\\exobase.h" line 0x72B.
 * 
 * Algorithm & side effects:
 * 1. Loops i from 0 while i < m_aEntries.m_nNum, accessing m_aEntries[i].m_pSubElement via bounds-checked operator[] and calling `delete m_aEntries[i].m_pSubElement` (invoking ~CGuiSubElement and operator delete when non-NULL).
 * 2. Calls m_aEntries.Free(): if m_pElement != NULL, executes `delete[] m_pElement`, clears m_pElement = NULL and m_nArraySize = 0; unconditionally sets m_nNum = 0.
 * 
 * Compiler codegen:
 * - Because CGuiListEntry defines a virtual destructor, `delete[] m_pElement` emits MSVC 7.1's array-cookie check (`cmp DWORD PTR [ecx-4], 0`), invoking the vector deleting destructor with flag 3 (`push 3; call [edx]`) when count > 0 or freeing `[ecx-4]` directly via operator delete when count == 0.
 * - MSVC strength-reduces the 0x1F0-byte element stride into EBX (`add ebx, 0x1f0`).
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;        // +0x00
    int m_nArraySize;  // +0x04
    T* m_pElement;     // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void Free() {
        if (m_pElement != 0) {
            delete[] m_pElement;
            m_pElement = 0;
            m_nArraySize = 0;
        }
        m_nNum = 0;
    }
};

struct CGuiSubElement {
    ~CGuiSubElement();
};

struct CGuiListEntry {
    virtual ~CGuiListEntry();        // +0x00 (vtable for vector deleting destructor)
    uint8_t m_pad04[0x48];
    CGuiSubElement* m_pSubElement;   // +0x4C
    uint8_t m_pad50[0x1A0];          // total sizeof = 0x1F0
};

struct CGuiListContainer {
    uint8_t m_pad00[0xA84];
    CExoArrayList<CGuiListEntry> m_aEntries; // +0xA84

    void ClearEntries();
};

void CGuiListContainer::ClearEntries() {
    for (int i = 0; i < m_aEntries.m_nNum; ++i) {
        delete m_aEntries[i].m_pSubElement;
    }
    m_aEntries.Free();
}
