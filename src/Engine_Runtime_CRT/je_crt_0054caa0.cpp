// Function: je_crt_0054caa0
// Address:  0x0054caa0 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:26:16.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054caa0
/*
 * Notes:
 * Purpose: SetSize for a second element type of BioWare's array-list template (arraylist.h, assert line 0x75f). Callers: je_crt_0054cb30 and je_crt_005517d0, which also call the sibling instantiation sub_00516e30, so these are probably two lists owned by the same object. Behaviour is identical to sub_00516e30: negative sizes assert but are not rejected in release builds; zero destroys every element via the vector-deleting destructor (flags 3) when the new[] cookie count is non-zero, or frees the raw block when it is zero, then clears the pointer and capacity; positive sizes go to Allocate. Count is always overwritten with the requested size. Element types must keep a virtual destructor in slot 0 and be allocated with new[]. Matching tip: any Jade near-miss whose only diff is `cmp [reg-4],0` vs `mov/test` around a delete[] is almost certainly this template; replace delete[] with the explicit cookie check.
 */

#include "je_common.h"

struct AssertHandler {
    void Report(int32_t line, const char* file, int32_t extra);
};

struct AssertContext {
    uint32_t m_fields00[2];
    AssertHandler* m_handler;
};

extern AssertContext* g_assertContext;

struct ListElement {
    virtual void DeleteArray(uint32_t flags);
};

struct ElementList {
    int32_t m_count;
    int32_t m_allocated;
    ListElement* m_elements;

    void Allocate(int32_t size);
    void SetSize(int32_t size);
};

void ElementList::SetSize(int32_t size)
{
    if (size < 0) {
        g_assertContext->m_handler->Report(0x75f, "arraylist.h", 0);
    }
    if (size == 0) {
        ListElement* elements = m_elements;
        if (elements != 0) {
            uint32_t* cookie = reinterpret_cast<uint32_t*>(elements) - 1;
            if (reinterpret_cast<uint32_t*>(elements)[-1] != 0) {
                elements->DeleteArray(3);
            } else {
                operator delete(cookie);
            }
            m_elements = 0;
            m_allocated = 0;
        }
    } else {
        Allocate(size);
    }
    m_count = size;
}
