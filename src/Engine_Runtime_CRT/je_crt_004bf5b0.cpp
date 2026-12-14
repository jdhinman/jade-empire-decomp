// Function: je_crt_004bf5b0
// Address:  0x004bf5b0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:42:35.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bf5b0
/*
 * Notes:
 * CExoArrayListInt::CExoArrayListInt (VA 0x004bf5b0, 29 bytes) is a `__thiscall` constructor in `Engine_Runtime_CRT.cpp` for a BioWare Aurora `CExoArrayList<T>` dynamic array that zero-initializes its three header fields and immediately pre-allocates storage for `nInitialCapacity` elements via `Allocate(int)` (0x0059a2d0).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the uninitialized `CExoArrayList` instance. Layout: `m_pElements` (+0x00, backing buffer pointer), `m_nNum` (+0x04, active element count), and `m_nArraySize` (+0x08, allocated capacity).
 * - `nInitialCapacity` (`[esp+0x4]`, `int`): Initial element capacity forwarded to `Allocate`.
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi` and zeroes `m_nNum` (+0x04), `m_nArraySize` (+0x08), and `m_pElements` (+0x00) using `xor eax, eax`.
 * 2. Calls `Allocate(nInitialCapacity)` (0x0059a2d0) to reserve the initial buffer.
 * 3. Returns `this` in `eax` as required by the MSVC C++ constructor ABI and cleans 4 bytes with `ret 0x4`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, the constructor compiles cleanly to 12 instructions with no stack frame beyond `push esi`.
 */

class CExoArrayListInt {
public:
    int* m_pElements;     // +0x00
    int m_nNum;           // +0x04
    int m_nArraySize;     // +0x08

    void Allocate(int nCapacity);
    CExoArrayListInt(int nInitialCapacity);
};

CExoArrayListInt::CExoArrayListInt(int nInitialCapacity) {
    m_nNum = 0;
    m_nArraySize = 0;
    m_pElements = 0;
    Allocate(nInitialCapacity);
}
