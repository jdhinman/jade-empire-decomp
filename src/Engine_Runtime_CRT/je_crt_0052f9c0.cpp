// Function: je_crt_0052f9c0
// Address:  0x0052f9c0 (333 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:31:52.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052f9c0
/*
 * Notes:
 * CGuiTextInputPanel::OnConfirmInput validates and commits user text entered in a modal GUI text-input dialog, showing an error label when the input is blank/whitespace-only or invoking the registered submit callback and closing the modal otherwise.
 * 
 * Parameters & Layout:
 * - `__thiscall` method taking `(int nControlId, int nEventType)` (`ret 0x8`); returns early if `nEventType < 1`.
 * - `CGuiTextInputPanel` stores:
 *   - +0x0028: `CGuiScreenHost* m_pScreenHost` (vtable slot 0 returns `CGuiRootScreen*`)
 *   - +0x173C: `CExoString m_sInputText` (12 bytes: `m_sString`, `m_nBufferLength`, `m_nMemoryTag`)
 *   - +0x1754: `CGuiCallbackTarget* m_pCallbackTarget`
 *   - +0x175C: `GuiTextSubmitCallback m_pfnOnSubmit` (4-byte single-inheritance member-function pointer `void (CGuiCallbackTarget::*)(const CExoString&)`)
 * - `CClientExoApp` (`g_pClientExoApp`) stores `CGuiManager* m_pGuiManager` at +0xB4; `CGuiManager` stores `CGuiModalPanel* m_pModalPanel` at +0x54 (`CloseModal(int)` is vtable slot 17 / +0x44).
 * 
 * Algorithm & Edge Cases:
 * - Copies `m_sInputText` into a local `CExoString sTrimmed` and strips all leading ASCII spaces (`' '`, 0x20) via `SubString(1, -1)`.
 * - If `sTrimmed.GetLength() <= 0`, disables/resets widget 7 on the root screen, sets widget 7's text to StrRef `0x14967` (84327), and makes widget 7 visible.
 * - Otherwise, disables text-input mode via `m_pGuiManager->SetTextInputActive(0)`, invokes `(m_pCallbackTarget->*m_pfnOnSubmit)(m_sInputText)` when both pointer and callback are non-null, and closes and clears `m_pGuiManager->m_pModalPanel` if present.
 * 
 * Compiler Codegen Notes:
 * - Binding `sTrimmed.SubString(1, -1)` to a named local `CExoString sSub` before assigning `sTrimmed = sSub` reproduces the exact `lea ecx, [esp+0x18]; push ecx` sequence and EH state 1/0 transitions.
 * - The common `0` argument (`ebx`) at the start of both `if`/`else` branches allows MSVC 7.1 to hoist `push ebx` before `jg`.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemoryTag;

    CExoString(const CExoString& rhs);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    int GetLength() const;
    char operator[](int nIndex) const;
    CExoString SubString(int nStart, int nCount) const;
};

class CGuiLabelControl {
public:
    void SetTextByStrRef(int nStrRef);
    void SetVisible(int bVisible);
};

class CGuiRootScreen {
public:
    void SetWidgetEnabled(int nWidgetId, int bEnabled);
    CGuiLabelControl* GetWidgetById(int nWidgetId);
};

class CGuiScreenHost {
public:
    virtual CGuiRootScreen* GetRootScreen();
};

class CGuiModalPanel {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void CloseModal(int bCancel);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x54];
    CGuiModalPanel* m_pModalPanel;

    void SetTextInputActive(int bActive);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CClientExoApp* g_pClientExoApp;

class CGuiCallbackTarget {
public:
    int m_nDummy;
};

typedef void (CGuiCallbackTarget::*GuiTextSubmitCallback)(const CExoString&);

class CGuiTextInputPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiScreenHost* m_pScreenHost;
    unsigned char m_pad2c[0x173c - 0x2c];
    CExoString m_sInputText;
    unsigned char m_pad1748[0x1754 - 0x1748];
    CGuiCallbackTarget* m_pCallbackTarget;
    int m_nCallbackParam;
    GuiTextSubmitCallback m_pfnOnSubmit;

    void OnConfirmInput(int nControlId, int nEventType);
};

void CGuiTextInputPanel::OnConfirmInput(int nControlId, int nEventType) {
    if (nEventType < 1) {
        return;
    }

    CExoString sTrimmed(m_sInputText);
    while (sTrimmed.GetLength() > 0 && sTrimmed[0] == ' ') {
        CExoString sSub = sTrimmed.SubString(1, -1);
        sTrimmed = sSub;
    }

    if (sTrimmed.GetLength() <= 0) {
        m_pScreenHost->GetRootScreen()->SetWidgetEnabled(7, 0);
        CGuiRootScreen* pRoot = m_pScreenHost->GetRootScreen();
        CGuiLabelControl* pLabel = pRoot->GetWidgetById(7);
        pLabel->SetTextByStrRef(0x14967);
        pLabel->SetVisible(1);
    } else {
        g_pClientExoApp->m_pGuiManager->SetTextInputActive(0);
        if (m_pCallbackTarget && m_pfnOnSubmit) {
            (m_pCallbackTarget->*m_pfnOnSubmit)(m_sInputText);
        }
        CGuiManager* pGuiMgr = g_pClientExoApp->m_pGuiManager;
        if (pGuiMgr->m_pModalPanel) {
            pGuiMgr->m_pModalPanel->CloseModal(0);
            pGuiMgr->m_pModalPanel = 0;
        }
    }
}
