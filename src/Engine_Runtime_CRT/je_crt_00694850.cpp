// Function: je_crt_00694850
// Address:  0x00694850 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:21:42.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694850
/*
 * Notes:
 * CVirtualMachine::PopReturnAddress (Engine_Runtime_CRT.cpp) is a BioWare Aurora/Odyssey NWScript virtual machine helper that pops a saved bytecode instruction pointer off the VM's fixed-size call/return stack. It is paired with the adjacent push routine (which stores a return address and checks capacity against 0x80 / 128 entries) and is invoked from the main bytecode execution loop (CVirtualMachine::ExecuteCode) when executing a subroutine return opcode.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to CVirtualMachine instance.
 * - `pReturnAddress` (stack +0x4, int32_t*): output pointer receiving the popped bytecode offset on success.
 * - `m_nReturnStackDepth` (+0x1a8, int32_t): current number of active entries on the return stack (valid range 0..128).
 * - `m_aReturnStack` (+0x1ac, int32_t[128]): inline array of 32-bit saved instruction pointers.
 * 
 * Algorithm & Edge Cases:
 * - Decrements `m_nReturnStackDepth` in place.
 * - If the decremented depth is negative (stack underflow, e.g., returning from top-level script entry), clamps `m_nReturnStackDepth` back to 0 without writing to `*pReturnAddress` and returns 0 (FALSE).
 * - Otherwise reads `m_aReturnStack[m_nReturnStackDepth]`, writes it to `*pReturnAddress`, and returns 1 (TRUE).
 * - No null check is performed on `pReturnAddress`; callers must pass a valid pointer.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) compiles the pre-check decrement as `mov eax, [ecx+0x1a8]; dec eax; mov [ecx+0x1a8], eax; jns`, testing the sign flag directly from `dec eax` without an extra `cmp`, then indexes `[ecx+eax*4+0x1ac]` using the already-decremented register value.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    unsigned char m_pad000[0x1a8];
    int32_t m_nReturnStackDepth;
    int32_t m_aReturnStack[128];

    int32_t PopReturnAddress(int32_t* pReturnAddress);
};

int32_t CVirtualMachine::PopReturnAddress(int32_t* pReturnAddress) {
    m_nReturnStackDepth--;
    if (m_nReturnStackDepth < 0) {
        m_nReturnStackDepth = 0;
        return 0;
    }
    *pReturnAddress = m_aReturnStack[m_nReturnStackDepth];
    return 1;
}
