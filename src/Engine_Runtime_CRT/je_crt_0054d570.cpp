// Function: je_crt_0054d570
// Address:  0x0054d570 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:22:20.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d570
/*
 * Notes:
 * CGuiVideoOptionsPanel::ApplyVideoOptions applies pending Direct3D9 display configuration changes, notifies all active GUI panels of the resolution/device reset, and transitions back to the options menu state.
 * 
 * Signature & Parameters:
 * - this (ECX): CGuiVideoOptionsPanel* accessing m_pOwner (+0x28, providing virtual slot +0x00 GetGuiManager()) and m_pendingConfig (+0x1d74, SDisplayConfig holding width +0x04, height +0x08, refresh rate +0x0c, bit depth +0x10, fullscreen flag +0x17, anti-aliasing +0x1c, and three boolean effect flags at +0x20, +0x21, +0x22).
 * - nParam1 (esp+0x04), nParam2 (esp+0x08): Standard GUI event callback parameters forwarded/reused by the sibling tail call.
 * 
 * Algorithm & Side Effects:
 * 1. Compares nine configuration fields between global g_DisplayConfig and m_pendingConfig. If any field differs, ends the active scene via AurEndScene(0), resets the display device via AurResetDisplayDevice(&m_pendingConfig), and persists settings via m_pendingConfig.SaveSettings().
 * 2. Invokes OnResolutionChanged() on m_pHudPanel (+0x64) and m_pOverlayPanel (+0x6c) if non-null.
 * 3. Iterates panel IDs i = 0..0x6c (109 panels), invoking OnResolutionChanged() on each non-null panel returned by GetPanel(i).
 * 4. Shows panels 0x69 and 0x7 via g_pAppManager->m_pGuiManager->ShowPanel(), and if m_pTopModalPanel (+0x88) is null, creates panel 0x8 via CreatePanel(0x8, 0).
 * 
 * Codegen Details:
 * MSVC 7.1 /G7 merges the two adjacent byte comparisons at g_DisplayConfig+0x20/+0x21 into a 32-bit load tested via al/ah, uses add edi, 1 for the 0x6d panel loop, and performs sibling tail-call optimization (jmp CreatePanel) by overwriting [esp+0x4]/[esp+0x8].
 */

extern "C" {
    void AurEndScene(int bPresent);
}

struct SDisplayConfig {
    int m_nPad0;
    int m_nWidth;
    int m_nHeight;
    int m_nRefreshRate;
    int m_nBitDepth;
    unsigned char m_nPad14[3];
    unsigned char m_bFullscreen;
    int m_nPad18;
    int m_nAntiAlias;
    unsigned char m_bVSync;
    unsigned char m_bFrameBufferEffects;
    unsigned char m_bSoftShadows;
    unsigned char m_nPad23;

    void SaveSettings();
};

extern "C" void AurResetDisplayDevice(SDisplayConfig* pConfig);
extern SDisplayConfig g_DisplayConfig;

class CGuiPanel {
public:
    void OnResolutionChanged();
};

class CGuiManager {
public:
    int m_nPad0[25];
    CGuiPanel* m_pHudPanel;
    int m_nPad68;
    CGuiPanel* m_pOverlayPanel;
    int m_nPad70[6];
    CGuiPanel* m_pTopModalPanel;

    CGuiPanel* GetPanel(int nPanelId);
    void ShowPanel(int nPanelId);
    void CreatePanel(int nPanelId, int bParam);
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager() = 0;
};

class CAppManager {
public:
    int m_nPad0[45];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

class CGuiVideoOptionsPanel {
public:
    int m_nPad0[10];
    CGuiOwner* m_pOwner;
    int m_nPad2c[1874];
    SDisplayConfig m_pendingConfig;

    void ApplyVideoOptions(int nParam1, int nParam2);
};

void CGuiVideoOptionsPanel::ApplyVideoOptions(int nParam1, int nParam2) {
    if (g_DisplayConfig.m_nWidth != m_pendingConfig.m_nWidth ||
        g_DisplayConfig.m_nHeight != m_pendingConfig.m_nHeight ||
        g_DisplayConfig.m_nRefreshRate != m_pendingConfig.m_nRefreshRate ||
        g_DisplayConfig.m_nBitDepth != m_pendingConfig.m_nBitDepth ||
        g_DisplayConfig.m_bFullscreen != m_pendingConfig.m_bFullscreen ||
        g_DisplayConfig.m_nAntiAlias != m_pendingConfig.m_nAntiAlias ||
        g_DisplayConfig.m_bVSync != m_pendingConfig.m_bVSync ||
        g_DisplayConfig.m_bFrameBufferEffects != m_pendingConfig.m_bFrameBufferEffects ||
        g_DisplayConfig.m_bSoftShadows != m_pendingConfig.m_bSoftShadows) {
        AurEndScene(0);
        AurResetDisplayDevice(&m_pendingConfig);
        m_pendingConfig.SaveSettings();
    }

    if (m_pOwner->GetGuiManager()->m_pHudPanel != 0) {
        m_pOwner->GetGuiManager()->m_pHudPanel->OnResolutionChanged();
    }
    if (m_pOwner->GetGuiManager()->m_pOverlayPanel != 0) {
        m_pOwner->GetGuiManager()->m_pOverlayPanel->OnResolutionChanged();
    }

    for (int i = 0; i < 0x6d; i++) {
        if (m_pOwner->GetGuiManager()->GetPanel(i) != 0) {
            m_pOwner->GetGuiManager()->GetPanel(i)->OnResolutionChanged();
        }
    }

    g_pAppManager->m_pGuiManager->ShowPanel(0x69);
    g_pAppManager->m_pGuiManager->ShowPanel(0x7);
    if (g_pAppManager->m_pGuiManager->m_pTopModalPanel == 0) {
        g_pAppManager->m_pGuiManager->CreatePanel(0x8, 0);
    }
}
