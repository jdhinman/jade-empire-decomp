// Function: je_render_005ebe10
// Address:  0x005ebe10 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:16:05.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebe10
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraSceneNode` (referenced in vtable slot 0 at VA 0x0070B320 in the Aurora D3D9 renderer subsystem, immediately following `CAuroraScene` at vtable 0x0070B2E4). It enables polymorphic destruction of an Aurora scene node through a base scene-graph pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraSceneNode*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Invokes the destructor body `CAuroraSceneNode::~CAuroraSceneNode()` (at VA 0x005EBE30) to tear down scene-node state and restore base vtable pointers.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * When bit 0 of `flags` is clear (stack or placement teardown), heap deallocation is skipped while still returning `this`, matching MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` holds `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests bit 0 directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraSceneNode {
public:
    ~CAuroraSceneNode();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraSceneNode::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraSceneNode();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
