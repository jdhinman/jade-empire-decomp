// Function: je_crt_005145b0
// Address:  0x005145b0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:19:55.671Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005145b0
/*
 * Notes:
 * sub_005145b0 (8 bytes, Engine_Runtime_CRT.cpp) is a tail-call forwarding thunk that adjusts the ECX `this` pointer by +0x8 bytes and jumps directly to a target member function. Struct layout places two 32-bit fields at +0x00 and +0x04 (`m_nField0`, `m_nField4`), locating the embedded `CInner` subobject (or secondary base) at offset +0x08. Under MSVC 2003 `/O2 /Ob2 /Oy`, the compiler eliminates the call/ret pair and emits `add ecx, 0x8` followed by `jmp <rel>`, preserving any stack arguments passed by callers (`je_crt_0042d270`, `je_crt_00517180`, `je_crt_005182a0`) and returning directly from the callee. No stack frame, `/GS` cookie, or `/EHsc` SEH record is emitted. Edge case: passing a null `this` pointer shifts ECX to `0x00000008` before entering the target, and if the target takes stack parameters they are forwarded untouched.
 */

#include "je_common.h"

struct CInner {
    void Execute();
};

struct COuter {
    uint32_t m_nField0;
    uint32_t m_nField4;
    CInner m_inner;
    void sub_005145b0();
};

void COuter::sub_005145b0() {
    m_inner.Execute();
}
