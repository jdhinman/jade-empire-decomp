// Function: je_crt_00694940
// Address:  0x00694940 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:32:26.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694940
/*
 * Notes:
 * CVirtualMachine::StackPushInteger pushes a 32-bit integer value onto the Aurora NWScript virtual machine runtime stack (Engine_Runtime_CRT.cpp / VM runtime).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CVirtualMachine*` instance containing an embedded `CVirtualMachineStack m_cRunTimeStack` at offset `+0x190`.
 * - `CVirtualMachineStack` fields: `+0x00` `m_nStackPointer` (top-of-stack element count), `+0x04` `m_nBasePointer`, `+0x08` `m_nTotalSize` (capacity, growing in blocks of 256), `+0x0C` `m_pchStackTypes` (per-slot type tag array), and `+0x10` (`this + 0x1A0`) `m_pStackNodes` (array of 32-bit value slots).
 * - `nValue` (`[esp+0x4]`): 32-bit signed integer to push onto the VM stack.
 * 
 * Behavior & Side Effects:
 * - Calls `m_cRunTimeStack.AddToTopOfStack(3)`, where `3` is the NWScript VM auxiliary type code for an integer slot; `AddToTopOfStack` grows both `m_pchStackTypes` and `m_pStackNodes` if `m_nStackPointer == m_nTotalSize`, records the type tag, and increments `m_nStackPointer`.
 * - Stores `nValue` at `m_cRunTimeStack.m_pStackNodes[m_cRunTimeStack.m_nStackPointer - 1]`.
 * - Always returns `1` (TRUE) to indicate the push succeeded.
 * 
 * Codegen Notes:
 * - Embedding `CVirtualMachineStack` at `+0x190` makes MSVC 7.1 hold `&m_cRunTimeStack` in `edi` (`lea edi, [esi+0x190]`), read `m_nStackPointer` via `[edi]`, read `m_pStackNodes` via `[esi+0x1A0]`, and emit scaled indexed addressing `[ecx+eax*4-0x4]` with `ret 0x4`.
 */

#include "je_common.h"

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    unsigned char* m_pchStackTypes;
    int* m_pStackNodes;

    void AddToTopOfStack(int nAuxCode);
};

class CVirtualMachine {
public:
    unsigned char m_pad00[0x190];
    CVirtualMachineStack m_cRunTimeStack;

    int StackPushInteger(int nValue);
};

int CVirtualMachine::StackPushInteger(int nValue) {
    m_cRunTimeStack.AddToTopOfStack(3);
    m_cRunTimeStack.m_pStackNodes[m_cRunTimeStack.m_nStackPointer - 1] = nValue;
    return 1;
}
