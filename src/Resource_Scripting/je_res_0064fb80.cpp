// Function: je_res_0064fb80
// Address:  0x0064fb80 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:17:46.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fb80
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCResTXB@@UAEPAXI@Z`) occupying vtable slot 0 (`0x0070f658`) for the Jade Empire binary texture resource loader (`CResTXB` from `restxb.cpp`, which validates binary `.txb` payloads and logs `Bad binary texture format!`) in `Resource_Scripting.cpp`.
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CResTXB::~CResTXB()` (`0x0064f9c0`), releasing owned buffers and base resource/renderer state.
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or stack/embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CResTXB()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CResTXB {
public:
    ~CResTXB();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CResTXB::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CResTXB();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
