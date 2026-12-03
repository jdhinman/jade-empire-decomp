// Function: je_render_005a1c70
// Address:  0x005a1c70 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:53.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1c70
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall resize/reallocate method (je_render_005a1c70 / sub_005a1c70, 90 bytes, ret 0x4) operating on a lightweight 8-byte dynamic array struct: offset +0x00 holds the 32-bit element buffer pointer (uint32_t* or 4-byte handle/pointer array) and offset +0x04 holds the signed 32-bit element count/capacity. It saves the old buffer pointer and computes copyCount = min(m_nCount, newCount) using a signed comparison (jge), updates m_nCount (+0x04) to newCount, and if newCount != 0 allocates newCount * 4 bytes via operator new[] (emitting add eax,eax twice before je_crt_006b27aa) into m_pData (+0x00), otherwise sets m_pData to null. When copyCount > 0, it copies elements 0..copyCount-1 from the old buffer to m_pData (reloading [esi] inside the loop because m_pData is written prior to the copy loop). Finally, if the previous buffer pointer was non-null, it releases it via delete[] (je_crt_006b2306). Edge cases: newCount == 0 clears m_pData to null and skips allocation while still freeing the old buffer; negative newCount is clamped for copyCount via signed jge/jle checks (copy loop skipped), though passing negative newCount into new[] would multiply by 4 as an unsigned allocation size.
 */

#include "je_common.h"

struct DynArray {
    uint32_t *m_pData;
    int32_t m_nCount;

    void sub_005a1c70(int32_t newCount);
};

void DynArray::sub_005a1c70(int32_t newCount) {
    uint32_t *oldData = m_pData;
    int32_t copyCount = m_nCount;
    if (newCount < copyCount) {
        copyCount = newCount;
    }
    m_nCount = newCount;
    if (newCount != 0) {
        m_pData = new uint32_t[newCount];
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
