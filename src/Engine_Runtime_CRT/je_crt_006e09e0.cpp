// Function: je_crt_006e09e0
// Address:  0x006e09e0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:34:50.066Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e09e0
/*
 * Notes:
 * Subsystem: Engine VFX Static Registry / CRT Process Teardown (`DestroyStaticDecalPoolList`).
 * 
 * Role:
 * Compiler-generated `atexit` dynamic destructor thunk registered during static initialization to release the heap-allocated backing array of `g_StaticDecalPoolList` (global VA `0x7ed7c0`) when the Jade Empire process terminates.
 * 
 * Parameters & Key Offsets:
 * - Takes no arguments (`__cdecl void()`, plain `ret`).
 * - Reads `m_pElements` at offset `+0x00` of `g_StaticDecalPoolList` (global data address `0x7ed7c0`, layout matching `CExoArrayList` / `CExoString` buffer descriptor).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the pointer stored at `0x7ed7c0` into `EAX` (`mov eax, ds:0x7ed7c0`).
 * 2. Tests `EAX` for null (`test eax, eax; je ret`).
 * 3. If non-null, pushes `EAX`, calls C++ `operator delete[]` (`0x6b2306`), cleans the 4-byte argument via `pop ecx`, and returns.
 * 4. Leaves `g_StaticDecalPoolList` unzeroed because the thunk runs only during final process shutdown.
 * 
 * Edge Cases & Codegen:
 * - Safely no-ops if `g_StaticDecalPoolList` was never allocated or already freed before exit.
 * - MSVC 7.1 `/O2` emits a compact 17-byte thunk using `pop ecx` (1 byte) instead of `add esp, 4` (3 bytes) for single-argument `__cdecl` cleanup immediately before `ret`.
 */

struct CStaticArrayBuffer {
    void* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

extern CStaticArrayBuffer g_StaticDecalPoolList;

void __cdecl DestroyStaticDecalPoolList() {
    if (g_StaticDecalPoolList.m_pElements != 0) {
        delete[] g_StaticDecalPoolList.m_pElements;
    }
}
