// Function: je_crt_00521bd0
// Address:  0x00521bd0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:38:24.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521bd0
/*
 * Notes:
 * CGuiListBox::GetItem is a bounds-checked list-item accessor in Engine_Runtime_CRT.cpp (called from six UI/panel sites including 0x0051c5f0, 0x00525b10, 0x00525cd0, 0x0052ab70, 0x00536a90, and 0x005436c0, and paired with the adjacent selected-item getter at 0x00521c00).
 * 
 * Parameters and layout: uses __thiscall with the CGuiListBox pointer in ECX and int32_t nIndex at [esp+0x4]. At offset +0x4F0, CGuiListBox embeds a CExoArrayList<void*> m_aItems storing int32_t m_nCount at +0x4F0, int32_t m_nCapacity at +0x4F4, and void** m_pElements at +0x4F8.
 * 
 * Algorithm and invariants: checks that nIndex >= 0 and nIndex < m_aItems.m_nCount. If in bounds, it returns m_aItems[nIndex] (via CExoArrayList::operator[]); otherwise it returns NULL (0) without dereferencing m_pElements.
 * 
 * Codegen: compiled as a 41-byte leaf __thiscall (ret 0x4) that unusually saves ESI and EDI despite containing no runtime calls. This is a signature MSVC 7.1 artifact of inlining CExoArrayList::operator[] (from exobase.h), whose out-of-bounds CExoDebug::Assert call triggers callee-saved register allocation (this in ESI, nIndex in EDI) before range propagation eliminates the unreachable assert branch.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nCapacity;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiListBox {
public:
    uint8_t m_pad00[0x4F0];
    CExoArrayList<void*> m_aItems;

    void* GetItem(int32_t nIndex);
};

void* CGuiListBox::GetItem(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < m_aItems.m_nCount) {
        return m_aItems[nIndex];
    }
    return 0;
}
