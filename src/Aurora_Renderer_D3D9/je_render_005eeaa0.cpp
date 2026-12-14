// Function: je_render_005eeaa0
// Address:  0x005eeaa0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:16:07.862Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eeaa0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraPostProcessScene` (referenced in vtable slot 0 at VA 0x0070B368 in the Aurora D3D9 renderer subsystem, adjacent to post-processing and focus-effect resources including `c_FocusGob`, `GG_RimLightMap`, `GG_FilmNoiseTex`, `GG_DistortionTex`, `GG_AccumMask`, and `EnableEmitters`). It enables polymorphic teardown of the post-process scene object through a base scene pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraPostProcessScene*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `CAuroraPostProcessScene::~CAuroraPostProcessScene()` (at VA 0x005EEA90) to tear down post-process targets, focus-effect state, and base scene resources.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * When bit 0 of `flags` is clear (placement or stack destruction), heap deallocation is skipped while returning `this`. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests bit 0 directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraPostProcessScene {
public:
    ~CAuroraPostProcessScene();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraPostProcessScene::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraPostProcessScene();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
