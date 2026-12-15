// Function: je_game_00495120
// Address:  0x00495120 (396 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:01:05.806Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00495120
/*
 * Notes:
 * NWScript VM command handler `CVirtualMachineCommands::ExecuteCommandAddJournalEntry` updating a quest journal entry and triggering the HUD journal notification (`BioWare_GameLogic.cpp`).
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CVirtualMachineCommands*`; stack args `nCommandId`, `nParameters` (`ret 0x8`).
 * - `g_pAppManager` (`+0x9C m_pVirtualMachine`, `+0xA0 m_pServer`, `+0xB4 m_pGuiManager`).
 * - `CServerModule` (`+0x7F0 m_pJournalManager`); `CJournalQuest` (`+0x38 m_nFlags`, bit 2 = `0x04` selects notification type 2 vs 1).
 * 
 * Algorithm & Side Effects:
 * - Pops `(sTag, nState, nFlag)` from the NWScript VM stack via `StackPopString` and two `StackPopInteger` calls; returns `-100` (`0xFFFFFF9C`) on stack underflow.
 * - Converts `sTag` (`CExoStringEx`, 12 B, SEH-guarded) into `resTag` (`CResRefEx`, 16 B, triggering `/GS` stack cookie).
 * - Looks up the active `CServerModule`'s `CJournalManager`, finds the quest by `resTag`, calls `pQuest->SetState(nState, nFlag)` and marks the returned entry updated (`MarkUpdated(1)`).
 * - If HUD panel `0x44` exists, calls `ShowNotification(type, 0, 0, 0, -1)` with `type = (m_nFlags & 4) ? 2 : 1` (MSVC hoists the shared tail pushes and `GetPanel(0x44)` call). Returns 0.
 */

#include "je_common.h"

class CExoStringEx {
public:
    CExoStringEx();
    ~CExoStringEx();

    char* m_sString;
    uint32_t m_nBufferLength;
    int m_nAllocId;
};

class CResRefEx {
public:
    CResRefEx();
    CResRefEx operator=(const CExoStringEx& sVal);

    char m_resRef[16];
};

class CVirtualMachine {
public:
    int StackPopString(CExoStringEx* pStr);
    int StackPopInteger(int* pVal);
};

class CJournalEntry {
public:
    void MarkUpdated(int bUpdated);
};

class CJournalQuest {
public:
    CJournalEntry* SetState(int nState, int nFlag);

    unsigned char m_pad00[0x38];
    uint32_t m_nFlags;
};

class CJournalManager {
public:
    CJournalQuest* FindQuest(const CResRefEx& resTag);
};

class CServerModule {
public:
    unsigned char m_pad000[0x7f0];
    CJournalManager* m_pJournalManager;
};

class CServerExoApp {
public:
    CServerModule* GetModule();
};

class CGuiNotificationPanel {
public:
    void ShowNotification(int nType, int a, int b, int c, int d);
};

class CGuiManager {
public:
    CGuiNotificationPanel* GetPanel(int nPanelId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServer;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandAddJournalEntry(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandAddJournalEntry(int nCommandId, int nParameters) {
    int nState;
    int nFlag;
    CExoStringEx sTag;
    CResRefEx resTag;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopString(&sTag)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nState)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nFlag)) {
        return -100;
    }

    resTag = sTag;

    if (g_pAppManager->m_pServer && g_pAppManager->m_pServer->GetModule()) {
        CServerModule* pMod = g_pAppManager->m_pServer->GetModule();
        if (pMod->m_pJournalManager) {
            CJournalQuest* pQuest = pMod->m_pJournalManager->FindQuest(resTag);
            if (pQuest) {
                CJournalEntry* pEntry = pQuest->SetState(nState, nFlag);
                if (pEntry) {
                    pEntry->MarkUpdated(1);
                }
                if (g_pAppManager->m_pGuiManager->GetPanel(0x44)) {
                    if (pQuest->m_nFlags & 4) {
                        g_pAppManager->m_pGuiManager->GetPanel(0x44)->ShowNotification(2, 0, 0, 0, -1);
                    } else {
                        g_pAppManager->m_pGuiManager->GetPanel(0x44)->ShowNotification(1, 0, 0, 0, -1);
                    }
                }
            }
        }
    }

    return 0;
}
