// Function: je_ui_0044cb00
// Address:  0x0044cb00 (647 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T02:28:12.024Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044cb00
/*
 * Notes:
 * ProcessButtonPress is the combat input handler for the player's active creature. It normalizes the raw button mask against the input map's enabled actions, resolves the special 0x10 and 0x1000 combo buttons into move index 0 or 1 (or delegates to ResolveButtonMove), filters the move through the creature's modifier state (modifiers 1, 2 and 0x32), and dispatches: move 0 executes a special move and fires the tutorial hint for the current tutorial step, move 1 cancels the current combat action, and any other index builds a CCombatActionRequest (action id, move index, style id, creature flag, button mask, chained flag) and queues it through the combat AI while updating repeat-button tracking and last action/style metadata. The inner block around the address-taken action id keeps its stack slot out of the function-level pointer alias set, removing a false store-store memory dependency in the /G7 list scheduler so mov ebx,1 is scheduled before the pending-action store. Calling convention is __thiscall with two stack arguments (this in ecx, ret 0x8).
 */

#include "je_common.h"

struct CInputMap {
    uint32_t m_nField00;
    uint32_t m_nField04;             // 0x04

    int32_t IsActionEnabled(int32_t nAction);
};

struct CInputOwner {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    CInputMap* m_pInputMap;          // 0x08
    uint32_t m_nPad0c[7];
    int32_t m_nTutorialStep;         // 0x28
    int32_t m_bTutorialActive;       // 0x2c
};

struct CStyleMoveEntry {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    int32_t m_nComboStep;            // 0x08
};

struct CStyleMoveSet {
    CStyleMoveEntry* GetMove(int32_t nMoveIndex);
};

struct CStyleRecord {
    CStyleMoveSet* m_pMoveSet;       // 0x00
    uint32_t m_nPad04[46];           // total size 0xbc
};

struct CCombatActionRequest {
    int32_t m_nActionId;             // 0x00
    int32_t m_nMoveIndex;            // 0x04
    uint32_t m_nStyleId;             // 0x08
    uint8_t m_bFlag0c;               // 0x0c
    uint8_t m_bPad0d;
    uint8_t m_bPad0e;
    uint8_t m_bPad0f;
    uint32_t m_nPad10;
    uint32_t m_nPad14;
    uint32_t m_nPad18;
    uint32_t m_nPad1c;
    uint32_t m_nPad20;
    int32_t m_bFromPlayer;           // 0x24
    uint32_t m_nPad28;
    uint32_t m_nButtonMask;          // 0x2c
    int32_t m_bIsChained;            // 0x30
    uint32_t m_nPad34;
    uint32_t m_nPad38;
    uint32_t m_nPad3c;               // total size 0x40

    CCombatActionRequest();
};

struct CCombatAI {
    int32_t QueueAction(CCombatActionRequest* pReq, int32_t nFlag);
};

struct CCreatureObj {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual uint32_t GetStyleContextId(); // 0x11c (slot 71)
    virtual void VSlot72();
    virtual uint8_t GetCombatFlag();      // 0x124 (slot 73)

    uint32_t m_nPad004[213];
    CCombatAI* m_pCombatAI;          // 0x358
    uint32_t m_nPad35c[10];
    uint16_t m_wPendingAction;       // 0x384
    uint16_t m_wPad386;
    uint32_t m_nPad388[934];
    int32_t m_nRepeatButtonCount;    // 0x1220
    uint32_t m_nLastButtonMask;      // 0x1224
    int32_t m_nLastActionId;         // 0x1228
    uint32_t m_nLastStyleId;         // 0x122c

    int32_t HasModifier(int32_t nModifierId);
    void CancelCurrentCombatAction();
};

struct CObjectManager {
    CCreatureObj* GetPlayerCreature();
};

struct CGameEngine {
    uint32_t m_nPad00[40];
    CObjectManager* m_pObjectManager; // 0xa0
};

extern CGameEngine* g_pGameEngine;

struct CCombatInputHandler {
    uint32_t m_nHeldButtons;         // 0x00
    uint32_t m_nLastButtons;         // 0x04
    int32_t m_nLastComboStep;        // 0x08
    uint32_t m_nField0c;             // 0x0c
    uint32_t m_nPad10[14];
    CInputOwner* m_pInputOwner;      // 0x48
    CStyleRecord* m_pStyleRecords;   // 0x4c
    uint32_t m_nStyleCount;          // 0x50

    CInputOwner* GetInputOwner() { return m_pInputOwner; }
    int32_t ResolveButtonMove(uint32_t* pButtonMask, int32_t* pOutActionId, CCreatureObj* pCreature, int32_t bFlag);
    void ExecuteSpecialMove(int32_t nActionId, CCreatureObj* pCreature);
    void TriggerTutorialHint(int32_t nHintId);

