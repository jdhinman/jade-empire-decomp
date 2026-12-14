// Function: je_crt_004fa590
// Address:  0x004fa590 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:58:54.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa590
/*
 * Notes:
 * CExoPackArchive::ScalarDeletingDestructor (VA 0x004fa590, 30 bytes) is an MSVC 7.1 compiler-synthesized scalar deleting destructor (`??_GCExoPackArchive@@UAEPAXI@Z`) in `Engine_Runtime_CRT.cpp` that invokes the class destructor (0x004f9fa0) and conditionally frees the instance memory via global `operator delete` (0x006b2306) when bit 0 of the deletion flags is set.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the `CExoPackArchive` instance being destroyed.
 * - `nFlags` (`[esp+0x4]`, `unsigned int`): MSVC deleting-destructor bitmask. Bit 0 (`0x1`) indicates heap deallocation (`delete pObj`), while `0` performs in-place destruction only.
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi` and calls `CExoPackArchive::Destroy()` (0x004f9fa0).
 * 2. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`).
 * 3. If set, calls global `operator delete(this)` (0x006b2306) and cleans the 4-byte `__cdecl` argument (`add esp, 4`).
 * 4. Returns `this` in `eax`, restores `esi`, and exits via `ret 0x4`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, this compiles to the canonical 11-instruction 30-byte scalar deleting destructor stub.
 */

void __cdecl operator delete(void* pMem);

class CExoPackArchive {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CExoPackArchive::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
