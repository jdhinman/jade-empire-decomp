// Function: je_render_00598c50
// Address:  0x00598c50 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:24:12.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598c50
/*
 * Notes:
 * Subsystem & Role:
 * Compiler-generated scalar deleting destructor (`??_GCAurRenderConfig@@UAEPAXI@Z`) occupying vtable slot 0 (`0x00705bd8`) for an Aurora Direct3D 9 renderer configuration base object (`CAurRenderConfig`, associated with renderer settings `ScrH`, `DispFmt`, `Windowed`, `SoftShadows`, `FSAA`, `BloomLighting`, `FrameBufferFx`, and `FocusTrails`) in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x4]` prior to saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests bit 0 (`nFlags & 1`) directly at `[esp+0x4]` before pushing `ESI`.
 * 2. Preserves `ESI`, caches `this` (`ECX`) in `ESI`, and resets the object's vtable pointer (`[esi]`) to `0x00705bd8` (the inlined empty virtual destructor body).
 * 3. If bit 0 of `nFlags` was set (heap `delete`), invokes global `::operator delete(this)` (`0x006b2306`) with `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * Defining an empty inline `virtual ~CAurRenderConfig() {}` causes MSVC 7.1 `/O2 /Oy` to inline the vtable store and hoist `test BYTE PTR [esp+0x4], 0x1` ahead of `push esi`, producing this exact 11-instruction, 31-byte function with zero stack delta.
 */

class CAurRenderConfig {
public:
    virtual ~CAurRenderConfig() {}
};

CAurRenderConfig* CreateAurRenderConfig() {
    return new CAurRenderConfig();
}
