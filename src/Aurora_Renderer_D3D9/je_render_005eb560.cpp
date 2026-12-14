// Function: je_render_005eb560
// Address:  0x005eb560 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:14:30.585Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb560
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraScene` (referenced in vtable slot 0 at VA 0x0070B2E4 in the Aurora D3D9 renderer subsystem, adjacent to scene visibility-graph loading for `%s/%s.VIS` and `mainscene` setup). It enables polymorphic destruction of an Aurora scene instance through a base scene/renderer pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraScene*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the destructor body `CAuroraScene::~CAuroraScene()` (at VA 0x005E7FA0) to release scene nodes, visibility lists, lighting/camera references, and base renderer state.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then cleans up 4 bytes of stack (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * When bit 0 of `flags` is clear (in-place or stack teardown), heap deallocation is skipped while still returning `this`, matching standard MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests bit 0 of the stack flag directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraScene {
public:
    ~CAuroraScene();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraScene::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraScene();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
