// Function: je_render_005dccf0
// Address:  0x005dccf0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:57.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dccf0
/*
 * Notes:
 * Compiler-generated MSVC 7.1 scalar deleting destructor (`CAuroraRenderSurface::ScalarDeletingDestructor`, VA `0x005dccf0`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`, `[esp+0x4]` = `unsigned int nFlags`), cleaning up 4 bytes (`ret 0x4`) and returning `this` in `eax`.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the non-virtual destructor `CAuroraRenderSurface::Destroy` at `0x005dbed0` with `ecx = this` to tear down surface state and release owned D3D9 handles.
 * 3. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`); if set, pushes `esi` and calls global `operator delete` (`0x006b2306`), adjusting `esp` by 4.
 * 4. Returns `esi` in `eax`, restores `esi`, and exits.
 * 
 * Edge cases and codegen notes:
 * - Skips heap deallocation when `nFlags & 1 == 0` (embedded or stack-allocated instance path).
 * - Compiled cleanly with MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and exact 11/11 instruction parity.
 */

#include "je_common.h"

void __cdecl operator delete(void* pBlock);

class CAuroraRenderSurface {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraRenderSurface::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
