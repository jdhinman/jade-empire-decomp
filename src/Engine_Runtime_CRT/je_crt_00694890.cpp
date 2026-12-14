// Function: je_crt_00694890
// Address:  0x00694890 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:45:56.773Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694890
/*
 * Notes:
 * CVirtualMachine::PushReturnAddress pushes a bytecode return address onto the Aurora NWScript virtual machine's fixed-size call return stack and reports whether the stack remains below its 128-entry limit (Engine_Runtime_CRT.cpp / VM runtime).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CVirtualMachine*` instance with `int m_nReturnStackPointer` at offset `+0x1A8` (immediately following `CVirtualMachineStack m_cRunTimeStack` at `+0x190..+0x1A7`) and `int m_anReturnStack[128]` at offset `+0x1AC`.
 * - `nReturnAddress` (`[esp+0x4]`): 32-bit bytecode instruction offset to push for `JSR`/`RETN` subroutine calls.
 * - Return value (`EAX`): `1` if the incremented stack pointer is still `< 128`, or `0` if the 128-frame limit has been reached (overflow condition).
 * 
 * Behavior & Invariants:
 * - Writes `nReturnAddress` to `m_anReturnStack[m_nReturnStackPointer]`.
 * - Increments `m_nReturnStackPointer` by 1.
 * - Evaluates and returns `m_nReturnStackPointer < 128` as a 32-bit integer (`0` or `1`). Caller must ensure `m_nReturnStackPointer` is in `[0, 127]` prior to entry.
 * 
 * Codegen Notes:
 * - Indexing into the embedded `int m_anReturnStack[128]` causes MSVC 7.1 to conservatively reload `[ecx+0x1A8]` before incrementing, and returning `int` produces `xor eax, eax; cmp ecx, 0x80; setl al; ret 0x4`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    unsigned char m_pad00[0x1A8];
    int m_nReturnStackPointer;
    int m_anReturnStack[128];

    int PushReturnAddress(int nReturnAddress);
};

int CVirtualMachine::PushReturnAddress(int nReturnAddress) {
    m_anReturnStack[m_nReturnStackPointer] = nReturnAddress;
    m_nReturnStackPointer++;
    return m_nReturnStackPointer < 128;
}
