// Function: je_crt_004444d0
// Address:  0x004444d0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:45.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004444d0
/*
 * Notes:
 * Purpose & Control Flow: sub_004444d0 (Engine_Runtime_CRT.cpp, called from je_ai_0044b660) checks a state/capability flag via m_p0->fn_4b81f0(0x18). When non-zero, it configures the embedded subobject at +0x14 via fn_4362d0(10, 0, 0, 1); otherwise it invokes m_p0->fn_4c2720(0, 1, 1) followed by m_sub14.fn_4361d0(0, 0). Both paths converge on this->fn_443d80(arg0, 0) to finalize with the caller-supplied parameter. Struct Offsets: +0x00 holds Inner0* m_p0 (dereferenced twice via mov ecx, [esi]); +0x04..+0x13 is 16 bytes of padding; +0x14 embeds Inner14 m_sub14 (addressed via lea ecx, [esi+0x14]). ABI & Codegen Rationale: All methods use MSVC __thiscall (this in ECX, callee-cleaned stack; sub_004444d0 exits with ret 0x4). Writing fn_443d80(arg0, 0) once after the if/else causes MSVC /O2 to tail-duplicate the call sequence using EAX in both branches and hoist the common initial push 0x1 above the je instruction, matching all 35 instructions exactly. Edge Cases: m_p0 at offset +0x00 is dereferenced unconditionally without a null check, so callers must ensure m_p0 is initialized.
 */

#include "je_common.h"

struct Inner0 {
    int fn_4b81f0(int a);
    void fn_4c2720(int a, int b, int c);
};

struct Inner14 {
    void fn_4362d0(int a, int b, int c, int d);
    void fn_4361d0(int a, int b);
};

struct TargetObj {
    Inner0* m_p0;
    uint8_t m_pad[0x10];
    Inner14 m_sub14;

    void fn_443d80(int a, int b);
    void sub_004444d0(int arg0);
};

void TargetObj::sub_004444d0(int arg0) {
    if (m_p0->fn_4b81f0(0x18)) {
        m_sub14.fn_4362d0(0xa, 0, 0, 1);
    } else {
        m_p0->fn_4c2720(0, 1, 1);
        m_sub14.fn_4361d0(0, 0);
    }
    fn_443d80(arg0, 0);
}
