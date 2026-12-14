// Function: je_render_005f10f0
// Address:  0x005f10f0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:16:09.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f10f0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraWorldScene` (referenced in vtable slot 0 at VA 0x0070B510 in the Aurora D3D9 renderer subsystem, adjacent to ocean rendering textures `GG_OceanTex`, `GG_OceanBump`, `GG_OceanEnv`, `.vis` visibility files, and `[adjacent]` room-visibility lists). It enables polymorphic destruction of the world scene through a base scene pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraWorldScene*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `CAuroraWorldScene::~CAuroraWorldScene()` (at VA 0x005EF710) to release ocean/water textures, visibility adjacency lists, and base scene resources.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * If bit 0 of `flags` is clear, heap deallocation is skipped while returning `this`, matching MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests bit 0 directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraWorldScene {
public:
    ~CAuroraWorldScene();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraWorldScene::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraWorldScene();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
