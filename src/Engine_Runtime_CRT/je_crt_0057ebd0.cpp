// Function: je_crt_0057ebd0
// Address:  0x0057ebd0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:20:40.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057ebd0
/*
 * Notes:
 * sub_0057ebd0 (Engine_Runtime_CRT.cpp, 8 bytes) is a compact tail-call forwarding thunk that shifts the incoming ECX pointer by +4 bytes before jumping directly to its target routine. In MSVC .NET 2003 (/O2 /Ob2 /Oy), this exact 2-instruction sequence (add ecx, 0x4; jmp <rel>) is produced when a __thiscall method on an outer object (RuntimeOuter) tail-calls a non-inlined __thiscall method on a member subobject (or secondary base subobject) located at struct offset +0x4 (past a 4-byte header or vtable pointer). Because there are zero stack-passed arguments, both caller and callee use plain stack state with 0 callee-popped bytes, enabling sibling tail-call elimination. Edge cases: passing a null pointer results in ECX becoming 0x4 before the jump target executes, which would fault on dereference inside the target.
 */

#include "je_common.h"

struct RuntimeInner {
    void Forward();
};

struct RuntimeOuter {
    uint32_t m_header;
    RuntimeInner m_inner;

    void sub_0057ebd0();
};

void RuntimeOuter::sub_0057ebd0() {
    m_inner.Forward();
}
