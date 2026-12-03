// Function: je_crt_00516e30
// Address:  0x00516e30 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:25:41.410Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00516e30
/*
 * Notes:
 * Purpose: resizes a dynamic array of polymorphic objects (BioWare's arraylist.h, assert at line 0x75f); called from je_crt_0054cb30, je_crt_005517d0 and je_crt_0058f7e0. Behaviour: size < 0 reports an assert and then carries on (in a release build it falls through, so a negative size still reaches Allocate with that negative value: callers must not pass one). size == 0 destroys and frees the whole element block and leaves elements = 0, allocated = 0, count = 0; if the array was already empty it only sets count. size > 0 delegates to Allocate, which handles growth. The array was allocated with new[], so a 4-byte element count sits immediately before the first element; this function reads it to decide between running the destructors via the virtual vector-deleting destructor (flags 3 = destroy all + free) and freeing the raw block. Modders replacing the element type must keep a virtual destructor in vtable slot 0 and allocate with new[] so that cookie exists.
 * 
 * Research finding for the project: the `cmp DWORD PTR [mem],0` vs `mov reg,[mem]; test reg,reg` difference that several Jade near-misses share (and that I and gemini-4-neon blamed on a missing /G7 flag) is, at least here, caused by the source idiom. MSVC .NET 2003 folds the memory operand into cmp when the source compares an indexed memory expression directly against zero, and loads into a register when the value comes from its own compiler-generated delete[] expansion. Try writing the comparison explicitly before assuming a flag difference. That makes flags flg_0c700907a62b / flg_1f1cbbb2e8ab / flg_0665efc95b71 likely wrong.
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

struct ArrayElement {
    virtual void DeleteArray(uint32_t flags);
};

struct ElementArray {
    int32_t m_count;
    int32_t m_allocated;
    ArrayElement* m_elements;

    void Allocate(int32_t size);
    void SetSize(int32_t size);
};

void ElementArray::SetSize(int32_t size)
{
    if (size < 0) {
        g_assertContext->m_handler->Report(0x75f, "arraylist.h", 0);
    }
    if (size == 0) {
        ArrayElement* elements = m_elements;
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
