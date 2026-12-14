// Function: je_render_0059eb10
// Address:  0x0059eb10 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:08:56.394Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eb10
/*
 * Notes:
 * BioWare Aurora D3D9 renderer capability query (Aurora_Renderer_D3D9.cpp, VA 0x0059eb10, 38 bytes): `int CAuroraRenderState::HasCombinedCapability()`, a `__thiscall` predicate that tests whether either of two capability bit flags (`0x10` or `0x20`) is enabled on the current object.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraRenderState` (polymorphic object with vtable at `+0x00`).
 * - `virtual bool HasCapabilityFlag(int nFlag)` (vtable offset `+0x60`, slot 24): virtual flag query returning a 1-byte boolean in `al`.
 * 
 * Algorithm & Side Effects:
 * - Calls `HasCapabilityFlag(0x10)` via vtable slot `+0x60`.
 * - Short-circuits and returns `1` immediately if flag `0x10` is set; otherwise calls `HasCapabilityFlag(0x20)` via the same vtable slot `+0x60`.
 * - Returns `1` if flag `0x20` is set, or `0` if neither flag is active.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Preserves `esi` to hold `this` across both virtual calls, reloading the vtable pointer before each call (`mov eax, [esi]` / `mov edx, [esi]`) since virtual calls may theoretically alias object state.
 * - Emits short-circuit `test al, al; jne` branches to a shared `mov eax, 1; pop esi; ret` epilogue, with the false path (`xor eax, eax; pop esi; ret`) falling through inline.
 */

class CAuroraRenderState {
public:
    virtual void VFunc00() {}
    virtual void VFunc04() {}
    virtual void VFunc08() {}
    virtual void VFunc0C() {}
    virtual void VFunc10() {}
    virtual void VFunc14() {}
    virtual void VFunc18() {}
    virtual void VFunc1C() {}
    virtual void VFunc20() {}
    virtual void VFunc24() {}
    virtual void VFunc28() {}
    virtual void VFunc2C() {}
    virtual void VFunc30() {}
    virtual void VFunc34() {}
    virtual void VFunc38() {}
    virtual void VFunc3C() {}
    virtual void VFunc40() {}
    virtual void VFunc44() {}
    virtual void VFunc48() {}
    virtual void VFunc4C() {}
    virtual void VFunc50() {}
    virtual void VFunc54() {}
    virtual void VFunc58() {}
    virtual void VFunc5C() {}
    virtual bool HasCapabilityFlag(int nFlag) = 0; // +0x60

    int HasCombinedCapability();
};

int CAuroraRenderState::HasCombinedCapability() {
    if (HasCapabilityFlag(0x10) || HasCapabilityFlag(0x20)) {
        return 1;
    }
    return 0;
}
