// Function: je_crt_0040b710
// Address:  0x0040b710 (291 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:31:17.025Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040b710
/*
 * Notes:
 * CAppManager::CanPauseGame (0x0040B710, 291 bytes, Engine_Runtime_CRT.cpp) evaluates whether gameplay is currently in a state that permits opening the pause menu, validating application flags, modal GUI panel visibility, cutscene state, and area transition flags.
 * 
 * Parameters & Key Offsets:
 * - this (CAppManager*, ecx -> esi): top-level application manager.
 *   - +0x30 m_bFlag30 (must be 0), +0x34 m_bFlag34 (must be non-zero), +0x3C m_bFlag3C (must be 0).
 *   - +0xA0 m_pServerExoApp (CServerExoApp*): +0x120 m_bBusyFlag (must be 0), IsTransitioning at 0x004246D0 (must be 0).
 *   - +0xB4 m_pGuiManager (CGuiManager*): GetPanel at 0x0055D9F0 returning CGuiPanel* (IsVisible at vtable +0x40).
 * - IsInCutscene at 0x004092A0 (must be 0).
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 if m_bFlag30 is set or m_bFlag34 is clear.
 * 2. Returns 0 if any of GUI panels 5, 6, or 0x46 exists and is visible, or if modal panels 0x57 or 0x3A exist at all.
 * 3. Requires main HUD panel 2 to both exist and report IsVisible() != 0.
 * 4. Returns 0 if m_bFlag3C, m_pServerExoApp->m_bBusyFlag, IsInCutscene(), or m_pServerExoApp->IsTransitioning() is non-zero; otherwise returns 1.
 * 
 * Codegen Details:
 * - Pure read-only predicate with zero side effects; MSVC 7.1 shares a single trailing `xor eax, eax; pop esi; ret` false-return epilogue across all 16 conditional branches.
 */

typedef signed int int32_t;

class CGuiPanel {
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
    virtual int32_t IsVisible();
};

class CGuiManager {
public:
    CGuiPanel* GetPanel(int32_t nPanelId);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0x120];
    int32_t m_bBusyFlag;

    int32_t IsTransitioning();
};

class CAppManager {
public:
    unsigned char m_pad00[0x30];
    int32_t m_bFlag30;
    int32_t m_bFlag34;
    unsigned char m_pad38[0x04];
    int32_t m_bFlag3C;
    unsigned char m_pad40[0x60];
    CServerExoApp* m_pServerExoApp;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;

    int32_t IsInCutscene();
    int32_t CanPauseGame();
};

int32_t CAppManager::CanPauseGame() {
    if (m_bFlag30 || !m_bFlag34) {
        return 0;
    }
    if (m_pGuiManager->GetPanel(5) && m_pGuiManager->GetPanel(5)->IsVisible()) {
        return 0;
    }
    if (m_pGuiManager->GetPanel(6) && m_pGuiManager->GetPanel(6)->IsVisible()) {
        return 0;
    }
    if (m_pGuiManager->GetPanel(0x46) && m_pGuiManager->GetPanel(0x46)->IsVisible()) {
        return 0;
    }
    if (m_pGuiManager->GetPanel(0x57)) {
        return 0;
    }
    if (m_pGuiManager->GetPanel(0x3A)) {
        return 0;
    }
    if (!m_pGuiManager->GetPanel(2) || !m_pGuiManager->GetPanel(2)->IsVisible()) {
        return 0;
    }
    if (m_bFlag3C) {
        return 0;
    }
    if (m_pServerExoApp->m_bBusyFlag) {
        return 0;
    }
    if (!IsInCutscene() && !m_pServerExoApp->IsTransitioning()) {
        return 1;
    }
    return 0;
}
