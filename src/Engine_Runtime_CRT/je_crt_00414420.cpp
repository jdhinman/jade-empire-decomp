// Function: je_crt_00414420
// Address:  0x00414420 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:42.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00414420
/*
 * Notes:
 * Function role and subsystem:
 * Compiler-generated MSVC 7.1 scalar deleting destructor thunk for `CExoBaseObject` in the engine runtime subsystem (adjacent to `../commoninclude\exobase.h` references), with an inlined empty virtual destructor body (`~CExoBaseObject() {}`). It handles polymorphic destruction when deleting a `CExoBaseObject` instance through a base pointer.
 * 
 * Parameters and calling convention:
 * Uses `__thiscall` with `this` (`CExoBaseObject*`) passed in `ecx` and a single 32-bit `unsigned int flags` bitmask parameter on the stack (`[esp+0x4]` before saving `esi`), cleaned up by the callee (`ret 0x4`).
 * 
 * Algorithm and side effects:
 * 1. Tests bit 0 (`flags & 1`) of the deletion flags before preserving `esi` (`test BYTE PTR [esp+0x4], 0x1`), then pushes `esi` and copies `this` (`ecx`) into `esi`.
 * 2. Resets the object's vtable pointer `[esi]` to `CExoBaseObject`'s vtable (at VA 0x006E3258), representing the inlined trivial destructor.
 * 3. Branches on the previously computed zero flag (`je`): if bit 0 was set, pushes `this` and calls global `operator delete` (at VA 0x006B2306), followed by `add esp, 0x4`.
 * 4. Returns `this` in `eax` and restores `esi`.
 * 
 * Edge cases and compiler codegen:
 * Under MSVC 7.1 `/O2 /Oy`, scheduling `test BYTE PTR [esp+0x4], 0x1` ahead of `push esi; mov esi, ecx; mov [esi], vtable` preserves the ZF flag across the non-flag-modifying `push`/`mov` instructions, saving a byte on the stack-offset encoding.
 */

#include <stddef.h>

void operator delete(void* ptr);

extern void* g_ExoBaseObjectVtable[];

class CExoBaseObject {
public:
    void** m_pVtable;
    void* ScalarDeletingDestructor(unsigned int flags);
};

void* CExoBaseObject::ScalarDeletingDestructor(unsigned int flags) {
    m_pVtable = g_ExoBaseObjectVtable;
    if (flags & 1) {
        ::operator delete(this);
    }
    return this;
}
