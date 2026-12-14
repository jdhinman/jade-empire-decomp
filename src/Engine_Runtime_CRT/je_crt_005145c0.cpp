// Function: je_crt_005145c0
// Address:  0x005145c0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:09.151Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005145c0
/*
 * Notes:
 * Subsystem & Role:
 * Array teardown method (`CAreaMap::FreeMapPoints`, from `careamap.cpp` in `Engine_Runtime_CRT.cpp`, adjacent to `mapselect` and `mappoint`) that destroys and deallocates a heap-allocated array of polymorphic `CAreaMapPoint` objects stored at offset `+0x08`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`):
 * - `this + 0x08` (`m_pMapPoints`): pointer to a `new[]`-allocated array of polymorphic `CAreaMapPoint` elements (preceded in memory by MSVC's 4-byte element-count cookie at `[ecx-0x4]`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pMapPoints` (`[ecx+0x8]`) into `ECX`. If `NULL`, returns immediately.
 * 2. Reads the 4-byte array element count cookie at `[ecx-0x4]` and computes the raw allocation base `eax = ecx - 4`.
 * 3. If the element count is non-zero, loads the vtable pointer from `[ecx]`, pushes `3` (vector deleting destructor flag: destroy array elements + free memory), and calls vtable slot 0 (`call DWORD PTR [eax]`).
 * 4. If the element count is zero, pushes the cookie-adjusted base pointer `eax` and frees it directly via global `::operator delete` (`0x006b2306`), cleaning the stack with `pop ecx`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, `delete[] m_pMapPoints;` on a class with a virtual destructor emits this exact 14-instruction, 31-byte sequence (including `pop ecx` for 4-byte `__cdecl` cleanup) with zero stack delta.
 */

class CAreaMapPoint {
public:
    virtual ~CAreaMapPoint();
};

class CAreaMap {
public:
    unsigned char m_pad00[0x8];
    CAreaMapPoint* m_pMapPoints;

    void FreeMapPoints();
};

void CAreaMap::FreeMapPoints() {
    delete[] m_pMapPoints;
}
