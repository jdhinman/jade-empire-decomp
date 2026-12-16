// Function: je_crt_0056f9e0
// Address:  0x0056f9e0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:12:03.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f9e0
/*
 * Notes:
 * Subsystem & Purpose: CPanelOptionsVideo::OnExitNoSave (VA 0x0056f9e0, 122 bytes, UI/GUI menu subsystem in Engine_Runtime_CRT.cpp) is the discard-and-exit GUI event callback registered by CPanelOptionsVideo::ConfirmSaveChanges (0x00571cb0) on the graphics restart confirmation dialog for events 5 and 0x29. When the player chooses to exit video options without saving, it destroys the video options panel (ePanelTypes 0x0b) and confirmation dialog panel (0x07), reopens the parent options menu (0x08) if no modal overlay is active, and fades out the background transition panel (0x6a).
 * 
 * Calling Convention & Registers: Standard MSVC __thiscall with CPanelOptionsVideo* this in ECX (saved to ESI across calls) and two unused 32-bit stack callback arguments (CGuiControl* pControl at [esp+0x4], int nEvent at [esp+0x8]), callee-cleaned via ret 0x8.
 * 
 * Struct Layouts & Callees: g_pClientExoApp (CClientExoApp*) holds CManagerWarriors* m_pGuiManager at +0xb4; CManagerWarriors holds int m_nActiveOverlay at +0x88 and exposes DeletePanel (0x005613a0), NewPanel (0x005653b0), and GetPanel (0x0055d9f0). CPanelOptionsVideo holds CGuiManager* m_pGuiManager at +0x28 whose vtable slot 0 (+0x00) is virtual CManagerWarriors* AsWarriorsManager(). Returned CGuiPanel* (panel 0x6a) embeds CAnimationTrack m_cFadeTrack at +0x80, invoked via AddLinearRamp (0x0052a640) with (1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1).
 * 
 * Edge Cases & MSVC .NET 2003 Codegen: Assumes g_pClientExoApp, m_pGuiManager, and panel 0x6a are non-null (no null checks). Under cl.exe 13.10 (/O2 /Ob2 /Oi /Oy /GS /EHsc), splitting CManagerWarriors* pWarriorsMgr = m_pGuiManager->AsWarriorsManager() into a local pointer with pure virtual AsWarriorsManager() = 0 prevents push 0x6a reordering and matches all 33 instructions (122 bytes, 0 stack delta), including the exact float bit-pattern pushes (0x3f800000, 0x0, 0x3d4ccccd, 0x3f000000) and lea ecx,[eax+0x80].
 */

#include "je_common.h"

class CGuiControl;

class CAnimationTrack {
public:
    void AddLinearRamp(float fStartVal, float fEndVal, float fStep, float fDuration, float fDelay, int bKeepExisting);
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x80];
    CAnimationTrack m_cFadeTrack;
};

class CManagerWarriors {
public:
    unsigned char m_pad00[0x88];
    int m_nActiveOverlay;

    void DeletePanel(int nPanelType);
    void NewPanel(int nPanelType, unsigned long nHelpStrRef);
    CGuiPanel* GetPanel(int nPanelType);
};

class CGuiManager {
public:
    virtual CManagerWarriors* AsWarriorsManager() = 0;
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xb4];
    CManagerWarriors* m_pGuiManager;
};

extern CClientExoApp* g_pClientExoApp;

class CPanelOptionsVideo {
public:
    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;

    void OnExitNoSave(CGuiControl* pControl, int nEvent);
};

void CPanelOptionsVideo::OnExitNoSave(CGuiControl* pControl, int nEvent) {
    g_pClientExoApp->m_pGuiManager->DeletePanel(0xb);
    g_pClientExoApp->m_pGuiManager->DeletePanel(0x7);
    if (g_pClientExoApp->m_pGuiManager->m_nActiveOverlay == 0) {
        g_pClientExoApp->m_pGuiManager->NewPanel(0x8, 0);
    }
    CManagerWarriors* pWarriorsMgr = m_pGuiManager->AsWarriorsManager();
    CGuiPanel* pFadePanel = pWarriorsMgr->GetPanel(0x6a);
    pFadePanel->m_cFadeTrack.AddLinearRamp(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1);
}
