// Function: je_crt_00471700
// Address:  0x00471700 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:58:35.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471700
/*
 * Notes:
 * Engine runtime dynamic array insertion method (Insert) at VA 0x00471700 (Engine_Runtime_CRT.cpp, 130 bytes). Purpose: Inserts a 32-bit element (const uint32_t& item, or pointer/handle passed by const reference) into a BioWare dynamic array container at index nIndex. First validates 0 <= nIndex < m_nNum + 1, invoking g_pDebugSystem->m_pAssert->AssertFailed(0x838, file, 0) (je_res_006531f0) on failure. Saves the prior count i = m_nNum, calls Add(item) (je_crt_0049ff40) to grow the buffer and increment m_nNum, then shifts elements [nIndex .. i-1] right by one slot in descending order. Verifies the loop invariant i == nIndex (asserting at line 0x840 if violated) before storing item at m_pData[nIndex]. Calling convention: 32-bit x86 __thiscall (this in ECX, 2 stack arguments: const uint32_t& item at [esp+4], int32_t nIndex at [esp+8], callee cleans 8 bytes via ret 0x8). Struct layout (UInt32Array): offset 0x00 int32_t m_nNum, offset 0x04 int32_t m_nArraySize, offset 0x08 uint32_t* m_pData. MSVC .NET 2003 codegen idiom: The post-loop check if (i != nIndex) directly reuses the CPU flags left by cmp esi, ebx from either the loop guard or the loop back-edge, and m_pData is reloaded inside the loop because Add/memory writes can alias it.
 */

#include "je_common.h"

struct DebugAssertHandler {
    void AssertFailed(int32_t line, const char* file, int32_t flag);
};

struct DebugSystem {
    uint8_t pad00[0x08];
    DebugAssertHandler* m_pAssert;
};

extern DebugSystem* g_pDebugSystem;

struct UInt32Array {
    int32_t m_nNum;
    int32_t m_nArraySize;
    uint32_t* m_pData;

    void Add(const uint32_t& item);
    void sub_00471700(const uint32_t& item, int32_t nIndex);
};

void UInt32Array::sub_00471700(const uint32_t& item, int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum + 1) {
        g_pDebugSystem->m_pAssert->AssertFailed(0x838, "array.cpp", 0);
    }
    int32_t i = m_nNum;
    Add(item);
    for (; i > nIndex; --i) {
        m_pData[i] = m_pData[i - 1];
    }
    if (i != nIndex) {
        g_pDebugSystem->m_pAssert->AssertFailed(0x840, "array.cpp", 0);
    }
    m_pData[nIndex] = item;
}
