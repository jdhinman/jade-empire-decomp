// Function: je_crt_004caf70
// Address:  0x004caf70 (383 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:45:35.223Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004caf70
/*
 * Notes:
 * CCreatureObject::InitDefaultCombatStyles initializes default martial, support, magic, weapon, and transformation combat style slots for a creature from 2DA table 0x5b. Parameters: implicit this pointer in ecx (CCreatureObject*). It first inspects GetStats()->m_nClassType (+0x8); if the class is in [0, 8] and not equal to 5, it returns immediately. Otherwise, it opens 2DA table 0x5b via g_pRulesManager->m_p2DARules->Get2DA(0x5b) and queries row m_nStyleTableRow (+0x780). When column 1 is zero, it reads column 5 (defaulting to 8 if <= 0), writes it to m_pCombatData->m_nPrimaryStyleId (+0x358 -> +0x338), and assigns slot 1 via m_pStyleSlots (+0x620). Columns 2, 3, and 4 similarly enable slots 2, 3, and 4 with default style -1 when zero. Finally, if column 6 (weapon type) is positive, it looks up the weapon record via g_pAppManager->m_pServerExoApp->LookupStyleRecord(col6, col7) and, if EquipStyleRecord succeeds, assigns its m_nStyleId to slot 5.
 */

struct C2DA {
    void GetINTEntry(int nRow, int nCol, int* pOutVal);
};

struct C2DARules {
    C2DA* Get2DA(int nTableId);
};

struct CRulesManager {
    C2DARules* m_p2DARules;
};

extern CRulesManager* g_pRulesManager;

struct CStyleRecord {
    int m_nStyleId;
};

struct CServerExoApp {
    CStyleRecord* LookupStyleRecord(int nType, int nSubType);
};

struct CAppManager {
    unsigned int m_pad00[40];
    CServerExoApp* m_pServerExoApp;

    inline CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

struct CStyleSlotManager {
    void AssignStyleSlot(int nSlotType, int bActive, int nStyleId);
};

struct CCreatureCombatData {
    unsigned int m_pad00[206];
    int m_nPrimaryStyleId;
};

struct CCreatureStats {
    unsigned int m_pad00[2];
    int m_nClassType;
};

struct CCreatureObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CCreatureStats* GetStats() = 0;

    unsigned int m_pad04[213];
    CCreatureCombatData* m_pCombatData;
    unsigned int m_pad35C[177];
    CStyleSlotManager* m_pStyleSlots;
    unsigned int m_pad624[87];
    int m_nStyleTableRow;

    int EquipStyleRecord(CStyleRecord* pRecord, int a, int b);
    void InitDefaultCombatStyles();
};

void CCreatureObject::InitDefaultCombatStyles() {
    int nClass = GetStats()->m_nClassType;
    if (nClass != 5 && nClass >= 0 && nClass <= 8) {
        return;
    }
    C2DA* pTable = g_pRulesManager->m_p2DARules->Get2DA(0x5b);
    int nRow = m_nStyleTableRow;
    int nDisabled;
    pTable->GetINTEntry(nRow, 1, &nDisabled);
    if (nDisabled == 0) {
        int nStyleId = 0;
        pTable->GetINTEntry(nRow, 5, &nStyleId);
        if (nStyleId <= 0) {
            nStyleId = 8;
        }
        m_pCombatData->m_nPrimaryStyleId = nStyleId;
        m_pStyleSlots->AssignStyleSlot(1, 1, nStyleId);
    }
    pTable->GetINTEntry(nRow, 2, &nDisabled);
    if (nDisabled == 0) {
        m_pStyleSlots->AssignStyleSlot(2, 1, -1);
    }
    pTable->GetINTEntry(nRow, 3, &nDisabled);
    if (nDisabled == 0) {
        m_pStyleSlots->AssignStyleSlot(3, 1, -1);
    }
    int nWeaponType = -1;
    int nWeaponSubType = 0;
    pTable->GetINTEntry(nRow, 6, &nWeaponType);
    pTable->GetINTEntry(nRow, 7, &nWeaponSubType);
    if (nWeaponType > 0) {
        CStyleRecord* pRec = g_pAppManager->GetServerExoApp()->LookupStyleRecord(nWeaponType, nWeaponSubType);
        if (pRec != 0) {
            int nWeaponStyleId = pRec->m_nStyleId;
            if (EquipStyleRecord(pRec, 0, 0) != 0) {
                m_pStyleSlots->AssignStyleSlot(5, 1, nWeaponStyleId);
            }
        }
    }
    pTable->GetINTEntry(nRow, 4, &nDisabled);
    if (nDisabled == 0) {
        m_pStyleSlots->AssignStyleSlot(4, 1, -1);
    }
}
