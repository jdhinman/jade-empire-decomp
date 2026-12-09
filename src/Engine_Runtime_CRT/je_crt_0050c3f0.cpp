// Function: je_crt_0050c3f0
// Address:  0x0050c3f0 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:18:37.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050c3f0
/*
 * Notes:
 * CCombatReactionHandler::ExecuteReaction applies status effect 0x3D to a valid creature object, clears creature flag 0x8E if currently set, and dispatches combat reaction event 0xAE.
 * 
 * Parameters and Structure Layout:
 * - `pObj` (`[esp+0x4]`, 3 stack args `ret 0xC`): `CGameObject*` exposing virtual `AsCreature()` at slot 6 (`+0x18`) and `CObjectID m_id` at `+0x8`.
 * - `nCondition` (`[esp+0x8]`): non-zero condition guard required to execute the reaction; `nUnused` (`[esp+0xC]`) is ignored.
 * - `CObjectID`: 4-byte handle with a self-assignment-checked copy constructor (`if (this != &rhs) m_id = rhs.m_id;`), passed by value to `__cdecl` helpers.
 * - `g_nActionFailed` (`0x6f4e74`, value 1) and `g_nActionSuccess` (`0x6f4e70`, value 0): external status code globals.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nResult = g_nActionFailed`.
 * 2. Checks `pObj && pObj->AsCreature() && nCondition`. If satisfied:
 *    - Calls `pObj->AsCreature()->ApplyStatusEffect(0x3D, 1, -1, 2.0f)` (`0x4be030`, where `0x40000000` is IEEE 754 `2.0f`).
 *    - Queries `HasCreatureFlag(pObj->m_id, 0x8E, 1)` (`0x502e30`); if non-zero, calls `SetCreatureFlag(pObj->m_id, 0x8E, 0)` (`0x5039c0`).
 *    - Dispatches `TriggerCreatureEvent(0xAE, pObj->m_id, 0, -2, 1, 0, 1)` (`0x504c20`) and sets `nResult = g_nActionSuccess`.
 * 3. Returns `nResult`.
 * 
 * Edge Cases and Compiler Details:
 * - Initializing `nResult = g_nActionFailed` at entry causes MSVC 7.1 to load `g_nActionFailed` into callee-saved `edi` before the guard checks, advance `esi` by `+0x8` once for `&pObj->m_id`, and emit the inline `cmp eax, esi; je` self-check before each by-value `CObjectID` argument copy.
 */

struct CObjectID {
    unsigned int m_id;
    CObjectID() {}
    CObjectID(const CObjectID& rhs) {
        if (this != &rhs) {
            m_id = rhs.m_id;
        }
    }
};

struct CGameCreature {
    void ApplyStatusEffect(int nEffectId, int nParam1, int nDuration, float fMagnitude);
};

struct CGameObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual CGameCreature* AsCreature();

    unsigned char m_pad04[0x4];
    CObjectID m_id;
};

extern int g_nActionSuccess;
extern int g_nActionFailed;

int __cdecl HasCreatureFlag(CObjectID id, int nFlagId, int nMode);
void __cdecl SetCreatureFlag(CObjectID id, int nFlagId, int nValue);
void __cdecl TriggerCreatureEvent(int nEventId, CObjectID id, int nP1, int nP2, int nP3, int nP4, int nP5);

class CCombatReactionHandler {
public:
    int ExecuteReaction(CGameObject* pObj, int nCondition, int nUnused);
};

int CCombatReactionHandler::ExecuteReaction(CGameObject* pObj, int nCondition, int nUnused) {
    int nResult = g_nActionFailed;
    if (pObj && pObj->AsCreature() && nCondition) {
        pObj->AsCreature()->ApplyStatusEffect(0x3d, 1, -1, 2.0f);

        if (HasCreatureFlag(pObj->m_id, 0x8e, 1)) {
            SetCreatureFlag(pObj->m_id, 0x8e, 0);
        }

        TriggerCreatureEvent(0xae, pObj->m_id, 0, -2, 1, 0, 1);
        nResult = g_nActionSuccess;
    }
    return nResult;
}
