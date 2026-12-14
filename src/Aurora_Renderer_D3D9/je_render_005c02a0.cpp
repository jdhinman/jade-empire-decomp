// Function: je_render_005c02a0
// Address:  0x005c02a0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:34.869Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c02a0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraModelPart` (referenced in vtable slot 0 at VA 0x00708A44 in the Aurora D3D9 renderer subsystem, adjacent to model-parsing logic handling `weights`, `boneconstantindices`, `aabb`, `puddlefaces`, `windmultiplier`, and model-name validation). It enables polymorphic destruction of an Aurora model part through a base node/part pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraModelPart*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the destructor body `CAuroraModelPart::~CAuroraModelPart()` (at VA 0x005C0290) to tear down model part state and restore base vtable state.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * If bit 0 of `flags` is clear (stack or placement destruction), heap deallocation is bypassed while returning `this`. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests bit 0 of the stack flag directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraModelPart {
public:
    ~CAuroraModelPart();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraModelPart::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraModelPart();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
