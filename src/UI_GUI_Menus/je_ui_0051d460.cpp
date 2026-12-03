// Function: je_ui_0051d460
// Address:  0x0051d460 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:43.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0051d460
/*
 * Notes:
 * Purpose: Registers a child UI gadget/control (pChild) into a parent menu/gadget's child list if it is not already present, and links its parent pointer back to this.
 * 
 * Struct offsets:
 * - this + 0x30: CExoArrayList<CUIGadget*> m_children (+0x00 int32_t num at +0x30, +0x04 int32_t array_size at +0x34, +0x08 CUIGadget** element at +0x38).
 * - pChild + 0x28: CUIGadget* m_pParent, updated to this immediately prior to insertion.
 * 
 * ABI and codegen rationale:
 * - Non-static __thiscall member method (this in ECX, 1 stack argument pChild, callee cleanup via ret 0x4).
 * - Inlining CExoArrayList::IndexOf(T) into `if (m_children.IndexOf(pChild) == -1)` causes MSVC 7.1 (/O2 /Ob2) to duplicate the insertion block: one path handles the empty/loop-exhaustion fallthrough, and the second handles the `jle` empty-list jump and the post-match `cmp eax, -1; jne` check. Taking `&pChild` on the stack (`lea eax, [esp+0x10]`) matches `CExoArrayList::Add(const T&)` (je_crt_004064a0) with `ECX = &this->m_children`.
 * 
 * Edge cases:
 * - If m_children.num <= 0, the search loop is skipped and insertion proceeds directly.
 * - If pChild is already in m_children, the function returns early without modifying pChild->m_pParent or adding a duplicate.
 * - pChild must be non-null when absent from m_children because [ebx+0x28] is dereferenced unconditionally before Add.
 */

#include "je_common.h"

struct CUIGadget;

template <class T>
struct CExoArrayList {
    int32_t num;
    int32_t array_size;
    T* element;

    int32_t IndexOf(T item) const {
        for (int32_t i = 0; i < num; ++i) {
            if (element[i] == item) {
                return i;
            }
        }
        return -1;
    }

    void Add(const T& item);
};

struct CUIGadget {
    uint8_t pad_00[0x28];
    CUIGadget* m_pParent;
    uint8_t pad_2C[0x4];
    CExoArrayList<CUIGadget*> m_children;

    void sub_0051d460(CUIGadget* pChild);
};

void CUIGadget::sub_0051d460(CUIGadget* pChild) {
    if (m_children.IndexOf(pChild) == -1) {
        pChild->m_pParent = this;
        m_children.Add(pChild);
    }
}
