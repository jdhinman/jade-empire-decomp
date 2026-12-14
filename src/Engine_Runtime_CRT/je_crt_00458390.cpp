// Function: je_crt_00458390
// Address:  0x00458390 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:59:49.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458390
/*
 * Notes:
 * CCreatureStateController::ActivateWithTargetStats (Engine_Runtime_CRT.cpp, 0x00458390, 43B) marks the controller active, queries the active target creature from the global app manager's object array, and dispatches a virtual callback with that creature's stats pointer.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CCreatureStateController` instance (`__thiscall`, 0 stack arguments).
 *   - `+0x48`: `ICreatureEventHandler* m_pEventHandler` — listener interface whose vtable slot `+0x08` (`OnCreatureActivated(void*)`) is invoked.
 *   - `+0x70`: `int32_t m_bIsActivated` — activation flag set to `1`.
 * - `g_pAppManager` (`0x0076C924`): global `CAppManager*`; `+0xA0` holds `CGameObjectArray* m_pObjectArray`.
 * - `CWSCreature`: returned by `GetActiveTargetCreature()` (0x004246D0); `+0x1C8` holds `void* m_pCreatureStats`.
 * 
 * Algorithm & Callers:
 * 1. Sets `m_bIsActivated = 1`.
 * 2. Caches `m_pEventHandler` in a local pointer (`esi`), freeing `this` (`ecx`).
 * 3. Calls `g_pAppManager->m_pObjectArray->GetActiveTargetCreature()` (0x004246D0).
 * 4. Invokes `pHandler->OnCreatureActivated(pCreature->m_pCreatureStats)` via `[vtable+0x08]`.
 * Called from 0x004AF980.
 * 
 * Edge Cases & Codegen:
 * Assumes `g_pAppManager`, `m_pObjectArray`, the returned creature, and `m_pEventHandler` are non-null. Caching `m_pEventHandler` in a local before the call avoids MSVC 7.1 `/O2` pre-loading the vtable into `edi` and saving `this`, using only `esi`.
 */

#include "je_common.h"

class CWSCreature {
public:
    uint8_t m_pad00[0x1C8];
    void* m_pCreatureStats;
};

class CGameObjectArray {
public:
    CWSCreature* GetActiveTargetCreature();
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class ICreatureEventHandler {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void OnCreatureActivated(void* pCreatureStats);
};

class CCreatureStateController {
public:
    uint8_t m_pad00[0x48];
    ICreatureEventHandler* m_pEventHandler;
    uint8_t m_pad4C[0x24];
    int32_t m_bIsActivated;

    void ActivateWithTargetStats();
};

void CCreatureStateController::ActivateWithTargetStats() {
    m_bIsActivated = 1;
    ICreatureEventHandler* pHandler = m_pEventHandler;
    CWSCreature* pCreature = g_pAppManager->m_pObjectArray->GetActiveTargetCreature();
    pHandler->OnCreatureActivated(pCreature->m_pCreatureStats);
}
