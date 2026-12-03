// Function: je_res_00659d60
// Address:  0x00659d60 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:06.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00659d60
/*
 * Notes:
 * Purpose: Member forwarding thunk or tail-call wrapper in Resource_Scripting.cpp (VA 0x00659d60, 8 bytes, referenced by je_crt_0052a000) that advances the this pointer by +4 bytes to an embedded subobject and tail-jumps directly to its method. Struct offsets: COuter places a 4-byte field (m_nPad, such as a vptr or 32-bit state/header word) at offset +0x00 and the CInner member subobject m_inner at offset +0x04. ABI and codegen rationale: Both COuter::sub_00659d60() and CInner::Helper() use __thiscall with this passed in ECX and zero stack parameters (0 callee-popped args). Under /O2 /Ob2 /Oy, MSVC performs tail-call optimization when the last statement calls an out-of-line __thiscall helper with compatible stack cleanup, lowering the call to add ecx, 0x4 followed by jmp <rel> without creating a stack frame. Edge cases: Because ECX is adjusted unconditionally before the jump, callers must pass a valid non-null COuter instance (a null this pointer becomes 0x4 rather than staying null), and CInner::Helper() must remain externally defined so the compiler emits a tail jump rather than inlining.
 */

#include "je_common.h"

struct CInner {
    void Helper();
};

struct COuter {
    uint32_t m_nPad;
    CInner m_inner;
    void sub_00659d60();
};

void COuter::sub_00659d60() {
    m_inner.Helper();
}
