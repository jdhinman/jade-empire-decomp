// Function: je_crt_0057b160
// Address:  0x0057b160 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:11:05.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b160
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCGuiStyleMappingPanel@@UAEPAXI@Z`) occupying vtable slot 0 (`0x006ffa18`) for the Jade Empire martial-arts style quick-slot mapping GUI panel (`CGuiStyleMappingPanel`, associated with layout `lti_stylemap2` and controls `ListStyleIcons`, `ListStyleNames`, `ListQuickMaps`, `ListQuickIcons`, `ListQuickNames`, and `ButtonDone`).
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CGuiStyleMappingPanel::~CGuiStyleMappingPanel()` (`0x0057b180`), which frees an allocated buffer at offset `+0x23f8` if non-null and tears down SEH-guarded member containers starting at offset `+0x2124`.
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CGuiStyleMappingPanel()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CGuiStyleMappingPanel {
public:
    ~CGuiStyleMappingPanel();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CGuiStyleMappingPanel::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CGuiStyleMappingPanel();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
