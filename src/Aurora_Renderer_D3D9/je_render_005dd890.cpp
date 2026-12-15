// Function: je_render_005dd890
// Address:  0x005dd890 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:58:24.155Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd890
/*
 * Notes:
 * ApplyRenderStateColor (VA 0x005DD890, 56 bytes, Aurora_Renderer_D3D9.cpp) is a `__cdecl` Aurora D3D9 renderer helper that submits a 3-component color vector and scalar alpha/intensity value from a render state object to the renderer interface's virtual slot 68 (`vtable+0x110`).
 * 
 * Parameters & Struct Layout:
 * - `pState` (`CAurRenderState*`, `[esp+4]`): Render state structure storing `Vector3 m_vColor` (12 bytes) at `+0x130` and `float m_fAlpha` (4 bytes) at `+0x13C`.
 * - `pRenderer` (`CAurRenderer*`, `[esp+8]`): Abstract Aurora renderer object whose virtual table slot 68 (`vtable+0x110`) accepts `(Vector3 vColor, float fAlpha, int32_t bEnable)` via `__thiscall`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `pState` into `eax`, `pRenderer` into `ecx`, and `pRenderer`'s vtable pointer into `edx`.
 * 2. Pushes `1` (`bEnable`) and `pState->m_fAlpha` (`[eax+0x13C]`) onto the stack.
 * 3. Reserves 12 bytes on the stack (`sub esp, 0xC`) and copies the three dwords of `pState->m_vColor` (`+0x130..+0x13B`) by value into the argument slot.
 * 4. Calls `pRenderer->vtable[68](pState->m_vColor, pState->m_fAlpha, 1)` (`call DWORD PTR [edx+0x110]`), which cleans up the 20-byte callee-cleaned argument frame.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` transfers `m_fAlpha` directly through integer register `esi` without touching the x87 FPU, and unrolls the 12-byte by-value `Vector3` stack copy into three dword load/store pairs using `edi` and `eax`.
 */

#include "je_common.h"

class CAurRenderer {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void SetFogColorAndAlpha(Vector3 vColor, float fAlpha, int32_t bEnable) = 0;
};

struct CAurRenderState {
    uint8_t m_pad00[0x130];
    Vector3 m_vColor;
    float m_fAlpha;
};

void ApplyRenderStateColor(CAurRenderState* pState, CAurRenderer* pRenderer) {
    pRenderer->SetFogColorAndAlpha(pState->m_vColor, pState->m_fAlpha, 1);
}
