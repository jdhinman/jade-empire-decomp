// Function: je_crt_00511b10
// Address:  0x00511b10 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:12:59.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511b10
/*
 * Notes:
 * Purpose: Destructor for a 0x18-byte container class holding two 12-byte dynamic arrays (m_aElements at offset 0x00 storing 0x30-byte objects with a non-trivial non-virtual destructor, and m_aIndices at offset 0x0c storing POD scalars). Each DynamicArray<T> has layout +0x00 m_nCount (int32_t), +0x04 m_nAllocated (int32_t), and +0x08 m_pData (T*). Struct offsets accessed: this+0x00/+0x04/+0x08 for m_aElements and this+0x0c/+0x10/+0x14 for m_aIndices. ABI & Codegen: Standard __thiscall destructor (this in ECX, 0 stack args) compiled with /EHsc. Because both members have non-trivial destructors and Clear() invokes delete[] on a class type via `eh vector destructor iterator` (je_crt_006b2816) and `operator delete` (je_crt_006b2306), MSVC emits an fs:0 SEH frame saving `this` on the stack with unwind states 1 (body) -> 0 (~m_aIndices) -> -1 (~m_aElements). Although Clear() zeroes m_pData, m_nAllocated, and m_nCount inside the body, MSVC 2003 conservatively reloads m_pData in both inlined member destructors after external calls, producing the redundant null checks at lines 39-59. Edge cases: Both arrays safely handle null m_pData (skipping deallocation while Clear() still resets m_nCount to 0); non-null 0x30-byte arrays read the MSVC array cookie at m_pData-4 before destroying elements and freeing the cookie-adjusted pointer.
 */

#include "je_common.h"

struct Elem48 {
    uint8_t data[0x30];
    ~Elem48();
};

template <typename T>
class DynamicArray {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pData;

    ~DynamicArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    void Clear() {
        if (m_pData) {
            delete[] m_pData;
            m_pData = 0;
            m_nAllocated = 0;
        }
        m_nCount = 0;
    }
};

class sub_00511b10 {
public:
    DynamicArray<Elem48> m_aElements;
    DynamicArray<int32_t> m_aIndices;

    ~sub_00511b10();
};

sub_00511b10::~sub_00511b10() {
    m_aIndices.Clear();
    m_aElements.Clear();
}
