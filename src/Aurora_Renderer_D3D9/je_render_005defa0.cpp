// Function: je_render_005defa0
// Address:  0x005defa0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:14:19.133Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005defa0
/*
 * Notes:
 * Compiler-generated MSVC 7.1 scalar deleting destructor (`CAuroraGeometryBatch::ScalarDeletingDestructor`, VA `0x005defa0`, 30 bytes) in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`, `[esp+0x4]` = `unsigned int nFlags`), cleaning up 4 bytes (`ret 0x4`) and returning `this` in `eax`.
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Invokes the non-virtual destructor `CAuroraGeometryBatch::Destroy` at `0x005dea50` with `ecx = this` to free batch vertex/index state and restore vtables.
 * 3. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`); if set, pushes `esi` and calls global `operator delete` (`0x006b2306`), cleaning up 4 bytes.
 * 4. Returns `esi` in `eax`, restores `esi`, and exits.
 * 
 * Edge cases and codegen notes:
 * - When `nFlags == 0`, runs object teardown without releasing heap memory.
 * - Compiled cleanly with MSVC 7.1 `/O2 /Oy` with zero local stack frame (`stack_delta == 0`) and exact 11/11 instruction parity.
 */

#include "je_common.h"

void __cdecl operator delete(void* pBlock);

class CAuroraGeometryBatch {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CAuroraGeometryBatch::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
