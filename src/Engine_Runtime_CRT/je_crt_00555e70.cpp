// Function: je_crt_00555e70
// Address:  0x00555e70 (417 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:21:49.099Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555e70
/*
 * Notes:
 * CGuiMenuPanel::OnInputAction handles the "Back / B button" input event on a Jade Empire menu screen, triggering button-press feedback, playing the back-navigation UI sound, dismissing the current overlay panel, and returning to the appropriate parent screen based on the current game mode.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): `CGuiMenuPanel` (`+0x28` `CGuiOwner* m_pOwner`, `+0x2AD0` `uint8_t m_bLocked`, `+0x2AD4` `int m_nReturnPanelId`).
 * - Args (`ret 0x8`): `nParam` (unused first arg), `pActionSource` (second arg, `[esp+0x14]`; checked against `(void*)1` and `&g_nBackButtonEventTag`).
 * - Globals: `g_pSoundSystem` (`0x76C92C`), `g_pClientExoApp` (`0x76C924`, `m_pGuiManager` at `+0xB4`), `g_nGameMode` (`0x76C58C`).
 * 
 * Algorithm & Side Effects:
 * When unlocked and `pActionSource` matches either sentinel `1` or `&g_nBackButtonEventTag`, it pulses control `0x6A` (`m_animator.StartPulse(1.0f, 0.0f, 0.05f, 0.5f, 0, 1)`), plays `"gui_button_b"` on channel `-1`, and pops panel `3`. If `g_nGameMode` is `2` or `3`, it shows panels `2` and `0x4A` and resets panel `2`; otherwise it shows `m_nReturnPanelId` and, if panel `2` exists, makes it visible (vtable `+0x3C`) and activates it.
 * 
 * Compiler Codegen:
 * Using a scoped named local `CExoSoundString` emits `lea ecx, [esp+0x8]; push ecx` with SEH state `0 -> -1` and aligns MSVC 7.1's scratch register round-robin phase across all subsequent `g_pClientExoApp->m_pGuiManager` calls.
 */

#include "je_common.h"

extern uint32_t g_nBackButtonEventTag;
extern int g_nGameMode;

class CExoSoundString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nId;

    CExoSoundString(const char* sText);
    ~CExoSoundString();
};

class CSoundSystem {
public:
    void PlayGuiSound(const CExoSoundString& sSoundName, int nChannel);
};

extern CSoundSystem* g_pSoundSystem;

class CGuiAnimator {
public:
    void StartPulse(float fAlpha, float fDelay, float fDuration, float fFade, int bLoop, int bReset);
};

class CGuiControl {
public:
    uint8_t m_pad00[0x80];
    CGuiAnimator m_animator;
};

class CGuiSubPanel {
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
    virtual void SetVisible(int bVisible);

    CGuiControl* GetControl(int nControlId);
    void Activate(int bFocus, int bReset);
    void ResetState(int nMode);
};

class CGuiOwner {
public:
    virtual CGuiSubPanel* GetRootPanel();
};

class CGuiManager {
public:
    CGuiSubPanel* GetPanel(int nPanelId);
    void PopPanel(int nPanelId);
    void ShowPanel(int nPanelId, int bModal);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CClientExoApp* g_pClientExoApp;

class CGuiMenuPanel {
public:
    uint8_t m_pad0000[0x28];
    CGuiOwner* m_pOwner;
    uint8_t m_pad002c[0x2aa4];
    uint8_t m_bLocked;
    uint8_t m_pad2ad1[0x3];
    int m_nReturnPanelId;

    void OnInputAction(int nParam, void* pActionSource);
};

void CGuiMenuPanel::OnInputAction(int nParam, void* pActionSource) {
    (void)nParam;
    if ((pActionSource == (void*)1 || pActionSource == &g_nBackButtonEventTag) && !m_bLocked) {
        CGuiSubPanel* pRoot = m_pOwner->GetRootPanel();
        CGuiControl* pBtn = pRoot->GetControl(0x6a);
        pBtn->m_animator.StartPulse(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);

        {
            CExoSoundString sSound("gui_button_b");
            g_pSoundSystem->PlayGuiSound(sSound, -1);
        }
        g_pClientExoApp->m_pGuiManager->PopPanel(3);

        if (g_nGameMode == 2 || g_nGameMode == 3) {
            g_pClientExoApp->m_pGuiManager->ShowPanel(2, 0);
            g_pClientExoApp->m_pGuiManager->ShowPanel(0x4a, 0);
            g_pClientExoApp->m_pGuiManager->GetPanel(2)->ResetState(0);
        } else {
            g_pClientExoApp->m_pGuiManager->ShowPanel(m_nReturnPanelId, 0);
            if (g_pClientExoApp->m_pGuiManager->GetPanel(2) != 0) {
                g_pClientExoApp->m_pGuiManager->GetPanel(2)->SetVisible(1);
                g_pClientExoApp->m_pGuiManager->GetPanel(2)->Activate(1, 0);
            }
        }
    }
}
