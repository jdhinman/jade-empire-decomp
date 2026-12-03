// Function: je_crt_00694af0
// Address:  0x00694af0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:52.171Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694af0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x00694AF0, 78 bytes, ret 0x4) that pops a type-5 value from an embedded stack/parallel-array container at this+0x190. Struct layout: +0x190 is int32_t m_nCount, +0x19C is uint8_t* m_pTypes (element type tags), and +0x1A0 is uint32_t* m_pValues (4-byte payload/handle entries). ABI & codegen rationale: caching m_nCount in a local int32_t and indexing m_pTypes[--count] causes MSVC 2003 (/O2) to allocate count to esi, compute [esi+eax-1] before dec esi, hoist lea edi,[ecx+0x190] ahead of jle, and emit early-return 0 before the taken path. If count <= 0 or the top type tag != 5, it returns 0 without mutating the stack; otherwise it passes m_pValues[count] to outVal->SetValue (je_crt_00653700), calls m_stack.RemoveAt(count) (je_crt_00694770) with &m_stack in ecx, and returns 1.
 */

#include "je_common.h"

struct CScriptVarValue {
    void SetValue(uint32_t val);
};

struct CScriptStack {
    int32_t m_nCount;
    uint32_t m_nCapacity;
    uint32_t m_nGrow;
    uint8_t* m_pTypes;
    uint32_t* m_pValues;

    void RemoveAt(int32_t index);
};

struct CVirtualMachine {
    uint8_t pad[0x190];
    CScriptStack m_stack;

    int32_t sub_00694af0(CScriptVarValue* outVal);
};

int32_t CVirtualMachine::sub_00694af0(CScriptVarValue* outVal) {
    int32_t count = m_stack.m_nCount;
    if (count <= 0) {
        return 0;
    }
    if (m_stack.m_pTypes[--count] != 5) {
        return 0;
    }
    outVal->SetValue(m_stack.m_pValues[count]);
    m_stack.RemoveAt(count);
    return 1;
}
