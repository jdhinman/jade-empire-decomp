// Function: je_ui_0052c3b0
// Address:  0x0052c3b0 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:25:48.433Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c3b0
/*
 * Notes:
 * Function: CGUIMainPanel::OnInput(int nInputCode, int nParam)
 * Subsystem: UI / Main HUD Panel Input Routing
 * 
 * Role: Processes an input event on the main GUI panel by invoking the base CGUIPanel::OnInput handler, optionally resetting master audio scale to 1.0f, and conditionally forwarding the input event to the active sub-panel when overlay/transition/mode and key-range guards pass.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CGUIMainPanel (derives from CGUIPanel; base OnInput at 0x0051c430, GetActiveSubPanel at 0x0052c0f0):
 *   - +0x28: CGUIControlMap* m_pControlMap (virtual GetControlById(int) at vtable +0x00; control->IsVisible() at 0x0055d9f0).
 *   - +0xd4: int m_nActiveMode (compared against g_nExpectedInputMode at 0x0076cbd8).
 *   - +0xd8: float m_fTransitionTimer (must equal 0.0f for forwarding).
 * - nInputCode, nParam (int): Input event code and parameter.
 * - Global g_bAudioFadeEnabled (0x0076c590), g_pGameApp (0x0076c924) -> +0xd0 (CAudioController*, SetMasterScale(float) at 0x004a5680).
 * 
 * Algorithm & Side Effects:
 * 1. Calls CGUIPanel::OnInput(nInputCode, nParam).
 * 2. If g_bAudioFadeEnabled is non-zero, calls m_pAudioController->SetMasterScale(1.0f).
 * 3. If GetActiveSubPanel() is non-NULL: sets bForward = 1, clearing it if control 0x4b is visible, m_fTransitionTimer != 0.0f, or m_nActiveMode != g_nExpectedInputMode.
 * 4. Suppresses forwarding for input codes in [0x21..0x28] or [0x29..0x2a] (while keeping [0..4] allowed).
 * 5. If bForward remains 1, calls GetActiveSubPanel()->OnInput(nInputCode, nParam) (vtable +0x18).
 * 
 * Compiler Notes:
 * MSVC 7.1 shrink-wraps push ebx inside the GetActiveSubPanel() branch and emits fucompp / test ah, 0x44 / jnp for m_fTransitionTimer != 0.0f.
 */

extern int g_bAudioFadeEnabled;
extern int g_nExpectedInputMode;

struct CAudioController {
    void SetMasterScale(float fScale);
};

struct CGameApp {
    unsigned char m_pad00[0xd0];
    CAudioController* m_pAudioController;
};

extern CGameApp* g_pGameApp;

struct CGUIControl {
    int IsVisible();
};

struct CGUIControlMap {
    virtual CGUIControl* GetControlById(int nControlId);
};

struct CGUISubPanel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void OnInput(int nInputCode, int nParam);
};

class CGUIPanel {
public:
    void OnInput(int nInputCode, int nParam);
};

class CGUIMainPanel : public CGUIPanel {
public:
    unsigned char m_pad00[0x28];
    CGUIControlMap* m_pControlMap;
    unsigned char m_pad2C[0xa8];
    int m_nActiveMode;
    float m_fTransitionTimer;

    CGUISubPanel* GetActiveSubPanel();
    void OnInput(int nInputCode, int nParam);
};

void CGUIMainPanel::OnInput(int nInputCode, int nParam) {
    CGUIPanel::OnInput(nInputCode, nParam);

    if (g_bAudioFadeEnabled) {
        g_pGameApp->m_pAudioController->SetMasterScale(1.0f);
    }

    if (GetActiveSubPanel()) {
        int bForward = 1;
        if (m_pControlMap->GetControlById(0x4b)->IsVisible()) {
            bForward = 0;
        }
        if (m_fTransitionTimer != 0.0f) {
            bForward = 0;
        }
        if (m_nActiveMode != g_nExpectedInputMode) {
            bForward = 0;
        }

        if ((nInputCode >= 0 && nInputCode <= 4) ||
            (nInputCode >= 0x21 && nInputCode <= 0x28) ||
            (nInputCode >= 0x29 && nInputCode <= 0x2a)) {
            if (nInputCode < 0 || nInputCode > 4) {
                return;
            }
        }

        if (bForward) {
            GetActiveSubPanel()->OnInput(nInputCode, nParam);
        }
    }
}
