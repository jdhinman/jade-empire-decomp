// Function: je_crt_00580f60
// Address:  0x00580f60 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:50.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580f60
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CPanelRingScrolling` (referenced in vtable slot 0 at VA 0x00700318, driving the `ringscrolling` minigame HUD panel with controls `LabelLeft`, `LabelRight`, `ScoreBoard`, and `Score`). It belongs to the GUI panel subsystem and handles polymorphic teardown when deleting a `CPanelRingScrolling` instance through a base panel pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CPanelRingScrolling*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `CPanelRingScrolling::~CPanelRingScrolling()` (at VA 0x00580F80) to release scoreboard widgets, directional labels, and base panel resources.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * If bit 0 is clear, heap deallocation is skipped while still returning `this`, matching MSVC virtual destructor ABI semantics for stack or placement destruction. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` checks the flag bit directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CPanelRingScrolling {
public:
    ~CPanelRingScrolling();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CPanelRingScrolling::ScalarDeletingDestructor(unsigned int flags) {
    this->~CPanelRingScrolling();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
