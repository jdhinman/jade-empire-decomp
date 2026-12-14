// Function: je_crt_005807a0
// Address:  0x005807a0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:44.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005807a0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CPanelRewards` (referenced in vtable slot 0 at VA 0x007001A0, driving the `rewards` GUI panel with controls such as `ListBoxText`, `ButtonDone`, `lHeader`, `LBRemoved`, `lRemoved`, and item fields `STRREF_NAME` / `ICON`). It belongs to the GUI panel subsystem and handles polymorphic teardown when deleting a `CPanelRewards` instance via a base panel pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CPanelRewards*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `CPanelRewards::~CPanelRewards()` (at VA 0x00580110) to release reward list boxes, removed-item lists, and base panel state.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), followed by `add esp, 0x4` for `__cdecl` cleanup.
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * When bit 0 is clear, heap deallocation is skipped while returning `this`, matching standard MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` holds `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests the low byte of the stack argument directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CPanelRewards {
public:
    ~CPanelRewards();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CPanelRewards::ScalarDeletingDestructor(unsigned int flags) {
    this->~CPanelRewards();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
