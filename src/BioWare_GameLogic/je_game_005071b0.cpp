// Function: je_game_005071b0
// Address:  0x005071b0 (536 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:51.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005071b0
/*
 * Notes:
 * CNWSEffectListHandler remove-path callback at 0x005071b0 (BioWare_GameLogic.cpp, 536 bytes, ret 0x8). Arguments are CNWSObject* pObject and CGameEffect* pEffect; this is unused. The handler returns the global effect-handled status even on the early-out path. pObject is downcast with virtual AsCreature at vtable +0x18. CGameEffect stores the 2DA row at +0xd8 and the floaty/icon id at +0xf8. CNWSCreature stores CObjectID at +0x08 and the animation model pointer at +0x358. For i in 0..3 the handler reads pEffect integer slot i+1; if the slot is positive it clears status 0xb, 0xc, or 0xd with duration 2.0f and creator/row nRow. It then reads 2DA table 0xe using column 7 or 8 depending on a creature size/mode predicate, and if the cell is positive calls the crust-effect remover with the creature id. Status 0x19 is always cleared. Column 0xe of the same table can supply an extra status id to clear. If the creature does not already have state 0x3a and is the player, state 0x3a is applied. A non-null model receives StopStatusAnimation(-1.0f). Charge/player HUD cleanup removes icon pEffect->m_nFloatyId from GUI panel 0x21; otherwise a temporary CFloatyTextClient removes the world floaty when the id is positive. Modders changing the four integer slots, 2DA table 0xe columns 7/8/0xe, or the 0x3a player restore path will change this cleanup.
 */

#include "je_common.h"

class CObjectID {
public:
    unsigned int m_nID;

    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_nID = other.m_nID;
        }
    }
};

class C2DATable {
public:
    void GetIntEntry(int nRow, int nCol, int* pOutValue);
};

class C2DATableManager {
public:
    C2DATable* GetTable(int nTableId);
};

class CRulesSystem {
public:
    C2DATableManager* m_p2DAManager;
    C2DATableManager* Get2DAManager() { return m_p2DAManager; }
};

extern CRulesSystem* g_pRulesSystem;

class CGuiStatusPanel {
public:
    void RemoveStatusIcon(unsigned int nIconId, int bFlag);
};

class CGuiManager {
public:
    CGuiStatusPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    int m_nPad00[45];
    CGuiManager* m_pGuiManager; // +0xb4
};

extern CAppManager* g_pAppManager;

class CFloatyTextClient {
public:
    virtual ~CFloatyTextClient() {}
    void RemoveFloaty(unsigned int nFloatyId, CObjectID idTarget);
};

class CCreatureModel {
public:
    void StopStatusAnimation(float fBlendTime);
};

class CNWSCreature {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual int IsPlayerCharacter(); // +0x28

    int m_nPad04;
    CObjectID m_idSelf; // +0x08
    int m_nPad0c[211];
    CCreatureModel* m_pModel; // +0x358

    int IsLargeCreature();
    int HasState(int nStateId, int nRow);
    void SetStatusFlag(int nStatus, int nArg2, int nRow, float fArg4);
    int HasChargeCondition();
};

class CNWSObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual CNWSCreature* AsCreature(); // +0x18
};

class CGameEffect {
public:
    int m_nPad00[54];
    int m_nRowIndex; // +0xd8
    int m_nPadDC[7];
    unsigned int m_nFloatyId; // +0xf8

    int GetInteger(int nIndex);
};

extern void __cdecl RemoveCrustEffect(CObjectID idTarget, int nEffectId, int nFlag);
extern int g_nEffectHandled;

class CNWSEffectListHandler {
public:
    int OnRemove(CNWSObject* pObject, CGameEffect* pEffect);
};

int CNWSEffectListHandler::OnRemove(CNWSObject* pObject, CGameEffect* pEffect) {
    if (!pObject || !pObject->AsCreature() || !pEffect) {
        return g_nEffectHandled;
    }

    CNWSCreature* pCreature = pObject->AsCreature();
    int nRow = pEffect->m_nRowIndex;

    for (int i = 0; i < 4; ++i) {
        if (pEffect->GetInteger(i + 1) > 0) {
            int nStatus = 0;
            switch (i) {
            case 0:
                nStatus = 0xb;
                break;
            case 1:
                nStatus = 0xc;
                break;
            case 2:
                nStatus = 0xd;
                break;
            case 3:
                nStatus = 0xd;
                break;
            }
            pCreature->SetStatusFlag(nStatus, 0, nRow, 2.0f);
        }
    }

    int nCrustEffect = 0;
    int nCol = 7;
    if (pCreature->IsLargeCreature()) {
        nCol = 8;
    }
    g_pRulesSystem->Get2DAManager()->GetTable(0xe)->GetIntEntry(nRow, nCol, &nCrustEffect);
    if (nCrustEffect > 0) {
        RemoveCrustEffect(pCreature->m_idSelf, nCrustEffect, 0);
    }

    pCreature->SetStatusFlag(0x19, 0, nRow, 2.0f);

    int nExtraStatus = 0;
    g_pRulesSystem->Get2DAManager()->GetTable(0xe)->GetIntEntry(nRow, 0xe, &nExtraStatus);
    if (nExtraStatus > 0) {
        pCreature->SetStatusFlag(nExtraStatus, 0, nRow, 2.0f);
    }

    if (pCreature->HasState(0x3a, nRow) == 0) {
        if (pCreature->IsPlayerCharacter()) {
            pCreature->SetStatusFlag(0x3a, 0, nRow, 2.0f);
        }
    }

    if (pCreature->m_pModel != 0) {
        pCreature->m_pModel->StopStatusAnimation(-1.0f);
    }

    if (pCreature->HasChargeCondition()) {
        if (g_pAppManager->m_pGuiManager->GetPanel(0x21)) {
            g_pAppManager->m_pGuiManager->GetPanel(0x21)->RemoveStatusIcon(pEffect->m_nFloatyId, 0);
        }
    } else {
        unsigned int nFloatyId = pEffect->m_nFloatyId;
        if (nFloatyId > 0) {
            CFloatyTextClient().RemoveFloaty(nFloatyId, pCreature->m_idSelf);
        }
    }

    return g_nEffectHandled;
}
