// Function: je_render_00645b60
// Address:  0x00645b60 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:03.280Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00645b60
/*
 * Notes:
 * Function sub_00645b60 (0x00645b60, 141 bytes, Aurora_Renderer_D3D9.cpp) is the MSVC .NET 2003 Dinkumware std::vector<T>::_Construct_n(size_type nCount, const T& rValue) helper instantiated for a 4-byte non-scalar element type (element stride 4, max_size 0x3fffffff). Struct layout (16 bytes, __thiscall in ECX, callee cleans 8 bytes via ret 0x8): +0x00 is the 1-byte allocator base/member (padded to 4 bytes; passed as &m_allocator == ECX/ESI to _Uninit_fill_n), +0x04 is m_pFirst, +0x08 is m_pLast, and +0x0c is m_pEnd. Execution zeroes all three pointers and returns early if nCount == 0. Otherwise it validates nCount <= 0x3fffffff (invoking je_render_00644930 / std::vector::_Xlen on overflow), allocates nCount * 4 bytes via je_crt_006b45b7 (::operator new), initializes m_pFirst/m_pLast/m_pEnd, enters an /EHsc try block (state 0 at [ebp-0x4], saved ESP at [ebp-0x10], spilled this at [ebp-0x14]), and invokes je_crt_006435a0 (_Uninit_fill_n with allocator and non-scalar iterator tag). On success m_pLast is updated to m_pEnd; on any copy-constructor exception the catch(...) funclet tidies/deallocates the vector storage and rethrows. Modders resizing or constructing these renderer vectors must respect the 0x3fffffff element cap and allocator ownership.
 */

#include "je_common.h"
#include <new>

struct RendererElement {
    uint32_t m_value;
};

struct RendererAllocator {
    char m_placeholder;
};

struct NonscalarIteratorTag {
    NonscalarIteratorTag() {}
};

__declspec(noreturn) void ThrowVectorTooLong();
void UninitializedFillN(
    RendererElement* pFirst,
    uint32_t nCount,
    const RendererElement& rValue,
    RendererAllocator& rAlloc,
    NonscalarIteratorTag tag);
void TidyVectorStorage(void* pVector);

struct RendererVector {
    RendererAllocator m_allocator;
    RendererElement* m_pFirst;
    RendererElement* m_pLast;
    RendererElement* m_pEnd;

    void sub_00645b60(uint32_t nCount, const RendererElement& rValue);
};

void RendererVector::sub_00645b60(uint32_t nCount, const RendererElement& rValue) {
    m_pFirst = 0;
    m_pLast = 0;
    m_pEnd = 0;
    if (nCount == 0) {
        return;
    }
    if (0x3fffffff < nCount) {
        ThrowVectorTooLong();
    }
    RendererElement* pFirst = (RendererElement*)::operator new(nCount * sizeof(RendererElement));
    RendererElement* pEnd = pFirst + nCount;
    m_pFirst = pFirst;
    m_pLast = pFirst;
    m_pEnd = pEnd;
    try {
        UninitializedFillN(pFirst, nCount, rValue, m_allocator, NonscalarIteratorTag());
        m_pLast = pEnd;
    } catch (...) {
        TidyVectorStorage(this);
        throw;
    }
}
