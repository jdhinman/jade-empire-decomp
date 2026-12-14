// Function: je_crt_00577790
// Address:  0x00577790 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:10:58.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577790
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCGuiOptionsKeyBindPanel@@UAEPAXI@Z`) occupying vtable slot 0 (`0x006ff550`) for the Jade Empire options key/button rebinding prompt GUI panel (`CGuiOptionsKeyBindPanel`, associated with layout `newbutton` and control `LabelPress`).
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CGuiOptionsKeyBindPanel::~CGuiOptionsKeyBindPanel()` (`0x005777b0`), which tears down the panel's SEH-guarded sub-controls and member containers (including members at offsets `+0x2050` and `+0x1e60`).
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CGuiOptionsKeyBindPanel()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CGuiOptionsKeyBindPanel {
public:
    ~CGuiOptionsKeyBindPanel();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CGuiOptionsKeyBindPanel::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CGuiOptionsKeyBindPanel();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
