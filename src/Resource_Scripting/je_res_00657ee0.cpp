// Function: je_res_00657ee0
// Address:  0x00657ee0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:18:14.973Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657ee0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CExoResMan` (referenced in vtable slot 0 at VA 0x0070FDA4, associated with `exoresman.cpp` in the BioWare Aurora resource manager subsystem). It enables polymorphic teardown of a `CExoResMan` instance when deleted through a base resource/manager pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CExoResMan*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls the destructor body `CExoResMan::~CExoResMan()` (at VA 0x00657E60) to release owned resource buffers, internal tables, and base class state.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and invokes global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * If bit 0 of `flags` is clear (stack or placement destruction), heap deallocation is skipped while still returning `this`, matching standard MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` checks bit 0 directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CExoResMan {
public:
    ~CExoResMan();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CExoResMan::ScalarDeletingDestructor(unsigned int flags) {
    this->~CExoResMan();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
