// Function: je_ui_00571020
// Address:  0x00571020 (482 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:38:23.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571020
/*
 * Notes:
 * CPanelOptions::CloseAudioOptions() checks whether any audio option widget in the options panel has been modified before closing panel 9. It loops i from 0 to m_nOptionCount (+0xd00) while !bChanged, extracting the widget's value from m_ValueList (+0x810): if AsToggleLabel() (vtable +0x40) is non-null, nValue is 1 when its StrRef (+0x1c4) equals 0x93; otherwise it reads AsSlider()->m_nValue (vtable +0x50, +0xac). It then switches on the corresponding caption StrRef from m_LabelList (+0x2c4, vtable +0x44, +0x1c4): cases 0x87..0x8a compare against g_pGameApp->m_pAudioOptions volumes (+0x90..+0x9c), and case 0x1fbff compares (nValue != 0) against global bool g_bOptionToggle. If any option changed, it opens confirmation dialog panel 7 via g_pGameApp->m_pGuiManager (+0xb4), asserts non-null at cpaneloptions.cpp line 0x728, sets prompt StrRef 0x1fcb7 and Yes/No button StrRefs 0x8980/0x8981 (+0x550/+0x814), and registers OnConfirmClose callbacks for events 5 and 0x29 on m_CallbackHost (+0x2c4). If unchanged, it closes panel 9 and opens panel 8 when m_nSubPanelCount (+0x88) is 0.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern bool g_bOptionToggle;

struct CAudioOptions {
    unsigned char m_pad00[0x90];
    int m_nMusicVolume;
    int m_nSfxVolume;
    int m_nVoiceVolume;
    int m_nMovieVolume;
};

struct CGuiLabel {
    unsigned char m_pad00[0x1c4];
    unsigned int m_nStrRef;
};

struct CGuiSlider {
    unsigned char m_pad00[0xac];
    int m_nValue;
};

class CGuiItem {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual CGuiLabel* AsToggleLabel();
    virtual CGuiLabel* AsCaptionLabel();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual CGuiSlider* AsSlider();
};

class CGuiListBox {
public:
    CGuiItem* GetItem(int nIndex);
};

class CGuiButton {
public:
    void SetStrRef(unsigned int nStrRef);
};

class CPanelOptions;
typedef void (CPanelOptions::*PanelCallbackFn)();

class CGuiCallbackHost {
public:
    void RegisterCallback(int nEventId, CPanelOptions* pTarget, PanelCallbackFn pfn);
};

class CConfirmPanel {
public:
    unsigned char m_pad00[0x2c4];
    CGuiCallbackHost m_CallbackHost;
    unsigned char m_pad2c5[0x550 - 0x2c5];
    CGuiButton m_YesButton;
    unsigned char m_pad551[0x814 - 0x551];
    CGuiButton m_NoButton;

    void SetPromptStrRef(unsigned int nStrRef);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x88];
    int m_nSubPanelCount;

    void OpenPanel(int nPanelId, int nFlags);
    void ClosePanel(int nPanelId);
    CConfirmPanel* GetPanel(int nPanelId);
};

struct CGameApp {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
    CAudioOptions* m_pAudioOptions;
};

extern CGameApp* g_pGameApp;

class CPanelOptions {
public:
    unsigned char m_pad00[0x2c4];
    CGuiListBox m_LabelList;
    unsigned char m_pad2c5[0x810 - 0x2c5];
    CGuiListBox m_ValueList;
    unsigned char m_pad811[0xd00 - 0x811];
    int m_nOptionCount;

    void OnConfirmClose();
    void CloseAudioOptions();
};

void CPanelOptions::CloseAudioOptions() {
    int bChanged = 0;
    for (int i = 0; i < m_nOptionCount && !bChanged; ++i) {
        int nValue;
        if (m_ValueList.GetItem(i)->AsToggleLabel() != 0) {
            nValue = (m_ValueList.GetItem(i)->AsToggleLabel()->m_nStrRef == 0x93);
        } else {
            nValue = m_ValueList.GetItem(i)->AsSlider()->m_nValue;
        }

        unsigned int nStrRef = m_LabelList.GetItem(i)->AsCaptionLabel()->m_nStrRef;
        switch (nStrRef) {
        case 0x87:
            if (g_pGameApp->m_pAudioOptions->m_nMusicVolume != nValue) {
                bChanged = 1;
            }
            break;
        case 0x88:
            if (g_pGameApp->m_pAudioOptions->m_nSfxVolume != nValue) {
                bChanged = 1;
            }
            break;
        case 0x89:
            if (g_pGameApp->m_pAudioOptions->m_nVoiceVolume != nValue) {
                bChanged = 1;
            }
            break;
        case 0x8a:
            if (g_pGameApp->m_pAudioOptions->m_nMovieVolume != nValue) {
                bChanged = 1;
            }
            break;
        case 0x1fbff:
            if (g_bOptionToggle != (nValue != 0)) {
                bChanged = 1;
            }
            break;
        }
    }

    if (bChanged) {
        g_pGameApp->m_pGuiManager->OpenPanel(7, 0);
        CConfirmPanel* pPanel = g_pGameApp->m_pGuiManager->GetPanel(7);
        if (!pPanel) {
            g_pExoBase->m_pDebug->Assert(0x728, ".\\cpaneloptions.cpp", 0);
        }
        pPanel->SetPromptStrRef(0x1fcb7);
        pPanel->m_YesButton.SetStrRef(0x8980);
        pPanel->m_NoButton.SetStrRef(0x8981);
        pPanel->m_CallbackHost.RegisterCallback(5, this, &CPanelOptions::OnConfirmClose);
        pPanel->m_CallbackHost.RegisterCallback(0x29, this, &CPanelOptions::OnConfirmClose);
    } else {
        g_pGameApp->m_pGuiManager->ClosePanel(9);
        if (g_pGameApp->m_pGuiManager->m_nSubPanelCount == 0) {
            g_pGameApp->m_pGuiManager->OpenPanel(8, 0);
        }
    }
}
