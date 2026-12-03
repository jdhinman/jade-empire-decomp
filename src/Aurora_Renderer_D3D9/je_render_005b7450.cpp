// Function: je_render_005b7450
// Address:  0x005b7450 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:37.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b7450
/*
 * Notes:
 * Purpose: Resizes a dynamic array of 16-bit unsigned integers (such as 16-bit index or render-state buffers in Aurora_Renderer_D3D9.cpp) to newCount elements, copying min(oldCount, newCount) elements into the newly allocated buffer and freeing the previous buffer. Struct layout: offset +0x00 is uint16_t* m_pData (heap array pointer) and offset +0x04 is int32_t m_nCount (current element count). ABI/codegen rationale: Compiled as a __thiscall member function (this in ecx, newCount at [esp+0x4], callee cleanup ret 0x4). Writing directly to m_pData[i] inside the copy loop causes MSVC 2003 /O2 to reload [esi] on each iteration instead of hoisting it, while oldData stays in ebx. The explicit null check before delete[] oldData produces the test ebx,ebx / je guard prior to calling operator delete. Edge cases: Setting newCount to 0 clears m_pData to null without allocating, skips the signed copy loop (copyCount <= 0), and frees oldData if non-null. Negative newCount skips copying via signed comparison but would overflow the allocation byte calculation, so callers must pass non-negative counts.
 */

#include "je_common.h"

class CExoArrayListU16 {
public:
    uint16_t* m_pData;
    int32_t m_nCount;
    void sub_005b7450(int32_t newCount);
};

void CExoArrayListU16::sub_005b7450(int32_t newCount) {
    uint16_t* oldData = m_pData;
    int32_t copyCount = m_nCount;
    if (newCount < copyCount) {
        copyCount = newCount;
    }
    m_nCount = newCount;
    if (newCount != 0) {
        m_pData = new uint16_t[newCount];
    } else {
        m_pData = 0;
    }
    for (int32_t i = 0; i < copyCount; ++i) {
        m_pData[i] = oldData[i];
    }
    if (oldData != 0) {
        delete[] oldData;
    }
}
