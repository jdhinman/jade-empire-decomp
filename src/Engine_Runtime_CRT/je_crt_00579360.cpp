// Function: je_crt_00579360
// Address:  0x00579360 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:04.069Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579360
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCGuiOptionsGamepadActionPanel@@UAEPAXI@Z`) occupying vtable slot 0 (`0x006ff7a8`) for the Jade Empire gamepad action-mapping options GUI panel (`CGuiOptionsGamepadActionPanel`, associated with controls `LabelTrigText`, `ActionButton%d`, and `ButtonImage%d`).
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CGuiOptionsGamepadActionPanel::~CGuiOptionsGamepadActionPanel()` (`0x00579380`), which restores the panel's vtable (`0x006ff7a8`), invokes a virtual cleanup call on the sub-object pointer at offset `+0x4f94` (vtable slot `+0x44`), and tears down SEH-guarded member controls.
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CGuiOptionsGamepadActionPanel()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CGuiOptionsGamepadActionPanel {
public:
    ~CGuiOptionsGamepadActionPanel();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CGuiOptionsGamepadActionPanel::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CGuiOptionsGamepadActionPanel();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
