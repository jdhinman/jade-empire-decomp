// Function: je_render_005da120
// Address:  0x005da120 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:56.825Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da120
/*
 * Notes:
 * Compiler-generated MSVC 7.1 scalar deleting destructor (`CAuroraRenderPass::ScalarDeletingDestructor`, VA `0x005da120`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`, `[esp+0x4]` = `unsigned int nFlags`), cleaning up 4 bytes (`ret 0x4`) and returning `this` in `eax`.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and saves `this` (`ecx`) into `esi`.
 * 2. Calls the non-virtual destructor `CAuroraRenderPass::Destroy` at `0x005da0f0` with `ecx = this` to release render-pass resources and restore the class vtable.
 * 3. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`); when set, pushes `esi` and calls global `operator delete` (`0x006b2306`) with `add esp, 4`.
 * 4. Moves `esi` into `eax`, restores `esi`, and returns.
 * 
 * Edge cases and codegen notes:
 * - When `nFlags == 0`, runs member teardown without freeing the object memory (placement/stack destruction path).
 * - Compiled cleanly with MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and exact 11/11 instruction parity.
 */

#include "je_common.h"

void __cdecl operator delete(void* pBlock);

class CAuroraRenderPass {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraRenderPass::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
