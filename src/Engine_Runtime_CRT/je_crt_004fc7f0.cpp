// Function: je_crt_004fc7f0
// Address:  0x004fc7f0 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:18:01.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fc7f0
/*
 * Notes:
 * CCreatureGroupList::HasMemberInBattle scans a group's object-ID array and returns 1 if any valid member creature has a combat-state structure indicating it is currently in battle (optionally requiring its active flag to be set).
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 1 stack arg `ret 0x4`): `CCreatureGroupList*` storing `int m_nCount` at `+0x0`, `int m_nCapacity` at `+0x4`, and `unsigned int* m_pIds` at `+0x8`.
 * - `bRequireActive` (`[esp+0x4]`): when non-zero, requires `CCreatureCombatState::m_bActive` (`+0x0`) to be non-zero in addition to `m_bInBattle` (`+0x14`).
 * - `CGameObject`: exposes virtual `AsCreature()` at slot 9 (`+0x24`), returning a `CGameCreature*` whose `CCreatureCombatState* m_pCombatState` lives at `+0x1B8`.
 * - `g_pGameApp->m_pObjMgr` (`+0xA0`): `CGameObjectManager*` resolving `CObjectID` handles via `GetGameObject(const CObjectID&)`.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nResult = 0` and iterates `i` from `0` to `m_nCount - 1`.
 * 2. Calls the inlined `GetMember(i)` helper, which returns null if `i >= m_nCount`, otherwise loads `m_pIds[i]` (or `g_nInvalidObjectId` if `i < 0`) and looks up the object through `g_pGameApp->GetObjMgr()->GetGameObject(id)`.
 * 3. Verifies `pObj`, `pObj->AsCreature()`, and `pObj->AsCreature()->m_pCombatState` are non-null, re-fetches `pCreature = pObj->AsCreature()`, and checks `(!bRequireActive || m_bActive) && m_bInBattle`. On match, sets `nResult = 1` and breaks.
 * 
 * Edge Cases and Compiler Details:
 * - Using `nResult = 1; break;` enables MSVC 7.1 to shrink-wrap `push ebp; push esi` inside the `m_nCount > 0` branch and emit the fast-path `mov eax, ecx` epilogue when `m_nCount <= 0`.
 * - Calling `g_pGameApp->GetObjMgr()->GetGameObject(id)` aligns the `ecx`/`edx` scratch allocation around `lea edx, [esp+0x14]`.
 */

struct CObjectID {
    unsigned int m_id;
};

extern unsigned int g_nInvalidObjectId;

struct CCreatureCombatState {
    int m_bActive;
    unsigned char m_pad04[0x10];
    int m_bInBattle;
};

struct CGameCreature {
    unsigned char m_pad00[0x1b8];
    CCreatureCombatState* m_pCombatState;
};

struct CGameObject {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual CGameCreature* AsCreature();
};

struct CGameObjectManager {
    CGameObject* GetGameObject(const CObjectID& id);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameObjectManager* m_pObjMgr;
    CGameObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CGameApp* g_pGameApp;

class CCreatureGroupList {
public:
    int m_nCount;
    int m_nCapacity;
    unsigned int* m_pIds;

    CGameObject* GetMember(int nIndex) {
        if (nIndex >= m_nCount) {
            return 0;
        }
        unsigned int rawId = g_nInvalidObjectId;
        if (nIndex >= 0) {
            rawId = m_pIds[nIndex];
        }
        CObjectID id;
        id.m_id = rawId;
        return g_pGameApp->GetObjMgr()->GetGameObject(id);
    }

    int HasMemberInBattle(int bRequireActive);
};

int CCreatureGroupList::HasMemberInBattle(int bRequireActive) {
    int nResult = 0;
    for (int i = 0; i < m_nCount; i++) {
        CGameObject* pObj = GetMember(i);
        if (pObj && pObj->AsCreature() && pObj->AsCreature()->m_pCombatState) {
            CGameCreature* pCreature = pObj->AsCreature();
            if (pCreature) {
                if (!bRequireActive || pCreature->m_pCombatState->m_bActive) {
                    if (pCreature->m_pCombatState->m_bInBattle) {
                        nResult = 1;
                        break;
                    }
                }
            }
        }
    }
    return nResult;
}
