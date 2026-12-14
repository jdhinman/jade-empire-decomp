// Function: je_crt_006e08d0
// Address:  0x006e08d0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:34:42.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e08d0
/*
 * Notes:
 * Subsystem: Engine Combat Static Registry / CRT Process Teardown (`DestroyStaticSupportStyleList`).
 * 
 * Role:
 * Compiler-generated `atexit` dynamic destructor thunk registered during static initialization to release the heap-allocated backing array of `g_StaticSupportStyleList` (global VA `0x79e8a0`) when the Jade Empire process terminates.
 * 
 * Parameters & Key Offsets:
 * - Takes no arguments (`__cdecl void()`, plain `ret`).
 * - Reads `m_pElements` at offset `+0x00` of `g_StaticSupportStyleList` (global data address `0x79e8a0`, layout matching `CExoArrayList` / `CExoString` buffer descriptor).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the pointer stored at `0x79e8a0` into `EAX` (`mov eax, ds:0x79e8a0`).
 * 2. Tests `EAX` for null (`test eax, eax; je ret`).
 * 3. If non-null, pushes `EAX`, calls C++ `operator delete[]` (`0x6b2306`), cleans the 4-byte argument via `pop ecx`, and returns.
 * 4. Leaves `g_StaticSupportStyleList` unzeroed because the thunk runs only during final process shutdown.
 * 
 * Edge Cases & Codegen:
 * - Safely no-ops if `g_StaticSupportStyleList` was never allocated or already freed before exit.
 * - MSVC 7.1 `/O2` emits a compact 17-byte thunk using `pop ecx` (1 byte) instead of `add esp, 4` (3 bytes) for single-argument `__cdecl` cleanup immediately before `ret`.
 */

struct CStaticArrayBuffer {
    void* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

extern CStaticArrayBuffer g_StaticSupportStyleList;

void __cdecl DestroyStaticSupportStyleList() {
    if (g_StaticSupportStyleList.m_pElements != 0) {
        delete[] g_StaticSupportStyleList.m_pElements;
    }
}
