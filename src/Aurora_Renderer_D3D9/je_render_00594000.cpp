// Function: je_render_00594000
// Address:  0x00594000 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:08.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594000
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall state-pair setter (VA 0x00594000, 140 bytes including its 6-entry 24-byte jump table, ret 0xc) on the D3D9 renderer wrapper. It takes a 1-based mode selector at [esp+0x4] and two 32-bit values at [esp+0x8] and [esp+0xc]. The switch subtracts 1 (add eax, -1) and range-checks against 5 (values 1..6) before dispatching through a 6-entry jump table to four distinct setter bodies that dereference the state object pointer at [this+0x8] (m_pState) and write the 64-bit value pair into consecutive 8-byte slots at offsets +0x0c/+0x10, +0x14/+0x18, +0x1c/+0x20, and +0x24/+0x28. Codegen rationale: writing two separate fields directly through m_pState->field causes MSVC 2003 to reload [ecx+0x8] between stores due to potential aliasing, and direct 8-byte struct/uint64_t copies allocate m_pState in EAX instead of ECX; delegating to inlined __thiscall setters on RendererState under /Ob2 preserves ECX for m_pState and uses EAX/EDX for the pair loads and stores. Edge cases: any mode outside 1..6 (or unmapped gap entries in the 1..6 range) branches to the default error path, which calls cdecl diagnostic helper je_render_00596ce0 with a static error string pointer and cleans up the argument via pop ecx before returning.
 */

#include "je_common.h"

extern "C" void __cdecl je_render_00596ce0(const char *msg);

struct RendererState {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    uint32_t m_nPad08;
    uint32_t m_nSlot0Lo;
    uint32_t m_nSlot0Hi;
    uint32_t m_nSlot1Lo;
    uint32_t m_nSlot1Hi;
    uint32_t m_nSlot2Lo;
    uint32_t m_nSlot2Hi;
    uint32_t m_nSlot3Lo;
    uint32_t m_nSlot3Hi;

    void SetSlot0(uint32_t a, uint32_t b) { m_nSlot0Lo = a; m_nSlot0Hi = b; }
    void SetSlot1(uint32_t a, uint32_t b) { m_nSlot1Lo = a; m_nSlot1Hi = b; }
    void SetSlot2(uint32_t a, uint32_t b) { m_nSlot2Lo = a; m_nSlot2Hi = b; }
    void SetSlot3(uint32_t a, uint32_t b) { m_nSlot3Lo = a; m_nSlot3Hi = b; }
};

struct AuroraRendererD3D9 {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    RendererState *m_pState;

    void sub_00594000(int32_t mode, uint32_t a, uint32_t b);
};

void AuroraRendererD3D9::sub_00594000(int32_t mode, uint32_t a, uint32_t b) {
    switch (mode) {
    case 1:
        m_pState->SetSlot0(a, b);
        break;
    case 2:
        m_pState->SetSlot1(a, b);
        break;
    case 3:
        m_pState->SetSlot2(a, b);
        break;
    case 6:
        m_pState->SetSlot3(a, b);
        break;
    default:
        je_render_00596ce0("Invalid render mode");
        break;
    }
}
