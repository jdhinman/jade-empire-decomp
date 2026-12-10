// Function: je_game_004094c0
// Address:  0x004094c0 (316 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:23:37.023Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004094c0
/*
 * Notes:
 * CAppManager::SetPaused (0x004094c0, 316 bytes) updates the game pause state across the client application manager, player animation/physics controllers, HUD pause overlay, and input device.
 * 
 * Parameters:
 * - this (ecx): CAppManager* with m_bSavedPaused (+0x40), m_nPauseReason (+0x44), m_bPaused (+0x48), m_pServerExoApp (+0xA0), m_pInputManager (+0xAC), and m_pGuiManager (+0xB4).
 * - bPaused (int32_t): non-zero to pause, zero to resume.
 * - nReason (int32_t): pause reason/source code recorded into m_nPauseReason (+0x44).
 * 
 * Algorithm and side effects:
 * 1. Stores bPaused into m_bPaused (+0x48).
 * 2. Queries m_pServerExoApp->m_pUIManager (+0x124) via virtual GetActiveMenu(-1) (vtable +0x90). If an active menu exists and its virtual GetMenuId() (vtable +0x10) returns 0x106F or 0x1073, fetches the player creature via CServerExoApp::GetPlayerCreature (0x00424700) and toggles virtual SetPaused (vtable +0x40) on both the primary (+0x10 -> +0x10) and secondary (+0x20 -> +0x10) controller targets under m_pControllers (+0x117C) to 1 or 0 matching bPaused.
 * 3. Looks up HUD panel 0x44 via CGuiManager::GetPanel (0x0055d9f0). If present, calls ShowOverlay(5, 0, 0, 0, -1) (0x0057f860) when m_bPaused is set, or HideOverlay(5) (0x0057fb00) when cleared.
 * 4. When unpausing (bPaused == 0), flushes buffered input via m_pInputManager->m_pDevice (+0x08)->ClearInput() (0x00448b30).
 * 5. Saves bPaused and nReason to +0x40 and +0x44.
 * 
 * Codegen notes: MSVC 7.1 hoists the first GetPlayerCreature/primary-target dereference above the bPaused branch, tail-merges the secondary-target dispatch, and tail-duplicates the final two member stores and epilogue across the unpause input-clear branch.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CActiveMenu {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual int32_t GetMenuId();
};

class CUIManager {
public:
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
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual CActiveMenu* GetActiveMenu(int32_t nIndex);
};

class CControllerTarget {
public:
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
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void SetPaused(int32_t bPaused);
};

struct CControllerSlot {
    uint8_t m_pad00[0x10];
    CControllerTarget* m_pTarget;
};

struct CControllerPair {
    uint8_t m_pad00[0x10];
    CControllerSlot* m_pPrimary;
    uint8_t m_pad14[0x0C];
    CControllerSlot* m_pSecondary;
};

struct CPlayerCreature {
    uint8_t m_pad00[0x117C];
    CControllerPair* m_pControllers;
};

class CServerExoApp {
public:
    uint8_t m_pad00[0x124];
    CUIManager* m_pUIManager;

    CPlayerCreature* GetPlayerCreature();
};

class CGuiPanel {
public:
    void ShowOverlay(int32_t nLayer, int32_t a2, int32_t a3, int32_t a4, int32_t a5);
    void HideOverlay(int32_t nLayer);
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int32_t nPanelId);
};

class CInputDevice {
public:
    void ClearInput();
};

struct CInputManager {
    uint8_t m_pad00[0x08];
    CInputDevice* m_pDevice;
};

class CAppManager {
public:
    uint8_t m_pad00[0x40];
    int32_t m_bSavedPaused;
    int32_t m_nPauseReason;
    int32_t m_bPaused;
    uint8_t m_pad4C[0x54];
    CServerExoApp* m_pServerExoApp;
    uint8_t m_padA4[0x08];
    CInputManager* m_pInputManager;
    uint8_t m_padB0[0x04];
    CGuiManager* m_pGuiManager;

    void SetPaused(int32_t bPaused, int32_t nReason);
};

void CAppManager::SetPaused(int32_t bPaused, int32_t nReason) {
    m_bPaused = bPaused;

    if (m_pServerExoApp->m_pUIManager->GetActiveMenu(-1) != 0 &&
        (m_pServerExoApp->m_pUIManager->GetActiveMenu(-1)->GetMenuId() == 0x106F ||
         m_pServerExoApp->m_pUIManager->GetActiveMenu(-1)->GetMenuId() == 0x1073)) {
        if (bPaused) {
            m_pServerExoApp->GetPlayerCreature()->m_pControllers->m_pPrimary->m_pTarget->SetPaused(1);
            m_pServerExoApp->GetPlayerCreature()->m_pControllers->m_pSecondary->m_pTarget->SetPaused(1);
        } else {
            m_pServerExoApp->GetPlayerCreature()->m_pControllers->m_pPrimary->m_pTarget->SetPaused(0);
            m_pServerExoApp->GetPlayerCreature()->m_pControllers->m_pSecondary->m_pTarget->SetPaused(0);
        }
    }

    if (m_pGuiManager->GetPanel(0x44)) {
        if (m_bPaused) {
            m_pGuiManager->GetPanel(0x44)->ShowOverlay(5, 0, 0, 0, -1);
        } else {
            m_pGuiManager->GetPanel(0x44)->HideOverlay(5);
        }
    }

    if (!bPaused) {
        m_pInputManager->m_pDevice->ClearInput();
    }

    m_bSavedPaused = bPaused;
    m_nPauseReason = nReason;
}
