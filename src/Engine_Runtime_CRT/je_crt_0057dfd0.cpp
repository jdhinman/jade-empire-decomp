// Function: je_crt_0057dfd0
// Address:  0x0057dfd0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:30.930Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057dfd0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CPanelPlayerHud` (referenced in vtable slot 0 at VA 0x006FFE10, managing HUD elements such as `ProgBarPlayerHealth`, `ProgBarPlayerChi`, `ProgBarPlayerChiReserve`, `PBFocus`, `LabelLowHealth`, `LabelLowChi`, and floating combat widgets `lti_fltingcombat`). It lives in the GUI panel subsystem and enables polymorphic destruction of the player HUD panel through a base panel pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CPanelPlayerHud*`) in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Saves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Calls `CPanelPlayerHud::~CPanelPlayerHud()` (at VA 0x0057DFF0) to tear down HUD progress bars, flash labels, and base panel resources.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. If set, pushes `this` and invokes global `operator delete` (at VA 0x006B2306), followed by `add esp, 0x4` for `__cdecl` stack cleanup.
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * When bit 0 of `flags` is clear (stack or placement destruction), heap deallocation is skipped while still returning `this`. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` checks the flag byte directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CPanelPlayerHud {
public:
    ~CPanelPlayerHud();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CPanelPlayerHud::ScalarDeletingDestructor(unsigned int flags) {
    this->~CPanelPlayerHud();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
