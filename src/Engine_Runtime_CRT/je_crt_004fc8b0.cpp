// Function: je_crt_004fc8b0
// Address:  0x004fc8b0 (197 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:48:42.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fc8b0
/*
 * Notes:
 * CCreatureGroupList::CountEngagedMembers (0x004fc8b0, 197 bytes) iterates through a creature group/party list of object IDs and counts how many active combatant members (excluding a caller-specified object ID) are currently engaged or actively targeting an opponent.
 * 
 * Parameters & Key Offsets:
 * - Takes unsigned int oidExclude (object ID to skip, typically the querying creature itself).
 * - CCreatureGroupList stores int m_nCount (+0x00), int m_nCapacity (+0x04), and unsigned int* m_pIds (+0x08).
 * - Resolves each entry via g_pGameApp->m_pObjMgr (+0xa0)->GetGameObject(const CObjectID&) (0x00461950), then downcasts via CGameObject::AsCreature() (vtable slot 9, +0x24).
 * - Reads CGameCreature::m_oidObject (+0x08) and CGameCreature::m_pCombatState (+0x1b8).
 * - On CCreatureCombatState, checks int m_bActive (+0x00), calls HasActiveTarget(0) (0x004fbb60), and checks int m_bEngaged (+0x1c).
 * 
 * Algorithm & Side Effects:
 * 1. Loops i from 0 to m_nCount - 1, resolving each ID via inline GetMember(i) (returning g_nInvalidObjectId if i < 0 and null if i >= m_nCount).
 * 2. Verifies pObj is non-null, AsCreature() is non-null, m_pCombatState is non-null, and m_pCombatState->m_bActive is non-zero.
 * 3. Fetches pCreature = pObj->AsCreature(), ensures pCreature is non-null and pCreature->m_oidObject != oidExclude.
 * 4. Increments nResult if m_pCombatState->HasActiveTarget(0) or m_pCombatState->m_bEngaged is non-zero. Returns nResult with no state mutations.
 * 
 * Codegen Notes:
 * Inlining GetMember(i) reproduces the redundant bounds check (cmp edi, eax; jge) on the first iteration before the loop body, and keeping the four uncached AsCreature() calls plus /G7 add reg, 1 matches all 72 instructions identically.
 */

struct CObjectID {
    unsigned int m_id;
};

extern unsigned int g_nInvalidObjectId;

struct CCreatureCombatState {
    int m_bActive;
    unsigned char m_pad04[0x18];
    int m_bEngaged; // +0x1C

    int HasActiveTarget(int bCheckFlag);
};

struct CGameCreature {
    unsigned char m_pad00[0x08];
    unsigned int m_oidObject;              // +0x08
    unsigned char m_pad0C[0x1AC];
    CCreatureCombatState* m_pCombatState;  // +0x1B8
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

    int CountEngagedMembers(unsigned int oidExclude);
};

int CCreatureGroupList::CountEngagedMembers(unsigned int oidExclude) {
    int nResult = 0;
    for (int i = 0; i < m_nCount; i++) {
        CGameObject* pObj = GetMember(i);
        if (pObj && pObj->AsCreature() && pObj->AsCreature()->m_pCombatState && pObj->AsCreature()->m_pCombatState->m_bActive) {
            CGameCreature* pCreature = pObj->AsCreature();
            if (pCreature && pCreature->m_oidObject != oidExclude) {
                if (pCreature->m_pCombatState->HasActiveTarget(0) || pCreature->m_pCombatState->m_bEngaged) {
                    nResult++;
                }
            }
        }
    }
    return nResult;
}
