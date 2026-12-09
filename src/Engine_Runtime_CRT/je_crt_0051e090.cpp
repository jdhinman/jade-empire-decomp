// Function: je_crt_0051e090
// Address:  0x0051e090 (1017 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:33:50.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e090
/*
 * Notes:
 * CGuiManager::Draw executes the full per-frame GUI rendering and deferred panel-cleanup pass in cgui.cpp.
 * 
 * Parameters and struct layout:
 * - this (ECX): CGuiManager with virtual GetPanelFactory() (+0x00), uint8_t m_nFadeState (+0x14), and two 12-byte CExoArrayList<CGuiPanel*> lists ({ m_nNum, m_nAlloc, m_pData }): m_aPanels (+0x30) and m_aOverlayPanels (+0x3C).
 * - fElapsedTime (stack +0x04, ret 0x4): frame delta forwarded to animations, effects, fades, panels, and the pointer overlay.
 * - CGuiPanel exposes virtual destructor (+0x00), Render3D (+0x2C), Render (+0x30), Has3DContent (+0x40), and packed bitfields at +0x48: m_bPendingHide (bit 6), 2-bit m_nRemoveState (bits 7..8), and m_bBackground (bit 9).
 * 
 * Algorithm and side effects:
 * Resets g_GuiTooltip, enables g_bRender3DGui, starts GUI render/batch passes, updates animations/effects and active fade, then renders panels in four passes: background m_aPanels (excluding modal panels), background m_aOverlayPanels, foreground m_aPanels (deferring panel ID 0x6A and suppressing 3D rendering for modal panels), and foreground m_aOverlayPanels. Null slots log an error and are removed in place. Panel 0x6A renders last on top, followed by a reverse sweep over m_aPanels that removes and deletes panels with m_nRemoveState == 2 or clears bits 6..8 and removes panels with state 1 or 3. Finally renders g_pGuiPointer if active and ends the batch.
 * 
 * Codegen notes:
 * Inlined CExoArrayList::operator[] emits bounds checks asserting at exobase.h line 0x72b. Binding GetPanelFactory() to a local before GetPanelById(0x6a) ensures push 0x6a follows the virtual call rather than hoisting ahead of it.
 */

#include "je_common.h"

struct CExoDebugInternal {
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
    void LogError(int nLine, const char* sFile, const char* sMessage);
};

struct CExoDebug {
    uint8_t m_pad00[0x08];
    CExoDebugInternal* m_pInternal; // +0x08
};

extern CExoDebug* g_pExoDebug;

struct CGuiTooltip {
    void SetActive(int bActive);
    void Reset();
};

extern CGuiTooltip g_GuiTooltip;
extern int g_bRender3DGui;

struct CGuiPointer {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void Render(float fElapsedTime) = 0; // +0x0C
};

extern CGuiPointer* g_pGuiPointer;
extern int g_bShowGuiPointer;

extern "C" {
void BeginGuiPass();
void BeginGuiBatch();
void EndGuiBatch();
void UpdateGuiAnimations(float fElapsedTime);
void UpdateGuiEffects(float fElapsedTime);
}

struct CGuiPanel {
    virtual ~CGuiPanel() {}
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
    virtual void Render3D(float fElapsedTime) = 0; // +0x2C
    virtual void Render(float fElapsedTime) = 0;   // +0x30
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual int Has3DContent() = 0;                // +0x40

    uint8_t m_pad04[0x44];
    uint32_t m_nFlagsLow : 6;    // +0x48 bits 0..5
    uint32_t m_bPendingHide : 1; // +0x48 bit 6 (0x40)
    uint32_t m_nRemoveState : 2; // +0x48 bits 7..8 (0x180)
    uint32_t m_bBackground : 1;  // +0x48 bit 9 (0x200)
};

template <class T>
struct CExoArrayList {
    int m_nNum;   // +0x00
    int m_nAlloc; // +0x04
    T* m_pData;   // +0x08

    void RemoveAt(int nIndex);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pInternal->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CGuiPanelFactory {
    CGuiPanel* GetPanelById(int nPanelId);
};

struct CGuiManager {
    virtual CGuiPanelFactory* GetPanelFactory() = 0; // +0x00

    uint8_t m_pad04[0x10];
    uint8_t m_nFadeState;                           // +0x14
    uint8_t m_pad15[0x1B];
    CExoArrayList<CGuiPanel*> m_aPanels;            // +0x30
    CExoArrayList<CGuiPanel*> m_aOverlayPanels;     // +0x3C

