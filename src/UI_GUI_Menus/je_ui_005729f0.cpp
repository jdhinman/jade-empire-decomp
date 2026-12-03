// Function: je_ui_005729f0
// Address:  0x005729f0 (585 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:13:58.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005729f0
/*
 * Notes:
 * Purpose: CVideoOptionsMenu::sub_005729f0 (UI_GUI_Menus.cpp) validates whether any video/graphics option in the options menu differs from the currently active CVideoConfig settings when exiting or confirming the menu. If any tracked setting changed, it opens confirmation dialog panel 7, sets its prompt text (StrRef 0x1fcb7) and OK/Cancel button labels (0x8980, 0x8981), and registers confirm/cancel callbacks (event IDs 5 and 0x29). Otherwise, it closes panel 0xc, optionally restores panel 8 when CGuiManager::m_nState (+0x88) is zero, and starts a fade transition (1.0f -> 0.0f, delay 0.05f, duration 0.5f, flags 0, 1) on sub-panel 0x6a.
 * 
 * Struct Offsets:
 * - CVideoOptionsMenu (this in ECX): +0x00 vtable, +0x28 CMenuParent* m_pParent, +0xef0 CControlArray m_controls, +0x143c CControlArray m_labels, +0x192c int m_nOptionCount, +0x1db4 int m_nDropdownVal.
 * - CGuiControl vtable: slot 17 (+0x44) returns label data with uint32_t m_nStrRef at +0x1c4; slot 19 (+0x4c) returns control data with uint32_t m_nFlags at +0x2c8 (bit 0 = checked state).
 * - CApp (global pointer): +0x08 CAssertHandler* m_pAssert, +0xb4 CGuiManager* m_pGuiManager, +0xb8 CVideoConfig* m_pVideoConfig.
 * - CVideoConfig: +0xbc (StrRef 0xa8), +0xc0 (0xaa), +0xc4 (0xab), +0xcc (0xa81e), +0xd4 (0x12342), plus member method GetOpt2D2E() (StrRef 0x2d2e, inverted equality check == nChecked).
 * - CConfirmPanel (panel 7): +0x2c4 CCallbackHandler m_callbacks, +0x550 CButton m_okButton, +0x814 CButton m_cancelButton.
 * - CSubPanel (panel 0x6a): +0x80 CAnimControl m_anim.
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (/TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope with /G7 emitting add ebx, 0x1). Declaring m_nStrRef as uint32_t produces the unsigned ja pivot at 0x2d2e in the second 6-case switch, while two consecutive switches on nStrRef reproduce MSVC's jump threading from case 0xab into the second switch's sub-chain. Marking CMenuParent::GetGuiManager() as virtual const throw() and giving CVideoOptionsMenu a vtable produces an exact 156/156 instruction match.
 * 
 * Edge Cases: When m_nOptionCount <= 0, the loop is bypassed directly to the close/fade path. StrRef 0xa8 skips reading the checkbox control and compares against the prior/initial nComboVal. If GetPanel(7) returns null, the BioWare assert handler is invoked for line 0x13e6 (5094) in UI_GUI_Menus.cpp before proceeding.
 */

#include "je_common.h"

struct CLabelData {
    uint8_t pad_00[0x1c4];
    uint32_t m_nStrRef;
};

struct CControlData {
    uint8_t pad_00[0x2c8];
    uint32_t m_nFlags;
};

struct CGuiControl {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual CLabelData* GetLabelData();
    virtual void v18();
    virtual CControlData* GetControlData();
};

struct CControlArray {
    CGuiControl* GetItem(int nIndex);
};

struct CVideoConfig {
    uint8_t pad_00[0xbc];
    int m_nOptA8;
    int m_nOptAA;
    int m_nOptAB;
    int pad_c8;
    int m_nOptA81E;
    int pad_d0;
    int m_nOpt12342;

    int GetOpt2D2E();
};

struct CAnimControl {
    void StartFade(float fStart, float fEnd, float fDelay, float fDuration, int nParam5, int nParam6);
};

struct CSubPanel {
    uint8_t pad_00[0x80];
    CAnimControl m_anim;
};

struct CButton {
    void SetText(int nStrRef);
};

struct CCallbackHandler {
    void RegisterCallback(int nEventId, void* pTarget, void (*pCallback)());
};

