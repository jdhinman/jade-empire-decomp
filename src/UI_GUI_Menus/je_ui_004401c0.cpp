// Function: je_ui_004401c0
// Address:  0x004401c0 (489 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:58:06.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004401c0
/*
 * Notes:
 * Resolves a creature's animation name by querying the global animation table (g_pAppManager->m_pAnimTable at +0xAC) according to prioritized active status effects and walking the fallback category chain until the creature's primary (0xFF) or secondary (0xFE) sub-model contains the resolved animation.
 * 
 * Parameters & Fields (CAnimStateController):
 * - +0x00 m_pCreature: CCreature* (HasEffect at 0x004b81f0, IsInCombat at 0x004b74b0, GetActiveStyle at 0x00408ac0, virtual GetModelGroup at vtable+0xCC).
 * - pAnimName (CExoString*): in/out animation name updated by CAnimTable::LookupAnim (0x0043f650).
 * - nArg2, nArg3 (int): animation lookup qualifiers forwarded to LookupAnim.
 * 
 * Effect Priority Order:
 * - Category 1: HasEffect(0x24) && (!IsInCombat() || GetActiveStyle() == 0x37).
 * - Category 2: HasEffect(0x02).
 * - Category 3: HasEffect(0x32).
 * - Category 4: HasEffect(0x35).
 * - Category 5: HasEffect(0x4E).
 * - Category 7: HasEffect(0x4D).
 * - Category 8: HasEffect(0x4F).
 * - Category 0: default fallback when none of the above effects is active.
 * 
 * Fallback Resolution Loop:
 * - Loops via while (!bDone): checks whether sub-model 0xFF (GetSubModel(0xFF)->HasAnimation(pAnimName->CStr(0), 0)) or optional sub-model 0xFE supports the animation. If neither does and nFallbackCategory != -1, re-queries pAnimTable->LookupAnim(nFallbackCategory, ...); otherwise sets bDone = 1 and exits.
 * 
 * Compiler Codegen Notes:
 * - Using an explicit bDone flag (while (!bDone)) prevents MSVC 7.1 from loop-rotating the 0xFF HasAnimation check and causes the fallback LookupAnim call to tail-merge directly back to the shared call 0x43f650 at 0x4402ff.
 */

struct CExoString {
    const char* CStr(int nIndex);
};

struct CAnimTable {
    void LookupAnim(int nCategory, CExoString* pAnimName, int nArg2, int nArg3, int* pFallbackCategory);
};

struct CAppManager {
    unsigned char m_pad00[0xAC];
    CAnimTable* m_pAnimTable;
};

extern CAppManager* g_pAppManager;

struct CSubModel {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual bool HasAnimation(const char* szName, int nFlag); // +0x1C
};

struct CModelGroup {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CSubModel* GetSubModel(int nSlot); // +0x0C
};

struct CCreature {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50();
    virtual CModelGroup* GetModelGroup(); // +0xCC

    int HasEffect(int nEffectId);
    int IsInCombat();
    int GetActiveStyle();
};

class CAnimStateController {
public:
    CCreature* m_pCreature;

    void ResolveAnimName(CExoString* pAnimName, int nArg2, int nArg3);
};

void CAnimStateController::ResolveAnimName(CExoString* pAnimName, int nArg2, int nArg3) {
    CAnimTable* pAnimTable = g_pAppManager->m_pAnimTable;
    int nFallbackCategory;

    if (m_pCreature->HasEffect(0x24) && (!m_pCreature->IsInCombat() || m_pCreature->GetActiveStyle() == 0x37)) {
        pAnimTable->LookupAnim(1, pAnimName, nArg2, nArg3, &nFallbackCategory);
    } else if (m_pCreature->HasEffect(0x2)) {
        pAnimTable->LookupAnim(2, pAnimName, nArg2, nArg3, &nFallbackCategory);
    } else if (m_pCreature->HasEffect(0x32)) {
        pAnimTable->LookupAnim(3, pAnimName, nArg2, nArg3, &nFallbackCategory);
    } else if (m_pCreature->HasEffect(0x35)) {
        pAnimTable->LookupAnim(4, pAnimName, nArg2, nArg3, &nFallbackCategory);
    } else if (m_pCreature->HasEffect(0x4E)) {
        pAnimTable->LookupAnim(5, pAnimName, nArg2, nArg3, &nFallbackCategory);
    } else if (m_pCreature->HasEffect(0x4D)) {
        pAnimTable->LookupAnim(7, pAnimName, nArg2, nArg3, &nFallbackCategory);
    } else if (m_pCreature->HasEffect(0x4F)) {
        pAnimTable->LookupAnim(8, pAnimName, nArg2, nArg3, &nFallbackCategory);
    } else {
        pAnimTable->LookupAnim(0, pAnimName, nArg2, nArg3, &nFallbackCategory);
    }

    int bDone = 0;
    while (!bDone) {
        if (m_pCreature->GetModelGroup()->GetSubModel(0xFF)->HasAnimation(pAnimName->CStr(0), 0)) {
            bDone = 1;
        } else if (m_pCreature->GetModelGroup()->GetSubModel(0xFE) &&
                   m_pCreature->GetModelGroup()->GetSubModel(0xFE)->HasAnimation(pAnimName->CStr(0), 0)) {
            bDone = 1;
        } else if (nFallbackCategory != -1) {
            pAnimTable->LookupAnim(nFallbackCategory, pAnimName, nArg2, nArg3, &nFallbackCategory);
        } else {
            bDone = 1;
        }
    }
}