    void UpdateFade(float fElapsedTime);
    int FindModalPanel(CGuiPanel* pPanel);
    void RemovePanel(CGuiPanel* pPanel);
    void Draw(float fElapsedTime);
};

void CGuiManager::Draw(float fElapsedTime) {
    g_GuiTooltip.SetActive(0);
    g_GuiTooltip.Reset();
    g_bRender3DGui = 1;
    BeginGuiPass();
    BeginGuiBatch();
    UpdateGuiAnimations(fElapsedTime);
    UpdateGuiEffects(fElapsedTime);

    if (m_nFadeState > 0) {
        UpdateFade(fElapsedTime);
    }

    for (int i = 0; i < m_aPanels.m_nNum; i++) {
        CGuiPanel* pPanel = m_aPanels[i];
        if (pPanel != 0) {
            if (pPanel->m_bBackground && FindModalPanel(pPanel) == -1) {
                if (pPanel->Has3DContent() && g_bRender3DGui) {
                    pPanel->Render3D(fElapsedTime);
                }
                pPanel->Render(fElapsedTime);
            }
        } else {
            g_pExoDebug->m_pInternal->LogError(0x87f, ".\\cgui.cpp", "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_aPanels.RemoveAt(i);
            i--;
        }
    }

    for (int i = 0; i < m_aOverlayPanels.m_nNum; i++) {
        CGuiPanel* pPanel = m_aOverlayPanels[i];
        if (pPanel != 0) {
            if (pPanel->m_bBackground) {
                if (pPanel->Has3DContent() && g_bRender3DGui) {
                    pPanel->Render3D(fElapsedTime);
                }
                pPanel->Render(fElapsedTime);
            }
        } else {
            g_pExoDebug->m_pInternal->LogError(0x898, ".\\cgui.cpp", "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_aOverlayPanels.RemoveAt(i);
            i--;
        }
    }

    for (int i = 0; i < m_aPanels.m_nNum; i++) {
        CGuiPanel* pPanel = m_aPanels[i];
        if (pPanel != 0) {
            if (!pPanel->m_bBackground) {
                CGuiPanelFactory* pFactory = GetPanelFactory();
                if (pPanel != pFactory->GetPanelById(0x6a)) {
                    if (FindModalPanel(pPanel) == -1) {
                        if (pPanel->Has3DContent() && g_bRender3DGui) {
                            pPanel->Render3D(fElapsedTime);
                        }
                    }
                    pPanel->Render(fElapsedTime);
                }
            }
        } else {
            g_pExoDebug->m_pInternal->LogError(0x8be, ".\\cgui.cpp", "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_aPanels.RemoveAt(i);
            i--;
        }
    }

    for (int i = 0; i < m_aOverlayPanels.m_nNum; i++) {
        CGuiPanel* pPanel = m_aOverlayPanels[i];
        if (pPanel != 0) {
            if (!pPanel->m_bBackground) {
                if (pPanel->Has3DContent() && g_bRender3DGui) {
                    pPanel->Render3D(fElapsedTime);
                }
                pPanel->Render(fElapsedTime);
            }
        } else {
            g_pExoDebug->m_pInternal->LogError(0x8d7, ".\\cgui.cpp", "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_aOverlayPanels.RemoveAt(i);
            i--;
        }
    }

    CGuiPanelFactory* pFactory = GetPanelFactory();
    CGuiPanel* pSpecial = pFactory->GetPanelById(0x6a);
    if (pSpecial != 0) {
        if (pSpecial->Has3DContent() && g_bRender3DGui) {
            pSpecial->Render3D(fElapsedTime);
        }
        pSpecial->Render(fElapsedTime);
    }

    for (int i = m_aPanels.m_nNum - 1; i >= 0; i--) {
        if (i >= m_aPanels.m_nNum) {
            i = m_aPanels.m_nNum - 1;
        }
        CGuiPanel* pPanel = m_aPanels[i];
        if (pPanel->m_nRemoveState == 2) {
            RemovePanel(pPanel);
            delete pPanel;
        } else if (pPanel->m_nRemoveState != 0) {
            pPanel->m_nRemoveState = 0;
            pPanel->m_bPendingHide = 0;
            RemovePanel(pPanel);
        }
    }

    if (g_pGuiPointer != 0 && g_bShowGuiPointer != 0) {
        g_pGuiPointer->Render(fElapsedTime);
    }

    EndGuiBatch();
}
