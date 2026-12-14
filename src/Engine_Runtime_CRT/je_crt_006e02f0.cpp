// Function: je_crt_006e02f0
// Address:  0x006e02f0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:16.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e02f0
/*
 * Notes:
 * Static/global `atexit` teardown thunk in `Engine_Runtime_CRT.cpp` (`DestroyTrackedSingletonRef`) that unregisters a global smart/tracked pointer slot (`g_pTrackedSingleton`) from its target object's observer list at offset +0x4 during process shutdown.
 * 
 * Calling convention and parameters:
 * - Uses x86 `__cdecl` with zero parameters and `void` return (`ret`), matching CRT `atexit` callback signature `void (__cdecl *)(void)`.
 * 
 * Algorithm and side effects:
 * 1. Reserves a 4-byte stack slot (`push ecx`) for the temporary address-of-pointer reference argument.
 * 2. Loads `g_pTrackedSingleton` into EAX and tests it against null (`test eax, eax; je done`).
 * 3. When non-null, takes the address of the 4-byte temporary slot (`lea ecx, [esp]`), pushes it as the `void* const&` argument, computes `&g_pTrackedSingleton->m_aObservers` (`lea ecx, [eax+0x4]`), stores the address of the global pointer slot (`&g_pTrackedSingleton`) into `[esp+0x4]`, and invokes `CExoObserverList::Remove` (`__thiscall`, cleaning the 4-byte argument).
 * 4. Releases the 4-byte stack slot (`pop ecx`) and returns.
 * 
 * Edge cases and codegen notes:
 * - Passing the rvalue `&g_pTrackedSingleton` to a `void* const&` parameter causes MSVC 7.1 `/O2` to materialize `&g_pTrackedSingleton` in a 4-byte stack temporary and schedule the immediate store right before the call, producing an exact 32-byte, 11-instruction match (`stack_delta=0`).
 */

class CExoObserverList {
public:
    void Remove(void* const& rpSlot);
};

class CExoTrackedObject {
public:
    void* m_pVftable;
    CExoObserverList m_aObservers;
};

extern CExoTrackedObject* g_pTrackedSingleton;

void __cdecl DestroyTrackedSingletonRef() {
    if (g_pTrackedSingleton != 0) {
        g_pTrackedSingleton->m_aObservers.Remove(&g_pTrackedSingleton);
    }
}
