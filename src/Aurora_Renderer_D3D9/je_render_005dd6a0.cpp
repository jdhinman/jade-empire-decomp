// Function: je_render_005dd6a0
// Address:  0x005dd6a0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:59.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd6a0
/*
 * Notes:
 * Compiler-generated MSVC 7.1 scalar deleting destructor (`CAuroraMaterialNode::ScalarDeletingDestructor`, VA `0x005dd6a0`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`, `[esp+0x4]` = `unsigned int nFlags`), cleaning up 4 bytes (`ret 0x4`) and returning `this` in `eax`.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the non-virtual destructor `CAuroraMaterialNode::Destroy` at `0x005dc580` with `ecx = this` to clean up material state and shader bindings.
 * 3. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`); if set, pushes `esi` and invokes global `operator delete` (`0x006b2306`) followed by `add esp, 4`.
 * 4. Moves `esi` into `eax`, restores `esi`, and returns.
 * 
 * Edge cases and codegen notes:
 * - Leaves storage intact when `nFlags == 0`, supporting in-place or derived-class teardown.
 * - Compiled cleanly with MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and exact 11/11 instruction parity.
 */

#include "je_common.h"

void __cdecl operator delete(void* pBlock);

class CAuroraMaterialNode {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraMaterialNode::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
