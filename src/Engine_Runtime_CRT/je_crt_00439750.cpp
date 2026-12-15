// Function: je_crt_00439750
// Address:  0x00439750 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:55:52.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439750
/*
 * Notes:
 * CCreatureController::Update (VA 0x00439750, 65 bytes) is a __thiscall per-tick creature controller update method in Engine_Runtime_CRT.cpp that conditionally runs action updates before tail-calling the controller's posture/state update. It is invoked by creature/game loop callers at 0x00451AF0, 0x004B8030, 0x004B80A0, and 0x004CCB70.
 * 
 * Struct layout (this in ECX): +0x04 `CGameCreature* m_pCreature`. On `CGameCreature`, +0x668 is an `int m_bDisabled` flag, and `HasCondition(int)` is at 0x004B81F0.
 * 
 * Algorithm and side effects: Immediately returns if `m_pCreature->m_bDisabled` is non-zero. Otherwise caches `m_pCreature` in `pCreature`; if `pCreature` is non-null and neither condition 9 nor condition 8 is active (`!pCreature->HasCondition(9) && !pCreature->HasCondition(8)`), invokes `this->UpdateAction()` (0x00437D00). Finally tail-calls `this->UpdatePosture()` (0x00439670).
 * 
 * Edge cases and compiler codegen: Checking `m_pCreature->m_bDisabled` directly before binding `CGameCreature* pCreature = m_pCreature;` causes MSVC .NET 2003 (/O2 /Oy) to CSE the load into `esi` (`edi = this`) while preserving the subsequent `test esi, esi; je` null check and emitting `UpdatePosture()` as a sibling `jmp`, matching all 27 instructions with zero stack delta.
 */

#include "je_common.h"

class CGameCreature {
public:
    unsigned char m_pad00[0x668];
    int m_bDisabled;

    int HasCondition(int nConditionId);
};

class CCreatureController {
public:
    void* m_pVtable;
    CGameCreature* m_pCreature;

    void UpdateAction();
    void UpdatePosture();
    void Update();
};

void CCreatureController::Update()
{
    if (m_pCreature->m_bDisabled) {
        return;
    }
    CGameCreature* pCreature = m_pCreature;
    if (pCreature && !pCreature->HasCondition(9) && !pCreature->HasCondition(8)) {
        UpdateAction();
    }
    UpdatePosture();
}
