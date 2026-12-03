// Function: je_crt_00435570
// Address:  0x00435570 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:28.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435570
/*
 * Notes:
 * Destructor for a derived dynamic-array container (sub_00435570 / je_crt_00435570) inheriting from a 12-byte array base class (ArrayStorageBase) managing a heap-allocated array of 12-byte (0xc) elements with a non-trivial destructor. Layout: +0x00 m_nCount (int32_t, active element count, unconditionally zeroed on teardown), +0x04 m_nCapacity (int32_t, allocated capacity, zeroed only when m_pElements is non-null), and +0x08 m_pElements (ArrayEntry*, pointer to new[]-allocated array preceded at -0x04 by the MSVC element-count cookie). ABI and codegen: standard __thiscall member destructor (this in ECX, zero stack arguments). Under /EHsc, MSVC sets up an fs:0x0 SEH frame, spills this to [esp+0x8], and marks EH state 0 while the derived body runs delete[] m_pElements (calling __ehvec_dtor je_crt_006b2816 with element size 0xc and count [ptr-4], then operator delete je_crt_006b2306 on ptr-4) and clears m_pElements, m_nCapacity, and m_nCount. Before running the inlined base destructor (~ArrayStorageBase), EH state transitions to -1; MSVC 2003 does not propagate the null write across this boundary and emits a second null-checked delete[] sequence on +0x08. Edge cases: a null m_pElements skips both delete[] paths and m_nCapacity reset while still zeroing m_nCount; if an element destructor throws before m_pElements is cleared, stack unwinding still invokes the base destructor.
 */

#include "je_common.h"

struct ArrayEntry {
    int32_t m_nFirst;
    int32_t m_nSecond;
    int32_t m_nThird;
    ~ArrayEntry();
};

struct ArrayStorageBase {
    int32_t m_nCount;
    int32_t m_nCapacity;
    ArrayEntry* m_pElements;

    ~ArrayStorageBase() {
        delete[] m_pElements;
    }
};

struct sub_00435570 : public ArrayStorageBase {
    ~sub_00435570();
};

sub_00435570::~sub_00435570() {
    if (m_pElements != 0) {
        delete[] m_pElements;
        m_pElements = 0;
        m_nCapacity = 0;
    }
    m_nCount = 0;
}