struct CConfirmPanel {
    uint8_t pad_00[0x2c4];
    CCallbackHandler m_callbacks;
    uint8_t pad_2c5[0x550 - 0x2c4 - 1];
    CButton m_okButton;
    uint8_t pad_551[0x814 - 0x550 - 1];
    CButton m_cancelButton;

    void SetMessage(int nStrRef);
};

struct CGuiManager {
    uint8_t pad_00[0x88];
    int m_nState;

    void ShowPanel(int nPanelId, int nArg);
    CConfirmPanel* GetPanel(int nPanelId);
    void ClosePanel(int nPanelId);
    CSubPanel* GetSubPanel(int nPanelId);
};

struct CAssertHandler {
    void ReportAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CApp {
    uint8_t pad_00[0x8];
    CAssertHandler* m_pAssert;
    uint8_t pad_0c[0xb4 - 0xc];
    CGuiManager* m_pGuiManager;
    CVideoConfig* m_pVideoConfig;
};

struct CMenuParent { virtual CGuiManager* GetGuiManager() const throw(); };

extern CApp* g_pApp;
extern void OnConfirmOk();
extern void OnConfirmCancel();

struct CVideoOptionsMenu {
    virtual void DummyVirt();
    uint8_t pad_04[0x24];
    CMenuParent* m_pParent;
    uint8_t pad_2c[0xef0 - 0x2c];
    CControlArray m_controls;
    uint8_t pad_ef1[0x143c - 0xef0 - 1];
    CControlArray m_labels;
    uint8_t pad_143d[0x192c - 0x143c - 1];
    int m_nOptionCount;
    uint8_t pad_1930[0x1db4 - 0x1930];
    int m_nDropdownVal;

    void sub_005729f0();
};

void CVideoOptionsMenu::sub_005729f0() {
    int nChecked = 0;
    int nComboVal = 0;
    int bChanged = 0;

    for (int i = 0; i < m_nOptionCount; ++i) {
        uint32_t nStrRef = m_labels.GetItem(i)->GetLabelData()->m_nStrRef;
        switch (nStrRef) {
        case 0xa8:
            break;
        case 0xab:
            nComboVal = m_nDropdownVal;
            break;
        default:
            nChecked = m_controls.GetItem(i)->GetControlData()->m_nFlags & 1;
            break;
        }

        switch (nStrRef) {
        case 0xa8:
            if (g_pApp->m_pVideoConfig->m_nOptA8 != nComboVal) {
                bChanged = 1;
            }
            break;
        case 0xaa:
            if (g_pApp->m_pVideoConfig->m_nOptAA != nChecked) {
                bChanged = 1;
            }
            break;
        case 0xab:
            if (g_pApp->m_pVideoConfig->m_nOptAB != nComboVal) {
                bChanged = 1;
            }
            break;
        case 0x2d2e:
            if (g_pApp->m_pVideoConfig->GetOpt2D2E() == nChecked) {
                bChanged = 1;
            }
            break;
        case 0xa81e:
            if (g_pApp->m_pVideoConfig->m_nOptA81E != nChecked) {
                bChanged = 1;
            }
            break;
        case 0x12342:
            if (g_pApp->m_pVideoConfig->m_nOpt12342 != nChecked) {
                bChanged = 1;
            }
            break;
        }
    }

    if (bChanged) {
        g_pApp->m_pGuiManager->ShowPanel(7, 0);
        CConfirmPanel* pPanel = g_pApp->m_pGuiManager->GetPanel(7);
        if (!pPanel) {
            g_pApp->m_pAssert->ReportAssert(0x13e6, "UI_GUI_Menus.cpp", 0);
        }
        pPanel->SetMessage(0x1fcb7);
        pPanel->m_okButton.SetText(0x8980);
        pPanel->m_cancelButton.SetText(0x8981);
        pPanel->m_callbacks.RegisterCallback(5, this, OnConfirmOk);
        pPanel->m_callbacks.RegisterCallback(0x29, this, OnConfirmCancel);
    } else {
        g_pApp->m_pGuiManager->ClosePanel(0xc);
        if (g_pApp->m_pGuiManager->m_nState == 0) {
            g_pApp->m_pGuiManager->ShowPanel(8, 0);
        }
        CGuiManager* pMgr = m_pParent->GetGuiManager();
        CSubPanel* pSub = pMgr->GetSubPanel(0x6a);
        pSub->m_anim.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
    }
}
