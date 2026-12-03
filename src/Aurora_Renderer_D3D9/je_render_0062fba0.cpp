// Function: je_render_0062fba0
// Address:  0x0062fba0 (597 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:06:34.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fba0
/*
 * Notes:
 * Function sub_0062fba0 (Aurora_Renderer_D3D9.cpp, 597 bytes, VA 0x0062fba0, called by je_render_0063c7d0) is a 0-argument __thiscall method on a D3D9 renderer state object (this in ECX) that synchronizes a contiguous block of cached state fields from a source object pointed to by this+0x04 (m_pSource) and then tail-calls a follow-up update/apply method on this. Every copied field preserves a constant +0xB8 offset delta between source and destination: 12 32-bit scalar fields from m_pSource+0x100..0x12c to this+0x48..0x74; three 12-byte Vector3 structs copied out of declaration order (m_pSource+0x130->this+0x78, m_pSource+0x148->this+0x90, then m_pSource+0x13c->this+0x84); 32 32-bit scalar fields from m_pSource+0x154..0x1d0 to this+0x9c..0x118; and a single trailing byte/boolean flag from m_pSource+0x1d4 to this+0x11c. Under MSVC .NET 2003 (/O2 /Oy), using 32-bit scalar fields yields direct mov edx / mov pairs, while assigning 12-byte Vector3 structs causes the compiler to lazily push esi and edi after the first 12 scalar copies and emit lea-based 3-DWORD aggregate transfers. Finally, ECX remains preserved across the method so the trailing 0-arg member call optimizes to a tail jmp <rel> after restoring edi and esi. Edge case: m_pSource at this+0x04 is dereferenced unconditionally without a null check, so callers must guarantee a valid source state pointer before invoking sub_0062fba0.
 */

#include "je_common.h"

struct AuroraD3D9SourceState {
    uint8_t m_pad0[0x100];
    uint32_t m_stateA00, m_stateA01, m_stateA02, m_stateA03;
    uint32_t m_stateA04, m_stateA05, m_stateA06, m_stateA07;
    uint32_t m_stateA08, m_stateA09, m_stateA10, m_stateA11;
    Vector3 m_vecA;
    Vector3 m_vecB;
    Vector3 m_vecC;
    uint32_t m_stateB00, m_stateB01, m_stateB02, m_stateB03;
    uint32_t m_stateB04, m_stateB05, m_stateB06, m_stateB07;
    uint32_t m_stateB08, m_stateB09, m_stateB10, m_stateB11;
    uint32_t m_stateB12, m_stateB13, m_stateB14, m_stateB15;
    uint32_t m_stateB16, m_stateB17, m_stateB18, m_stateB19;
    uint32_t m_stateB20, m_stateB21, m_stateB22, m_stateB23;
    uint32_t m_stateB24, m_stateB25, m_stateB26, m_stateB27;
    uint32_t m_stateB28, m_stateB29, m_stateB30, m_stateB31;
    uint8_t m_stateFlag;
};

class CAuroraD3D9RendererState {
public:
    uint32_t m_pad0;
    AuroraD3D9SourceState* m_pSource;
    uint8_t m_pad1[0x40];
    uint32_t m_stateA00, m_stateA01, m_stateA02, m_stateA03;
    uint32_t m_stateA04, m_stateA05, m_stateA06, m_stateA07;
    uint32_t m_stateA08, m_stateA09, m_stateA10, m_stateA11;
    Vector3 m_vecA;
    Vector3 m_vecB;
    Vector3 m_vecC;
    uint32_t m_stateB00, m_stateB01, m_stateB02, m_stateB03;
    uint32_t m_stateB04, m_stateB05, m_stateB06, m_stateB07;
    uint32_t m_stateB08, m_stateB09, m_stateB10, m_stateB11;
    uint32_t m_stateB12, m_stateB13, m_stateB14, m_stateB15;
    uint32_t m_stateB16, m_stateB17, m_stateB18, m_stateB19;
    uint32_t m_stateB20, m_stateB21, m_stateB22, m_stateB23;
    uint32_t m_stateB24, m_stateB25, m_stateB26, m_stateB27;
    uint32_t m_stateB28, m_stateB29, m_stateB30, m_stateB31;
    uint8_t m_stateFlag;

    void ApplyRenderState();
    void sub_0062fba0();
};

void CAuroraD3D9RendererState::sub_0062fba0() {
    AuroraD3D9SourceState* src = m_pSource;
    m_stateA00 = src->m_stateA00;
    m_stateA01 = src->m_stateA01;
    m_stateA02 = src->m_stateA02;
    m_stateA03 = src->m_stateA03;
    m_stateA04 = src->m_stateA04;
    m_stateA05 = src->m_stateA05;
    m_stateA06 = src->m_stateA06;
    m_stateA07 = src->m_stateA07;
    m_stateA08 = src->m_stateA08;
    m_stateA09 = src->m_stateA09;
    m_stateA10 = src->m_stateA10;
    m_stateA11 = src->m_stateA11;
    m_vecA = src->m_vecA;
    m_vecC = src->m_vecC;
    m_vecB = src->m_vecB;
    m_stateB00 = src->m_stateB00;
    m_stateB01 = src->m_stateB01;
    m_stateB02 = src->m_stateB02;
    m_stateB03 = src->m_stateB03;
    m_stateB04 = src->m_stateB04;
    m_stateB05 = src->m_stateB05;
    m_stateB06 = src->m_stateB06;
    m_stateB07 = src->m_stateB07;
    m_stateB08 = src->m_stateB08;
    m_stateB09 = src->m_stateB09;
    m_stateB10 = src->m_stateB10;
    m_stateB11 = src->m_stateB11;
    m_stateB12 = src->m_stateB12;
    m_stateB13 = src->m_stateB13;
    m_stateB14 = src->m_stateB14;
    m_stateB15 = src->m_stateB15;
    m_stateB16 = src->m_stateB16;
    m_stateB17 = src->m_stateB17;
    m_stateB18 = src->m_stateB18;
    m_stateB19 = src->m_stateB19;
    m_stateB20 = src->m_stateB20;
    m_stateB21 = src->m_stateB21;
    m_stateB22 = src->m_stateB22;
    m_stateB23 = src->m_stateB23;
    m_stateB24 = src->m_stateB24;
    m_stateB25 = src->m_stateB25;
    m_stateB26 = src->m_stateB26;
    m_stateB27 = src->m_stateB27;
    m_stateB28 = src->m_stateB28;
    m_stateB29 = src->m_stateB29;
    m_stateB30 = src->m_stateB30;
    m_stateB31 = src->m_stateB31;
    m_stateFlag = src->m_stateFlag;
    ApplyRenderState();
}
