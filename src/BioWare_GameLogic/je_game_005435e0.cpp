// Function: je_game_005435e0
// Address:  0x005435e0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:08:13.878Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005435e0
/*
 * Notes:
 * Subsystem: BioWare Game Logic / UI Menu Event Handler & Screen Transition (BioWare_GameLogic.cpp).
 * Role: CGuiScreenHandler::OnScreenEvent(int nParam1, void* pEventTag) responds to specific GUI menu events (tag == 1 or tag == &g_nSpecialEventTag at 0x75b528) by making the screen's root panel visible, clearing control flags 0x5b and 0x7 on the global GUI manager, and opening screen 0xd if no dialog is currently active.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiScreenHandler*; offset +0x28 holds CGuiPanelHolder* m_pPanelHolder (vtable +0x00 returns CGuiPanelRoot* whose SetVisible(1) is at 0x51bf00).
 * - g_pAppManager (0x76c924): offset +0xb4 holds CGuiManager* (ClearControlFlag at 0x5613a0, OpenScreen at 0x5653b0, int m_bDialogOpen at +0x88).
 * - g_nSpecialEventTag (0x75b528): global sentinel symbol whose address identifies a special GUI event.
 * - nParam1, pEventTag: GUI callback arguments (cleaned via ret 8, or reused in place for the sibling tail-jump to OpenScreen(0xd, 0)).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless pEventTag == (void*)1 or pEventTag == &g_nSpecialEventTag.
 * 2. Shows the screen's root panel via m_pPanelHolder->GetRootPanel()->SetVisible(1).
 * 3. Clears GUI control flags 0x5b (91) and 0x7 (7) on the global GUI manager.
 * 4. If g_pAppManager->GetGuiManager()->m_bDialogOpen == 0, tail-calls OpenScreen(0xd, 0).
 * 
 * Edge Cases & Modding Notes:
 * - No-ops on unrelated GUI events and suppresses the screen 0xd transition while a modal dialog (+0x88 != 0) is open.
 * - Compiler codegen: using inline CAppManager::GetGuiManager() aligns MSVC 7.1's alternating ECX/EDX/EAX loads and enables the sibling tail-jump (`mov [esp+8],0; mov [esp+4],0xd; jmp 0x5653b0`), matching all 27 instructions verbatim.
 */

class CGuiPanelRoot {
public:
    void SetVisible(int bVisible);
};

class CGuiPanelHolder {
public:
    virtual CGuiPanelRoot* GetRootPanel() = 0;
};

class CGuiManager {
public:
    unsigned char m_pad00[0x88];
    int m_bDialogOpen;

    void ClearControlFlag(int nControlId);
    void OpenScreen(int nScreenId, int nArg);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CAppManager* g_pAppManager;
extern int g_nSpecialEventTag;

class CGuiScreenHandler {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelHolder* m_pPanelHolder;

    void OnScreenEvent(int nParam1, void* pEventTag);
};

void CGuiScreenHandler::OnScreenEvent(int nParam1, void* pEventTag) {
    if (pEventTag == (void*)1 || pEventTag == &g_nSpecialEventTag) {
        m_pPanelHolder->GetRootPanel()->SetVisible(1);
        g_pAppManager->GetGuiManager()->ClearControlFlag(0x5b);
        g_pAppManager->GetGuiManager()->ClearControlFlag(0x7);
        if (g_pAppManager->GetGuiManager()->m_bDialogOpen == 0) {
            g_pAppManager->GetGuiManager()->OpenScreen(0xd, 0);
        }
    }
}