    void ProcessButtonPress(uint32_t nButtonMask, CCreatureObj* pCreature);
};

void CCombatInputHandler::ProcessButtonPress(uint32_t nButtonMask, CCreatureObj* pCreature) {
    if (pCreature == 0) {
        pCreature = g_pGameEngine->m_pObjectManager->GetPlayerCreature();
    }

    if (!GetInputOwner()->m_pInputMap->IsActionEnabled(0xb) && (nButtonMask & 0x100) != 0) {
        m_nLastButtons = 1;
        m_nHeldButtons = 1;
    } else if (!GetInputOwner()->m_pInputMap->IsActionEnabled(0xc) && (nButtonMask & 0x101) == 0x101) {
        m_nLastButtons = 1;
        m_nHeldButtons = 1;
    } else {
        m_nHeldButtons |= nButtonMask;
        m_nLastButtons = nButtonMask;
    }

    m_nField0c = 0;
    GetInputOwner()->m_pInputMap->m_nField04 = 0;

    uint32_t nMasked = m_nLastButtons & 0x1111;
    int32_t nPrevComboStep = m_nLastComboStep;
    {
    // Address-taken action variable stays in an inner scope so its stack slot
    // is not aliased with stores through the creature pointer.
    int32_t nMoveIndex;
    int32_t nActionId;

    if (nMasked == 0x10) {
        nMoveIndex = 0;
        pCreature->m_wPendingAction = 0x4a;
        nActionId = 0x4a;
    } else if (nMasked == 0x1000) {
        nMoveIndex = 1;
        pCreature->m_wPendingAction = 0x4a;
        nActionId = 0x4a;
    } else {
        nMoveIndex = ResolveButtonMove(&m_nLastButtons, &nActionId, pCreature, 0);
    }

    if ((pCreature->HasModifier(2) && nMoveIndex != 0) ||
        pCreature->HasModifier(1))
    {
        m_nHeldButtons &= ~nButtonMask;
        return;
    }
    if (pCreature->HasModifier(0x32)) {
        m_nHeldButtons &= ~nButtonMask;
        return;
    }
    if (nMoveIndex == -1) {
        m_nHeldButtons &= ~nButtonMask;
        return;
    }
    {
    switch (nMoveIndex) {
    case 0:
        m_nLastComboStep = 0xc8;
        ExecuteSpecialMove(nActionId, pCreature);
        if (m_pInputOwner->m_bTutorialActive != 0 && m_pInputOwner->m_nTutorialStep != -1) {
            int32_t nStep = m_pInputOwner->m_nTutorialStep;
            if (nStep == 2) {
                TriggerTutorialHint(0x41a);
            } else {
                TriggerTutorialHint(0x429);
            }
        }
        pCreature->m_nRepeatButtonCount = 0;
        break;
    case 1:
        m_nLastComboStep = 0xc8;
        pCreature->CancelCurrentCombatAction();
        break;
    default: {
        uint32_t nStyleId = pCreature->GetStyleContextId();
        CStyleMoveSet* pMoveSet = (nStyleId < m_nStyleCount) ? m_pStyleRecords[nStyleId].m_pMoveSet : 0;
        CStyleMoveEntry* pMove = pMoveSet->GetMove(nMoveIndex);
        int32_t nComboStep = 0xc8;
        if (pMove->m_nComboStep >= 0) {
            nComboStep = pMove->m_nComboStep;
        }
        uint32_t nButtons = m_nLastButtons;
        CCombatActionRequest req;
        int32_t bIsChained = (nPrevComboStep == nComboStep && nPrevComboStep != 0xc8 && nPrevComboStep != -1) ? 1 : 0;

        req.m_nActionId = nActionId;
        req.m_nMoveIndex = nMoveIndex;
        req.m_nStyleId = pCreature->GetStyleContextId();
        req.m_bFlag0c = pCreature->GetCombatFlag();
        req.m_bFromPlayer = 1;
        req.m_nButtonMask = nButtons;
        req.m_bIsChained = bIsChained;

        CCombatAI* pCombatAI = pCreature->m_pCombatAI;
        if (pCombatAI->QueueAction(&req, 0)) {
            if (nButtons == pCreature->m_nLastButtonMask) {
                pCreature->m_nRepeatButtonCount++;
            } else {
                pCreature->m_nRepeatButtonCount = 0;
            }
            pCreature->m_nLastButtonMask = nButtons;
            pCreature->m_nLastActionId = req.m_nActionId;
            pCreature->m_nLastStyleId = req.m_nStyleId;
        }
        break;
    }
    }
    }
    }
}
