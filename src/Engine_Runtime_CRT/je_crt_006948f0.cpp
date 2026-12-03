// Function: je_crt_006948f0
// Address:  0x006948f0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:35:21.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006948f0
/*
 * Notes:
 * Purpose: Pops a 32-bit integer value (type tag 3) from the script VM stack embedded in the parent object (CVirtualMachine), storing the popped value in *outValue and removing the top entry via je_crt_00694770 (CVMStack::Remove). Returns 1 on success and 0 on failure.
 * 
 * Struct Offsets: The CVMStack subobject starts at offset +0x190 relative to this (ECX): +0x190 (+0x00) is int32_t m_nCount, +0x19c (+0x0c) is uint8_t* m_pTypes, and +0x1a0 (+0x10) is int32_t* m_pValues.
 * 
 * ABI & Codegen Rationale: Member function uses __thiscall (ECX=this, 1 stack arg outValue, ret 0x4). Caching m_nCount in a local int32_t before the <= 0 early return allows MSVC 2003 to hoist lea edx, [ecx+0x190] ahead of jg and emit the shrink-wrapped xor eax, eax; ret 0x4 path before pushing ebx/esi. Using int32_t top = count - 1 and an early return on m_stack.m_pTypes[top] != 3 produces mov bl, [eax+esi-1], dec eax, cmp bl, 3, and je with an inline failure epilogue.
 * 
 * Edge Cases: Safely returns 0 without dereferencing outValue or modifying the stack when m_nCount <= 0 or when the top element's type tag is not 3. Assumes outValue is a valid non-null pointer whenever the stack top has type tag 3.
 */

#include "je_common.h"

struct CVMStack {
    int32_t m_nCount;
    int32_t m_nCapacity;
    int32_t m_nUnknown;
    uint8_t* m_pTypes;
    int32_t* m_pValues;

    void Remove(int32_t index);
};

class CVirtualMachine {
public:
    uint8_t m_pad[0x190];
    CVMStack m_stack;

    int32_t sub_006948f0(int32_t* outValue);
};

int32_t CVirtualMachine::sub_006948f0(int32_t* outValue) {
    int32_t count = m_stack.m_nCount;
    if (count <= 0) {
        return 0;
    }
    int32_t top = count - 1;
    if (m_stack.m_pTypes[top] != 3) {
        return 0;
    }
    *outValue = m_stack.m_pValues[top];
    m_stack.Remove(top);
    return 1;
}
