// Function: je_game_00505dd0
// Address:  0x00505dd0 (321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:00:59.918Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505dd0
/*
 * Notes:
 * ApplyStyleAttackEffects (0x00505dd0, 321 bytes) processes data-driven combat attack side effects from 2DA table 0x48 for a target creature, triggering attack animations, clearing combat flags, applying status/stun effects, and dispatching scripted combat events.
 * 
 * Parameters (stdcall, ret 8):
 * - pTarget (CEffectTarget*): combat effect target whose creature is retrieved via virtual GetCreature() (vtable +0x18).
 * - pInfo (CAttackInfo*): attack descriptor containing 2DA row index m_nTableRow (+0xD8) and optional animation ID m_nAnimId (+0xDC).
 * 
 * Algorithm and side effects:
 * 1. Guards on pTarget != 0, pTarget->GetCreature() != 0, and pInfo != 0; always returns g_nAttackResultOk (0x006f4e74 = 1).
 * 2. Fetches 2DA table 0x48 via g_pRulesSystem (0x0076c928)->m_p2DAManager->GetTable(0x48) (0x0065e030).
 * 3. If pInfo->m_nAnimId >= 0 and pCreature->GetAnimComponent() (vtable +0x28) is non-null, calls PlayAttackAnim(nAnimId) (0x004eee50).
 * 4. Reads four integer columns from row nRow via C2DATable::GetINTEntry (0x00658500):
 *    - Col 10 > 0: clears bit 0x20 on pCreature->m_nFlags (+0x04).
 *    - Col 11 > 0: applies combat effects 0x2E and 0x17 for 2.0f seconds via ApplyCombatEffect (0x004be030).
 *    - Col 15 > 0: applies the column's effect ID for 2.0f seconds.
 *    - Col 14 > 0: calls TriggerCombatEvent(pCreature->m_objectId, nEventId, 0) (0x005039c0), passing CExoObjectId by value via its self-check copy constructor.
 * 
 * Codegen notes: Caching pInfo->m_nAnimId into a local nAnimId assigns pInfo to edi, nRow to ebp, and pTable to ebx, matching all 116 instructions and stack argument reuse slots verbatim.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CExoObjectId {
    uint32_t m_nId;

    CExoObjectId(const CExoObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
    }
};

class CAnimComponent {
public:
    void PlayAttackAnim(int32_t nAnimId);
};

class CCreatureObject {
public:
    uint32_t m_nFlags;
    CExoObjectId m_objectId;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual CAnimComponent* GetAnimComponent();

    void ApplyCombatEffect(int32_t nEffectId, int32_t a2, int32_t a3, float fDuration);
};

class CEffectTarget {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreatureObject* GetCreature();
};

struct CAttackInfo {
    uint8_t m_pad00[0xD8];
    int32_t m_nTableRow;
    int32_t m_nAnimId;
};

class C2DATable {
public:
    void GetINTEntry(int32_t nRow, int32_t nCol, int32_t* pOutValue);
};

class C2DAManager {
public:
    C2DATable* GetTable(int32_t nTableId);
};

struct CRulesSystem {
    C2DAManager* m_p2DAManager;
};

extern CRulesSystem* g_pRulesSystem;
extern int32_t g_nAttackResultOk;

void __cdecl TriggerCombatEvent(CExoObjectId objectId, int32_t nEventId, int32_t nFlags);

int32_t __stdcall ApplyStyleAttackEffects(CEffectTarget* pTarget, CAttackInfo* pInfo) {
    if (pTarget && pTarget->GetCreature() && pInfo) {
        CCreatureObject* pCreature = pTarget->GetCreature();
        C2DATable* pTable = g_pRulesSystem->m_p2DAManager->GetTable(0x48);
        int32_t nRow = pInfo->m_nTableRow;

        if (pInfo->m_nAnimId >= 0 && pCreature->GetAnimComponent()) {
            int32_t nAnimId = pInfo->m_nAnimId;
            pCreature->GetAnimComponent()->PlayAttackAnim(nAnimId);
        }

        int32_t nClearFlag = 0;
        pTable->GetINTEntry(nRow, 10, &nClearFlag);
        if (nClearFlag > 0) {
            pCreature->m_nFlags &= ~0x20u;
        }

        int32_t nStunFlag = 0;
        pTable->GetINTEntry(nRow, 11, &nStunFlag);
        if (nStunFlag > 0) {
            pCreature->ApplyCombatEffect(0x2E, 0, -1, 2.0f);
            pCreature->ApplyCombatEffect(0x17, 0, -1, 2.0f);
        }

        int32_t nExtraEffect = 0;
        pTable->GetINTEntry(nRow, 15, &nExtraEffect);
        if (nExtraEffect > 0) {
            pCreature->ApplyCombatEffect(nExtraEffect, 0, -1, 2.0f);
        }

        int32_t nEventId = 0;
        pTable->GetINTEntry(nRow, 14, &nEventId);
        if (nEventId > 0) {
            TriggerCombatEvent(pCreature->m_objectId, nEventId, 0);
        }
    }

    return g_nAttackResultOk;
}
