// Function: je_crt_004e5790
// Address:  0x004e5790 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:15.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e5790
/*
 * Notes:
 * Purpose: Destructor for a 12-byte dynamic array/container class (called by je_crt_0040c5c0) managing a heap-allocated array of polymorphic elements (each having a virtual destructor at vtable slot 0). Struct layout: +0x00 int m_count (active element count, unconditionally zeroed on teardown), +0x04 int m_capacity (allocated capacity, cleared to 0 only when the buffer pointer is non-null), +0x08 ArrayPtr m_data (4-byte RAII pointer wrapper whose destructor executes delete[] ptr). ABI and codegen rationale: Non-virtual __thiscall destructor receiving `this` in ECX with 0 stack arguments. Because m_data has a non-trivial destructor, MSVC .NET 2003 (/EHsc) installs a standard fs:0x0 SEH unwind frame, spills `this` to [esp+0x4], sets EH state to 0 during the destructor body, transitions EH state to -1, and inlines ~ArrayPtr() after the body. Both delete[] sites emit MSVC's polymorphic array-deletion sequence: testing the 4-byte allocation cookie at [ptr-0x4], invoking the virtual vector deleting destructor via vtable slot 0 with flag 0x3 when the count is non-zero, or calling operator delete[] (je_crt_006b2306) directly on (ptr-0x4) when the cookie is zero. Edge cases: A null buffer skips the body's delete[] and m_capacity reset while still zeroing m_count; the inlined ~ArrayPtr() re-reads [this+0x8] at the merge point and safely no-ops on null, while also providing exception-safe cleanup if an element destructor throws. Modders manipulating this container must allocate its backing buffer with matching MSVC new[] (preserving the 4-byte element-count header at ptr-0x4) and maintain the virtual destructor at vtable slot 0.
 */

#include "je_common.h"

struct Elem {
    virtual ~Elem();
};

struct ArrayPtr {
    Elem* ptr;
    ~ArrayPtr() {
        delete[] ptr;
    }
};

struct sub_004e5790 {
    int m_count;
    int m_capacity;
    ArrayPtr m_data;

    ~sub_004e5790();
};

sub_004e5790::~sub_004e5790() {
    if (m_data.ptr) {
        delete[] m_data.ptr;
        m_data.ptr = 0;
        m_capacity = 0;
    }
    m_count = 0;
}
