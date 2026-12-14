// Function: je_render_005defe0
// Address:  0x005defe0 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:13:26.445Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005defe0
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCLtiDx9StateObject@@UAEPAXI@Z`) occupying vtable slot 0 across the Direct3D 9 LTI render-state object hierarchy (`0x0070a5ac`, `0x0070a5d0`, `0x0070a5f4`, associated with `..\commoninclude\Lti\Dx9_State.h`) in the Aurora D3D9 renderer.
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CLtiDx9StateObject::~CLtiDx9StateObject()` (`0x005df000`), releasing owned D3D9 render-state tracking resources.
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or stack/embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CLtiDx9StateObject()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CLtiDx9StateObject {
public:
    ~CLtiDx9StateObject();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CLtiDx9StateObject::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CLtiDx9StateObject();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
