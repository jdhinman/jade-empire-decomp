// Function: je_render_0061ca30
// Address:  0x0061ca30 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:15:43.633Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061ca30
/*
 * Notes:
 * Compiler-generated MSVC 7.1 scalar deleting destructor (`CAuroraParticleEmitter::ScalarDeletingDestructor`, VA `0x0061ca30`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`, `[esp+0x4]` = `unsigned int nFlags`), cleaning up 4 bytes (`ret 0x4`) and returning `this` in `eax`.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the non-virtual destructor `CAuroraParticleEmitter::Destroy` at `0x0061ca50` with `ecx = this` to tear down emitter buffers and restore class vtables.
 * 3. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`); when set, pushes `esi` and calls global `operator delete` (`0x006b2306`), followed by `add esp, 4`.
 * 4. Moves `esi` into `eax`, restores `esi`, and returns.
 * 
 * Edge cases and codegen notes:
 * - Skips memory deallocation when `nFlags == 0` (stack or placement-new teardown path).
 * - Compiled cleanly with MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and exact 11/11 instruction parity.
 */

#include "je_common.h"

void __cdecl operator delete(void* pBlock);

class CAuroraParticleEmitter {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraParticleEmitter::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
