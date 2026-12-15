// Function: je_render_005a08b0
// Address:  0x005a08b0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:50:03.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a08b0
/*
 * Notes:
 * Three-argument forwarding wrapper (`CAuroraRenderer::DrawDebugLine`) in `Aurora_Renderer_D3D9.cpp`, delegating a two-endpoint 3D line or segment call to the four-argument virtual implementation with a default zero flags parameter.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): `CAuroraRenderer*`, dispatching through its primary vtable (`[ecx]`) at offset `+0xd8` (slot 54, `DrawDebugLineEx`).
 * - `vStart` (`[esp+0x04..0x0f]`): 12-byte `Vector3` passed by value (start coordinates).
 * - `vEnd` (`[esp+0x10..0x1b]`): 12-byte `Vector3` passed by value (end coordinates).
 * - `nColor` (`[esp+0x1c]`): 32-bit packed color or parameter forwarded directly to the virtual callee.
 * 
 * Algorithm & Side Effects:
 * Performs no local computation or state mutation; forwards `(vStart, vEnd, nColor, 0)` directly to `this->DrawDebugLineEx(...)` via virtual dispatch and returns immediately (preserving any return value in `eax` if applicable).
 * 
 * Compiler Codegen:
 * Compiled as `__thiscall` (`ret 0x1c`, 28 bytes of stack arguments). MSVC 7.1 pushes `0` and `nColor`, then allocates two 12-byte stack slots (`sub esp, 0xc`) and copies each `Vector3` component-by-component via `esi` before invoking `call DWORD PTR [eax+0xd8]`.
 */

#include "je_common.h"

class CAuroraRenderer {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void DrawDebugLineEx(Vector3 vStart, Vector3 vEnd, uint32_t nColor, int nFlags) = 0;

    void DrawDebugLine(Vector3 vStart, Vector3 vEnd, uint32_t nColor);
};

void CAuroraRenderer::DrawDebugLine(Vector3 vStart, Vector3 vEnd, uint32_t nColor) {
    DrawDebugLineEx(vStart, vEnd, nColor, 0);
}
