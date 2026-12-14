// Function: je_render_005b6310
// Address:  0x005b6310 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:21.247Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6310
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CAuroraMeshPart` (referenced in vtable slot 0 at VA 0x0070704C in the Aurora D3D9 renderer subsystem, adjacent to model/material serialization routines handling `RenderPathID`, `Opacity1`, `BumpMapIsSpecular`, and `Texture0`). It enables polymorphic destruction of an Aurora renderer mesh part through a base part/node pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CAuroraMeshPart*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the destructor body `CAuroraMeshPart::~CAuroraMeshPart()` (at VA 0x005B4E30) to release owned mesh geometry buffers, material state, and base part resources.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * If bit 0 of `flags` is clear (placement or stack teardown), heap deallocation is skipped while still returning `this`. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests the low flag byte directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CAuroraMeshPart {
public:
    ~CAuroraMeshPart();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CAuroraMeshPart::ScalarDeletingDestructor(unsigned int flags) {
    this->~CAuroraMeshPart();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
