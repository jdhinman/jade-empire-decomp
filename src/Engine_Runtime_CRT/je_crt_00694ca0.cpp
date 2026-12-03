// Function: je_crt_00694ca0
// Address:  0x00694ca0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:42.427Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694ca0
/*
 * Notes:
 * Purpose: Pops a 32-bit value of type tag 0x6 from the top of an embedded stack subobject into *pOut, truncating the stack via je_crt_00694770(idx) and returning 1 on success or 0 on failure. Struct offsets: Outer embeds Stack m_stack at +0x190, where Stack+0x00 (+0x190) is signed int32_t m_nCount, Stack+0x0c (+0x19c) is uint8_t* m_pTypes, and Stack+0x10 (+0x1a0) is uint32_t* m_pValues. ABI & codegen: __thiscall member function (this in ECX, uint32_t* pOut on stack, callee cleanup ret 0x4). Early returns with m_stack.m_nCount <= 0 and idx = m_stack.m_nCount - 1 cause MSVC 2003 to hoist lea edx,[ecx+0x190], read m_pTypes[m_nCount - 1] into bl before dec eax, and invoke m_stack.je_crt_00694770(idx) with ECX=&m_stack. Edge cases: returns 0 without modifying *pOut or stack state if m_nCount <= 0 or the top type tag != 6; assumes pOut is non-null when both checks pass.
 */

#include "je_common.h"

struct Stack {
    int32_t m_nCount;
    int32_t m_nUnk4;
    int32_t m_nUnk8;
    uint8_t* m_pTypes;
    uint32_t* m_pValues;

    void je_crt_00694770(int32_t nCount);
};

struct Outer {
    uint8_t m_pad[0x190];
    Stack m_stack;

    int32_t sub_00694ca0(uint32_t* pOut);
};

int32_t Outer::sub_00694ca0(uint32_t* pOut) {
    if (m_stack.m_nCount <= 0) {
        return 0;
    }
    int32_t idx = m_stack.m_nCount - 1;
    if (m_stack.m_pTypes[idx] != 6) {
        return 0;
    }
    *pOut = m_stack.m_pValues[idx];
    m_stack.je_crt_00694770(idx);
    return 1;
}
