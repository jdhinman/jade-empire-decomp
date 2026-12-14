// Function: je_crt_00521c00
// Address:  0x00521c00 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:30:53.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521c00
/*
 * Notes:
 * Role & Subsystem:
 * Selected-item accessor (CGuiListBox::GetSelectedItem) in Engine_Runtime_CRT.cpp (invoked by GUI list/menu handlers in the 0x52xxxx UI subsystem). Reads the list box's signed 16-bit selected index, validates it against the embedded item array count, and returns the selected item pointer or NULL.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, plain ret, returns void* in EAX).
 * - Struct offsets on CGuiListBox:
 *   - +0x4F0: m_aItems.m_nCount (int32_t) — current number of items in the list.
 *   - +0x4F4: m_aItems.m_nCapacity (int32_t) — allocated capacity.
 *   - +0x4F8: m_aItems.m_pElements (void**) — heap array of item pointers.
 *   - +0x51E: m_nSelectedIndex (int16_t) — signed 16-bit selected index (-1 when nothing is selected).
 * 
 * Algorithm & Edge Cases:
 * Sign-extends m_nSelectedIndex to int32_t and verifies `nIndex >= 0 && nIndex < m_aItems.m_nCount`. Returns `m_aItems[nIndex]` when in range, or NULL (0) when no item is selected or the index is out of bounds.
 * 
 * Compiler Codegen:
 * The array container's `operator[]` returns `void*&` and contains an inlined bounds assertion (`g_pDebugSystem->m_pAssertHandler->ReportAssert(...)`), matching the assertion sites in adjacent CGuiListBox methods. Because the caller already guards the exact same range, MSVC 7.1 (/O2) proves the assertion branch unreachable and eliminates the call, while still preserving callee-saved ESI (this) and EDI (nIndex) and loading `m_pElements` through ECX.
 */

#include "je_common.h"

class CAssertHandler {
public:
    void ReportAssert(int32_t nLine, const char* szFile, int32_t nParam);
};

struct CDebugSystem {
    uint8_t m_pad00[0x08];
    CAssertHandler* m_pAssertHandler;
};

extern CDebugSystem* g_pDebugSystem;

struct CGuiItemArray {
    int32_t m_nCount;
    int32_t m_nCapacity;
    void** m_pElements;

    inline void*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= this->m_nCount) {
            g_pDebugSystem->m_pAssertHandler->ReportAssert(1835, "GuiListBox.cpp", 0);
        }
        return this->m_pElements[nIndex];
    }
};

class CGuiListBox {
public:
    uint8_t m_pad00[0x4F0];
    CGuiItemArray m_aItems;
    uint8_t m_pad4FC[0x22];
    int16_t m_nSelectedIndex;

    void* GetSelectedItem();
};

void* CGuiListBox::GetSelectedItem() {
    int32_t nIndex = this->m_nSelectedIndex;
    if (nIndex >= 0 && nIndex < this->m_aItems.m_nCount) {
        return this->m_aItems[nIndex];
    }
    return 0;
}
