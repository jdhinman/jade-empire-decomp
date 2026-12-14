// Function: je_crt_006e07c0
// Address:  0x006e07c0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:33:15.565Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e07c0
/*
 * Notes:
 * Subsystem: Engine Script Static Registry / CRT Process Teardown (`DestroyStaticScriptNameList`).
 * 
 * Role:
 * Compiler-generated `atexit` dynamic destructor thunk registered during static initialization to release the heap-allocated backing buffer of `g_StaticScriptNameList` (global VA `0x79e184`) when the Jade Empire process exits.
 * 
 * Parameters & Key Offsets:
 * - Takes no arguments (`__cdecl void()`, plain `ret`).
 * - Reads the static pointer `g_StaticScriptNameList` at global data address `0x79e184` (offset `+0x00` of a static `CExoArrayList` / `CExoString` / raw heap buffer descriptor).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the pointer stored at `0x79e184` into `EAX` (`mov eax, ds:0x79e184`).
 * 2. Tests `EAX` for null (`test eax, eax; je ret`).
 * 3. If non-null, pushes `EAX` and invokes C++ `operator delete[]` (`0x6b2306`), cleans the single argument from the stack with `pop ecx`, and returns.
 * 4. Does not zero the global pointer after deallocation because the thunk runs exclusively during process teardown.
 * 
 * Edge Cases & Codegen:
 * - Safely no-ops if `g_StaticScriptNameList` was never allocated or already cleared prior to shutdown.
 * - MSVC 7.1 `/O2` emits a compact 17-byte sequence using `pop ecx` (1 byte) instead of `add esp, 4` (3 bytes) for single-argument `__cdecl` cleanup immediately before `ret`.
 */

struct CStaticArrayBuffer {
    void* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

extern CStaticArrayBuffer g_StaticScriptNameList;

void __cdecl DestroyStaticScriptNameList() {
    if (g_StaticScriptNameList.m_pElements != 0) {
        delete[] g_StaticScriptNameList.m_pElements;
    }
}
