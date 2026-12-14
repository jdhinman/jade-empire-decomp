// Function: je_crt_004aa760
// Address:  0x004aa760 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:28:38.927Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004aa760
/*
 * Notes:
 * ShutdownEngineRuntime tears down the global engine runtime manager singleton and resets its companion state global during engine or subsystem shutdown.
 * 
 * Globals & Types:
 * - `g_pRuntimeManager` (at `0x0076C968`): `CEngineRuntimeManager*` pointing to the heap-allocated singleton instance whose class defines a non-virtual destructor (`0x00459970`).
 * - `g_nRuntimeState` (at `0x0076C964`): 32-bit companion state/flag or handle cleared alongside `g_pRuntimeManager`.
 * 
 * Algorithm & Side Effects:
 * - Loads `g_pRuntimeManager` into `ecx`/`esi` and tests it against zero (`edi = 0`).
 * - If non-null, invokes the non-virtual destructor `~CEngineRuntimeManager()` (`__thiscall` with `this` in `ecx`) followed by global `operator delete(void*)` (`0x006B2306`, `__cdecl`, caller-cleaned `add esp, 4`).
 * - Unconditionally zeroes both `g_pRuntimeManager` (`0x0076C968`) and `g_nRuntimeState` (`0x0076C964`), making repeated shutdown calls safe and idempotent.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` hoists the constant zero into callee-saved `edi` (`xor edi, edi`) because zero is reused three times (the null check before `delete` and the two global clears across the destructor/delete calls).
 * - Because `~CEngineRuntimeManager()` is non-virtual, `delete g_pRuntimeManager` expands directly into a null guard, direct destructor call, and `operator delete` call without generating a scalar deleting destructor thunk.
 */

#include "je_common.h"

class CEngineRuntimeManager {
public:
    ~CEngineRuntimeManager();
};

extern CEngineRuntimeManager* g_pRuntimeManager;
extern uint32_t g_nRuntimeState;

void ShutdownEngineRuntime() {
    delete g_pRuntimeManager;
    g_pRuntimeManager = 0;
    g_nRuntimeState = 0;
}
