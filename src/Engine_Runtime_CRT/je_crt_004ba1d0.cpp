// Function: je_crt_004ba1d0
// Address:  0x004ba1d0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:02:13.026Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ba1d0
/*
 * Notes:
 * DispatchContextCallback (VA 0x004BA1D0, 57 bytes, Engine_Runtime_CRT.cpp) is a `__cdecl` callback wrapper that safely executes an object's event/update handler while holding a guarded context/lock slot on the global client application's embedded audio/event context manager at offset `+0x468`.
 * 
 * Parameters & Globals:
 * - `nUnused1` (`uint32_t`, `[esp+4]`): First callback argument (ignored).
 * - `nUnused2` (`uint32_t`, `[esp+8]`): Second callback argument (ignored).
 * - `pObject` (`CGameContextObject*`, `[esp+0xC]`): Target object whose `ProcessEvent()` method (VA 0x004B84A0) is invoked when context acquisition succeeds.
 * - `g_pClientExoApp` (VA 0x0076C92C): Global pointer to the client application singleton containing the embedded `CContextStack` subobject at `+0x468`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `g_pClientExoApp->m_ContextStack.AcquireContext(1, pObject)` (VA 0x00677B10) to validate/enter slot 1 for `pObject`.
 * 2. If `AcquireContext` returns zero, exits immediately without calling `pObject->ProcessEvent()` or releasing the slot.
 * 3. If non-zero, calls `pObject->ProcessEvent()` (VA 0x004B84A0) and then releases slot 1 via `g_pClientExoApp->m_ContextStack.ReleaseContext(1)` (VA 0x00677AE0).
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` reloads `g_pClientExoApp` (`ds:<addr>`) after `ProcessEvent()` rather than spilling it, adds `0x468` directly to `ecx` for both member calls, and keeps `pObject` live in `esi` across `AcquireContext`.
 */

#include "je_common.h"

class CGameContextObject {
public:
    void ProcessEvent();
};

class CContextStack {
public:
    int32_t AcquireContext(int32_t nSlot, CGameContextObject* pObject);
    void ReleaseContext(int32_t nSlot);
};

struct CClientExoApp {
    uint8_t m_pad000[0x468];
    CContextStack m_ContextStack;
};

extern CClientExoApp* g_pClientExoApp;

void DispatchContextCallback(uint32_t nUnused1, uint32_t nUnused2, CGameContextObject* pObject) {
    if (g_pClientExoApp->m_ContextStack.AcquireContext(1, pObject)) {
        pObject->ProcessEvent();
        g_pClientExoApp->m_ContextStack.ReleaseContext(1);
    }
}
