// Function: je_crt_004f7230
// Address:  0x004f7230 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:57:12.641Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f7230
/*
 * Notes:
 * CExoArchiveIndex::ScalarDeletingDestructor (VA 0x004f7230, 30 bytes) is an MSVC 7.1 compiler-synthesized scalar deleting destructor (`??_GCExoArchiveIndex@@UAEPAXI@Z`) in `Engine_Runtime_CRT.cpp` that invokes the class destructor (0x004f5500) and conditionally frees the instance memory via global `operator delete` (0x006b2306) when bit 0 of the deletion flags is set.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the `CExoArchiveIndex` instance being destroyed.
 * - `nFlags` (`[esp+0x4]`, `unsigned int`): MSVC deleting-destructor bitmask. Bit 0 (`0x1`) requests heap deallocation (`delete pObj`), whereas `0` performs in-place destruction only.
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi` and calls `CExoArchiveIndex::Destroy()` (0x004f5500).
 * 2. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`).
 * 3. If set, calls global `operator delete(this)` (0x006b2306) and cleans the 4-byte `__cdecl` argument (`add esp, 4`).
 * 4. Returns `this` in `eax`, restores `esi`, and exits via `ret 0x4`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, this compiles to the canonical 11-instruction 30-byte scalar deleting destructor stub.
 */

void __cdecl operator delete(void* pMem);

class CExoArchiveIndex {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CExoArchiveIndex::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
