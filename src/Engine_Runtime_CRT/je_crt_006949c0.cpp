// Function: je_crt_006949c0
// Address:  0x006949c0 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:32:34.035Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006949c0
/*
 * Notes:
 * CVirtualMachineStack::PushValue pushes a 32-bit typed value (type tag `4`, e.g., `FLOAT` or `OBJECT_ID` depending on Aurora VM type enum) onto the script virtual machine's value stack and returns `1` on success.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): `CVirtualMachineStack*` instance (or `CVirtualMachine*` embedding the stack at offset `0x190`).
 * - `m_StackTypes` (at `this + 0x190`, 16 bytes): embedded stack-metadata subobject whose first dword (`[this+0x190]`) stores the current stack pointer/element count `m_nCount`, updated by `CScriptStackTypes::PushType(int32_t)` (`0x00693F50`).
 * - `m_pValues` (at `this + 0x1A0`): pointer to the contiguous 32-bit value array backing the VM stack.
 * - `nValue` (`[esp+0x4]`, callee-cleaned `ret 0x4`): 32-bit value to store in the newly pushed slot.
 * 
 * Algorithm & Side Effects:
 * - Calls `m_StackTypes.PushType(4)` to grow/advance the stack and record type tag `4` (incrementing `m_StackTypes.m_nCount`).
 * - Reads the updated `m_nCount` from `[this+0x190]` and writes `nValue` to `m_pValues[m_nCount - 1]`.
 * - Always returns `1`.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` caches `&m_StackTypes` (`lea edi, [esi+0x190]`) in `edi` across the `PushType(4)` call so it can reload `m_nCount` via `[edi]` without recomputing `esi+0x190`, and folds the `-1` index offset into `[ecx+eax*4-0x4]`.
 */

#include "je_common.h"

struct CScriptStackTypes {
    int32_t m_nCount;
    uint8_t m_pad04[0x0C];

    void PushType(int32_t nType);
};

class CVirtualMachineStack {
public:
    uint8_t m_pad00[0x190];
    CScriptStackTypes m_StackTypes;
    uint32_t* m_pValues;

    int32_t PushValue(uint32_t nValue);
};

int32_t CVirtualMachineStack::PushValue(uint32_t nValue) {
    m_StackTypes.PushType(4);
    m_pValues[m_StackTypes.m_nCount - 1] = nValue;
    return 1;
}
