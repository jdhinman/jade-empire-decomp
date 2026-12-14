// Function: je_crt_006df8b0
// Address:  0x006df8b0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:54:52.873Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df8b0
/*
 * Notes:
 * Role & Subsystem:
 * CRT static dynamic initializer (`InitEngineStaticSlots`, originally compiler-generated in the `.CRT$XCU` startup table at `0x006DF8B0`) in `Engine_Runtime_CRT.cpp`. Runs during process startup prior to `WinMain` to construct a global fixed-size array of 8 12-byte objects at `0x0076CB78` and register its corresponding teardown thunk with `atexit`.
 * 
 * Parameters & Layout:
 * - Parameters: none (`void __cdecl`, no stack arguments).
 * - `g_aEngineStaticSlots` (`0x0076CB78`): global array of `8` elements, each `0x0C` (12) bytes (`96` bytes total, `0x0076CB78..0x0076CBD7`).
 * - Element constructor (`0x00653480`) and destructor (`0x005A1A50`): passed as function pointers to `__ehvec_ctor` (`0x006B2876`).
 * - Teardown thunk (`0x006E0410`): registered with CRT `atexit` (`0x006B2D68`) to invoke `__ehvec_dtor` on process exit.
 * 
 * Algorithm & Side Effects:
 * Calls `__ehvec_ctor(0x0076CB78, 0xC, 8, 0x00653480, 0x005A1A50)` (`0x006B2876`, `__stdcall`) to default-construct each of the 8 12-byte elements in order (with exception-safe partial unwind via the destructor pointer if any element constructor throws). Then calls CRT `atexit(0x006E0410)` (`0x006B2D68`, `__cdecl`) to schedule array destruction at program termination.
 * 
 * Edge Cases & Invariants:
 * Executed exactly once during C++ static initialization before engine subsystems start. If `atexit` registration fails (out of atexit table memory), the return value is ignored per standard MSVC startup codegen.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), the 5 arguments to `__stdcall __ehvec_ctor` are pushed right-to-left (`dtor`, `ctor`, `8`, `0xC`, `array`) and callee-cleaned, followed by `push <atexit_fn>; call atexit; pop ecx; ret` where `pop ecx` cleans the single `__cdecl` argument in 1 byte instead of `add esp, 4`.
 */

#include "je_common.h"
#include <stdlib.h>

struct CEngineStaticSlot {
    uint32_t m_nField0;
    uint32_t m_nField1;
    uint32_t m_nField2;
};

extern CEngineStaticSlot g_aEngineStaticSlots[8];
extern void ConstructStaticSlot();
extern void DestroyStaticSlot();
extern void DestroyEngineStaticSlots();
extern void __stdcall ConstructObjectArray(void* pArray, size_t nElemSize, int nCount, void (*pCtor)(), void (*pDtor)());

void InitEngineStaticSlots() {
    ConstructObjectArray(g_aEngineStaticSlots, sizeof(CEngineStaticSlot), 8, ConstructStaticSlot, DestroyStaticSlot);
    atexit(DestroyEngineStaticSlots);
}
