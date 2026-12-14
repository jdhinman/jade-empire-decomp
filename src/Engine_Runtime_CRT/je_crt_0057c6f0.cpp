// Function: je_crt_0057c6f0
// Address:  0x0057c6f0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:10:49.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057c6f0
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CPanelPcStyles` (referenced in vtable slot 0 at VA 0x006FFB70, associated with `CPanelPcStyles.cpp` and style-point UI elements such as `ui_spoints_`). It lives in the GUI panel subsystem and handles polymorphic teardown when deleting a `CPanelPcStyles` instance through a base panel pointer (`CGuiPanel` / `CExoGuiPanel`).
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CPanelPcStyles*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask argument on the stack (`[esp+0x8]` after saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Invokes the non-virtual destructor body `CPanelPcStyles::~CPanelPcStyles()` (at VA 0x0057B810) to release owned GUI widgets, style lists, and base panel state.
 * 3. Tests bit 0 (`flags & 1`) of the deletion flags. When set (indicating a heap `delete` rather than an in-place or stack destruction), pushes `this` and calls global `operator delete` (at VA 0x006B2306), then adjusts `esp` by 4 bytes (`__cdecl` cleanup).
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * Bit 0 being clear skips deallocation while still returning the object pointer, matching standard MSVC virtual destructor ABI semantics. Under MSVC 7.1 `/O2 /Oy`, `esi` holds `this` across both calls and `test BYTE PTR [esp+0x8], 0x1` tests the low byte of the stack argument directly.
 */

#include <stddef.h>

void operator delete(void* ptr);

class CPanelPcStyles {
public:
    ~CPanelPcStyles();
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CPanelPcStyles::ScalarDeletingDestructor(unsigned int flags) {
    this->~CPanelPcStyles();
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
