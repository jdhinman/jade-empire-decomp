// Function: je_crt_0057f790
// Address:  0x0057f790 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:37.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057f790
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CPanelPlayerStatus` (referenced in vtable slot 0 at VA 0x006FFFF8, driving the `playerstatus` GUI panel with notification icons such as `ui_i_journal`, `ui_i_cutscene`, `ui_i_levelup`, `ui_i_money`, `ui_i_good`, `ui_i_evil`, and currency labels `lMoneyText` / `lMoneyTextB`). It belongs to the GUI panel subsystem and handles polymorphic teardown when deleting a `CPanelPlayerStatus` instance via a base panel pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CPanelPlayerStatus*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and moves `this` (`ecx`) into `esi`.
 * 2. Invokes `CPanelPlayerStatus::~CPanelPlayerStatus()` (at VA 0x0057EFA0) to release status icon controls, currency labels, and base panel resources.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), then cleans up 4 bytes of stack (`add esp, 0x4`).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * If bit 0 is clear, deallocation is bypassed while returning `this`, matching MSVC virtual destructor semantics for placement or stack objects. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` inspects the flag bit directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CPanelPlayerStatus {
public:
    ~CPanelPlayerStatus();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CPanelPlayerStatus::ScalarDeletingDestructor(unsigned int flags) {
    this->~CPanelPlayerStatus();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
