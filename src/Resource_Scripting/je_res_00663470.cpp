// Function: je_res_00663470
// Address:  0x00663470 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:51.300Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663470
/*
 * Notes:
 * Purpose: sub_00663470 (je_res_00663470, Resource_Scripting.cpp) is a predicate/accessor method that tests whether the 32-bit field at offset +0x4 of the object (such as a handle, pointer, count, or status word) is non-zero, returning true if set and false otherwise. Struct offsets: +0x00 (m_unk00, 4 bytes) is an unreferenced header/vptr/base field; +0x04 (m_field04, 4 bytes) is the uint32_t value compared against zero. ABI/codegen rationale: Uses MSVC .NET 2003 __thiscall with `this` passed in ECX and zero stack parameters (plain `ret`). Under `/O2 /Ob2 /Oi /Oy`, returning `bool` from `m_field04 != 0` prompts the compiler to issue `xor eax, eax` first, reuse EAX as the zero operand in `cmp dword ptr [ecx+4], eax`, and materialize the boolean result into AL with `setne al` (9 bytes total). Edge cases: `this` is assumed non-null (no guard before reading `[ecx+4]`). Pre-clearing EAX via `xor eax, eax` guarantees upper bits [31:8] are zeroed alongside AL.
 */

#include "je_common.h"

struct CScriptData {
    uint32_t m_unk00;
    uint32_t m_field04;
    bool sub_00663470();
};

bool CScriptData::sub_00663470() {
    return m_field04 != 0;
}
