// Function: je_game_00694210
// Address:  0x00694210 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:24:36.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00694210
/*
 * Notes:
 * Role and Subsystem:
 * CVirtualMachineStack::ModifyInteger is a __thiscall helper in the BioWare Aurora NWScript virtual machine stack implementation (BioWare_GameLogic.cpp, adjacent to BasePointer / StackPointer / TotalSize serialization and VM stack error handlers near 0x00693FD7–0x006942BE). It performs an in-place integer addition (used for NWScript INC/DEC stack-slot opcodes such as INCISP/DECISP/INCIBP/DECIBP) on a validated integer slot of the VM stack.
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CVirtualMachineStack instance with layout:
 *   - +0x00: m_nStackPointer (int32_t)
 *   - +0x04: m_nBasePointer (int32_t)
 *   - +0x08: m_nTotalSize (int32_t)
 *   - +0x0C: m_pchAuxTypes (uint8_t* array of per-slot VM type tags; tag 3 = integer)
 *   - +0x10: m_pStackNodes (int32_t* array of 32-bit stack slot values)
 *   - +0x14: m_nAllocatedSize (int32_t non-zero flag/capacity guard; may also hold m_pVM pointer)
 * - nIndex ([esp+0x4]): zero-based signed stack slot index.
 * - nDelta ([esp+0x8]): signed 32-bit integer delta to add to the slot.
 * 
 * Algorithm and Side Effects:
 * 1. Checks that nIndex >= 0; returns immediately if negative.
 * 2. Checks that [this + 0x14] != 0; returns immediately if uninitialized/empty.
 * 3. Checks that m_pchAuxTypes[nIndex] == 3 (NWScript integer type tag); returns without modifying memory if the slot holds any other type.
 * 4. Adds nDelta in-place to m_pStackNodes[nIndex].
 * 
 * Edge Cases and Compiler Codegen:
 * There is no upper-bound check against m_nTotalSize; callers must ensure nIndex is within allocated bounds. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the three short-circuit checks compile to three branch-to-epilogue guards (`test/jl`, `test/je`, `cmp/jne`) sharing a single `ret 0x8`, with `lea eax, [ecx+eax*4]` + `add [eax], edx` for the in-place compound assignment.
 */

#include "je_common.h"

class CVirtualMachineStack {
public:
    int32_t m_nStackPointer;
    int32_t m_nBasePointer;
    int32_t m_nTotalSize;
    uint8_t* m_pchAuxTypes;
    int32_t* m_pStackNodes;
    int32_t m_nAllocatedSize;

    void ModifyInteger(int32_t nIndex, int32_t nDelta);
};

void CVirtualMachineStack::ModifyInteger(int32_t nIndex, int32_t nDelta) {
    if (nIndex >= 0 && m_nAllocatedSize != 0 && m_pchAuxTypes[nIndex] == 3) {
        m_pStackNodes[nIndex] += nDelta;
    }
}
