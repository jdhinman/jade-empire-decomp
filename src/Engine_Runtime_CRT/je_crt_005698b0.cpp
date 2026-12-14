// Function: je_crt_005698b0
// Address:  0x005698b0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:38:04.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005698b0
/*
 * Notes:
 * CRuntimeEventHandler::OnPositiveValue handles a two-argument callback by creating and dispatching a type-7 event on the global application's event manager whenever the second parameter is strictly positive.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`, callee-cleaned `ret 0x8`): `CRuntimeEventHandler*` instance (unused inside the method body).
 * - `nParam` (`[esp+0x4]`): unused first 32-bit callback parameter.
 * - `nValue` (`[esp+0x8]`): signed 32-bit threshold value; action triggers only when `nValue > 0`.
 * - `g_pEngineApp` (global at `0x0076C924`): `CEngineApplication*` storing `CRuntimeEventManager* m_pEventManager` at offset `0xB4`.
 * - `CRuntimeEventManager`: polymorphic manager exposing non-virtual `CreateEventByType(int32_t)` (`0x0055D9F0`) and virtual slot 1 (vtable offset `0x04`) `DispatchEvent(void*)`.
 * 
 * Algorithm & Side Effects:
 * - Tests `nValue > 0` (`cmp DWORD PTR [esp+0x8], 0; jle`).
 * - If `nValue <= 0`, performs no work and returns immediately.
 * - If `nValue > 0`, calls `g_pEngineApp->m_pEventManager->CreateEventByType(7)` and passes the returned pointer to `g_pEngineApp->m_pEventManager->DispatchEvent(pEvent)`.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` avoids spilling `m_pEventManager` to a callee-saved register by reloading `g_pEngineApp` and `[eax/ecx+0xB4]` across the `CreateEventByType(7)` call, keeping the function frameless with zero callee-saved pushes.
 */

#include "je_common.h"

class CRuntimeEventManager {
public:
    virtual void Slot0() = 0;
    virtual void DispatchEvent(void* pEvent) = 0;

    void* CreateEventByType(int32_t nEventType);
};

struct CEngineApplication {
    uint8_t m_pad00[0xB4];
    CRuntimeEventManager* m_pEventManager;
};

extern CEngineApplication* g_pEngineApp;

class CRuntimeEventHandler {
public:
    void OnPositiveValue(int32_t nParam, int32_t nValue);
};

void CRuntimeEventHandler::OnPositiveValue(int32_t nParam, int32_t nValue) {
    if (nValue > 0) {
        void* pEvent = g_pEngineApp->m_pEventManager->CreateEventByType(7);
        g_pEngineApp->m_pEventManager->DispatchEvent(pEvent);
    }
}
