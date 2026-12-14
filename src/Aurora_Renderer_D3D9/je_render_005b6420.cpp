// Function: je_render_005b6420
// Address:  0x005b6420 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:29.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6420
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraSkinPart` (referenced in vtable slot 0 at VA 0x00707078 in the Aurora D3D9 renderer subsystem, sibling to `CAuroraMeshPart` at vtable 0x0070704C and adjacent to model/material serialization routines). It enables polymorphic teardown of a skinned mesh part instance through a base Aurora part/node pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraSkinPart*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the destructor body `CAuroraSkinPart::~CAuroraSkinPart()` (at VA 0x005B5840) to release skinning weight tables, bone-mapping arrays, and base part resources.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), followed by `add esp, 0x4` for `__cdecl` stack cleanup.
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * When bit 0 of `flags` is clear, heap deallocation is skipped while still returning `this`, matching MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` inspects the low flag byte directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraSkinPart {
public:
    ~CAuroraSkinPart();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraSkinPart::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraSkinPart();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
