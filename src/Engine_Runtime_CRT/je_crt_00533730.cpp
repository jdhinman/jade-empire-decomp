// Function: je_crt_00533730
// Address:  0x00533730 (488 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:26:40.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00533730
/*
 * Notes:
 * CGuiConfirmationDialog::CGuiConfirmationDialog(int nFlags) constructs the in-game confirmation modal dialog ("lti_confirmation") and wires up its label and OK/Cancel buttons.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiConfirmationDialog inheriting from CGuiDialog (size 0xD4 including vtable pointer).
 * - Member layout: +0xD4 CGuiLabel m_labelConfirmation (0x1F0 B), +0x2C4 CGuiButton m_buttonOk (0x2C4 B), +0x588 CGuiButton m_buttonCancel (0x2C4 B), +0x84C int m_nResult, +0x850 CExoResRef m_resRef (16 B), +0x860 CExoString m_sText1 (12 B), +0x86C CExoString m_sText2 (12 B), +0x87C int m_nField87C, +0x880 int m_nField880.
 * - nFlags: forwarded to the CGuiDialog base constructor.
 * 
 * Behavior:
 * 1. Constructs CGuiDialog(nFlags), installs the CGuiConfirmationDialog vtable, and default-constructs all child controls, CExoResRef, and CExoString members.
 * 2. Zeroes m_nResult (+0x84C) and loads the "lti_confirmation" GUI layout via LoadLayout.
 * 3. Binds m_labelConfirmation ("LabelConfirmation"), m_buttonOk ("ButtonOk"), and m_buttonCancel ("ButtonCancel") with flag 1.
 * 4. Registers events 0x05, 0x09, and 0x29 on m_buttonOk (OnConfirmationOk) and m_buttonCancel (OnConfirmationCancel).
 * 5. Calls FinalizeLayout(), sets default focus to m_buttonCancel with flag 0, zeroes m_nField880 and m_nField87C, and resets g_guiInputManager.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) uses a 0x14-byte frame with 9 EH unwind states; passing string literals implicitly to const CExoResRef& / const CExoString& reproduces the exact lea+push temporary sequence.
 */

#include <stddef.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolIndex;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();
};

struct CExoResRef {
    char m_resRef[16];

    CExoResRef();
    CExoResRef(const char* szSource);
};

class CGuiConfirmationDialog;

struct CGuiLabel {
    unsigned char m_pad00[0x1f0];

    CGuiLabel();
    ~CGuiLabel();
};

struct CGuiButton {
    unsigned char m_pad00[0x2c4];

    CGuiButton();
    ~CGuiButton();
    void RegisterCallback(int nEventId, CGuiConfirmationDialog* pTarget, void (*pfnCallback)(void*, void*));
};

struct CGuiInputManager {
    void ResetInput();
};

extern CGuiInputManager g_guiInputManager;

extern void OnConfirmationOk(void* pDialog, void* pControl);
extern void OnConfirmationCancel(void* pDialog, void* pControl);

class CGuiDialog {
public:
    unsigned char m_pad00[0xd0];

    CGuiDialog(int nFlags);
    virtual ~CGuiDialog();

    void LoadLayout(const CExoResRef& resRef);
    void BindControl(void* pControl, const CExoString& sName, int nFlag);
    void FinalizeLayout();
    void SetDefaultFocus(void* pControl, int nFlag);
};

class CGuiConfirmationDialog : public CGuiDialog {
public:
    CGuiLabel m_labelConfirmation;
    CGuiButton m_buttonOk;
    CGuiButton m_buttonCancel;
    int m_nResult;
    CExoResRef m_resRef;
    CExoString m_sText1;
    CExoString m_sText2;
    int m_nPad878;
    int m_nField87C;
    int m_nField880;

    CGuiConfirmationDialog(int nFlags);
};

CGuiConfirmationDialog::CGuiConfirmationDialog(int nFlags)
    : CGuiDialog(nFlags) {
    m_nResult = 0;

    LoadLayout("lti_confirmation");
    BindControl(&m_labelConfirmation, "LabelConfirmation", 1);

    BindControl(&m_buttonOk, "ButtonOk", 1);
    m_buttonOk.RegisterCallback(0x05, this, OnConfirmationOk);
    m_buttonOk.RegisterCallback(0x09, this, OnConfirmationOk);
    m_buttonOk.RegisterCallback(0x29, this, OnConfirmationOk);

    BindControl(&m_buttonCancel, "ButtonCancel", 1);
    m_buttonCancel.RegisterCallback(0x05, this, OnConfirmationCancel);
    m_buttonCancel.RegisterCallback(0x09, this, OnConfirmationCancel);
    m_buttonCancel.RegisterCallback(0x29, this, OnConfirmationCancel);

    FinalizeLayout();
    SetDefaultFocus(&m_buttonCancel, 0);

    m_nField880 = 0;
    m_nField87C = 0;
    g_guiInputManager.ResetInput();
}
