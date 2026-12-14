// Function: je_crt_0058b910
// Address:  0x0058b910 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:02:37.545Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b910
/*
 * Notes:
 * Role & Subsystem: Container membership predicate (modeled as CExoIdList::Contains in Engine_Runtime_CRT.cpp), invoked by six combat/gameplay callers (0x004ba210, 0x004ba340, 0x004bb980, 0x004bbd90, 0x004bbe30, 0x004bbf70) to check whether a 32-bit identifier or entry is present in the list.
 * 
 * Parameters & Calling Convention:
 * - Calling convention: __thiscall (this in ECX forwarded directly to FindIndex, 1 32-bit stack argument nValue at [esp+0x4]; callee cleans 4 bytes via ret 0x4).
 * - Callee: CExoIdList::FindIndex(uint32_t) at 0x0058b5c0 (__thiscall, returns 0-based index or -1 / 0xFFFFFFFF if absent).
 * - Return value: 32-bit integer boolean in EAX (1 if found, 0 if FindIndex returns -1).
 * 
 * Algorithm & Side Effects:
 * 1. Forwards this (ECX) and nValue to FindIndex(nValue).
 * 2. Compares the returned index against -1 (0xFFFFFFFF) and returns 1 when not equal, 0 otherwise.
 * 3. No side effects or local stack allocation.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Returns a full 32-bit int (0 or 1) rather than an 8-bit bool so callers can test EAX directly without zero-extension.
 * - MSVC 7.1 (/O2) preserves ECX untouched across the argument forward, emits a branchless xor ecx, ecx / cmp eax, -1 / setne cl / mov eax, ecx sequence, and requires zero callee-saved registers.
 */

#include "je_common.h"

class CExoIdList {
public:
    int FindIndex(uint32_t nValue);
    int Contains(uint32_t nValue);
};

int CExoIdList::Contains(uint32_t nValue) {
    return FindIndex(nValue) != -1;
}
