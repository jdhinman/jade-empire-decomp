// Function: je_render_005ebfa0
// Address:  0x005ebfa0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:16:06.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebfa0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraRenderStateNode` (referenced in vtable slot 0 at VA 0x0070B33C in the Aurora D3D9 renderer subsystem, adjacent to D3D9 state management code referencing `Dx9_State.h`). It enables polymorphic destruction of a D3D9 render-state node through a base scene/renderer pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraRenderStateNode*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the destructor body `CAuroraRenderStateNode::~CAuroraRenderStateNode()` (at VA 0x005EBFC0) to release owned D3D9 state tracking resources and base node state.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), followed by `add esp, 0x4` for `__cdecl` cleanup.
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * If bit 0 of `flags` is clear, heap deallocation is skipped while still returning `this`, matching standard MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` checks bit 0 directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraRenderStateNode {
public:
    ~CAuroraRenderStateNode();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraRenderStateNode::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraRenderStateNode();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
