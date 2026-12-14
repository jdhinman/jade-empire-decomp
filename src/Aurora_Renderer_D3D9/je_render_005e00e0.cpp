// Function: je_render_005e00e0
// Address:  0x005e00e0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:40:57.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e00e0
/*
 * Notes:
 * Role & Subsystem:
 * Virtual floating-point accessor on an Aurora D3D9 renderer node (`CAuroraRenderNode::GetRenderStateValue`, `Aurora_Renderer_D3D9.cpp`), installed at vtable slot index 29 (offset `0x74`) of vtable `0x0070aa88` (entry `0x0070aafc`).
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, zero stack arguments, plain `ret`) and returns a 32-bit `float` on the x87 FPU stack (`ST(0)`).
 * - `this + 0x210`: `CAuroraRenderState* m_pRenderState` — pointer to an attached polymorphic render-state or animation/controller sub-object.
 * - `m_pRenderState` vtable `+0x1c` (slot 7): `int IsActive()` — virtual predicate queried before reading the float payload.
 * - `m_pRenderState + 0x3c`: `float m_fValue` — floating-point parameter returned when the sub-object is present and active.
 * 
 * Algorithm & Side Effects:
 * Preserves `esi` for `this`, checks `m_pRenderState != NULL`, and if non-null invokes `m_pRenderState->IsActive()` via virtual dispatch (`[eax+0x1c]`). When the predicate returns non-zero, reloads `m_pRenderState` (since the virtual call may clobber caller-saved registers or mutate state) and loads `m_fValue` from `[ecx+0x3c]` onto `ST(0)`. Otherwise falls back to returning `0.0f` loaded from `.rdata` (`0x006e1848`). Read-only aside from any side effects inside `IsActive()`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy /G7`, the short-circuit `if (m_pRenderState && m_pRenderState->IsActive())` emits `cmp DWORD PTR [esi+0x210], 0` directly without caching the pointer in a callee-saved register, and loads `0.0f` via `fld DWORD PTR ds:<addr>` rather than `fldz`.
 */

#include "je_common.h"

class CAuroraRenderState {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual int IsActive();

    unsigned char m_pad04[0x38];
    float m_fValue;
};

class CAuroraRenderNode {
public:
    unsigned char m_pad00[0x210];
    CAuroraRenderState* m_pRenderState;

    float GetRenderStateValue();
};

float CAuroraRenderNode::GetRenderStateValue() {
    if (m_pRenderState && m_pRenderState->IsActive()) {
        return m_pRenderState->m_fValue;
    }
    return 0.0f;
}
