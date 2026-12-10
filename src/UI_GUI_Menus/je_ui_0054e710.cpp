// Function: je_ui_0054e710
// Address:  0x0054e710 (290 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:11:19.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054e710
/*
 * Notes:
 * CPanelCustomVideo::OnBackPressed (UI_GUI_Menus.cpp, 0x0054e710, 290 bytes) handles exiting the custom video options menu by comparing current global video settings against the snapshot captured when the panel opened, prompting a confirmation modal if any option changed or closing immediately otherwise.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CPanelCustomVideo* UI panel instance:
 *   - +0x1D78: m_SavedOptions (SVideoOptions) snapshot of video settings taken on panel open.
 * - g_CurrentVideoOptions (SVideoOptions at 0x0076EA50): active global video settings struct compared field-by-field at offsets +0x00, +0x04, +0x08, +0x0C (uint32_t resolution/refresh/AA), +0x13 (uint8_t VSync), +0x18 (uint32_t texture detail), +0x1C/+0x1D/+0x1E (uint8_t shadows, bloom, frame-buffer effects).
 * - g_pAppManager->m_pGuiManager (+0xB4): manages modal panel ID 7 (CGuiConfirmDialog) with event dispatcher at +0x2C4, accept button at +0x550, and cancel button at +0x814.
 * 
 * Algorithm & Side Effects:
 * Evaluates whether any of the 9 tracked video settings differ between g_CurrentVideoOptions and m_SavedOptions. If unchanged, invokes OnConfirmClose(0, 0) directly to close the panel. If changed, shows dialog panel 7, asserts at .\cpanelcustomvideo.cpp line 0x62A if GetPanel(7) returns NULL, assigns dialog prompt StrRef 0x1FCB7, accept button StrRef 0x8980, cancel button StrRef 0x8981, and registers &CPanelCustomVideo::OnConfirmClose for both event 5 (accept) and event 0x29 (cancel).
 * 
 * Compiler Codegen Notes:
 * Assigning the 9-way inequality expression to a local bool bChanged before if (bChanged) causes MSVC 7.1 (/O2) to combine the adjacent +0x1C/+0x1D byte loads into a single mov eax / cmp al / cmp ah pair and emit je jumping over the modal setup block to the tail OnConfirmClose(0, 0) call.
 */

#include "je_common.h"

struct SVideoOptions {
    uint32_t m_nResolutionWidth;
    uint32_t m_nResolutionHeight;
    uint32_t m_nRefreshRate;
    uint32_t m_nAntiAliasing;
    uint8_t m_pad10[3];
    uint8_t m_bVSync;
    uint32_t m_nField14;
    uint32_t m_nTextureDetail;
    uint8_t m_bShadows;
    uint8_t m_bBloom;
    uint8_t m_bFrameBufferEffects;
};

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

class CPanelCustomVideo;

typedef void (CPanelCustomVideo::*VideoCallbackFn)(int32_t, int32_t);

class CGuiButton {
public:
    void SetButtonStrRef(uint32_t nStrRef);
};

class CGuiEventDispatcher {
public:
    void RegisterCallback(int32_t nEventId, CPanelCustomVideo* pTarget, VideoCallbackFn pfnCallback);
};

class CGuiConfirmDialog {
public:
    uint8_t m_pad00[0x2C4];
    CGuiEventDispatcher m_Dispatcher;
    uint8_t m_pad2C5[0x28B];
    CGuiButton m_AcceptButton;
    uint8_t m_pad551[0x2C3];
    CGuiButton m_CancelButton;

    void SetMessageStrRef(uint32_t nStrRef);
};

class CGuiManager {
public:
    void ShowPanel(int32_t nPanelId, int32_t nFlag);
    CGuiConfirmDialog* GetPanel(int32_t nPanelId);
};

class CAppManager {
public:
    uint8_t m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern SVideoOptions g_CurrentVideoOptions;
extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;

class CPanelCustomVideo {
public:
    uint8_t m_pad00[0x1D78];
    SVideoOptions m_SavedOptions;

    void OnConfirmClose(int32_t nArg1, int32_t nArg2);
    void OnBackPressed();
};

void CPanelCustomVideo::OnBackPressed() {
    bool bChanged = (g_CurrentVideoOptions.m_nResolutionWidth != m_SavedOptions.m_nResolutionWidth ||
        g_CurrentVideoOptions.m_nResolutionHeight != m_SavedOptions.m_nResolutionHeight ||
        g_CurrentVideoOptions.m_nRefreshRate != m_SavedOptions.m_nRefreshRate ||
        g_CurrentVideoOptions.m_nAntiAliasing != m_SavedOptions.m_nAntiAliasing ||
        g_CurrentVideoOptions.m_bVSync != m_SavedOptions.m_bVSync ||
        g_CurrentVideoOptions.m_nTextureDetail != m_SavedOptions.m_nTextureDetail ||
        g_CurrentVideoOptions.m_bShadows != m_SavedOptions.m_bShadows ||
        g_CurrentVideoOptions.m_bBloom != m_SavedOptions.m_bBloom ||
        g_CurrentVideoOptions.m_bFrameBufferEffects != m_SavedOptions.m_bFrameBufferEffects);
    if (bChanged) {
        g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
        CGuiConfirmDialog* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
        if (!pDialog) {
            g_pExoBase->m_pDebug->AssertFailed(0x62A, ".\\cpanelcustomvideo.cpp", 0);
        }

        pDialog->SetMessageStrRef(0x1FCB7);
        pDialog->m_AcceptButton.SetButtonStrRef(0x8980);
        pDialog->m_CancelButton.SetButtonStrRef(0x8981);
        pDialog->m_Dispatcher.RegisterCallback(5, this, &CPanelCustomVideo::OnConfirmClose);
        pDialog->m_Dispatcher.RegisterCallback(0x29, this, &CPanelCustomVideo::OnConfirmClose);
        return;
    }
    OnConfirmClose(0, 0);
}
